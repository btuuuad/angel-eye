#pragma once
#include <cstdint>
#include <string>

// Log chuỗi băm (hash-chain): mỗi sự kiện chứa SHA-256 của sự kiện trước.
// Sửa/xoá một dòng là đứt chuỗi — bằng chứng không thể chối sau sự cố.
class EventLog {
 public:
  // Ghi sự kiện, trả về hash hex của bản ghi mới.
  std::string append(uint32_t nowMs, const std::string& event);
  const std::string& headHash() const { return prevHash_; }
  uint32_t count() const { return count_; }
  static std::string sha256Hex(const std::string& input);
 private:
  std::string prevHash_ = std::string(64, '0');  // genesis
  uint32_t count_ = 0;
};
