//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                            	STM32   -   TFT POINTER FLASHES                                   		    //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_GT911_POINTER_FLASHES(void);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_GT911_POINTER_FLASHES(void)
{
	STM32_GT911_POINTER_SAVE_AREA(touch_x_m-16,touch_y_m-16,touch_x_m+20,touch_y_m+25);

	pointer_flahes_flag=TOUCH_POINTER_FLASHES;

	while(pointer_flahes_flag==TOUCH_POINTER_FLASHES)
	{
		if(pointer_flahes_flag==TOUCH_POINTER_FLASHES)
		{
			STM32_GT911_POINTER_PRINT_AREA(touch_x_m-16,touch_y_m-16,touch_x_m+20,touch_y_m+25);
		}

		if(pointer_flahes_flag==TOUCH_POINTER_FLASHES)
		{
			Paint_DrawCircle(touch_x_m,	touch_y_m, 3, YELLOW, DRAW_FILL_FULL, DOT_PIXEL_2X2);	STM32_GT911_POINTER_PUT();
			HAL_Delay(200);
		}

		if(pointer_flahes_flag==TOUCH_POINTER_FLASHES)
		{
			Paint_DrawCircle(touch_x_m,	touch_y_m, 6, YELLOW, DRAW_FILL_FULL, DOT_PIXEL_2X2);	STM32_GT911_POINTER_PUT();
			HAL_Delay(200);
		}

		if(pointer_flahes_flag==TOUCH_POINTER_FLASHES)
		{
			Paint_DrawCircle(touch_x_m,	touch_y_m, 9, YELLOW, DRAW_FILL_FULL, DOT_PIXEL_2X2);	STM32_GT911_POINTER_PUT();
			HAL_Delay(200);
		}

		if(pointer_flahes_flag==TOUCH_POINTER_FLASHES)
		{
			Paint_DrawCircle(touch_x_m,	touch_y_m, 12, YELLOW, DRAW_FILL_FULL, DOT_PIXEL_2X2);	STM32_GT911_POINTER_PUT();
			HAL_Delay(200);
		}

		if(pointer_flahes_flag==TOUCH_POINTER_FLASHES)
		{
			Paint_DrawCircle(touch_x_m,	touch_y_m, 15, YELLOW, DRAW_FILL_FULL, DOT_PIXEL_2X2);	STM32_GT911_POINTER_PUT();
			HAL_Delay(200);
		}
	}
}
