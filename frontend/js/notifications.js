import { esc, normalizeBackendMessage, nowClock } from './formatters.js';
import { playFlipStack, snapshotPositions, springDialogClose, springPopIn } from './motion.js';

// Non-obstructive Toast Queue with Animate UI FLIP spring reflow + Custom Spring Confirm Dialog.
export const MAX_VISIBLE_TOASTS = 2;
export const MAX_QUEUED_NOTIFICATIONS = 40;
const QUEUE_STAGGER_MS = 140;

export class NotificationCenter {
  constructor() {
    this.queue = [];
    this.active = new Map();
    this.enabled = true;
    this.counter = 0;
    this.lastPopAt = 0;
    this.pumpTimer = null;
  }

  get stackEl() { return document.querySelector('#stepToastStack'); }
  get queueBarEl() { return document.querySelector('#stepQueueBar'); }
  get queueCounterEl() { return document.querySelector('#stepQueueCounter'); }
  get headerBadgeEl() { return document.querySelector('#notifQueueBadge'); }
  get toggleBtnEl() { return document.querySelector('#notifToggleBtn'); }
  get toggleLabelEl() { return document.querySelector('#notifToggleLabel'); }

  classifyEvent(type, status = '') {
    if (type === 'CONNECTION_ERROR') {
      return { severity: 'error', icon: '✕', label: 'Lỗi kết nối', durationMs: 10000, isStepTick: false };
    }
    if (type === 'TRAFFIC_REPORTED' || type === 'TRAFFIC_CONGESTED') {
      return { severity: 'warning', icon: '▲', label: 'Kẹt xe', durationMs: 5600, isStepTick: false };
    }
    if (type === 'AUTORUN_CHANGED') {
      const isOff = String(status).toUpperCase() === 'OFF';
      return { severity: isOff ? 'warning' : 'success', icon: isOff ? '❚❚' : '▶', label: 'Tự động chạy', durationMs: isOff ? 4800 : 3600, isStepTick: false };
    }
    if (type === 'PASSENGER_BOARD' || type === 'PASSENGER_ALIGHT') {
      return { severity: 'success', icon: '✓', label: 'Hành khách', durationMs: 3600, isStepTick: false };
    }
    if (type === 'TRIP_CHANGE_QUEUED') {
      return { severity: 'warning', icon: '◷', label: 'Chờ về bến', durationMs: 5600, isStepTick: false };
    }
    if (type === 'TRIP_CHANGE_APPLIED') {
      return { severity: 'success', icon: '✓', label: 'Đã áp dụng', durationMs: 5600, isStepTick: false };
    }
    if (type === 'TRIP_SHIFT_ENDED') {
      return { severity: 'info', icon: '⚑', label: 'Hết ca', durationMs: 4800, isStepTick: false };
    }
    if (type === 'LAP_COMPLETED' || type === 'VEHICLE_ROTATE') {
      return { severity: 'success', icon: '↻', label: 'Hoàn tất vòng', durationMs: 4000, isStepTick: false };
    }
    if (type === 'STEP_START') {
      return { severity: 'info', icon: '⏱', label: 'Bước mô phỏng', durationMs: 1450, isStepTick: true };
    }
    return { severity: 'info', icon: '🚌', label: 'Xe & Cơ sở', durationMs: 2800, isStepTick: false };
  }

  toast(message, severity = 'info') {
    this.enqueue({
      severity,
      icon: severity === 'error' ? '✕' : severity === 'warning' ? '▲' : severity === 'success' ? '✓' : '●',
      label: severity === 'error' ? 'Lỗi' : severity === 'warning' ? 'Cảnh báo' : severity === 'success' ? 'Hoàn tất' : 'Thông báo',
      entity: '',
      seq: null,
      timestamp: nowClock(),
      message: normalizeBackendMessage(message),
      durationMs: severity === 'error' ? 8500 : severity === 'warning' ? 5200 : 3400,
      isStepTick: false
    });
  }

  toggleEnabled() {
    this.enabled = !this.enabled;
    if (!this.enabled) {
      for (let i = this.queue.length - 1; i >= 0; i--) {
        if (this.queue[i].severity !== 'error') this.queue.splice(i, 1);
      }
    }
    this.updateIndicators();
    if (this.enabled) this.toast('Đã bật hàng đợi thông báo bước mô phỏng.', 'success');
  }

  updateIndicators() {
    const total = this.active.size + this.queue.length;
    if (this.headerBadgeEl) {
      this.headerBadgeEl.textContent = total > 99 ? '99+' : String(total);
      this.headerBadgeEl.hidden = total <= 0;
    }
    if (this.toggleBtnEl) {
      this.toggleBtnEl.classList.toggle('is-active', this.enabled);
      this.toggleBtnEl.classList.toggle('is-muted', !this.enabled);
      this.toggleBtnEl.setAttribute('aria-pressed', String(this.enabled));
      this.toggleBtnEl.title = this.enabled
        ? `Đang bật thông báo bước mô phỏng (${total} đang hiển thị/chờ — bấm để tạm dừng)`
        : 'Đã tạm dừng thông báo bước mô phỏng (bấm để bật lại)';
    }
    const muteSlash = document.querySelector('#notifMuteSlash');
    if (muteSlash) muteSlash.hidden = this.enabled;
    if (this.toggleLabelEl) this.toggleLabelEl.textContent = this.enabled ? 'Thông báo' : 'Tạm dừng TB';
    if (this.queueBarEl && this.queueCounterEl) {
      const showBar = this.queue.length > 0 || this.active.size >= 2;
      this.queueBarEl.hidden = !showBar;
      if (showBar) {
        this.queueCounterEl.textContent = this.queue.length > 0
          ? `Hàng đợi: +${this.queue.length} sự kiện đang chờ`
          : `Đang hiển thị ${this.active.size} thông báo`;
      }
    }
  }

