# Campus Bus — Hệ thống Quản lý & Điều phối Xe buýt Nội bộ Trường Đại học A

Hệ thống mô phỏng, quản lý và điều phối xe buýt nội bộ khuôn viên trường đại học theo thời gian thực, xây dựng bằng **C++17 + SQLite 3 + Giao diện Web Split-Canvas Operations Workbench (HTML/CSS/ES Modules)**.

> **Tài liệu hướng dẫn trực quan có ảnh chụp minh họa từng bước (PDF 10 trang — Phiên bản V5):** [HUONG_DAN_SU_DUNG_CAMPUS_BUS.pdf](docs/HUONG_DAN_SU_DUNG_CAMPUS_BUS.pdf)
> **Bản đồ tri thức kiến trúc mã nguồn (Graphify — 844 nodes, 2.074 edges, 39 cụm):** [GRAPH_REPORT.md](graphify-out/GRAPH_REPORT.md) · [graph.html](graphify-out/graph.html)

---



---

## 1. Tính năng & Nghiệp vụ cốt lõi

### 1.1. Mạng lưới khuôn viên & Đội xe mặc định
- **Trường hiển thị:** **Trường Đại học A** (mã trường nghiệp vụ trong CSV/CSDL: `DHQG-HCM`).
- **5 cơ sở khép kín (`Cơ sở 1` → `Cơ sở 5`, mã nội bộ `A`–`E`):** Kết nối bởi mạng đường **2 chiều (2 làn riêng biệt có mũi tên hướng chạy)**.
- **3 tuyến vòng kín (`CircularLinkedList`):**
  - `C01` (*Vòng Toàn Khuôn Viên*): `Cơ sở 1 → Cơ sở 2 → Cơ sở 3 → Cơ sở 4 → Cơ sở 5 → Cơ sở 1`
  - `C02` (*Vòng Đông – Trung tâm*): `Cơ sở 2 → Cơ sở 3 → Cơ sở 4 → Cơ sở 5 → Cơ sở 2`
  - `C03` (*Vòng Tây – Bắc*): `Cơ sở 1 → Cơ sở 2 → Cơ sở 5 → Cơ sở 1`
- **Đội xe khởi tạo sạch mỗi phiên:**
  - **5 chuyến đang hoạt động** (`CX-01` → `CX-05`, sức chứa **25 hành khách/xe**) phân bổ 1–2 xe/tuyến, kèm **3 xe dự phòng** (`CX11`–`CX13`) để tạo chuyến mới hoặc nhập từ CSV.
  - Sẵn có **25 hành khách trên xe** (5 khách/xe) và **30 hành khách đang chờ** tại 5 cơ sở (`passengers + freeSeats = capacity`).
  - Mỗi lần xe hoàn tất một vòng tuyến tại đúng trạm xuất phát, hệ thống tự động xoay vòng biển số dự phòng.

### 1.2. Quản lý chuyến xe & Hàng đợi hành khách (FIFO / Priority Queue)
- **Thêm / Sửa / Xóa chuyến xe:** Kiểm tra chặt định dạng giờ `HH:MM`, tồn tại xe/tuyến, sức chứa 25 chỗ và xác nhận an toàn 2 lớp cho cả Sửa và Xóa.
- **2 chế độ hàng đợi chuyển đổi tức thì:**
  - **Priority Queue (`BinaryHeap`):** **Giảng viên / Cán bộ (bậc 1) > Sinh viên khuyết tật (bậc 2) > Sinh viên năm cuối (bậc 3) > Sinh viên khác (bậc 4)**. Người thuộc nhiều nhóm nhận bậc cao nhất; cùng bậc xét theo thứ tự đăng ký (`seq`).
  - **FIFO (`LinkedQueue`):** Ai đăng ký trước lên xe trước.
- **Cơ chế chống bỏ rơi (`boost`):** Khi xe tới bến nhưng hết ghế trống, hành khách bị sót lại tại bến đó được tự động tăng 1 bậc ưu tiên (tối đa tới bậc `1`) và phân công sang chuyến phù hợp kế tiếp.

