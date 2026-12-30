#pragma once
#include <cstdint>

// Nguồn độc lập: tấm pin mặt trời nạp pin lưu trữ LiFePO4 riêng,
// KHÔNG dùng ắc quy xe. Quét theo chu kỳ rồi ngủ sâu để canh nhiều ngày.
class PowerManager {
 public:
  bool begin();
  float batteryVoltage();          // V, qua chia áp vào ADC (giả lập: 3.25 V)
  bool batteryLow();               // dưới ngưỡng -> báo chủ xe trước khi cạn
  bool batteryCritical();
  // Ngủ sâu tới lần quét kế tiếp. Trên ESP32 thật dùng esp_deep_sleep;
  // khi giả lập/host chỉ ghi nhận ý định ngủ.
  void sleepUntilNextScan(uint32_t sleepMs);
  uint32_t lastSleepMs() const { return lastSleepMs_; }
 private:
  uint32_t lastSleepMs_ = 0;
};
