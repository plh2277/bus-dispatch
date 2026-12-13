# Kiến trúc Hệ thống — Campus Bus (`Trường Đại học A`)

## 1. Tổng quan kiến trúc

Hệ thống được thiết kế theo mô hình **Client–Server cục bộ không phụ thuộc bundler ngoài**:

1. **Lõi nghiệp vụ & Mô phỏng (`backend/src/engine.cpp`, `backend/include/structures.hpp`)**: Viết hoàn toàn bằng **C++17**, tự cài đặt các cấu trúc dữ liệu cốt lõi phục vụ môn Cấu trúc dữ liệu & Giải thuật.
2. **Tầng lưu trữ bền vững (`backend/src/storage.cpp`)**: **SQLite 3** giao dịch nguyên tử (`BEGIN IMMEDIATE ... COMMIT`), bật chế độ `WAL` (`PRAGMA journal_mode=WAL; PRAGMA synchronous=NORMAL`) kết hợp `sqlite3_busy_timeout(5000)` để tránh lỗi khóa khi đọc/ghi đồng thời, kèm ràng buộc `CHECK`/`UNIQUE` và tự di trú lược đồ (`ensureColumn`). Mặc định mỗi lần khởi chạy tạo phiên mới sạch (dùng cờ `--resume` nếu muốn nạp lại phiên SQLite cũ).
3. **Máy chủ HTTP & Luồng thời gian thực (`backend/src/server.cpp`)**: Socket TCP thuần C++ tương thích đa nền tảng (**Winsock2** trên Windows và **POSIX sockets** trên Linux), chạy đồng thời luồng nền tiến bước mô phỏng mỗi giây dưới sự bảo vệ của `std::mutex`.
4. **Giao diện điều hành (`frontend/`)**: Kiến trúc **ES Modules thuần trình duyệt** kết hợp bố cục **Split-Canvas Operations Workbench**, hệ thống token màu **`baoyu-design`** (`tokens.css`) và động cơ vật lý lò xo **`Animate UI`** (`motion.js` trên nền Web Animations API).

---

## 2. Cấu trúc dữ liệu tự cài đặt & Độ phức tạp thuật toán

| Cấu trúc dữ liệu (`structures.hpp`) | Ứng dụng trong hệ thống | Độ phức tạp thao tác chính |
|---|---|---|
| **`CircularLinkedList<Stop>`** | Biểu diễn lộ trình khép kín của từng tuyến xe (`C01`–`C03`), cho phép xe đi vòng liên tục từ trạm cuối về trạm đầu và quay về đúng `startIndex`. | Thêm điểm dừng `pushBack`: `O(1)`; truy cập theo chỉ số `at`: `O(k)`; tìm bước kế tiếp trên vòng: `O(1)` theo node hoặc `O(S)` theo chỉ số (`S` là số trạm trên tuyến, mặc định `S <= 5`). |
| **`LinkedQueue<QueueEntry>`** | Hàng đợi hành khách theo nguyên tắc **FIFO** (đến trước phục vụ trước) khi người điều hành chọn chế độ `FIFO`. | `push`: `O(1)`; `pop`: `O(1)`; duyệt/lọc theo trạm khi xe ghé bến: `O(W)` (`W` là tổng số người đang chờ). |
| **`BinaryHeap<QueueEntry, Compare>`** | Hàng đợi ưu tiên **Priority Queue** (Min-Heap theo khóa `(effectivePriority, seq)`) phục vụ đúng thứ tự ưu tiên đối tượng và chống đói lượt (`boost`). | `push`: `O(log W)`; `pop` phần tử ưu tiên cao nhất: `O(log W)`; xem đỉnh `top`: `O(1)`. |
| **`ChainedHashMap<K, V>`** | Bảng băm nối kết riêng (*Separate Chaining*, hệ số tải `<= 0.75` tự `rehash`) dùng để tra cứu nhanh xe (`busIndex_`), chuyến (`tripIndex_`), tuyến (`routeIndex_`) và hành khách (`personIndex_`); 5 cơ sở (`stations_`) lưu bằng `std::map`. | `put`, `get`, `contains`, `erase`: trung bình `O(1)`, xấu nhất `O(N)` khi xung đột toàn bộ; `rehash`: `O(N + B)`. |

### Độ phức tạp các nghiệp vụ chính trong `Engine` (`engine.cpp`)

- **`priorityFor(person)`**: `O(1)` — tính mức ưu tiên nhỏ nhất (cao nhất) trên tất cả nhóm đối tượng mà hành khách thuộc về (`FACULTY=1`, `DISABLED=2`, `FINAL_YEAR=3`, `STUDENT=4`).
- **`processCurrentStop(trip, allowBoarding)`**: `O(P + W log W)`, với `P` là số hành khách đang trên xe và `W` là kích thước hàng đợi chờ (chế độ Priority dùng `BinaryHeap`; chế độ FIFO sắp ứng viên theo `registrationSeq` rồi đẩy/lấy qua `LinkedQueue` `O(1)`/phần tử).
- **`etaMinutes(tripId, stationId)`**: `O(S)` — tra cứu chuyến & tuyến bằng `ChainedHashMap` (`O(1)` trung bình) và cộng dồn `dwellRemaining`/thời gian chờ khởi hành, thời gian chạy từng chặng và độ trễ `max(delayByStop, activeStationJamSeconds_)` dọc vòng tuyến dài `S` trạm.
- **`reportTraffic(stationId, delayMinutes)`**: `O(T * S)` với `T` chuyến xe và `S` trạm mỗi tuyến — cập nhật `delayByStop` cho mọi chuyến đi qua cơ sở bị kẹt, chuyển chuyến đang chạy trực tiếp vào trạm đó sang `CONGESTED`, và ghi bản ghi vào `traffic_` kèm danh sách chuyến bị ảnh hưởng.
- **`importCsv(csvText)`**: `O(L * (T + S))` với `L` dòng CSV — kiểm tra hợp lệ từng dòng (6 cột, mã trường `DHQG-HCM`, định dạng giờ `HH:MM`, tồn tại xe/tuyến qua bảng băm `O(1)`, sức chứa ghế, chống trùng mã chuyến).

