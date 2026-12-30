# ANGEL-EYE VMAX — Tài liệu dự án chi tiết

**Hệ thống giám sát sự sống trong cabin xe đỗ**

| Hạng mục | Nội dung |
|---|---|
| Tác giả | Chu Anh Tú — sinh viên Công nghệ ô tô, Electric Power University (Đại học Điện lực) |
| Định hướng | Phần mềm ô tô · AUTOSAR · AI nhúng trên chip · cảm biến thông minh |
| Phiên bản tài liệu | 30/12/2026 |
| Trạng thái dự án | Giai đoạn prototype, mốc M1 chưa khởi động mua linh kiện |
| Mã nguồn và tài liệu | https://github.com/btuuuad/angel-eye |

> **Nguyên tắc trung thực của tài liệu:** mọi ngưỡng, công suất, độ chính xác và giá
> thành nêu dưới đây là **mục tiêu thiết kế hoặc ước tính**, chưa phải số đo trên
> prototype thật. Mỗi con số sẽ được thay bằng số liệu đo ở các mốc M1–M4 và ghi
> vào nhật ký thí nghiệm của repo. Dự án không tuyên bố đã giải quyết xong bài toán.

---

## 1. Tổng quan

ANGEL-EYE VMAX là hệ thống gắn thêm (aftermarket) giám sát sự sống trong cabin ô tô
khi xe đỗ, tắt máy hoặc khóa cửa. Hệ thống hợp nhất ba nguồn bằng chứng độc lập —
nhịp thở đo bằng radar mmWave 60 GHz, phân loại âm thanh bằng AI chạy tại chỗ trên
chip (TinyML), và xu hướng CO2/nhiệt độ cabin — thành một điểm tin cậy, rồi leo thang
cảnh báo theo ba nấc khi bằng chứng đủ mạnh và kéo dài. Toàn bộ sự kiện được ghi bằng
log chuỗi băm (hash-chain) không thể sửa lén.

Ba quyết định thiết kế cốt lõi:

1. **Đo sự sống trực tiếp, không suy đoán.** Thay vì nhắc theo lịch sử mở cửa ghế
   sau, hệ thống đo dấu hiệu sinh lý thật: chuyển động lồng ngực khi thở, xuyên qua
   chăn áo, kể cả khi nạn nhân ngủ im lặng.
2. **Độc lập với ắc quy xe.** Tấm pin mặt trời nhỏ nạp cho pin lưu trữ LiFePO4 riêng;
   hệ thống không rút điện ắc quy 12 V, không gây hết bình, lắp đặt không can thiệp
   hệ điện của xe.
3. **Thà báo giả còn hơn bỏ sót, nhưng leo thang có kiểm soát.** Ngưỡng phát hiện ưu
   tiên không bỏ sót; hành động mạnh chỉ xảy ra khi nhiều bằng chứng cùng xác nhận
   và các điều kiện an toàn đều thỏa.

## 2. Bài toán và các nhóm nạn nhân

Cabin xe đỗ đóng kín là môi trường nguy hiểm bị đánh giá thấp: dưới nắng, nhiệt độ
trong xe có thể leo lên 50–70 °C; khi nổ máy chạy điều hòa tại chỗ, khí CO có thể rò
vào cabin. Nạn nhân chung một đặc điểm: **không tự thoát ra hoặc không tự kêu cứu
được**. Dự án bao phủ bốn nhóm:

