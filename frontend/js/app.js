import {
  SCHOOL_DISPLAY_NAME,
  classifyDispatchCategory,
  esc,
  formatDispatchStatus,
  normalizeBackendMessage,
  nowClock,
  stationName as formatStationName,
  statusMeta,
  updateSelectOptionsPreservingSelection
} from './formatters.js';
import {
  api,
  validateRegisterInput,
  validateTrafficInput,
  validateTripInput
} from './api.js';
import {
  NotificationCenter,
  bindConfirmModal,
  confirmAction
} from './notifications.js';
import {
  BUS_DEPOTS,
  MAP_ZOOM_MAX,
  MAP_ZOOM_MIN,
  applyMapLayerVisibility,
  getDepotForRoute,
  projectStation,
  renderMap,
  renderMapTransform
} from './map3d.js';
import {
  animateKpiValue,
  animateTabPanelIn,
  attachSpringButtons,
  createMotionHighlight,
  springAnimate,
  springDialogClose,
  springPopIn
} from './motion.js';

const $ = (selector) => document.querySelector(selector);
const $all = (selector) => [...document.querySelectorAll(selector)];

const THEME_STORAGE_KEY = 'campus-bus-theme';
const MAX_DISPATCH_LOGS = 200;
const MAX_SEEN_SEQS = 500;
const TAB_ORDER = ['fleet', 'campuses', 'routes', 'logs'];

const notifier = new NotificationCenter();

let lastData = null;
let selectedObject = null;
let activeOpsTab = 'fleet';
let activeFleetFilter = 'ALL';
let fleetSearchQuery = '';
let campusSearchQuery = '';
let campusFilterId = 'ALL';

const camera = { zoom: 1, panX: 0, panY: 0 };
let mapDrag = null;
const mapLayerVisibility = { buildings: true, roads: true, buses: true, depots: true, trees: true };

let isRefreshing = false;
let isTogglingAutoRun = false;
let backendConnected = true;

let lastLogSeq = 0;
let hasInitialLogSync = false;
const seenEventSeqs = new Set();

let dispatchLogs = [];
let activeDispatchFilter = 'ALL';
let dispatchLogCollapsed = false;

let incidentLogItems = [];
let activeRoutesSubTab = 'ALL';
let lastSelectedCsvFile = null;
let lastCsvAuditReport = null;

const stationName = (id) => formatStationName(id, lastData?.stations || []);
const htmlCache = new WeakMap();

function setHtmlIfChanged(el, html) {
  if (!el || htmlCache.get(el) === html) return false;
  el.innerHTML = html;
  htmlCache.set(el, html);
  return true;
}

function setTextIfChanged(el, text) {
  const next = String(text ?? '');
  if (el && el.textContent !== next) el.textContent = next;
}

function buildBusOptions(data, exceptTrip = '', includePlaceholder = true) {
  const available = (data?.buses || []).filter(b =>
    !(data?.trips || []).some(t => t.id !== exceptTrip && (t.busId === b.id || (t.pendingAction === 'UPDATE' && t.pendingBusId === b.id)))
  );
  const placeholder = includePlaceholder
    ? `<option value="">${available.length ? 'Chọn xe chưa phân công' : 'Không còn xe khả dụng'}</option>`
    : '';
  return placeholder + available
    .map(b => `<option value="${esc(b.id)}">${esc(b.id)} · ${esc(b.plate)} (${b.capacity} chỗ)</option>`)
    .join('');
}

function isTripAtDepot(trip) {
  if (!trip) return false;
  return Boolean(
    trip.startStation &&
    trip.currentStation === trip.startStation &&
    (trip.status === 'STOPPED' || trip.status === 'ARRIVED')
  );
}

function isTripDeferredByClock(trip, data = lastData) {
  if (!trip || trip.status === 'SCHEDULED') return false;
  if (isTripAtDepot(trip)) return false;
  const clockSec = simClockTimeOfDaySec(data);
  const curDepSec = parseDepartureSeconds(trip.departureTime);
  return curDepSec != null && clockSec >= curDepSec;
}

function buildRouteOptions(data) {
  return (data?.routes || [])
    .map(r => `<option value="${esc(r.id)}">${esc(r.id)} · ${esc(normalizeBackendMessage(r.name))}</option>`)
    .join('');
}

function simClockTimeOfDaySec(data = lastData) {
  return (5 * 3600 + (Number(data?.simElapsedSeconds) || 0)) % 86400;
}

function formatClockHMS(todSec) {
  const s = ((Math.floor(todSec) % 86400) + 86400) % 86400;
  return [Math.floor(s / 3600), Math.floor((s % 3600) / 60), s % 60]
    .map(n => String(n).padStart(2, '0'))
    .join(':');
}

function parseDepartureSeconds(value = '') {
  const text = String(value || '').trim();
  const m = text.match(/^(?:(?:\d{4})-(?:0[1-9]|1[0-2])-(?:0[1-9]|[12]\d|3[01]) )?([01]\d|2[0-3]):([0-5]\d)$/);
  if (!m) return null;
  return Number(m[1]) * 3600 + Number(m[2]) * 60;
}

function formatWaitCountdown(diffSec) {
  const s = Math.max(0, Math.floor(diffSec));
  const h = Math.floor(s / 3600);
  const m = Math.floor((s % 3600) / 60);
  const sec = s % 60;
  if (h > 0) return m > 0 ? `${h}g ${m}p` : `${h}g`;
  if (m > 0) return sec > 0 ? `${m}p ${sec}s` : `${m}p`;
  return `${sec}s`;
}

// Animate UI <MotionHighlight /> instances
const opsTabsHighlight = createMotionHighlight($('#opsTabsBar'), '.ops-tab', 'active');
const fleetFilterHighlight = createMotionHighlight($('#fleetFilterBar'), '.filter-pill', 'active');
const dispatchFilterHighlight = createMotionHighlight($('#dispatchFilterBar'), '.dispatch-filter-btn', 'active');
const routesSubTabsHighlight = createMotionHighlight($('#routesSubTabsBar'), '.routes-subtab-btn', 'active');

/* ---------------- Theme Management with Spring Icon Morph ---------------- */
function getInitialTheme() {
  try {
    const saved = localStorage.getItem(THEME_STORAGE_KEY);
    if (saved === 'light' || saved === 'dark') return saved;
  } catch {}
  return window.matchMedia && window.matchMedia('(prefers-color-scheme: light)').matches ? 'light' : 'dark';
}

function applyTheme(theme, persist = false) {
  const normalized = theme === 'light' ? 'light' : 'dark';
  document.documentElement.setAttribute('data-theme', normalized);
  const meta = document.querySelector('meta[name="theme-color"]');
  if (meta) meta.setAttribute('content', normalized === 'light' ? '#f7f7f4' : '#0a0e17');
  const toggleBtn = $('#themeToggle');
  const icon = $('#themeIcon');
  const label = $('#themeLabel');
  if (toggleBtn) {
    toggleBtn.setAttribute('aria-pressed', String(normalized === 'light'));
    toggleBtn.title = normalized === 'light' ? 'Chuyển sang giao diện Tối' : 'Chuyển sang giao diện Sáng';
  }
  if (icon) {
    icon.textContent = normalized === 'light' ? '☾' : '☀';
    if (persist) {
      springAnimate(
        icon,
        (p) => ({ transform: `rotate(${(-75 * (1 - p)).toFixed(1)}deg) scale(${(0.65 + 0.35 * p).toFixed(3)})` }),
        { stiffness: 360, damping: 22 }
      );
    }
  }
  if (label) label.textContent = normalized === 'light' ? 'Tối' : 'Sáng';
  if (persist) {
    try { localStorage.setItem(THEME_STORAGE_KEY, normalized); } catch {}
  }
}

/* ---------------- Segmented Tabs & Directional Spring Panel Slide ---------------- */
function switchOpsTab(tabName) {
  const prevIdx = TAB_ORDER.indexOf(activeOpsTab);
  const nextIdx = TAB_ORDER.indexOf(tabName);
  const direction = nextIdx >= prevIdx ? 1 : -1;
  activeOpsTab = tabName;

  $all('[data-ops-tab]').forEach(btn => {
    const isActive = btn.dataset.opsTab === tabName;
    btn.classList.toggle('active', isActive);
    btn.setAttribute('aria-selected', String(isActive));
  });
  opsTabsHighlight.sync(true);

  $all('.ops-panel').forEach(panel => {
    const isTarget = panel.id === `panel-${tabName}`;
    panel.hidden = !isTarget;
    panel.classList.toggle('active', isTarget);
    if (isTarget) animateTabPanelIn(panel, direction);
  });

  if (tabName === 'fleet') requestAnimationFrame(() => fleetFilterHighlight.sync(false));
  if (tabName === 'routes') {
    syncIncidentLog();
    requestAnimationFrame(() => routesSubTabsHighlight.sync(false));
  }
  if (tabName === 'logs') requestAnimationFrame(() => dispatchFilterHighlight.sync(false));
}

