// Checks whether this header guard has not already been defined.
#ifndef KEYPAD_H
// Defines a constant or macro used by this source file.
#define KEYPAD_H
// Includes the required device header or project header file.
#include"types.h"
// Declares a function and its return type and parameters.
void INIT_KPM(void);
// Declares a function and its return type and parameters.
u32 RowCheck(void);
// Declares a function and its return type and parameters.
u32 ColCheck(void);
// Declares a function and its return type and parameters.
u32 KeyScan(void);
// Declares a function and its return type and parameters.
u32 colscan(void);
// Declares a function and its return type and parameters.
u32 ReadNum(void);
// Ends the conditional-compilation section.
#endif
