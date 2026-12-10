import { esc, normalizeBackendMessage, stationName, statusMeta } from './formatters.js';

export const ROUTE_PALETTE = ['#3b82f6', '#e69d38', '#14b88a', '#a855f7', '#ec4899'];
export const ROAD_LANE_OFFSET = 7;
export const MAP_ZOOM_MIN = 0.78;
export const MAP_ZOOM_MAX = 2.5;

export const BUS_DEPOTS = [
  { id: 'west', name: 'NHÀ XE 1', label: 'Nhà xe phía Tây', x: 96, y: 290 },
  { id: 'east', name: 'NHÀ XE 2', label: 'Nhà xe phía Đông', x: 1020, y: 265 }
];

export function projectStation(station) {
  const x = Number(station.x) || 0;
  const y = Number(station.y) || 0;
  return {
    x: 250 + (x - 82) * 0.89 + (y - 55) * 0.10,
    y: 194 + (y - 55) * 0.62 + (x - 82) * 0.19,
    ...station
  };
}

export function svgArrow(from, to, offset) {
  const dx = to.x - from.x, dy = to.y - from.y, len = Math.hypot(dx, dy) || 1;
  const ux = dx / len, uy = dy / len, nx = -uy, ny = ux;
  const mx = (from.x + to.x) / 2 + nx * offset, my = (from.y + to.y) / 2 + ny * offset;
  const tipX = mx + ux * 9, tipY = my + uy * 9, backX = mx - ux * 7, backY = my - uy * 7;
  const leftX = backX + nx * 5, leftY = backY + ny * 5, rightX = backX - nx * 5, rightY = backY - ny * 5;
  return `<path class="road-arrow twoWay road-arrow-two" d="M${tipX.toFixed(1)} ${tipY.toFixed(1)} L${leftX.toFixed(1)} ${leftY.toFixed(1)} L${rightX.toFixed(1)} ${rightY.toFixed(1)} Z"/>`;
}

export function pointOnRoadLane(from, to, progress, offset) {
  const dx = to.x - from.x, dy = to.y - from.y, len = Math.hypot(dx, dy) || 1;
  const nx = -dy / len, ny = dx / len;
  return { x: from.x + dx * progress + nx * offset, y: from.y + dy * progress + ny * offset };
}

export function linePath(from, to, offset) {
  const dx = to.x - from.x, dy = to.y - from.y, len = Math.hypot(dx, dy) || 1;
  const nx = -dy / len, ny = dx / len;
  return `M${(from.x + nx * offset).toFixed(1)} ${(from.y + ny * offset).toFixed(1)} L${(to.x + nx * offset).toFixed(1)} ${(to.y + ny * offset).toFixed(1)}`;
}

export function getDepotForRoute(route, points) {
  const first = points.get((route.stops || [])[0]);
  if (!first) return BUS_DEPOTS[0];
  return BUS_DEPOTS.reduce((nearest, depot) => {
    const distance = Math.hypot(first.x - depot.x, first.y - depot.y);
    const nearestDistance = Math.hypot(first.x - nearest.x, first.y - nearest.y);
    return distance < nearestDistance ? depot : nearest;
  }, BUS_DEPOTS[0]);
}

function drawTree(x, y, index) {
  const r = 6 + (index % 3) * 1.4;
  return `<g transform="translate(${x} ${y})">
    <ellipse class="map-tree-shadow" cx="2" cy="8" rx="${r + 3}" ry="4"/>
    <path d="M0 1v10" stroke="#7fa48b" stroke-width="2.2"/>
    <circle class="map-tree-crown" cx="0" cy="-3" r="${r}"/>
    <circle class="map-tree-highlight" cx="-2" cy="-5" r="${r * 0.48}"/>
  </g>`;
}

