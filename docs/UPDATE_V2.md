# Bản nâng cấp demo
- Mặc định tạm dừng, tốc độ x60 khi bật; chọn x1/x10/x30/x60/x120. Nút +5s giữ nguyên.
- Khởi hành tự động theo HH:MM của ngày mô phỏng đầu tiên, bắt đầu 05:00. Giờ đã qua được xử lý ở bước tiếp theo. Chuỗi ngày tháng cũ chỉ lấy HH:MM. Nút khởi hành thủ công vẫn cho phép chạy sớm.
- Đăng ký thủ công yêu cầu điểm đến khác điểm đón. Dữ liệu mẫu vẫn sinh điểm đến ngẫu nhiên. Phân công lọc tuyến, ưu tiên còn ghế hiện tại, ETA, rồi số ghế; không dự báo chính xác ghế ở tương lai. Giữ điểm đến khi phân công lại.
- Ghế trống tính theo sức chứa và hành khách; CSV giữ cột cũ để tương thích, không dùng để tạo khách ảo.
- Kiểm thử Linux: 82 backend, 23 layout, 12 navigation, 1 select. Các test TC02, TC19, TC25, TC73 cập nhật theo nghiệp vụ mới; TC73 cũ dùng ghế ảo nên thay bằng kiểm tra không tạo khách ảo. HTTP smoke: khởi động tạm dừng, thêm chuyến 05:01, x60, khởi hành, bất biến ghế. Chưa kiểm thử Windows hoặc trình duyệt trực tiếp.
- Tốc độ là thiết lập phiên server, không lưu SQLite. PDF/Graphify chưa cập nhật. Các cải tiến khác ngoài phạm vi yêu cầu chưa thực hiện.
