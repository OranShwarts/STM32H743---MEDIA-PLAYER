//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                            		STM32   -   TFT POINTER MAIN                                   		    //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

extern uart_buffer[];

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_GT911_POINTER_SETTINGS(void);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_GT911_POINTER_SETTINGS(void)
{
	STM32_UART_CONTROL_WRITE_POL_STRING("\r***************************************");
	STM32_UART_CONTROL_WRITE_POL_STRING("\r**          POINTER SETTINGS         **");
	STM32_UART_CONTROL_WRITE_POL_STRING("\r***************************************");

	//The default settings:
	pointer_size=	DOT_PIXEL_1X1;
	pointer_style=	LINE_STYLE_SOLID;
	pointer_color=	BLACK;

	touch_x_m=380;
	touch_y_m=370;
	Paint_DrawRectangle(touch_x_m-2,	touch_y_m-2,	touch_x_m+19,	touch_y_m+25,	WHITE,DRAW_FILL_FULL,DOT_PIXEL_1X1);
	STM32_GT911_POINTER_PUT();

	do
	{
		STM32_UART_CONTROL_WRITE_POL_STRING("\rPointer selection: 'a'-no bolt, 'b'-bolt");
		STM32_UART_CONTROL_WRITE_POL_STRING("\r'c'-solid, 'd'-dotted");
		STM32_UART_CONTROL_WRITE_POL_STRING("\r'0'-WHITE '1'-BLACK '2'-BLUE '3'-RED '4'-GREEN\r'5'-CYAN '6'-YELLOW '7'-LIGHTGREEN '8'-LBBLUE '9'-MAGENTA");
		STM32_UART_CONTROL_WRITE_POL_STRING("\r'r'-reset 'e'-save & exit");

		do
		{
			STM32_UART_CONTROL_READ_POL(1);
		}
		while(uart_buffer[0]!='a' && uart_buffer[0]!='b' && uart_buffer[0]!='c' && uart_buffer[0]!='d' && (uart_buffer[0]<'0' || uart_buffer[0]>'9') && uart_buffer[0]!='r' && uart_buffer[0]!='e');

		switch(uart_buffer[0])
		{
			case 'a':	pointer_size=DOT_PIXEL_1X1;			break;
			case 'b':	pointer_size=DOT_PIXEL_2X2;			break;
			case 'c':	pointer_style=LINE_STYLE_SOLID;		break;
			case 'd':	pointer_style=LINE_STYLE_DOTTED;	break;
			case '0':	pointer_color=WHITE;				break;
			case '1':	pointer_color=BLACK;				break;
			case '2':	pointer_color=BLUE;					break;
			case '3':	pointer_color=RED;					break;
			case '4':	pointer_color=GREEN;				break;
			case '5':	pointer_color=CYAN;					break;
			case '6':	pointer_color=YELLOW;				break;
			case '7':	pointer_color=LIGHTGREEN;			break;
			case '8':	pointer_color=LBBLUE;				break;
			case '9':	pointer_color=MAGENTA;				break;
			case 'r':
				pointer_size=	DOT_PIXEL_1X1;
				pointer_style=	LINE_STYLE_SOLID;
				pointer_color=	BLACK;
				break;
		}

		Paint_DrawRectangle(touch_x_m-2,	touch_y_m-2,	touch_x_m+19,	touch_y_m+25,	WHITE,DRAW_FILL_FULL,DOT_PIXEL_1X1);
		STM32_GT911_POINTER_PUT();
	}
	while(uart_buffer[0]!='e');

	STM32_UART_CONTROL_WRITE_POL_STRING("\rExit POINTER SETTINGS and save");
}
