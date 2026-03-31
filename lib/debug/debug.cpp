#include <Arduino.h>
#include <debug.h>

namespace Debug {
void initialize() {
#ifdef DEBUG_MODE
  Serial.begin(9600);
#endif
}

void print(const char* str) {
#ifdef DEBUG_MODE
  Serial.println(str);
#endif
}
}  // namespace Debug