### 1.3. Giả lập kẹt xe theo đoạn tiếp cận & Nhật ký sự cố
- Báo kẹt xe tại một cơ sở (`+1..180` phút) sẽ:
  - Bật bộ đếm sự cố đang hoạt động theo trạm (`activeStationJamSeconds_`) đồng bộ với mọi xe đang hướng vào cơ sở đó.
  - Cập nhật tức thời **ETA** cho toàn bộ chuyến có lộ trình đi qua cơ sở sự cố.
  - Chỉ đánh dấu **`ĐANG KẸT` (`CONGESTED`)** và tô đỏ đúng **đoạn đường trực tiếp đi vào cơ sở bị kẹt** — kể cả xe đứng tại trạm sự cố rồi vòng lại hay xe mới nhập từ CSV trong lúc sự cố chưa kết thúc; các đoạn đường xa vẫn thông thoáng bình thường.
  - Tự động thông thoáng trở lại khi hết thời gian kẹt và lưu lịch sử vào **Nhật ký sự cố kẹt xe** (`GET /api/traffic/log`).

### 1.4. Kiểm duyệt dữ liệu CSV 6 cột
- Hỗ trợ nhập tệp CSV gồm 6 cột: `trip_id,bus_id,route_id,school_code,departure_time,free_seats`.
- Tự động lọc bỏ dòng lỗi (thiếu/thừa cột, trống trường, sai mã trường, sai giờ `25:99`, ghế không nguyên hoặc vượt 25, trùng mã chuyến) **không crash**, xuất bảng kiểm duyệt 3 cột: **Dòng → Nguyên nhân loại bỏ → Dữ liệu gốc trong CSV** (quy ước: cột `free_seats` được kiểm duyệt trong `[0, capacity]` rồi chuẩn hóa bằng `bus.capacity` trong `addTrip()` để giữ bất biến không sinh khách ảo).
- Nút **CSV mẫu** tải thẳng tệp chuẩn [data/trips_sample.csv](data/trips_sample.csv) (gồm sẵn **1 dòng đúng `CX-11` + 3 dòng lỗi `CX-14..CX-16`**) để kiểm thử ngay trong 5 giây.

### 1.5. Lưu trữ SQLite 3 an toàn & Khởi tạo mới mặc định
- Sử dụng **SQLite 3** với giao dịch nguyên tử (`BEGIN IMMEDIATE ... COMMIT`), chế độ **`WAL`** (`PRAGMA journal_mode=WAL; PRAGMA synchronous=NORMAL`) và **`busy_timeout = 5000ms`** giúp chống lỗi `database is locked` khi đọc/ghi đồng thời.
- **Mặc định mỗi lần mở máy chủ luôn khởi tạo phiên mới sạch sẽ** (không kéo theo dữ liệu của lần chạy trước).
- Nếu cần nạp tiếp trạng thái SQLite đã lưu từ phiên trước, chỉ cần thêm cờ `--resume`.

### 1.6. Giao diện Split-Canvas Operations Workbench
- **Cột trái:** 4 ô số liệu tổng quan (`Đội xe`, `Mạng lưới`, `Hành khách`, `Sự cố kẹt xe`) + **Bản đồ 3D tương tác** (lăn chuột phóng to/thu nhỏ `78%–250%`, kéo bản đồ, bật/tắt 5 lớp hiển thị, bấm vào xe/cơ sở/nhà xe để xem hồ sơ nhanh).
- **Cột phải (4 tab điều hành):** `Đội xe & Chuyến` · `Cơ sở & Hàng đợi` · `Tuyến & Sự cố` · `Nhật ký điều phối`.
- **Tiện ích điều hành:** Công tắc `Tự động chạy` (Bật/Tắt không mất trạng thái), tua nhanh `+5s`, biểu tượng chuông kèm chấm số đỏ ở góc nút (bấm để tạm dừng/bật lại thông báo), đổi chủ đề **Tối / Sáng** (lưu `localStorage`), thông báo góc dưới phải tự ẩn.

---

## 2. Cấu trúc dữ liệu tự cài đặt & Độ phức tạp

Toàn bộ cấu trúc dữ liệu cốt lõi được tự cài đặt trong [backend/include/structures.hpp](backend/include/structures.hpp):

