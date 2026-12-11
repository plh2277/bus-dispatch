// ==========================================================================
// animate-ui Physics Motion Primitives — motion.js
// Implements damped harmonic spring physics (stiffness, damping, mass) via
// the browser's hardware-accelerated Web Animations API (WAAPI), including:
//   - MotionHighlight (gliding active pill indicator for Tabs & Filter bars)
//   - TabsContents directional spring slide
//   - CountingNumber smooth numeric interpolation
//   - FLIP layout transitions for Toast stacks
//   - Spring Dialog / Inspector enter & exit animations
//   - Automatic prefers-reduced-motion accessibility compliance
// ==========================================================================

export function prefersReducedMotion() {
  return Boolean(window.matchMedia && window.matchMedia('(prefers-reduced-motion: reduce)').matches);
}

/**
 * Sample a damped harmonic oscillator x'' = -k*(x - 1) - c*x'
 * Matches Animate UI / Motion default spring parameters (e.g., stiffness: 300, damping: 32).
 */
export function solveSpringSamples({ stiffness = 300, damping = 32, mass = 1, restDelta = 0.002 } = {}) {
  const dt = 1 / 120;
  let pos = 0;
  let vel = 0;
  const values = [0];
  let elapsed = 0;
  const maxSeconds = 1.2;

  while (elapsed < maxSeconds) {
    const force = -stiffness * (pos - 1) - damping * vel;
    const acc = force / mass;
    vel += acc * dt;
    pos += vel * dt;
    elapsed += dt;
    values.push(pos);
    if (Math.abs(pos - 1) < restDelta && Math.abs(vel) < restDelta) {
      values.push(1);
      break;
    }
  }
  if (values[values.length - 1] !== 1) values.push(1);
  return { values, durationMs: Math.max(140, Math.min(650, Math.round(elapsed * 1000))) };
}

/**
 * Animate an element from -> to transforms/opacity using real spring keyframes via WAAPI.
 */
export function springAnimate(el, buildFrame, springConfig = { stiffness: 320, damping: 30, mass: 1 }) {
  if (!el || typeof el.animate !== 'function') return null;
  if (prefersReducedMotion()) {
    const endFrame = buildFrame(1);
    Object.assign(el.style, endFrame);
    return null;
  }
  const { values, durationMs } = solveSpringSamples(springConfig);
  const step = Math.max(1, Math.floor(values.length / 28));
  const keyframes = [];
  for (let i = 0; i < values.length; i += step) {
    keyframes.push(buildFrame(values[i]));
  }
  keyframes.push(buildFrame(1));
  return el.animate(keyframes, {
    duration: durationMs,
    easing: 'linear',
    fill: 'none'
  });
}

/**
 * Animate UI <MotionHighlight /> primitive:
 * Creates a floating highlight pill behind active segmented buttons that glides
 * and morphs smoothly with spring physics whenever the active item changes.
 */
export function createMotionHighlight(container, itemSelector, activeClass = 'active') {
  if (!container) return { sync: () => {} };
  container.style.position = 'relative';
  const indicator = document.createElement('span');
  indicator.className = 'motion-highlight-pill';
  indicator.setAttribute('aria-hidden', 'true');
  container.prepend(indicator);

  let prevBox = null;

  function sync(animate = true) {
    const activeEl = container.querySelector(`${itemSelector}.${activeClass}`);
    if (!activeEl) {
      indicator.style.opacity = '0';
      return;
    }
    const cRect = container.getBoundingClientRect();
    const aRect = activeEl.getBoundingClientRect();
    if (cRect.width === 0 || aRect.width === 0) return;

    const nextBox = {
      x: aRect.left - cRect.left,
      y: aRect.top - cRect.top,
      w: aRect.width,
      h: aRect.height
    };

    indicator.style.opacity = '1';
    indicator.style.width = `${nextBox.w}px`;
    indicator.style.height = `${nextBox.h}px`;
    indicator.style.transform = `translate3d(${nextBox.x}px, ${nextBox.y}px, 0)`;

    if (animate && prevBox && !prefersReducedMotion()) {
      const dx = prevBox.x - nextBox.x;
      const dy = prevBox.y - nextBox.y;
      const sx = prevBox.w / Math.max(1, nextBox.w);
      indicator.style.transformOrigin = 'left center';
      springAnimate(
        indicator,
        (p) => ({
          transform: `translate3d(${(nextBox.x + dx * (1 - p)).toFixed(2)}px, ${(nextBox.y + dy * (1 - p)).toFixed(2)}px, 0) scaleX(${(sx + (1 - sx) * p).toFixed(4)})`
        }),
        { stiffness: 360, damping: 32, mass: 0.9 }
      );
    }
    prevBox = nextBox;
  }

  window.addEventListener('resize', () => sync(false));
  requestAnimationFrame(() => sync(false));
  return { sync };
}

