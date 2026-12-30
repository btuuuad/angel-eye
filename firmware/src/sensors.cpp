#include "sensors.h"
#include "config.h"

EnvReading SimulatedEnvSensor::poll(uint32_t nowMs) {
  EnvReading r;
  float minutes = nowMs / 60000.0f;
  r.tempC = 28.0f + minutes * 0.8f;              // cabin nóng dần khi đỗ nắng
  if (r.tempC > 45.0f) r.tempC = 45.0f;
  r.humidityPct = 55.0f;
  r.co2Ppm = co2Base_ + minutes * 60.0f;         // hơi thở tích CO2 trong xe kín
  if (r.co2Ppm > 2500.0f) r.co2Ppm = 2500.0f;
  r.valid = true;
  return r;
}

float envEvidence(const EnvReading& now, float co2BaselinePpm) {
  if (!now.valid) return 0.0f;
  float co2Score = (now.co2Ppm - co2BaselinePpm) / CO2_RISE_PPM;
  if (co2Score < 0.0f) co2Score = 0.0f;
  if (co2Score > 1.0f) co2Score = 1.0f;
  float tempScore = (now.tempC - 26.0f) / (TEMP_DANGER_C - 26.0f);
  if (tempScore < 0.0f) tempScore = 0.0f;
  if (tempScore > 1.0f) tempScore = 1.0f;
  return 0.7f * co2Score + 0.3f * tempScore;
}