| Cấu trúc dữ liệu | Vai trò trong chương trình | Độ phức tạp chính |
|---|---|---|
| `CircularLinkedList<Stop>` | Lưu lộ trình vòng kín của 3 tuyến `C01–C03` | `pushBack`: `O(1)` · duyệt vòng `S` trạm: `O(S)` |
| `LinkedQueue<QueueEntry>` | Hàng đợi hành khách chế độ `FIFO` | `push`: `O(1)` · `pop`: `O(1)` |
| `BinaryHeap<QueueEntry, Cmp>` | Hàng đợi ưu tiên chế độ `Priority` (Min-Heap) | `push`: `O(log W)` · `pop`: `O(log W)` · `top`: `O(1)` |
| `ChainedHashMap<K, V>` | Bảng băm nối kết riêng (`rehash` khi tải > `0.75`) tra cứu xe/chuyến/tuyến/hành khách | `put / get / erase`: trung bình `O(1)` |

Chi tiết thuật toán và lược đồ API xem thêm tại [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md).

---

## 3. Yêu cầu môi trường trước khi chạy

Chương trình chạy gọn nhẹ không cần Node.js, npm hay hệ quản trị CSDL nặng:

| Phần mềm / Công cụ | Mức độ | Mục đích |
|---|---|---|
| **Trình biên dịch C++17 (`g++`)** | Bắt buộc | Biên dịch máy chủ lõi C++17 |
| **Thư viện SQLite 3 (`libsqlite3`)** | Bắt buộc | Lưu trữ dữ liệu giao dịch nguyên tử |
| **Trình duyệt Web bất kỳ** | Có sẵn | Chrome, Edge, Firefox hoặc Safari để mở giao diện |
| **CMake / Make & Python 3** | Tùy chọn | Build bằng CMake/Make và chạy kiểm thử tích hợp HTTP |

---

## 4. Hướng dẫn Cài đặt & Khởi chạy chi tiết

### Cách 1 — Windows (Dễ nhất: Mở 1 chạm bằng `start_campus_bus.bat`)

1. **Cài đặt môi trường C++17 & SQLite 3 (chỉ cần làm 1 lần duy nhất cho máy mới):**
   - Tải và cài **MSYS2** miễn phí tại `https://www.msys2.org` (mặc định cài ở `C:\msys64`, hoặc bất kỳ ổ `D:`, `E:`, `F:`).
   - Mở ứng dụng **MSYS2 UCRT64** trong Start Menu và chạy lệnh:
     ```bash
     pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-sqlite3 mingw-w64-ucrt-x86_64-cmake
     ```
2. **Chạy chương trình:**
   - Mở thư mục dự án và **nhấp đúp tệp `start_campus_bus.bat`**.
   - Tệp sẽ tự động:
     - Dò tìm môi trường MSYS2/MinGW từ ổ `C:` đến `G:` (không cần chỉnh `PATH` thủ công).
     - Tự biên dịch `build\bus_dispatch.exe` nếu chưa có file chạy.
     - Tự chọn cổng rảnh (mặc định `8080`; nếu đang bận sẽ tự chuyển sang `8081..8099` và tách riêng tệp `data\bus_dispatch_<cổng>.db`).
     - Khởi chạy máy chủ và **tự mở trình duyệt** tới `http://127.0.0.1:<cổng>`.
   - Muốn dừng chương trình: đóng cửa sổ Terminal hoặc bấm `Ctrl + C`.

*(Các tùy chọn bổ sung khi chạy từ PowerShell/CMD:)*
```powershell
.\start_campus_bus.bat --rebuild     # Ép biên dịch lại sau khi chỉnh sửa mã nguồn C++
.\start_campus_bus.bat --resume      # Nạp tiếp phiên làm việc SQLite đã lưu trước đó
.\start_campus_bus.bat --port 8090   # Chỉ định cổng cố định
.\start_campus_bus.bat --no-browser  # Chạy máy chủ mà không tự mở trình duyệt
```

### Cách 2 — Linux / macOS / WSL (hoặc Git Bash)

1. **Cài đặt gói cần thiết (Ubuntu / Debian):**
   ```bash
   sudo apt update && sudo apt install -y g++ make cmake libsqlite3-dev python3
   ```
2. **Khởi chạy 1 lệnh:**
   ```bash
   chmod +x run.sh
   ./run.sh
   ```
   *(Hỗ trợ đầy đủ các cờ `--rebuild`, `--resume`, `--port 8090`, `--no-browser` tương tự Windows.)*

### Cách 3 — Build & Chạy thủ công bằng CMake hoặc `g++`

