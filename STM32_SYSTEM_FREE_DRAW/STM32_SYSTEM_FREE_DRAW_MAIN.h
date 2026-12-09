//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                            	STM32   -   SYSTEM FREE DRAW MAIN                                         	//
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//-----------------------------------------------------------------------------------------------------***LIST OF DRIVERS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

extern TOUCH_FREE_DRAW;
extern gt911_touch_mode;
extern pointer_color;
extern free_draw_ponter_radius;

#define free_draw_color_selection {STM32_UART_CONTROL_WRITE_POL_STRING("\r'0'-WHITE\r'1'-BLACK\r'2'-BLUE\r'3'-RED\r'4'-GREEN\r'5'-CYAN\r'6'-YELLOW\r'7'-LIGHTGREEN\r'8'-LBBLUE\r'9'-MAGENTA\r");}

#include "STM32_SYSTEM_FREE_DRAW/STM32_SYSTEM_FREE_DRAW_SETTINGS.h"

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_FREE_DRAW_MAIN(void);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_FREE_DRAW_MAIN(void)
{
	unsigned char Background_selection,backgroung_color;

	STM32_UART_CONTROL_WRITE_POL_STRING("\r***************************************");
	STM32_UART_CONTROL_WRITE_POL_STRING("\r**            FREE  DRAW             **");
	STM32_UART_CONTROL_WRITE_POL_STRING("\r***************************************");
	STM32_UART_CONTROL_WRITE_POL_STRING("\rBackground selection: 'a' - picture, 'b' - color");

	gt911_touch_mode=TOUCH_FREE_DRAW;

	do
	{
		STM32_UART_CONTROL_READ_POL(1);
	}
	while(uart_buffer[0]!='a' && uart_buffer[0]!='b');
	Background_selection=uart_buffer[0];
	switch(Background_selection)
	{
		case 'a':
			STM32_UART_CONTROL_WRITE_POL_STRING("\r => picture\r\n");
			Paint_DrawImage(test, 0, 0, 800, 480);
			break;
		case 'b':
			STM32_UART_CONTROL_WRITE_POL_STRING("\r => color");
			STM32_UART_CONTROL_WRITE_POL_STRING("\rBackground Color selection:");
			free_draw_color_selection;
			uart_buffer[0]=0xff;
			do
			{
				STM32_UART_CONTROL_READ_POL(1);
			}
			while(uart_buffer[0]<'0' || uart_buffer[0]>'9');
			backgroung_color=uart_buffer[0];
			STM32_FREE_DRAW_BACKGROUND_COLOR(backgroung_color);
			break;
	}

	STM32_FREE_DRAW_PEN_COLOR();
	STM32_FREE_DRAW_PEN_RADIUS();

	STM32_UART_CONTROL_WRITE_POL_STRING("\rStarting... 'r' - reset, 'c' - change Pen color, 's' - change Pen radius,'e' - exit");

	do
	{
		STM32_UART_CONTROL_READ_POL(1);

		switch(uart_buffer[0])
		{
			case 'r':
				if(Background_selection=='a')
				{
					Paint_DrawImage(test, 0, 0, 800, 480);
				}
				else
				{
					STM32_FREE_DRAW_BACKGROUND_COLOR(backgroung_color);
				}
				break;
			case 'c':	STM32_FREE_DRAW_PEN_COLOR();	break;
			case 's':	STM32_FREE_DRAW_PEN_RADIUS();	break;
		}
	}
	while(uart_buffer[0]!='e');

	STM32_GT911_POINTER_INITIAL();
	STM32_UART_CONTROL_WRITE_POL_STRING("\rExit FREE DRAW");
}

