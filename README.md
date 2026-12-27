# Angel Eye

![Angel Eye — animation tổng quan](assets/angel-eye-animation.svg)

**ANGEL-EYE VMAX** — hệ thống phát hiện và bảo vệ trẻ em, thú cưng bị bỏ quên trong ô tô.

![Status](https://img.shields.io/badge/status-prototype%20planning-orange)
![Platform](https://img.shields.io/badge/platform-ESP32--S3-blue)
![License](https://img.shields.io/badge/license-MIT-green)

**Hệ thống phát hiện và bảo vệ trẻ em, thú cưng bị bỏ quên trong ô tô đỗ.**

ANGEL-EYE VMAX hợp nhất ba nguồn bằng chứng độc lập — nhịp thở đo bằng radar mmWave 60 GHz
xuyên qua chăn áo, phân loại tiếng khóc/tiếng sủa bằng AI chạy tại chỗ trên xe, và xu hướng
CO2/nhiệt độ cabin — để xác nhận có sinh vật sống trong xe ngay cả khi nạn nhân đang ngủ im
lặng, đồng thời chống báo động giả do vật vô tri. Khi xác nhận, hệ thống leo thang từ nhắc chủ
xe, cảnh báo tại xe, tới giải cứu chủ động với điều kiện an toàn chặt chẽ, và ghi lại toàn bộ
sự kiện bằng log chuỗi băm không thể sửa.

> Tác giả: **Chu Anh Tú** — sinh viên Công nghệ ô tô, Đại học Điện lực, định hướng phần mềm ô tô, AUTOSAR và AI nhúng trên chip.
> Trạng thái: giai đoạn prototype (M1). Mọi ngưỡng trong tài liệu là mục tiêu thiết kế,
> sẽ được hiệu chỉnh bằng số liệu đo thật.

## Vì sao dự án này tồn tại

Mỗi năm vẫn có trẻ em và thú cưng tử vong vì bị bỏ quên trong ô tô nóng. Nguyên nhân phổ biến
nhất là thay đổi thói quen khiến người lái quên mất đứa trẻ đang ngủ yên ở ghế sau. Từ 2023,
Euro NCAP đã chấm điểm tính năng phát hiện trẻ trong xe (Child Presence Detection), ưu tiên
cảm biến trực tiếp. Các giải pháp hiện có (siêu âm quét ghế, nhắc theo lịch sử mở cửa, giữ
nhiệt độ cabin) đều có khoảng trống với trường hợp trẻ ngủ yên phủ chăn.

## Kiến trúc tổng thể

```mermaid
flowchart LR
    R[Radar mmWave 60GHz<br/>nhịp thở, hiện diện] --> F[Fusion<br/>điểm tin cậy]
    A[Micro + TinyML<br/>khóc / sủa / ồn] --> F
    C[CO2 + nhiệt độ<br/>xác nhận chéo] --> F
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
| Điện năng khi đỗ | Dòng chờ vài mA đến vài chục mA, không cạn ắc quy 12 V trong nhiều ngày |
| Quyền riêng tư | Âm thanh xử lý tại chỗ, không gửi bản ghi âm lên đám mây |

## Lộ trình

- [ ] **M1 — Radar:** đo nhịp thở qua chăn ổn định, báo cáo độ trễ và khoảng cách tin cậy
- [ ] **M2 — Fusion:** điểm tin cậy 3 nguồn, phân biệt vật vô tri
- [ ] **M3 — Cảnh báo:** thang leo thang + thông báo điện thoại + log chuỗi băm
- [ ] **M4 — Điện năng:** đo dòng chờ, tối ưu duty cycle

Chi tiết: [docs/roadmap.md](docs/roadmap.md)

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

- [Đề xuất dự án đầy đủ](docs/proposal.md)
- [Kiến trúc hệ thống](docs/architecture.md)
- [Lộ trình phát triển](docs/roadmap.md)
- [Danh sách linh kiện & kinh phí](docs/bom.md)
- [Kế hoạch kiểm thử](docs/test-plan.md)
- [An toàn, đạo đức & ghi log](docs/safety-and-ethics.md)

## Giấy phép

MIT — xem [LICENSE](LICENSE).
