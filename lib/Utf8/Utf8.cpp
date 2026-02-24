#include "Utf8.h"

int utf8CodepointLen(const unsigned char c) {
  if ((c & 0x80) == 0x00) return 1;      // ภาษาอังกฤษ 1 ไบต์
  if ((c & 0xE0) == 0xC0) return 2;      // ภาษาอื่นๆ 2 ไบต์
  if ((c & 0xF0) == 0xE0) return 3;      // ภาษาไทย/จีน 3 ไบต์ (จุดที่มักจะผิด)
  if ((c & 0xF8) == 0xF0) return 4;      // ตัวอักษรพิเศษ/อีโมจิ 4 ไบต์
  return 0;
}

uint32_t utf8NextCodepoint(const unsigned char** string) {
  const unsigned char* ptr = *string;
  if (*ptr == '\0') return 0;

  uint32_t cp = 0;
  int bytes = utf8CodepointLen(*ptr);

  if (bytes == 1) {
    cp = *ptr++;
  } else if (bytes == 2) {
    cp = (*ptr++ & 0x1F) << 6;
    cp |= (*ptr++ & 0x3F);
  } else if (bytes == 3) {
    cp = (*ptr++ & 0x0F) << 12;
    cp |= (*ptr++ & 0x3F) << 6;
    cp |= (*ptr++ & 0x3F);
  } else if (bytes == 4) {
    cp = (*ptr++ & 0x07) << 18;
    cp |= (*ptr++ & 0x3F) << 12;
    cp |= (*ptr++ & 0x3F) << 6;
    cp |= (*ptr++ & 0x3F);
  } else {
    ptr++; // ข้ามไบต์ที่อ่านไม่ออกไปเพื่อไม่ให้ค้าง
  }

  *string = ptr;
  return cp;
}
void utf8RemoveLastChar(std::string& s) {
  if (s.empty()) return;

  size_t len = s.length();
  size_t lastCharStart = 0;
  const unsigned char* data = reinterpret_cast<const unsigned char*>(s.c_str());

  // วิ่งหาตำแหน่งเริ่มต้นของอักขระตัวสุดท้าย
  size_t i = 0;
  while (i < len) {
    lastCharStart = i;
    int charLen = utf8CodepointLen(data[i]);
    if (charLen <= 0) {
      i++; // ป้องกันกรณีข้อมูลผิดพลาด
    } else {
      i += charLen;
    }
  }

  // ตัดตัวอักษรสุดท้ายทิ้ง
  s.erase(lastCharStart);
}