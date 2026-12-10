# Graph Report - bus-dispatch-main  (2026-12-10)

## Corpus Check
- 51 files · ~50,408 words
- Verdict: corpus is large enough that graph structure adds value.
- Unclassified: 5 file(s) not represented in the graph (top: (none) 3, .csv 1, .bat 1)

## Summary
- 786 nodes · 1684 edges · 41 communities (39 shown, 2 thin omitted)
- Extraction: 94% EXTRACTED · 6% INFERRED · 0% AMBIGUOUS · INFERRED: 106 edges (avg confidence: 0.89)
- Token cost: 0 input · 0 output

## Community Hubs (Navigation)
- Frontend Workbench & API
- Architecture, Design & Build
- Frontend Layout & Route Tests
- Campus Network SVG Diagram
- HTTP Smoke & Demo Scripts
- Engine Core Operations
- SQLite WAL Storage Layer
- V1-V5 Releases & Test Reports
- Campus Network PNG Preview
- Core Dispatch Engine Class
- HTTP Server Request Router
- CircularLinkedList & Traffic Jams
- Toast Notifications & Motion
- Root User Guide PDF (V5)
- CLI Entrypoint & Core Headers
- Stop Processing & Trip Rotation
- Docs Mirror PDF & Rubric
- Trip State & Lapping Model
- ChainedHashMap Lookup Table
- Bus Fleet & Plate Rotation
- C++ Unit Test Harness
- Trip Assignment & Validation
- LinkedQueue FIFO Structure
- ETA & Active Jam Calculation
- BinaryHeap Priority Queue
- Traffic Incident Event Model
- Priority Queue Entry Model
- Simulation Log Event Model
- Hash & List Internal Nodes
- CSV Import & Audit Errors
- Person & Priority Profile
- Route & Stop Definitions
- Station & Campus Registry
- Queue Mode Switching
- Passenger Queue Registration
- Trip Status State Machine
- HttpServer Configuration Class
- Onboard Passenger Tracking
- Passenger Priority Categories
- ETA Calculation Result
- Shell Launch Script

## God Nodes (most connected - your core abstractions)
1. `Engine` - 138 edges
2. `Trip` - 29 edges
3. `NotificationCenter` - 20 edges
4. `ChainedHashMap` - 19 edges
5. `renderMap()` - 18 edges
6. `CircularLinkedList` - 17 edges
7. `LinkedQueue` - 17 edges
8. `esc()` - 17 edges
9. `QueueEntry` - 16 edges
10. `HttpServer::run()` - 16 edges

## Surprising Connections (you probably didn't know these)
- `Localized Approach-Segment Traffic Jam & Bus A/B/C Behavior` --references--> `delayByStop`  [EXTRACTED]
  docs/HUONG_DAN_SU_DUNG_CAMPUS_BUS.pdf → backend/include/engine.hpp
- `Localized Approach-Segment Traffic Jam & Bus A/B/C Behavior` --references--> `activeStationJamSeconds_`  [EXTRACTED]
  docs/HUONG_DAN_SU_DUNG_CAMPUS_BUS.pdf → backend/include/engine.hpp
- `Phần 7A — Bảng Đánh Giá Yêu Cầu Chung & CTDL (Đồ_Án_Nhóm (2).xlsx)` --references--> `CircularLinkedList`  [EXTRACTED]
  docs/HUONG_DAN_SU_DUNG_CAMPUS_BUS.pdf → backend/include/structures.hpp
- `Phần 3 — Đăng ký đi xe (Chọn Điểm đến) & Hàng đợi ưu tiên tại 5 Cơ sở` --references--> `LinkedQueue`  [EXTRACTED]
  docs/HUONG_DAN_SU_DUNG_CAMPUS_BUS.pdf → backend/include/structures.hpp
- `Phần 7B — Bảng Đánh Giá Yêu Cầu Cơ Bản & Yêu Cầu Nâng Cao` --references--> `LinkedQueue`  [EXTRACTED]
  docs/HUONG_DAN_SU_DUNG_CAMPUS_BUS.pdf → backend/include/structures.hpp

## Import Cycles
- None detected.

