#pragma once
#include "types.h"

// Hợp nhất 3 nguồn bằng chứng thành điểm tin cậy [0,1].
// Nguyên tắc: thà báo giả còn hơn bỏ sót — nhưng một nguồn đơn lẻ
// yếu không được tự leo thang tới cảnh báo.
float fuseConfidence(const Evidence& e);