---

## 3. Mạng lưới cơ sở & Dữ liệu mẫu khởi tạo

Hệ thống khởi tạo 5 cơ sở khép kín thuộc **Trường Đại học A**:

| Mã nội bộ | Tên hiển thị trên UI | Vai trò kết nối |
|---|---|---|
| `A` | **Cơ sở 1** | Cửa ngõ phía Tây (gần Nhà xe 1), điểm đầu tuyến `C01`, `C03` |
| `B` | **Cơ sở 2** | Trục trung chuyển Bắc (giao của cả 3 tuyến `C01`, `C02`, `C03`) |
| `C` | **Cơ sở 3** | Cụm Đông Bắc (`C01`, `C02`) |
| `D` | **Cơ sở 4** | Cụm Đông Nam (gần Nhà xe 2, `C01`, `C02`) |
| `E` | **Cơ sở 5** | Nút giao Nam – Trung tâm (giao của cả 3 tuyến `C01`, `C02`, `C03`) |

- **3 tuyến khép kín**:
  - `C01`: `A → B → C → D → E → A` (2 xe: `CX-01`, `CX-02`)
  - `C02`: `B → C → D → E → B` (2 xe: `CX-03`, `CX-04`)
  - `C03`: `A → B → E → A` (1 xe: `CX-05`)
- **Khởi tạo hành khách**: 5 xe × 25 chỗ (tổng 125 chỗ), nạp sẵn **25 khách trên xe** (5 khách/xe, còn 20 ghế trống/xe) và **30 khách đang chờ** tại 5 cơ sở.

---

## 4. Lược đồ lưu trữ SQLite & Toàn vẹn dữ liệu

Tệp SQLite lưu 9 bảng chính trong một giao dịch nguyên tử:
- `meta(key PRIMARY KEY, value)` — lưu chế độ hàng đợi (`PRIORITY`/`FIFO`), bộ đếm tuần tự `seq`, trạng thái `auto_run`, bước mô phỏng.
- `stations`, `routes`, `route_stops` (`CHECK(minutes_to_next > 0 AND seconds_to_next > 0)`).
- `buses` (`CHECK(capacity > 0)`), `bus_spare_plates`.
- `trips` (`CHECK(free_seats >= 0)`, lưu `school_code`, `start_index`, `current_index`, `status`, `seconds_to_next_stop`, `segment_duration_seconds`, `dwell_remaining`, `completed_laps`).
- `trip_delays` (`CHECK(minutes >= 0)`).
- `people`, `waiting_queue` (`registration_seq UNIQUE`), `onboard_passengers`.
- `traffic` (`CHECK(delay_minutes > 0)`, lưu bền vững `station_id`, `delay_minutes`, `note`, `timestamp`, `affected_trips`).

Hàm `ensureColumn()` tự động bổ sung các cột mới (`school_code`, `timestamp`, `affected_trips`) khi mở tệp CSDL từ phiên bản trước mà không làm mất dữ liệu hiện hữu.

---

## 5. Giao thức REST API

| Phương thức & Đường dẫn | Chức năng |
|---|---|
| `GET /api/dashboard` | Trả về toàn bộ trạng thái đội xe, 5 cơ sở, 3 tuyến, hàng đợi, hành khách, `automatic`, `simStepCount`, `latestLogSeq`. |
| `GET /api/logs?since=<seq>` | Trả về các sự kiện mô phỏng thực tế (`STEP_START`, `TRIP_DEPART`, `TRIP_ARRIVE`, `PASSENGER_BOARD`, `PASSENGER_ALIGHT`, `TRAFFIC_REPORTED`, v.v.) có `seq > since`. |
| `GET /api/traffic/log` | Trả về danh sách sự cố giao thông bền vững từ SQLite (`stationId`, `delayMinutes`, `timestamp`, `affectedTrips`, `affectedCount`). |
| `POST /api/autorun` | Bật/tắt tự động chạy mô phỏng (`enabled=true\|false`), lưu ngay vào SQLite và không reset vị trí xe. |
| `POST /api/tick` | Tiến thủ công `seconds` giây mô phỏng trên backend. |
| `POST /api/trip/create`, `/update`, `/delete` | Thêm, cập nhật, xóa chuyến xe với kiểm tra ràng buộc xe/tuyến/giờ/sức chứa. |
| `POST /api/register`, `/cancel` | Đăng ký chờ xe (tự phân công chuyến & điểm đến hợp lệ phía trước) hoặc hủy đăng ký chờ. |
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
