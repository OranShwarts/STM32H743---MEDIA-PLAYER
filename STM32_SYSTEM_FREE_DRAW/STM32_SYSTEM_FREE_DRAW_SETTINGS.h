//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                            	STM32   -   SYSTEM FREE DRAW SETTINGS                                      	//
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//-----------------------------------------------------------------------------------------------------***LIST OF DRIVERS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_FREE_DRAW_BACKGROUND_COLOR(unsigned char backgroung_color);
void STM32_FREE_DRAW_PEN_COLOR(void);
void STM32_FREE_DRAW_PEN_RADIUS(void);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_FREE_DRAW_BACKGROUND_COLOR(unsigned char backgroung_color)
{
	switch(backgroung_color)
	{
		case '0':	STM32_UART_CONTROL_WRITE_POL_STRING(" => WHITE");		Paint_Clear(WHITE);			break;
		case '1':	STM32_UART_CONTROL_WRITE_POL_STRING(" => BLACK");		Paint_Clear(BLACK);			break;
		case '2':	STM32_UART_CONTROL_WRITE_POL_STRING(" => BLUE");		Paint_Clear(BLUE);			break;
		case '3':	STM32_UART_CONTROL_WRITE_POL_STRING(" => RED");			Paint_Clear(RED);			break;
		case '4':	STM32_UART_CONTROL_WRITE_POL_STRING(" => GREEN");		Paint_Clear(GREEN);			break;
		case '5':	STM32_UART_CONTROL_WRITE_POL_STRING(" => CYAN");		Paint_Clear(CYAN);			break;
		case '6':	STM32_UART_CONTROL_WRITE_POL_STRING(" => YELLOW");		Paint_Clear(YELLOW);		break;
		case '7':	STM32_UART_CONTROL_WRITE_POL_STRING(" => LIGHTGREEN");	Paint_Clear(LIGHTGREEN);	break;
		case '8':	STM32_UART_CONTROL_WRITE_POL_STRING(" => LBBLUE");		Paint_Clear(LBBLUE);		break;
		case '9':	STM32_UART_CONTROL_WRITE_POL_STRING(" => MAGENTA");		Paint_Clear(MAGENTA);		break;
	}
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_FREE_DRAW_PEN_COLOR(void)
{
	uart_buffer[0]=0xff;	//Reset

	STM32_UART_CONTROL_WRITE_POL_STRING("\rPen Color selection:");
	free_draw_color_selection;
	do
	{
		STM32_UART_CONTROL_READ_POL(1);
	}
	while(uart_buffer[0]<'0' || uart_buffer[0]>'9');

	switch(uart_buffer[0])
	{
		case '0':	STM32_UART_CONTROL_WRITE_POL_STRING(" => WHITE");		pointer_color = WHITE;		break;
		case '1':	STM32_UART_CONTROL_WRITE_POL_STRING(" => BLACK");		pointer_color = BLACK;		break;
		case '2':	STM32_UART_CONTROL_WRITE_POL_STRING(" => BLUE");		pointer_color = BLUE;		break;
		case '3':	STM32_UART_CONTROL_WRITE_POL_STRING(" => RED");			pointer_color = RED;		break;
		case '4':	STM32_UART_CONTROL_WRITE_POL_STRING(" => GREEN");		pointer_color = GREEN;		break;
		case '5':	STM32_UART_CONTROL_WRITE_POL_STRING(" => CYAN");		pointer_color = CYAN;		break;
		case '6':	STM32_UART_CONTROL_WRITE_POL_STRING(" => YELLOW");		pointer_color = YELLOW;		break;
		case '7':	STM32_UART_CONTROL_WRITE_POL_STRING(" => LIGHTGREEN");	pointer_color = LIGHTGREEN;	break;
		case '8':	STM32_UART_CONTROL_WRITE_POL_STRING(" => LBBLUE");		pointer_color = LBBLUE;		break;
		case '9':	STM32_UART_CONTROL_WRITE_POL_STRING(" => MAGENTA");		pointer_color = MAGENTA;	break;
	}
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_FREE_DRAW_PEN_RADIUS(void)
{
	uart_buffer[0]=0xff;	//Reset

	STM32_UART_CONTROL_WRITE_POL_STRING("\rPen Radius selection:\r\n");
	STM32_UART_CONTROL_WRITE_POL_STRING("\r'0'-1\r'1'-3\r'2'-5\r'3'-7\r'4'-9\r'5'-11\r'6'-13\r'7'-15\r'8'-17\r'9'-19\r");
	do
	{
		STM32_UART_CONTROL_READ_POL(1);
	}
	while(uart_buffer[0]<'0' || uart_buffer[0]>'9');

	switch(uart_buffer[0])
	{
		case '0':	STM32_UART_CONTROL_WRITE_POL_STRING(" => 1");	free_draw_ponter_radius = 1;	break;
		case '1':	STM32_UART_CONTROL_WRITE_POL_STRING(" => 3");	free_draw_ponter_radius = 3;	break;
		case '2':	STM32_UART_CONTROL_WRITE_POL_STRING(" => 5");	free_draw_ponter_radius = 5;	break;
		case '3':	STM32_UART_CONTROL_WRITE_POL_STRING(" => 7");	free_draw_ponter_radius = 7;	break;
		case '4':	STM32_UART_CONTROL_WRITE_POL_STRING(" => 9");	free_draw_ponter_radius = 9;	break;
		case '5':	STM32_UART_CONTROL_WRITE_POL_STRING(" => 11");	free_draw_ponter_radius = 11;	break;
		case '6':	STM32_UART_CONTROL_WRITE_POL_STRING(" => 13");	free_draw_ponter_radius = 13;	break;
		case '7':	STM32_UART_CONTROL_WRITE_POL_STRING(" => 15");	free_draw_ponter_radius = 15;	break;
		case '8':	STM32_UART_CONTROL_WRITE_POL_STRING(" => 17");	free_draw_ponter_radius = 17;	break;
		case '9':	STM32_UART_CONTROL_WRITE_POL_STRING(" => 19");	free_draw_ponter_radius	= 19;	break;
	}
}
