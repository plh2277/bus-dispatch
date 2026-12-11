// HTTP API layer and client-side input validation (backend always re-validates).

export async function api(path, data) {
  const options = data ? {
    method: 'POST',
    headers: { 'Content-Type': 'application/x-www-form-urlencoded;charset=UTF-8' },
    body: new URLSearchParams(data)
  } : {};
  const response = await fetch(path, options);
  let json;
  try {
    json = await response.json();
  } catch {
    throw new Error('Phản hồi máy chủ không hợp lệ.');
  }
  if (!response.ok || json.success === false) {
    throw new Error(json.message || 'Yêu cầu thất bại.');
  }
  return json;
}

const TIME_RE = /^([01]\d|2[0-3]):[0-5]\d$|^(\d{4})-(0[1-9]|1[0-2])-(0[1-9]|[12]\d|3[01]) ([01]\d|2[0-3]):[0-5]\d$/;

function timeMinutes(value = '') {
  const m = String(value || '').trim().match(/([01]\d|2[0-3]):([0-5]\d)$/);
  return m ? Number(m[1]) * 60 + Number(m[2]) : -1;
}

export function validateTripInput(data, buses = [], trips = [], exceptTrip = "") {
  const tripId = String(data.tripId || '').trim();
  const busId = String(data.busId || '').trim();
  const routeId = String(data.routeId || '').trim();
  const departureTime = String(data.departureTime || '').trim();
  const endTime = String(data.endTime || '').trim();
  const seats = Number(data.freeSeats);

  if (!tripId) return 'Mã chuyến không được để trống.';
  if (!busId) return 'Hãy chọn mã xe hợp lệ.';
  const assigned = trips.find(t => t.id !== exceptTrip && (t.busId === busId || (t.pendingAction === 'UPDATE' && t.pendingBusId === busId)));
  if (assigned) return `Xe ${busId} đã được phân công chuyến ${assigned.id}.`;
  if (!routeId) return 'Hãy chọn mã tuyến hợp lệ.';
  if (!TIME_RE.test(departureTime)) return 'Giờ khởi hành phải theo định dạng HH:MM hoặc YYYY-MM-DD HH:MM.';
  if (endTime) {
    if (!TIME_RE.test(endTime)) return 'Giờ kết thúc phải theo định dạng HH:MM hoặc YYYY-MM-DD HH:MM.';
    if (timeMinutes(endTime) <= timeMinutes(departureTime)) return 'Giờ kết thúc chuyến phải lớn hơn giờ khởi hành.';
  }
  return null;
}

export function validateRegisterInput(data) {
  const personId = String(data.personId || '').trim();
  const name = String(data.name || '').trim();
  const stationId = String(data.stationId || '').trim();
  if (!personId) return 'Mã sinh viên / cán bộ không được để trống.';
  if (!name) return 'Họ và tên không được để trống.';
  if (!stationId) return 'Hãy chọn cơ sở đón xe.';
  if (!data.destinationStationId || data.destinationStationId === stationId) return 'Hãy chọn điểm đến khác điểm đón.';
  return null;
}

export function validateTrafficInput(data) {
  const stationId = String(data.stationId || '').trim();
  const delay = Number(data.delayMinutes);
  if (!stationId) return 'Hãy chọn cơ sở xảy ra sự cố.';
  if (!Number.isInteger(delay) || delay < 1 || delay > 180) {
    return 'Thời gian chậm phải là số nguyên từ 1 đến 180 phút.';
  }
  return null;
}