| Nhóm | Kịch bản điển hình | Vì sao khó phát hiện |
|---|---|---|
| Trẻ em bị bỏ quên | Thay đổi thói quen, trẻ ngủ yên ghế sau, phủ chăn | Không khóc, không cử động, camera không xuyên chăn |
| Thú cưng bị bỏ quên | Để lại trong xe khi vào cửa hàng | Nhỏ, nằm thấp, lông che chuyển động ngực |
| Người lớn ngủ/ngất trong xe đóng kín | Tài xế nghỉ trong cabin, người say ngủ gục, công nhân nghỉ trưa; sốc nhiệt hoặc ngộ độc CO khi nổ máy chạy điều hòa rồi ngủ | Ngủ chủ động nên dễ bị coi là bình thường; CO không mùi, nạn nhân không tự tỉnh |
| Người già, người bệnh | Ở lại trong xe chờ người nhà, rồi ngất hoặc ngủ thiếp | Không đủ sức bấm còi, mở cửa hay gọi điện |

Điểm chung về kỹ thuật: cả bốn nhóm đều có **nhịp thở** và đều làm **CO2 cabin tăng**
khi cabin kín. Vì vậy một lõi cảm biến duy nhất phục vụ được cả bốn nhóm; khác biệt
nằm ở logic cảnh báo (mục 6): người lớn ngủ chủ động trong xe mát thì hệ thống im
lặng, chỉ leo thang khi không phản hồi kèm nhiệt độ/CO2 bất thường.

### Tiền lệ và khoảng trống

- **Euro NCAP** chấm điểm Child Presence Detection từ 2023, ưu tiên cảm biến trực
  tiếp đo được sự sống thay vì nhắc gián tiếp.
- **Hyundai Rear Occupant Alert (ROA)** dùng cảm biến siêu âm quét ghế sau;
  **GM Rear Seat Reminder** nhắc theo lịch sử mở cửa; **Tesla Cabin Overheat
  Protection** giữ nhiệt độ cabin. Đây là tính năng theo xe mới, không có trên phần
  lớn xe đang lưu hành tại Việt Nam.
- Khoảng trống ANGEL-EYE nhắm tới: **thiết bị gắn thêm cho xe cũ, xe dịch vụ, xe đưa
  đón học sinh và đội xe**, đo nhịp thở xuyên chăn, độc lập nguồn điện, giá thành
  thấp. Dự án không tuyên bố "chưa ai làm"; giá trị nằm ở tổ hợp cảm biến, nguồn điện
  độc lập và thị trường gắn thêm.

## 3. Nguyên lý ba nguồn bằng chứng

Không một cảm biến đơn lẻ nào đủ tin cậy. Mỗi nguồn đo một dấu hiệu sống khác nhau
và che điểm mù của nguồn còn lại:

| Nguồn | Nguyên lý | Điểm mạnh | Điểm mù được nguồn khác che |
|---|---|---|---|
| Radar mmWave 60 GHz | Sóng radar phản xạ từ lồng ngực; chuyển động lên xuống vài milimét khi thở tạo dịch pha đo được, xuyên chăn áo | Bắt được nạn nhân ngủ im lặng, không cần sáng, không ghi hình nên riêng tư | Vật vô tri rung nhẹ có thể gây nhiễu; tầm đo nhịp thở ngắn (mục tiêu ~1,5 m với kit Seeed MR60BHA2) |
| AI âm thanh tại chỗ (TinyML) | Micro thu âm, mô hình học máy chạy ngay trên chip phân loại tiếng khóc, tiếng sủa, tiếng kêu cứu với ồn môi trường | Phản ứng nhanh khi nạn nhân thức và kêu; xử lý tại chỗ, không gửi bản ghi lên đám mây | Nạn nhân ngủ/ngất thì im lặng hoàn toàn |
| CO2 + nhiệt độ cabin | Cơ thể sống thở ra CO2 làm nồng độ trong cabin kín tăng dần; nhiệt độ cho biết mức nguy hiểm và tốc độ leo thang | Xác nhận chéo độc lập, chống báo giả do túi xách/thú nhồi bông; đo trực tiếp yếu tố gây hại | Chậm (cần thời gian tích lũy), phụ thuộc độ kín cabin và số người |

