# Báo cáo Kiểm thử — Campus Bus (`Trường Đại học A`)

- **Ngày kiểm thử**: 14/12/2026 (`v3.1.2.1`)
- **Môi trường thực thi**: Windows (MSYS2 UCRT64 `g++` 14.2.0 C++17, Winsock2 `ws2_32`, SQLite 3, CMake + CTest, Python 3.12, trình duyệt WebView `1440×900`).

---

## 1. Kiểm thử đơn vị & nghiệp vụ C++ (`test_main` & `CTest`)

- **Lệnh chạy thực tế**:
  - `g++ -std=c++17 -O2 -Ibackend/include backend/src/engine.cpp backend/src/storage.cpp backend/tests/test_main.cpp -lsqlite3 -o build/test_main.exe`
  - `.\build\test_main.exe`
  - *(Tùy chọn khi build qua CMake: `ctest --test-dir build/cmake --output-on-failure`)*
- **Kết quả**: **95/95 trường hợp PASS (`SUMMARY|95|0`)**.
- **Phạm vi bao phủ chính**:
  - **Cấu trúc dữ liệu tự cài đặt (`TC01`–`TC12`, `TC40`, `TC87`–`TC89`)**: `CircularLinkedList` (`tail_` `O(1)`), `LinkedQueue` (FIFO `std::sort` + `LinkedQueue` `O(W log W)`), `BinaryHeap` (Priority Queue), `ChainedHashMap` (Separate Chaining + `rehash` tự động tại `0.75`, lập chỉ mục `trip`/`bus`/`route`/`person` và tra cứu `findTrip`/`findPerson` `O(1)`).
  - **Quản lý chuyến, ca hoạt động & ràng buộc dữ liệu (`TC13`–`TC22`, `TC57`–`TC61`, `TC76`, `TC80`–`TC86`)**: tạo/sửa/xóa chuyến, kiểm tra định dạng giờ `HH:MM` và khung giờ kết thúc `endTime`, đồng bộ giờ khởi hành với đồng hồ hệ thống, xếp hàng áp dụng khi xe về bến (`TRIP_CHANGE_QUEUED` / `TRIP_CHANGE_APPLIED` / `TRIP_SHIFT_ENDED`), nhập CSV 6 cột có `school_code = DHQG-HCM` và loại bỏ dòng lỗi chi tiết.
  - **Hàng đợi ưu tiên, đa nhóm ưu tiên, FIFO & chống bỏ rơi (`TC23`–`TC31`, `TC72`–`TC73`, `TC90`–`TC91`)**: thứ tự `FACULTY (1) > DISABLED (2) > FINAL_YEAR (3) > STUDENT (4)`, người thuộc nhiều nhóm nhận mức cao nhất (`TC72`), giữ bất biến không tạo khách ảo (`TC73`), cộng dồn `boost` tối đa tới bậc `1`, xe về bến xuất phát trong vòng bình thường vẫn đón đúng khách đã phân công (`TC90`), và hàng đợi FIFO giữ đúng thứ tự `registrationSeq` sau khi hủy chờ (`TC91`).
  - **Mô phỏng hành trình vòng kín, xoay vòng biển số & kẹt xe đồng bộ theo trạm (`TC32`–`TC56`, `TC62`–`TC70`, `TC77`–`TC78`, `V3_CLOCK`)**: 5 cơ sở vòng kín, 3 tuyến, 5 xe (25 chỗ/xe), kẹt đúng đoạn đường trực tiếp vào trạm sự cố (`TC77`), đồng bộ xe vòng lại hoặc mới nhập CSV khi sự cố chưa kết thúc và tự thông khi hết kẹt (`TC78`), bật/tắt `autoRun`, đồng hồ qua ngày (`V3_CLOCK`), giới hạn bộ nhớ sự kiện (`<= 300`).
  - **Lưu trữ SQLite 3 an toàn (WAL + `busy_timeout`) & Nhật ký sự cố (`TC41`, `TC49`, `TC51`, `TC54`, `TC59`, `TC74`, `TC79`, `TC82`)**: lưu 13 bảng với thời điểm `timestamp`, `affectedTrips`, `endTime`, `pendingAction`, kiểm thử ghi/đọc đồng thời đa luồng không phát sinh `database is locked` (`TC79`).
  - **Kiến trúc giao diện Split-Canvas + `baoyu-design` + `Animate UI` (`TC71`, `TC75`)**: xác nhận `.workbench-shell` (không có `#appSidebar`), 4 tab điều hành gồm `Nhật ký điều phối`, hệ thống token `tokens.css` (Dark & Light), động cơ lò xo `motion.js`, `#incidentLogSection`, `#confirmModal` và `DESIGN.md`.

Chi tiết xuất tại: `backend/tests/test_report.txt`.

---

## 2. Kiểm thử tích hợp HTTP & Phục hồi SQLite (`http_smoke.py` & `verify_redesign.py`)