  dismissByDedupeKey(dedupeKey) {
    if (!dedupeKey) return;
    for (let i = this.queue.length - 1; i >= 0; i--) {
      if (this.queue[i].dedupeKey === dedupeKey) this.queue.splice(i, 1);
    }
    for (const [id, entry] of this.active.entries()) {
      if (entry.dedupeKey === dedupeKey) this.dismiss(id);
    }
    this.updateIndicators();
  }

  dismiss(id) {
    const entry = this.active.get(id);
    if (!entry || entry.leaving) return;
    entry.leaving = true;
    clearTimeout(entry.timer);
    entry.el.classList.add('is-leaving');
    setTimeout(() => {
      const siblings = [...this.active.values()].filter(a => a !== entry).map(a => a.el);
      const before = snapshotPositions(siblings);
      entry.el.remove();
      this.active.delete(id);
      playFlipStack(before);
      this.updateIndicators();
      this.pump();
    }, 175);
  }

  clearAll() {
    this.queue.length = 0;
    clearTimeout(this.pumpTimer);
    this.pumpTimer = null;
    for (const id of [...this.active.keys()]) this.dismiss(id);
    this.updateIndicators();
  }

  scheduleTimer(id) {
    const entry = this.active.get(id);
    if (!entry || entry.leaving || entry.hovered) return;
    entry.startedAt = performance.now();
    clearTimeout(entry.timer);
    if (entry.barEl) {
      const ratio = Math.max(0, Math.min(1, entry.remainingMs / entry.durationMs));
      entry.barEl.style.transition = 'none';
      entry.barEl.style.transform = `scaleX(${ratio})`;
      void entry.barEl.offsetWidth;
      entry.barEl.style.transition = `transform ${entry.remainingMs}ms linear`;
      entry.barEl.style.transform = 'scaleX(0)';
    }
    entry.timer = setTimeout(() => this.dismiss(id), entry.remainingMs);
  }

  mount(item) {
    const stack = this.stackEl;
    if (!stack) return;
    const id = ++this.counter;
    const duration = item.severity === 'info' && this.queue.length >= 2
      ? Math.min(item.durationMs, 1100)
      : item.durationMs;

    const existingEls = [...this.active.values()].map(a => a.el);
    const before = snapshotPositions(existingEls);

    const el = document.createElement('article');
    el.className = `step-toast sev-${item.severity}`;
    el.setAttribute('role', item.severity === 'error' ? 'alert' : 'status');
    if (item.seq != null) el.dataset.seq = String(item.seq);

    const meta = [];
    if (item.seq != null) meta.push(`<span class="step-toast-seq">#${esc(item.seq)}</span>`);
    if (item.timestamp) meta.push(`<span class="step-toast-time">${esc(item.timestamp)}</span>`);

    el.innerHTML = `
      <div class="step-toast-head">
        <div class="step-toast-tags">
          <span class="step-toast-badge">${item.icon} ${esc(item.label)}</span>
          ${item.entity ? `<span class="step-toast-entity">${esc(item.entity)}</span>` : ''}
        </div>
        <div class="step-toast-meta">
          ${meta.join('')}
          <button type="button" class="step-toast-close" aria-label="Đóng thông báo">✕</button>
        </div>
      </div>
      <div class="step-toast-msg">${esc(item.message)}</div>
      <div class="step-toast-bar"><i></i></div>`;

    const barEl = el.querySelector('.step-toast-bar i');
    const entry = {
      el,
      dedupeKey: item.dedupeKey || null,
      isStepTick: Boolean(item.isStepTick),
      timer: null,
      durationMs: duration,
      remainingMs: duration,
      startedAt: performance.now(),
      hovered: false,
      leaving: false,
      barEl
    };

    el.querySelector('.step-toast-close').addEventListener('click', () => this.dismiss(id));
    el.addEventListener('mouseenter', () => {
      if (entry.leaving) return;
      entry.hovered = true;
      clearTimeout(entry.timer);
      const elapsed = performance.now() - entry.startedAt;
      entry.remainingMs = Math.max(400, entry.remainingMs - elapsed);
      if (entry.barEl) {
        const ratio = Math.max(0, Math.min(1, entry.remainingMs / entry.durationMs));
        entry.barEl.style.transition = 'none';
        entry.barEl.style.transform = `scaleX(${ratio})`;
      }
    });
    el.addEventListener('mouseleave', () => {
      if (entry.leaving) return;
      entry.hovered = false;
      this.scheduleTimer(id);
    });

    stack.appendChild(el);
    playFlipStack(before);
    springPopIn(el, 12);
    this.active.set(id, entry);
    this.scheduleTimer(id);
    this.updateIndicators();
  }

