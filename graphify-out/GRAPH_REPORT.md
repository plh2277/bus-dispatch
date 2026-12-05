# Graph Report - bus-dispatch  (2026-12-05)

## Corpus Check
- Corpus is ~43,088 words - fits in a single context window. You may not need a graph.

## Summary
- 772 nodes · 1670 edges · 39 communities (36 shown, 3 thin omitted)
- Extraction: 93% EXTRACTED · 7% INFERRED · 0% AMBIGUOUS · INFERRED: 123 edges (avg confidence: 0.9)
- Token cost: 0 input · 0 output

## Community Hubs (Navigation)
- Frontend Workbench & API
- Campus Network Preview Diagrams
- System Architecture & Build
- Frontend Layout & Route Tests
- Core Dispatch Engine Class
- User Guide & Rubric PDFs
- Test Reports & Regression Logs
- Engine Core Operations
- SQLite WAL Storage Layer
- HTTP Smoke & Preview Scripts
- HTTP Server Request Router
- Toast Notifications & Motion
- Trip State & Lapping Model
- CLI Entrypoint & Headers
- ChainedHashMap Lookup Table
- Traffic Incident Event Model
- Simulation Log Event Model
- C++ Unit Test Harness
- Congestion & ETA Calculation
- Trip Lifecycle & Rotation
- CircularLinkedList Route Store
- LinkedQueue FIFO Structure
- Person & Passenger Onboarding
- Route & Stop Definitions
- Station & Campus Registry
- Priority Queue Entry Ordering
- BinaryHeap Priority Queue
- Hash & List Internal Nodes
- Bus Fleet & Plate Rotation
- Trip CRUD & Queue Assignment
- CSV Import & Audit Errors
- Queue Mode Switching
- Trip Status State Machine
- HttpServer Configuration Class
- Onboard Passenger Tracking
- Passenger Priority Categories
- Queue Linked Node
- ETA Calculation Result
- Shell Launch Script

## God Nodes (most connected - your core abstractions)
1. `Engine` - 137 edges
2. `Trip` - 29 edges
3. `NotificationCenter` - 20 edges
4. `Campus Bus Network Preview Diagram (CAMPUS)` - 19 edges
5. `ChainedHashMap` - 18 edges
6. `renderMap()` - 17 edges
7. `Station K: Tòa nhà K (615, 245, East-Central Hub)` - 17 edges
8. `QueueEntry` - 16 edges
9. `esc()` - 16 edges
10. `CircularLinkedList` - 15 edges

## Surprising Connections (you probably didn't know these)
- `Section 0: Environment Preparation, Build, Launch & Troubleshooting` --semantically_similar_to--> `docs Copy - Section 0: Environment Preparation, Windows/Linux Setup & Troubleshooting`  [INFERRED] [semantically similar]
  HUONG_DAN_SU_DUNG_CAMPUS_BUS.pdf → docs/HUONG_DAN_SU_DUNG_CAMPUS_BUS.pdf
- `5-Campus Topology & 3 Closed-Loop Routes (A-E / C01-C03)` --semantically_similar_to--> `Campus Network & Default Fleet (5 Campuses, 3 Loop Routes)`  [INFERRED] [semantically similar]
  docs/ARCHITECTURE.md → README.md
- `FRONTEND_SELECT: Preserve Selected Pickup Stop Across Refresh with Missing-Stop Fallback` --semantically_similar_to--> `TC60, TC71, TC75: Split-Canvas Workbench UI, Theme/Auto-Run Controls & Pickup Select Preservation`  [INFERRED] [semantically similar]
  frontend/tests/select-preserve-report.txt → backend/tests/test_report.txt
- `Campus Bus Setup, User & Project Evaluation Guide (Root PDF)` --semantically_similar_to--> `Campus Bus Setup, User & Project Evaluation Guide (docs/ Mirror PDF)`  [INFERRED] [semantically similar]
  HUONG_DAN_SU_DUNG_CAMPUS_BUS.pdf → docs/HUONG_DAN_SU_DUNG_CAMPUS_BUS.pdf