Ba nguồn được hợp nhất thành **điểm tin cậy 0–100%** kèm đóng góp của từng nguồn.
Quyết định cảnh báo dựa trên điểm tin cậy **và** thời gian duy trì bằng chứng, không
dựa trên một mẫu đo tức thời. Túi xách để quên phải bị loại: không nhịp thở đều,
không tiếng kêu, CO2 không tăng.

Giới hạn cần nói thẳng: radar phân biệt trẻ em với thú cưng bằng nhịp tim là không
đáng tin và dự án **không** dựa vào đó; phân loại đối tượng dựa trên tổ hợp vị trí,
biên độ chuyển động ngực, âm thanh và bối cảnh khóa xe. CO2 tăng gần tuyến tính theo
thời gian nên chỉ dùng làm bằng chứng hỗ trợ, không dùng để đếm số người.

## 4. Kiến trúc hệ thống

```mermaid
flowchart LR
    R[Radar mmWave 60 GHz<br/>nhịp thở, hiện diện] --> F[Hợp nhất bằng chứng<br/>điểm tin cậy]
    A[Micro + TinyML<br/>khóc / sủa / kêu cứu / ồn] --> F
    C[CO2 + nhiệt độ<br/>xác nhận chéo] --> F
    P[Pin mặt trời → LiFePO4<br/>nguồn độc lập] --> F
    F --> S[Máy trạng thái<br/>thang cảnh báo 3 nấc]
    S --> N1[Nấc 1: nhắc chủ xe<br/>thông báo điện thoại]
    S --> N2[Nấc 2: cảnh báo tại xe<br/>còi, đèn, thông gió]
    S --> N3[Nấc 3: giải cứu chủ động<br/>chỉ khi đủ điều kiện an toàn]
    S --> L[Log chuỗi băm<br/>không thể sửa]
```

- **Nền tảng:** ESP32-S3, firmware C/C++ với PlatformIO. Lõi xử lý tại biên: suy luận
  TinyML, hợp nhất bằng chứng và máy trạng thái chạy trên xe; điện thoại chỉ nhận
  thông báo.
- **Kích hoạt:** hệ thống vào chế độ canh khi xe đỗ/khóa (tín hiệu khóa cửa, rung
  động tắt, hoặc nút bấm trên thiết bị ở bản gắn thêm). Khi xe chạy, hệ thống ngủ sâu
  và nạp pin.
- **Kết nối:** Wi-Fi/Bluetooth tới điện thoại chủ xe cho nấc 1; bản đội xe có thể bổ
  sung module di động ở giai đoạn sau. Mất kết nối không được làm mất cảnh báo tại
  xe (nấc 2 chạy độc lập).
- **CAN bus** là hướng tích hợp cho bản OEM/tích hợp sâu (còi, đèn, kính, quạt);
  bản gắn thêm đầu tiên dùng còi/đèn riêng của thiết bị để không can thiệp xe.

## 5. Nguồn điện: pin mặt trời + LiFePO4, không dùng ắc quy xe

Đây là ràng buộc kỹ thuật số một: hệ thống phải canh đúng lúc xe tắt máy. Dùng ắc
quy xe gây hai rủi ro — hết bình khiến xe không nổ máy được, và lắp đặt phải can
thiệp hệ điện. Phương án chốt:

**Tấm pin mặt trời nhỏ (taplo hoặc nóc) → mạch nạp → pin lưu trữ LiFePO4 riêng →
radar + vi điều khiển.** Pin mặt trời là **nguồn nạp**, không thay thế pin lưu trữ:
xe đỗ hầm, bóng râm hay trời âm u thì tấm pin gần như không cho điện, hệ thống sống
bằng pin lưu trữ và phải tự báo khi pin yếu thay vì im lặng chết.

### Tính toán công suất theo chu kỳ quét (ước tính thiết kế, chờ đo ở M4)