/**
 * Animate UI <TabsContents /> directional spring slide when switching tabs.
 */
export function animateTabPanelIn(panel, direction = 1) {
  if (!panel) return;
  if (prefersReducedMotion()) return;
  const offset = direction * 18;
  springAnimate(
    panel,
    (p) => ({
      opacity: String(Math.min(1, 0.25 + p * 0.75)),
      transform: `translate3d(${(offset * (1 - p)).toFixed(2)}px, 0, 0)`
    }),
    { stiffness: 300, damping: 32, mass: 1 }
  );
}

/**
 * Animate UI <CountingNumber /> primitive:
 * Smoothly interpolates the leading integer in text values (e.g., "5 xe" -> "6 xe")
 * and triggers a subtle spring scale pulse on change.
 */
const kpiNumericState = new WeakMap();

export function animateKpiValue(el, nextText) {
  if (!el) return;
  const prevText = el.textContent;
  const targetStr = String(nextText);
  if (prevText === targetStr) return;

  const numRegex = /\d+/g;
  const prevNums = [...String(prevText).matchAll(numRegex)].map(m => Number(m[0]));
  const nextNums = [...targetStr.matchAll(numRegex)].map(m => Number(m[0]));
  const prevTpl = String(prevText).replace(numRegex, '#');
  const nextTpl = targetStr.replace(numRegex, '#');

  if (!nextNums.length || prevTpl !== nextTpl || prevNums.length !== nextNums.length || prefersReducedMotion()) {
    kpiNumericState.set(el, nextNums);
    el.textContent = targetStr;
    if (!prefersReducedMotion()) {
      springAnimate(
        el,
        (p) => ({ transform: `scale(${(1 + 0.05 * Math.sin(Math.min(1, p) * Math.PI)).toFixed(3)})` }),
        { stiffness: 380, damping: 24 }
      );
    }
    return;
  }

  const fromNums = kpiNumericState.get(el) || prevNums;
  kpiNumericState.set(el, nextNums);
  if (fromNums.every((v, idx) => v === nextNums[idx])) {
    el.textContent = targetStr;
    return;
  }

  const parts = targetStr.split(/\d+/);
  const start = performance.now();
  const duration = 320;
  function tick(now) {
    const t = Math.min(1, (now - start) / duration);
    const eased = 1 - Math.pow(1 - t, 3);
    let built = parts[0];
    for (let i = 0; i < nextNums.length; i++) {
      const fromVal = fromNums[i] ?? nextNums[i];
      const cur = Math.round(fromVal + (nextNums[i] - fromVal) * eased);
      built += String(cur) + (parts[i + 1] ?? '');
    }
    el.textContent = built;
    if (t < 1) requestAnimationFrame(tick);
  }
  requestAnimationFrame(tick);
  springAnimate(
    el,
    (p) => ({ transform: `scale(${(1 + 0.05 * Math.sin(Math.min(1, p) * Math.PI)).toFixed(3)})` }),
    { stiffness: 380, damping: 24 }
  );
}

/**
 * Spring entrance & exit for Dialogs, Popovers, and Object Inspector.
 */
