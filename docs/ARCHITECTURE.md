# Kiến trúc Hệ thống — Campus Bus (`Trường Đại học A`)

## 1. Tổng quan kiến trúc

Hệ thống được thiết kế theo mô hình **Client–Server cục bộ không phụ thuộc bundler ngoài**:

1. **Lõi nghiệp vụ & Mô phỏng (`backend/src/engine.cpp`, `backend/include/structures.hpp`)**: Viết hoàn toàn bằng **C++17**, tự cài đặt các cấu trúc dữ liệu cốt lõi phục vụ môn Cấu trúc dữ liệu & Giải thuật.
2. **Tầng lưu trữ bền vững (`backend/src/storage.cpp`)**: **SQLite 3** giao dịch nguyên tử (`BEGIN IMMEDIATE ... COMMIT`), bật chế độ `WAL` (`PRAGMA journal_mode=WAL; PRAGMA synchronous=NORMAL`) kết hợp `sqlite3_busy_timeout(5000)` để tránh lỗi khóa khi đọc/ghi đồng thời, kèm ràng buộc `CHECK`/`UNIQUE` và tự di trú lược đồ (`ensureColumn`). Mặc định mỗi lần khởi chạy tạo phiên mới sạch (dùng cờ `--resume` nếu muốn nạp lại phiên SQLite cũ).
3. **Máy chủ HTTP & Vòng lặp mô phỏng (`backend/src/server.cpp`)**: Socket TCP thuần C++ tương thích đa nền tảng (**Winsock2** trên Windows và **POSIX sockets** trên Linux), vận hành bằng **vòng lặp đơn luồng (single-threaded event loop)** dùng `select()` với timeout `100ms`, gọi `advance()` trực tiếp trong vòng lặp, tự lưu SQLite định kỳ mỗi 5 giây và ghi ngay sau mỗi yêu cầu `POST` làm thay đổi trạng thái (không lưu trùng lặp trên `/api/scenario` hay `/api/save`).
4. **Giao diện điều hành (`frontend/`)**: Kiến trúc **ES Modules thuần trình duyệt** kết hợp bố cục **Split-Canvas Operations Workbench**, hệ thống token màu **`baoyu-design`** (`tokens.css`) và động cơ vật lý lò xo **`Animate UI`** (`motion.js` trên nền Web Animations API).

---

## 2. Cấu trúc dữ liệu tự cài đặt & Độ phức tạp thuật toán

| Cấu trúc dữ liệu (`structures.hpp`) | Ứng dụng trong hệ thống | Độ phức tạp thao tác chính |
|---|---|---|
| **`CircularLinkedList<Stop>`** | Biểu diễn lộ trình khép kín của từng tuyến xe (`C01`–`C03`), cho phép xe đi vòng liên tục từ trạm cuối về trạm đầu và quay về đúng `startIndex`. | Thêm điểm dừng `pushBack`: `O(1)`; truy cập theo chỉ số `at`: `O(k)`; tìm bước kế tiếp trên vòng: `O(1)` theo node hoặc `O(S)` theo chỉ số (`S` là số trạm trên tuyến, mặc định `S <= 5`). |
| **`LinkedQueue<QueueEntry>`** | Hàng đợi hành khách theo nguyên tắc **FIFO** (đến trước phục vụ trước) khi người điều hành chọn chế độ `FIFO`. | `push`: `O(1)`; `pop`: `O(1)`; lọc ứng viên từ danh sách chờ `waiting_` tốn `O(N)`; đẩy/lấy `W` ứng viên chế độ FIFO tốn `O(W)` (không cần `std::sort` vì `waiting_` tăng dần sẵn theo `registrationSeq`). |
| **`BinaryHeap<QueueEntry, Compare>`** | Hàng đợi ưu tiên **Priority Queue** (Min-Heap theo khóa `(effectivePriority, seq)`) phục vụ đúng thứ tự ưu tiên đối tượng và chống đói lượt (`boost`). | `push`: `O(log W)`; `pop` phần tử ưu tiên cao nhất: `O(log W)`; xem đỉnh `top`: `O(1)`. |
| **`ChainedHashMap<K, V>`** | Bảng băm nối kết riêng (*Separate Chaining*, hệ số tải `<= 0.75` tự `rehash`) dùng để tra cứu nhanh xe (`busIndex_`), chuyến (`tripIndex_`), tuyến (`routeIndex_`) và hành khách (`personIndex_`); 5 cơ sở (`stations_`) lưu bằng `std::map`. | `put`, `get`, `contains`, `erase`: trung bình `O(1)`, xấu nhất `O(N)` khi xung đột toàn bộ; `rehash`: `O(N + B)`. |

