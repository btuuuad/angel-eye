# Firmware ANGEL-EYE VMAX (M1 — bản thử)

Nền tảng: **ESP32-S3, PlatformIO, Arduino framework, C++**.
Mặc định chạy **chế độ giả lập** (`ANGEL_EYE_SIMULATION=1`): không cần radar,
firmware tự sinh kịch bản "trẻ ngủ phủ chăn, cabin nóng dần, CO2 tăng dần"
và in quá trình hợp nhất bằng chứng + leo thang cảnh báo ra Serial.

> ⚠️ **Giới hạn trung thực:** code này chưa chạy trên phần cứng thật.
> Mọi ngưỡng là mục tiêu thiết kế. Trước khi tin dùng phải đo thật ở M1
> (người thật dưới chăn / túi xách / xe trống, ở 0,5 / 1,0 / 1,5 m)
> và ghi vào `experiments/`.

## Cấu trúc modular

```
firmware/
├── platformio.ini        # board ESP32-S3, cờ giả lập
├── include/
│   ├── config.h          # MỌI hằng số: chân nối, ngưỡng, chu kỳ quét, pin
│   ├── types.h           # Evidence, RadarReading, EnvReading
│   ├── radar.h           # giao diện IRadar + giả lập + driver HLK-LD2410 UART
│   ├── sensors.h         # SCD40 (CO2/nhiệt/ẩm) — M1 giả lập, M2 driver thật
│   ├── fusion.h          # hợp nhất 3 nguồn -> điểm tin cậy
│   ├── alert.h           # máy trạng thái thang cảnh báo 3 nấc
│   ├── power.h           # pin mặt trời + LiFePO4, quét chu kỳ, ngủ sâu
│   └── event_log.h       # log chuỗi băm SHA-256
└── src/                  # cài đặt từng module + main.cpp ghép nối
```

Nguyên tắc: module nào cũng thay được sau giao diện trừu tượng.
Đổi radar LD2410 -> MR60BHA2 (đo nhịp thở/nhịp tim trực tiếp) chỉ thêm
một lớp con của `IRadar`; đổi cảm biến giả lập -> SCD40 thật cũng vậy.

## Build & chạy giả lập

```bash
cd firmware
pio run                 # biên dịch
pio run -t upload       # nạp ESP32-S3
pio device monitor      # xem log: conf tăng dần, MONITOR -> SUSPECT -> LEVEL1 -> ...
```

Không có board vẫn kiểm chứng được logic: các module `fusion`, `alert`,
`event_log`, `sensors`, `radar` (giả lập) biên dịch và chạy test trên host
bằng g++ (xem mục Kiểm chứng trong tài liệu dự án).

## Chạy phần cứng thật

1. Trong `platformio.ini` đổi `-DANGEL_EYE_SIMULATION=0`.
2. Nối dây theo `include/config.h`:

   | Module | ESP32-S3 |
   |---|---|
   | Radar HLK-LD2410C/D TX / RX | GPIO16 (RX) / GPIO17 (TX), 256000 baud, nguồn 5V |
   | SCD40 SDA / SCL (M2) | GPIO8 / GPIO9, 3.3V |
   | Chia áp pin LiFePO4 (100k/100k) | GPIO4 (ADC) |
   | Còi cảnh báo nấc 2 | GPIO5 |
   | LED trạng thái | GPIO6 |

3. Nguồn: tấm pin mặt trời nhỏ -> mạch nạp -> pin LiFePO4 riêng -> ESP32-S3.
   **Không nối vào ắc quy xe.** Khi xe đỗ và không có bằng chứng sống,
   firmware ngủ sâu giữa các lần quét (mặc định quét 5 s mỗi 45 s);
   khi nghi ngờ/cảnh báo thì thức liên tục. Pin yếu dưới 3,00 V sẽ báo
   trước khi cạn thay vì im lặng chết.

## Luồng xử lý mỗi chu kỳ

```
radar.poll() ─┐
env.poll() ───┼─> Evidence ─> fuseConfidence() ─> AlertMachine ─> nấc 1/2/3
audio (M2) ───┘                                        │
                                              EventLog (hash-chain)
```

- Điểm tin cậy ≥ 0,40: `SUSPECT`; ≥ 0,70: nấc 1 nhắc chủ xe.
- Cabin ≥ 30 °C hoặc 3 phút không phản hồi: nấc 2 cảnh báo tại xe.
- Cabin ≥ 35 °C hoặc 8 phút không phản hồi: nấc 3 giải cứu chủ động.
- Chủ xe xác nhận (ack) hoặc bằng chứng biến mất: `RESOLVED` -> `MONITOR`.
- Mọi chuyển trạng thái ghi vào log chuỗi băm SHA-256.

## Việc còn lại theo mốc

- **M1:** đo radar thật, hiệu chỉnh `W_RADAR` và ngưỡng bằng số liệu.
- **M2:** driver SCD40 thật + TinyML âm thanh điền `ev.audio`.
- **M3:** thông báo điện thoại, ack từ app, lưu log vào flash/SD.
- **M4:** đo dòng quét/ngủ thật, tối ưu chu kỳ, thử pin mặt trời trên xe.
