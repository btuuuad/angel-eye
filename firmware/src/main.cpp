// ANGEL-EYE VMAX — firmware khung (M1)
// Máy trạng thái: NORMAL -> PARKED_MONITOR -> SUSPECT -> CONFIRMED -> EMERGENCY -> RESOLVED
// TODO(M1): đọc radar MR60BHA2 qua UART (hiện diện, nhịp thở, nhịp tim)
// TODO(M2): SCD40 (CO2/nhiệt/ẩm) + TinyML âm thanh + điểm tin cậy
// TODO(M3): thang leo thang, thông báo điện thoại, log chuỗi băm
// TODO(M4): ngủ sâu + duty cycle, đo dòng chờ

#include <Arduino.h>
#include "config.h"

enum class State { NORMAL, PARKED_MONITOR, SUSPECT, CONFIRMED, EMERGENCY, RESOLVED };

static State state = State::PARKED_MONITOR;
static float confidence = 0.0f;      // điểm tin cậy fusion, 0..1
static float cabinTempC = 25.0f;     // TODO(M2): đọc từ SCD40

static void setState(State next) {
  if (next == state) return;
  Serial.printf("[state] %d -> %d\n", (int)state, (int)next);
  state = next;
  // TODO(M3): ghi log chuỗi băm cho mọi chuyển trạng thái
}

void setup() {
  Serial.begin(115200);
  Serial.println("ANGEL-EYE VMAX boot");
  // TODO(M1): khởi tạo UART radar; TODO(M2): I2C SCD40, I2S micro
}

void loop() {
  // TODO(M1): cập nhật confidence từ radar; TODO(M2): cộng trọng số audio + CO2
  switch (state) {
    case State::PARKED_MONITOR:
      if (confidence >= CONFIDENCE_SUSPECT) setState(State::SUSPECT);
      break;
    case State::SUSPECT:
      if (confidence >= CONFIDENCE_CONFIRMED) setState(State::CONFIRMED);
      else if (confidence < CONFIDENCE_SUSPECT / 2) setState(State::PARKED_MONITOR);
      break;
    case State::CONFIRMED:
      // TODO(M3): leo thang mức 1 -> 2 -> 3 theo thời gian và nhiệt độ
      if (cabinTempC >= TEMP_LEVEL3) setState(State::EMERGENCY);
      break;
    case State::EMERGENCY:
      // TODO(M3): thông gió, mở khóa có điều kiện, gọi cứu hộ
      break;
    default:
      break;
  }
  delay(100);
}
