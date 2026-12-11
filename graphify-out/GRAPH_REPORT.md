# Graph Report - bus-dispatch-main  (2026-12-11)

## Corpus Check
- 51 files · ~54,708 words
- Verdict: corpus is large enough that graph structure adds value.
- Unclassified: 5 file(s) not represented in the graph (top: (none) 3, .csv 1, .bat 1)

## Summary
- 835 nodes · 1893 edges · 45 communities (43 shown, 2 thin omitted)
- Extraction: 93% EXTRACTED · 7% INFERRED · 0% AMBIGUOUS · INFERRED: 139 edges (avg confidence: 0.91)
- Token cost: 0 input · 0 output

## Community Hubs (Navigation)
- HTTP Server & Core Headers
- Architecture, Design & Build
- Frontend Layout & Route Tests
- Core Dispatch Engine Class
- Campus Network SVG Diagram
- HTTP Smoke & Demo Scripts
- Engine Core Operations
- Frontend API & Form Validation
- SQLite WAL Storage Layer
- V1-V5 Releases & Test Reports
- Campus Network PNG Preview
- Depot Return & Shift Lifecycle
- Animate UI Motion & Themes
- 3D Campus Map Renderer
- Trip State & Pending Fields
- In-Place DOM & Fleet UI
- Toast Notification Center
- ChainedHashMap Lookup Table
- Frontend Dashboard Renderers
- ETA & Active Jam Calculation
- Priority Queue Entry Model
- Docs Guide PDF & Rubric
- Traffic Incident Event Model
- Person & Priority Profile
- CircularLinkedList Route Loop
- LinkedQueue FIFO Structure
- Root Guide PDF Core Specs
- Route & Stop Definitions
- Simulation Log Event Model
- BinaryHeap Priority Queue
- Hash & List Internal Nodes
- Passenger Queue Registration
- CSV Import & Audit Errors
- Station & Campus Registry
- Bus Fleet & Plate Rotation
- Shift Window & Deferred Apply
- Frontend Sync & CSV Audit
- ETA Calculation Result
- CSV Validator & Fleet Invariants
- Priority Queue & Demo Scenarios
- Trip Status State Machine
- Launchers & Sim-Clock Guide
- Onboard Passenger Tracking
- Pending Trip Action Enum
- Linked Queue Internal Node

## God Nodes (most connected - your core abstractions)
1. `Engine` - 149 edges
2. `Trip` - 37 edges
3. `NotificationCenter` - 21 edges
4. `ChainedHashMap` - 20 edges
5. `LinkedQueue` - 20 edges
6. `CircularLinkedList` - 19 edges
7. `esc()` - 19 edges
8. `BinaryHeap` - 18 edges
9. `Engine::applyTripUpdateImmediate()` - 18 edges
10. `Engine::handleReturnToDepot()` - 18 edges

## Surprising Connections (you probably didn't know these)
- `ChainedHashMap<K, V> O(1) Average Entity Lookup (Auto-Rehash Load Factor > 0.75)` --references--> `ChainedHashMap`  [EXTRACTED]
  HUONG_DAN_SU_DUNG_CAMPUS_BUS.pdf → backend/include/structures.hpp
- `Deferred Update/Delete Applied at Origin Depot (atDepot Immediate vs Pending)` --conceptually_related_to--> `PendingAction`  [INFERRED]
  docs/HUONG_DAN_SU_DUNG_CAMPUS_BUS.pdf → backend/include/engine.hpp
- `Deferred Trip Update/Delete Applied at Origin Depot (atDepot Immediate vs In-Shift Pending)` --conceptually_related_to--> `PendingAction`  [INFERRED]
  HUONG_DAN_SU_DUNG_CAMPUS_BUS.pdf → backend/include/engine.hpp
- `Phần 7A: Excel Rubric Evaluation Matrix — General Requirements & Core Data Structures` --conceptually_related_to--> `Engine`  [INFERRED]
  HUONG_DAN_SU_DUNG_CAMPUS_BUS.pdf → backend/include/engine.hpp
- `6-Column CSV Import and Validation Audit` --references--> `Engine`  [INFERRED]
  README.md → backend/include/engine.hpp

## Import Cycles
- None detected.