- `Section 1: Central Dispatch Console & 3D Campus Map` --semantically_similar_to--> `docs Copy - Section 1: Central Dispatch Console & 3D Campus Map`  [INFERRED] [semantically similar]
  HUONG_DAN_SU_DUNG_CAMPUS_BUS.pdf → docs/HUONG_DAN_SU_DUNG_CAMPUS_BUS.pdf

## Import Cycles
- None detected.

## Hyperedges (group relationships)
- **Custom C++17 Data Structures Core Suite** — docs_architecture_circularlinkedlist, docs_architecture_linkedqueue, docs_architecture_binaryheap, docs_architecture_chainedhashmap [EXTRACTED 1.00]
- **Animate UI WAAPI Spring Motion Primitives** — frontend_design_motionhighlight, frontend_design_tabscontents, frontend_design_countingnumber, frontend_design_spring_dialog, frontend_design_flip_toast_stack, frontend_design_spring_buttons [EXTRACTED 1.00]
- **Split-Canvas 4-Tab Operations Workspace** — frontend_index_panel_fleet, frontend_index_panel_campuses, frontend_index_panel_routes, frontend_index_panel_logs [EXTRACTED 1.00]
- **End-to-End Traffic Incident, Segment Scoping & Recovery Verification** — backend_tests_test_report_traffic_eta_propagation, backend_tests_test_report_segment_scoped_congestion, backend_tests_route_direction_traffic_report_upstream_incident_delay, backend_tests_http_smoke_report_traffic_incident_api, backend_tests_http_smoke_report_sqlite_persistence [INFERRED 0.95]
- **Cross-Stack Two-Way Road Rendering, Directional Lanes & Navigation Verification** — frontend_tests_map_layout_report_layered_road_rendering, frontend_tests_map_layout_report_lane_dividers_junctions, frontend_tests_navigation_routes_report_scrollspy_balanced_routes, backend_tests_test_report_map_lane_and_fleet_ui, backend_tests_route_direction_traffic_report_lane_geometry [INFERRED 0.85]
- **Full-Stack Workbench UI, Auto-Run Event Logging & Select Preservation Verification** — backend_tests_http_smoke_report_ui_static, backend_tests_http_smoke_report_auto_sim_logging, backend_tests_test_report_workbench_ui_controls, backend_tests_test_report_event_log_stream, frontend_tests_select_preserve_report_pickup_select_fallback [INFERRED 0.85]
- **Campus Bus Multi-Platform Setup, 1-Click Launch & SQLite Concurrency Flow** — huong_dan_su_dung_campus_bus_windows_msys2_workflow, huong_dan_su_dung_campus_bus_linux_wsl_workflow, huong_dan_su_dung_campus_bus_sqlite_wal_isolation, huong_dan_su_dung_campus_bus_troubleshooting_playbook [EXTRACTED 1.00]
- **Real-Time Campus Bus Dispatch Operations Across 4 Console Tabs** — huong_dan_su_dung_campus_bus_split_canvas_ui, huong_dan_su_dung_campus_bus_two_layer_confirm, huong_dan_su_dung_campus_bus_priority_boost_mechanism, huong_dan_su_dung_campus_bus_localized_jam_abc, huong_dan_su_dung_campus_bus_csv_sample_validator, huong_dan_su_dung_campus_bus_dispatch_log_quick_ref [EXTRACTED 1.00]
- **Do_An_Nhom Excel Rubric Compliance & Automated Verification Suite** — huong_dan_su_dung_campus_bus_excel_rubric_ctdl, huong_dan_su_dung_campus_bus_excel_rubric_basic, huong_dan_su_dung_campus_bus_excel_rubric_advanced, huong_dan_su_dung_campus_bus_automated_test_acceptance [EXTRACTED 1.00]

## Communities (39 total, 3 thin omitted)

