# V4 — Tốc độ và bước tua
- Mặc định x20; hỗ trợ x1, x5, x10, x20, x30, x60.
- Bước tua mặc định 60 giây; hỗ trợ 5, 15, 30, 60, 300, 600, 900, 1800 giây. Backend xử lý từng giây, giữ trạng thái tự động chạy.
- Poll 250 ms, nội suy requestAnimationFrame 250 ms trên cùng đoạn đường; giữ SVG xe và tránh thay thế lớp bản đồ nếu markup không đổi. Khi chuyển đoạn, vị trí cập nhật trực tiếp để tránh cắt đường. Chưa kiểm tra trực quan trên trình duyệt/Windows.
- Kiểm thử Linux: backend 83/83, map 23/23, navigation 12/12, select preserve PASS; HTTP 6 tốc độ và 8 bước tua khi tạm dừng PASS. TC39 cập nhật chu kỳ polling dự kiến.
