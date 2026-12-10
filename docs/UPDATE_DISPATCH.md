# Cập nhật điều phối

- Khởi động tạm dừng, giữ đội xe mẫu tại vị trí ban đầu. Bật tự động hoặc +5s để tiến mô phỏng. Chuyến mới tạo/nhập khi tạm dừng chờ khởi hành.
- Mã chuyến là nhãn chính; mã xe, biển số, tuyến là thông tin phụ.
- Mỗi xe chỉ được gán một chuyến, kể cả chuyến chờ. Thêm, sửa, CSV đều kiểm tra. Xóa chuyến thành công giải phóng xe. SQLite cũ có xe trùng sẽ bị từ chối khi --resume, không ghi đè.
- Đồng hồ bắt đầu 05:00:00, tăng theo số giây tick, lưu SQLite. CSDL cũ chưa có cột thời gian sẽ bắt đầu từ 05:00:00. Giờ khởi hành của chuyến vẫn là metadata, không phải bộ lập lịch.
- Biển số thay thế mẫu được tách khỏi biển số xe dự phòng. Không tự sửa biển số trong CSDL cũ.
- Kiểm thử Linux: 81/81 backend; 3 bộ frontend đều đạt. HTTP smoke toàn bộ chưa hoàn thành; chưa kiểm thử Windows hoặc giao diện trình duyệt thực tế.
- Chạy Windows: start_campus_bus.bat --rebuild nếu đã có binary cũ.
- PDF hướng dẫn, graphify và báo cáo lịch sử chưa tái tạo.