| Trạng thái | Công suất ước tính | Ghi chú |
|---|---|---|
| Quét radar + xử lý | 1–2 W | Chỉ trong cửa sổ quét vài giây |
| Ngủ sâu giữa các chu kỳ | Vài mW | ESP32-S3 deep sleep, radar tắt |
| Trung bình theo chu kỳ quét | ~0,1–0,3 W | Quét vài giây, ngủ sâu ở giữa; chu kỳ chốt sau khi đo M1 |
| Tấm pin 5–10 W nắng tốt | Vài W thực tế sau kính lái | Thừa sức nạp bù mức trung bình trên |
| Pin lưu trữ LiFePO4 vài nghìn mAh | Canh nhiều ngày trời râm/hầm | Dung lượng chốt theo số đo M4 |

### Ba bẫy thiết kế phải xử lý

1. **Nhiệt cabin 60–70 °C:** pin lithium thường mau hỏng và nguy hiểm ở nhiệt độ
   này. Dùng LiFePO4 chịu nhiệt tốt hơn, đặt pin ở vị trí mát nhất trong cabin, có
   cảm biến nhiệt pin và ngắt nạp khi quá nóng.
2. **Kính lái hấp thụ nắng:** tấm pin sau kính mất một phần hiệu suất; tính toán
   phải dùng hệ số suy giảm và kiểm chứng bằng đo thực tế trên xe.
3. **Đỗ hầm dài ngày:** pin lưu trữ sẽ cạn. Hệ thống phải theo dõi trạng thái pin,
   cảnh báo chủ xe trước khi cạn và ghi log; không bao giờ chết im lặng.

## 6. Thang cảnh báo ba nấc

| Nấc | Điều kiện kích hoạt (mục tiêu) | Hành động |
|---|---|---|
| 1 — Nhắc chủ xe | Điểm tin cậy cao duy trì sau khi khóa xe, hoặc người lớn còn trong xe kèm nhiệt độ/CO2 bắt đầu bất thường | Thông báo điện thoại kèm mức tin cậy và nguồn bằng chứng; chủ xe xác nhận "có người chủ động ở lại" để hạ thang |
| 2 — Cảnh báo tại xe | Không phản hồi ở nấc 1 trong thời gian quy định, bằng chứng vẫn duy trì | Còi/đèn của thiết bị, thông gió nếu tích hợp được; thu hút người xung quanh |
| 3 — Giải cứu chủ động | Bằng chứng rất mạnh + nguy hiểm rõ (nhiệt độ/CO2 vượt ngưỡng) + không phản hồi + đủ điều kiện an toàn | Hành động mạnh nhất mà bản tích hợp cho phép; mọi điều kiện phải thỏa đồng thời, thiếu một là không kích hoạt |

Nguyên tắc: người ngủ bình thường trong xe mát, CO2 ổn định thì hệ thống im lặng.
Leo thang dựa trên **không phản hồi + yếu tố nguy hiểm tăng**, không chỉ dựa trên
sự hiện diện. Tự khởi động máy để chạy điều hòa bị loại khỏi thiết kế vì rủi ro ngộ
độc CO và an toàn; thông gió thụ động được ưu tiên.

## 7. Log chuỗi băm và đạo đức

Mọi sự kiện — kích hoạt canh, điểm tin cậy theo thời gian, từng nấc cảnh báo, phản
hồi của chủ xe, trạng thái pin — được ghi thành chuỗi băm: mỗi bản ghi chứa băm của
bản ghi trước, sửa một dòng là đứt chuỗi. Mục đích không phải "blockchain" mà là
bằng chứng không thể sửa lén sau sự cố, phục vụ điều tra và chống việc tắt/bỏ qua
cảnh báo rồi chối trách nhiệm. Âm thanh chỉ xử lý tại chỗ, không lưu và không gửi
bản ghi âm; radar không tạo hình ảnh. Quyền riêng tư là tính năng, không phải khẩu
hiệu.

## 8. Danh sách linh kiện (BOM) cập nhật

