# Graph Report - bus-dispatch-main  (2026-12-14)

## Corpus Check
- 5 files · ~56,250 words
- Verdict: corpus is large enough that graph structure adds value.

## Summary
- 841 nodes · 2095 edges · 32 communities (31 shown, 1 thin omitted)
- Extraction: 92% EXTRACTED · 8% INFERRED · 0% AMBIGUOUS · INFERRED: 162 edges (avg confidence: 0.91)
- Token cost: 0 input · 0 output

## Community Hubs (Navigation)
- Core Dispatch Engine Class
- Custom Data Structures & Indices
- Releases, REST API & Tests
- Jam Tracking & Pending Actions
- Navigation & Excel Audit Specs
- SQLite WAL Storage Layer
- Campus Network SVG Diagram
- HTTP Smoke & Demo Scripts
- Frontend API & Form Validation
- Campus Network PNG Preview
- POSIX/Winsock HTTP Utilities
- Animate UI Motion & Themes
- Fleet Cards & Modal Controls
- Trip Model & Scheduling State
- Engine Header & ETA Result
- 3D Campus Map Renderer
- Toast Notification Center
- Engine Internal Containers
- C++ Unit Test Harness
- Station Topology & Coordinates
- Simulation Clock & Telemetry
- Priority Queue Entry Model
- Simulation Log Event Model
- Bus Fleet & Plate Pool Model
- Entity Lookups & Person Model
- Route, Stop & Stops Model
- Dispatch Formatters & Timers
- HttpServer Class & Loop
- Dashboard Sync & CSV Import UI
- TripStatus Enum States
- Onboard Passenger Model
- PersonType Priority Enum

## God Nodes (most connected - your core abstractions)
1. `Engine` - 155 edges
2. `Trip` - 39 edges
3. `ChainedHashMap` - 26 edges
4. `Engine Core Operations & Verified Asymptotic Complexity (v3.1.2.1, O(N + W log W))` - 25 edges
5. `Frontend ES Modules Architecture (tokens, motion, notifications, map3d)` - 24 edges
6. `NotificationCenter` - 23 edges
7. `CircularLinkedList` - 22 edges
8. `Custom Data Structures and Complexity Guarantees` - 22 edges
9. `LinkedQueue` - 21 edges
10. `renderMap()` - 20 edges

## Surprising Connections (you probably didn't know these)
- `Dual Passenger Queue Modes and Starvation Boost` --semantically_similar_to--> `Spring Dialogs, FLIP Toast Stack, and Tactile Buttons`  [INFERRED] [semantically similar]
  README.md → frontend/DESIGN.md
- `250ms In-Place DOM Reconciliation & Focus-Safe Controls` --conceptually_related_to--> `renderFleetList()`  [INFERRED]
  docs/HUONG_DAN_SU_DUNG_CAMPUS_BUS.pdf → frontend/js/app.js
- `250ms In-Place DOM Reconciliation & Focus-Safe Controls` --conceptually_related_to--> `updateFleetRowCard()`  [INFERRED]
  docs/HUONG_DAN_SU_DUNG_CAMPUS_BUS.pdf → frontend/js/app.js
- `250ms In-Place DOM Reconciliation & Focus-Safe Controls` --conceptually_related_to--> `updateSelectOptionsPreservingSelection()`  [INFERRED]
  docs/HUONG_DAN_SU_DUNG_CAMPUS_BUS.pdf → frontend/js/formatters.js
- `WCAG AA Flattened Fleet UI, Type Hierarchy & Static Connection Dot (v3.1.0)` --conceptually_related_to--> `createFleetRowCard()`  [INFERRED]
  docs/HUONG_DAN_SU_DUNG_CAMPUS_BUS.pdf → frontend/js/app.js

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

## Communities (32 total, 1 thin omitted)

### Community 0 - "Core Dispatch Engine Class"
Cohesion: 0.05
Nodes (66): Engine, autoRun_, eventSeq_, logSeq_, queueMode_, registrationSeq_, rng_, simElapsedSeconds_ (+58 more)

### Community 1 - "Custom Data Structures & Indices"
Cohesion: 0.05
Nodes (37): busIndex_, personIndex_, routeIndex_, tripIndex_, BinaryHeap, before_, data_, ChainedHashMap (+29 more)

### Community 2 - "Releases, REST API & Tests"
Cohesion: 0.07
Nodes (50): Backend HTTP Smoke Test Report (11/11 PASS: Static UI, 5-Campus Seed, AutoRun Logs, Traffic Log, SQLite Recovery), Directional Traffic & Lane Geometry Regression Report (TC53, TC56, TC65-TC67; SUMMARY 67/0), Baseline Backend Core Test Report (TC01-TC77; SUMMARY 77/0), REST API Protocol (16 Endpoint Rows), C++ Unit & Business Logic Suite (95/95 PASS, SUMMARY|95|0, TC01-TC91), E2E Browser Visual Verification (1440x900 Split-Canvas Workbench, baoyu-design Tokens, Animate UI Spring Motion), HTTP Integration & Redesign Verification (verify_redesign.py 2/2 PASS + http_smoke.py 12/12 PASS), Campus Bus QA Verification Report (14/12/2026, v3.1.2.1) (+42 more)

