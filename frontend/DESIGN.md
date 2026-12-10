# Campus Bus — Hệ thống Thiết kế & Chuyển động (`baoyu-design` × `Animate UI`)

Tài liệu này mô tả chính xác hệ thống thiết kế và các thành phần chuyển động **đang được sử dụng thực tế** trong `frontend/` của **Campus Bus · Trường Đại học A**, làm chuẩn tham chiếu nhất quán theo quy trình **baoyu-design** và bộ hiệu ứng **Animate UI**.

---

## 1. Kiến trúc Bố cục Hiện hành (Split-Canvas Operations Workbench)

Giao diện giữ nguyên cấu trúc **Split-Canvas 2 cột** với thanh điều hướng phân đoạn cố định ở đầu trang (không dùng thanh sidebar dọc chiếm diện tích):

- **Thanh điều hành đầu trang (`.cmd-header`, cao tối thiểu `66px`)**:
  - Cụm thương hiệu (`.cmd-brand`): Biểu tượng xe buýt + **Campus Bus · Trường Đại học A**.
  - Thanh điều hướng 4 tab phân đoạn (`#opsTabsBar`, `role="tablist"`):
    1. **Đội xe & Chuyến** (`data-ops-tab="fleet"`, `#panel-fleet`)
    2. **Cơ sở & Hàng đợi** (`data-ops-tab="campuses"`, `#panel-campuses`)
    3. **Tuyến & Sự cố** (`data-ops-tab="routes"`, `#panel-routes` — kèm thanh mục con `#routesSubTabsBar`: *Tất cả*, *Lộ trình & Báo sự cố*, *Nhật ký sự cố*, *Kiểm duyệt CSV*)
    4. **Nhật ký điều phối** (`data-ops-tab="logs"`, `#panel-logs`, kèm huy hiệu đếm trực tiếp `#dispatchTabBadge`)
  - Cụm điều khiển hệ thống (`.cmd-controls`): Chip kết nối backend (`#connectionBadge`), công tắc *Tự động chạy* (`#autoRunToggle`), tiến bước `⏭ +5s` (`#stepSimBtn`), bật/tắt hàng đợi thông báo (`#notifToggleBtn`), và chuyển chế độ *Sáng / Tối* (`#themeToggle`).
- **Cột trái (`.map-column`, tỷ lệ `1.38fr`)**:
  - Dải 4 chỉ số tổng quan (`.summary-strip`): *Đội xe*, *Mạng lưới*, *Hành khách*, *Sự cố kẹt xe*.
  - Khung bản đồ SVG 3D toàn chiều cao (`#mapStage`): 5 cơ sở vòng kín (*Cơ sở 1*–*Cơ sở 5*), mạng đường 2 chiều 2 làn riêng, 2 nhà xe, thanh bật/tắt lớp (`.map-layer-bar`), huy hiệu cảnh báo mạng tuyến (`#congestedBadge`), bảng chi tiết ngữ cảnh (`#objectInspector`), chú giải (`.map-legend`) và điều khiển camera zoom/pan (`.map-controls`).
- **Cột phải (`.ops-column`, tỷ lệ `minmax(450px, 1.05fr)`)**:
  - Hiển thị khung nghiệp vụ tương ứng với tab đang chọn, có khoảng đệm đáy (`padding-bottom: 150px`) để khi cuộn xuống cuối không bị che bởi thông báo góc màn hình.
- **Ngăn xếp thông báo góc màn hình (`#stepToastRegion`)**:
  - Cố định ở **góc dưới bên phải màn hình** (`position: fixed; bottom: 16px; right: 18px; width: min(352px, calc(100vw - 32px));`), tối đa 2 thông báo hiển thị đồng thời (`MAX_VISIBLE_TOASTS = 2`), ưu tiên hiển thị ngay các thông báo thao tác (*thành công / cảnh báo / lỗi*) trước các bước đếm nhịp mô phỏng.

---

## 2. Hệ thống Token Thiết kế theo `baoyu-design` (`frontend/css/tokens.css`)

