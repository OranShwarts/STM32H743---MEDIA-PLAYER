//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                            			STM32   -   TFT LTDC MAIN                                         	//
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//Brightness
#define tft_ltdc_brightness_off		TIM2->CCR4=1000;
#define tft_ltdc_brightness_10		TIM2->CCR4=900;
#define tft_ltdc_brightness_20		TIM2->CCR4=800;
#define tft_ltdc_brightness_30		TIM2->CCR4=700;
#define tft_ltdc_brightness_40		TIM2->CCR4=600;
#define tft_ltdc_brightness_50		TIM2->CCR4=500;
#define tft_ltdc_brightness_60		TIM2->CCR4=400;
#define tft_ltdc_brightness_70		TIM2->CCR4=300;
#define tft_ltdc_brightness_80		TIM2->CCR4=200;
#define tft_ltdc_brightness_90		TIM2->CCR4=100;
#define tft_ltdc_brightness_max		TIM2->CCR4=0;

unsigned char time_hour,time_minutes,time_seconds,date_dayweek,date_day,date_month,date_year;

//Set RAM_D2 and RAM_D3 buffers (connected to the file "STM32H743IITX_FLASH.ld"
//Used for JPEG and AVI(all 285000 bytes used!):
#define __ATTR_RAM_D2	__attribute__ ((section(".RAM_D2"))) __attribute__ ((aligned (4)))
unsigned char MCUram_D2_buffer[285000] __ATTR_RAM_D2;
//Used for BMP (only 2050 bytes used from 62000 bytes! you can create one more buffer):
#define __ATTR_RAM_D3	__attribute__ ((section(".RAM_D3"))) __attribute__ ((aligned (4)))
unsigned char MCUram_D3_buffer[62000] __ATTR_RAM_D3;

/*
 * SDRAM MEMORY MAP
 * ----------------
 * 0xD0000000 - 0xD01FFFFF = 2MB -> LTDC buffer (don't use)
 * 0xD0200000 - 0xD03FFFFF = 2MB -> Buffer for decoding JPEG, or to send BMP to LTDC
 * 0xD0400000 - 0xD05FFFFF = 2MB -> Buffer for saving BMP system (if 800x480: 2 pictures, if 1024x600: 1 picture)
 * 0xD0600000 - 0xD07FFFFF = 2MB -> Buffer for saving BMP system (if 800x480: 2 pictures, if 1024x600: 1 picture)
 */
unsigned long sdram_buffer_main =0xD0200000;	//Buffer for decoding JPEG, or to send BMP to LTDC
unsigned long sdram_buffer_pic_1=0xD0400000;	//For BMP 800x480 #1, or 1024x600 #1
unsigned long sdram_buffer_pic_2=0xD0500000;	//For BMP 800x480 #2
unsigned long sdram_buffer_pic_3=0xD0600000;	//For BMP 800x480 #3, or 1024x600 #2
unsigned long sdram_buffer_pic_4=0xD0700000;	//For BMP 800x480 #4

//For BMP print
unsigned int picture_width;
unsigned int picture_height;

