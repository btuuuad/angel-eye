# Lộ trình phát triển

## M1 — Radar (tuần 1–3)
- [ ] Mua kit Seeed MR60BHA2, đọc dữ liệu UART (hiện diện, nhịp thở, nhịp tim)
- [ ] Đo nhịp thở qua chăn mỏng ở các khoảng cách 0.5 / 1.0 / 1.5 m
- [ ] Ghi nhật ký thí nghiệm vào `experiments/`, báo cáo độ trễ phát hiện
- [ ] Tag release `v0.2.0`

## M2 — Fusion (tuần 4–7)
- [ ] Thêm SCD40, ghi xu hướng CO2 trong khoang kín có/không có người
- [ ] Micro INMP441 + TinyML phân loại khóc/sủa/ồn/im lặng
- [ ] Điểm tin cậy 3 nguồn, chế độ giám sát im lặng
- [ ] Kiểm thử phân biệt vật vô tri (gối, túi đồ, rèm rung)

## M3 — Cảnh báo (tuần 8–11)
- [ ] Máy trạng thái đầy đủ + thang leo thang 3 mức
- [ ] Thông báo điện thoại (kênh thử nghiệm)
- [ ] Log chuỗi băm SHA-256 + chữ ký số

## M4 — Điện năng (tuần 12–14)
- [ ] Đo dòng chờ ở từng trạng thái
- [ ] Tối ưu duty cycle, báo cáo thời gian đỗ an toàn

## Tổng kết (tuần 15–16)
- [ ] Báo cáo số liệu, video demo
- [ ] Đăng ký NCKH sinh viên / cuộc thi khởi nghiệp

## Giai đoạn 2 (sau MVP)
- [ ] Ghost-Trace: beacon BLE chuyển tiếp, định danh linh kiện
- [ ] Đánh giá nền tảng radar mở (TI/Infineon) cho dữ liệu thô, nhiều ghế