function drawCampusBuilding(station, index, data, selectedObject) {
  const p = projectStation(station);
  const labelText = stationName(station.id, data.stations);
  const neighbours = new Set();
  (data.routes || []).forEach(route => {
    const ids = route.stops || [];
    const at = ids.indexOf(station.id);
    if (at >= 0 && ids.length > 1) {
      neighbours.add(ids[(at + 1) % ids.length]);
      neighbours.add(ids[(at - 1 + ids.length) % ids.length]);
    }
  });
  let vx = 0, vy = 0;
  neighbours.forEach(id => {
    const q = data.stations.find(item => item.id === id);
    if (!q) return;
    const n = projectStation(q);
    const dx = n.x - p.x, dy = n.y - p.y, len = Math.hypot(dx, dy) || 1;
    vx += dx / len;
    vy += dy / len;
  });
  const fallback = { A: [-1, -0.5], B: [0.1, -1], C: [1, -0.1], D: [0.6, 1], E: [-0.8, 0.7] };
  let length = Math.hypot(vx, vy);
  if (length < 0.22) {
    [vx, vy] = fallback[station.id] || [-1, -1];
    length = Math.hypot(vx, vy) || 1;
  }
  const distance = station.id === 'B' ? 62 : 84;
  const x = p.x - (vx / length) * distance;
  const y = p.y - (vy / length) * distance;
  const w = 24 + (index % 2) * 2.5, h = 15 + (index % 2) * 2, depth = 22 + (index % 3) * 2;
  const roofY = y - h;
  const labelW = Math.max(84, labelText.length * 7.8 + 20);
  const isSelected = selectedObject?.kind === 'station' && selectedObject.id === station.id;
  return `<g class="building-hit${isSelected ? ' is-selected' : ''}" data-station="${esc(station.id)}" tabindex="0" role="button" aria-label="${esc(labelText)}">
    <ellipse class="building-shadow" cx="${x.toFixed(1)}" cy="${(y + depth + 10).toFixed(1)}" rx="${w + 13}" ry="11"/>
    <path class="building-side-left" d="M${(x - w).toFixed(1)},${y.toFixed(1)} L${x.toFixed(1)},${(y + h).toFixed(1)} L${x.toFixed(1)},${(y + h + depth).toFixed(1)} L${(x - w).toFixed(1)},${(y + depth).toFixed(1)} Z"/>
    <path class="building-side-right" d="M${x.toFixed(1)},${(y + h).toFixed(1)} L${(x + w).toFixed(1)},${y.toFixed(1)} L${(x + w).toFixed(1)},${(y + depth).toFixed(1)} L${x.toFixed(1)},${(y + h + depth).toFixed(1)} Z"/>
    <path class="building-roof" d="M${x.toFixed(1)},${roofY.toFixed(1)} L${(x + w).toFixed(1)},${y.toFixed(1)} L${x.toFixed(1)},${(y + h).toFixed(1)} L${(x - w).toFixed(1)},${y.toFixed(1)} Z"/>
    <rect class="building-label-bg" x="${(x - labelW / 2).toFixed(1)}" y="${(roofY - 27).toFixed(1)}" width="${labelW}" height="22" rx="6"/>
    <text class="building-label" x="${x.toFixed(1)}" y="${(roofY - 11.5).toFixed(1)}">${esc(labelText)}</text>
  </g>`;
}