#include "STM32_TFT_LTDC/BSP_RGB_LCD.h"
#include "STM32_TFT_LTDC/GUI_Paint.h"
#include "STM32_TFT_LTDC/STM32_TFT_LTDC_PRINT_DATA.h"
#include "STM32_TFT_LTDC/STM32_TFT_LTDC_PRINT_BMP.h"
#include "STM32_TFT_LTDC/STM32_TFT_LTDC_SAVE_BMP.h"
#include "STM32_TFT_LTDC/STM32_TFT_LTDC_PRINT_JPEG.h"
#include "STM32_TFT_LTDC/STM32_TFT_LTDC_PRINT_AVI.h"

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_TFT_LTDC_INITIAL(void);
void STM32_TFT_LTDC_SET_BRIGHTNESS(void);
void STM32_TFT_LTDC_COLOR_DISPLAY(unsigned int color);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_TFT_LTDC_INITIAL(void)
{
	STM32_UART_CONTROL_WRITE_POL_STRING("\r******* LTDC initial *******");

	BSP_LCD_Init();

	HAL_TIM_PWM_Start(&htim2,TIM_CHANNEL_4);
	tft_ltdc_brightness_off;
	Paint_NewImage(800,480,0,0xffff);

	HAL_GPIO_WritePin(DISP_GPIO_Port,DISP_Pin,GPIO_PIN_RESET);	//Turn-off the backlight
	HAL_Delay(1000);
	HAL_GPIO_WritePin(DISP_GPIO_Port,DISP_Pin,GPIO_PIN_SET);	//Turn-on the backlight

	Paint_Clear(BLACK);

	tft_ltdc_brightness_50;	//Set the default brightness (50%)

	STM32_UART_CONTROL_WRITE_POL_STRING("\rLTDC:26MHz");
	STM32_UART_CONTROL_WRITE_POL_STRING("\rHSW:10	HBP:46	HFP:2");
	STM32_UART_CONTROL_WRITE_POL_STRING("\rVSH:2	VBP:2	VFP:2");
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_TFT_LTDC_SET_BRIGHTNESS(void)
{
	unsigned char value=5;

	STM32_UART_CONTROL_WRITE_POL_STRING("\rTFT LTDC brightness: 'u'-up, 'd'-down, 'r'-default (50%), 'e'-save & exit");

	tft_ltdc_brightness_50;	//Set the default brightness (50%)

	do
	{
		do
		{
			STM32_UART_CONTROL_READ_POL(1);
		}
		while(uart_buffer[0]!='u' && uart_buffer[0]!='d' && uart_buffer[0]!='r' && uart_buffer[0]!='e');

		switch(uart_buffer[0])
		{
			case 'u':			//UP
				if(value<10)
				{
					value++;
				}
				else
				{
					value=0;
				}
				break;
			case 'd':			//DOWN
				if(value>0)
				{
					value--;
				}
				else
				{
					value=10;
				}
				break;
			case 'r':			//RESET = 50%
				value=5;
				break;
		}

		STM32_UART_CONTROL_WRITE_POL_STRING("\rBrightness = ");
		STM32_UART_CONTROL_WRITE_NORMAL_NUMBER(value * 10);

		switch(value)
		{
			case 0:		tft_ltdc_brightness_off;	break;
			case 1:		tft_ltdc_brightness_10;		break;
			case 2:		tft_ltdc_brightness_20;		break;
			case 3:		tft_ltdc_brightness_30;		break;
			case 4:		tft_ltdc_brightness_40;		break;
			case 5:		tft_ltdc_brightness_50;		break;
			case 6:		tft_ltdc_brightness_60;		break;
			case 7:		tft_ltdc_brightness_70;		break;
			case 8:		tft_ltdc_brightness_80;		break;
			case 9:		tft_ltdc_brightness_90;		break;
			case 10:	tft_ltdc_brightness_max;	break;
		}
	}
	while(uart_buffer[0]!='e');

	STM32_UART_CONTROL_WRITE_POL_STRING("\rTFT LTDC brightness: save & exit");
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_TFT_LTDC_COLOR_DISPLAY(unsigned int color)
{
	hdma2d.Init.Mode=DMA2D_R2M;	//Register to memory
	hdma2d.Init.OutputOffset = 0;

	//Convert 'color' (RGB565) to RGB888 for LTDC 24bit
	color=((color & LCD_COLOR_RED)<<8) | ((color & LCD_COLOR_GREEN )<<5) | ((color & LCD_COLOR_BLUE) << 3);

	/* DMA2D Initialization */
	HAL_DMA2D_Init(&hdma2d);

	HAL_DMA2D_Start(&hdma2d,color,(uint32_t *)(hLtdcHandler.LayerCfg[0].FBStartAdress),LCD_WIDTH,LCD_HEIGHT);
	HAL_DMA2D_PollForTransfer(&hdma2d, 10);
}