const ROUTES_SUBTAB_ORDER = ['ALL', 'OPERATIONS', 'INCIDENTS', 'CSV'];

function switchRoutesSubTab(subTab) {
  const prevIdx = ROUTES_SUBTAB_ORDER.indexOf(activeRoutesSubTab);
  const nextIdx = ROUTES_SUBTAB_ORDER.indexOf(subTab);
  const direction = nextIdx >= prevIdx ? 1 : -1;
  activeRoutesSubTab = subTab;

  $all('[data-routes-subtab]').forEach(btn => {
    const active = btn.dataset.routesSubtab === subTab;
    btn.classList.toggle('active', active);
    btn.setAttribute('aria-selected', String(active));
  });
  routesSubTabsHighlight.sync(true);

  $all('#panel-routes [data-routes-group]').forEach(block => {
    const visible = subTab === 'ALL' || block.dataset.routesGroup === subTab;
    block.hidden = !visible;
    if (visible && subTab !== 'ALL') animateTabPanelIn(block, direction);
  });

  if (subTab === 'INCIDENTS' || subTab === 'ALL') syncIncidentLog();
}

/* ---------------- Auto-Run & Connection Status ---------------- */
function syncAutoRunUI(enabled) {
  const isOn = Boolean(enabled);
  const btn = $('#autoRunToggle');
  if (btn) {
    btn.classList.toggle('is-on', isOn);
    btn.classList.toggle('is-off', !isOn);
    btn.setAttribute('aria-checked', String(isOn));
  }
  if ($('#autoRunText')) $('#autoRunText').textContent = 'Auto';
}

function syncConnectionState(connected, errMsg = '') {
  const wasConnected = backendConnected;
  backendConnected = connected;
  const badge = $('#connectionBadge');
  if (badge) {
    badge.classList.toggle('ok', connected);
    badge.classList.toggle('error', !connected);
  }
  if ($('#connectionText')) $('#connectionText').textContent = connected ? 'Kết nối ổn định' : 'Mất kết nối backend';

  if (!connected && wasConnected) {
    notifier.enqueue({
      dedupeKey: 'backend-offline',
      severity: 'error',
      icon: '✕',
      label: 'Mất kết nối',
      entity: 'Backend',
      seq: null,
      timestamp: nowClock(),
      message: `Mất kết nối backend${errMsg ? `: ${normalizeBackendMessage(errMsg)}` : ' — đang thử kết nối lại…'}`,
      durationMs: 12000,
      isStepTick: false
    });
  } else if (connected && !wasConnected) {
    notifier.dismissByDedupeKey('backend-offline');
    notifier.enqueue({
      dedupeKey: 'backend-reconnected',
      severity: 'success',
      icon: '✓',
      label: 'Kết nối lại',
      entity: 'Backend',
      seq: null,
      timestamp: nowClock(),
      message: 'Đã kết nối lại backend — tiếp tục đồng bộ sự kiện xử lí.',
      durationMs: 4200,
      isStepTick: false
    });
  }
}

/* ---------------- Dispatch Log & Step Toast Routing ---------------- */
function recordSeenSeq(seqNum) {
  seenEventSeqs.add(seqNum);
  if (seenEventSeqs.size > MAX_SEEN_SEQS) {
    const first = seenEventSeqs.values().next().value;
    if (first !== undefined) seenEventSeqs.delete(first);
  }
}

function buildBackendNotification(ev) {
  const meta = notifier.classifyEvent(ev.type, ev.status);
  const campusLabel = ev.stationId ? stationName(ev.stationId) : '';
  const entity = [ev.tripId, ev.routeId, campusLabel].filter(Boolean).join(' · ');
  return {
    dedupeKey: `ev-${ev.seq}`,
    severity: meta.severity,
    icon: meta.icon,
    label: meta.label,
    entity,
    seq: ev.seq,
    timestamp: ev.timestamp || '',
    message: normalizeBackendMessage(ev.message),
    durationMs: meta.durationMs,
    isStepTick: meta.isStepTick
  };
}

function renderDispatchLogs() {
  const listEl = $('#dispatchLogList');
  const countEl = $('#dispatchLogCount');
  const tabBadgeEl = $('#dispatchTabBadge');
  if (tabBadgeEl) {
    const prev = tabBadgeEl.textContent;
    const next = String(dispatchLogs.length);
    tabBadgeEl.textContent = next;
    if (prev !== next && activeOpsTab === 'logs') requestAnimationFrame(() => opsTabsHighlight.sync(false));
  }
  if (!listEl) return;

  const filtered = dispatchLogs.filter(ev =>
    activeDispatchFilter === 'ALL' || classifyDispatchCategory(ev.type).group === activeDispatchFilter
  );

  if (countEl) {
    countEl.textContent = filtered.length === dispatchLogs.length
      ? `${dispatchLogs.length} sự kiện`
      : `${filtered.length}/${dispatchLogs.length} sự kiện`;
  }

  if (!filtered.length) {
    setHtmlIfChanged(listEl, `<div class="dispatch-log-empty">${
      dispatchLogs.length
        ? 'Không có sự kiện điều phối nào khớp bộ lọc.'
        : 'Đang chờ sự kiện điều phối thực tế từ backend…'
    }</div>`);
    return;
  }

  setHtmlIfChanged(listEl, filtered.map(ev => {
    const cat = classifyDispatchCategory(ev.type);
    const campusLabel = ev.stationId ? stationName(ev.stationId) : '';
    const entity = [ev.tripId, ev.routeId, campusLabel].filter(Boolean).join(' · ');
    const statusLabel = formatDispatchStatus(ev.status);
    return `<article class="dispatch-card ${cat.cls}" data-seq="${esc(ev.seq)}">
      <div class="dispatch-card-top">
        <div class="dispatch-card-tags">
          <span class="dispatch-cat-badge">${cat.icon} ${esc(cat.label)}</span>
          ${entity ? `<span class="dispatch-entity">${esc(entity)}</span>` : ''}
          ${statusLabel ? `<span class="dispatch-status-tag">${esc(statusLabel)}</span>` : ''}
        </div>
        <span class="dispatch-time">#${esc(ev.seq)} · ${esc(ev.timestamp || '--:--:--')}</span>
      </div>
      <div class="dispatch-msg">${esc(normalizeBackendMessage(ev.message))}</div>
    </article>`;
  }).join(''));
}

function addDispatchLogEntry(ev) {
  if (dispatchLogs.some(item => Number(item.seq) === Number(ev.seq))) return;
  dispatchLogs.unshift(ev);
  if (dispatchLogs.length > MAX_DISPATCH_LOGS) dispatchLogs.length = MAX_DISPATCH_LOGS;
}

function routeBackendEvent(ev, isInitialBatch = false) {
  if (ev.type === 'STEP_START') {
    if (!isInitialBatch) notifier.enqueue(buildBackendNotification(ev));
    return;
  }
  addDispatchLogEntry(ev);
  if (!isInitialBatch && (
    ev.type === 'TRAFFIC_REPORTED' ||
    ev.type === 'TRAFFIC_CONGESTED' ||
    ev.type === 'AUTORUN_CHANGED' ||
    ev.type === 'TRIP_CHANGE_APPLIED' ||
    ev.type === 'TRIP_SHIFT_ENDED'
  )) {
    notifier.enqueue(buildBackendNotification(ev));
  }
}

function appendBackendEvents(events, latestSeq = 0) {
  const numericLatest = Number(latestSeq) || 0;
  if (hasInitialLogSync && numericLatest > 0 && numericLatest < lastLogSeq) {
    lastLogSeq = 0;
    seenEventSeqs.clear();
    hasInitialLogSync = false;
    notifier.toast('Backend đã khởi động lại — đồng bộ chuỗi sự kiện mới.', 'info');
  }

  const ordered = [...events].sort((a, b) => (Number(a.seq) || 0) - (Number(b.seq) || 0));
  if (!hasInitialLogSync) {
    hasInitialLogSync = true;
    let lastStepEvent = null;
    for (const ev of ordered) {
      const seqNum = Number(ev.seq) || 0;
      if (seqNum > 0) recordSeenSeq(seqNum);
      if (seqNum > lastLogSeq) lastLogSeq = seqNum;
      if (ev.type === 'STEP_START') lastStepEvent = ev;
      else routeBackendEvent(ev, true);
    }
    if (numericLatest > lastLogSeq) lastLogSeq = numericLatest;
    renderDispatchLogs();
    if (lastStepEvent) notifier.enqueue(buildBackendNotification(lastStepEvent));
    return;
  }

  let dispatchUpdated = false;
  for (const ev of ordered) {
    const seqNum = Number(ev.seq) || 0;
    if (seqNum <= lastLogSeq || seenEventSeqs.has(seqNum)) continue;
    recordSeenSeq(seqNum);
    lastLogSeq = seqNum;
    if (ev.type !== 'STEP_START') dispatchUpdated = true;
    routeBackendEvent(ev, false);
  }
  if (numericLatest > lastLogSeq) lastLogSeq = numericLatest;
  if (dispatchUpdated) renderDispatchLogs();
}