### Community 0 - "Frontend Workbench & API"
Cohesion: 0.06
Nodes (86): api(), validateRegisterInput(), validateTrafficInput(), validateTripInput(), addDispatchLogEntry(), $all(), appendBackendEvents(), applyTheme() (+78 more)

### Community 1 - "Campus Network Preview Diagrams"
Cohesion: 0.09
Nodes (64): Legend: All Roads Bidirectional (Tất cả đường hai chiều), Bus 01 (Blue Marker on Segment A–B Upper Lane), Bus 02 (Amber Marker on Segment F–G Lower Lane), Bus 03 (Green Marker on Segment B–C Upper Lane), Bus 04 (Red Highlighted Marker with Concentric Ring on Segment B–K), Bus 05 (Purple Marker on Segment C–D Upper Lane), Bus 06 (Teal Marker on Segment K–E Lower Lane), Bus 07 (Terracotta Marker on Segment K–G Right Lane) (+56 more)

### Community 2 - "System Architecture & Build"
Cohesion: 0.09
Nodes (43): bus_core Library Target (engine.cpp, storage.cpp), bus_dispatch Executable Target (main.cpp, server.cpp, ws2_32), bus_tests Executable Target (test_main.cpp), CTest functional_tests Target, CMake Project bus_dispatch (C++17), SQLite3 CMake Package Dependency, BinaryHeap<QueueEntry, Compare>, 5-Campus Topology & 3 Closed-Loop Routes (A-E / C01-C03) (+35 more)

### Community 3 - "Frontend Layout & Route Tests"
Cohesion: 0.05
Nodes (32): assert, fs, headerBlock, html, js, path, root, assert (+24 more)

### Community 4 - "Core Dispatch Engine Class"
Cohesion: 0.06
Nodes (13): Engine, activeStationJamSeconds_, autoRun_, busIndex_, eventSeq_, logSeq_, registrationSeq_, rng_ (+5 more)

### Community 5 - "User Guide & Rubric PDFs"
Cohesion: 0.11
Nodes (31): docs Copy - Automated Acceptance Summary (79/79 C++ Unit Tests & 12/12 HTTP Groups), docs Copy - Section 1: Central Dispatch Console & 3D Campus Map, docs Copy - Section 6: Dispatch Log, Header Bell Control & Light/Dark Theme, docs Copy - Sections 7A & 7B: Excel Rubric Evaluation Matrix (General, Basic, Advanced), Campus Bus Setup, User & Project Evaluation Guide (docs/ Mirror PDF), docs Copy - Section 5: Traffic Incident Log & CSV Sample Validator, docs Copy - Section 3: Ride Registration & Priority Queue Across 5 Campuses, docs Copy - Section 4: 3 Closed-Loop Routes & Approach-Segment Traffic Jam (+23 more)

### Community 6 - "Test Reports & Regression Logs"
Cohesion: 0.11
Nodes (32): HTTP_SIM01-SIM03: Auto-Run Simulation Lifecycle & Ordered Backend Logs, HTTP_REG01/02/06: Passenger Queue Registration, Trip CRUD & CSV School-Code Import, HTTP_SEED_SCALE: Campus Seed Topology & Fleet Scale (5 Buildings, 3 Routes, 5 Buses), HTTP_REG03/05: FIFO Mode Switch & Full SQLite Restart Recovery Including Incident Log, HTTP Smoke Test Report (11/11 PASS), HTTP_REG04: Traffic Jam Simulation, ETA Update & /api/traffic/log, HTTP_UI_STATIC: Split-Canvas Workbench & Design Tokens, TC56: Directional Lane Geometry Matching Travel-Direction Arrows (+24 more)

### Community 7 - "Engine Core Operations"
Cohesion: 0.12
Nodes (18): currentClockTime(), Engine::addBus(), Engine::cancelWaiting(), Engine::Engine(), Engine::importCsv(), Engine::logsJson(), Engine::passengersOn(), Engine::rebuildIndices() (+10 more)

