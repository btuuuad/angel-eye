# Firmware

Nền tảng: ESP32-S3, PlatformIO (Arduino framework giai đoạn đầu, chuyển ESP-IDF khi cần tối ưu
điện năng).

```
firmware/
├── platformio.ini      # Cấu hình board và thư viện
├── include/config.h    # Ngưỡng, trọng số fusion, chu kỳ quét — mọi hằng số ở một chỗ
└── src/main.cpp        # Máy trạng thái chính
```

Quy ước: không hard-code ngưỡng trong logic; mọi hằng số nằm trong `config.h` kèm ghi chú nguồn
số liệu (tài liệu hay thí nghiệm nào). Thay đổi ngưỡng phải kèm nhật ký thí nghiệm.