/* ---------------- Persistent Incident Log & CSV Audit ---------------- */
function renderIncidentLog() {
  const all = [...incidentLogItems].sort((a, b) => (Number(b.seq) || 0) - (Number(a.seq) || 0));
  const badge = $('#incidentCountBadge');
  if (badge) animateKpiValue(badge, `${all.length} sự cố`);
  const subBadge = $('#incidentSubTabBadge');
  if (subBadge) {
    const prev = subBadge.textContent;
    const next = String(all.length);
    subBadge.textContent = next;
    if (prev !== next && activeOpsTab === 'routes') requestAnimationFrame(() => routesSubTabsHighlight.sync(false));
  }

  const trafficChips = $('#trafficHistory');
  if (trafficChips) {
    setHtmlIfChanged(trafficChips, all.slice(0, 6).map(t =>
      `<span class="traffic-pill">▲ ${esc(stationName(t.stationId))} (+${esc(t.delayMinutes)} phút)</span>`
    ).join(''));
  }

  const tbody = $('#incidentLogTbody');
  if (!tbody) return;
  if (!all.length) {
    setHtmlIfChanged(tbody, '<tr><td colspan="4" class="csv-audit-empty">Chưa có sự cố kẹt xe nào được ghi nhận.</td></tr>');
    return;
  }

  setHtmlIfChanged(tbody, all.map(item => {
    const trips = Array.isArray(item.affectedTrips) ? item.affectedTrips : [];
    const count = item.affectedCount != null ? item.affectedCount : trips.length;
    const chips = trips.length
      ? trips.map(id => `<span class="incident-trip-chip">${esc(id)}</span>`).join('')
      : '<span class="muted-note">Không có xe</span>';
    return `<tr>
      <td><span class="csv-line-num">#${esc(item.seq)}</span><br><small class="muted-note">${esc(item.timestamp || '—')}</small></td>
      <td><strong>${esc(stationName(item.stationId))}</strong></td>
      <td><span class="delay-badge">+${esc(item.delayMinutes)} phút</span></td>
      <td><strong>${count} chuyến:</strong> ${chips}</td>
    </tr>`;
  }).join(''));
}

async function syncIncidentLog() {
  try {
    const res = await api('/api/traffic/log');
    if (Array.isArray(res.incidents)) {
      incidentLogItems = res.incidents;
      renderIncidentLog();
    }
  } catch {}
}

function renderCsvAuditTable(report) {
  const fileBadge = $('#csvFileNameBadge');
  const validEl = $('#csvValidCount');
  const errEl = $('#csvErrorCount');
  const totalEl = $('#csvTotalCount');
  const tbody = $('#csvAuditTbody');
  if (!tbody) return;

  if (!report) {
    if (validEl) validEl.textContent = '0';
    if (errEl) errEl.textContent = '0';
    if (totalEl) totalEl.textContent = '0';
    tbody.innerHTML = '<tr><td colspan="3" class="csv-audit-empty">Chọn tệp CSV và bấm “Nhập &amp; Kiểm duyệt” để xem kết quả kiểm tra từ backend.</td></tr>';
    return;
  }

  if (fileBadge && report.fileName) {
    fileBadge.textContent = report.fileName;
    fileBadge.classList.add('has-file');
  }

  const imported = Number(report.imported) || 0;
  const errors = Array.isArray(report.errors) ? report.errors : [];
  const skipped = report.skipped != null ? Number(report.skipped) : errors.length;
  const total = imported + skipped;

  if (validEl) animateKpiValue(validEl, String(imported));
  if (errEl) animateKpiValue(errEl, String(skipped));
  if (totalEl) animateKpiValue(totalEl, String(total));

  if (!errors.length) {
    tbody.innerHTML = `<tr><td colspan="3" class="csv-audit-empty ok">✓ Tất cả ${imported} dòng dữ liệu đều hợp lệ — không có dòng nào bị loại bỏ.</td></tr>`;
    return;
  }

  tbody.innerHTML = errors.map(item => `
    <tr>
      <td><span class="csv-line-num">#${esc(item.line)}</span></td>
      <td class="csv-reason-cell">${esc(item.reason || 'Dữ liệu không hợp lệ.')}</td>
      <td class="csv-raw-cell">${esc(item.raw || '(dòng trống)')}</td>
    </tr>`).join('');
}

async function syncBackendLogs() {
  const logData = await api(`/api/logs?since=${lastLogSeq}`);
  if (Array.isArray(logData.events)) appendBackendEvents(logData.events, logData.latestSeq);
  if (Array.isArray(logData.traffic)) {
    incidentLogItems = logData.traffic;
    renderIncidentLog();
  }
  const errs = logData.importErrors || [];
  if (!lastCsvAuditReport && errs.length > 0) {
    renderCsvAuditTable({
      fileName: 'Lịch sử lỗi CSV từ backend',
      imported: 0,
      skipped: errs.length,
      errors: errs
    });
  }
}

/* ---------------- Contextual Object Inspector ---------------- */
function renderInspector(animate = false) {
  const box = $('#objectInspector');
  if (!box || !lastData || !selectedObject) {
    if (box) box.hidden = true;
    return;
  }

  const wasHidden = box.hidden;
  const { kind, id } = selectedObject;

  if (kind === 'bus') {
    const t = lastData.trips.find(x => x.id === id);
    if (!t) { box.hidden = true; return; }
    const meta = statusMeta(t.status);
    setTextIfChanged($('#inspectorKind'), `XE BUÝT · TUYẾN ${t.routeId}`);
    setTextIfChanged($('#inspectorTitle'), `${t.id} · Xe ${t.busId} (${t.plate})`);
    const pendingRow = t.pendingAction === 'DELETE'
      ? `<div class="inspector-row"><span>Chờ về bến</span><strong>Xóa chuyến khi về ${esc(stationName(t.startStation))}</strong></div>`
      : t.pendingAction === 'UPDATE'
        ? `<div class="inspector-row"><span>Chờ về bến</span><strong>Sửa → Xe ${esc(t.pendingBusId)} · ${esc(t.pendingRouteId)} (${esc(t.pendingDepartureTime)}–${esc(t.pendingEndTime)})</strong></div>`
        : '';
    setHtmlIfChanged($('#inspectorBody'), `
      <div class="inspector-row"><span>Trạng thái</span><strong>${meta.icon} ${esc(meta.label)}</strong></div>
      <div class="inspector-row"><span>Khung giờ</span><strong>${esc(t.departureTime)} – ${esc(t.endTime || '21:00')} (Bến ${esc(stationName(t.startStation))})</strong></div>
      <div class="inspector-row"><span>Hành trình</span><strong>${esc(stationName(t.currentStation))} → ${esc(stationName(t.nextStation))}</strong></div>
      <div class="inspector-row"><span>Hành khách / Trống</span><strong>${t.passengers} khách · ${t.freeSeats}/${t.capacity} trống</strong></div>
      <div class="inspector-row"><span>ETA kế tiếp</span><strong>${t.nextEtaMinutes >= 0 ? `${t.nextEtaMinutes} phút` : '—'} (${t.completedLaps || 0} vòng)</strong></div>
      ${pendingRow}`);
    setHtmlIfChanged($('#inspectorActions'), `
      ${t.status === 'SCHEDULED' ? `<button type="button" class="btn-primary btn-mini" data-ins-start="${esc(t.id)}">Khởi động</button>` : ''}
      ${(t.status === 'MOVING' || t.status === 'CONGESTED') ? `<button type="button" class="btn-primary btn-mini" data-ins-arrive="${esc(t.id)}">Đến cơ sở kế</button>` : ''}
      <button type="button" class="btn-subtle btn-mini" data-ins-edit="${esc(t.id)}">Sửa chuyến</button>
      <button type="button" class="btn-subtle btn-mini" data-ins-tab="fleet">Xem trong Đội xe</button>`);
    box.hidden = false;
  } else if (kind === 'station') {
    const s = lastData.stations.find(x => x.id === id);
    if (!s) { box.hidden = true; return; }
    const inbound = lastData.trips.filter(t => t.nextStation === s.id);
    setTextIfChanged($('#inspectorKind'), `ĐỊA ĐIỂM ${SCHOOL_DISPLAY_NAME.toUpperCase()}`);
    setTextIfChanged($('#inspectorTitle'), stationName(s.id));
    setHtmlIfChanged($('#inspectorBody'), `
      <div class="inspector-row"><span>Đang chờ tại cơ sở</span><strong>${s.waiting.length} hành khách</strong></div>
      <div class="inspector-row"><span>Xe đang hướng tới</span><strong>${inbound.length ? inbound.map(t => esc(t.id)).join(', ') : 'Chưa có'}</strong></div>
      <div class="inspector-row"><span>Khu vực</span><strong>${esc(normalizeBackendMessage(s.campus || 'Khuôn viên nội bộ'))}</strong></div>`);
    setHtmlIfChanged($('#inspectorActions'), `
      <button type="button" class="btn-primary btn-mini" data-ins-reg="${esc(s.id)}">Đăng ký chờ tại đây</button>
      <button type="button" class="btn-danger btn-mini" data-ins-traffic="${esc(s.id)}">Báo kẹt xe</button>`);
    box.hidden = false;
  } else if (kind === 'route') {
    const r = lastData.routes.find(x => x.id === id);
    if (!r) { box.hidden = true; return; }
    const rTrips = lastData.trips.filter(t => t.routeId === r.id);
    const jamCount = rTrips.filter(t => t.status === 'CONGESTED').length;
    setTextIfChanged($('#inspectorKind'), `TUYẾN VÒNG KÍN · ${r.id}`);
    setTextIfChanged($('#inspectorTitle'), normalizeBackendMessage(r.name));
    setHtmlIfChanged($('#inspectorBody'), `
      <div class="inspector-row"><span>Lộ trình</span><strong>${esc((r.stops || []).map(stationName).join(' → '))}</strong></div>
      <div class="inspector-row"><span>Đội xe trên tuyến</span><strong>${rTrips.length} xe (${jamCount > 0 ? `${jamCount} đang kẹt` : 'ổn định'})</strong></div>`);
    setHtmlIfChanged($('#inspectorActions'), `
      ${rTrips.map(t => `<button type="button" class="btn-subtle btn-mini" data-ins-bus="${esc(t.id)}">${esc(t.id)}</button>`).join('')}
      <button type="button" class="btn-subtle btn-mini" data-ins-tab="routes">Mở tab Tuyến</button>`);
    box.hidden = false;
  } else if (kind === 'depot') {
    const depot = BUS_DEPOTS.find(d => d.id === id);
    if (!depot) { box.hidden = true; return; }
    const points = new Map(lastData.stations.map(s => [s.id, projectStation(s)]));
    const routes = lastData.routes.filter(r => getDepotForRoute(r, points).id === id);
    setTextIfChanged($('#inspectorKind'), 'NHÀ XE ĐIỀU PHỐI');
    setTextIfChanged($('#inspectorTitle'), depot.label);
    setHtmlIfChanged($('#inspectorBody'), `<div class="inspector-row"><span>Các tuyến xuất phát</span><strong>${routes.map(r => r.id).join(', ') || '—'}</strong></div>`);
    setHtmlIfChanged($('#inspectorActions'), `<button type="button" class="btn-subtle btn-mini" data-ins-tab="routes">Xem lộ trình tuyến</button>`);
    box.hidden = false;
  }

  if ((wasHidden || animate) && !box.hidden) springPopIn(box, 10);
}

