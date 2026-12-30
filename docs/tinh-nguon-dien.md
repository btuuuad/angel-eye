# Tính nguồn điện ANGEL-EYE: pin lưu trữ riêng có đủ không nếu bỏ pin mặt trời khỏi lõi?

> **Trạng thái:** tài liệu tính toán phục vụ cân nhắc thiết kế (30/12/2026).
> Dự án đang cân nhắc hạ pin mặt trời khỏi lõi hệ thống, nhưng **chưa chốt**
> giữa hai hướng: (1) pin LiFePO4 riêng sạc khi xe chạy, pin mặt trời là
> phụ kiện tùy chọn; hoặc (2) bỏ hẳn pin mặt trời, pin lưu trữ riêng sạc
> qua USB-C. Cho tới khi chốt, tài liệu dự án chi tiết, README và firmware
> vẫn mô tả phương án hiện tại (pin mặt trời nạp pin LiFePO4 riêng).
>
> **Nguyên tắc trung thực:** mọi con số dưới đây là **ước tính thiết kế**,
> tính từ các giả định trong bản dự án chi tiết 30/12/2026, **chưa phải số
> đo** trên prototype. Số đo thật sẽ được ghi ở mốc M1 (đo công suất quét)
> và M4 (đo điện năng trên xe thật) rồi thay vào bảng này.

## Giả định tính toán

- Khi quét: hệ thống ăn khoảng 1–2 W trong vài giây.
- Khi ngủ sâu giữa các lần quét: vài mW.
- Trung bình theo chu kỳ quét: khoảng 0,1–0,3 W.

Ví dụ chu kỳ quét 5 giây ở 1,5 W mỗi 60 giây, còn lại ngủ sâu: trung bình
khoảng 0,13 W, tức khoảng 3,1 Wh/ngày.

## Hệ thống ăn bao nhiêu điện mỗi ngày?

- Trung bình 0,1 W → 2,4 Wh/ngày
- Trung bình 0,2 W → 4,8 Wh/ngày
- Trung bình 0,3 W → 7,2 Wh/ngày

## Pin LiFePO4 riêng canh được bao lâu không sạc?

Tính pin 12,8 V, dùng 80% dung lượng để bảo vệ pin:

| Pin LiFePO4 | Điện dùng được | Ở 0,1 W | Ở 0,2 W | Ở 0,3 W |
|---|---:|---:|---:|---:|
| 3 Ah | ~30,7 Wh | ~12,8 ngày | ~6,4 ngày | ~4,3 ngày |
| 6 Ah | ~61,4 Wh | ~25,6 ngày | ~12,8 ngày | ~8,5 ngày |
| 10 Ah | ~102,4 Wh | ~42,7 ngày | ~21,3 ngày | ~14,2 ngày |

## Sạc lại khi xe chạy

Chỉ cần nạp lại khoảng 2,4–7,2 Wh cho mỗi ngày canh. Một chuyến xe chạy
khoảng 30–60 phút sạc qua cổng 12 V/USB-C là bù được nhiều ngày canh, tùy
công suất mạch nạp thực tế. Xe dùng hằng ngày gần như không bao giờ cạn
pin riêng; xe đỗ hầm dài ngày vẫn canh được theo bảng trên.

## Vì sao cân nhắc hạ pin mặt trời khỏi lõi?

Pin mặt trời có điểm yếu thực tế: xe đỗ hầm, đỗ dưới bóng cây hoặc trời âm
u thì gần như không nạp được; tấm pin sau kính lái bị kính hấp thụ một
phần nắng; cabin đỗ nóng 60–70 °C hại cả tấm pin lẫn pin lưu trữ; và thêm
tấm pin là thêm chi phí, dây dợ, công lắp đặt cho thiết bị gắn thêm. Trong
khi đó, bảng tính trên cho thấy pin lưu trữ riêng đủ sức canh nhiều ngày
chỉ với sạc bù lúc xe chạy.

## Hai hướng đang cân nhắc (chưa chốt)

1. **Pin LiFePO4 riêng sạc khi xe chạy** qua 12 V/USB-C là nguồn chính;
   xe tắt máy thì canh bằng pin riêng, không đụng ắc quy lúc đỗ. Pin mặt
   trời hạ thành phụ kiện tùy chọn cho xe đỗ ngoài trời dài ngày.
2. **Bỏ hẳn pin mặt trời**, chỉ dùng pin lưu trữ riêng sạc USB-C để giảm
   chi phí, dây dợ và các điểm yếu đỗ hầm/bóng cây/kính lái/cabin nóng.

Khi chốt một trong hai hướng, dự án sẽ cập nhật đồng bộ: tài liệu dự án
chi tiết, README repo, profile GitHub và phần quản lý nguồn trong firmware.
