# V3 — Đồng bộ nhật ký và chuyển động
- Nhật ký nghiệp vụ dùng ngày và giờ mô phỏng; nhật ký sự cố cũ được đánh dấu giờ thực cũ khi khôi phục. Nhật ký kết nối kỹ thuật vẫn dùng giờ thực. Nhật ký điều phối vẫn là bộ nhớ giới hạn như V2.
- Backend cập nhật theo nhịp tối đa khoảng 100 ms, tích lũy phần giây lẻ, xử lý từng giây mô phỏng. Tóm tắt bước tự động tối đa mỗi giây thực; bước thủ công vẫn có tóm tắt.
- Frontend lấy trạng thái mỗi 200 ms, nội suy 180 ms trên cùng đoạn đường; khi đổi đoạn không nội suy đường chéo. Tôn trọng tùy chọn giảm chuyển động.
- Kiểm thử Linux: backend 83/83, frontend 23/23 + 12/12 + kiểm tra giữ lựa chọn. Chưa kiểm thử trực quan trình duyệt hoặc Windows.