function selectObject(kind, id) {
  selectedObject = { kind, id };
  renderInspector(true);
  if (lastData) {
    renderFleetList(lastData);
    renderMap(lastData, { selectedObject, mapLayerVisibility, camera });
  }
}

/* ---------------- Fleet, Campuses & Summary Rendering ---------------- */
function createFleetRowCard(tripId) {
  const card = document.createElement('div');
  card.className = 'fleet-row-card';
  card.dataset.fleetRow = tripId;
  card.tabIndex = 0;
  card.setAttribute('role', 'button');
  card.innerHTML = `
    <div class="frc-top">
      <div class="frc-title">
        <strong data-f="id"></strong>
        <span class="frc-route-tag" data-f="route"></span>
        <span class="muted-note" data-f="bus"></span>
      </div>
      <span class="status-badge" data-f="status"></span>
    </div>
    <div class="frc-mid">
      <span data-f="leg"></span>
      <span><span data-f="pax"></span> · <b data-f="seats"></b> trống</span>
    </div>
    <div class="progress-mini" data-f="progressWrap"><i data-f="progressBar"></i></div>
    <div class="frc-pending" data-f="pending" hidden></div>
    <div class="frc-bottom">
      <span data-f="timing"></span>
      <div class="frc-actions">
        <button type="button" class="btn-subtle btn-mini" data-edit="${esc(tripId)}">Sửa</button>
        <button type="button" class="btn-subtle btn-mini btn-delete-trip" data-delete="${esc(tripId)}">Xóa</button>
      </div>
    </div>`;
  card._refs = {
    id: card.querySelector('[data-f="id"]'),
    route: card.querySelector('[data-f="route"]'),
    bus: card.querySelector('[data-f="bus"]'),
    status: card.querySelector('[data-f="status"]'),
    leg: card.querySelector('[data-f="leg"]'),
    pax: card.querySelector('[data-f="pax"]'),
    seats: card.querySelector('[data-f="seats"]'),
    progressWrap: card.querySelector('[data-f="progressWrap"]'),
    progressBar: card.querySelector('[data-f="progressBar"]'),
    pending: card.querySelector('[data-f="pending"]'),
    timing: card.querySelector('[data-f="timing"]')
  };
  return card;
}

function updateFleetRowCard(card, t, selected, data) {
  const r = card._refs;
  const meta = statusMeta(t.status);
  const progressPct = (t.status === 'MOVING' || t.status === 'CONGESTED') ? Math.round((t.segmentProgress || 0) * 100) : 0;
  const clockSec = simClockTimeOfDaySec(data);
  const depSec = parseDepartureSeconds(t.departureTime);
  const endSec = parseDepartureSeconds(t.endTime || '21:00');
  let timing;
  if (t.status === 'SCHEDULED') {
    if (endSec != null && clockSec >= endSec) {
      timing = `Hết ca (${t.departureTime}–${t.endTime || '21:00'})`;
    } else if (depSec != null && depSec > clockSec) {
      timing = `Chờ khởi hành ${t.departureTime}–${t.endTime || '21:00'} (còn ${formatWaitCountdown(depSec - clockSec)})`;
    } else {
      timing = `Chưa khởi hành (${t.departureTime}–${t.endTime || '21:00'})`;
    }
  } else if (endSec != null && clockSec >= endSec) {
    timing = `Đang về bến hết ca (${t.endTime}) · đến ${stationName(t.nextStation)}`;
  } else if (t.status === 'MOVING' || t.status === 'CONGESTED') {
    timing = `Còn ${t.secondsToNextStop}s đến ${stationName(t.nextStation)} · ETA ${t.nextEtaMinutes >= 0 ? `${t.nextEtaMinutes}p` : '—'}`;
  } else {
    timing = `Dừng đón còn ${t.dwellRemaining}s`;
  }

  card.classList.toggle('selected', selected);
  setTextIfChanged(r.id, t.id);
  setTextIfChanged(r.route, t.routeId);
  setTextIfChanged(r.bus, `Xe ${t.busId} · ${t.plate}`);
  const statusCls = `status-badge ${t.status}`;
  if (r.status.className !== statusCls) r.status.className = statusCls;
  setTextIfChanged(r.status, `${meta.icon} ${meta.label}`);
  setTextIfChanged(r.leg, `${stationName(t.currentStation)} → ${stationName(t.nextStation)}`);
  setTextIfChanged(r.pax, `${t.passengers} khách`);
  setTextIfChanged(r.seats, `${t.freeSeats}/${t.capacity}`);
  r.progressWrap.classList.toggle('traffic', t.status === 'CONGESTED');
  const nextWidth = `${progressPct}%`;
  if (r.progressBar.style.width !== nextWidth) r.progressBar.style.width = nextWidth;

  if (t.pendingAction === 'DELETE') {
    r.pending.hidden = false;
    r.pending.className = 'frc-pending is-delete';
    setTextIfChanged(r.pending, `◷ Đang chờ xóa chuyến khi xe về bến (${stationName(t.startStation)})`);
  } else if (t.pendingAction === 'UPDATE') {
    r.pending.hidden = false;
    r.pending.className = 'frc-pending';
    setTextIfChanged(r.pending, `◷ Chờ áp dụng sửa khi về bến (${stationName(t.startStation)}): Xe ${t.pendingBusId} · ${t.pendingRouteId} · ${t.pendingDepartureTime}–${t.pendingEndTime}`);
  } else {
    r.pending.hidden = true;
  }

  setTextIfChanged(r.timing, `${timing} · ${t.completedLaps || 0} vòng`);
}