## Hyperedges (group relationships)
- **Custom C++17 Data Structures Powering Dispatch Engine** — docs_architecture_circular_linked_list, docs_architecture_linked_queue, docs_architecture_binary_heap, docs_architecture_chained_hash_map, docs_architecture_engine_algorithms [EXTRACTED 1.00]
- **Central Interchange Hub K & Radiating Spokes (K, B, C, D, E, G, L)** — docs_campus_network_preview_png_station_k, docs_campus_network_preview_png_station_b, docs_campus_network_preview_png_station_c, docs_campus_network_preview_png_station_d, docs_campus_network_preview_png_station_e, docs_campus_network_preview_png_station_g, docs_campus_network_preview_png_station_l [EXTRACTED 1.00]
- **Outer Campus Perimeter Road Ring (A-B-C-D-E-F-G-H-I)** — docs_campus_network_preview_png_station_a, docs_campus_network_preview_png_station_b, docs_campus_network_preview_png_station_c, docs_campus_network_preview_png_station_d, docs_campus_network_preview_png_station_e, docs_campus_network_preview_png_station_f, docs_campus_network_preview_png_station_g, docs_campus_network_preview_png_station_h, docs_campus_network_preview_png_station_i [EXTRACTED 1.00]
- **Outer Campus Perimeter Road Ring (A-B-C-D-E-F-G-H-I)** — docs_campus_network_preview_svg_station_a, docs_campus_network_preview_svg_station_b, docs_campus_network_preview_svg_station_c, docs_campus_network_preview_svg_station_d, docs_campus_network_preview_svg_station_e, docs_campus_network_preview_svg_station_f, docs_campus_network_preview_svg_station_g, docs_campus_network_preview_svg_station_h, docs_campus_network_preview_svg_station_i [EXTRACTED 1.00]
- **SVG Rendering Layer Stack (Background -> Loops -> Pavement -> Bidirectional Lanes -> Stops -> Buses -> Depots -> Legend)** — docs_campus_network_preview_svg_layer_background, docs_campus_network_preview_svg_layer_route_loops, docs_campus_network_preview_svg_layer_road_pavement, docs_campus_network_preview_svg_layer_bidirectional_roads, docs_campus_network_preview_svg_layer_stations, docs_campus_network_preview_svg_layer_bus_markers, docs_campus_network_preview_svg_layer_depots, docs_campus_network_preview_svg_legend [EXTRACTED 1.00]
- **V5 Interactive Queue & Anti-Starvation Demo Scenarios** — docs_update_v5_milestone, docs_update_v5_priority_vs_fifo_scenario, docs_update_v5_anti_starvation_scenario, docs_update_v5_normal_reset_scenario, docs_update_v5_test_results_suite [EXTRACTED 1.00]
- **B-K Dual-Bus Corridor with Red Alert / Congestion Indicator** — docs_campus_network_preview_png_station_b, docs_campus_network_preview_png_station_k, docs_campus_network_preview_png_bus_04, docs_campus_network_preview_png_bus_10, docs_campus_network_preview_png_congestion_indicator [INFERRED 0.85]
- **Central East-West Transit Spine (I-J-L-K-E)** — docs_campus_network_preview_svg_station_i, docs_campus_network_preview_svg_station_j, docs_campus_network_preview_svg_station_l, docs_campus_network_preview_svg_station_k, docs_campus_network_preview_svg_station_e [INFERRED 0.95]
- **Multi-Layer Verification Pyramid (C++ Core, Directional Traffic, HTTP Smoke, Frontend Regressions, E2E)** — docs_test_report_qa_overview, backend_tests_test_report_core_suite, backend_tests_route_direction_traffic_report_suite, backend_tests_http_smoke_report_suite, frontend_tests_map_layout_report_suite, frontend_tests_navigation_routes_report_suite, frontend_tests_select_preserve_report_suite [INFERRED 0.95]
- **Iterative Release Evolution (Dispatch -> V2 -> V3 -> V4 -> V4.1 -> V5)** — docs_update_dispatch_milestone, docs_update_v2_milestone, docs_update_v3_milestone, docs_update_v4_milestone, docs_update_v4_1_milestone, docs_update_v5_milestone [INFERRED 0.95]
- **Split-Canvas Operations Workbench Implementation Triad** — readme_split_canvas_workbench, frontend_design_split_canvas_layout, frontend_index_cmd_header, frontend_index_summary_strip, frontend_index_campus_map_stage [EXTRACTED 1.00]
- **Custom Data Structures Dispatch Backbone** — readme_custom_dsa_catalog, backend_include_structures_circularlinkedlist, backend_include_structures_linkedqueue, backend_include_structures_binaryheap, backend_include_structures_chainedhashmap [EXTRACTED 1.00]
- **MotionHighlight Segmented Control Bars** — frontend_design_motion_highlight, frontend_index_cmd_header, frontend_index_panel_fleet, frontend_index_panel_routes, frontend_index_panel_logs [EXTRACTED 1.00]
- **v3.1.0 Trip Shift Window, Clock-Synced Editing & Deferred Depot Apply Lifecycle** — huong_dan_su_dung_campus_bus_trip_shift_window, huong_dan_su_dung_campus_bus_clock_synchronized_trip_editing, huong_dan_su_dung_campus_bus_deferred_depot_apply, huong_dan_su_dung_campus_bus_one_bus_one_trip_invariant, huong_dan_su_dung_campus_bus_sqlite_wal_persistence [EXTRACTED 1.00]
- **Core Custom Data Structures & Dispatch Algorithms Evaluated in Excel Rubric** — huong_dan_su_dung_campus_bus_priority_queue_anti_starvation, huong_dan_su_dung_campus_bus_approach_segment_traffic_jam, huong_dan_su_dung_campus_bus_chained_hashmap_lookup, huong_dan_su_dung_campus_bus_csv_sample_validator, huong_dan_su_dung_campus_bus_section_7a_rubric_general, huong_dan_su_dung_campus_bus_section_7b_rubric_basic_advanced [EXTRACTED 1.00]
- **v3.1.0 Presentation-Ready Dashboard: 250ms DOM Stability, WCAG AA UI, V5 Controls & Auto-Rebuild** — huong_dan_su_dung_campus_bus_v5_sim_clock_controls, huong_dan_su_dung_campus_bus_dom_reconciliation_250ms, huong_dan_su_dung_campus_bus_wcag_aa_flattened_ui, docs_huong_dan_su_dung_campus_bus_v5_demo_scenarios, huong_dan_su_dung_campus_bus_auto_rebuild_launcher [EXTRACTED 1.00]
- **v3.1.0 Shift-Window, Clock-Synced & Deferred-at-Depot Trip Lifecycle** — docs_huong_dan_su_dung_campus_bus_phan_2_trip_management, huong_dan_su_dung_campus_bus_trip_shift_window, docs_huong_dan_su_dung_campus_bus_clock_synced_trip_editing, docs_huong_dan_su_dung_campus_bus_deferred_depot_apply, docs_huong_dan_su_dung_campus_bus_fleet_invariants, docs_huong_dan_su_dung_campus_bus_sqlite_wal_persistence [EXTRACTED 1.00]
- **V5 Priority/FIFO & Anti-Starvation Interactive Demo Workflow** — docs_huong_dan_su_dung_campus_bus_phan_3_registration_priority_queue, docs_huong_dan_su_dung_campus_bus_phan_3b_v5_demo_scenarios, docs_huong_dan_su_dung_campus_bus_v5_demo_scenarios, docs_huong_dan_su_dung_campus_bus_anti_starvation_boost, docs_huong_dan_su_dung_campus_bus_v5_simulation_clock [EXTRACTED 1.00]
- **v3.1.0 Excel Rubric & 90/90 Multi-Layer Test Acceptance Evaluation** — docs_huong_dan_su_dung_campus_bus_phan_7a_general_dsa_rubric, docs_huong_dan_su_dung_campus_bus_phan_7b_basic_advanced_rubric, docs_huong_dan_su_dung_campus_bus_do_an_nhom_rubric, docs_huong_dan_su_dung_campus_bus_test_rubric_90_of_90, docs_huong_dan_su_dung_campus_bus_wcag_aa_flattened_ui, docs_huong_dan_su_dung_campus_bus_dom_reconciliation_250ms [EXTRACTED 1.00]