export function springPopIn(el, fromY = 10) {
  if (!el) return;
  if (el._closeCancel) {
    el._closeCancel();
    el._closeCancel = null;
  }
  if (prefersReducedMotion()) return;
  springAnimate(
    el,
    (p) => ({
      opacity: String(Math.max(0, Math.min(1, p))),
      transform: `translate3d(0, ${(fromY * (1 - p)).toFixed(2)}px, 0) scale(${(0.95 + 0.05 * p).toFixed(4)})`
    }),
    { stiffness: 350, damping: 28, mass: 0.9 }
  );
}

export function springDialogClose(modal, dialog, onDone) {
  if (!modal) {
    if (onDone) onDone();
    return;
  }
  if (dialog && dialog._closeCancel) {
    dialog._closeCancel();
    dialog._closeCancel = null;
  }
  if (!dialog || prefersReducedMotion() || typeof dialog.animate !== 'function') {
    modal.hidden = true;
    if (onDone) onDone();
    return;
  }
  let finished = false;
  const durationMs = 135;
  const anim = dialog.animate(
    [
      { opacity: 1, transform: 'translate3d(0, 0, 0) scale(1)' },
      { opacity: 0, transform: 'translate3d(0, 8px, 0) scale(0.96)' }
    ],
    { duration: durationMs, easing: 'cubic-bezier(0.4, 0, 1, 1)', fill: 'none' }
  );
  const complete = () => {
    if (finished) return;
    finished = true;
    clearTimeout(fallbackTimer);
    if (dialog._closeCancel === cancel) dialog._closeCancel = null;
    modal.hidden = true;
    if (onDone) onDone();
  };
  const cancel = () => {
    if (finished) return;
    finished = true;
    clearTimeout(fallbackTimer);
    anim.cancel();
    if (dialog._closeCancel === cancel) dialog._closeCancel = null;
  };
  dialog._closeCancel = cancel;
  const fallbackTimer = setTimeout(() => {
    anim.cancel();
    complete();
  }, durationMs + 45);
  anim.onfinish = complete;
}

/**
 * FLIP layout reflow for Toast stack items so remaining toasts glide smoothly
 * when a sibling mounts or unmounts.
 */
export function snapshotPositions(elements) {
  const map = new Map();
  for (const el of elements) {
    map.set(el, el.getBoundingClientRect().top);
  }
  return map;
}

export function playFlipStack(beforeTops) {
  if (prefersReducedMotion()) return;
  for (const [el, prevTop] of beforeTops.entries()) {
    if (!el.isConnected) continue;
    const nextTop = el.getBoundingClientRect().top;
    const dy = prevTop - nextTop;
    if (Math.abs(dy) < 2) continue;
    springAnimate(
      el,
      (p) => ({ transform: `translate3d(0, ${(dy * (1 - p)).toFixed(2)}px, 0)` }),
      { stiffness: 340, damping: 30, mass: 0.9 }
    );
  }
}

/**
 * Tactile spring button press feedback (Animate UI magnetic/tap feel).
 */
export function attachSpringButtons(root = document) {
  let pressedBtn = null;
  root.addEventListener('pointerdown', (e) => {
    if (prefersReducedMotion() || e.button !== 0) return;
    const btn = e.target.closest('button:not(:disabled), .route-card');
    if (!btn || typeof btn.animate !== 'function') return;
    pressedBtn = btn;
    btn.style.transform = 'scale(0.968)';
  });
  const release = () => {
    if (!pressedBtn) return;
    const btn = pressedBtn;
    pressedBtn = null;
    btn.style.transform = '';
    if (btn.isConnected && !prefersReducedMotion()) {
      springAnimate(
        btn,
        (p) => ({ transform: `scale(${(0.968 + 0.032 * p).toFixed(4)})` }),
        { stiffness: 420, damping: 22, mass: 0.8 }
      );
    }
  };
  root.addEventListener('pointerup', release);
  root.addEventListener('pointercancel', release);
  root.addEventListener('pointerout', (e) => {
    if (pressedBtn && !pressedBtn.contains(e.relatedTarget)) release();
  });
}