function renderFleetList(data) {
  const container = $('#fleetList');
  if (!container) return;
  const q = fleetSearchQuery.trim().toLocaleLowerCase('vi');
  const filtered = data.trips.filter(t => {
    if (activeFleetFilter !== 'ALL') {
      if (activeFleetFilter === 'CONGESTED') {
        if (t.status !== 'CONGESTED') return false;
      } else if (t.status !== activeFleetFilter) return false;
    }
    if (!q) return true;
    return [t.fleetNumber, t.id, t.plate, t.routeId, stationName(t.currentStation), stationName(t.nextStation)]
      .some(v => String(v || '').toLocaleLowerCase('vi').includes(q));
  });

  if (!filtered.length) {
    if (container.children.length !== 1 || !container.firstElementChild.classList.contains('empty-state')) {
      container.innerHTML = '<div class="empty-state">Không có xe nào phù hợp bộ lọc.</div>';
    }
    return;
  }

  const existing = new Map();
  for (const child of [...container.children]) {
    const id = child.dataset?.fleetRow;
    if (id && child._refs) existing.set(id, child);
    else child.remove();
  }

  const keepIds = new Set(filtered.map(t => t.id));
  for (const [id, node] of existing.entries()) {
    if (!keepIds.has(id)) {
      node.remove();
      existing.delete(id);
    }
  }

  filtered.forEach((t, idx) => {
    const selected = selectedObject?.kind === 'bus' && selectedObject.id === t.id;
    let card = existing.get(t.id);
    if (!card) card = createFleetRowCard(t.id);
    updateFleetRowCard(card, t, selected, data);
    if (container.children[idx] !== card) {
      container.insertBefore(card, container.children[idx] || null);
    }
  });
}

function createCampusCard(stationId) {
  const card = document.createElement('div');
  card.className = 'campus-card';
  card.dataset.campusCard = stationId;
  card.innerHTML = `
    <div class="campus-card-head" data-select-station="${esc(stationId)}">
      <strong data-c="name"></strong>
      <span class="campus-count" data-c="count"></span>
    </div>
    <div data-c="body"></div>`;
  card._refs = {
    name: card.querySelector('[data-c="name"]'),
    count: card.querySelector('[data-c="count"]'),
    body: card.querySelector('[data-c="body"]')
  };
  return card;
}

function renderStationQueues(data) {
  const container = $('#stationBoard');
  if (!container) return;
  const q = campusSearchQuery.trim().toLocaleLowerCase('vi');
  const stations = data.stations.filter(s => campusFilterId === 'ALL' || s.id === campusFilterId);

  const existing = new Map();
  for (const child of [...container.children]) {
    const id = child.dataset?.campusCard;
    if (id && child._refs) existing.set(id, child);
    else child.remove();
  }

  const keepIds = new Set(stations.map(s => s.id));
  for (const [id, node] of existing.entries()) {
    if (!keepIds.has(id)) {
      node.remove();
      existing.delete(id);
    }
  }

  stations.forEach((s, idx) => {
    const waiting = s.waiting.filter(w => {
      if (!q) return true;
      return [w.personId, w.name, w.assignedTripId, stationName(w.destination)]
        .some(v => String(v || '').toLocaleLowerCase('vi').includes(q));
    });
    let card = existing.get(s.id);
    if (!card) card = createCampusCard(s.id);
    setTextIfChanged(card._refs.name, stationName(s.id));
    setTextIfChanged(card._refs.count, `${s.waiting.length} đang chờ`);
    const bodyHtml = waiting.length
      ? `<div class="queue-chips">${waiting.map(w => `
          <span class="queue-chip">
            <b>${esc(w.personId)}</b> · ${esc(w.name)} · ưu tiên ${w.priority}${w.boost ? ` (gốc ${w.basePriority}, tăng ${w.boost})` : ''} · ${esc(w.assignedTripId || 'Chờ phân công')} → ${esc(stationName(w.destination))}
            <button type="button" class="queue-cancel-btn" data-cancel-person="${esc(w.personId)}" title="Hủy lượt chờ">✕</button>
          </span>`).join('')}</div>`
      : `<span class="no-queue">${q ? 'Không có hành khách khớp từ khóa.' : 'Không có hành khách đang chờ.'}</span>`;
    setHtmlIfChanged(card._refs.body, bodyHtml);
    if (container.children[idx] !== card) {
      container.insertBefore(card, container.children[idx] || null);
    }
  });
}

function render(data) {
  lastData = data;
  syncAutoRunUI(data.automatic === true);
  const total = 5 * 3600 + (Number(data.simElapsedSeconds) || 0);
  const clock = [Math.floor(total / 3600) % 24, Math.floor(total / 60) % 60, total % 60].map(n => String(n).padStart(2, "0")).join(":");
  $("#simClock").textContent = clock;
  $("#simClockDay").textContent = `Ngày ${Math.floor(total / 86400) + 1} · ${data.automatic ? "Đang chạy" : "Tạm dừng"}`;

  const moving = data.trips.filter(t => t.status === 'MOVING').length;
  const stopped = data.trips.filter(t => t.status === 'STOPPED' || t.status === 'ARRIVED').length;
  const congested = data.trips.filter(t => t.status === 'CONGESTED').length;
  const etaDelayed = data.trips.filter(t => t.status !== 'CONGESTED' && t.trafficAffected).length;
  const freeSeatsSum = data.trips.reduce((acc, t) => acc + (Number(t.freeSeats) || 0), 0);

  animateKpiValue($('#summaryFleet'), `${data.trips.length} xe`);
  animateKpiValue($('#summaryFleetBreak'), `${moving} chạy · ${stopped} dừng · ${congested} kẹt`);
  $('#summaryNetwork').textContent = `${data.routes.length} tuyến · ${data.stations.length} cơ sở`;
  animateKpiValue($('#summaryPassengers'), `${data.onboardCount} trên xe · ${data.waitingCount} chờ`);
  animateKpiValue($('#summarySeats'), `${freeSeatsSum} ghế trống`);
  animateKpiValue($('#summaryTraffic'), String(data.trafficCount));
  $('#summaryTrafficState').textContent = congested > 0
    ? `${congested} xe đang kẹt${etaDelayed > 0 ? ` · ${etaDelayed} xe cộng ETA` : ''}`
    : (etaDelayed > 0 ? `${etaDelayed} xe cộng ETA đoạn tới` : 'Mạng thông thoáng');

  const alertDot = $('#alertPillDot');
  const alertText = $('#alertPillText');
  if (alertDot && alertText) {
    const hasAlert = congested > 0 || etaDelayed > 0;
    alertDot.className = `alert-pill-dot ${hasAlert ? 'danger' : 'ok'}`;
    alertText.textContent = congested > 0
      ? `${congested} xe đang kẹt trên đoạn sự cố${etaDelayed > 0 ? ` (+${etaDelayed} xe cộng ETA)` : ''}`
      : (etaDelayed > 0 ? `Đoạn sự cố phía trước (${etaDelayed} xe đã cộng ETA)` : 'Mạng tuyến vận hành ổn định');
  }

  const stationOpts = data.stations.map(s => `<option value="${esc(s.id)}">${esc(stationName(s.id))}</option>`).join('');
  ['#stationSelect', '#destinationSelect', '#trafficStationSelect'].forEach(sel => {
    const select = $(sel);
    if (select && document.activeElement !== select) updateSelectOptionsPreservingSelection(select, stationOpts);
  });
  const campusFilterSelect = $('#campusFilterSelect');
  if (campusFilterSelect && document.activeElement !== campusFilterSelect) {
    updateSelectOptionsPreservingSelection(
      campusFilterSelect,
      `<option value="ALL">Tất cả ${data.stations.length} cơ sở</option>${stationOpts}`
    );
  }

  const routeOpts = buildRouteOptions(data);
  const busSelect = $('#busSelect');
  if (busSelect && document.activeElement !== busSelect) {
    updateSelectOptionsPreservingSelection(busSelect, buildBusOptions(data, '', true));
  }
  const routeSelect = $('#routeSelect');
  if (routeSelect && document.activeElement !== routeSelect) {
    updateSelectOptionsPreservingSelection(routeSelect, routeOpts);
  }

  const editModalOpen = Boolean($('#editTripModal') && !$('#editTripModal').hidden);
  if (editModalOpen) {
    const editBusSelect = $('#editBusSelect');
    const editRouteSelect = $('#editRouteSelect');
    if (editBusSelect && document.activeElement !== editBusSelect) {
      updateSelectOptionsPreservingSelection(editBusSelect, buildBusOptions(data, $('#editTripId').value, false));
    }
    if (editRouteSelect && document.activeElement !== editRouteSelect) {
      updateSelectOptionsPreservingSelection(editRouteSelect, routeOpts);
    }
    syncEditModalClockState();
  }

  const modeSelect = $('#modeSelect');
  if (modeSelect && document.activeElement !== modeSelect && modeSelect.value !== data.mode) {
    modeSelect.value = data.mode;
  }

  renderFleetList(data);
  renderStationQueues(data);
  renderMap(data, { selectedObject, mapLayerVisibility, camera });
  renderInspector(false);
}

/* ---------------- Refresh & API Actions ---------------- */
async function refresh() {
  if (isRefreshing) return;
  isRefreshing = true;
  try {
    const d = await api('/api/dashboard');
    syncConnectionState(true);
    render(d);
    await syncBackendLogs();
  } catch (e) {
    console.error(e);
    syncConnectionState(false, e.message);
  } finally {
    isRefreshing = false;
  }
}