### 2.1. `python frontend/tests/verify_redesign.py`
- `REDESIGN_STATIC | PASS` — Kiểm tra bố cục Split-Canvas Workbench, ánh xạ nhất quán `Trường Đại học A` và `Cơ sở 1`–`Cơ sở 5`, `tokens.css`, `motion.js`, `MAX_VISIBLE_TOASTS = 2`, bảng kiểm duyệt CSV 3 cột và hộp thoại xác nhận `#confirmModal`.
- `REDESIGN_LIVE_HTTP | PASS` — Xác minh phục vụ HTTP `200 OK` cho toàn bộ ES Modules, bật/tắt `/api/autorun`, đăng ký/hủy chờ xe, chuyển chế độ `FIFO`, ghi nhận sự cố `/api/traffic` + đọc `/api/traffic/log`, nhập CSV nhận `importReport`, và lưu SQLite.

### 2.2. `python backend/tests/http_smoke.py`
- **Kết quả**: **12/12 nhóm kiểm thử tích hợp PASS**:
  1. `HTTP_UI_STATIC | PASS` — Phục vụ `/`, `/css/tokens.css`, `/css/app.css`, `/js/motion.js`, `/js/app.js`, `/js/map3d.js`, `/js/formatters.js`, `/js/notifications.js`, `/js/api.js` và `/data/trips_sample.csv` (`text/csv`).
  2. `HTTP_SEED_SCALE | PASS` — 5 cơ sở vòng kín (`A`–`E`), 3 tuyến (`C01`–`C03`), 5 xe (25 chỗ/xe), 25 khách trên xe, 30 khách đang chờ.
  3. `HTTP_SIM01_LOG01 | PASS` — Tự động chạy tiến bước thời gian thực và phát sự kiện `/api/logs` tăng dần theo `seq`.
  4. `HTTP_SIM02_LOG02 | PASS` — Tắt tự động chạy dừng tiến bước ngay lập tức, giữ nguyên vị trí xe và không sinh sự kiện giả.
  5. `HTTP_SIM03 | PASS` — Bật lại tự động chạy tiếp tục từ đúng trạng thái tạm dừng.
  6. `HTTP_REG01 | PASS` — Đăng ký chờ xe tại cơ sở và tự động phân công chuyến + điểm đến phía trước.
  7. `HTTP_REG02 | PASS` — Tạo mới và xóa chuyến xe qua REST API.
  8. `HTTP_REG06 | PASS` — Nhập CSV hợp lệ (`DHQG-HCM`) và từ chối dòng sai mã trường kèm lý do.
  9. `HTTP_REG04 | PASS` — Giả lập kẹt xe cập nhật `CONGESTED`, `ETA` và ghi vào `/api/traffic/log`.
  10. `HTTP_REG03_SAVE | PASS` — Chuyển sang `FIFO` và lưu xuống SQLite.
  11. `HTTP_REG05 | PASS` — Khởi động lại với cờ `--resume` phục hồi đầy đủ chuyến xe, hành khách, chế độ `FIFO` và Nhật ký sự cố từ SQLite.
  12. `HTTP_REG05_FRESH | PASS` — Khởi động mặc định (không truyền `--resume`) luôn khởi tạo phiên mới sạch sẽ (`5` xe, `25` khách trên xe, `30` khách chờ, `0` sự cố).

Chi tiết xuất tại: `backend/tests/http_smoke_report.txt`.

---

## 3. Kiểm chứng trực quan E2E trên trình duyệt (`http://127.0.0.1:8080`, `1440×900`)

- **Lỗi Console / Mạng**: `0` lỗi JavaScript console; toàn bộ tài nguyên CSS & ES Modules tải `HTTP 200`.
- **Bố cục Split-Canvas Operations Workbench**: Hiển thị đúng `.cmd-header`, cột trái (4 ô KPI tổng quan + bản đồ SVG 3D toàn chiều cao), cột phải (`.ops-column` với 4 tab phân đoạn gồm `Đội xe & Chuyến`, `Cơ sở & Hàng đợi`, `Tuyến & Sự cố`, `Nhật ký điều phối`), hoàn toàn không có sidebar trái.
- **Màu sắc `baoyu-design`**: Chuyển đổi mượt giữa chế độ Tối (`#0a0e17` / `#111726`) và chế độ Sáng giấy ấm (`#f7f7f4` / `#fcfcfb`), lưu bền vững trong `localStorage`.
- **Hiệu ứng `Animate UI`**: Viên thuốc `.motion-highlight-pill` trượt lò xo chính xác theo kích thước/vị trí của từng tab trên `#opsTabsBar` và các thanh lọc `#fleetFilterBar`, `#dispatchFilterBar`.
- **Thông báo & Nút chuông góc trên**: Ngăn xếp `#stepToastRegion` neo gọn ở góc dưới bên phải màn hình (`bottom: 16px; right: 18px`), không che bản đồ; nút chuông `#notifToggleBtn` tối giản chỉ giữ biểu tượng kèm chấm số đỏ ở góc trên.