### Community 8 - "SQLite WAL Storage Layer"
Cohesion: 0.15
Nodes (20): SqliteStore, Engine::defaultSchoolCode(), col(), Db, p, ensureColumn(), exec(), hasColumn() (+12 more)

### Community 9 - "HTTP Smoke & Preview Scripts"
Cohesion: 0.12
Nodes (10): main(), request(), start_server(), stop_server(), arrow(), esc(), line(), main() (+2 more)

### Community 10 - "HTTP Server Request Router"
Cohesion: 0.15
Nodes (13): closeSocket(), decode(), field(), HttpServer::HttpServer(), HttpServer::run(), intField(), json(), parseForm() (+5 more)

### Community 11 - "Toast Notifications & Motion"
Cohesion: 0.19
Nodes (3): nowClock(), snapshotPositions(), NotificationCenter

### Community 12 - "Trip State & Lapping Model"
Cohesion: 0.11
Nodes (19): Trip, busId, completedLaps, currentIndex, delayByStop, departureTime, dwellRemaining, freeSeats (+11 more)

### Community 14 - "ChainedHashMap Lookup Table"
Cohesion: 0.21
Nodes (6): ChainedHashMap, buckets_, hash_, size_, size_, size_

### Community 15 - "Traffic Incident Event Model"
Cohesion: 0.17
Nodes (11): buses_, people_, simEvents_, trips_, waiting_, TrafficEvent, affectedTrips, delayMinutes (+3 more)

### Community 16 - "Simulation Log Event Model"
Cohesion: 0.15
Nodes (11): simStepCount_, SimEvent, busId, message, routeId, seq, stationId, status (+3 more)

### Community 17 - "C++ Unit Test Harness"
Cohesion: 0.20
Nodes (4): findWait(), fixture(), hasPassenger(), test()

### Community 18 - "Congestion & ETA Calculation"
Cohesion: 0.23
Nodes (6): Engine::activeJamSecondsAt(), Engine::dashboardJson(), Engine::eligibleTripIndices(), Engine::etaMinutes(), Engine::offsetToStop(), Engine::reportTraffic()

### Community 19 - "Trip Lifecycle & Rotation"
Cohesion: 0.27
Nodes (6): Engine::addTrip(), Engine::arriveAtNextStation(), Engine::migrateLegacyDemoRoutes(), Engine::setAutoRun(), Engine::startTrip(), Engine::tickSeconds()

### Community 21 - "LinkedQueue FIFO Structure"
Cohesion: 0.18
Nodes (3): LinkedQueue, head_, tail_

### Community 22 - "Person & Passenger Onboarding"
Cohesion: 0.18
Nodes (10): Person, disabled, finalYear, id, name, type, Engine::addPerson(), Engine::personById() (+2 more)

### Community 23 - "Route & Stop Definitions"
Cohesion: 0.18
Nodes (11): routes_, Route, id, name, stops, Stop, minutesToNext, secondsToNext (+3 more)

### Community 24 - "Station & Campus Registry"
Cohesion: 0.22
Nodes (8): stations_, Station, campus, id, name, x, y, Engine::addStation()

### Community 25 - "Priority Queue Entry Ordering"
Cohesion: 0.20
Nodes (9): QueueEntry, assignedTripId, basePriority, boost, destinationStationId, personId, registrationSeq, stationId (+1 more)

### Community 26 - "BinaryHeap Priority Queue"
Cohesion: 0.29
Nodes (3): BinaryHeap, before_, data_

### Community 27 - "Hash & List Internal Nodes"
Cohesion: 0.22
Nodes (7): Node, key, next, value, Node, next, value

### Community 28 - "Bus Fleet & Plate Rotation"
Cohesion: 0.22
Nodes (8): Bus, capacity, id, plate, plateCursor, replacementCount, replacementPlates, Engine::busById()

### Community 29 - "Trip CRUD & Queue Assignment"
Cohesion: 0.25
Nodes (4): Engine::assignUnassignedWaiting(), Engine::deleteTrip(), Engine::registerWaiting(), Engine::updateTrip()