export function renderDepotLayer(data, points) {
  const routeCounts = Object.fromEntries(BUS_DEPOTS.map(depot => [depot.id, 0]));
  (data.routes || []).forEach(route => { routeCounts[getDepotForRoute(route, points).id]++; });
  const connectors = (data.routes || []).map((route, index) => {
    const first = points.get((route.stops || [])[0]);
    if (!first) return '';
    const depot = getDepotForRoute(route, points);
    const dx = first.x - depot.x, dy = first.y - depot.y, len = Math.hypot(dx, dy) || 1;
    const startX = depot.x + dx / len * 34, startY = depot.y + dy / len * 26;
    const endX = first.x - dx / len * 18, endY = first.y - dy / len * 18;
    const accent = ROUTE_PALETTE[index % ROUTE_PALETTE.length];
    const bend = (depot.id === 'west' ? -1 : 1) * Math.min(36, Math.abs(endX - startX) * 0.12);
    const controlX = (startX + endX) / 2 + bend;
    const controlY = (startY + endY) / 2 + (depot.id === 'west' ? -20 : 20);
    return `<path class="depot-route-link" data-route="${esc(route.id)}" d="M${startX.toFixed(1)} ${startY.toFixed(1)} Q${controlX.toFixed(1)} ${controlY.toFixed(1)} ${endX.toFixed(1)} ${endY.toFixed(1)}" stroke="${accent}"><title>${esc(route.id)} · ${depot.name} → ${esc(stationName(first.id, data.stations))}</title></path>`;
  }).join('');

  const markers = BUS_DEPOTS.map(depot => `<g class="map-depot map-depot-${depot.id}" data-depot="${depot.id}" tabindex="0" role="button" aria-label="${depot.label}, ${routeCounts[depot.id]} tuyến">
    <title>${depot.label} · ${routeCounts[depot.id]} tuyến</title>
    <rect class="depot-sign" x="${depot.x - 49}" y="${depot.y - 53}" width="98" height="19" rx="5"/>
    <text class="depot-sign-text" x="${depot.x}" y="${depot.y - 39.5}" text-anchor="middle">${depot.name}</text>
    <path class="depot-roof" d="M${depot.x - 28} ${depot.y - 5} L${depot.x} ${depot.y - 25} L${depot.x + 28} ${depot.y - 5} Z"/>
    <path class="depot-building" d="M${depot.x - 23} ${depot.y - 5} H${depot.x + 23} V${depot.y + 22} H${depot.x - 23} Z"/>
    <rect class="depot-door" x="${depot.x - 10}" y="${depot.y + 3}" width="20" height="19" rx="2"/>
    <path class="depot-door-split" d="M${depot.x} ${depot.y + 3} V${depot.y + 22}"/>
    <circle class="depot-gate-light" cx="${depot.x + 15}" cy="${depot.y + 1}" r="3"/>
    <text class="depot-route-count" x="${depot.x}" y="${depot.y + 37}" text-anchor="middle">${routeCounts[depot.id]} tuyến</text>
  </g>`).join('');

  const layer = document.querySelector('#mapDepotsLayer');
  if (layer) setMapMarkup(layer, connectors + markers);
}

export function renderRouteItineraries(data, points, selectedObject) {
  const trips = data.trips || [];
  const selRouteId = selectedObject?.kind === 'route' ? selectedObject.id : null;
  const cards = (data.routes || []).map((route, index) => {
    const stops = (route.stops || []).map(id => data.stations.find(s => s.id === id)).filter(Boolean);
    if (!stops.length) return '';
    const depot = getDepotForRoute(route, points);
    const accent = ROUTE_PALETTE[index % ROUTE_PALETTE.length];
    const routeTrips = trips.filter(t => t.routeId === route.id);
    const routeName = normalizeBackendMessage(route.name);
    const stopFlow = stops.map(s => `<span class="stop-tag">${esc(stationName(s.id, data.stations))}</span>`).join('<span aria-hidden="true">→</span>');
    const busBtns = routeTrips.map(t => `<button type="button" class="route-bus-btn" data-select-bus="${esc(t.id)}">${esc(t.id)} (${esc(statusMeta(t.status).label)})</button>`).join('');
    const isSelected = selRouteId === route.id;
    return `<article class="route-card${isSelected ? ' selected' : ''}" style="--route-accent:${accent}" data-select-route="${esc(route.id)}" tabindex="0" role="button">
      <div class="route-card-top">
        <strong>${esc(route.id)} · ${esc(routeName)}</strong>
        <span class="route-card-meta">${stops.length} cơ sở · ${routeTrips.length} xe · ${esc(depot.name)}</span>
      </div>
      <div class="route-stops-flow">${stopFlow}<span aria-hidden="true">↻</span><span class="stop-tag">${esc(stationName(stops[0].id, data.stations))}</span></div>
      <div class="route-buses-row">${busBtns || '<span class="muted-note">Chưa có xe</span>'}</div>
    </article>`;
  }).join('');

  const grid = document.querySelector('#routeItineraryGrid');
  if (grid) setMapMarkup(grid, cards || '<div class="empty-state">Chưa có dữ liệu tuyến.</div>');
  const badge = document.querySelector('#routeSummaryBadge');
  if (badge) badge.textContent = `${(data.routes || []).length} tuyến · ${trips.length} xe`;
}

