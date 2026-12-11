// Authoritative display mapping and formatting helpers for Campus Bus (Trường Đại học A).
export const SCHOOL_DISPLAY_NAME = 'Trường Đại học A';

export const CAMPUS_NAME_MAP = {
  A: 'Cơ sở 1',
  B: 'Cơ sở 2',
  C: 'Cơ sở 3',
  D: 'Cơ sở 4',
  E: 'Cơ sở 5'
};

export const esc = (value = '') => String(value).replace(/[&<>"']/g, c => ({
  '&': '&amp;',
  '<': '&lt;',
  '>': '&gt;',
  '"': '&quot;',
  "'": '&#39;'
}[c]));

export function stationName(id, stations = []) {
  if (!id) return '—';
  if (CAMPUS_NAME_MAP[id]) return CAMPUS_NAME_MAP[id];
  const st = stations.find(s => s.id === id);
  return st ? st.name : id;
}

export function normalizeBackendMessage(msg = '') {
  let out = String(msg);
  out = out.replace(/Giảng đường A|Tòa nhà A/g, 'Cơ sở 1')
           .replace(/Giảng đường B|Tòa nhà B/g, 'Cơ sở 2')
           .replace(/Giảng đường C|Tòa nhà C/g, 'Cơ sở 3')
           .replace(/Giảng đường D|Tòa nhà D/g, 'Cơ sở 4')
           .replace(/Giảng đường E|Tòa nhà E/g, 'Cơ sở 5')
           .replace(/[Tt]rạm ([A-E])(?=[\s.,!?:;)]|$)/g, (_, id) => CAMPUS_NAME_MAP[id] || `trạm ${id}`)
           .replace(/(^|[\s(])([A-E]) → ([A-E])(?=[\s.,!?:;)]|$)/g, (_, pre, a, b) => `${pre}${CAMPUS_NAME_MAP[a] || a} → ${CAMPUS_NAME_MAP[b] || b}`)
           .replace(/vào ([A-E])(?=[\s.,!?:;)]|$)/g, (_, id) => `vào ${CAMPUS_NAME_MAP[id] || id}`)
           .replace(/DHQG-HCM/g, SCHOOL_DISPLAY_NAME);
  return out;
}

export function statusMeta(status) {
  return ({
    MOVING: { label: 'ĐANG CHẠY', icon: '▶' },
    STOPPED: { label: 'DỪNG ĐÓN', icon: '❚❚' },
    ARRIVED: { label: 'ĐÃ ĐẾN', icon: '●' },
    SCHEDULED: { label: 'CHỜ CHẠY', icon: '◷' },
    CONGESTED: { label: 'ĐANG KẸT', icon: '▲' }
  })[status] || { label: status || '—', icon: '•' };
}

export function classifyDispatchCategory(type) {
  if (type === 'PASSENGER_BOOST' || type === 'PASSENGER_BOARD' || type === 'PASSENGER_ALIGHT' || type === 'SEATS_UPDATED') {
    return { group: 'PASSENGER', cls: 'cat-passenger', icon: '✓', label: 'Hành khách' };
  }
  if (type === 'TRAFFIC_REPORTED' || type === 'TRAFFIC_CONGESTED') {
    return { group: 'TRAFFIC', cls: 'cat-traffic', icon: '▲', label: 'Kẹt xe' };
  }
  if (type === 'AUTORUN_CHANGED' || type === 'CONNECTION_ERROR') {
    return { group: 'SYSTEM', cls: 'cat-system', icon: '⚙', label: 'Hệ thống' };
  }
  return { group: 'VEHICLE', cls: 'cat-vehicle', icon: '🚌', label: 'Xe & Cơ sở' };
}

export function formatDispatchStatus(status = '') {
  const s = String(status || '').trim();
  if (!s) return '';
  if (s.startsWith('FREE_')) return `Còn ${s.slice(5)} ghế trống`;
  const labels = {
    SCHEDULED: 'Chờ chạy',
    PENDING_UPDATE: 'Chờ sửa về bến',
    PENDING_DELETE: 'Chờ xóa về bến',
    DELETED: 'Đã xóa',
    SHIFT_END: 'Hết ca',
    WAITING: 'Đang chờ',
    MOVING: 'Đang chạy',
    STOPPED: 'Dừng đón',
    ARRIVED: 'Đã đến',
    CONGESTED: 'Đang kẹt',
    TRAFFIC: 'Kẹt xe',
    LAP_DONE: 'Xong vòng',
    ROTATED: 'Đổi biển số',
    ON: 'Bật',
    OFF: 'Tắt'
  };
  return labels[s] || s;
}

export function updateSelectOptionsPreservingSelection(select, optionsHtml) {
  if (select._lastOptionsHtml === optionsHtml) return;
  const selectedValue = select.value;
  select.innerHTML = optionsHtml;
  select._lastOptionsHtml = optionsHtml;
  if ([...select.options].some(option => option.value === selectedValue)) {
    select.value = selectedValue;
  }
}

export function nowClock() {
  const now = new Date();
  return [now.getHours(), now.getMinutes(), now.getSeconds()]
    .map(n => String(n).padStart(2, '0'))
    .join(':');
}
