// ANGEL-EYE VMAX — firmware M1 (bản thử)
// Hệ thống giám sát sự sống trong cabin xe đỗ:
// radar mmWave (nhịp thở xuyên chăn) + AI âm thanh (M2) + CO2/nhiệt độ,
// hợp nhất điểm tin cậy, thang cảnh báo 3 nấc, log chuỗi băm,
// nguồn pin mặt trời + LiFePO4 độc lập, không dùng ắc quy xe.
//
// Mặc định ANGEL_EYE_SIMULATION=1: chạy giả lập, không cần phần cứng,
// in log ra Serial để kiểm chứng logic. Đặt =0 khi nối radar thật.
#include <Arduino.h>
#include "config.h"
#include "types.h"
#include "radar.h"
#include "sensors.h"
#include "fusion.h"
#include "alert.h"
#include "power.h"
#include "event_log.h"

#if ANGEL_EYE_SIMULATION
static SimulatedRadar radar;
#else
static Ld2410Radar radar(Serial1);
#endif
static SimulatedEnvSensor envSensor;  // M2: thay bằng SCD40 thật
static AlertMachine alertMachine;
static PowerManager power;
static EventLog eventLog;
static AlertState lastState = AlertState::MONITOR;
static float co2Baseline = 450.0f;

void setup() {
  Serial.begin(115200);
  pinMode(PIN_BUZZER, OUTPUT);
  pinMode(PIN_LED_STATUS, OUTPUT);
  radar.begin();
  envSensor.begin();
  power.begin();
  eventLog.append(millis(), "BOOT");
  Serial.printf("ANGEL-EYE VMAX boot | simulation=%d | pin=%.2fV\n",
                ANGEL_EYE_SIMULATION, power.batteryVoltage());
}

void loop() {
  uint32_t now = millis();
  RadarReading rr = radar.poll(now);
  EnvReading er = envSensor.poll(now);

  Evidence ev;
  ev.radar = rr.confidence;
  ev.audio = 0.0f;  // M2: TinyML phân loại khóc/sủa/kêu cứu
  ev.env = envEvidence(er, co2Baseline);
  float confidence = fuseConfidence(ev);

  bool ownerAck = false;  // M3: nút bấm/app điện thoại xác nhận
  AlertState st = alertMachine.update(confidence, er.tempC, ownerAck, now);
  if (st != lastState) {
    char buf[96];
    snprintf(buf, sizeof(buf), "STATE %s->%s conf=%.2f temp=%.1f",
             alertStateName(lastState), alertStateName(st), confidence, er.tempC);
    std::string hash = eventLog.append(now, buf);
    Serial.printf("[%lu ms] %s | log#%lu %.12s...\n", now, buf,
                  (unsigned long)eventLog.count(), hash.c_str());
    lastState = st;
  }

  digitalWrite(PIN_LED_STATUS, st == AlertState::MONITOR ? LOW : HIGH);
  digitalWrite(PIN_BUZZER, st >= AlertState::LEVEL2 && st != AlertState::RESOLVED ? HIGH : LOW);
  if (power.batteryLow()) Serial.println("[power] Pin LiFePO4 yếu — báo chủ xe nạp/kiểm tra tấm pin mặt trời");

  Serial.printf("radar=%.2f env=%.2f conf=%.2f temp=%.1fC co2=%.0fppm state=%s\n",
                ev.radar, ev.env, confidence, er.tempC, er.co2Ppm, alertStateName(st));

#if ANGEL_EYE_SIMULATION
  delay(1000);  // giả lập: in mỗi giây cho dễ xem leo thang
#else
  // Xe đỗ: quét xong ngủ sâu tới chu kỳ kế tiếp để tiết kiệm điện.
  if (st == AlertState::MONITOR) power.sleepUntilNextScan(SCAN_PERIOD_MS - SCAN_DURATION_MS);
  else delay(1000);  // đang nghi ngờ/cảnh báo: thức liên tục
#endif
}