### Community 30 - "CSV Import & Audit Errors"
Cohesion: 0.22
Nodes (9): importErrors_, ImportError, line, raw, reason, ImportResult, errors, imported (+1 more)

### Community 31 - "Queue Mode Switching"
Cohesion: 0.29
Nodes (6): queueMode_, QueueMode, FIFO, Priority, Engine::processCurrentStop(), toString()

### Community 32 - "Trip Status State Machine"
Cohesion: 0.33
Nodes (6): TripStatus, Arrived, Congested, Moving, Scheduled, Stopped

### Community 33 - "HttpServer Configuration Class"
Cohesion: 0.33
Nodes (4): HttpServer, dbPath_, frontendDir_, port_

### Community 34 - "Onboard Passenger Tracking"
Cohesion: 0.40
Nodes (5): onboard_, Passenger, destinationStationId, personId, tripId

### Community 35 - "Passenger Priority Categories"
Cohesion: 0.40
Nodes (5): PersonType, DisabledStudent, FacultyStaff, FinalYearStudent, OtherStudent

### Community 36 - "Queue Linked Node"
Cohesion: 0.50
Nodes (3): Node, next, value

### Community 37 - "ETA Calculation Result"
Cohesion: 0.67
Nodes (3): EtaResult, minutes, tripId

## Knowledge Gaps
- **114 isolated node(s):** `FIFO`, `Priority`, `Scheduled`, `Moving`, `Arrived` (+109 more)
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 260 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **3 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `Engine` connect `Core Dispatch Engine Class` to `Engine Core Operations`, `SQLite WAL Storage Layer`, `HTTP Server Request Router`, `Trip State & Lapping Model`, `CLI Entrypoint & Headers`, `ChainedHashMap Lookup Table`, `Traffic Incident Event Model`, `Simulation Log Event Model`, `C++ Unit Test Harness`, `Congestion & ETA Calculation`, `Trip Lifecycle & Rotation`, `Person & Passenger Onboarding`, `Route & Stop Definitions`, `Station & Campus Registry`, `Priority Queue Entry Ordering`, `Bus Fleet & Plate Rotation`, `Trip CRUD & Queue Assignment`, `CSV Import & Audit Errors`, `Queue Mode Switching`, `HttpServer Configuration Class`, `Onboard Passenger Tracking`?**
  _High betweenness centrality (0.146) - this node is a cross-community bridge._
- **Are the 3 inferred relationships involving `Engine` (e.g. with `main()` and `HttpServer::run()`) actually correct?**
  _`Engine` has 3 INFERRED edges - model-reasoned connections that need verification._
- **What connects `FIFO`, `Priority`, `Scheduled` to the rest of the system?**
  _114 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `Frontend Workbench & API` be split into smaller, more focused modules?**
  _Cohesion score 0.05643896976483763 - nodes in this community are weakly interconnected._
- **Why does `ChainedHashMap` connect `ChainedHashMap Lookup Table` to `LinkedQueue FIFO Structure`, `Hash & List Internal Nodes`, `Core Dispatch Engine Class`, `CLI Entrypoint & Headers`?**
  _High betweenness centrality (0.036) - this node is a cross-community bridge._
- **Are the 2 inferred relationships involving `Campus Bus Network Preview Diagram (CAMPUS)` (e.g. with `Design Rationale: Opposite-End Dual-Depot Dispatch Entry (NHÀ XE 1 at West Stop A, NHÀ XE 2 at East Stop E)` and `Campus Graph Topology: 9-Segment Outer Ring with 10 Interior Chords Anchored at Central Hubs K and L`) actually correct?**
  _`Campus Bus Network Preview Diagram (CAMPUS)` has 2 INFERRED edges - model-reasoned connections that need verification._
- **Should `Campus Network Preview Diagrams` be split into smaller, more focused modules?**
  _Cohesion score 0.09438103599648814 - nodes in this community are weakly interconnected._