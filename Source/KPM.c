// Includes the required device header or project header file.
#include<lpc21xx.h>
// Includes the required device header or project header file.
#include"KPM_defines.h"
// Includes the required device header or project header file.
#include"types.h"
// Includes the required device header or project header file.
#include"Lcd.h"
// Declares a variable with the specified data type.
u8 KPMLUT[4][4]={{'7','8','9','/'},{'4','5','6','*'},{'1','2','3','-'},{'C','0','=','+'}};
// Declares a function and its return type and parameters.
void INIT_KPM(void)
// Begins a function or control block.
{
// Assigns or updates a value used by the program.
IODIR1|=15<<ROW0;
// Ends the current function or control block.
}
// Declares a function and its return type and parameters.
u32 colscan(void)
// Begins a function or control block.
{
	// Checks the condition and executes the following block when it is true.
	if(((IOPIN1>>COL0)&15)<15)
		// Returns the calculated value or status to the calling function.
		return 0;
	// Executes this block when the preceding conditions are false.
	else
		// Returns the calculated value or status to the calling function.
		return 1;
// Ends the current function or control block.
}
// Declares a function and its return type and parameters.
u32 RowCheck(void)
// Begins a function or control block.
{
// Declares a variable with the specified data type.
u32 rno;
// Runs a loop using the initialization, condition, and update expressions.
for(rno=0; rno<4; rno++)
// Begins a function or control block.
{
// Assigns or updates a value used by the program.
IOPIN1=(IOPIN1&~(15<<ROW0))|((~(1<<rno))<<ROW0);
// Checks the condition and executes the following block when it is true.
if(colscan()==0)
// Exits the current loop or switch statement.
break;
// Ends the current function or control block.
}

// Assigns or updates a value used by the program.
IOCLR1=15<<ROW0;  
// Returns the calculated value or status to the calling function.
return rno;

// Ends the current function or control block.
}
// Declares a function and its return type and parameters.
u32 ColCheck(void)
// Begins a function or control block.
{
// Declares a variable with the specified data type.
u32 cno;
// Runs a loop using the initialization, condition, and update expressions.
for(cno=0; cno<4; cno++)
// Begins a function or control block.
{
// Checks the condition and executes the following block when it is true.
if(((IOPIN1>>(COL0+cno))&1)==0)
// Exits the current loop or switch statement.
break;
// Ends the current function or control block.
}
// Returns the calculated value or status to the calling function.
return cno;
// Ends the current function or control block.
}
// Declares a function and its return type and parameters.
u32 KeyScan(void)
// Begins a function or control block.
{
// Declares a variable with the specified data type.
u32 rno, cno,key;
//wait for switch press
// Repeats the following block while the condition remains true.
while(colscan());
//find the rno
// Assigns or updates a value used by the program.
rno=RowCheck();
//find the cno
// Assigns or updates a value used by the program.
cno=ColCheck();
//get the value from LUT
// Assigns or updates a value used by the program.
key=KPMLUT[rno][cno];
//wait for switch release
// Repeats the following block while the condition remains true.
while(!colscan());
// Returns the calculated value or status to the calling function.
return key;
// Ends the current function or control block.
}
// Declares a function and its return type and parameters.
u32 ReadNum(void)
// Begins a function or control block.
{
    // Declares a variable with the specified data type.
    u8 key;
    // Declares a variable with the specified data type.
    u32 sum=0;
    // Declares a variable with the specified data type.
    u32 digits=0;

    // Repeats the following block while the condition remains true.
    while(1)
    // Begins a function or control block.
    {
        // Assigns or updates a value used by the program.
        key=KeyScan();

        // Checks the condition and executes the following block when it is true.
        if(key>='0' && key<='9')
        // Begins a function or control block.
        {
            // Assigns or updates a value used by the program.
            sum=(sum*10)+(key-48);
            // Completes this declaration or statement.
            digits++;

            // Calls the function to perform the required operation.
            WRITE_LCD_DATA(key);
        // Ends the current function or control block.
        }
        // Checks another condition when the previous condition was false.
        else if(key=='*')
        // Begins a function or control block.
        {
            // Checks the condition and executes the following block when it is true.
            if(digits>0)
            // Begins a function or control block.
            {
                // Assigns or updates a value used by the program.
                sum=sum/10;
                // Completes this declaration or statement.
                digits--;

                // Calls the function to perform the required operation.
                WRITE_LCD_CMD(0x10);
                // Calls the function to perform the required operation.
                WRITE_LCD_DATA(' ');
                // Calls the function to perform the required operation.
                WRITE_LCD_CMD(0x10);
            // Ends the current function or control block.
            }
        // Ends the current function or control block.
        }
        // Executes this block when the preceding conditions are false.
        else
        // Begins a function or control block.
        {
            // Exits the current loop or switch statement.
            break;
        // Ends the current function or control block.
        }
    // Ends the current function or control block.
    }

    // Returns the calculated value or status to the calling function.
    return sum;
// Ends the current function or control block.
}

