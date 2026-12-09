//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                            		STM32   -   TFT POINTER MAIN                                   		    //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

unsigned int pointer_buffer[1480];	//x=23, y=28 => 23x28=644 pixels

#include "STM32_TFT_TOUCH/STM32_TFT_POINTER_SETTINGS.h"
#include "STM32_TFT_TOUCH/STM32_TFT_POINTER_FLASHES.h"
#include "STM32_TFT_TOUCH/STM32_TFT_POINTER_AREA.h"

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_GT911_POINTER_PUT(void);
void STM32_GT911_POINTER_INITIAL(void);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_GT911_POINTER_PUT(void)
{
	/*
	 * The pointer built from 7 lines.
	 * Every line has 2 points: (x1,y1) (x2,y2).
	 * That's why the function "Paint_DrawLine()" appears 7 times, for each line.
	 * The points's value found on the WINDOWS software "Paint" when draw the pointer with 7 lines.
	 */

	Paint_DrawLine(touch_x_m,		touch_y_m,		touch_x_m+17,	touch_y_m+9,	pointer_color, pointer_style, pointer_size);

	Paint_DrawLine(touch_x_m,		touch_y_m,		touch_x_m,		touch_y_m+21,	pointer_color, pointer_style, pointer_size);

	Paint_DrawLine(touch_x_m+17,	touch_y_m+9,	touch_x_m+9,	touch_y_m+11,	pointer_color, pointer_style, pointer_size);

	Paint_DrawLine(touch_x_m,		touch_y_m+21,	touch_x_m+5,	touch_y_m+14,	pointer_color, pointer_style, pointer_size);

	Paint_DrawLine(touch_x_m+9,		touch_y_m+11,	touch_x_m+15,	touch_y_m+20,	pointer_color, pointer_style, pointer_size);

	Paint_DrawLine(touch_x_m+5,		touch_y_m+14,	touch_x_m+11,	touch_y_m+23,	pointer_color, pointer_style, pointer_size);

	Paint_DrawLine(touch_x_m+15,	touch_y_m+20,	touch_x_m+11,	touch_y_m+23,	pointer_color, pointer_style, pointer_size);
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_GT911_POINTER_INITIAL(void)
{
	/* After the first screen displayed, put the POINTER in the center*/
	gt911_touch_mode=TOUCH_POINTER;

	touch_x_m=LCD_WIDTH / 2;
	touch_y_m=LCD_HEIGHT / 2;

	STM32_GT911_POINTER_SAVE_AREA(touch_x_m-3,touch_y_m-3,touch_x_m+20,touch_y_m+25);

	pointer_flahes_flag=TOUCH_POINTER_NO_FLASHES;	//Disable flashes

	pointer_size=	DOT_PIXEL_1X1;
	pointer_style=	LINE_STYLE_SOLID;
	pointer_color=	YELLOW;

	STM32_GT911_POINTER_PUT();

	STM32_GT911_ENABLE_TOUCH();

	STM32_UART_CONTROL_WRITE_POL_STRING("\rPOINTER ready");
}
