#include "radar.h"
#include "config.h"
#include <cmath>

RadarReading SimulatedRadar::poll(uint32_t nowMs) {
  RadarReading r;
  if (!present_) return r;
  // Dao động nhẹ quanh nhịp thở danh định, như tín hiệu thật có nhiễu.
  float wobble = 0.05f * std::sin(nowMs / 3000.0f);
  r.present = true;
  r.breathingRateBpm = bpm_;
  r.distanceM = 1.0f;
  r.confidence = 0.90f + wobble;
  if (r.confidence > 1.0f) r.confidence = 1.0f;
  return r;
}

#if defined(ARDUINO)
bool Ld2410Radar::begin() {
  serial_.begin(RADAR_BAUD, SERIAL_8N1, PIN_RADAR_RX, PIN_RADAR_TX);
  return true;
}

RadarReading Ld2410Radar::poll(uint32_t nowMs) {
  while (serial_.available() > 0) {
    uint8_t b = static_cast<uint8_t>(serial_.read());
    if (len_ < sizeof(buf_)) buf_[len_++] = b;
    // Tìm footer F8 F7 F6 F5 để chốt một khung.
    if (len_ >= 4 && buf_[len_-4]==0xF8 && buf_[len_-3]==0xF7 &&
        buf_[len_-2]==0xF6 && buf_[len_-1]==0xF5) {
      // Khung LD2410: header(4) len(2) type(1)=0x02 head(1)=0xAA
      // state(1) movingDist(2) movingEnergy(1) staticDist(2) staticEnergy(1) detectDist(2)...
      if (len_ >= 17 && buf_[0]==0xF4 && buf_[6]==0x02 && buf_[7]==0xAA) {
        uint8_t state = buf_[8];
        uint16_t staticDistCm = buf_[12] | (buf_[13] << 8);
        uint8_t staticEnergy = buf_[14];
        last_.present = (state != 0);
        last_.distanceM = staticDistCm / 100.0f;
        // Năng lượng tĩnh cao + có mục tiêu tĩnh = dấu hiệu cơ thể bất động còn thở.
        // LD2410 không xuất nhịp thở trực tiếp; MR60BHA2 sẽ điền breathingRateBpm.
        last_.confidence = last_.present ? (0.4f + 0.6f * (staticEnergy / 100.0f)) : 0.0f;
        if (last_.confidence > 1.0f) last_.confidence = 1.0f;
        lastFrameMs_ = nowMs;
      }
      len_ = 0;
    }
    if (len_ >= sizeof(buf_)) len_ = 0;  // khung hỏng, bỏ
  }
  if (nowMs - lastFrameMs_ > 2000) return RadarReading{};  // mất tín hiệu -> không bằng chứng
  return last_;
}
#endif
