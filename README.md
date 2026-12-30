# Angel Eye

![Angel Eye — animation tổng quan](assets/angel-eye-animation.svg)

**ANGEL-EYE VMAX** — hệ thống giám sát sự sống trong cabin xe đỗ: trẻ em, thú cưng bị bỏ quên, người lớn ngủ/ngất và người già, người bệnh trong xe đóng kín.

![Status](https://img.shields.io/badge/status-prototype%20M1%20firmware-orange)
![Platform](https://img.shields.io/badge/platform-ESP32--S3-blue)
![License](https://img.shields.io/badge/license-MIT-green)

**Hệ thống giám sát sự sống trong cabin xe đỗ.**

ANGEL-EYE VMAX hợp nhất ba nguồn bằng chứng độc lập — nhịp thở đo bằng radar mmWave 60 GHz
xuyên qua chăn áo, phân loại tiếng khóc/tiếng sủa/tiếng kêu cứu bằng AI chạy tại chỗ trên xe,
và xu hướng CO2/nhiệt độ cabin — để xác nhận có sự sống trong xe ngay cả khi nạn nhân đang ngủ
im lặng hoặc đã ngất, đồng thời chống báo động giả do vật vô tri. Hệ thống chạy bằng nguồn điện
độc lập — tấm pin mặt trời nhỏ nạp pin lưu trữ LiFePO4 riêng, quét theo chu kỳ, ngủ sâu — không
dùng ắc quy xe. Khi xác nhận, hệ thống leo thang từ nhắc chủ xe, cảnh báo tại xe, tới giải cứu
chủ động với điều kiện an toàn chặt chẽ, và ghi lại toàn bộ sự kiện bằng log chuỗi băm không thể sửa.

> Tác giả: **Chu Anh Tú** — sinh viên Công nghệ ô tô, Đại học Điện lực, định hướng phần mềm ô tô, AUTOSAR và AI nhúng trên chip.
> Trạng thái: giai đoạn prototype (M1). Mọi ngưỡng trong tài liệu là mục tiêu thiết kế,
> sẽ được hiệu chỉnh bằng số liệu đo thật.

## Vì sao dự án này tồn tại

Mỗi năm vẫn có trẻ em và thú cưng tử vong vì bị bỏ quên trong ô tô nóng; bên cạnh đó là người
lớn ngủ/ngất trong xe đóng kín — tài xế nghỉ trong cabin, người say ngủ gục, nạn nhân sốc nhiệt
hoặc ngộ độc CO khi nổ máy chạy điều hòa rồi ngủ — và người già, người bệnh ở lại trong xe chờ
người nhà. Điểm chung: nạn nhân không tự thoát ra hoặc không tự kêu cứu được. Từ 2023, Euro NCAP
đã chấm điểm tính năng phát hiện trẻ trong xe (Child Presence Detection), ưu tiên cảm biến trực
tiếp. Các giải pháp theo xe hiện có (Hyundai Rear Occupant Alert, GM Rear Seat Reminder, Tesla
Cabin Overheat Protection) không có trên phần lớn xe đang lưu hành tại Việt Nam. ANGEL-EYE nhắm
tới thiết bị gắn thêm cho xe cũ, xe dịch vụ, xe đưa đón học sinh và đội xe.

## Kiến trúc tổng thể

```mermaid
flowchart LR
    R[Radar mmWave 60GHz<br/>nhịp thở, hiện diện] --> F[Fusion<br/>điểm tin cậy]
    A[Micro + TinyML<br/>khóc / sủa / kêu cứu / ồn] --> F
    C[CO2 + nhiệt độ<br/>xác nhận chéo] --> F
    P[Pin mặt trời → LiFePO4<br/>nguồn độc lập, không dùng ắc quy] --> F
    F --> S[Máy trạng thái<br/>+ thang leo thang]
    S --> N[Thông báo điện thoại]
    S --> V[Còi, đèn, kính, quạt<br/>qua CAN bus]
    S --> L[Log chuỗi băm<br/>không thể sửa]
```

## Mục tiêu thiết kế

| Chỉ tiêu | Mục tiêu |
|---|---|
| Thời gian phát hiện | Xác nhận sự sống trong vòng 2 phút sau khi xe khóa |
| Bỏ sót (false negative) | Ưu tiên tối thiểu; chấp nhận báo giả thấp thay vì bỏ sót |
| Báo động giả | < 1 lần/tháng sử dụng thường |
| Điện năng khi đỗ | Nguồn độc lập pin mặt trời + LiFePO4, quét theo chu kỳ; không dùng ắc quy xe; canh nhiều ngày không nắng, báo trước khi pin cạn |
| Quyền riêng tư | Âm thanh xử lý tại chỗ, không gửi bản ghi âm lên đám mây |

## Lộ trình

- [ ] **M1 — Radar:** đo nhịp thở qua chăn ổn định, báo cáo độ trễ và khoảng cách tin cậy
- [ ] **M2 — Fusion:** điểm tin cậy 3 nguồn, phân biệt vật vô tri
- [ ] **M3 — Cảnh báo:** thang leo thang + thông báo điện thoại + log chuỗi băm
- [ ] **M4 — Điện năng:** đo công suất quét/ngủ, tối ưu chu kỳ quét, pin mặt trời + LiFePO4 trên xe thật

Chi tiết: [docs/roadmap.md](docs/roadmap.md)

## Firmware M1 (code thật)

Thư mục [`firmware/`](firmware/) chứa firmware C++ modular cho ESP32-S3
(PlatformIO): radar qua giao diện trừu tượng (giả lập + driver UART
HLK-LD2410C/D, sẵn sàng thay MR60BHA2), cảm biến môi trường SCD40 (M1 giả lập),
hợp nhất điểm tin cậy 3 nguồn, máy trạng thái thang cảnh báo 3 nấc,
quản lý nguồn pin mặt trời + LiFePO4 (quét chu kỳ, ngủ sâu, báo pin yếu)
và log chuỗi băm SHA-256.

Mặc định chạy **giả lập không cần phần cứng** (`ANGEL_EYE_SIMULATION=1`):
nạp lên ESP32-S3 hoặc xem log Serial để thấy điểm tin cậy tăng và thang
cảnh báo leo nấc theo kịch bản trẻ ngủ phủ chăn. Logic lõi đã qua test
trên host (fusion, thang cảnh báo, SHA-256 đúng vector chuẩn); chưa đo
trên phần cứng thật — chi tiết build, nối dây và giới hạn ở
[`firmware/README.md`](firmware/README.md).

## Cấu trúc thư mục

```
angel-eye/
├── assets/        # Animation và hình ảnh giới thiệu
├── docs/          # Đề xuất dự án, kiến trúc, lộ trình, BOM, kế hoạch kiểm thử, an toàn & đạo đức
├── firmware/      # Mã nguồn nhúng (PlatformIO, ESP32-S3)
├── hardware/      # Danh sách linh kiện và ghi chú phần cứng
├── experiments/   # Nhật ký thí nghiệm và số liệu đo thật
└── .github/       # Mẫu issue
```

## Tài liệu

- [Tài liệu dự án chi tiết (cập nhật 30/12/2026)](docs/du-an-chi-tiet.md)
- [Tính nguồn điện: pin lưu trữ riêng có đủ không nếu bỏ pin mặt trời khỏi lõi?](docs/tinh-nguon-dien.md) — bảng tính ước tính thiết kế (chờ đo M1/M4); dự án đang cân nhắc hạ pin mặt trời khỏi lõi, chưa chốt hướng nguồn chính
- [Đề xuất dự án đầy đủ](docs/proposal.md)
- [Kiến trúc hệ thống](docs/architecture.md)
- [Lộ trình phát triển](docs/roadmap.md)
- [Danh sách linh kiện & kinh phí](docs/bom.md)
- [Kế hoạch kiểm thử](docs/test-plan.md)
- [An toàn, đạo đức & ghi log](docs/safety-and-ethics.md)

## Giấy phép

MIT — xem [LICENSE](LICENSE).
