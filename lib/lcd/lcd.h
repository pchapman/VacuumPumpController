#ifndef LCD_H
#define LCD_H

namespace Lcd {
void initialize();
void print(char* text, int line = 0, int column = 0);
void update();
}  // namespace Lcd

#endif  // LCD_H
