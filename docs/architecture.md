# Kiến trúc hệ thống

## Các lớp chức năng

| Lớp | Thành phần | Vai trò |
|---|---|---|
| Cảm biến | Radar 60 GHz; mảng micro; CO2/nhiệt/ẩm; cảm biến ghế/rung | Phát hiện sự sống, phân loại âm thanh, giám sát môi trường, đánh thức |
| Xử lý biên | ESP32-S3 (prototype) | Fusion, máy trạng thái, quản lý điện năng |
| Hành động | CAN bus, còi, đèn, app điện thoại, kênh cứu hộ | Cảnh báo và giải cứu theo thang |
| Ghi log | Bộ nhớ trên xe + đồng bộ đám mây | Chuỗi băm có chữ ký số |

## Máy trạng thái

| Trạng thái | Điều kiện vào | Hành vi |
|---|---|---|
| NORMAL | Xe đang chạy | Giám sát nhẹ, học thói quen ghế sau |
| PARKED_MONITOR | Xe khóa, tắt máy | Ngủ sâu, quét chu kỳ + theo sự kiện |
| SUSPECT | Dấu hiệu sự sống chưa chắc | Tăng tần suất quét, bật thêm cảm biến |
| CONFIRMED | Điểm tin cậy vượt ngưỡng cao | Leo thang cảnh báo |
| EMERGENCY | Nhiệt độ nguy hiểm / quá thời gian chờ | Giải cứu chủ động, gọi cứu hộ |
| RESOLVED | Không còn sự sống / xác nhận hợp lệ | Ghi log, về PARKED_MONITOR |

## Điểm tin cậy (fusion)

Trọng số khởi điểm (hiệu chỉnh bằng số liệu đo): nhịp thở ổn định từ radar 0.5, tiếng khóc/sủa
0.3, xu hướng tăng CO2 0.2, ngữ cảnh ghế sau +0.1. Ngưỡng SUSPECT 0.4, CONFIRMED 0.7.
Mọi thay đổi trọng số phải kèm số liệu thí nghiệm trong `experiments/`.

## Ngân sách điện năng

- Ngủ sâu: mục tiêu < 1 mA (chỉ cảm biến đánh thức).
- Quét radar chu kỳ: vài giây mỗi 30–60 giây.
- SUSPECT/CONFIRMED: chạy liên tục, chấp nhận tiêu thụ cao vì là tình huống khẩn cấp.
- Báo cáo bắt buộc ở M4: dòng chờ trung bình đo thật và thời gian đỗ an toàn ước tính.