Giá dưới đây là giá niêm yết web kiểm tra ngày 15/12/2026, chưa gồm ship/thuế và
chưa phải giá chốt thanh toán. Tổng prototype ước tính khoảng **1,81 triệu đồng**
cho cấu hình đầy đủ; khởi động M1 có thể rẻ hơn nhiều.

| Hạng mục | Lựa chọn | Ghi chú giá/khả dụng |
|---|---|---|
| Radar nhịp thở | Seeed MR60BHA2 (60 GHz) | Nhập khoảng 24–27 USD chưa ship/thuế, chờ 2–3 tuần; tầm nhịp thở ~1,5 m |
| Radar khởi động nhanh | HLK-LD2410C/D | Lazada VN khoảng 164.900–212.900 đ; test hiện diện trước trong lúc chờ MR60BHA2 |
| Vi điều khiển | ESP32-S3 | Cùng radar LD2410 khởi động M1 khoảng 465–565 nghìn đồng |
| Cảm biến CO2/nhiệt độ | SCD40 | Để sang M2 vì giá dao động mạnh |
| Micro | Micro MEMS I2S | Cho TinyML phân loại âm thanh |
| Nguồn | Tấm pin mặt trời 5–10 W + pin LiFePO4 + mạch nạp/bảo vệ | Bổ sung theo phương án nguồn độc lập 30/12/2026; chốt dung lượng sau M4 |
| Cảnh báo tại xe | Còi, đèn LED công suất, vỏ chịu nhiệt | Bản gắn thêm không can thiệp hệ điện xe |

## 9. Kế hoạch M1–M4 và thí nghiệm đo

| Mốc | Nội dung | Thí nghiệm bắt buộc | Đầu ra |
|---|---|---|---|
| M1 — Radar | Đo nhịp thở qua chăn bằng LD2410 rồi MR60BHA2 | Người thật phủ chăn ở 0,5 / 1,0 / 1,5 m; đối chứng gối và túi xách; ghi độ trễ phát hiện và tỉ lệ bắt đúng | Bảng số đo đầu tiên, video demo, khoảng cách tin cậy |
| M2 — Fusion | Điểm tin cậy 3 nguồn, TinyML âm thanh, SCD40 | Kịch bản trẻ khóc, thú cưng, túi xách, xe trống, người lớn ngủ; đo báo giả/bỏ sót trên tập kịch bản cố định | Ma trận nhầm lẫn, ngưỡng chốt bằng số liệu |
| M3 — Cảnh báo | Thang 3 nấc, thông báo điện thoại, log chuỗi băm | Thử sửa log phải vỡ chuỗi; mất mạng vẫn cảnh báo tại xe; chủ xe xác nhận hạ thang | Demo đầu-cuối trên xe thật |
| M4 — Điện năng | Đo dòng từng trạng thái, tối ưu chu kỳ quét, pin mặt trời + LiFePO4 trên xe | Đo công suất quét/ngủ, hiệu suất tấm pin sau kính lái, số ngày canh không nắng, nhiệt độ pin trong cabin nắng | Bảng công suất thật, chốt kích thước pin và tấm pin |

## 10. Rủi ro và giới hạn

- **Chưa có prototype và số đo.** Mọi con số hiện tại là mục tiêu; rủi ro lớn nhất
  của dự án là khoảng cách giữa tài liệu và đo đạc, và M1 là cách duy nhất thu hẹp.
- **Tầm radar ngắn** với kit giá rẻ; vị trí lắp đặt (trần xe, hướng ghế sau) quyết
  định độ phủ và phải khảo sát trên nhiều loại xe.
- **Báo giả** do vật rung, thú cưng ngoài xe, người đi ngang; xử lý bằng hợp nhất
  bằng chứng và thời gian duy trì, chấp nhận đánh đổi ưu tiên không bỏ sót.
- **Nhiệt độ cabin** đe dọa pin và điện tử; vỏ, vị trí lắp và loại pin phải qua thử
  nghiệm nắng thật.