### 2.1. Thang màu Bề mặt & Chữ (Đạt chuẩn tương phản WCAG AA `>= 4.5:1`)

| Vai trò Token | Biến CSS | Chế độ Tối (`data-theme="dark"`) | Chế độ Sáng (`data-theme="light"`) |
|---|---|---|---|
| Nền tổng thể | `--bg-canvas` | `#0a0e17` (Deep Obsidian) | `#f7f7f4` (Warm Paper) |
| Nền thanh header | `--bg-header` | `rgba(13, 18, 29, 0.86)` | `rgba(252, 252, 251, 0.90)` |
| Bề mặt cấp 1 (Khung/Panel) | `--surface-1` | `#111726` | `#fcfcfb` (Editorial Alabaster) |
| Bề mặt cấp 2 (Thẻ/Ô nhập) | `--surface-2` | `#172033` | `#f3f3ee` |
| Bề mặt cấp 3 (Hover/Header bảng) | `--surface-3` | `#1f2b42` | `#e8e7e0` |
| Viên thuốc tab đang chọn | `--surface-pill-active` | `#24334f` | `#ffffff` |
| Kính mờ nổi trên bản đồ/toast | `--surface-glass` | `rgba(17, 23, 38, 0.88)` | `rgba(252, 252, 251, 0.92)` |
| Viền mảnh / Viền nhấn | `--border-subtle` / `--border-strong` | `#233049` / `#354868` | `#e2e0d8` / `#c7c4b8` |
| Chữ chính / Phụ / Mờ | `--text-primary` / `--text-secondary` / `--text-muted` | `#f3f6fc` / `#a3b1c6` / `#8292ab` | `#18181b` / `#3f3f46` / `#6b6b76` |
| Ô biểu tượng thương hiệu | `--brand-bg` / `--brand-border` / `--brand-ink` | `#13232c` / `#254852` / `#5eead4` | `#e8f1ef` / `#b8d5cf` / `#0d5e58` |
| Nút hành động (WCAG AA) | `--btn-primary-bg` / `--btn-danger-bg` | `#0f766e` / `#e11d48` (chữ `#ffffff`) | `#0f766e` / `#be123c` (chữ `#ffffff`) |

### 2.2. Màu Ngữ nghĩa Trạng thái & Bảng màu Tuyến CVD-Safe

- **Ngữ nghĩa trạng thái cố định**:
  - *Primary / Thành công* (`--accent-primary`): `#14b8a6` (Tối) / `#0d9488` (Sáng) — dùng cho nút hành động chính, kết nối ổn định, xe đang chạy và toast thành công (`✓`).
  - *Thông tin* (`--accent-info`): `#60a5fa` (Tối) / `#2563eb` (Sáng) — dùng cho huy hiệu số lượng, bước mô phỏng (`⏱`).
  - *Cảnh báo / Dừng đón* (`--accent-warn`): `#f59e0b` (Tối) / `#d97706` (Sáng) — dùng cho trạng thái dừng đón, tạm dừng tự động chạy, cảnh báo (`▲`).
  - *Nguy hiểm / Kẹt xe / Xóa* (`--accent-danger`): `#f43f5e` (Tối) / `#e11d48` (Sáng) — dùng cho trạng thái `ĐANG KẸT`, sự cố giao thông, nút xóa và toast lỗi (`✕`).
- **Bảng màu phân biệt tuyến an toàn mù màu (CVD-safe categorical palette)**:
  - `C01`: `--cat-route-1: #3b82f6` (Cobalt Azure)
  - `C02`: `--cat-route-2: #f59e0b` (Ochre Amber)
  - `C03`: `--cat-route-3: #14b8a6` (Veridian Teal)

### 2.3. Typography, Khoảng cách & Bo góc

- **Phông chữ**:
  - Giao diện (`--font-sans`): `'Inter', 'Be Vietnam Pro', 'Segoe UI', system-ui, sans-serif`, cỡ chữ cơ sở `15.5px` (`line-height: 1.5`).
  - Mã định danh & thời gian (`--font-mono`): `'JetBrains Mono', ui-monospace, Consolas, monospace`, cỡ chữ `11px`–`12.5px`.
  - Số liệu thẳng cột: Bật `font-variant-numeric: tabular-nums` trên toàn bộ KPI, ETA, thời gian, bộ đếm huy hiệu và số dòng CSV.
