# V5 – Kịch bản demo hàng đợi

Trong Cơ sở & Hàng đợi, chọn kịch bản và bấm Nạp kịch bản. Xác nhận sẽ thay thế phiên hiện tại và SQLite; sao lưu DB trước nếu cần. Auto tắt, đồng hồ 05:00:00, tốc độ x20. Không thay đổi thuật toán phân công, Binary Heap hay công thức boost.

## Hàng đợi ưu tiên
Trạm B có DEMO-01, DEMO-02 (SV thường, đến trước), DEMO-03 (SV khuyết tật), DEMO-04 (giảng viên, đến sau), tất cả đi C. CX-01 ở A có 23 khách thật đi C, còn 2 ghế. Tua 30 giây: Priority đón DEMO-04 rồi DEMO-03; FIFO (nạp lại và chọn FIFO trước khi tua) đón DEMO-01 rồi DEMO-02. Xem Nhật ký điều phối > Hành khách để thấy thứ tự lên xe.

## Chống bỏ rơi
Cùng 4 khách, thêm CX-02 ở E có 24 khách thật đi C, còn 1 ghế. Tua 30 giây: DEMO-01 và DEMO-02 lỡ CX-01, ưu tiên 4 → 3, chuyển sang CX-02. Tua thêm 15 giây: CX-02 đón DEMO-01, DEMO-02 lỡ lần hai, ưu tiên 3 → 2. Tua tiếp để quan sát. Mức 1 là cao nhất; boost tối đa 3. Không bảo đảm đón được nếu không có ghế/chuyến phù hợp.

## Khôi phục
Chọn Vận hành bình thường và nạp lại: 5 chuyến, 30 khách chờ, 25 khách trên xe. Đây là reset dữ liệu mẫu, không phải khôi phục phiên cũ.

## Kiểm thử
Linux: make all test (83 backend, 23 map, 12 navigation, select-preserve); backend/tests/demo_scenarios_http.py kiểm tra API trên DB dùng riêng. Chưa kiểm thử trực quan Windows/trình duyệt. PDF và Graphify chưa cập nhật.
