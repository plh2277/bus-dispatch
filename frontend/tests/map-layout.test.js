const fs = require('fs');
const path = require('path');
const assert = require('assert');

const root = path.resolve(__dirname, '../..');
const html = fs.readFileSync(path.join(root, 'frontend/index.html'), 'utf8');
const css = fs.readFileSync(path.join(root, 'frontend/css/tokens.css'), 'utf8') + '\n'
  + fs.readFileSync(path.join(root, 'frontend/css/app.css'), 'utf8');
const js = ['app.js', 'motion.js', 'map3d.js', 'formatters.js', 'notifications.js', 'api.js']
  .map(f => fs.readFileSync(path.join(root, 'frontend/js', f), 'utf8'))
  .join('\n');

let checks = 0;
function check(condition, message) { checks += 1; assert.ok(condition, message); }
function match(regex, source, message) { checks += 1; assert.match(source, regex, message); }
function notMatch(regex, source, message) { checks += 1; assert.doesNotMatch(source, regex, message); }

// 1. New Split-Canvas Workbench layout (no old sidebar, no search in header)
notMatch(/class="sidebar"/, html, 'old sidebar layout is removed');
const headerBlock = html.slice(html.indexOf('<header class="cmd-header">'), html.indexOf('</header>'));
notMatch(/type="search"/, headerBlock, 'search bar is removed from top header');
match(/id="fleetSearchInput"/, html, 'search placed inside fleet workspace');
match(/Trường Đại học A/, html, 'school displayed as Trường Đại học A');
notMatch(/DHQG-HCM/, html, 'DHQG-HCM is not displayed as school name in HTML');

// 2. Campus 1-5 mapping and closed-loop 3D map
match(/A: 'Cơ sở 1'/, js, 'A maps to Cơ sở 1');
match(/E: 'Cơ sở 5'/, js, 'E maps to Cơ sở 5');
match(/<g id="mapBuildingsLayer"><\/g>\s*<g id="mapRoadLayer"><\/g>/, html, 'buildings sit below roads in SVG order');
match(/const twoWayCount = edges\.size/, js, 'all physical roads are two-way');
match(/linePath\(start, finish, -ROAD_LANE_OFFSET\)/, js, 'two-way lane A geometry preserved');
match(/linePath\(finish, start, -ROAD_LANE_OFFSET\)/, js, 'two-way lane B geometry preserved');
match(/pointOnRoadLane\(from, to, progress, -ROAD_LANE_OFFSET\)/, js, 'buses positioned on exact directional lane');
notMatch(/junctionRadiusFor|map-roundabout|roundabout-lane/, js, 'no circular junction decorations');

// 3. Light/Dark theme, Auto-run switch, Backend Step Toast Notification Queue
match(/id="themeToggle"/, html, 'theme toggle present');
match(/html\[data-theme="light"\]/, css, 'light theme CSS tokens present');
match(/localStorage\.setItem\(THEME_STORAGE_KEY/, js, 'theme persisted in localStorage');
match(/id="autoRunToggle"/, html, 'auto-run switch present');
match(/\/api\/autorun/, js, 'auto-run wired to backend');
notMatch(/id="backendLogPanel"/, html, 'old docked log drawer removed');
match(/id="stepToastRegion"/, html, 'step toast notification queue present');
match(/\/api\/logs\?since=/, js, 'real backend logs fetched monotonically');
match(/MAX_VISIBLE_TOASTS = 2/, js, 'toast concurrency capped cleanly');
match(/seenEventSeqs/, js, 'duplicate event seq deduplication present');

console.log(`Frontend redesign layout & mapping regression: ${checks}/${checks} assertions PASS`);
