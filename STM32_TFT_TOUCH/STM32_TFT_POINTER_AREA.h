//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                            		STM32   -   TFT POINTER AREA                                   		    //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_GT911_POINTER_SAVE_AREA(unsigned int x_start,unsigned int y_start,unsigned int x_end,unsigned int y_end);
void STM32_GT911_POINTER_PRINT_AREA(unsigned int x_start,unsigned int y_start,unsigned int x_end,unsigned int y_end);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_GT911_POINTER_SAVE_AREA(unsigned int x_start,unsigned int y_start,unsigned int x_end,unsigned int y_end)
{
	unsigned int x_place,y_place,pixel=0;

	for(y_place=y_start;y_place<y_end;y_place++)
	{
		for(x_place=x_start;x_place<x_end;x_place++)
		{
			pointer_buffer[pixel]=BSP_LCD_ReadPixel(x_place,y_place);
			pixel++;
		}
	}

	//printf("READ pixel=%d\r\n",pixel);
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_GT911_POINTER_PRINT_AREA(unsigned int x_start,unsigned int y_start,unsigned int x_end,unsigned int y_end)
{
	unsigned int x_place,y_place,pixel=0;

	for(y_place=y_start;y_place<y_end;y_place++)
	{
		for(x_place=x_start;x_place<x_end;x_place++)
		{
			BSP_LCD_DrawPixel(x_place,y_place,pointer_buffer[pixel]);
			pixel++;
		}
	}

	//printf("PRINT pixel=%d\r\n",pixel);
}