  pump() {
    clearTimeout(this.pumpTimer);
    this.pumpTimer = null;
    if (this.active.size >= MAX_VISIBLE_TOASTS || !this.queue.length) {
      this.updateIndicators();
      return;
    }
    const now = performance.now();
    const wait = Math.max(0, QUEUE_STAGGER_MS - (now - this.lastPopAt));
    if (wait > 0) {
      this.pumpTimer = setTimeout(() => this.pump(), wait);
      return;
    }
    const next = this.queue.shift();
    this.lastPopAt = performance.now();
    this.mount(next);
    if (this.active.size < MAX_VISIBLE_TOASTS && this.queue.length > 0) {
      this.pumpTimer = setTimeout(() => this.pump(), QUEUE_STAGGER_MS);
    }
  }

  enqueue(item) {
    if (!this.enabled && item.severity !== 'error') {
      this.updateIndicators();
      return;
    }
    if (item.dedupeKey) {
      const dupQueue = this.queue.some(q => q.dedupeKey === item.dedupeKey);
      const dupActive = [...this.active.values()].some(a => !a.leaving && a.dedupeKey === item.dedupeKey);
      if (dupQueue || dupActive) return;
    }
    if (this.queue.length >= MAX_QUEUED_NOTIFICATIONS) {
      const dropIdx = this.queue.findIndex(q => q.isStepTick);
      if (dropIdx >= 0) this.queue.splice(dropIdx, 1);
      else {
        const infoIdx = this.queue.findIndex(q => q.severity === 'info');
        if (infoIdx >= 0) this.queue.splice(infoIdx, 1);
      }
    }
    // High-signal operational/action toasts (success, warning, error) take priority ahead of queued step ticks
    if (!item.isStepTick) {
      const firstTickIdx = this.queue.findIndex(q => q.isStepTick);
      if (firstTickIdx >= 0) this.queue.splice(firstTickIdx, 0, item);
      else this.queue.push(item);

      if (this.active.size >= MAX_VISIBLE_TOASTS) {
        let evictId = null;
        for (const [id, activeEntry] of this.active.entries()) {
          if (activeEntry.isStepTick && !activeEntry.leaving) {
            evictId = id;
            break;
          }
        }
        if (evictId == null) {
          for (const [id, activeEntry] of this.active.entries()) {
            if (!activeEntry.leaving && !activeEntry.el.classList.contains('sev-error')) {
              evictId = id;
              break;
            }
          }
        }
        if (evictId != null) this.dismiss(evictId);
      }
    } else {
      this.queue.push(item);
    }
    this.updateIndicators();
    this.pump();
  }
}

let activeConfirmResolve = null;

export function confirmAction({ title, message, confirmLabel = 'Xác nhận', danger = false }) {
  const modal = document.querySelector('#confirmModal');
  const dialog = modal?.querySelector('.modal-dialog');
  const titleEl = document.querySelector('#confirmTitle');
  const msgEl = document.querySelector('#confirmMessage');
  const okBtn = document.querySelector('#confirmOkBtn');
  if (!modal || !titleEl || !msgEl || !okBtn) {
    return Promise.resolve(window.confirm(message));
  }
  if (activeConfirmResolve) {
    activeConfirmResolve(false);
    activeConfirmResolve = null;
  }
  titleEl.textContent = title || 'Xác nhận thao tác';
  msgEl.textContent = message || '';
  okBtn.textContent = confirmLabel;
  okBtn.className = danger ? 'btn-danger' : 'btn-primary';
  modal.hidden = false;
  if (dialog) springPopIn(dialog, 12);
  okBtn.focus();
  return new Promise(resolve => {
    activeConfirmResolve = resolve;
  });
}

export function bindConfirmModal() {
  const modal = document.querySelector('#confirmModal');
  if (!modal) return;
  const dialog = modal.querySelector('.modal-dialog');
  const finish = (result) => {
    if (modal.hidden) return;
    const fn = activeConfirmResolve;
    activeConfirmResolve = null;
    springDialogClose(modal, dialog, () => {
      if (fn) fn(result);
    });
  };
  document.querySelector('#confirmOkBtn')?.addEventListener('click', () => finish(true));
  document.querySelector('#confirmCancelBtn')?.addEventListener('click', () => finish(false));
  document.querySelector('#closeConfirmModal')?.addEventListener('click', () => finish(false));
  let backdropDown = false;
  modal.addEventListener('pointerdown', e => { backdropDown = e.target === modal; });
  modal.addEventListener('click', e => {
    const shouldClose = backdropDown && e.target === modal;
    backdropDown = false;
    if (shouldClose) finish(false);
  });
  document.addEventListener('keydown', e => {
    if (e.key === 'Escape' && !modal.hidden) {
      e.stopImmediatePropagation();
      finish(false);
    }
  });
}
