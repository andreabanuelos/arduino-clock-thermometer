// Minimal stand-in for the Arduino LiquidCrystal library: writes to a 16x2 buffer.
#pragma once
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>

class LiquidCrystal {
  char ram[2][40];
  int row = 0, col = 0;
  void put(char ch) { if (col < 40) ram[row][col++] = ch; }
public:
  LiquidCrystal(int, int, int, int, int, int) { memset(ram, ' ', sizeof ram); }
  void begin(int, int) {}
  void setCursor(int c, int r) { col = c; row = r; }
  void print(const char *s) { while (*s) put(*s++); }
  void print(char ch) { put(ch); }
  void print(uint8_t n) { char b[8]; snprintf(b, sizeof b, "%u", n); print(b); }
  void print(int n) { char b[12]; snprintf(b, sizeof b, "%d", n); print(b); }
  void print(float f, int digits) { char b[16]; snprintf(b, sizeof b, "%.*f", digits, f); print(b); }
  std::string line(int r) const {
    std::string s(ram[r], 16);
    for (auto &ch : s) if ((unsigned char)ch == 223) ch = '*';  // ° on the LCD
    return s;
  }
};
