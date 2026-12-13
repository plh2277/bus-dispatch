# Graph Report - bus-dispatch-main  (2026-12-13)

## Corpus Check
- 51 files · ~55,089 words
- Verdict: corpus is large enough that graph structure adds value.
- Unclassified: 5 file(s) not represented in the graph (top: (none) 3, .csv 1, .bat 1)

## Summary
- 840 nodes · 2035 edges · 40 communities (38 shown, 2 thin omitted)
- Extraction: 91% EXTRACTED · 9% INFERRED · 0% AMBIGUOUS · INFERRED: 184 edges (avg confidence: 0.91)
- Token cost: 0 input · 0 output

## Community Hubs (Navigation)
- Core Dispatch Engine Class
- Releases, REST API & Tests
- SQLite WAL Storage Layer
- Fleet, Stations & Build Config
- Campus Network SVG Diagram
- Engine Operations & Route Migration
- HTTP Smoke & Demo Scripts
- Trip Lifecycle & Depot Apply
- Campus Network PNG Preview
- Frontend API & Form Validation
- ChainedHashMap & Entity Indices
- Fleet UI & Select Controls
- Animate UI Motion & Themes
- Root Guide PDF Core Specs
- 3D Campus Map Renderer
- Toast Notification Center
- Navigation & Route Tests
- Docs Guide PDF Workflows
- ETA & Active Jam Calculation
- CircularLinkedList Route Loop
- HTTP Server Sockets & Setup
- CSV Import & Audit Errors
- LinkedQueue FIFO Structure
- HTTP Request Router & Parsers
- Map Layout Regression Tests
- Dashboard Sync & CSV UI
- Select Preservation Tests
- Simulation Log Event Model
- Route, Stop & ETA Models
- BinaryHeap Priority Queue
- Priority Queue Entry Model
- Hash & List Internal Nodes
- Person & Priority Registration
- HttpServer Config & Entrypoint
- Dispatch Formatters & Campuses
- Passenger Priority Categories
- Pending Trip Action Enum
- Linked Queue Internal Node
- Excel Rubric & Test Evaluation

## God Nodes (most connected - your core abstractions)
1. `Engine` - 152 edges
2. `Trip` - 38 edges
3. `ChainedHashMap` - 26 edges
4. `NotificationCenter` - 23 edges
5. `Frontend ES Modules Architecture (tokens, motion, notifications, map3d)` - 23 edges
6. `CircularLinkedList` - 22 edges
7. `LinkedQueue` - 21 edges
8. `esc()` - 19 edges
9. `BinaryHeap` - 19 edges
10. `renderMap()` - 18 edges

## Surprising Connections (you probably didn't know these)
- `Cross-Platform TCP HTTP Server & Mutex-Guarded Simulation Thread` --references--> `HttpServer`  [INFERRED]
  docs/ARCHITECTURE.md → backend/include/server.hpp
- `Frontend ES Modules Architecture (tokens, motion, notifications, map3d)` --references--> `NotificationCenter`  [INFERRED]
  docs/ARCHITECTURE.md → frontend/js/notifications.js
- `Phần 6 — Nhật ký điều phối (Giờ mô phỏng), Nút chuông & Đổi Sáng/Tối` --conceptually_related_to--> `NotificationCenter`  [INFERRED]
  docs/HUONG_DAN_SU_DUNG_CAMPUS_BUS.pdf → frontend/js/notifications.js
- `Split-Canvas Operations Workbench UI` --references--> `NotificationCenter`  [INFERRED]
  README.md → frontend/js/notifications.js
- `Cross-Platform TCP HTTP Server & Mutex-Guarded Simulation Thread` --references--> `HttpServer::run()`  [INFERRED]
  docs/ARCHITECTURE.md → backend/src/server.cpp

## Import Cycles
- None detected.