- **Thang bo góc**: `--radius-xs: 6px`, `--radius-sm: 8px`, `--radius-md: 12px`, `--radius-lg: 16px`, `--radius-pill: 999px`.
- **Ngưỡng Responsive**:
  - `> 1240px`: Header 1 hàng ngang đầy đủ, lưới 2 cột `1.38fr / minmax(450px, 1.05fr)`.
  - `<= 1240px`: Thanh tab tự xuống hàng gọn trong header.
  - `<= 1180px`: Chuyển sang bố cục 1 cột dọc, bản đồ cao `64vh` (`min-height: 500px`).
  - `<= 820px`: Dải tổng quan chia 2×2, biểu mẫu chuyển sang 1 cột, ngăn xếp toast co theo bề ngang màn hình (`calc(100vw - 24px)`).

---

## 3. Thành phần & Quy tắc Chuyển động `Animate UI` (`frontend/js/motion.js`)

Sử dụng bộ giải dao động điều hòa tắt dần (**Harmonic Spring Solver** `solveSpringSamples`) chạy trực tiếp trên **Web Animations API (WAAPI)** tăng tốc phần cứng, tự động tắt hiệu ứng khi hệ điều hành bật `prefers-reduced-motion: reduce`:

1. **`MotionHighlight` (`createMotionHighlight`) — `stiffness: 360, damping: 32, mass: 0.9`**:
   - Viên thuốc nền `.motion-highlight-pill` trượt và co giãn mượt theo kích thước thật của nút đang chọn tại 4 vị trí: thanh 4 tab chính (`#opsTabsBar`), thanh lọc đội xe (`#fleetFilterBar`), thanh mục con Tuyến & Sự cố (`#routesSubTabsBar`) và thanh lọc Nhật ký điều phối (`#dispatchFilterBar`).
2. **`TabsContents` (`animateTabPanelIn`) — `stiffness: 300, damping: 32, mass: 1.0`**:
   - Khi chuyển giữa các tab hoặc mục con (ví dụ mở riêng mục *Nhật ký sự cố*), nội dung trượt nhẹ theo đúng hướng trái/phải (`±18px -> 0`) kèm độ mờ tinh tế, không gây giật mắt.
3. **`CountingNumber` (`animateKpiValue`) — nội suy `320ms` + nhịp nảy `stiffness: 380, damping: 24`**:
   - Nội suy mượt một hoặc nhiều con số trong cùng chuỗi thống kê (`5 xe`, `25 trên xe · 30 chờ`, `100 ghế trống`, số sự cố, bộ đếm dòng CSV hợp lệ/lỗi).
4. **Spring Dialog (`springPopIn` / `springDialogClose`) — `stiffness: 350, damping: 28, mass: 0.9`**:
   - Áp dụng cho hộp thoại sửa chuyến (`#editTripModal`), hộp thoại xác nhận thao tác quan trọng (`#confirmModal` cho cả **Sửa chuyến**, **Xóa chuyến** và **Hủy lượt chờ**), và bảng `Object Inspector` trên bản đồ. Hỗ trợ đóng bằng phím `Escape` theo đúng thứ tự lớp (`z-index`).
5. **FLIP Toast Stack (`snapshotPositions` + `playFlipStack`) — `stiffness: 340, damping: 30, mass: 0.9`**:
   - Khi thông báo ở góc dưới bên phải xuất hiện hoặc tự ẩn, các thông báo còn lại trượt mượt về vị trí mới theo kỹ thuật FLIP.
6. **Phản hồi nhấn nút (`attachSpringButtons`) — `stiffness: 420, damping: 22, mass: 0.8`**:
   - Tạo độ lún nhẹ (`scale(0.968)`) khi nhấn chuột/chạm và bật lò xo về `1.0` khi nhả hoặc rời con trỏ.
