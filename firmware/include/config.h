#pragma once

// ===== Ngưỡng phát hiện (hiệu chỉnh bằng số liệu trong experiments/) =====
constexpr float CONFIDENCE_SUSPECT   = 0.4f;  // vào SUSPECT
constexpr float CONFIDENCE_CONFIRMED = 0.7f;  // vào CONFIRMED, bắt đầu leo thang

// Trọng số fusion khởi điểm
constexpr float W_RADAR_BREATHING = 0.5f;
constexpr float W_AUDIO_CLASS     = 0.3f;
constexpr float W_CO2_TREND       = 0.2f;
constexpr float W_CONTEXT         = 0.1f;  // ghế sau từng có người trong chuyến đi

// ===== Nhiệt độ cabin (độ C) =====
constexpr float TEMP_LEVEL2 = 30.0f;  // cảnh báo tại xe
constexpr float TEMP_LEVEL3 = 35.0f;  // giải cứu chủ động

// ===== Điện năng / chu kỳ quét khi đỗ =====
constexpr unsigned long SCAN_PERIOD_MS   = 45000;  // thức dậy quét mỗi 45 giây
constexpr unsigned long SCAN_DURATION_MS = 5000;   // mỗi lần quét 5 giây

// ===== Leo thang theo thời gian không phản hồi (ms) =====
constexpr unsigned long ESCALATE_L2_MS = 3UL * 60UL * 1000UL;
constexpr unsigned long ESCALATE_L3_MS = 8UL * 60UL * 1000UL;