```bash
# Build bằng CMake (khuyến nghị đa nền tảng)
cmake -S . -B build/cmake
cmake --build build/cmake -j2

# Chạy máy chủ (Linux / macOS)
./build/cmake/bus_dispatch --port 8080 --db data/bus_dispatch.db --frontend frontend

# Chạy máy chủ (Windows PowerShell — thay C: bằng ổ cài MSYS2 nếu khác)
$env:PATH = "C:\msys64\ucrt64\bin;" + $env:PATH
.\build\cmake\bus_dispatch.exe --port 8080 --db data/bus_dispatch.db --frontend frontend
```

Hoặc biên dịch trực tiếp bằng `g++` trên Windows PowerShell:
```powershell
$env:PATH = "C:\msys64\ucrt64\bin;" + $env:PATH
New-Item -ItemType Directory -Force build | Out-Null
g++ -std=c++17 -O2 -Ibackend/include backend/src/engine.cpp backend/src/storage.cpp backend/src/server.cpp backend/src/main.cpp -lsqlite3 -lws2_32 -o build/bus_dispatch.exe
.\build\bus_dispatch.exe --port 8080 --db data/bus_dispatch.db --frontend frontend
```

---

## 5. Hướng dẫn sử dụng nhanh

1. **Tab `Đội xe & Chuyến`:** Theo dõi tiến độ từng xe theo giây, bấm vào xe/cơ sở trên bản đồ 3D để mở hồ sơ nhanh (nhấn `Esc` để bỏ lọc nổi bật); cuộn cuối tab bấm `+ Thêm chuyến xe mới` hoặc bấm `Sửa` / `Xóa` trên thẻ xe (có hộp thoại xác nhận 2 lớp).
2. **Tab `Cơ sở & Hàng đợi`:** Chuyển nhanh giữa `Priority` và `FIFO`; điền mã SV/CB, họ tên, đối tượng, chọn cơ sở đứng đón rồi bấm `Đăng ký & phân công` để quan sát xe đón theo đúng bậc ưu tiên.
3. **Tab `Tuyến & Sự cố`:**
   - Chọn cơ sở và số phút chậm (`1–180`) rồi bấm `Ghi nhận kẹt xe` để thấy chỉ các đoạn đi trực tiếp vào cơ sở sự cố hóa đỏ và cập nhật ETA.
   - Xem lịch sử tại mục `Nhật ký sự cố kẹt xe` hoặc bấm `Lưu SQLite ngay`.
   - Bấm nút `CSV mẫu` để tải `trips_sample.csv` rồi nạp ngược lại vào ô `Kiểm duyệt dữ liệu CSV` để kiểm thử tự động 1 dòng đúng + 3 dòng lỗi.
4. **Tab `Nhật ký điều phối`:** Theo dõi toàn bộ luồng sự kiện thật từ máy chủ C++ (lọc theo `Tất cả`, `Xe & Cơ sở`, `Hành khách`, `Kẹt xe`).

---

## 6. Khắc phục lỗi thường gặp

- **Thiếu `libsqlite3-0.dll` hoặc không nhận lệnh `g++` (Windows):** Hãy chạy bằng `start_campus_bus.bat` (tự động dò MSYS2 từ ổ `C:` đến `G:`); nếu gõ tay, nhớ thêm `$env:PATH = "<Ổ>:\msys64\ucrt64\bin;" + $env:PATH`.
- **Lỗi `Cannot bind port 8080` hoặc `database is locked`:** Đóng cửa sổ `bus_dispatch` cũ đang chạy ngầm, hoặc dùng `start_campus_bus.bat` / `./run.sh` (tự chọn cổng rảnh + tự tách file `bus_dispatch_<cổng>.db`, đồng thời SQLite đã bật chế độ `WAL` + `busy_timeout = 5000ms`).
- **Trình duyệt báo `Không tìm thấy tài nguyên`:** Luôn chạy lệnh đứng tại thư mục gốc chứa thư mục con `frontend/`.

---

## 7. Kiểm thử tự động

1. **95 bài kiểm thử đơn vị & nghiệp vụ C++ (`test_main` / `CTest`):**
   ```bash
   ctest --test-dir build/cmake --output-on-failure
   ```
2. **12 nhóm kiểm thử tích hợp HTTP, khởi tạo mới mặc định & phục hồi SQLite (`--resume`):**
   ```bash
   python backend/tests/http_smoke.py
   ```
3. **Kiểm thử kiến trúc giao diện Split-Canvas & API trực tiếp:**
   ```bash
   python frontend/tests/verify_redesign.py
   ```

Xem báo cáo kiểm thử chi tiết tại [docs/TEST_REPORT.md](docs/TEST_REPORT.md).

