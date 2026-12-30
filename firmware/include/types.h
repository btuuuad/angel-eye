#pragma once
#include <cstdint>

// Bằng chứng từ một nguồn, chuẩn hoá về [0,1] để hợp nhất.
struct Evidence {
  float radar = 0.0f;    // nhịp thở / hiện diện
  float audio = 0.0f;    // tiếng khóc, sủa, kêu cứu
  float env = 0.0f;      // xu hướng CO2 + nhiệt độ
};

struct RadarReading {
  bool present = false;
  float breathingRateBpm = 0.0f;  // 0 nếu module không đo được (LD2410)
  float distanceM = 0.0f;
  float confidence = 0.0f;        // [0,1]
};

struct EnvReading {
  float tempC = 25.0f;
  float humidityPct = 50.0f;
  float co2Ppm = 450.0f;
  bool valid = false;
};