## Hyperedges (group relationships)
- **MotionHighlight Segmented Control Bars** — frontend_design_motion_highlight, frontend_index_cmd_header, frontend_index_panel_fleet, frontend_index_panel_routes, frontend_index_panel_logs [EXTRACTED 1.00]
- **Central Interchange Hub K & Radiating Spokes (K, B, C, D, E, G, L)** — docs_campus_network_preview_png_station_k, docs_campus_network_preview_png_station_b, docs_campus_network_preview_png_station_c, docs_campus_network_preview_png_station_d, docs_campus_network_preview_png_station_e, docs_campus_network_preview_png_station_g, docs_campus_network_preview_png_station_l [EXTRACTED 1.00]
- **Outer Campus Perimeter Road Ring (A-B-C-D-E-F-G-H-I)** — docs_campus_network_preview_png_station_a, docs_campus_network_preview_png_station_b, docs_campus_network_preview_png_station_c, docs_campus_network_preview_png_station_d, docs_campus_network_preview_png_station_e, docs_campus_network_preview_png_station_f, docs_campus_network_preview_png_station_g, docs_campus_network_preview_png_station_h, docs_campus_network_preview_png_station_i [EXTRACTED 1.00]
- **Outer Campus Perimeter Road Ring (A-B-C-D-E-F-G-H-I)** — docs_campus_network_preview_svg_station_a, docs_campus_network_preview_svg_station_b, docs_campus_network_preview_svg_station_c, docs_campus_network_preview_svg_station_d, docs_campus_network_preview_svg_station_e, docs_campus_network_preview_svg_station_f, docs_campus_network_preview_svg_station_g, docs_campus_network_preview_svg_station_h, docs_campus_network_preview_svg_station_i [EXTRACTED 1.00]
- **SVG Rendering Layer Stack (Background -> Loops -> Pavement -> Bidirectional Lanes -> Stops -> Buses -> Depots -> Legend)** — docs_campus_network_preview_svg_layer_background, docs_campus_network_preview_svg_layer_route_loops, docs_campus_network_preview_svg_layer_road_pavement, docs_campus_network_preview_svg_layer_bidirectional_roads, docs_campus_network_preview_svg_layer_stations, docs_campus_network_preview_svg_layer_bus_markers, docs_campus_network_preview_svg_layer_depots, docs_campus_network_preview_svg_legend [EXTRACTED 1.00]
- **V5 Priority/FIFO & Anti-Starvation Interactive Demo Workflow** — docs_huong_dan_su_dung_campus_bus_phan_3_registration_priority_queue, docs_huong_dan_su_dung_campus_bus_phan_3b_v5_demo_scenarios, docs_huong_dan_su_dung_campus_bus_v5_demo_scenarios, docs_huong_dan_su_dung_campus_bus_anti_starvation_boost, docs_huong_dan_su_dung_campus_bus_v5_simulation_clock [EXTRACTED 1.00]
- **v3.1.0 Excel Rubric & 90/90 Multi-Layer Test Acceptance Evaluation** — docs_huong_dan_su_dung_campus_bus_phan_7a_general_dsa_rubric, docs_huong_dan_su_dung_campus_bus_phan_7b_basic_advanced_rubric, docs_huong_dan_su_dung_campus_bus_do_an_nhom_rubric, docs_huong_dan_su_dung_campus_bus_test_rubric_90_of_90, docs_huong_dan_su_dung_campus_bus_wcag_aa_flattened_ui, docs_huong_dan_su_dung_campus_bus_dom_reconciliation_250ms [EXTRACTED 1.00]
- **v3.1.0 Shift-Window, Clock-Synced & Deferred-at-Depot Trip Lifecycle** — docs_huong_dan_su_dung_campus_bus_phan_2_trip_management, huong_dan_su_dung_campus_bus_trip_shift_window, docs_huong_dan_su_dung_campus_bus_clock_synced_trip_editing, docs_huong_dan_su_dung_campus_bus_deferred_depot_apply, docs_huong_dan_su_dung_campus_bus_fleet_invariants, docs_huong_dan_su_dung_campus_bus_sqlite_wal_persistence [EXTRACTED 1.00]
- **V5 Interactive Queue & Anti-Starvation Demo Scenarios** — docs_update_v5_milestone, docs_update_v5_priority_vs_fifo_scenario, docs_update_v5_anti_starvation_scenario, docs_update_v5_normal_reset_scenario, docs_update_v5_test_results_suite [EXTRACTED 1.00]
- **Core Custom Data Structures & Dispatch Algorithms Evaluated in Excel Rubric** — huong_dan_su_dung_campus_bus_priority_queue_anti_starvation, huong_dan_su_dung_campus_bus_approach_segment_traffic_jam, huong_dan_su_dung_campus_bus_chained_hashmap_lookup, huong_dan_su_dung_campus_bus_csv_sample_validator, huong_dan_su_dung_campus_bus_section_7a_rubric_general, huong_dan_su_dung_campus_bus_section_7b_rubric_basic_advanced [EXTRACTED 1.00]
- **v3.1.0 Presentation-Ready Dashboard: 250ms DOM Stability, WCAG AA UI, V5 Controls & Auto-Rebuild** — huong_dan_su_dung_campus_bus_v5_sim_clock_controls, huong_dan_su_dung_campus_bus_dom_reconciliation_250ms, huong_dan_su_dung_campus_bus_wcag_aa_flattened_ui, docs_huong_dan_su_dung_campus_bus_v5_demo_scenarios, huong_dan_su_dung_campus_bus_auto_rebuild_launcher [EXTRACTED 1.00]
- **v3.1.0 Trip Shift Window, Clock-Synced Editing & Deferred Depot Apply Lifecycle** — huong_dan_su_dung_campus_bus_trip_shift_window, huong_dan_su_dung_campus_bus_clock_synchronized_trip_editing, huong_dan_su_dung_campus_bus_deferred_depot_apply, huong_dan_su_dung_campus_bus_one_bus_one_trip_invariant, huong_dan_su_dung_campus_bus_sqlite_wal_persistence [EXTRACTED 1.00]
- **Split-Canvas Operations Workbench Implementation Triad** — readme_split_canvas_workbench, frontend_design_split_canvas_layout, frontend_index_cmd_header, frontend_index_summary_strip, frontend_index_campus_map_stage [EXTRACTED 1.00]
- **B-K Dual-Bus Corridor with Red Alert / Congestion Indicator** — docs_campus_network_preview_png_station_b, docs_campus_network_preview_png_station_k, docs_campus_network_preview_png_bus_04, docs_campus_network_preview_png_bus_10, docs_campus_network_preview_png_congestion_indicator [INFERRED 0.85]
- **Central East-West Transit Spine (I-J-L-K-E)** — docs_campus_network_preview_svg_station_i, docs_campus_network_preview_svg_station_j, docs_campus_network_preview_svg_station_l, docs_campus_network_preview_svg_station_k, docs_campus_network_preview_svg_station_e [INFERRED 0.95]
- **Multi-Layer Verification Pyramid (C++ Core, Directional Traffic, HTTP Smoke, Frontend Regressions, E2E)** — docs_test_report_qa_overview, backend_tests_test_report_core_suite, backend_tests_route_direction_traffic_report_suite, backend_tests_http_smoke_report_suite, frontend_tests_map_layout_report_suite, frontend_tests_navigation_routes_report_suite, frontend_tests_select_preserve_report_suite [INFERRED 0.95]
- **Iterative Release Evolution (Dispatch -> V2 -> V3 -> V4 -> V4.1 -> V5)** — docs_update_dispatch_milestone, docs_update_v2_milestone, docs_update_v3_milestone, docs_update_v4_milestone, docs_update_v4_1_milestone, docs_update_v5_milestone [INFERRED 0.95]
- **Custom Data Structures Dispatch Backbone** — readme_custom_dsa_catalog, backend_include_structures_circularlinkedlist, backend_include_structures_linkedqueue, backend_include_structures_binaryheap, backend_include_structures_chainedhashmap [EXTRACTED 1.00]
- **Custom C++17 Data Structures Powering Dispatch Engine** — docs_architecture_circular_linked_list, docs_architecture_linked_queue, docs_architecture_binary_heap, docs_architecture_chained_hash_map, docs_architecture_engine_algorithms [EXTRACTED 1.00]
- **Local 4-Layer Client-Server Architecture Stack** — docs_architecture_system_overview, docs_architecture_engine_algorithms, docs_architecture_sqlite_schema, docs_architecture_http_server_layer, docs_architecture_frontend_modules [EXTRACTED 1.00]

