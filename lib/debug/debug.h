#ifndef DEBUG_H
#define DEBUG_H

#define DEBUG_MODE true  // Set to true to enable debug mode, false to disable

namespace Debug {
void initialize();

void print(const char* str);
}  // namespace Debug

#endif  // DEBUG_H