## Communities (45 total, 2 thin omitted)

### Community 0 - "HTTP Server & Core Headers"
Cohesion: 0.05
Nodes (23): HttpServer, dbPath_, frontendDir_, port_, main(), closeSocket(), decode(), field() (+15 more)

### Community 1 - "Architecture, Design & Build"
Cohesion: 0.08
Nodes (39): SQLite::SQLite3 External Package, Winsock2 (ws2_32) Windows Socket Library, CMake Project bus_dispatch (C++17), Library Target bus_core (engine.cpp, storage.cpp), Executable Target bus_dispatch (main.cpp, server.cpp), Test Executable Target bus_tests & CTest functional_tests, BinaryHeap<QueueEntry, Compare>, Campus Topology & Seeded State (A-E, C01-C03) (+31 more)

### Community 2 - "Frontend Layout & Route Tests"
Cohesion: 0.05
Nodes (32): assert, fs, headerBlock, html, js, path, root, assert (+24 more)

### Community 3 - "Core Dispatch Engine Class"
Cohesion: 0.05
Nodes (17): Engine, autoRun_, busIndex_, eventSeq_, logSeq_, queueMode_, registrationSeq_, rng_ (+9 more)

### Community 4 - "Campus Network SVG Diagram"
Cohesion: 0.14
Nodes (41): Bus 01 (#2875d5, on A->B lane), Bus 02 (#d58b24, on F->G lane), Bus 03 (#239b75, on B->C lane), Bus 04 (#cf3f38 Red Alert Halo, on K->B lane), Bus 05 (#7857b8, on C->D lane), Bus 06 (#3d9dad, on E->K lane), Bus 07 (#cc6841, on K->G lane), Bus 08 (#2875d5, on L->J lane) (+33 more)

### Community 5 - "HTTP Smoke & Demo Scripts"
Cohesion: 0.09
Nodes (12): logs(), post(), main(), request(), start_server(), stop_server(), arrow(), esc() (+4 more)

### Community 6 - "Engine Core Operations"
Cohesion: 0.11
Nodes (22): Engine::addBus(), Engine::addRoute(), Engine::addStation(), Engine::busById(), Engine::cancelWaiting(), Engine::Engine(), Engine::logsJson(), Engine::passengersOn() (+14 more)

### Community 7 - "Frontend API & Form Validation"
Cohesion: 0.09
Nodes (27): timeMinutes(), validateRegisterInput(), validateTrafficInput(), validateTripInput(), addDispatchLogEntry(), $all(), appendBackendEvents(), buildBackendNotification() (+19 more)

### Community 8 - "SQLite WAL Storage Layer"
Cohesion: 0.15
Nodes (20): SqliteStore, Engine::defaultSchoolCode(), col(), Db, p, ensureColumn(), exec(), hasColumn() (+12 more)

### Community 9 - "V1-V5 Releases & Test Reports"
Cohesion: 0.10
Nodes (29): Backend HTTP Smoke Test Report (11/11 PASS: Static UI, 5-Campus Seed, AutoRun Logs, Traffic Log, SQLite Recovery), Directional Traffic & Lane Geometry Regression Report (TC53, TC56, TC65-TC67; SUMMARY 67/0), Baseline Backend Core Test Report (TC01-TC77; SUMMARY 77/0), C++ Unit & Business Logic Suite (79/79 PASS + CTest 1/1: Custom DSAs, Priority/Anti-Starvation, Traffic Sync, SQLite WAL), E2E Browser Visual Verification (1440x900 Split-Canvas Workbench, baoyu-design Tokens, Animate UI Spring Motion), HTTP Integration & SQLite Recovery Verification (verify_redesign.py + http_smoke.py 12/12 PASS), Campus Bus QA Verification Report (28/11/2026), Dispatch Update Milestone (Paused Startup, Trip ID Primary Label, Bus Exclusivity, 05:00:00 Clock) (+21 more)

### Community 10 - "Campus Network PNG Preview"
Cohesion: 0.14
Nodes (30): Bidirectional Dual-Lane Road Network (19 Segments, 2 Separate Lanes Each), Bus 01 (Blue Marker on A-B Segment), Bus 02 (Amber Marker on F-G Segment), Bus 03 (Green Marker on B-C Segment), Bus 04 (Red Ring Alert Marker on B-K Segment), Bus 05 (Purple Marker on C-D Segment), Bus 06 (Teal Marker on E-K Segment), Bus 07 (Terracotta Marker on G-K Segment) (+22 more)

### Community 11 - "Depot Return & Shift Lifecycle"
Cohesion: 0.22
Nodes (14): departureSeconds(), Engine::addTrip(), Engine::applyTripUpdateImmediate(), Engine::arriveAtNextStation(), Engine::defaultEndTime(), Engine::deleteTrip(), Engine::handleReturnToDepot(), Engine::startAllScheduledTrips() (+6 more)

### Community 12 - "Animate UI Motion & Themes"
Cohesion: 0.18
Nodes (19): applyTheme(), closeEditModal(), nowClock(), animateKpiValue(), animateTabPanelIn(), attachSpringButtons(), createMotionHighlight(), sync() (+11 more)

### Community 13 - "3D Campus Map Renderer"
Cohesion: 0.18
Nodes (21): stationName(), applyMapLayerVisibility(), BUS_DEPOTS, busAnimations, drawCampusBuilding(), drawTree(), getDepotForRoute(), linePath() (+13 more)

### Community 14 - "Trip State & Pending Fields"
Cohesion: 0.10
Nodes (21): Trip, busId, completedLaps, currentIndex, dwellRemaining, freeSeats, id, lastDwellSeconds (+13 more)

### Community 15 - "In-Place DOM & Fleet UI"
Cohesion: 0.17
Nodes (19): Phần 1 — Bàn điều khiển trung tâm & Bản đồ 3D (v3.1.0), createFleetRowCard(), formatClockHMS(), formatWaitCountdown(), isTripAtDepot(), isTripDeferredByClock(), parseDepartureSeconds(), renderFleetList() (+11 more)

### Community 17 - "ChainedHashMap Lookup Table"
Cohesion: 0.21
Nodes (6): ChainedHashMap, buckets_, hash_, size_, size_, size_

### Community 18 - "Frontend Dashboard Renderers"
Cohesion: 0.20
Nodes (16): buildBusOptions(), buildRouteOptions(), createCampusCard(), openEditModal(), render(), renderDispatchLogs(), renderIncidentLog(), renderStationQueues() (+8 more)

### Community 19 - "ETA & Active Jam Calculation"
Cohesion: 0.18
Nodes (8): Engine::activeJamSecondsAt(), Engine::dashboardJson(), Engine::eligibleTripIndices(), Engine::etaMinutes(), Engine::migrateLegacyDemoRoutes(), Engine::offsetToStop(), Engine::processCurrentStop(), toString()

### Community 20 - "Priority Queue Entry Model"
Cohesion: 0.15
Nodes (10): simStepCount_, QueueEntry, assignedTripId, basePriority, boost, destinationStationId, personId, registrationSeq (+2 more)

### Community 21 - "Docs Guide PDF & Rubric"
Cohesion: 0.26
Nodes (11): start_campus_bus.bat Automatic C++ Source Freshness Rebuild & Port Isolation, Đồ_Án_Nhóm (2).xlsx — Đề tài STT 1 Project Rubric, Phần 0 — Chuẩn bị trước khi chạy & Cài đặt từ A–Z, Phần 4 — 3 Tuyến vòng kín & Cơ chế Kẹt đúng đoạn đường vào trạm, Phần 5 — Nhật ký sự cố kẹt xe (Giờ mô phỏng) & Máy soi lỗi tệp CSV mẫu, Phần 6 — Nhật ký điều phối (Giờ mô phỏng), Nút chuông & Đổi Sáng/Tối, Phần 7A — Bảng Đánh Giá Yêu Cầu Chung & CTDL (Đồ_Án_Nhóm (2).xlsx), Phần 7B — Bảng Đánh Giá Yêu Cầu Cơ Bản & Yêu Cầu Nâng Cao (Excel) (+3 more)

### Community 22 - "Traffic Incident Event Model"
Cohesion: 0.18
Nodes (10): buses_, simEvents_, trips_, waiting_, TrafficEvent, affectedTrips, delayMinutes, eventSeq (+2 more)

### Community 23 - "Person & Priority Profile"
Cohesion: 0.17
Nodes (12): people_, Person, disabled, finalYear, id, name, type, PersonType (+4 more)

### Community 25 - "LinkedQueue FIFO Structure"
Cohesion: 0.18
Nodes (3): LinkedQueue, head_, tail_

### Community 26 - "Root Guide PDF Core Specs"
Cohesion: 0.22
Nodes (11): activeStationJamSeconds_, delayByStop, CircularLinkedList Closed-Loop Routes, Localized Approach-Segment Jam & Route ETA Recalculation, ChainedHashMap<K, V> O(1) Average Entity Lookup (Auto-Rehash Load Factor > 0.75), Engine::importCsv Fault-Tolerant 6-Column Validator & trips_sample.csv (1 Valid + 3 Error Rows), 1-Bus-1-Trip Constraint, Real-Seat Invariant (No Phantom Passengers), 2-Layer Confirm & Plate Rotation, Phần 3: Pickup+Destination Registration & 4-Tier Priority Queue at 5 Campuses, Phần 4: 3 Closed-Loop Routes (C01-C03) & Localized Approach-Segment Traffic Jam (+3 more)

### Community 27 - "Route & Stop Definitions"
Cohesion: 0.20
Nodes (9): routes_, Route, id, name, stops, Stop, minutesToNext, secondsToNext (+1 more)

### Community 28 - "Simulation Log Event Model"
Cohesion: 0.20
Nodes (10): SimEvent, busId, message, routeId, seq, stationId, status, timestamp (+2 more)

### Community 29 - "BinaryHeap Priority Queue"
Cohesion: 0.29
Nodes (3): BinaryHeap, before_, data_

### Community 30 - "Hash & List Internal Nodes"
Cohesion: 0.22
Nodes (7): Node, key, next, value, Node, next, value

### Community 31 - "Passenger Queue Registration"
Cohesion: 0.28
Nodes (5): Engine::addPerson(), Engine::applyTripDeleteImmediate(), Engine::assignUnassignedWaiting(), Engine::preloadPassenger(), Engine::registerWaiting()

### Community 32 - "CSV Import & Audit Errors"
Cohesion: 0.22
Nodes (9): importErrors_, ImportError, line, raw, reason, ImportResult, errors, imported (+1 more)

### Community 33 - "Station & Campus Registry"
Cohesion: 0.25
Nodes (7): stations_, Station, campus, id, name, x, y

### Community 34 - "Bus Fleet & Plate Rotation"
Cohesion: 0.25
Nodes (7): Bus, capacity, id, plate, plateCursor, replacementCount, replacementPlates

### Community 35 - "Shift Window & Deferred Apply"
Cohesion: 0.43
Nodes (8): departureTime, endTime, 90/90 C++ Unit Tests (NEW01-03, TC01-86, V3_CLOCK), 36 Frontend Tests & HTTP Integration Suites, Clock-Synchronized Trip Editing (#simClock Live Synchronization), Deferred Trip Update/Delete Applied at Origin Depot (atDepot Immediate vs In-Shift Pending), Phần 2: Trip CRUD, Shift Window (HH:MM), Deferred Apply at Origin Depot & 2-Layer Confirm, Phần 7B: Excel Rubric Evaluation — Basic (1-4), Advanced (1-3) & v3.1.0 Acceptance Summary, Trip Shift Window (departureTime–endTime, Default 21:00 & Automatic Shift End Hết ca)

### Community 36 - "Frontend Sync & CSV Audit"
Cohesion: 0.50
Nodes (8): api(), refresh(), renderCsvAuditTable(), runCsvImport(), submitForm(), syncBackendLogs(), syncConnectionState(), normalizeBackendMessage()

### Community 37 - "ETA Calculation Result"
Cohesion: 0.29
Nodes (3): EtaResult, minutes, tripId

### Community 38 - "CSV Validator & Fleet Invariants"
Cohesion: 0.29
Nodes (4): Engine::importCsv(), Engine::rotateBusVehicle(), trim(), 1-Valid-3-Error Sample CSV (trips_sample.csv) & No-Crash Validator

### Community 39 - "Priority Queue & Demo Scenarios"
Cohesion: 0.38
Nodes (6): Engine::priorityFor(), Phần 3 — Đăng ký đi xe (Chọn Điểm đến) & Hàng đợi ưu tiên tại 5 Cơ sở, Phần 3B · V5 — Thực hành 1 chạm với Kịch bản Demo (Priority/FIFO & Chống bỏ rơi), V5 1-Click Demo Scenarios (Priority vs FIFO, Anti-Starvation, Normal Reset), 4-Tier Priority Queue (BinaryHeap vs LinkedQueue FIFO) & Anti-Starvation +1 Boost, Phần 3B (V5): 1-Click Interactive Demo Scenarios (Priority/FIFO & Anti-Starvation)

### Community 40 - "Trip Status State Machine"
Cohesion: 0.33
Nodes (6): TripStatus, Arrived, Congested, Moving, Scheduled, Stopped

### Community 41 - "Launchers & Sim-Clock Guide"
Cohesion: 0.33
Nodes (5): start_campus_bus.bat Automatic C++ Source Freshness Rebuild & MSYS2 Auto-Detection, Phần 0: Setup (Windows MSYS2, Ubuntu/Linux/WSL), Auto-Rebuild Launcher & Troubleshooting, Phần 6: Dispatch Log (Sim-Clock), Notification Bell & WCAG AA Light/Dark Theme, V5 Simulation Clock (05:00:00 Paused Start), Speed (x1-x60) & Stepper (5s-30p), run.sh script

### Community 42 - "Onboard Passenger Tracking"
Cohesion: 0.40
Nodes (5): onboard_, Passenger, destinationStationId, personId, tripId

### Community 43 - "Pending Trip Action Enum"
Cohesion: 0.50
Nodes (4): PendingAction, Delete, None, Update

### Community 44 - "Linked Queue Internal Node"
Cohesion: 0.50
Nodes (3): Node, next, value

## Knowledge Gaps
- **119 isolated node(s):** `head_`, `next`, `value`, `buckets_`, `head_` (+114 more)
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 275 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **2 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `Engine` connect `Core Dispatch Engine Class` to `HTTP Server & Core Headers`, `Architecture, Design & Build`, `Engine Core Operations`, `SQLite WAL Storage Layer`, `Depot Return & Shift Lifecycle`, `Trip State & Pending Fields`, `ETA & Active Jam Calculation`, `Priority Queue Entry Model`, `Traffic Incident Event Model`, `Person & Priority Profile`, `Root Guide PDF Core Specs`, `Route & Stop Definitions`, `Simulation Log Event Model`, `Passenger Queue Registration`, `CSV Import & Audit Errors`, `Station & Campus Registry`, `Bus Fleet & Plate Rotation`, `ETA Calculation Result`, `CSV Validator & Fleet Invariants`, `Priority Queue & Demo Scenarios`, `Onboard Passenger Tracking`?**
  _High betweenness centrality (0.277) - this node is a cross-community bridge._
- **Are the 6 inferred relationships involving `Engine` (e.g. with `main()` and `main()`) actually correct?**
  _`Engine` has 6 INFERRED edges - model-reasoned connections that need verification._
- **What connects `head_`, `next`, `value` to the rest of the system?**
  _119 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `HTTP Server & Core Headers` be split into smaller, more focused modules?**
  _Cohesion score 0.0546448087431694 - nodes in this community are weakly interconnected._
- **Why does `90/90 C++ Unit Tests (NEW01-03, TC01-86, V3_CLOCK), 36 Frontend Tests & HTTP Integration Suites` connect `Shift Window & Deferred Apply` to `HTTP Server & Core Headers`, `Frontend Layout & Route Tests`, `HTTP Smoke & Demo Scripts`?**
  _High betweenness centrality (0.091) - this node is a cross-community bridge._
- **Should `Architecture, Design & Build` be split into smaller, more focused modules?**
  _Cohesion score 0.08156028368794327 - nodes in this community are weakly interconnected._
- **Why does `V5 1-Click Demo Scenarios (Priority vs FIFO, Anti-Starvation, Normal Reset)` connect `Priority Queue & Demo Scenarios` to `HTTP Smoke & Demo Scripts`, `V1-V5 Releases & Test Reports`, `Launchers & Sim-Clock Guide`, `Docs Guide PDF & Rubric`, `BinaryHeap Priority Queue`?**
  _High betweenness centrality (0.081) - this node is a cross-community bridge._