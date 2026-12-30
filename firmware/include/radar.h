#pragma once
#include "types.h"

// Giao diện trừu tượng cho module radar mmWave.
// M1: HLK-LD2410C/D (hiện diện + năng lượng tĩnh/động) qua UART.
// Nâng cấp: Seeed MR60BHA2 (nhịp thở/nhịp tim) — thêm lớp con mới,
// phần còn lại của firmware không đổi.
class IRadar {
 public:
  virtual ~IRadar() = default;
  virtual bool begin() = 0;
  virtual RadarReading poll(uint32_t nowMs) = 0;
};

// Giả lập: kịch bản trẻ ngủ phủ chăn — hiện diện, thở đều ~20 lần/phút.
class SimulatedRadar : public IRadar {
 public:
  bool begin() override { return true; }
  RadarReading poll(uint32_t nowMs) override;
  void setScenario(bool present, float bpm) { present_ = present; bpm_ = bpm; }
 private:
  bool present_ = true;
  float bpm_ = 20.0f;
};

#if defined(ARDUINO)
#include <Arduino.h>
// Đọc khung báo cáo UART của HLK-LD2410C/D (header F4 F3 F2 F1 ... footer F8 F7 F6 F5).
class Ld2410Radar : public IRadar {
 public:
  explicit Ld2410Radar(HardwareSerial& serial) : serial_(serial) {}
  bool begin() override;
  RadarReading poll(uint32_t nowMs) override;
 private:
  HardwareSerial& serial_;
  uint8_t buf_[64] = {};
  size_t len_ = 0;
  RadarReading last_{};
  uint32_t lastFrameMs_ = 0;
};
#endif
