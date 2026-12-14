# Graph Report - bus-dispatch-main  (2026-12-14)

## Corpus Check
- 9 files · ~56,304 words
- Verdict: corpus is large enough that graph structure adds value.

## Summary
- 844 nodes · 2074 edges · 39 communities (37 shown, 2 thin omitted)
- Extraction: 93% EXTRACTED · 7% INFERRED · 0% AMBIGUOUS · INFERRED: 151 edges (avg confidence: 0.91)
- Token cost: 0 input · 0 output

## Community Hubs (Navigation)
- Releases, REST API & Tests
- HTTP Server & Person Types
- Jam Tracking & Pending Actions
- Navigation & Excel Audit Specs
- Campus Network SVG Diagram
- HTTP Smoke & Demo Scripts
- Frontend API & Form Validation
- Core Dispatch Engine Class
- Engine Queue & Tick Loop
- Campus Network PNG Preview
- SQLite WAL Storage Layer
- ChainedHashMap & Entity Indices
- Trip Lifecycle & Depot Apply
- Trip Model & Scheduling State
- Animate UI Motion & Themes
- 3D Campus Map Renderer
- Person Lookup & Stations Map
- Toast Notification Center
- Fleet UI & Select Controls
- CircularLinkedList Route Loop
- Dashboard Sync & CSV UI
- LinkedQueue FIFO Structure
- Engine Header & ETA Result
- Bus Fleet & Plate Pool Model
- Queue Modes & Traffic Events
- Simulation Log Event Model
- Priority Queue Entry Model
- BinaryHeap Priority Queue
- Trip Creation & Validation
- Simulation Clock & Telemetry
- Route, Stop & Stops Model
- HashMap Chain Node
- Passenger Assignment & Priority
- CSV Import Error Model
- ETA & Active Jam Calculation
- Dispatch Formatters & Campuses
- TripStatus Enum States
- LinkedQueue Internal Node

## God Nodes (most connected - your core abstractions)
1. `Engine` - 154 edges
2. `Trip` - 39 edges
3. `ChainedHashMap` - 25 edges
4. `Frontend ES Modules Architecture (tokens, motion, notifications, map3d)` - 24 edges
5. `NotificationCenter` - 23 edges
6. `Custom Data Structures and Complexity Guarantees` - 22 edges
7. `LinkedQueue` - 21 edges
8. `CircularLinkedList` - 21 edges
9. `Engine Core Operations & Verified Asymptotic Complexity` - 20 edges
10. `BinaryHeap` - 19 edges

## Surprising Connections (you probably didn't know these)
- `ChainedHashMap<K, V> O(1) Average Entity Lookup (Auto-Rehash Load Factor > 0.75)` --references--> `ChainedHashMap`  [EXTRACTED]
  HUONG_DAN_SU_DUNG_CAMPUS_BUS.pdf → backend/include/structures.hpp
- `Phần 6 — Nhật ký điều phối (Giờ mô phỏng), Nút chuông & Đổi Sáng/Tối` --conceptually_related_to--> `NotificationCenter`  [INFERRED]
  docs/HUONG_DAN_SU_DUNG_CAMPUS_BUS.pdf → frontend/js/notifications.js
- `SQLite 3 WAL Persistence (busy_timeout 5000ms), end_time/Pending State & Clean/--resume Startup` --conceptually_related_to--> `SqliteStore::load()`  [INFERRED]
  HUONG_DAN_SU_DUNG_CAMPUS_BUS.pdf → backend/src/storage.cpp
- `SQLite 3 WAL Persistence, busy_timeout & Clean Startup (--resume)` --conceptually_related_to--> `SqliteStore::save()`  [INFERRED]
  docs/HUONG_DAN_SU_DUNG_CAMPUS_BUS.pdf → backend/src/storage.cpp
- `SQLite 3 WAL Persistence (busy_timeout 5000ms), end_time/Pending State & Clean/--resume Startup` --conceptually_related_to--> `SqliteStore::save()`  [INFERRED]
  HUONG_DAN_SU_DUNG_CAMPUS_BUS.pdf → backend/src/storage.cpp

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
- **Iterative Release Evolution (Dispatch -> V2 -> V3 -> V4 -> V4.1 -> V5)** — docs_update_dispatch_milestone, docs_update_v2_milestone, docs_update_v3_milestone, docs_update_v4_milestone, docs_update_v4_1_milestone, docs_update_v5_milestone [INFERRED 0.95]
- **Custom C++17 Data Structures & Dispatch Engine Core** — docs_architecture_circular_linked_list, docs_architecture_linked_queue, docs_architecture_binary_heap, docs_architecture_chained_hash_map, docs_architecture_engine_algorithms [EXTRACTED 1.00]
- **Three-Tier QA Verification Pyramid (C++ Unit + HTTP/SQLite + Browser E2E)** — docs_test_report_qa_overview, docs_test_report_cpp_unit_suite, docs_test_report_http_redesign_checks, docs_test_report_e2e_browser_ui [EXTRACTED 1.00]
- **Core Campus Bus Dispatch & Persistence Capabilities** — readme_campus_network_and_fleet, readme_queue_dispatch_modes, readme_localized_traffic_jam_model, readme_csv_six_column_audit, readme_sqlite_wal_clean_start [EXTRACTED 1.00]