## Hyperedges (group relationships)
- **Custom C++17 Data Structures Powering Dispatch Engine** — docs_architecture_circular_linked_list, docs_architecture_linked_queue, docs_architecture_binary_heap, docs_architecture_chained_hash_map, docs_architecture_engine_algorithms [EXTRACTED 1.00]
- **Split-Canvas Operations Workbench UI Composition** — frontend_index_cmd_header, frontend_index_summary_strip, frontend_index_campus_map_stage, frontend_index_panel_fleet, frontend_index_panel_campuses, frontend_index_panel_routes, frontend_index_panel_logs, frontend_index_step_toast_region [EXTRACTED 1.00]
- **baoyu-design and Animate UI Frontend Specification** — frontend_design_split_canvas_layout, frontend_design_baoyu_surface_tokens, frontend_design_semantic_and_cvd_palette, frontend_design_typography_and_breakpoints, frontend_design_harmonic_spring_solver, frontend_design_motion_primitives [EXTRACTED 1.00]
- **Iterative Release Evolution (Dispatch -> V2 -> V3 -> V4 -> V4.1 -> V5)** — docs_update_dispatch_milestone, docs_update_v2_milestone, docs_update_v3_milestone, docs_update_v4_milestone, docs_update_v4_1_milestone, docs_update_v5_milestone [INFERRED 0.95]
- **V5 Interactive Queue & Anti-Starvation Demo Scenarios** — docs_update_v5_milestone, docs_update_v5_priority_vs_fifo_scenario, docs_update_v5_anti_starvation_scenario, docs_update_v5_normal_reset_scenario, docs_update_v5_test_results_suite [EXTRACTED 1.00]
- **Multi-Layer Verification Pyramid (C++ Core, Directional Traffic, HTTP Smoke, Frontend Regressions, E2E)** — docs_test_report_qa_overview, backend_tests_test_report_core_suite, backend_tests_route_direction_traffic_report_suite, backend_tests_http_smoke_report_suite, frontend_tests_map_layout_report_suite, frontend_tests_navigation_routes_report_suite, frontend_tests_select_preserve_report_suite [INFERRED 0.95]
- **V5 Interactive Queue & Anti-Starvation Demo Flow** — huong_dan_su_dung_campus_bus_section_3_queue_registration, huong_dan_su_dung_campus_bus_section_3b_demo_scenarios, huong_dan_su_dung_campus_bus_priority_queue_anti_starvation, huong_dan_su_dung_campus_bus_interactive_demo_scenarios, huong_dan_su_dung_campus_bus_v5_sim_clock_controls, huong_dan_su_dung_campus_bus_section_6_dispatch_log_theme [EXTRACTED 1.00]
- **Trip Lifecycle, CSV Validation & SQLite WAL Data Integrity** — huong_dan_su_dung_campus_bus_section_0_setup, huong_dan_su_dung_campus_bus_section_2_trip_crud, huong_dan_su_dung_campus_bus_section_5_incidents_csv, huong_dan_su_dung_campus_bus_one_bus_one_trip_invariant, huong_dan_su_dung_campus_bus_csv_sample_validator, huong_dan_su_dung_campus_bus_sqlite_wal_persistence [EXTRACTED 1.00]
- **Excel Rubric Core DSA & 83/83 Test Acceptance Matrix** — huong_dan_su_dung_campus_bus_section_7a_rubric_general, huong_dan_su_dung_campus_bus_section_7b_rubric_basic_advanced, huong_dan_su_dung_campus_bus_approach_segment_traffic_jam, huong_dan_su_dung_campus_bus_priority_queue_anti_starvation, huong_dan_su_dung_campus_bus_chained_hashmap_lookup, huong_dan_su_dung_campus_bus_automated_test_acceptance [EXTRACTED 1.00]
- **V5 Project Rubric & 83/83 Test Acceptance Evaluation** — docs_huong_dan_su_dung_campus_bus_phan_7a_general_dsa_rubric, docs_huong_dan_su_dung_campus_bus_phan_7b_basic_advanced_rubric, docs_huong_dan_su_dung_campus_bus_do_an_nhom_rubric, docs_huong_dan_su_dung_campus_bus_test_rubric_83_of_83 [EXTRACTED 1.00]
- **V5 Priority/FIFO & Anti-Starvation Interactive Demo Workflow** — docs_huong_dan_su_dung_campus_bus_phan_3_registration_priority_queue, docs_huong_dan_su_dung_campus_bus_phan_3b_v5_demo_scenarios, docs_huong_dan_su_dung_campus_bus_v5_demo_scenarios, docs_huong_dan_su_dung_campus_bus_anti_starvation_boost, docs_huong_dan_su_dung_campus_bus_v5_simulation_clock [EXTRACTED 1.00]
- **Campus Bus Dispatch Operations, Traffic Jam & CSV Data Integrity Pipeline** — docs_huong_dan_su_dung_campus_bus_phan_2_trip_management, docs_huong_dan_su_dung_campus_bus_fleet_invariants, docs_huong_dan_su_dung_campus_bus_phan_4_routes_traffic_jam, docs_huong_dan_su_dung_campus_bus_localized_approach_jam, docs_huong_dan_su_dung_campus_bus_phan_5_incident_log_csv, docs_huong_dan_su_dung_campus_bus_sample_csv_1_valid_3_error, docs_huong_dan_su_dung_campus_bus_sqlite_wal_persistence [INFERRED 0.85]
- **Outer Campus Perimeter Road Ring (A-B-C-D-E-F-G-H-I)** — docs_campus_network_preview_png_station_a, docs_campus_network_preview_png_station_b, docs_campus_network_preview_png_station_c, docs_campus_network_preview_png_station_d, docs_campus_network_preview_png_station_e, docs_campus_network_preview_png_station_f, docs_campus_network_preview_png_station_g, docs_campus_network_preview_png_station_h, docs_campus_network_preview_png_station_i [EXTRACTED 1.00]
- **Central Interchange Hub K & Radiating Spokes (K, B, C, D, E, G, L)** — docs_campus_network_preview_png_station_k, docs_campus_network_preview_png_station_b, docs_campus_network_preview_png_station_c, docs_campus_network_preview_png_station_d, docs_campus_network_preview_png_station_e, docs_campus_network_preview_png_station_g, docs_campus_network_preview_png_station_l [EXTRACTED 1.00]
- **B-K Dual-Bus Corridor with Red Alert / Congestion Indicator** — docs_campus_network_preview_png_station_b, docs_campus_network_preview_png_station_k, docs_campus_network_preview_png_bus_04, docs_campus_network_preview_png_bus_10, docs_campus_network_preview_png_congestion_indicator [INFERRED 0.85]
- **Outer Campus Perimeter Road Ring (A-B-C-D-E-F-G-H-I)** — docs_campus_network_preview_svg_station_a, docs_campus_network_preview_svg_station_b, docs_campus_network_preview_svg_station_c, docs_campus_network_preview_svg_station_d, docs_campus_network_preview_svg_station_e, docs_campus_network_preview_svg_station_f, docs_campus_network_preview_svg_station_g, docs_campus_network_preview_svg_station_h, docs_campus_network_preview_svg_station_i [EXTRACTED 1.00]
- **Central East-West Transit Spine (I-J-L-K-E)** — docs_campus_network_preview_svg_station_i, docs_campus_network_preview_svg_station_j, docs_campus_network_preview_svg_station_l, docs_campus_network_preview_svg_station_k, docs_campus_network_preview_svg_station_e [INFERRED 0.95]
- **SVG Rendering Layer Stack (Background -> Loops -> Pavement -> Bidirectional Lanes -> Stops -> Buses -> Depots -> Legend)** — docs_campus_network_preview_svg_layer_background, docs_campus_network_preview_svg_layer_route_loops, docs_campus_network_preview_svg_layer_road_pavement, docs_campus_network_preview_svg_layer_bidirectional_roads, docs_campus_network_preview_svg_layer_stations, docs_campus_network_preview_svg_layer_bus_markers, docs_campus_network_preview_svg_layer_depots, docs_campus_network_preview_svg_legend [EXTRACTED 1.00]

