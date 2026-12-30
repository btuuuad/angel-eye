#include "alert.h"
#include "config.h"

const char* alertStateName(AlertState s) {
  switch (s) {
    case AlertState::MONITOR: return "MONITOR";
    case AlertState::SUSPECT: return "SUSPECT";
    case AlertState::LEVEL1: return "LEVEL1_NHAC_CHU_XE";
    case AlertState::LEVEL2: return "LEVEL2_CANH_BAO_TAI_XE";
    case AlertState::LEVEL3: return "LEVEL3_GIAI_CUU";
    case AlertState::RESOLVED: return "RESOLVED";
  }
  return "?";
}

AlertState AlertMachine::update(float confidence, float cabinTempC, bool ownerAck, uint32_t nowMs) {
  if (ownerAck && state_ != AlertState::MONITOR) {
    state_ = AlertState::RESOLVED;
    return state_;
  }
  switch (state_) {
    case AlertState::MONITOR:
      if (confidence >= CONFIDENCE_SUSPECT) state_ = AlertState::SUSPECT;
      break;
    case AlertState::SUSPECT:
      if (confidence >= CONFIDENCE_CONFIRMED) {
        state_ = AlertState::LEVEL1;
        confirmedSinceMs_ = nowMs;
      } else if (confidence < CONFIDENCE_SUSPECT / 2.0f) {
        state_ = AlertState::MONITOR;
      }
      break;
    case AlertState::LEVEL1:
      if (cabinTempC >= TEMP_WARN_C || nowMs - confirmedSinceMs_ >= ESCALATE_L2_MS)
        state_ = AlertState::LEVEL2;
      break;
    case AlertState::LEVEL2:
      if (cabinTempC >= TEMP_DANGER_C || nowMs - confirmedSinceMs_ >= ESCALATE_L3_MS)
        state_ = AlertState::LEVEL3;
      break;
    case AlertState::LEVEL3:
      break;  // chỉ thoát khi chủ xe/cứu hộ xác nhận (ack)
    case AlertState::RESOLVED:
      state_ = AlertState::MONITOR;
      break;
  }
  return state_;
}