## Communities (40 total, 2 thin omitted)

### Community 0 - "Core Dispatch Engine Class"
Cohesion: 0.05
Nodes (36): Engine, autoRun_, buses_, eventSeq_, logSeq_, onboard_, people_, queueMode_ (+28 more)

### Community 1 - "Releases, REST API & Tests"
Cohesion: 0.06
Nodes (50): Backend HTTP Smoke Test Report (11/11 PASS: Static UI, 5-Campus Seed, AutoRun Logs, Traffic Log, SQLite Recovery), Directional Traffic & Lane Geometry Regression Report (TC53, TC56, TC65-TC67; SUMMARY 67/0), Baseline Backend Core Test Report (TC01-TC77; SUMMARY 77/0), REST API Protocol (11 Endpoint Groups), C++ Unit & Business Logic Suite (79/79 PASS + CTest 1/1: Custom DSAs, Priority/Anti-Starvation, Traffic Sync, SQLite WAL), E2E Browser Visual Verification (1440x900 Split-Canvas Workbench, baoyu-design Tokens, Animate UI Spring Motion), HTTP Integration & SQLite Recovery Verification (verify_redesign.py + http_smoke.py 12/12 PASS), Campus Bus QA Verification Report (28/11/2026) (+42 more)

### Community 2 - "SQLite WAL Storage Layer"
Cohesion: 0.09
Nodes (35): SqliteStore, Engine::defaultEndTime(), Engine::defaultSchoolCode(), main(), col(), Db, p, ensureColumn() (+27 more)