### Community 3 - "Jam Tracking & Pending Actions"
Cohesion: 0.07
Nodes (46): activeStationJamSeconds_, PendingAction, Delete, None, Update, delayByStop, departureTime, endTime (+38 more)

### Community 4 - "Navigation & Excel Audit Specs"
Cohesion: 0.05
Nodes (34): Phần 7B — Bảng Đánh Giá Yêu Cầu Cơ Bản & Yêu Cầu Nâng Cao (Excel), v3.1.0 90/90 C++ Unit Tests & Multi-Layer Automated Verification Suite, assert, fs, headerBlock, html, js, path (+26 more)

### Community 5 - "SQLite WAL Storage Layer"
Cohesion: 0.10
Nodes (30): SqliteStore, Engine::defaultSchoolCode(), main(), col(), Db, p, ensureColumn(), exec() (+22 more)

### Community 6 - "Campus Network SVG Diagram"
Cohesion: 0.14
Nodes (41): Bus 01 (#2875d5, on A->B lane), Bus 02 (#d58b24, on F->G lane), Bus 03 (#239b75, on B->C lane), Bus 04 (#cf3f38 Red Alert Halo, on K->B lane), Bus 05 (#7857b8, on C->D lane), Bus 06 (#3d9dad, on E->K lane), Bus 07 (#cc6841, on K->G lane), Bus 08 (#2875d5, on L->J lane) (+33 more)

### Community 7 - "HTTP Smoke & Demo Scripts"
Cohesion: 0.09
Nodes (12): logs(), post(), main(), request(), start_server(), stop_server(), arrow(), esc() (+4 more)

### Community 8 - "Frontend API & Form Validation"
Cohesion: 0.08
Nodes (30): timeMinutes(), validateRegisterInput(), validateTrafficInput(), validateTripInput(), addDispatchLogEntry(), $all(), appendBackendEvents(), buildBackendNotification() (+22 more)

### Community 9 - "Campus Network PNG Preview"
Cohesion: 0.14
Nodes (30): Bidirectional Dual-Lane Road Network (19 Segments, 2 Separate Lanes Each), Bus 01 (Blue Marker on A-B Segment), Bus 02 (Amber Marker on F-G Segment), Bus 03 (Green Marker on B-C Segment), Bus 04 (Red Ring Alert Marker on B-K Segment), Bus 05 (Purple Marker on C-D Segment), Bus 06 (Teal Marker on E-K Segment), Bus 07 (Terracotta Marker on G-K Segment) (+22 more)

### Community 10 - "POSIX/Winsock HTTP Utilities"
Cohesion: 0.15
Nodes (13): closeSocket(), decode(), field(), HttpServer::HttpServer(), HttpServer::run(), intField(), json(), parseForm() (+5 more)

### Community 11 - "Animate UI Motion & Themes"
Cohesion: 0.18
Nodes (22): Frontend ES Modules Architecture (tokens, motion, notifications, map3d), TabsContents Directional Panel Transition, closeEditModal(), nowClock(), ROAD_LANE_OFFSET, animateKpiValue(), animateTabPanelIn(), attachSpringButtons() (+14 more)

### Community 12 - "Fleet Cards & Modal Controls"
Cohesion: 0.18
Nodes (21): buildBusOptions(), buildRouteOptions(), createCampusCard(), createFleetRowCard(), openEditModal(), render(), renderDispatchLogs(), renderFleetList() (+13 more)

### Community 13 - "Trip Model & Scheduling State"
Cohesion: 0.10
Nodes (21): Trip, busId, completedLaps, currentIndex, dwellRemaining, freeSeats, id, lastDwellSeconds (+13 more)

### Community 14 - "Engine Header & ETA Result"
Cohesion: 0.13
Nodes (3): EtaResult, minutes, tripId

### Community 15 - "3D Campus Map Renderer"
Cohesion: 0.21
Nodes (19): stationName(), statusMeta(), applyMapLayerVisibility(), busAnimations, drawCampusBuilding(), drawTree(), getDepotForRoute(), linePath() (+11 more)

### Community 17 - "Engine Internal Containers"
Cohesion: 0.15
Nodes (13): importErrors_, people_, simEvents_, trips_, waiting_, ImportError, line, raw (+5 more)

### Community 18 - "C++ Unit Test Harness"
Cohesion: 0.20
Nodes (4): findWait(), fixture(), hasPassenger(), test()

### Community 19 - "Station Topology & Coordinates"
Cohesion: 0.18
Nodes (10): stations_, Station, campus, id, name, x, y, seedDemoData() (+2 more)

### Community 20 - "Simulation Clock & Telemetry"
Cohesion: 0.20
Nodes (7): simStepCount_, TrafficEvent, affectedTrips, delayMinutes, eventSeq, stationId, timestamp

### Community 21 - "Priority Queue Entry Model"
Cohesion: 0.20
Nodes (9): QueueEntry, assignedTripId, basePriority, boost, destinationStationId, personId, registrationSeq, stationId (+1 more)

### Community 22 - "Simulation Log Event Model"
Cohesion: 0.20
Nodes (10): SimEvent, busId, message, routeId, seq, stationId, status, timestamp (+2 more)

### Community 23 - "Bus Fleet & Plate Pool Model"
Cohesion: 0.22
Nodes (8): Bus, capacity, id, plate, plateCursor, replacementCount, replacementPlates, buses_

### Community 24 - "Entity Lookups & Person Model"
Cohesion: 0.25
Nodes (6): Person, disabled, finalYear, id, name, type

### Community 25 - "Route, Stop & Stops Model"
Cohesion: 0.22
Nodes (9): routes_, Route, id, name, stops, Stop, minutesToNext, secondsToNext (+1 more)

### Community 26 - "Dispatch Formatters & Timers"
Cohesion: 0.39
Nodes (9): formatClockHMS(), formatWaitCountdown(), isTripDeferredByClock(), parseDepartureSeconds(), setTextIfChanged(), simClockTimeOfDaySec(), syncEditModalClockState(), updateFleetRowCard() (+1 more)

### Community 27 - "HttpServer Class & Loop"
Cohesion: 0.25
Nodes (6): HttpServer, dbPath_, frontendDir_, port_, Cross-Platform Single-Threaded select() TCP HTTP Server & Simulation Loop, Local 4-Layer Client-Server Architecture

### Community 28 - "Dashboard Sync & CSV Import UI"
Cohesion: 0.50
Nodes (8): api(), refresh(), renderCsvAuditTable(), runCsvImport(), submitForm(), syncBackendLogs(), syncConnectionState(), normalizeBackendMessage()

### Community 29 - "TripStatus Enum States"
Cohesion: 0.33
Nodes (6): TripStatus, Arrived, Congested, Moving, Scheduled, Stopped

### Community 30 - "Onboard Passenger Model"
Cohesion: 0.40
Nodes (5): onboard_, Passenger, destinationStationId, personId, tripId

### Community 31 - "PersonType Priority Enum"
Cohesion: 0.40
Nodes (5): PersonType, DisabledStudent, FacultyStaff, FinalYearStudent, OtherStudent

## Knowledge Gaps
- **110 isolated node(s):** `Inline Theme Pre-Hydration Script and Stylesheets`, `TabsContents Directional Panel Transition`, `Directional Traffic & Lane Geometry Regression Report (TC53, TC56, TC65-TC67; SUMMARY 67/0)`, `Campus Background & Terrain Layer (CAMPUS Oval)`, `Scheduled` (+105 more)
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 256 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **1 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `Engine` connect `Core Dispatch Engine Class` to `Custom Data Structures & Indices`, `Releases, REST API & Tests`, `Jam Tracking & Pending Actions`, `SQLite WAL Storage Layer`, `POSIX/Winsock HTTP Utilities`, `Trip Model & Scheduling State`, `Engine Header & ETA Result`, `Engine Internal Containers`, `C++ Unit Test Harness`, `Station Topology & Coordinates`, `Simulation Clock & Telemetry`, `Priority Queue Entry Model`, `Simulation Log Event Model`, `Bus Fleet & Plate Pool Model`, `Entity Lookups & Person Model`, `Route, Stop & Stops Model`, `HttpServer Class & Loop`, `Onboard Passenger Model`?**
  _High betweenness centrality (0.263) - this node is a cross-community bridge._
- **Are the 4 inferred relationships involving `Engine` (e.g. with `main()` and `HttpServer::run()`) actually correct?**
  _`Engine` has 4 INFERRED edges - model-reasoned connections that need verification._
- **What connects `Inline Theme Pre-Hydration Script and Stylesheets`, `TabsContents Directional Panel Transition`, `Directional Traffic & Lane Geometry Regression Report (TC53, TC56, TC65-TC67; SUMMARY 67/0)` to the rest of the system?**
  _110 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `Core Dispatch Engine Class` be split into smaller, more focused modules?**
  _Cohesion score 0.05028571428571429 - nodes in this community are weakly interconnected._
- **Why does `90/90 C++ Unit Tests (NEW01-03, TC01-86, V3_CLOCK), 36 Frontend Tests & HTTP Integration Suites` connect `Jam Tracking & Pending Actions` to `C++ Unit Test Harness`, `Navigation & Excel Audit Specs`, `HTTP Smoke & Demo Scripts`?**
  _High betweenness centrality (0.075) - this node is a cross-community bridge._
- **Are the 5 inferred relationships involving `Engine Core Operations & Verified Asymptotic Complexity (v3.1.2.1, O(N + W log W))` (e.g. with `Library Target bus_core (engine.cpp, storage.cpp)` and `6-Column CSV Import and Validation Audit`) actually correct?**
  _`Engine Core Operations & Verified Asymptotic Complexity (v3.1.2.1, O(N + W log W))` has 5 INFERRED edges - model-reasoned connections that need verification._
- **Should `Custom Data Structures & Indices` be split into smaller, more focused modules?**
  _Cohesion score 0.05 - nodes in this community are weakly interconnected._