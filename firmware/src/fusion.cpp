#include "fusion.h"
#include "config.h"

float fuseConfidence(const Evidence& e) {
  float c = W_RADAR * e.radar + W_AUDIO * e.audio + W_ENV * e.env;
  // Đồng thuận: từ 2 nguồn mạnh trở lên thì cộng điểm tin cậy.
  int strong = (e.radar > 0.6f) + (e.audio > 0.6f) + (e.env > 0.6f);
  if (strong >= 2) c += 0.10f;
  if (c > 1.0f) c = 1.0f;
  if (c < 0.0f) c = 0.0f;
  return c;
}