## Communities (41 total, 2 thin omitted)

### Community 0 - "Frontend Workbench & API"
Cohesion: 0.05
Nodes (90): api(), validateRegisterInput(), validateTrafficInput(), validateTripInput(), addDispatchLogEntry(), $all(), appendBackendEvents(), applyTheme() (+82 more)

### Community 1 - "Architecture, Design & Build"
Cohesion: 0.10
Nodes (47): SQLite::SQLite3 External Package, Winsock2 (ws2_32) Windows Socket Library, CMake Project bus_dispatch (C++17), Library Target bus_core (engine.cpp, storage.cpp), Executable Target bus_dispatch (main.cpp, server.cpp), Test Executable Target bus_tests & CTest functional_tests, BinaryHeap<QueueEntry, Compare>, Campus Topology & Seeded State (A-E, C01-C03) (+39 more)

### Community 2 - "Frontend Layout & Route Tests"
Cohesion: 0.05
Nodes (32): assert, fs, headerBlock, html, js, path, root, assert (+24 more)

### Community 3 - "Campus Network SVG Diagram"
Cohesion: 0.14
Nodes (41): Bus 01 (#2875d5, on A->B lane), Bus 02 (#d58b24, on F->G lane), Bus 03 (#239b75, on B->C lane), Bus 04 (#cf3f38 Red Alert Halo, on K->B lane), Bus 05 (#7857b8, on C->D lane), Bus 06 (#3d9dad, on E->K lane), Bus 07 (#cc6841, on K->G lane), Bus 08 (#2875d5, on L->J lane) (+33 more)

### Community 4 - "HTTP Smoke & Demo Scripts"
Cohesion: 0.09
Nodes (12): logs(), post(), main(), request(), start_server(), stop_server(), arrow(), esc() (+4 more)

### Community 5 - "Engine Core Operations"
Cohesion: 0.12
Nodes (20): Engine::addRoute(), Engine::addStation(), Engine::busById(), Engine::cancelWaiting(), Engine::Engine(), Engine::importCsv(), Engine::logsJson(), Engine::passengersOn() (+12 more)

### Community 6 - "SQLite WAL Storage Layer"
Cohesion: 0.15
Nodes (20): SqliteStore, Engine::defaultSchoolCode(), col(), Db, p, ensureColumn(), exec(), hasColumn() (+12 more)

### Community 7 - "V1-V5 Releases & Test Reports"
Cohesion: 0.10
Nodes (29): Backend HTTP Smoke Test Report (11/11 PASS: Static UI, 5-Campus Seed, AutoRun Logs, Traffic Log, SQLite Recovery), Directional Traffic & Lane Geometry Regression Report (TC53, TC56, TC65-TC67; SUMMARY 67/0), Baseline Backend Core Test Report (TC01-TC77; SUMMARY 77/0), C++ Unit & Business Logic Suite (79/79 PASS + CTest 1/1: Custom DSAs, Priority/Anti-Starvation, Traffic Sync, SQLite WAL), E2E Browser Visual Verification (1440x900 Split-Canvas Workbench, baoyu-design Tokens, Animate UI Spring Motion), HTTP Integration & SQLite Recovery Verification (verify_redesign.py + http_smoke.py 12/12 PASS), Campus Bus QA Verification Report (28/11/2026), Dispatch Update Milestone (Paused Startup, Trip ID Primary Label, Bus Exclusivity, 05:00:00 Clock) (+21 more)

### Community 8 - "Campus Network PNG Preview"
Cohesion: 0.14
Nodes (30): Bidirectional Dual-Lane Road Network (19 Segments, 2 Separate Lanes Each), Bus 01 (Blue Marker on A-B Segment), Bus 02 (Amber Marker on F-G Segment), Bus 03 (Green Marker on B-C Segment), Bus 04 (Red Ring Alert Marker on B-K Segment), Bus 05 (Purple Marker on C-D Segment), Bus 06 (Teal Marker on E-K Segment), Bus 07 (Terracotta Marker on G-K Segment) (+22 more)

### Community 9 - "Core Dispatch Engine Class"
Cohesion: 0.07
Nodes (11): Engine, autoRun_, busIndex_, eventSeq_, logSeq_, registrationSeq_, rng_, simElapsedSeconds_ (+3 more)

### Community 10 - "HTTP Server Request Router"
Cohesion: 0.15
Nodes (13): closeSocket(), decode(), field(), HttpServer::HttpServer(), HttpServer::run(), intField(), json(), parseForm() (+5 more)

### Community 11 - "CircularLinkedList & Traffic Jams"
Cohesion: 0.12
Nodes (8): activeStationJamSeconds_, delayByStop, CircularLinkedList, head_, Node, next, value, Phần 4 — 3 Tuyến vòng kín & Cơ chế Kẹt đúng đoạn đường vào trạm

### Community 12 - "Toast Notifications & Motion"
Cohesion: 0.19
Nodes (3): nowClock(), snapshotPositions(), NotificationCenter

### Community 13 - "Root User Guide PDF (V5)"
Cohesion: 0.27
Nodes (20): CircularLinkedList Closed-Loop Routes, Approach-Segment Jam & Route ETA Recalculation, 83/83 C++ Unit Tests (100% PASS), 36 Frontend Tests & HTTP Integration Suites, ChainedHashMap<K, V> O(1) Average Entity Lookup (Auto-Rehash Load Factor > 0.75), Engine::importCsv Fault-Tolerant Validator & trips_sample.csv (1 Valid + 3 Error Rows), V5 1-Click Demo Scenarios (Priority vs FIFO, Anti-Starvation, Normal Reset), 1-Bus-1-Trip Constraint, Real-Seat Invariant (No Phantom Passengers) & 2-Layer Confirm, 4-Tier Priority Queue (BinaryHeap vs LinkedQueue FIFO) & Anti-Starvation +1 Boost, Phần 0: Setup (Windows MSYS2, Ubuntu/Linux/WSL) & 3 Common Troubleshooting Fixes (+12 more)

### Community 15 - "Stop Processing & Trip Rotation"
Cohesion: 0.20
Nodes (9): Engine::activeJamSecondsAt(), Engine::arriveAtNextStation(), Engine::eligibleTripIndices(), Engine::migrateLegacyDemoRoutes(), Engine::offsetToStop(), Engine::preloadPassenger(), Engine::setAutoRun(), Engine::startTrip() (+1 more)

### Community 16 - "Docs Mirror PDF & Rubric"
Cohesion: 0.24
Nodes (14): Đồ_Án_Nhóm (2).xlsx — Đề tài STT 1 Project Rubric, Phần 0 — Chuẩn bị trước khi chạy & Cài đặt từ A–Z, Phần 1 — Bàn điều khiển trung tâm & Bản đồ 3D, Phần 2 — Thêm chuyến, Lập lịch HH:MM, Sửa chuyến & Chốt khóa 2 lớp, Phần 3B · V5 — Thực hành 1 chạm với Kịch bản Demo, Phần 5 — Nhật ký sự cố kẹt xe (Giờ mô phỏng) & Máy soi lỗi tệp CSV mẫu, Phần 6 — Nhật ký điều phối (Giờ mô phỏng), Nút chuông & Đổi Sáng/Tối, Phần 7A — Bảng Đánh Giá Yêu Cầu Chung & CTDL (Đồ_Án_Nhóm (2).xlsx) (+6 more)

### Community 17 - "Trip State & Lapping Model"
Cohesion: 0.12
Nodes (17): Trip, busId, completedLaps, currentIndex, departureTime, dwellRemaining, freeSeats, id (+9 more)

### Community 18 - "ChainedHashMap Lookup Table"
Cohesion: 0.21
Nodes (6): ChainedHashMap, buckets_, hash_, size_, size_, size_

### Community 19 - "Bus Fleet & Plate Rotation"
Cohesion: 0.17
Nodes (11): Bus, capacity, id, plate, plateCursor, replacementCount, replacementPlates, buses_ (+3 more)

### Community 20 - "C++ Unit Test Harness"
Cohesion: 0.20
Nodes (4): findWait(), fixture(), hasPassenger(), test()

### Community 21 - "Trip Assignment & Validation"
Cohesion: 0.20
Nodes (6): Engine::addBus(), Engine::addTrip(), Engine::assignUnassignedWaiting(), Engine::deleteTrip(), Engine::rotateBusVehicle(), Engine::updateTrip()

### Community 22 - "LinkedQueue FIFO Structure"
Cohesion: 0.18
Nodes (3): LinkedQueue, head_, tail_

### Community 23 - "ETA & Active Jam Calculation"
Cohesion: 0.18
Nodes (5): departureSeconds(), Engine::assignEntry(), Engine::dashboardJson(), Engine::etaMinutes(), Engine::startAllScheduledTrips()

### Community 24 - "BinaryHeap Priority Queue"
Cohesion: 0.25
Nodes (4): BinaryHeap, before_, data_, Phần 3 — Đăng ký đi xe (Chọn Điểm đến) & Hàng đợi ưu tiên tại 5 Cơ sở

### Community 25 - "Traffic Incident Event Model"
Cohesion: 0.20
Nodes (7): simStepCount_, TrafficEvent, affectedTrips, delayMinutes, eventSeq, stationId, timestamp

### Community 26 - "Priority Queue Entry Model"
Cohesion: 0.20
Nodes (9): QueueEntry, assignedTripId, basePriority, boost, destinationStationId, personId, registrationSeq, stationId (+1 more)

### Community 27 - "Simulation Log Event Model"
Cohesion: 0.20
Nodes (10): SimEvent, busId, message, routeId, seq, stationId, status, timestamp (+2 more)

### Community 28 - "Hash & List Internal Nodes"
Cohesion: 0.22
Nodes (7): Node, key, next, value, Node, next, value

### Community 29 - "CSV Import & Audit Errors"
Cohesion: 0.22
Nodes (9): importErrors_, ImportError, line, raw, reason, ImportResult, errors, imported (+1 more)

### Community 30 - "Person & Priority Profile"
Cohesion: 0.22
Nodes (9): people_, Person, disabled, finalYear, id, name, type, Engine::personById() (+1 more)

### Community 31 - "Route & Stop Definitions"
Cohesion: 0.22
Nodes (9): routes_, Route, id, name, stops, Stop, minutesToNext, secondsToNext (+1 more)

### Community 32 - "Station & Campus Registry"
Cohesion: 0.25
Nodes (7): stations_, Station, campus, id, name, x, y

### Community 33 - "Queue Mode Switching"
Cohesion: 0.25
Nodes (7): queueMode_, QueueMode, FIFO, Priority, Engine::processCurrentStop(), seedDemoData(), toString()

### Community 34 - "Passenger Queue Registration"
Cohesion: 0.29
Nodes (3): Engine::addPerson(), Engine::registerWaiting(), Engine::stationsJson()

### Community 35 - "Trip Status State Machine"
Cohesion: 0.33
Nodes (6): TripStatus, Arrived, Congested, Moving, Scheduled, Stopped

### Community 36 - "HttpServer Configuration Class"
Cohesion: 0.33
Nodes (4): HttpServer, dbPath_, frontendDir_, port_

### Community 37 - "Onboard Passenger Tracking"
Cohesion: 0.40
Nodes (5): onboard_, Passenger, destinationStationId, personId, tripId

### Community 38 - "Passenger Priority Categories"
Cohesion: 0.40
Nodes (5): PersonType, DisabledStudent, FacultyStaff, FinalYearStudent, OtherStudent

### Community 39 - "ETA Calculation Result"
Cohesion: 0.67
Nodes (3): EtaResult, minutes, tripId

## Knowledge Gaps
- **111 isolated node(s):** `FIFO`, `Priority`, `Scheduled`, `Moving`, `Arrived` (+106 more)
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 261 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **2 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `Engine` connect `Core Dispatch Engine Class` to `Engine Core Operations`, `SQLite WAL Storage Layer`, `HTTP Server Request Router`, `CircularLinkedList & Traffic Jams`, `CLI Entrypoint & Core Headers`, `Stop Processing & Trip Rotation`, `Docs Mirror PDF & Rubric`, `Trip State & Lapping Model`, `ChainedHashMap Lookup Table`, `Bus Fleet & Plate Rotation`, `C++ Unit Test Harness`, `Trip Assignment & Validation`, `ETA & Active Jam Calculation`, `Traffic Incident Event Model`, `Priority Queue Entry Model`, `Simulation Log Event Model`, `CSV Import & Audit Errors`, `Person & Priority Profile`, `Route & Stop Definitions`, `Station & Campus Registry`, `Queue Mode Switching`, `Passenger Queue Registration`, `HttpServer Configuration Class`, `Onboard Passenger Tracking`?**
  _High betweenness centrality (0.176) - this node is a cross-community bridge._
- **Are the 3 inferred relationships involving `Engine` (e.g. with `main()` and `HttpServer::run()`) actually correct?**
  _`Engine` has 3 INFERRED edges - model-reasoned connections that need verification._
- **What connects `FIFO`, `Priority`, `Scheduled` to the rest of the system?**
  _111 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `Frontend Workbench & API` be split into smaller, more focused modules?**
  _Cohesion score 0.05359719645433931 - nodes in this community are weakly interconnected._
- **Why does `V5 83/83 C++ & Full Automated Test Verification Suite` connect `Docs Mirror PDF & Rubric` to `Frontend Layout & Route Tests`, `HTTP Smoke & Demo Scripts`, `C++ Unit Test Harness`?**
  _High betweenness centrality (0.108) - this node is a cross-community bridge._
- **Should `Architecture, Design & Build` be split into smaller, more focused modules?**
  _Cohesion score 0.09620721554116558 - nodes in this community are weakly interconnected._
- **Why does `ChainedHashMap` connect `ChainedHashMap Lookup Table` to `Core Dispatch Engine Class`, `CLI Entrypoint & Core Headers`, `Docs Mirror PDF & Rubric`, `LinkedQueue FIFO Structure`, `Hash & List Internal Nodes`?**
  _High betweenness centrality (0.047) - this node is a cross-community bridge._