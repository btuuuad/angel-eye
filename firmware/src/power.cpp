#include "power.h"
#include "config.h"
#if defined(ARDUINO)
#include <Arduino.h>
#if defined(ESP32)
#include <esp_sleep.h>
#endif
#endif

bool PowerManager::begin() {
#if defined(ARDUINO)
  pinMode(PIN_BATTERY_ADC, INPUT);
#endif
  return true;
}

float PowerManager::batteryVoltage() {
#if defined(ARDUINO) && !ANGEL_EYE_SIMULATION
  int raw = analogRead(PIN_BATTERY_ADC);          // 12-bit, Vref ~3.3 V
  float vAdc = (raw / 4095.0f) * 3.3f;
  return vAdc * BATTERY_DIVIDER_RATIO;
#else
  return 3.25f;  // giả lập: LiFePO4 1S còn tốt
#endif
}

bool PowerManager::batteryLow() { return batteryVoltage() < BATTERY_LOW_V; }
bool PowerManager::batteryCritical() { return batteryVoltage() < BATTERY_CRITICAL_V; }

void PowerManager::sleepUntilNextScan(uint32_t sleepMs) {
  lastSleepMs_ = sleepMs;
#if defined(ARDUINO) && defined(ESP32) && !ANGEL_EYE_SIMULATION
  esp_sleep_enable_timer_wakeup(static_cast<uint64_t>(sleepMs) * 1000ULL);
  esp_deep_sleep_start();  // không quay lại; thức dậy chạy lại setup()
#endif
  // Giả lập: không ngủ thật để xem log liên tục trên Serial.
}