- **Phạm vi rộng** là rủi ro quản trị: Ghost-Trace chống trộm (BLE mesh, ID linh
  kiện) là giai đoạn 2, không nằm trong lõi prototype hay đồ án.
- **Thị trường:** hãng xe đã có giải pháp theo xe; dự án chỉ khả thi ở phân khúc
  gắn thêm và đội xe, cần khảo sát giá sẵn lòng trả trước khi nói chuyện sản xuất.

## 11. Thị trường gắn thêm

Khách hàng khả thi nhất không phải hãng xe mà là chủ xe cũ không có tính năng này,
xe đưa đón học sinh, xe dịch vụ và đội xe công ty nơi tài xế nghỉ trong cabin.
Điều kiện mua hàng của nhóm này rất thực tế: giá rẻ, lắp dễ không cắt dây, không
hết bình ắc quy, không báo nhầm. Bốn điều kiện đó chính là bốn tiêu chí thiết kế ở
mục 12 — và đều phải được chứng minh bằng số đo, không phải lời hứa.

## 12. Hướng đồ án tốt nghiệp ngành Công nghệ ô tô (EPU)

Dự án đủ điều kiện làm đồ án tốt nghiệp nếu thu hẹp đúng lõi:

- **Lõi đồ án:** phát hiện sự sống trong cabin xe đỗ bằng radar mmWave đo nhịp thở +
  thang cảnh báo ba nấc + nguồn điện độc lập pin mặt trời/LiFePO4.
- **Hỗ trợ:** AI âm thanh và CO2/nhiệt độ ở mức xác nhận chéo.
- **Loại khỏi đồ án:** Ghost-Trace chống trộm và mọi tính năng ngoài lõi.
- **Gắn chương trình học:** Cơ điện tử ô tô, Trang bị điện ô tô, Công nghệ chẩn
  đoán/bảo dưỡng/sửa chữa ô tô, Ứng dụng tin học trong ô tô.
- **Điều kiện bảo vệ thuyết phục:** prototype chạy thật, bảng số đo M1–M4, video
  demo, phân tích tiền lệ Euro NCAP/Hyundai/GM và giới hạn trung thực.

## 13. Tiêu chí nghiệm thu (mục tiêu thiết kế)

| Chỉ tiêu | Mục tiêu | Cách kiểm chứng |
|---|---|---|
| Thời gian xác nhận sự sống sau khóa xe | Trong vòng 2 phút | Kịch bản M2 trên xe thật |
| Bỏ sót (false negative) | Ưu tiên tối thiểu trên tập kịch bản cố định | Ma trận nhầm lẫn M2 |
| Báo động giả | < 1 lần/tháng sử dụng thường | Nhật ký sử dụng thử M3 |
| Túi xách/vật vô tri | Bị loại, không leo thang | Kịch bản đối chứng M1–M2 |
| Điện năng | Không dùng ắc quy xe; canh nhiều ngày không nắng bằng LiFePO4 | Đo công suất và thử đỗ hầm M4 |
| Pin yếu | Cảnh báo trước khi cạn, ghi log | Thử xả pin có kiểm soát M4 |
| Log | Sửa một bản ghi là đứt chuỗi, phát hiện được | Thử sửa log M3 |
| Riêng tư | Không lưu/gửi bản ghi âm, không hình ảnh | Rà soát firmware và luồng dữ liệu |

---

*Tài liệu này thay thế cách mô tả phạm vi cũ (chỉ trẻ em/thú cưng, nguồn ắc quy xe)
bằng phạm vi chốt ngày 30/12/2026: giám sát sự sống trong cabin xe đỗ cho cả trẻ em,
thú cưng, người lớn ngủ/ngất và người già/người bệnh, với nguồn điện độc lập pin mặt
trời + LiFePO4. Số liệu sẽ được cập nhật khi có kết quả đo M1–M4.*