async function submitForm(form, endpoint, successArea, validator) {
  const data = Object.fromEntries(new FormData(form).entries());
  if (validator) {
    const validationError = validator(data);
    if (validationError) {
      notifier.toast(validationError, 'error');
      if (successArea && $(successArea)) $(successArea).textContent = validationError;
      return;
    }
  }
  try {
    const r = await api(endpoint, data);
    syncConnectionState(true);
    if (r.dashboard) render(r.dashboard);
    await syncBackendLogs();
    if (endpoint === '/api/traffic') await syncIncidentLog();
    const cleanMsg = normalizeBackendMessage(r.message);
    notifier.toast(cleanMsg, endpoint === '/api/traffic' ? 'warning' : 'success');
    if (successArea && $(successArea)) $(successArea).textContent = cleanMsg;
    const keepStation = form.id === 'registerForm' ? form.elements.stationId.value : null;
    form.reset();
    if (keepStation && form.elements.stationId) form.elements.stationId.value = keepStation;
  } catch (e) {
    const cleanErr = normalizeBackendMessage(e.message);
    notifier.toast(cleanErr, 'error');
    if (successArea && $(successArea)) $(successArea).textContent = cleanErr;
  }
}

function syncEditModalClockState() {
  const tripId = $('#editTripId')?.value;
  const busId = $('#editBusSelect')?.value;
  const trip = lastData?.trips?.find(t => t.id === tripId);
  const bus = lastData?.buses?.find(b => b.id === busId);
  if (!trip) return;

  const onboard = Number(trip.passengers) || 0;
  const clockSec = simClockTimeOfDaySec(lastData);
  const clockStr = formatClockHMS(clockSec);
  const depText = String($('#editDepartureTime')?.value || '').trim();
  const endText = String($('#editEndTime')?.value || '').trim();
  const depSec = parseDepartureSeconds(depText);
  const endSec = parseDepartureSeconds(endText);
  const deferred = isTripDeferredByClock(trip, lastData);
  const outsideNewWindow = (depSec != null && depSec > clockSec) || (endSec != null && clockSec >= endSec);

  if (bus && $('#editFreeSeats')) {
    const cap = Number(bus.capacity) || 0;
    $('#editFreeSeats').value = (!deferred && outsideNewWindow) ? cap : Math.max(0, cap - onboard);
  }

  const hintEl = $('#editModalHint');
  if (!hintEl) return;
  hintEl.hidden = false;
  if (deferred) {
    const depotLabel = stationName(trip.startStation);
    setTextIfChanged(
      hintEl,
      `Đồng hồ hệ thống: ${clockStr} · Chuyến đang vận hành trong ca (${trip.departureTime}–${trip.endTime || '21:00'}) — thay đổi sẽ được áp dụng khi xe về bến (${depotLabel}).`
    );
  } else if (outsideNewWindow) {
    if (depSec != null && depSec > clockSec) {
      if (trip.status !== 'SCHEDULED' && onboard > 0) {
        setTextIfChanged(hintEl, `Đồng hồ hệ thống: ${clockStr} · Chưa tới ${depText} — lưu sẽ chuyển chuyến về CHỜ CHẠY và đưa ${onboard} hành khách về hàng chờ.`);
      } else if (trip.status !== 'SCHEDULED') {
        setTextIfChanged(hintEl, `Đồng hồ hệ thống: ${clockStr} · Chưa tới ${depText} — lưu sẽ chuyển chuyến về CHỜ CHẠY đến ${depText}.`);
      } else {
        setTextIfChanged(hintEl, `Đồng hồ hệ thống: ${clockStr} · Chuyến sẽ chờ và tự khởi hành đúng ${depText} (còn ${formatWaitCountdown(depSec - clockSec)}).`);
      }
    } else {
      setTextIfChanged(hintEl, `Đồng hồ hệ thống: ${clockStr} · Đã qua giờ kết thúc ${endText} — chuyến sẽ ở trạng thái hết ca (CHỜ CHẠY).`);
    }
  } else if (depSec != null && trip.status === 'SCHEDULED') {
    setTextIfChanged(hintEl, `Đồng hồ hệ thống: ${clockStr} · Trong khung ${depText}–${endText || '21:00'} — lưu sẽ cho chuyến tự động khởi hành ngay.`);
  } else {
    setTextIfChanged(
      hintEl,
      onboard > 0
        ? `Đồng hồ hệ thống: ${clockStr} · Chuyến tiếp tục chạy (${onboard} hành khách trên xe, ghế trống tính tự động).`
        : `Đồng hồ hệ thống: ${clockStr} · Số ghế trống được tự động tính theo sức chứa xe đang chọn.`
    );
  }
}

function openEditModal(trip) {
  $('#editTripId').value = trip.id;
  $('#editTripTitle').textContent = `Cập nhật chuyến ${trip.id}`;
  const editBusSelect = $('#editBusSelect');
  const editRouteSelect = $('#editRouteSelect');
  const usePending = trip.pendingAction === 'UPDATE';
  updateSelectOptionsPreservingSelection(editBusSelect, buildBusOptions(lastData, trip.id, false));
  editBusSelect.value = usePending && trip.pendingBusId ? trip.pendingBusId : trip.busId;
  updateSelectOptionsPreservingSelection(editRouteSelect, buildRouteOptions(lastData));
  editRouteSelect.value = usePending && trip.pendingRouteId ? trip.pendingRouteId : trip.routeId;
  $('#editDepartureTime').value = usePending && trip.pendingDepartureTime ? trip.pendingDepartureTime : trip.departureTime;
  if ($('#editEndTime')) {
    $('#editEndTime').value = usePending && trip.pendingEndTime ? trip.pendingEndTime : (trip.endTime || '21:00');
  }
  $('#editFreeSeats').value = trip.freeSeats;
  syncEditModalClockState();
  $('#editTripModal').hidden = false;
  springPopIn($('#editTripModal .modal-dialog'), 12);
}

function closeEditModal() {
  const modal = $('#editTripModal');
  if (!modal || modal.hidden) return;
  springDialogClose(modal, modal.querySelector('.modal-dialog'));
}

async function runCsvImport(file) {
  if (!file) {
    notifier.toast('Hãy chọn tệp CSV trước.', 'warning');
    return;
  }
  lastSelectedCsvFile = file;
  if ($('#csvFileNameBadge')) {
    $('#csvFileNameBadge').textContent = file.name;
    $('#csvFileNameBadge').classList.add('has-file');
  }
  if ($('#reloadCsvBtn')) $('#reloadCsvBtn').disabled = false;

  try {
    const csv = await file.text();
    if (!csv.trim()) {
      notifier.toast('Tệp CSV đang trống, không có dữ liệu để kiểm duyệt.', 'error');
      return;
    }
    const r = await api('/api/import', { csv });
    if (r.dashboard) render(r.dashboard);
    const report = r.importReport || { imported: 0, skipped: 0, errors: [] };
    lastCsvAuditReport = {
      fileName: file.name,
      imported: report.imported,
      skipped: report.skipped,
      errors: Array.isArray(report.errors) ? report.errors : []
    };
    renderCsvAuditTable(lastCsvAuditReport);
    await syncBackendLogs();
    $('#importMessage').textContent = normalizeBackendMessage(r.message);
    notifier.toast(r.message, report.skipped > 0 ? 'warning' : 'success');
  } catch (e) {
    $('#importMessage').textContent = normalizeBackendMessage(e.message);
    notifier.toast(e.message, 'error');
  }
}

/* ---------------- Event Listeners ---------------- */
bindConfirmModal();
attachSpringButtons(document);

$('#themeToggle').addEventListener('click', () => {
  const current = document.documentElement.getAttribute('data-theme') === 'light' ? 'light' : 'dark';
  applyTheme(current === 'light' ? 'dark' : 'light', true);
});

$all('[data-ops-tab]').forEach(btn => {
  btn.addEventListener('click', () => switchOpsTab(btn.dataset.opsTab));
});

$all('[data-routes-subtab]').forEach(btn => {
  btn.addEventListener('click', () => switchRoutesSubTab(btn.dataset.routesSubtab));
});

$('#autoRunToggle').addEventListener('click', async () => {
  if (isTogglingAutoRun) return;
  isTogglingAutoRun = true;
  const current = lastData ? Boolean(lastData.automatic) : ($('#autoRunToggle').getAttribute('aria-checked') === 'true');
  try {
    const r = await api('/api/autorun', { enabled: String(!current) });
    syncConnectionState(true);
    if (r.dashboard) render(r.dashboard);
    await syncBackendLogs();
  } catch (e) {
    syncConnectionState(false, e.message);
    notifier.toast(`Không thể đổi chế độ tự động chạy: ${e.message}`, 'error');
  } finally {
    isTogglingAutoRun = false;
  }
});

