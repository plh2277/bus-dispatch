const fs = require('fs');
const path = require('path');
const assert = require('assert');

const root = path.resolve(__dirname, '../..');
const html = fs.readFileSync(path.join(root, 'frontend/index.html'), 'utf8');
const jsApp = fs.readFileSync(path.join(root, 'frontend/js/app.js'), 'utf8');
const jsMap = fs.readFileSync(path.join(root, 'frontend/js/map3d.js'), 'utf8').replace(/^export\s+/gm, '');

let checks = 0;
function check(condition, message) { checks += 1; assert.ok(condition, message); }
function match(regex, source, message) { checks += 1; assert.match(source, regex, message); }

// Segmented operational tabs & contextual inspector
const tabs = [...html.matchAll(/data-ops-tab="([^"]+)"/g)].map(m => m[1]);
check(tabs.length === 4, 'four segmented operational tabs exist (including Nhật ký điều phối)');
for (const t of tabs) check(new RegExp(`id="panel-${t}"`).test(html), `tabpanel #panel-${t} exists`);
match(/id="objectInspector"/, html, 'contextual object inspector exists');
match(/function selectObject\(kind, id\)/, jsApp, 'selection handler opens object inspector');

// Test depot & 3-route 5-bus renderer with Cơ sở 1-5 mapping
const helperStart = jsMap.indexOf('function getDepotForRoute(');
const helperEnd = jsMap.indexOf('function renderMap(data', helperStart);
check(helperStart >= 0 && helperEnd > helperStart, 'depot and route renderer isolated');
const ui = {
  '#mapDepotsLayer': { innerHTML: '' },
  '#routeItineraryGrid': { innerHTML: '' },
  '#routeSummaryBadge': { textContent: '' }
};
const campusMap = { A: 'Cơ sở 1', B: 'Cơ sở 2', C: 'Cơ sở 3', D: 'Cơ sở 4', E: 'Cơ sở 5' };
const renderHelpers = new Function('document', 'BUS_DEPOTS', 'ROUTE_PALETTE', 'esc', 'normalizeBackendMessage', 'stationName', 'statusMeta',
  `${jsMap.slice(helperStart, helperEnd)}; return {renderDepotLayer,renderRouteItineraries,getDepotForRoute};`
)(
  { querySelector: selector => ui[selector] },
  [{ id: 'west', name: 'NHÀ XE 1', label: 'Nhà xe phía Tây', x: 96, y: 290 }, { id: 'east', name: 'NHÀ XE 2', label: 'Nhà xe phía Đông', x: 1020, y: 265 }],
  ['#3b82f6', '#e69d38', '#14b88a'],
  v => String(v),
  v => String(v),
  id => campusMap[id] || id,
  s => ({ label: s, icon: '•' })
);

const stations = ['A', 'B', 'C', 'D', 'E'].map((id, i) => ({ id, name: id, x: 160 + i * 120, y: 110 + (i % 2) * 180, waiting: [] }));
const points = new Map(stations.map(s => [s.id, s]));
const routes = [
  { id: 'C01', name: 'Vòng Toàn Khuôn Viên', stops: ['A', 'B', 'C', 'D', 'E'] },
  { id: 'C02', name: 'Vòng Đông - Trung tâm', stops: ['B', 'C', 'D', 'E'] },
  { id: 'C03', name: 'Vòng Tây - Bắc', stops: ['A', 'B', 'E'] }
];
const trips = [
  { id: 'CX-01', fleetNumber: 'CX01', routeId: 'C01', status: 'MOVING' },
  { id: 'CX-02', fleetNumber: 'CX02', routeId: 'C01', status: 'STOPPED' },
  { id: 'CX-03', fleetNumber: 'CX03', routeId: 'C02', status: 'MOVING' },
  { id: 'CX-04', fleetNumber: 'CX04', routeId: 'C02', status: 'MOVING' },
  { id: 'CX-05', fleetNumber: 'CX05', routeId: 'C03', status: 'MOVING' }
];
renderHelpers.renderDepotLayer({ stations, routes, trips }, points);
renderHelpers.renderRouteItineraries({ stations, routes, trips }, points);

check((ui['#routeItineraryGrid'].innerHTML.match(/class="route-card"/g) || []).length === 3, 'renders 3 routes');
check((ui['#routeItineraryGrid'].innerHTML.match(/data-select-bus=/g) || []).length === 5, 'renders 5 buses');
check(ui['#routeItineraryGrid'].innerHTML.includes('Cơ sở 1') && !ui['#routeItineraryGrid'].innerHTML.includes('Giảng đường'), 'uses Cơ sở 1-5 labels consistently');
check(ui['#routeSummaryBadge'].textContent === '3 tuyến · 5 xe', 'summary badge shows 3 tuyến · 5 xe');

console.log(`Tabs + Inspector + Routes + Campus 1-5 regression: ${checks}/${checks} assertions PASS`);