### Community 3 - "Fleet, Stations & Build Config"
Cohesion: 0.05
Nodes (42): Bus, capacity, id, plate, plateCursor, replacementCount, replacementPlates, Station (+34 more)

### Community 4 - "Campus Network SVG Diagram"
Cohesion: 0.14
Nodes (41): Bus 01 (#2875d5, on A->B lane), Bus 02 (#d58b24, on F->G lane), Bus 03 (#239b75, on B->C lane), Bus 04 (#cf3f38 Red Alert Halo, on K->B lane), Bus 05 (#7857b8, on C->D lane), Bus 06 (#3d9dad, on E->K lane), Bus 07 (#cc6841, on K->G lane), Bus 08 (#2875d5, on L->J lane) (+33 more)

### Community 5 - "Engine Operations & Route Migration"
Cohesion: 0.09
Nodes (25): Engine::addBus(), Engine::addRoute(), Engine::addStation(), Engine::assignEntry(), Engine::assignUnassignedWaiting(), Engine::busById(), Engine::cancelWaiting(), Engine::dashboardJson() (+17 more)

### Community 6 - "HTTP Smoke & Demo Scripts"
Cohesion: 0.09
Nodes (12): logs(), post(), main(), request(), start_server(), stop_server(), arrow(), esc() (+4 more)

### Community 7 - "Trip Lifecycle & Depot Apply"
Cohesion: 0.15
Nodes (17): departureSeconds(), Engine::addTrip(), Engine::applyTripDeleteImmediate(), Engine::applyTripUpdateImmediate(), Engine::arriveAtNextStation(), Engine::deleteTrip(), Engine::eligibleTripIndices(), Engine::handleReturnToDepot() (+9 more)

### Community 8 - "Campus Network PNG Preview"
Cohesion: 0.14
Nodes (30): Bidirectional Dual-Lane Road Network (19 Segments, 2 Separate Lanes Each), Bus 01 (Blue Marker on A-B Segment), Bus 02 (Amber Marker on F-G Segment), Bus 03 (Green Marker on B-C Segment), Bus 04 (Red Ring Alert Marker on B-K Segment), Bus 05 (Purple Marker on C-D Segment), Bus 06 (Teal Marker on E-K Segment), Bus 07 (Terracotta Marker on G-K Segment) (+22 more)

### Community 9 - "Frontend API & Form Validation"
Cohesion: 0.10
Nodes (23): timeMinutes(), validateRegisterInput(), validateTrafficInput(), validateTripInput(), addDispatchLogEntry(), appendBackendEvents(), buildBackendNotification(), camera (+15 more)

### Community 10 - "ChainedHashMap & Entity Indices"
Cohesion: 0.16
Nodes (12): busIndex_, personIndex_, routeIndex_, tripIndex_, ChainedHashMap, buckets_, hash_, kMaxLoadFactor (+4 more)

### Community 11 - "Fleet UI & Select Controls"
Cohesion: 0.17
Nodes (26): buildBusOptions(), buildRouteOptions(), createCampusCard(), createFleetRowCard(), formatClockHMS(), formatWaitCountdown(), isTripDeferredByClock(), openEditModal() (+18 more)

### Community 13 - "Animate UI Motion & Themes"
Cohesion: 0.23
Nodes (19): Frontend ES Modules Architecture (tokens, motion, notifications, map3d), closeEditModal(), animateKpiValue(), animateTabPanelIn(), attachSpringButtons(), createMotionHighlight(), sync(), kpiNumericState (+11 more)

### Community 14 - "Root Guide PDF Core Specs"
Cohesion: 0.16
Nodes (22): Phần 3B · V5 — Thực hành 1 chạm với Kịch bản Demo (Priority/FIFO & Chống bỏ rơi), V5 1-Click Demo Scenarios (Priority vs FIFO, Anti-Starvation, Normal Reset), isTripAtDepot(), 90/90 C++ Unit Tests (NEW01-03, TC01-86, V3_CLOCK), 36 Frontend Tests & HTTP Integration Suites, ChainedHashMap<K, V> O(1) Average Entity Lookup (Auto-Rehash Load Factor > 0.75), Clock-Synchronized Trip Editing (#simClock Live Synchronization), Engine::importCsv Fault-Tolerant 6-Column Validator & trips_sample.csv (1 Valid + 3 Error Rows), Deferred Trip Update/Delete Applied at Origin Depot (atDepot Immediate vs In-Shift Pending) (+14 more)

### Community 15 - "3D Campus Map Renderer"
Cohesion: 0.18
Nodes (21): stationName(), applyMapLayerVisibility(), BUS_DEPOTS, busAnimations, drawCampusBuilding(), drawTree(), getDepotForRoute(), linePath() (+13 more)

### Community 17 - "Navigation & Route Tests"
Cohesion: 0.10
Nodes (17): assert, campusMap, fs, helperEnd, helperStart, html, jsApp, jsMap (+9 more)

### Community 18 - "Docs Guide PDF Workflows"
Cohesion: 0.26
Nodes (12): start_campus_bus.bat Automatic C++ Source Freshness Rebuild & Port Isolation, Clock-Synchronized Trip Editing (#simClock Sync), Phần 0 — Chuẩn bị trước khi chạy & Cài đặt từ A–Z, Phần 1 — Bàn điều khiển trung tâm & Bản đồ 3D (v3.1.0), Phần 2 — Thêm chuyến, Khung giờ HH:MM, Hẹn áp dụng tại bến & Khóa 2 lớp, Phần 3 — Đăng ký đi xe (Chọn Điểm đến) & Hàng đợi ưu tiên tại 5 Cơ sở, Phần 5 — Nhật ký sự cố kẹt xe (Giờ mô phỏng) & Máy soi lỗi tệp CSV mẫu, Phần 6 — Nhật ký điều phối (Giờ mô phỏng), Nút chuông & Đổi Sáng/Tối (+4 more)

### Community 19 - "ETA & Active Jam Calculation"
Cohesion: 0.21
Nodes (10): activeStationJamSeconds_, traffic_, delayByStop, Engine::activeJamSecondsAt(), Engine::etaMinutes(), Engine::priorityFor(), Engine::processCurrentStop(), Engine::reportTraffic() (+2 more)

### Community 20 - "CircularLinkedList Route Loop"
Cohesion: 0.20
Nodes (6): startIndex, CircularLinkedList, head_, tail_, CircularLinkedList<Stop>, Phần 4 — 3 Tuyến vòng kín & Cơ chế Kẹt đúng đoạn đường vào trạm

### Community 21 - "HTTP Server Sockets & Setup"
Cohesion: 0.14
Nodes (3): closeSocket(), HttpServer::HttpServer(), SocketHandle

### Community 22 - "CSV Import & Audit Errors"
Cohesion: 0.16
Nodes (12): importErrors_, ImportError, line, raw, reason, ImportResult, errors, imported (+4 more)

### Community 23 - "LinkedQueue FIFO Structure"
Cohesion: 0.21
Nodes (4): LinkedQueue, head_, tail_, LinkedQueue<QueueEntry>

### Community 24 - "HTTP Request Router & Parsers"
Cohesion: 0.32
Nodes (10): decode(), field(), HttpServer::run(), intField(), json(), parseForm(), parsePersonType(), readFile() (+2 more)

### Community 25 - "Map Layout Regression Tests"
Cohesion: 0.15
Nodes (7): assert, fs, headerBlock, html, js, path, root

### Community 26 - "Dashboard Sync & CSV UI"
Cohesion: 0.30
Nodes (12): api(), $all(), refresh(), renderCsvAuditTable(), runCsvImport(), submitForm(), switchOpsTab(), switchRoutesSubTab() (+4 more)

### Community 27 - "Select Preservation Tests"
Cohesion: 0.17
Nodes (8): fs, keepSelected, match, path, removedSelection, source, updateOptions, vm

### Community 28 - "Simulation Log Event Model"
Cohesion: 0.18
Nodes (11): simEvents_, SimEvent, busId, message, routeId, seq, stationId, status (+3 more)

### Community 29 - "Route, Stop & ETA Models"
Cohesion: 0.16
Nodes (11): EtaResult, minutes, tripId, Route, id, name, stops, Stop (+3 more)

### Community 30 - "BinaryHeap Priority Queue"
Cohesion: 0.36
Nodes (5): BinaryHeap, before_, data_, BinaryHeap<QueueEntry, Compare>, Custom Data Structures and Complexity Guarantees

### Community 31 - "Priority Queue Entry Model"
Cohesion: 0.20
Nodes (9): QueueEntry, assignedTripId, basePriority, boost, destinationStationId, personId, registrationSeq, stationId (+1 more)

### Community 32 - "Hash & List Internal Nodes"
Cohesion: 0.22
Nodes (7): Node, key, next, value, Node, next, value

### Community 33 - "Person & Priority Registration"
Cohesion: 0.25
Nodes (8): Person, disabled, finalYear, id, name, type, Engine::addPerson(), Engine::personById()

### Community 34 - "HttpServer Config & Entrypoint"
Cohesion: 0.33
Nodes (4): HttpServer, dbPath_, frontendDir_, port_

### Community 35 - "Dispatch Formatters & Campuses"
Cohesion: 0.40
Nodes (5): renderDispatchLogs(), CAMPUS_NAME_MAP, classifyDispatchCategory(), formatDispatchStatus(), SCHOOL_DISPLAY_NAME

### Community 36 - "Passenger Priority Categories"
Cohesion: 0.40
Nodes (5): PersonType, DisabledStudent, FacultyStaff, FinalYearStudent, OtherStudent

### Community 37 - "Pending Trip Action Enum"
Cohesion: 0.50
Nodes (4): PendingAction, Delete, None, Update

### Community 38 - "Linked Queue Internal Node"
Cohesion: 0.50
Nodes (3): Node, next, value

### Community 39 - "Excel Rubric & Test Evaluation"
Cohesion: 0.67
Nodes (4): Đồ_Án_Nhóm (2).xlsx — Đề tài STT 1 Project Rubric, Phần 7A — Bảng Đánh Giá Yêu Cầu Chung & CTDL (Đồ_Án_Nhóm (2).xlsx), Phần 7B — Bảng Đánh Giá Yêu Cầu Cơ Bản & Yêu Cầu Nâng Cao (Excel), v3.1.0 90/90 C++ Unit Tests & Multi-Layer Automated Verification Suite

## Knowledge Gaps
- **110 isolated node(s):** `dbPath_`, `frontendDir_`, `port_`, `Inline Theme Pre-Hydration Script and Stylesheets`, `TabsContents Directional Panel Transition` (+105 more)
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 258 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **2 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `Engine` connect `Core Dispatch Engine Class` to `Person & Priority Registration`, `SQLite WAL Storage Layer`, `Fleet, Stations & Build Config`, `HttpServer Config & Entrypoint`, `Engine Operations & Route Migration`, `Trip Lifecycle & Depot Apply`, `ChainedHashMap & Entity Indices`, `C++ Headers & Unit Test Harness`, `Root Guide PDF Core Specs`, `ETA & Active Jam Calculation`, `HTTP Server Sockets & Setup`, `CSV Import & Audit Errors`, `Simulation Log Event Model`, `Route, Stop & ETA Models`, `Priority Queue Entry Model`?**
  _High betweenness centrality (0.268) - this node is a cross-community bridge._
- **Are the 6 inferred relationships involving `Engine` (e.g. with `main()` and `main()`) actually correct?**
  _`Engine` has 6 INFERRED edges - model-reasoned connections that need verification._
- **What connects `dbPath_`, `frontendDir_`, `port_` to the rest of the system?**
  _110 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `Core Dispatch Engine Class` be split into smaller, more focused modules?**
  _Cohesion score 0.04563492063492063 - nodes in this community are weakly interconnected._
- **Why does `90/90 C++ Unit Tests (NEW01-03, TC01-86, V3_CLOCK), 36 Frontend Tests & HTTP Integration Suites` connect `Root Guide PDF Core Specs` to `HTTP Smoke & Demo Scripts`, `C++ Headers & Unit Test Harness`, `Navigation & Route Tests`, `Docs Guide PDF Workflows`, `Map Layout Regression Tests`, `Select Preservation Tests`?**
  _High betweenness centrality (0.077) - this node is a cross-community bridge._
- **Are the 3 inferred relationships involving `NotificationCenter` (e.g. with `Frontend ES Modules Architecture (tokens, motion, notifications, map3d)` and `Phần 6 — Nhật ký điều phối (Giờ mô phỏng), Nút chuông & Đổi Sáng/Tối`) actually correct?**
  _`NotificationCenter` has 3 INFERRED edges - model-reasoned connections that need verification._
- **Should `Releases, REST API & Tests` be split into smaller, more focused modules?**
  _Cohesion score 0.06038961038961039 - nodes in this community are weakly interconnected._