---

## 8. Cấu trúc thư mục

```text
bus-dispatch/
├── start_campus_bus.bat             # Khởi chạy 1 chạm trên Windows (tự dò MSYS2, tự chọn cổng, tự mở trình duyệt)
├── run.sh                           # Khởi chạy 1 chạm trên Linux / macOS / Git Bash
├── CMakeLists.txt                   # Cấu hình build CMake + CTest đa nền tảng
├── Makefile                         # Cấu hình build nhanh bằng GNU Make
├── README.md                        # Tài liệu tổng quan & hướng dẫn đầy đủ
├── HUONG_DAN_SU_DUNG_CAMPUS_BUS.pdf # Cẩm nang PDF 10 trang (V5) có ảnh chụp, chú thích & bảng đánh giá
├── backend/
│   ├── include/
│   │   ├── structures.hpp           # CircularLinkedList, LinkedQueue, BinaryHeap, ChainedHashMap
│   │   ├── engine.hpp               # Mô hình thực thể, sự kiện mô phỏng, giao diện Engine
│   │   └── server.hpp               # HTTP server đa nền tảng (Winsock2 / POSIX)
│   ├── src/
│   │   ├── engine.cpp               # Điều phối, ưu tiên, ETA, kẹt xe theo trạm, kiểm duyệt CSV
│   │   ├── storage.cpp              # SQLite 3 (WAL + busy_timeout + giao dịch nguyên tử + migration)
│   │   ├── server.cpp               # REST API & phục vụ tệp tĩnh an toàn
│   │   └── main.cpp                 # CLI (--port, --db, --frontend, --resume), khởi tạo mới mặc định
│   └── tests/
│       ├── test_main.cpp            # 95 bài kiểm thử C++ (CTDL, nghiệp vụ, kẹt xe, SQLite WAL)
│       └── http_smoke.py            # 12 nhóm kiểm thử tích hợp HTTP thời gian thực
├── frontend/
│   ├── DESIGN.md                    # Đặc tả hệ thống màu baoyu-design + chuyển động Animate UI
│   ├── index.html                   # Giao diện Split-Canvas Operations Workbench
│   ├── css/
│   │   ├── tokens.css               # Biến màu Dark & Light chuẩn tương phản WCAG AA, CVD-safe
│   │   └── app.css                  # Bố cục Split-Canvas, bản đồ 3D, bảng CSV, toast góc màn hình
│   ├── js/
│   │   ├── motion.js                # Động cơ vật lý lò xo WAAPI (spring, MotionHighlight, FLIP)
│   │   ├── formatters.js            # Chuẩn hóa hiển thị Trường ĐH A & Cơ sở 1–5
│   │   ├── api.js                   # Giao tiếp REST API & kiểm tra dữ liệu phía client
│   │   ├── notifications.js         # Hàng đợi FLIP Toast góc màn hình & hộp thoại xác nhận 2 lớp
│   │   ├── map3d.js                 # Bản đồ SVG 3D, đường 2 chiều, nhà xe, đoạn kẹt cục bộ
│   │   └── app.js                   # Điều phối trạng thái ứng dụng & đồng bộ thời gian thực
│   └── tests/
│       └── verify_redesign.py       # Kiểm thử tĩnh & HTTP động giao diện ES Modules
├── data/
│   └── trips_sample.csv             # Tệp CSV mẫu (1 dòng hợp lệ + 3 dòng lỗi kiểm thử)
├── docs/
│   ├── ARCHITECTURE.md              # Tài liệu kiến trúc, CTDL, Big-O & REST API
│   ├── TEST_REPORT.md               # Báo cáo kết quả kiểm thử tổng hợp
│   └── HUONG_DAN_SU_DUNG_CAMPUS_BUS.pdf
└── graphify-out/
    ├── GRAPH_REPORT.md              # Báo cáo phân tích đồ thị tri thức (God Nodes, 39 cộng đồng)
    ├── graph.html                   # Đồ thị tương tác trực quan mở bằng trình duyệt
    └── graph.json                   # Dữ liệu đồ thị chuẩn GraphRAG (844 nodes, 2.074 edges)
```

## Cập nhật điều phối

Xem [ghi chú cập nhật](docs/UPDATE_DISPATCH.md) về chế độ tạm dừng mặc định, mã chuyến, xe khả dụng và đồng hồ mô phỏng.
