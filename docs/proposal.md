# ANGEL-EYE VMAX — Đề xuất dự án

**Hệ thống phát hiện và bảo vệ trẻ em, thú cưng bị bỏ quên trong ô tô**
Tác giả: Chu Anh Tú — Automotive Software, Đại học Điện lực. Phiên bản 3.0 (bản chuẩn), 12/2026.

## 1. Bài toán

Mỗi năm vẫn có trẻ em và thú cưng tử vong vì bị bỏ quên trong ô tô đỗ dưới nắng, chủ yếu do thay
đổi thói quen khiến người lái quên mất đứa trẻ đang ngủ yên ở ghế sau. Cabin đóng kín nóng lên rất
nhanh (ngoài trời ~25 °C, trong xe có thể ~40 °C sau 30 phút, gần 50 °C sau 1 giờ); trẻ em hấp thụ
nhiệt nhanh hơn người lớn nhiều lần nên sốc nhiệt diễn tiến sớm. Hệ thống an toàn phải phát hiện
được nạn nhân im lặng, không cử động rõ, và tự leo thang khi chủ xe không phản hồi.

## 2. Khoảng trống của giải pháp hiện có

| Giải pháp | Nguyên lý | Hạn chế |
|---|---|---|
| Hyundai Rear Occupant Alert | Siêu âm quét ghế sau | Yếu với trẻ ngủ yên, phủ chăn |
| GM Rear Seat Reminder | Nhắc theo lịch sử mở cửa | Không cảm biến trực tiếp |
| Tesla Cabin Overheat Protection | Giữ nhiệt độ cabin | Không phát hiện trẻ bị bỏ quên |
| **ANGEL-EYE VMAX** | Fusion radar + AI âm thanh + CO2/nhiệt | Chưa có dữ liệu thực nghiệm (giai đoạn prototype) |

Euro NCAP chấm điểm Child Presence Detection từ 2023, ưu tiên cảm biến trực tiếp.

## 3. Nguyên lý phát hiện (fusion)

- **Radar mmWave 60 GHz:** sóng xuyên chăn áo, FFT trích nhịp thở (sơ sinh 30–60, trẻ 1–5 tuổi
  20–30, người lớn 12–20 lần/phút). Không dùng ngưỡng nhịp tim cứng để phân biệt trẻ/thú cưng vì
  nhịp tim sơ sinh 100–160 chồng lấp thú cưng và biên độ rung do tim rất nhỏ.
- **AI âm thanh tại biên:** spectrogram + TinyML phân loại khóc/sủa/ồn/im lặng; không gửi bản ghi
  âm lên đám mây.
- **CO2/nhiệt độ:** dùng tốc độ thay đổi CO2 để xác nhận chéo và chống báo giả (rèm rung, đồ vật
  xê dịch); nhiệt độ cabin kích hoạt thang giải cứu.
- **Điểm tin cậy:** hợp nhất có trọng số; vượt ngưỡng thấp → tăng giám sát, vượt ngưỡng cao →
  leo thang cảnh báo. Trẻ ngủ im lặng → chế độ giám sát im lặng ở mức đầu.

## 4. Thang leo thang và điều kiện an toàn

1. **Nhắc chủ xe:** thông báo + rung điện thoại.
2. **Cảnh báo tại xe:** còi/đèn, hạ kính một phần nếu an ninh/thời tiết cho phép, gọi danh bạ khẩn cấp.
3. **Giải cứu chủ động:** quạt thông gió tối đa, mở khóa, gửi vị trí cho cứu hộ. Chỉ nổ máy điều hòa
   khi xác nhận xe ngoài trời (tránh ngộ độc CO trong gara kín).

Bỏ qua cảnh báo phải xác thực sinh trắc học và không tắt hệ thống vĩnh viễn nếu nguy hiểm còn tồn tại.

## 5. Đạo đức và ghi log

- Ghi đè đạo đức: nhiệt độ nguy hiểm + sự sống đã xác nhận → ưu tiên tính mạng hơn tài sản.
- Log chuỗi băm SHA-256 + chữ ký số + dấu thời gian: không thể âm thầm sửa, không cần blockchain.
- Camera chỉ ghi khi khẩn cấp, mã hóa đầu cuối; âm thanh không rời khỏi xe dạng bản ghi.

## 6. Ràng buộc điện năng

Hệ thống chạy khi xe tắt máy nên phải ngủ sâu, quét radar theo chu kỳ ngắn, chỉ tăng giám sát khi
có dấu hiệu nghi ngờ. Mục tiêu dòng chờ vài mA đến vài chục mA, đỗ nhiều ngày không cạn ắc quy 12 V.

## 7. Prototype và kinh phí

ESP32-S3 + kit radar Seeed MR60BHA2 + SCD40 + micro INMP441 + mô hình khoang kín.
Kinh phí linh kiện khoảng **1,81 triệu đồng** (giá tham khảo 12/2026, chi tiết ở `bom.md`).
Lộ trình M1–M4 trong 16 tuần: xem `roadmap.md`. Kiểm thử: xem `test-plan.md`.

## 8. Hướng mở rộng giai đoạn 2

Ghost-Trace (beacon BLE chuyển tiếp chống trộm, định danh linh kiện bằng secure element) tách khỏi
sản phẩm cốt lõi, chỉ làm sau khi phần bảo vệ trẻ em hoàn thiện.

## Tài liệu tham khảo

Euro NCAP Child Presence Detection (2023); Seeed Studio MR60BHA2 wiki; Sensirion SCD40 datasheet;
OSHA giới hạn phơi nhiễm CO2; tài liệu Hyundai/GM/Tesla; ISO 26262 (mức khái niệm).
