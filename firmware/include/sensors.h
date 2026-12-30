#pragma once
#include "types.h"

// Cảm biến môi trường cabin: SCD40 (CO2 + nhiệt độ + độ ẩm) qua I2C.
// M1 dùng bản giả lập; M2 thay bằng driver SCD40 thật sau cùng giao diện này.
class IEnvSensor {
 public:
  virtual ~IEnvSensor() = default;
  virtual bool begin() = 0;
  virtual EnvReading poll(uint32_t nowMs) = 0;
};

class SimulatedEnvSensor : public IEnvSensor {
 public:
  bool begin() override { return true; }
  EnvReading poll(uint32_t nowMs) override;
 private:
  float co2Base_ = 450.0f;
};

// Chuyển số đo môi trường thành bằng chứng [0,1]:
// CO2 tăng dần trong cabin kín + nhiệt độ leo = có cơ thể sống + nguy hiểm tăng.
float envEvidence(const EnvReading& now, float co2BaselinePpm);