## Communities (39 total, 2 thin omitted)

### Community 0 - "Releases, REST API & Tests"
Cohesion: 0.05
Nodes (62): main(), Backend HTTP Smoke Test Report (11/11 PASS: Static UI, 5-Campus Seed, AutoRun Logs, Traffic Log, SQLite Recovery), Directional Traffic & Lane Geometry Regression Report (TC53, TC56, TC65-TC67; SUMMARY 67/0), Baseline Backend Core Test Report (TC01-TC77; SUMMARY 77/0), SQLite::SQLite3 External Package, Winsock2 (ws2_32) Windows Socket Library, CMake Project bus_dispatch (C++17), Library Target bus_core (engine.cpp, storage.cpp) (+54 more)

### Community 1 - "HTTP Server & Person Types"
Cohesion: 0.05
Nodes (27): PersonType, DisabledStudent, FacultyStaff, FinalYearStudent, OtherStudent, HttpServer, dbPath_, frontendDir_ (+19 more)

### Community 2 - "Jam Tracking & Pending Actions"
Cohesion: 0.08
Nodes (46): activeStationJamSeconds_, PendingAction, Delete, None, Update, delayByStop, start_campus_bus.bat Automatic C++ Source Freshness Rebuild & Port Isolation, Clock-Synchronized Trip Editing (#simClock Sync) (+38 more)

### Community 3 - "Navigation & Excel Audit Specs"
Cohesion: 0.05
Nodes (34): Phần 7B — Bảng Đánh Giá Yêu Cầu Cơ Bản & Yêu Cầu Nâng Cao (Excel), v3.1.0 90/90 C++ Unit Tests & Multi-Layer Automated Verification Suite, assert, fs, headerBlock, html, js, path (+26 more)

### Community 4 - "Campus Network SVG Diagram"
Cohesion: 0.14
Nodes (41): Bus 01 (#2875d5, on A->B lane), Bus 02 (#d58b24, on F->G lane), Bus 03 (#239b75, on B->C lane), Bus 04 (#cf3f38 Red Alert Halo, on K->B lane), Bus 05 (#7857b8, on C->D lane), Bus 06 (#3d9dad, on E->K lane), Bus 07 (#cc6841, on K->G lane), Bus 08 (#2875d5, on L->J lane) (+33 more)

### Community 5 - "HTTP Smoke & Demo Scripts"
Cohesion: 0.09
Nodes (12): logs(), post(), main(), request(), start_server(), stop_server(), arrow(), esc() (+4 more)

### Community 6 - "Frontend API & Form Validation"
Cohesion: 0.08
Nodes (30): timeMinutes(), validateRegisterInput(), validateTrafficInput(), validateTripInput(), addDispatchLogEntry(), $all(), appendBackendEvents(), buildBackendNotification() (+22 more)

### Community 7 - "Core Dispatch Engine Class"
Cohesion: 0.06
Nodes (9): Engine, autoRun_, eventSeq_, logSeq_, registrationSeq_, rng_, simElapsedSeconds_, Engine::validSchoolCode() (+1 more)

### Community 8 - "Engine Queue & Tick Loop"
Cohesion: 0.12
Nodes (19): Engine::activeJamSecondsAt(), Engine::addRoute(), Engine::busById(), Engine::cancelWaiting(), Engine::Engine(), Engine::logsJson(), Engine::passengersOn(), Engine::rebuildIndices() (+11 more)

### Community 9 - "Campus Network PNG Preview"
Cohesion: 0.14
Nodes (30): Bidirectional Dual-Lane Road Network (19 Segments, 2 Separate Lanes Each), Bus 01 (Blue Marker on A-B Segment), Bus 02 (Amber Marker on F-G Segment), Bus 03 (Green Marker on B-C Segment), Bus 04 (Red Ring Alert Marker on B-K Segment), Bus 05 (Purple Marker on C-D Segment), Bus 06 (Teal Marker on E-K Segment), Bus 07 (Terracotta Marker on G-K Segment) (+22 more)

### Community 10 - "SQLite WAL Storage Layer"
Cohesion: 0.17
Nodes (20): SqliteStore, Engine::defaultSchoolCode(), col(), Db, p, ensureColumn(), exec(), hasColumn() (+12 more)

### Community 11 - "ChainedHashMap & Entity Indices"
Cohesion: 0.16
Nodes (12): busIndex_, personIndex_, routeIndex_, tripIndex_, ChainedHashMap, buckets_, hash_, kMaxLoadFactor (+4 more)

### Community 12 - "Trip Lifecycle & Depot Apply"
Cohesion: 0.24
Nodes (14): departureSeconds(), Engine::applyTripUpdateImmediate(), Engine::arriveAtNextStation(), Engine::deleteTrip(), Engine::eligibleTripIndices(), Engine::etaMinutes(), Engine::handleReturnToDepot(), Engine::migrateLegacyDemoRoutes() (+6 more)

### Community 13 - "Trip Model & Scheduling State"
Cohesion: 0.09
Nodes (22): Trip, busId, completedLaps, currentIndex, departureTime, dwellRemaining, endTime, freeSeats (+14 more)

### Community 14 - "Animate UI Motion & Themes"
Cohesion: 0.24
Nodes (18): Frontend ES Modules Architecture (tokens, motion, notifications, map3d), animateKpiValue(), animateTabPanelIn(), attachSpringButtons(), createMotionHighlight(), sync(), kpiNumericState, playFlipStack() (+10 more)

### Community 15 - "3D Campus Map Renderer"
Cohesion: 0.21
Nodes (20): esc(), stationName(), statusMeta(), applyMapLayerVisibility(), busAnimations, drawCampusBuilding(), drawTree(), getDepotForRoute() (+12 more)

### Community 16 - "Person Lookup & Stations Map"
Cohesion: 0.11
Nodes (16): people_, stations_, Person, disabled, finalYear, id, name, type (+8 more)

### Community 18 - "Fleet UI & Select Controls"
Cohesion: 0.20
Nodes (16): Phần 1 — Bàn điều khiển trung tâm & Bản đồ 3D (v3.1.0), createCampusCard(), createFleetRowCard(), formatClockHMS(), formatWaitCountdown(), isTripDeferredByClock(), parseDepartureSeconds(), renderFleetList() (+8 more)

### Community 19 - "CircularLinkedList Route Loop"
Cohesion: 0.18
Nodes (7): startIndex, CircularLinkedList, head_, tail_, CircularLinkedList<Stop>, Đồ_Án_Nhóm (2).xlsx — Đề tài STT 1 Project Rubric, Phần 7A — Bảng Đánh Giá Yêu Cầu Chung & CTDL (Đồ_Án_Nhóm (2).xlsx)

### Community 20 - "Dashboard Sync & CSV UI"
Cohesion: 0.24
Nodes (16): api(), buildBusOptions(), buildRouteOptions(), openEditModal(), refresh(), render(), renderCsvAuditTable(), renderIncidentLog() (+8 more)

### Community 21 - "LinkedQueue FIFO Structure"
Cohesion: 0.21
Nodes (4): LinkedQueue, head_, tail_, LinkedQueue<QueueEntry>

### Community 22 - "Engine Header & ETA Result"
Cohesion: 0.17
Nodes (8): onboard_, EtaResult, minutes, tripId, Passenger, destinationStationId, personId, tripId

### Community 23 - "Bus Fleet & Plate Pool Model"
Cohesion: 0.20
Nodes (9): Bus, capacity, id, plate, plateCursor, replacementCount, replacementPlates, buses_ (+1 more)

### Community 24 - "Queue Modes & Traffic Events"
Cohesion: 0.24
Nodes (9): queueMode_, traffic_, QueueMode, FIFO, Priority, Engine::priorityFor(), Engine::processCurrentStop(), toString() (+1 more)

### Community 25 - "Simulation Log Event Model"
Cohesion: 0.18
Nodes (11): simEvents_, SimEvent, busId, message, routeId, seq, stationId, status (+3 more)

### Community 26 - "Priority Queue Entry Model"
Cohesion: 0.18
Nodes (10): waiting_, QueueEntry, assignedTripId, basePriority, boost, destinationStationId, personId, registrationSeq (+2 more)

### Community 27 - "BinaryHeap Priority Queue"
Cohesion: 0.38
Nodes (5): BinaryHeap, before_, data_, BinaryHeap<QueueEntry, Compare>, Custom Data Structures and Complexity Guarantees

### Community 28 - "Trip Creation & Validation"
Cohesion: 0.24
Nodes (6): Engine::addBus(), Engine::addTrip(), Engine::defaultEndTime(), Engine::importCsv(), Engine::rotateBusVehicle(), trim()

### Community 29 - "Simulation Clock & Telemetry"
Cohesion: 0.20
Nodes (7): simStepCount_, TrafficEvent, affectedTrips, delayMinutes, eventSeq, stationId, timestamp

### Community 30 - "Route, Stop & Stops Model"
Cohesion: 0.20
Nodes (9): routes_, Route, id, name, stops, Stop, minutesToNext, secondsToNext (+1 more)

### Community 31 - "HashMap Chain Node"
Cohesion: 0.22
Nodes (7): Node, key, next, value, Node, next, value

### Community 32 - "Passenger Assignment & Priority"
Cohesion: 0.28
Nodes (5): Engine::addPerson(), Engine::applyTripDeleteImmediate(), Engine::assignUnassignedWaiting(), Engine::preloadPassenger(), Engine::registerWaiting()

### Community 33 - "CSV Import Error Model"
Cohesion: 0.22
Nodes (9): importErrors_, ImportError, line, raw, reason, ImportResult, errors, imported (+1 more)

### Community 34 - "ETA & Active Jam Calculation"
Cohesion: 0.29
Nodes (3): Engine::assignEntry(), Engine::dashboardJson(), Engine::reportTraffic()

### Community 35 - "Dispatch Formatters & Campuses"
Cohesion: 0.33
Nodes (6): renderDispatchLogs(), setHtmlIfChanged(), CAMPUS_NAME_MAP, classifyDispatchCategory(), formatDispatchStatus(), SCHOOL_DISPLAY_NAME

### Community 36 - "TripStatus Enum States"
Cohesion: 0.33
Nodes (6): TripStatus, Arrived, Congested, Moving, Scheduled, Stopped

### Community 38 - "LinkedQueue Internal Node"
Cohesion: 0.50
Nodes (3): Node, next, value

## Knowledge Gaps
- **110 isolated node(s):** `buckets_`, `p`, `p`, `head_`, `head_` (+105 more)
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 258 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **2 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `Engine` connect `Core Dispatch Engine Class` to `Releases, REST API & Tests`, `HTTP Server & Person Types`, `Jam Tracking & Pending Actions`, `Engine Queue & Tick Loop`, `SQLite WAL Storage Layer`, `ChainedHashMap & Entity Indices`, `Trip Lifecycle & Depot Apply`, `Trip Model & Scheduling State`, `Person Lookup & Stations Map`, `Engine Header & ETA Result`, `Bus Fleet & Plate Pool Model`, `Queue Modes & Traffic Events`, `Simulation Log Event Model`, `Priority Queue Entry Model`, `Trip Creation & Validation`, `Simulation Clock & Telemetry`, `Route, Stop & Stops Model`, `Passenger Assignment & Priority`, `CSV Import Error Model`, `ETA & Active Jam Calculation`?**
  _High betweenness centrality (0.248) - this node is a cross-community bridge._
- **Are the 3 inferred relationships involving `Engine` (e.g. with `main()` and `main()`) actually correct?**
  _`Engine` has 3 INFERRED edges - model-reasoned connections that need verification._
- **What connects `buckets_`, `p`, `p` to the rest of the system?**
  _110 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `Releases, REST API & Tests` be split into smaller, more focused modules?**
  _Cohesion score 0.05438184663536776 - nodes in this community are weakly interconnected._
- **Why does `90/90 C++ Unit Tests (NEW01-03, TC01-86, V3_CLOCK), 36 Frontend Tests & HTTP Integration Suites` connect `Jam Tracking & Pending Actions` to `HTTP Server & Person Types`, `Navigation & Excel Audit Specs`, `HTTP Smoke & Demo Scripts`?**
  _High betweenness centrality (0.076) - this node is a cross-community bridge._
- **Are the 2 inferred relationships involving `Frontend ES Modules Architecture (tokens, motion, notifications, map3d)` (e.g. with `Split-Canvas Operations Workbench UI` and `E2E Browser Visual Verification (1440x900 Split-Canvas Workbench, baoyu-design Tokens, Animate UI Spring Motion)`) actually correct?**
  _`Frontend ES Modules Architecture (tokens, motion, notifications, map3d)` has 2 INFERRED edges - model-reasoned connections that need verification._
- **Should `HTTP Server & Person Types` be split into smaller, more focused modules?**
  _Cohesion score 0.053005464480874315 - nodes in this community are weakly interconnected._