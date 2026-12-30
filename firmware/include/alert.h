#pragma once
#include <cstdint>

enum class AlertState { MONITOR, SUSPECT, LEVEL1, LEVEL2, LEVEL3, RESOLVED };

// Máy trạng thái thang cảnh báo 3 nấc.
// Nấc 1: nhắc chủ xe. Nấc 2: cảnh báo tại xe. Nấc 3: giải cứu chủ động.
// Chủ xe phản hồi (ack) hoặc bằng chứng biến mất -> RESOLVED -> MONITOR.
class AlertMachine {
 public:
  AlertState update(float confidence, float cabinTempC, bool ownerAck, uint32_t nowMs);
  AlertState state() const { return state_; }
 private:
  AlertState state_ = AlertState::MONITOR;
  uint32_t confirmedSinceMs_ = 0;
};
const char* alertStateName(AlertState s);