const demoHints = {
  normal: 'Nạp lại dữ liệu mẫu ban đầu.',
  priority: 'Trạm B: 4 khách, CX-01 còn 2 ghế. Chọn Priority hoặc FIFO trước khi tua 30 giây để so sánh.',
  starvation: 'Trạm B: CX-01 còn 2 ghế, CX-02 còn 1 ghế. Tua 30 giây để xem tăng ưu tiên, sau đó tua từng 5 giây đến khi CX-02 đón khách.'
};
$('#demoScenario').addEventListener('change', () => { $('#demoHint').textContent = demoHints[$('#demoScenario').value]; });
$('#loadDemoScenario').addEventListener('click', async () => {
  if (!await confirmAction({title: 'Nạp kịch bản demo?', message: 'Thao tác này thay thế phiên mô phỏng hiện tại, kể cả dữ liệu SQLite. Hãy sao lưu nếu cần.', confirmLabel: 'Nạp kịch bản', danger: true})) return;
  const btn = $('#loadDemoScenario'); btn.disabled = true;
  try {
    await api('/api/scenario', {scenario: $('#demoScenario').value});
    location.reload();
  } catch(e) { notifier.toast(e.message, 'error'); btn.disabled = false; }
});

$('#stepSimBtn').addEventListener('click', async () => {
  const btn = $('#stepSimBtn');
  if (btn.disabled) return;
  btn.disabled = true;
  try {
    const r = await api('/api/tick', { seconds: $('#simStep').value });
    syncConnectionState(true);
    if (r.dashboard) render(r.dashboard);
    await syncBackendLogs();
  } catch (e) {
    notifier.toast(e.message, 'error');
  } finally { btn.disabled = false; }
});

$('#notifToggleBtn').addEventListener('click', () => notifier.toggleEnabled());
$('#clearQueueBtn').addEventListener('click', () => notifier.clearAll());

$('#clearDispatchLogBtn').addEventListener('click', () => {
  dispatchLogs = [];
  renderDispatchLogs();
  notifier.toast('Đã xóa danh sách nhật ký điều phối đang hiển thị.', 'info');
});

$('#collapseDispatchLogBtn')?.addEventListener('click', () => {
  dispatchLogCollapsed = !dispatchLogCollapsed;
  $('#dispatchLogPanel')?.classList.toggle('collapsed', dispatchLogCollapsed);
  $('#collapseDispatchLogBtn')?.setAttribute('aria-expanded', String(!dispatchLogCollapsed));
  if ($('#collapseDispatchLogBtn')) $('#collapseDispatchLogBtn').textContent = dispatchLogCollapsed ? '▸ Mở rộng' : '▾ Thu gọn';
  if (!dispatchLogCollapsed) requestAnimationFrame(() => dispatchFilterHighlight.sync(false));
});

$all('[data-dispatch-filter]').forEach(btn => {
  btn.addEventListener('click', () => {
    activeDispatchFilter = btn.dataset.dispatchFilter;
    $all('[data-dispatch-filter]').forEach(b => {
      const active = b === btn;
      b.classList.toggle('active', active);
      b.setAttribute('aria-selected', String(active));
    });
    dispatchFilterHighlight.sync(true);
    renderDispatchLogs();
  });
});

$('#fleetSearchInput').addEventListener('input', e => {
  fleetSearchQuery = e.target.value;
  if (lastData) renderFleetList(lastData);
});
$all('[data-fleet-filter]').forEach(btn => {
  btn.addEventListener('click', () => {
    activeFleetFilter = btn.dataset.fleetFilter;
    $all('[data-fleet-filter]').forEach(b => b.classList.toggle('active', b === btn));
    fleetFilterHighlight.sync(true);
    if (lastData) renderFleetList(lastData);
  });
});

$('#campusSearchInput').addEventListener('input', e => {
  campusSearchQuery = e.target.value;
  if (lastData) renderStationQueues(lastData);
});
$('#campusFilterSelect').addEventListener('change', e => {
  campusFilterId = e.target.value;
  if (lastData) renderStationQueues(lastData);
});

$('#refreshIncidentLogBtn')?.addEventListener('click', async () => {
  await syncIncidentLog();
  notifier.toast('Đã làm mới nhật ký sự cố từ SQLite.', 'info');
});

$('#fleetList').addEventListener('click', async e => {
  const editBtn = e.target.closest('[data-edit]');
  if (editBtn) {
    e.stopPropagation();
    const t = lastData?.trips?.find(x => x.id === editBtn.dataset.edit);
    if (t) openEditModal(t);
    return;
  }
  const delBtn = e.target.closest('[data-delete]');
  if (delBtn) {
    e.stopPropagation();
    const tripId = delBtn.dataset.delete;
    const trip = lastData?.trips?.find(x => x.id === tripId);
    const deferred = isTripDeferredByClock(trip, lastData);
    const msg = deferred
      ? `Chuyến ${tripId} đang vận hành trong ca (${trip.departureTime}–${trip.endTime || '21:00'}). Yêu cầu xóa sẽ được áp dụng khi xe về bến (${stationName(trip.startStation)}) và xe sẽ ngừng đón thêm khách mới.`
      : `Hành khách đang chờ chuyến ${tripId} sẽ được tự động phân công sang chuyến phù hợp khác.`;
    const ok = await confirmAction({
      title: `Xóa chuyến xe ${tripId}?`,
      message: msg,
      confirmLabel: deferred ? 'Hẹn xóa khi về bến' : 'Xóa chuyến',
      danger: true
    });
    if (!ok) return;
    try {
      const r = await api('/api/trip/delete', { tripId });
      render(r.dashboard);
      await syncBackendLogs();
      notifier.toast(r.message, r.deferred ? 'warning' : 'success');
    } catch (err) {
      notifier.toast(err.message, 'error');
    }
    return;
  }
  const row = e.target.closest('[data-fleet-row]');
  if (row) selectObject('bus', row.dataset.fleetRow);
});

$('#stationBoard').addEventListener('click', async e => {
  const cancelBtn = e.target.closest('[data-cancel-person]');
  if (cancelBtn) {
    const personId = cancelBtn.dataset.cancelPerson;
    const ok = await confirmAction({
      title: `Hủy lượt chờ của ${personId}?`,
      message: 'Hành khách này sẽ được đưa ra khỏi hàng đợi tại cơ sở hiện tại.',
      confirmLabel: 'Hủy lượt chờ',
      danger: true
    });
    if (!ok) return;
    try {
      const r = await api('/api/cancel', { personId });
      render(r.dashboard);
      notifier.toast(r.message, 'success');
    } catch (err) {
      notifier.toast(err.message, 'error');
    }
    return;
  }
  const head = e.target.closest('[data-select-station]');
  if (head) selectObject('station', head.dataset.selectStation);
});

$('#routeItineraryGrid').addEventListener('click', e => {
  const busBtn = e.target.closest('[data-select-bus]');
  if (busBtn) { e.stopPropagation(); selectObject('bus', busBtn.dataset.selectBus); return; }
  const routeCard = e.target.closest('[data-select-route]');
  if (routeCard) selectObject('route', routeCard.dataset.selectRoute);
});

$('#closeInspectorBtn').addEventListener('click', () => {
  selectedObject = null;
  renderInspector(false);
  if (lastData) {
    renderFleetList(lastData);
    renderMap(lastData, { selectedObject, mapLayerVisibility, camera });
  }
});

$('#objectInspector').addEventListener('click', async e => {
  const startBtn = e.target.closest('[data-ins-start]');
  if (startBtn) {
    try {
      const r = await api('/api/start', { tripId: startBtn.dataset.insStart });
      if (r.dashboard) render(r.dashboard);
      await syncBackendLogs();
    } catch (err) { notifier.toast(err.message, 'error'); }
    return;
  }
  const arriveBtn = e.target.closest('[data-ins-arrive]');
  if (arriveBtn) {
    try {
      const r = await api('/api/arrive-next', { tripId: arriveBtn.dataset.insArrive });
      if (r.dashboard) render(r.dashboard);
      await syncBackendLogs();
    } catch (err) { notifier.toast(err.message, 'error'); }
    return;
  }
  const busFocusBtn = e.target.closest('[data-ins-bus]');
  if (busFocusBtn) { selectObject('bus', busFocusBtn.dataset.insBus); return; }
  const editBtn = e.target.closest('[data-ins-edit]');
  if (editBtn) {
    const t = lastData?.trips?.find(x => x.id === editBtn.dataset.insEdit);
    if (t) openEditModal(t);
    return;
  }
  const tabBtn = e.target.closest('[data-ins-tab]');
  if (tabBtn) { switchOpsTab(tabBtn.dataset.insTab); return; }
  const regBtn = e.target.closest('[data-ins-reg]');
  if (regBtn) {
    switchOpsTab('campuses');
    if ($('#stationSelect')) $('#stationSelect').value = regBtn.dataset.insReg;
    return;
  }
  const trafBtn = e.target.closest('[data-ins-traffic]');
  if (trafBtn) {
    switchOpsTab('routes');
    if ($('#trafficStationSelect')) $('#trafficStationSelect').value = trafBtn.dataset.insTraffic;
  }
});