### Độ phức tạp các nghiệp vụ chính trong `Engine` (`engine.cpp`)

Ký hiệu: `N = waiting_.size()`, `W` = ứng viên chờ đúng chuyến tại trạm (`W <= N`), `P = onboard_.size()` (tổng khách trên xe toàn hệ thống, `P <= T * C`), `C = bus.capacity`, `k` = khách xuống tại trạm (`k <= C`), `L` = khách bị sót (`L <= W`), `T = trips_.size()`, `S` = số trạm trên tuyến (`S <= 5`), `U` = số khách chờ chưa được gán chuyến (`U <= N`), `L_csv` = số dòng CSV.

- **`priorityFor(person)`**: `O(1)` — tính mức ưu tiên nhỏ nhất (cao nhất) trên tất cả nhóm đối tượng mà hành khách thuộc về (`FACULTY=1`, `DISABLED=2`, `FINAL_YEAR=3`, `STUDENT=4`).
- **`processCurrentStop(trip, allowBoarding, reassignWhenBlocked)`**: tổng quát `O((k + 1) · P + N + W + min(W, C) · N + L · T² · S²)` ở chế độ `FIFO` (thay `W` bằng `W log W` ở chế độ `Priority`): trả khách `onboard_.erase` tốn `O((k + 1) · P)`; lọc `waiting_` tốn `O(N)`; xếp ứng viên `LinkedQueue` tốn `O(W)` hoặc `BinaryHeap` tốn `O(W log W)`; đón khách (`find_if` + `erase` trên `waiting_`) tốn `O(min(W, C) · N)`; khách bị sót tăng `boost = min(3, boost + 1)` và gọi `assignEntry()` tốn `O(N + L · T² · S²)`. Khi `C, T, S` cố định (`C <= 25, S <= 5`): `FIFO` rút gọn thành `O(N)` và `Priority` là `O(N + W log W) <= O(N log N)`. Khi xe vừa về bến xuất phát trong vòng chạy bình thường, bước trả khách giữ nguyên danh sách phân công (`reassignWhenBlocked = false`) trước khi `handleReturnToDepot()` quyết định xử lý chờ/hết ca.
- **`etaMinutes(tripId, stationId)`**: `O(T · S²)` (khi `S` cố định `<= 5`: `O(T)`) — tra cứu chuyến & tuyến trung bình `O(1)` qua `ChainedHashMap`, `indexOf` tốn `O(S)`, khởi tạo bằng `dwellRemaining` (`Stopped`/`Arrived`) hoặc `max(0, departureTime - clockSec)` (`Scheduled`) hoặc `secondsToNextStop` (`Moving`/`Congested`), rồi lặp tối đa `S` bước gọi `stops.at()` (`O(S)`) và `activeJamSecondsAt()` (duyệt `T` chuyến × `stops.at()` = `O(T · S)`).
- **`reportTraffic(stationId, delayMinutes)`**: `O(T² · S²)` (khi `S` cố định: `O(T²)`) — cập nhật bộ đếm trạm `activeStationJamSeconds_` và duyệt `T` chuyến (mỗi chuyến gọi `indexOf` `O(S)` và `etaMinutes` `O(T · S²)`), tách 2 nhánh: xe đang ở đoạn đi trực tiếp vào trạm sự cố chuyển `CONGESTED` và cộng thẳng vào `secondsToNextStop`/`segmentDurationSeconds`; xe chưa tới đoạn tiếp cận (hoặc chưa chạy) được ghi trễ vào `delayByStop[target]`; xe đứng ngay tại hoặc vừa rời trạm đó được giữ nguyên trong vòng hiện tại.
- **`importCsv(csvText)`**: `O(L_csv · (T + N + U · T² · S²))` — kiểm duyệt từng dòng CSV (6 cột, không trống, `school_code = DHQG-HCM`, định dạng giờ `HH:MM`, tồn tại xe/tuyến qua bảng băm `O(1)`, sức chứa `[0, capacity]`, chống trùng mã chuyến). Mỗi dòng hợp lệ gọi `addTrip()` duyệt `trips_` (`O(T)`), chuẩn hóa `freeSeats = bus.capacity` để giữ bất biến không sinh khách ảo (`TC73`), và gọi `assignUnassignedWaiting()` (`O(N + U · T² · S²)`).

---

## 3. Mạng lưới cơ sở & Dữ liệu mẫu khởi tạo

Hệ thống khởi tạo 5 cơ sở khép kín thuộc **Trường Đại học A**:

| Mã nội bộ | Tên gốc (`seedDemoData`) | Tên hiển thị trên UI (`formatters.js`) | Vai trò kết nối |
|---|---|---|---|
| `A` | `Giảng đường A` | **Cơ sở 1** | Cửa ngõ phía Tây (gần Nhà xe 1), điểm đầu tuyến `C01`, `C03` |
| `B` | `Giảng đường B` | **Cơ sở 2** | Trục trung chuyển Bắc (giao của cả 3 tuyến `C01`, `C02`, `C03`) |
| `C` | `Tòa nhà C` | **Cơ sở 3** | Cụm Đông Bắc (`C01`, `C02`) |
| `D` | `Giảng đường D` | **Cơ sở 4** | Cụm Đông Nam (gần Nhà xe 2, `C01`, `C02`) |
| `E` | `Tòa nhà E` | **Cơ sở 5** | Nút giao Nam – Trung tâm (giao của cả 3 tuyến `C01`, `C02`, `C03`) |

- **3 tuyến khép kín**:
  - `C01`: `A → B → C → D → E → A` (2 xe: `CX-01`, `CX-02`)
  - `C02`: `B → C → D → E → B` (2 xe: `CX-03`, `CX-04`)
  - `C03`: `A → B → E → A` (1 xe: `CX-05`)
- **Khởi tạo hành khách**: 5 xe × 25 chỗ (tổng 125 chỗ), nạp sẵn **25 khách trên xe** (5 khách/xe, còn 20 ghế trống/xe) và **30 khách đang chờ** tại 5 cơ sở.

---

## 4. Lược đồ lưu trữ SQLite & Toàn vẹn dữ liệu

Tệp SQLite (`backend/src/storage.cpp`) lưu đúng **13 bảng** trong một giao dịch nguyên tử (`BEGIN IMMEDIATE ... COMMIT`):
- `stations(id, name, campus, x, y)` — danh sách cơ sở và tọa độ bản đồ.
- `routes(id, name)`, `route_stops(route_id, seq, station_id, minutes_to_next, seconds_to_next)` (`CHECK(minutes_to_next>0)`, `CHECK(seconds_to_next>0)`).
- `buses(id, plate, capacity, plate_pool, plate_cursor, replacement_count)` (`CHECK(capacity>0)`, lưu danh sách biển dự phòng ngay trong cột `plate_pool`).
- `trips(id, bus_id, route_id, departure_time, end_time, free_seats, status, current_index, seconds_to_next, segment_duration, dwell_remaining, last_dwell, started, rotation_pending, completed_laps, start_index, school_code, pending_action, pending_bus_id, pending_route_id, pending_departure_time, pending_end_time)` (`CHECK(free_seats>=0)`).
- `trip_delays(trip_id, stop_index, minutes)` (`CHECK(minutes>=0)`).
- `persons(id, name, type, disabled, final_year)`.
- `waiting(person_id, station_id, assigned_trip_id, destination_id, base_priority, boost, registration_seq)` (`registration_seq UNIQUE`).
- `onboard(person_id, trip_id, destination_id)`.
- `traffic(seq, station_id, delay_minutes, timestamp, affected_trips)` (`CHECK(delay_minutes>0)`, lưu thời điểm mô phỏng và danh sách chuyến bị ảnh hưởng).
- `active_jams(station_id, remaining_seconds)` (`CHECK(remaining_seconds>0)`).
- `import_errors(seq, line, raw, reason)`.
- `settings(id CHECK(id=1), queue_mode, registration_seq, event_seq, auto_run, sim_step, sim_elapsed)` — lưu chế độ hàng đợi (`FIFO`/`PRIORITY`), bộ đếm tuần tự và trạng thái mô phỏng.

Hàm `ensureColumn()` tự động di trú cột còn thiếu trên CSDL cũ khi `save`/`load` (`stations.x/y`, `route_stops.seconds_to_next`, `buses.plate_pool/plate_cursor/replacement_count`, `trips.segment_duration/rotation_pending/completed_laps/start_index/school_code/end_time/pending_*`, `settings.auto_run/sim_step/sim_elapsed`, `traffic.timestamp/affected_trips`) mà không làm mất dữ liệu hiện hữu.

---

## 5. Giao thức REST API

