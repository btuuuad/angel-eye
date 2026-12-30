#pragma once
#include <cstdint>

// ===== ANGEL-EYE VMAX — mọi hằng số cấu hình ở một chỗ =====
// Số liệu dưới đây là MỤC TIÊU THIẾT KẾ, chưa đo trên phần cứng thật.
// Hiệu chỉnh bằng nhật ký thí nghiệm trong experiments/ trước khi tin dùng.

#ifndef ANGEL_EYE_SIMULATION
#define ANGEL_EYE_SIMULATION 1
#endif

// ----- Chân nối (ESP32-S3 DevKitC-1) -----
constexpr int PIN_RADAR_RX = 16;      // <- TX của module radar
constexpr int PIN_RADAR_TX = 17;      // -> RX của module radar
constexpr int PIN_I2C_SDA  = 8;       // SCD40 SDA
constexpr int PIN_I2C_SCL  = 9;       // SCD40 SCL
constexpr int PIN_BATTERY_ADC = 4;    // chia áp pin LiFePO4 -> ADC
constexpr int PIN_BUZZER = 5;         // còi cảnh báo tại xe (nấc 2)
constexpr int PIN_LED_STATUS = 6;     // LED trạng thái
constexpr uint32_t RADAR_BAUD = 256000;  // HLK-LD2410C/D mặc định 256000

// ----- Ngưỡng hợp nhất bằng chứng -----
constexpr float CONFIDENCE_SUSPECT   = 0.40f;
constexpr float CONFIDENCE_CONFIRMED = 0.70f;
constexpr float W_RADAR = 0.50f;   // nhịp thở/hiện diện radar
constexpr float W_AUDIO = 0.25f;   // TinyML tiếng khóc/sủa/kêu cứu (M2)
constexpr float W_ENV   = 0.25f;   // xu hướng CO2 + nhiệt độ

// ----- Môi trường cabin -----
constexpr float TEMP_WARN_C = 30.0f;    // nấc 2: cảnh báo tại xe
constexpr float TEMP_DANGER_C = 35.0f;  // nấc 3: giải cứu chủ động
constexpr float CO2_RISE_PPM = 400.0f;  // CO2 tăng so với nền -> bằng chứng sống

// ----- Thang leo thang (không phản hồi) -----
constexpr uint32_t ESCALATE_L2_MS = 3UL * 60UL * 1000UL;
constexpr uint32_t ESCALATE_L3_MS = 8UL * 60UL * 1000UL;

// ----- Điện năng: quét theo chu kỳ, ngủ sâu -----
constexpr uint32_t SCAN_PERIOD_MS   = 45000;  // thức dậy quét mỗi 45 s khi xe đỗ
constexpr uint32_t SCAN_DURATION_MS = 5000;   // mỗi lần quét 5 s
constexpr float BATTERY_LOW_V = 3.00f;        // LiFePO4 1S: báo pin yếu
constexpr float BATTERY_CRITICAL_V = 2.80f;   // giảm chu kỳ quét, giữ log
constexpr float BATTERY_DIVIDER_RATIO = 2.0f; // chia áp 100k/100k