$('#campusMap').addEventListener('click', e => {
  const bus = e.target.closest('[data-trip]');
  if (bus) { selectObject('bus', bus.dataset.trip); return; }
  const station = e.target.closest('[data-station]');
  if (station) { selectObject('station', station.dataset.station); return; }
  const depot = e.target.closest('[data-depot]');
  if (depot) { selectObject('depot', depot.dataset.depot); return; }
  const routePath = e.target.closest('[data-route-path]');
  if (routePath) selectObject('route', routePath.dataset.routePath);
});

document.addEventListener('keydown', e => {
  if (e.key !== 'Escape') return;
  if (!$('#editTripModal').hidden) closeEditModal();
  else if (selectedObject) {
    selectedObject = null;
    renderInspector(false);
    if (lastData) {
      renderFleetList(lastData);
      renderMap(lastData, { selectedObject, mapLayerVisibility, camera });
    }
  }
});

$('#registerForm').addEventListener('submit', e => {
  e.preventDefault();
  submitForm(e.target, '/api/register', '#registerValidationMsg', validateRegisterInput);
});
$('#tripForm').addEventListener('submit', e => {
  e.preventDefault();
  submitForm(e.target, '/api/trip/create', '#tripFormMessage', (d) => validateTripInput(d, lastData?.buses || [], lastData?.trips || []));
});
$('#trafficForm').addEventListener('submit', e => {
  e.preventDefault();
  submitForm(e.target, '/api/traffic', '#trafficMessage', validateTrafficInput);
});

$('#modeSelect').addEventListener('change', async e => {
  try {
    const r = await api('/api/mode', { mode: e.target.value });
    render(r.dashboard);
    notifier.toast(r.message, 'success');
  } catch (err) {
    notifier.toast(err.message, 'error');
  }
});

$('#editTripForm').addEventListener('submit', async e => {
  e.preventDefault();
  const data = Object.fromEntries(new FormData(e.target).entries());
  const validationError = validateTripInput(data, lastData?.buses || [], lastData?.trips || [], data.tripId);
  if (validationError) {
    notifier.toast(validationError, 'error');
    return;
  }
  const currentTrip = lastData?.trips?.find(t => t.id === data.tripId);
  const clockSec = simClockTimeOfDaySec(lastData);
  const depSec = parseDepartureSeconds(data.departureTime);
  const endSec = parseDepartureSeconds(data.endTime);
  const deferred = isTripDeferredByClock(currentTrip, lastData);
  const outsideNewWindow = (depSec != null && depSec > clockSec) || (endSec != null && clockSec >= endSec);
  let confirmMsg = `Lưu thay đổi cho chuyến ${data.tripId} (xe ${data.busId}, tuyến ${data.routeId}, ${data.departureTime}–${data.endTime || '21:00'})?`;
  if (deferred) {
    confirmMsg += ` Chuyến đang vận hành trong ca (${currentTrip.departureTime}–${currentTrip.endTime || '21:00'}) — thay đổi sẽ được áp dụng khi xe về bến (${stationName(currentTrip.startStation)}).`;
  } else if (currentTrip && currentTrip.status !== 'SCHEDULED' && outsideNewWindow) {
    const onboard = Number(currentTrip.passengers) || 0;
    confirmMsg += onboard > 0
      ? ` Do ngoài khung giờ đồng hồ hệ thống (${formatClockHMS(clockSec)}), chuyến sẽ chuyển về CHỜ CHẠY và đưa ${onboard} hành khách về hàng chờ.`
      : ` Do ngoài khung giờ đồng hồ hệ thống (${formatClockHMS(clockSec)}), chuyến sẽ chuyển về CHỜ CHẠY.`;
  } else if (currentTrip && currentTrip.status === 'SCHEDULED' && depSec != null && !outsideNewWindow) {
    confirmMsg += ` Đã tới giờ theo đồng hồ hệ thống (${formatClockHMS(clockSec)}), chuyến sẽ tự động khởi hành ngay.`;
  }
  const ok = await confirmAction({
    title: `Xác nhận cập nhật chuyến ${data.tripId}?`,
    message: confirmMsg,
    confirmLabel: deferred ? 'Hẹn áp dụng khi về bến' : 'Lưu thay đổi',
    danger: false
  });
  if (!ok) return;
  try {
    const r = await api('/api/trip/update', data);
    render(r.dashboard);
    await syncBackendLogs();
    closeEditModal();
    notifier.toast(r.message, r.deferred ? 'warning' : 'success');
  } catch (err) {
    notifier.toast(err.message, 'error');
  }
});
$('#editBusSelect').addEventListener('change', syncEditModalClockState);
$('#editDepartureTime').addEventListener('input', syncEditModalClockState);
$('#editEndTime')?.addEventListener('input', syncEditModalClockState);
$('#closeEditModal').addEventListener('click', closeEditModal);
$('#cancelEditModal').addEventListener('click', closeEditModal);
let editBackdropDown = false;
$('#editTripModal').addEventListener('pointerdown', e => { editBackdropDown = e.target === $('#editTripModal'); });
$('#editTripModal').addEventListener('click', e => {
  const shouldClose = editBackdropDown && e.target === $('#editTripModal');
  editBackdropDown = false;
  if (shouldClose) closeEditModal();
});

$('#saveSqliteBtn').addEventListener('click', async () => {
  try {
    const r = await api('/api/save', {});
    render(r.dashboard);
    notifier.toast(r.message, 'success');
  } catch (e) {
    notifier.toast(e.message, 'error');
  }
});

$('#csvFile').addEventListener('change', () => {
  const f = $('#csvFile').files[0] || null;
  if (f) {
    lastSelectedCsvFile = f;
    if ($('#csvFileNameBadge')) {
      $('#csvFileNameBadge').textContent = f.name;
      $('#csvFileNameBadge').classList.add('has-file');
    }
    if ($('#reloadCsvBtn')) $('#reloadCsvBtn').disabled = false;
  }
});
$('#importBtn').addEventListener('click', () => runCsvImport($('#csvFile').files[0] || lastSelectedCsvFile));
$('#reloadCsvBtn').addEventListener('click', () => runCsvImport($('#csvFile').files[0] || lastSelectedCsvFile));

// Map Camera Controls
function setMapZoom(value) {
  camera.zoom = Math.min(MAP_ZOOM_MAX, Math.max(MAP_ZOOM_MIN, value));
  renderMapTransform(camera);
}
$('#zoomIn').addEventListener('click', () => setMapZoom(camera.zoom + 0.15));
$('#zoomOut').addEventListener('click', () => setMapZoom(camera.zoom - 0.15));
$('#resetView').addEventListener('click', () => { camera.zoom = 1; camera.panX = 0; camera.panY = 0; renderMapTransform(camera); });
$('#campusMap').addEventListener('wheel', e => { e.preventDefault(); setMapZoom(camera.zoom + (e.deltaY < 0 ? 0.12 : -0.12)); }, { passive: false });
$('#campusMap').addEventListener('pointerdown', e => {
  if (e.target.closest('[data-trip],[data-station],[data-depot],[data-route-path]')) return;
  mapDrag = { x: e.clientX, y: e.clientY, panX: camera.panX, panY: camera.panY };
  $('#campusMap').classList.add('dragging');
  $('#campusMap').setPointerCapture(e.pointerId);
});
$('#campusMap').addEventListener('pointermove', e => {
  if (!mapDrag) return;
  const rect = $('#campusMap').getBoundingClientRect();
  camera.panX = mapDrag.panX + (e.clientX - mapDrag.x) * 1300 / rect.width;
  camera.panY = mapDrag.panY + (e.clientY - mapDrag.y) * 700 / rect.height;
  renderMapTransform(camera);
});
const endMapDrag = () => { mapDrag = null; $('#campusMap').classList.remove('dragging'); };
$('#campusMap').addEventListener('pointerup', endMapDrag);
$('#campusMap').addEventListener('pointercancel', endMapDrag);

$all('[data-map-layer]').forEach(button => button.addEventListener('click', () => {
  const key = button.dataset.mapLayer;
  mapLayerVisibility[key] = !mapLayerVisibility[key];
  applyMapLayerVisibility(mapLayerVisibility);
}));

// Initialize
applyTheme(getInitialTheme(), false);
requestAnimationFrame(() => {
  opsTabsHighlight.sync(false);
  fleetFilterHighlight.sync(false);
  dispatchFilterHighlight.sync(false);
  routesSubTabsHighlight.sync(false);
});
refresh();
syncIncidentLog();
setInterval(refresh, 250);

$("#simSpeed").addEventListener("change", async e => {try {await api('/api/speed',{speed:e.target.value});}catch(err){alert("Không đổi được tốc độ: "+err.message);}});
