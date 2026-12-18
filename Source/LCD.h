// Includes the required device header or project header file.
#include"types.h"
// Declares a function and its return type and parameters.
void WRITE_LCD_CMD(u8 cmd);
// Declares a function and its return type and parameters.
void Init_LCD(void);
// Declares a function and its return type and parameters.
void WRITE_LCD_DATA(u8 ascii);
// Declares a function and its return type and parameters.
void StrLCD(u8* str);
// Declares a function and its return type and parameters.
void U32LCD(u32 n);
// Declares a function and its return type and parameters.
void S32LCD(s32 n);
// Declares a function and its return type and parameters.
void F32LCD(f32 fn, u8 nDP);
// Declares a function and its return type and parameters.
void BuildcgRAM(u8* p, u8 nb);