const mapMarkupCache = new WeakMap();
function setMapMarkup(el, markup) {
  if (el && mapMarkupCache.get(el) !== markup) {
    el.innerHTML = markup;
    mapMarkupCache.set(el, markup);
  }
}
const busAnimations = new WeakMap();
export function renderMap(data, { selectedObject, mapLayerVisibility, camera }) {
  const svg = document.querySelector('#campusMap');
  if (!svg) return;
  const points = new Map(data.stations.map(s => [s.id, projectStation(s)]));
  const routes = data.routes || [];
  const edges = new Map();
  routes.forEach(route => {
    const ids = route.stops || [];
    for (let i = 0; i < ids.length; i++) {
      const from = points.get(ids[i]), to = points.get(ids[(i + 1) % ids.length]);
      if (!from || !to || from.id === to.id) continue;
      const ordered = [from.id, to.id].sort();
      const key = ordered.join('|');
      if (!edges.has(key)) edges.set(key, { a: points.get(ordered[0]), b: points.get(ordered[1]), routes: [] });
      const edge = edges.get(key);
      if (!edge.routes.includes(route.id)) edge.routes.push(route.id);
    }
  });

  setMapMarkup(document.querySelector('#mapTerrainLayer'), `
    <path class="map-terrain-shadow" d="M-160 285 L780 -40 L1490 365 L520 760 Z" transform="translate(0 24)"/>
    <path class="map-terrain-side" d="M-160 285 L520 760 L520 784 L-160 309 Z"/>
    <path class="map-terrain-side" d="M520 760 L1490 365 L1490 389 L520 784 Z"/>
    <path class="map-terrain-top" d="M-160 285 L780 -40 L1490 365 L520 760 Z"/>
    <path class="map-terrain-grid" d="M-160 285 L780 -40 L1490 365 L520 760 Z"/>
    <g transform="translate(125 90)">
      <path class="map-park" d="M570 300 l68 -26 56 30 -68 29z"/>
      <path class="map-park" d="M350 250 l58 -22 48 26 -58 25z"/>
      <text class="map-watermark" x="635" y="340" text-anchor="middle">ĐẠI HỌC A</text>
    </g>`);

  const twoWayCount = edges.size;
  let roadMarkup = '';
  const routeIndex = new Map(routes.map((r, i) => [r.id, i]));
  const highlightedRouteId = selectedObject?.kind === 'route'
    ? selectedObject.id
    : (selectedObject?.kind === 'bus' ? (data.trips.find(t => t.id === selectedObject.id)?.routeId || null) : null);

  routes.forEach((route, i) => {
    const coords = (route.stops || []).map(id => points.get(id)).filter(Boolean);
    if (coords.length < 2) return;
    const d = coords.map((p, j) => `${j ? 'L' : 'M'}${p.x.toFixed(1)} ${p.y.toFixed(1)}`).join(' ') + ' Z';
    const cls = highlightedRouteId
      ? (highlightedRouteId === route.id ? 'route-underlay is-selected' : 'route-underlay is-dimmed')
      : 'route-underlay';
    roadMarkup += `<path class="${cls}" data-route-path="${esc(route.id)}" d="${d}" stroke="${ROUTE_PALETTE[i % ROUTE_PALETTE.length]}"><title>${esc(route.id)} · ${esc(normalizeBackendMessage(route.name))}</title></path>`;
  });

  const degree = new Map();
  for (const edge of edges.values()) {
    degree.set(edge.a.id, (degree.get(edge.a.id) || 0) + 1);
    degree.set(edge.b.id, (degree.get(edge.b.id) || 0) + 1);
  }

  const congestedStations = new Set();
  const congestedEdges = new Set();
  data.trips.forEach(t => {
    if (Array.isArray(t.congestedSegments) && t.congestedSegments.length > 0) {
      t.congestedSegments.forEach(seg => {
        if (seg.to) congestedStations.add(seg.to);
        if (seg.from && seg.to) congestedEdges.add([seg.from, seg.to].sort().join('|'));
      });
    } else if (t.status === 'CONGESTED') {
      if (t.nextStation) congestedStations.add(t.nextStation);
      if (t.currentStation && t.nextStation) {
        congestedEdges.add([t.currentStation, t.nextStation].sort().join('|'));
      }
    }
  });

  const roadShadowPaths = [], roadEdgePaths = [], roadSurfacePaths = [], laneMarkup = [], congestedMarkup = [];
  for (const [edgeKey, edge] of edges.entries()) {
    const { a, b } = edge;
    const dx = b.x - a.x, dy = b.y - a.y, len = Math.hypot(dx, dy) || 1, ux = dx / len, uy = dy / len;
    const pavement = `M${a.x.toFixed(1)} ${a.y.toFixed(1)} L${b.x.toFixed(1)} ${b.y.toFixed(1)}`;
    roadShadowPaths.push(`<path d="${pavement}"/>`);
    roadEdgePaths.push(`<path d="${pavement}"/>`);
    roadSurfacePaths.push(`<path d="${pavement}"/>`);
    const trimA = (degree.get(a.id) || 0) >= 3 ? 20 : 0;
    const trimB = (degree.get(b.id) || 0) >= 3 ? 20 : 0;
    const start = { ...a, x: a.x + ux * trimA, y: a.y + uy * trimA };
    const finish = { ...b, x: b.x - ux * trimB, y: b.y - uy * trimB };
    laneMarkup.push(`<path class="road-two-lane road-lane two-way-lane lane-a" d="${linePath(start, finish, -ROAD_LANE_OFFSET)}"/><path class="road-two-lane road-lane two-way-lane lane-b" d="${linePath(finish, start, -ROAD_LANE_OFFSET)}"/>`);
    laneMarkup.push(`<path class="road-divider road-center-divider" d="M${start.x.toFixed(1)} ${start.y.toFixed(1)} L${finish.x.toFixed(1)} ${finish.y.toFixed(1)}"/>${svgArrow(start, finish, -6)}${svgArrow(finish, start, -6)}`);
    if (congestedEdges.has(edgeKey)) congestedMarkup.push(`<path class="road-segment-congested" d="${pavement}"/>`);
  }
  roadMarkup += `
    <g class="road-network-shadow">${roadShadowPaths.join('')}</g>
    <g class="road-network-edge">${roadEdgePaths.join('')}</g>
    <g class="road-network-surface">${roadSurfacePaths.join('')}</g>
    <g class="road-network-markings">${laneMarkup.join('')}${congestedMarkup.join('')}</g>`;
  setMapMarkup(document.querySelector('#mapRoadLayer'), roadMarkup);

  setMapMarkup(document.querySelector('#mapBuildingsLayer'), data.stations
    .map((s, idx) => drawCampusBuilding(s, idx, data, selectedObject))
    .join(''));

  const stationNameOffsets = { A: [-34, 18], B: [0, 30], C: [14, 29], D: [0, 30], E: [-14, 30] };
  setMapMarkup(document.querySelector('#mapStationsLayer'), data.stations.map((s, idx) => {
    const p = points.get(s.id);
    const [dx, dy] = stationNameOffsets[s.id] || [0, 30];
    const displayName = stationName(s.id, data.stations);
    const isSelected = selectedObject?.kind === 'station' && selectedObject.id === s.id;
    const hasJam = congestedStations.has(s.id);
    return `<g class="station-hit${isSelected ? ' is-selected' : ''}" data-station="${esc(s.id)}" tabindex="0" role="button" aria-label="${esc(displayName)}">
      ${isSelected ? `<circle class="map-select-ring" cx="${p.x.toFixed(1)}" cy="${p.y.toFixed(1)}" r="16"/>` : ''}
      <rect class="map-stop-marker" x="${(p.x - 9).toFixed(1)}" y="${(p.y - 9).toFixed(1)}" width="18" height="18" rx="4"/>
      <rect class="map-stop-core" x="${(p.x - 4).toFixed(1)}" y="${(p.y - 4).toFixed(1)}" width="8" height="8" rx="1.5"/>
      <text class="map-stop-code" x="${p.x.toFixed(1)}" y="${(p.y + 3).toFixed(1)}">${idx + 1}</text>
      ${hasJam ? `<rect class="map-traffic-badge-bg" x="${(p.x + 8).toFixed(1)}" y="${(p.y - 18).toFixed(1)}" width="16" height="14" rx="4"/><text class="map-traffic-badge-text" x="${(p.x + 16).toFixed(1)}" y="${(p.y - 8).toFixed(1)}">▲</text>` : ''}
      <text class="map-stop-name" x="${(p.x + dx).toFixed(1)}" y="${(p.y + dy).toFixed(1)}" text-anchor="middle">${esc(displayName)}</text>
    </g>`;
  }).join(''));

  renderDepotLayer(data, points);
  renderRouteItineraries(data, points, selectedObject);

  const treeCoords = [[245, 190], [450, 145], [780, 115], [965, 365], [790, 505], [470, 495], [220, 405], [645, 225]];
  setMapMarkup(document.querySelector('#mapTreesLayer'), treeCoords.map(([x, y], i) => drawTree(x, y, i)).join(''));

  const busLayer = document.querySelector('#mapBusesLayer');
  const previous = new Map(Array.from(busLayer.querySelectorAll('[data-trip]'), el => {
    const matrix = el.transform.baseVal.consolidate()?.matrix;
    return [el.dataset.trip, { x: matrix?.e, y: matrix?.f, segment: el.dataset.segment }];
  }));
  const placedBusLabels = [];
  const markup = data.trips.map(trip => {
    const from = points.get(trip.currentStation), to = points.get(trip.nextStation);
    if (!from) return '';
    const progress = (trip.status === 'MOVING' || trip.status === 'CONGESTED') && to
      ? Math.max(0, Math.min(1, Number(trip.segmentProgress) || 0))
      : 0;
    const lanePoint = to ? pointOnRoadLane(from, to, progress, -ROAD_LANE_OFFSET) : from;
    const congested = trip.status === 'CONGESTED';
    const angle = to ? Math.atan2(to.y - from.y, to.x - from.x) * 180 / Math.PI : 0;
    const color = congested ? '#f43f5e' : ROUTE_PALETTE[(routeIndex.get(trip.routeId) || 0) % ROUTE_PALETTE.length];
    const label = esc(trip.id);
    const labelWidth = Math.max(72, trip.id.length * 8 + 24);
    const isSelected = selectedObject?.kind === 'bus' && selectedObject.id === trip.id;
    const candidates = [-32, 16, -52, 36];
    const labelYOffset = candidates.find(off => !placedBusLabels.some(pt => Math.abs(pt.x - lanePoint.x) < 74 && Math.abs(pt.y - (lanePoint.y + off)) < 20)) ?? -32;
    placedBusLabels.push({ x: lanePoint.x, y: lanePoint.y + labelYOffset });
    return `<g class="map-bus-hit${isSelected ? ' is-selected' : ''}" data-trip="${esc(trip.id)}" data-segment="${esc(trip.routeId + ":" + trip.currentStation + ":" + trip.nextStation)}" tabindex="0" role="button" aria-label="${label} · ${esc(stationName(trip.currentStation, data.stations))} đến ${esc(stationName(trip.nextStation, data.stations))}" transform="translate(${lanePoint.x.toFixed(1)} ${lanePoint.y.toFixed(1)})">
      ${congested ? '<circle class="map-bus-halo" r="24"/>' : ''}
      ${isSelected ? '<circle class="map-select-ring" r="21"/>' : ''}
      <g transform="rotate(${angle.toFixed(1)})">
        <rect class="map-bus-body" x="-14" y="-9" width="28" height="17" rx="4" fill="${color}"/>
        <rect class="map-bus-window" x="-9" y="-6" width="6" height="5" rx="1"/>
        <rect class="map-bus-window" x="1" y="-6" width="6" height="5" rx="1"/>
        <circle class="map-bus-wheel" cx="-8" cy="8" r="2.3"/>
        <circle class="map-bus-wheel" cx="8" cy="8" r="2.3"/>
      </g>
      <rect class="map-bus-label-bg" x="${-labelWidth / 2}" y="${labelYOffset}" width="${labelWidth}" height="18" rx="5"/>
      <text class="map-bus-label" x="0" y="${labelYOffset + 12.5}" text-anchor="middle">${congested ? '▲ ' : ''}${label}</text>
      <title>${label} · Xe ${esc(trip.busId)} (${esc(trip.plate)}) · Tuyến ${esc(trip.routeId)} · ${esc(stationName(trip.currentStation, data.stations))} → ${esc(stationName(trip.nextStation, data.stations))}</title>
    </g>`;
  }).join('');

  // Keep SVG nodes alive across polls; animate from the currently displayed position.
  const staging = document.createElementNS('http://www.w3.org/2000/svg', 'g');
  staging.innerHTML = markup;
  const existing = new Map(Array.from(busLayer.children, el => [el.dataset.trip, el]));
  const smooth = data.automatic && !window.matchMedia('(prefers-reduced-motion: reduce)').matches;
  for (const next of Array.from(staging.children)) {
    const el = existing.get(next.dataset.trip);
    if (!el) { busLayer.appendChild(next); continue; }
    existing.delete(next.dataset.trip);
    const old = previous.get(next.dataset.trip);
    const target = next.transform.baseVal.consolidate()?.matrix;
    cancelAnimationFrame(busAnimations.get(el));
    for (const attr of Array.from(next.attributes)) {
      if (attr.name !== 'transform' && el.getAttribute(attr.name) !== attr.value) el.setAttribute(attr.name, attr.value);
    }
    if (el.innerHTML !== next.innerHTML) el.innerHTML = next.innerHTML;
    if (!smooth || !old || !target || !Number.isFinite(old.x) || old.segment !== next.dataset.segment) {
      el.setAttribute('transform', next.getAttribute('transform')); continue;
    }
    const x = target.e, y = target.f;
    const start = performance.now();
    const frame = now => {
      if (!el.isConnected) return;
      const t = Math.min(1, (now-start)/250);
      el.setAttribute('transform', `translate(${old.x+(x-old.x)*t} ${old.y+(y-old.y)*t})`);
      if (t<1) busAnimations.set(el, requestAnimationFrame(frame));
    };
    frame(start);
  }
  for (const el of existing.values()) { cancelAnimationFrame(busAnimations.get(el)); el.remove(); }

  const roadsEl = document.querySelector('#summaryRoads');
  if (roadsEl) roadsEl.textContent = `${twoWayCount} đoạn 2 chiều`;
  applyMapLayerVisibility(mapLayerVisibility);
  renderMapTransform(camera);
}

export function applyMapLayerVisibility(mapLayerVisibility) {
  const map = {
    buildings: '#mapBuildingsLayer',
    roads: '#mapRoadLayer',
    buses: '#mapBusesLayer',
    depots: '#mapDepotsLayer',
    trees: '#mapTreesLayer'
  };
  Object.entries(map).forEach(([key, selector]) => {
    const el = document.querySelector(selector);
    if (el) el.style.display = mapLayerVisibility[key] ? '' : 'none';
  });
  document.querySelectorAll('[data-map-layer]').forEach(button => {
    const active = mapLayerVisibility[button.dataset.mapLayer];
    button.classList.toggle('active', active);
    button.setAttribute('aria-pressed', String(active));
  });
}

export function renderMapTransform(camera) {
  const scene = document.querySelector('#mapViewport');
  if (!scene) return;
  const cx = 650, cy = 350;
  scene.setAttribute('transform', `translate(${(camera.panX + cx * (1 - camera.zoom)).toFixed(1)} ${(camera.panY + cy * (1 - camera.zoom)).toFixed(1)}) scale(${camera.zoom.toFixed(3)})`);
  const label = document.querySelector('#zoomLabel');
  if (label) label.textContent = `${Math.round(camera.zoom * 100)}%`;
}