| Phương thức & Đường dẫn | Chức năng |
|---|---|
| `GET /api/dashboard` | Trả về toàn bộ trạng thái đội xe, 5 cơ sở, 3 tuyến, hàng đợi, hành khách, `automatic`, `simStepCount`, `latestLogSeq`. |
| `GET /api/stations` | Trả về JSON danh sách 5 cơ sở kèm hàng đợi chi tiết tại từng trạm. |
| `GET /api/logs?since=<seq>` | Trả về các sự kiện mô phỏng thực tế (`STEP_START`, `TRIP_DEPART`, `TRIP_ARRIVE`, `PASSENGER_BOARD`, `PASSENGER_ALIGHT`, `TRAFFIC_REPORTED`, `TRIP_CHANGE_QUEUED`, `TRIP_CHANGE_APPLIED`, v.v.) có `seq > since`. |
| `GET /api/traffic/log` | Trả về danh sách sự cố giao thông bền vững từ SQLite (`stationId`, `delayMinutes`, `timestamp`, `affectedTrips`, `affectedCount`). |
| `POST /api/scenario` | Nạp kịch bản mô phỏng mẫu (`normal`, `priority`, `starvation`) và lưu giao dịch SQLite trước khi hoán đổi trạng thái. |
| `POST /api/autorun` | Bật/tắt tự động chạy mô phỏng (`enabled=true\|false`), lưu ngay vào SQLite và không reset vị trí xe. |
| `POST /api/speed` | Đổi hệ số tốc độ mô phỏng (`1`, `5`, `10`, `20`, `30`, `60`). |
| `POST /api/tick` | Tiến thủ công `seconds` (`1..86400`) giây mô phỏng trên backend. |
| `POST /api/start` | Khởi động thủ công một chuyến đang ở trạng thái `SCHEDULED`. |
| `POST /api/arrive-next` | Mô phỏng thủ công xe tiến đến trạm kế tiếp trên tuyến. |
| `POST /api/trip/create`, `/update`, `/delete` | Thêm, cập nhật, xóa chuyến xe (áp dụng ngay trước giờ khởi hành/khi đang đậu bến hoặc xếp hàng đợi về bến khi đang chạy trong ca). |
| `POST /api/register`, `/cancel` | Đăng ký chờ xe (tra cứu `findPerson` `O(1)` và phân công chuyến & điểm đến hợp lệ phía trước) hoặc hủy đăng ký chờ. |
| `POST /api/mode` | Chuyển đổi chế độ phục vụ giữa `PRIORITY` (`BinaryHeap`) và `FIFO` (`LinkedQueue`). |
| `POST /api/traffic` | Ghi nhận sự cố kẹt xe tại một cơ sở, cập nhật `ETA` và trạng thái `CONGESTED`. |
| `POST /api/import` | Kiểm duyệt và nhập dữ liệu chuyến từ CSV 6 cột, trả về `importReport` (`imported`, `skipped`, `errors`). |
| `POST /api/save` | Ghi cưỡng bức trạng thái hiện tại xuống tệp SQLite. |

---

## 6. Kiến trúc Frontend (`Split-Canvas` + `baoyu-design` + `Animate UI`)

- **`frontend/css/tokens.css` (`baoyu-design`)**: Định nghĩa thang bề mặt 4 cấp (`canvas`, `surface-1..3`), chữ 3 cấp đạt tương phản WCAG AA trên cả nền Tối (`#0a0e17`) và nền Sáng giấy ấm (`#f7f7f4` / `#fcfcfb`), bảng màu tuyến CVD-safe và token bản đồ 3D.
- **`frontend/js/motion.js` (`Animate UI`)**: Cung cấp `solveSpringSamples()`, `springAnimate()`, `createMotionHighlight()`, `animateTabPanelIn()`, `animateKpiValue()`, `snapshotPositions()`/`playFlipStack()`, `springPopIn()`, và `attachSpringButtons()`.
- **`frontend/js/notifications.js`**: Quản lý đồng thời hai luồng thông tin tách biệt:
  1. **Nhật ký điều phối (`#dispatchLogPanel`)**: Đặt tại tab thứ 4 trong thanh điều hành 4 tab (`#opsTabsBar`), có lọc theo nhóm (`Tất cả`, `Xe & Cơ sở`, `Hành khách`, `Kẹt xe`) và giới hạn 200 sự kiện mới nhất.
  2. **Thông báo bước mô phỏng (`#stepToastRegion`)**: Ngăn xếp tối đa 2 toast đặt gọn ở góc dưới bên phải màn hình với hiệu ứng dồn vị trí FLIP spring, chống trùng theo `seq`, và điều khiển tạm dừng/bật bằng nút chuông kèm huy hiệu đỏ ở góc trên thanh tiêu đề.
- **`frontend/js/map3d.js`**: Dựng bản đồ SVG phối cảnh 3D gồm mặt đường hợp nhất nhiều lượt vẽ, 2 làn xe hai chiều (`ROAD_LANE_OFFSET = 7`), khối cơ sở 3D đặt lùi khỏi mặt đường, 2 nhà xe, và xe buýt nội suy mượt theo đúng làn hướng chạy.
