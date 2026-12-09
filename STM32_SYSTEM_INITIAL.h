//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                            			STM32   -   SYSTEM INITIAL                                         	//
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//-----------------------------------------------------------------------------------------------------***LIST OF DRIVERS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

unsigned char touch_flag=0;
//Main
#include "STM32_SPECIAL/STM32_SPECIAL_FUNCTIONS.h"
#include "STM32_SPECIAL/STM32_CPU_FUNCTIONS.h"
#include "STM32_SPECIAL/STM32_LOW_POWER_MODES.h"
#include "STM32_UART/STM32_UART_MAIN.h"
#include "STM32_microSD/STM32_microSD_MAIN.h"
#include "STM32_TFT_LTDC/STM32_TFT_LTDC_MAIN.h"
#include "STM32_SDRAM/STM32_SDRAM_MAIN.h"
#include "STM32_TFT_TOUCH/GT911.h"
#include "STM32_TFT_TOUCH/DEV_Config.h"
//#include "STM32_TFT_POINTER/STM32_TFT_POINTER_MAIN.h"
#include "STM32_EXTERNAL_FLASH/STM32_MEMORY_W25Q_MAIN.h"
#include "STM32_SYSTEM_GUI/STM32_GUI.h"
#include "STM32_USB/STM32_USB_MAIN.h"

//Optional
#include "STM32_TFT_PICTURES/BMP_800_480.h"

//System
#include "STM32_SYSTEM_FREE_DRAW/STM32_SYSTEM_FREE_DRAW_MAIN.h"
#include "STM32_SYSTEM_TEST_ALL/STM32_SYSTEM_TEST_ALL.h"

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_SYSTEM_INITIAL(void);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_SYSTEM_INITIAL(void)
{
	unsigned long a;

	HAL_Delay(100);	//Power-up delay

	//UART_CONTROL
	STM32_UART_CONTROL_WRITE_POL_STRING("\r***************************************");
	STM32_UART_CONTROL_WRITE_POL_STRING("\r**            STM32H7 PC             **");
	STM32_UART_CONTROL_WRITE_POL_STRING("\r***************************************");
	STM32_UART_CONTROL_INITIAL();

	//MCU_DATA
	STM32_UART_CONTROL_WRITE_POL_STRING("\rSTM32 SPECIFICATIONS:");
	STM32_CPU_READ_DEVICE_ID();
	STM32_CPU_READ_FLASH_SIZE();
	STM32_CPU_READ_PACKAGE_TYPE();
	STM32_CPU_READ_DEVICE_SIGNATURE();
	STM32_CPU_READ_DEVICE_REVISION();

	//TFT & TOUCH
	STM32_SDRAM_INITIAL();
	STM32_TFT_LTDC_INITIAL();
	GT911_Init();
	STM32_GT911_DISABLE_TOUCH();	//Disable until the first screen
	STM32_GT911_POINTER_INITIAL();
	STM32_W25Q_INITIAL();	//<------ ENABLE THIS LINE!!!!!!
	STM32_UART_CONTROL_WRITE_POL_STRING("\rEnable W25Q MEMORY-MAP MODE? (y/n)");
	do
	{
		STM32_UART_CONTROL_READ_POL(1);
		switch(uart_buffer[0])
		{
			case 'y':
				STM32_UART_CONTROL_WRITE_POL_STRING(" -yes");
				STM32_W25Q_MEMORY_MAP_SET_MODE();
				break;
			case 'n':
				STM32_UART_CONTROL_WRITE_POL_STRING(" -no");
				break;
		}
	}
	while(uart_buffer[0]!='y' && uart_buffer[0]!='n');

	//Example for power-up
	Paint_Clear(BLACK);

	//////////////////////EXAMPLE:
	/*
	HAL_Delay(1000);
	Paint_DrawLine(200, 230, 250, 230, GREEN, LINE_STYLE_SOLID, DOT_PIXEL_7X7);
	Paint_DrawCircle(250, 230, 20, YELLOW, DRAW_FILL_FULL, DOT_PIXEL_2X2);
	HAL_Delay(500);
	Paint_DrawCircle(250, 230, 20, BLACK, DRAW_FILL_FULL, DOT_PIXEL_2X2);
	Paint_DrawLine(200, 230, 300, 230, GREEN, LINE_STYLE_SOLID, DOT_PIXEL_7X7);
	Paint_DrawCircle(300, 230, 20, YELLOW, DRAW_FILL_FULL, DOT_PIXEL_2X2);
	HAL_Delay(500);
	Paint_DrawCircle(300, 230, 20, BLACK, DRAW_FILL_FULL, DOT_PIXEL_2X2);
	Paint_DrawLine(200, 230, 370, 230, GREEN, LINE_STYLE_SOLID, DOT_PIXEL_7X7);
	Paint_DrawCircle(370, 230, 20, YELLOW, DRAW_FILL_FULL, DOT_PIXEL_2X2);
	HAL_Delay(1000);
	Paint_DrawCircle(370, 230, 20, BLACK, DRAW_FILL_FULL, DOT_PIXEL_2X2);
	Paint_DrawLine(200, 230, 500, 230, GREEN, LINE_STYLE_SOLID, DOT_PIXEL_7X7);
	Paint_DrawCircle(500, 230, 20, YELLOW, DRAW_FILL_FULL, DOT_PIXEL_2X2);
	HAL_Delay(500);
	Paint_DrawCircle(500, 230, 20, BLACK, DRAW_FILL_FULL, DOT_PIXEL_2X2);
	Paint_DrawLine(200, 230, 700, 230, GREEN, LINE_STYLE_SOLID, DOT_PIXEL_7X7);
	Paint_DrawCircle(700, 230, 20, YELLOW, DRAW_FILL_FULL, DOT_PIXEL_2X2);
	HAL_Delay(500);
	*/

	//Paint_DrawImage(test, 0, 0, 800, 480);

	//microSD
	STM32_microSD_INITIAL();

	//USB
	STM32_USB_INITIAL();

	//////////////////////EXAMPLE:
	STM32_TFT_LTDC_microSD_PRINT_BMP("PC_SYSTEM/butterfly-flower-wallpaper-800x480.bmp",0,0,768000);
	HAL_Delay(1000);

	/*
	STM32_TFT_LTDC_microSD_PRINT_JPEG("PC_MAIN/image.jpg",30,10,13905);
	HAL_Delay(2000);
	STM32_TFT_LTDC_microSD_PRINT_JPEG("PC_MAIN/240x320-HD-2.jpg",10,10,27217);
	HAL_Delay(2000);
	STM32_TFT_LTDC_microSD_PRINT_JPEG("PC_MAIN/house.jpg",10,10,29410);
	HAL_Delay(2000);
	STM32_TFT_LTDC_microSD_PRINT_JPEG("PC_MAIN/scr19-41-52.jpg",10,10,40945);
	HAL_Delay(2000);
	STM32_TFT_LTDC_microSD_PRINT_JPEG("PC_MAIN/1_16.jpg",10,10,10498);
	HAL_Delay(2000);
	STM32_TFT_LTDC_microSD_PRINT_JPEG("PC_MAIN/8_16.jpg",10,10,9437);
	HAL_Delay(2000);
	STM32_TFT_LTDC_microSD_PRINT_JPEG("PC_MAIN/12_16.jpg",10,10,11433);
	HAL_Delay(2000);
	STM32_TFT_LTDC_microSD_PRINT_JPEG("PC_MAIN/image01.jpg",10,10,16989);
	HAL_Delay(2000);
	STM32_TFT_LTDC_microSD_PRINT_JPEG("PC_MAIN/image02.jpg",10,10,32406);
	HAL_Delay(2000);
	STM32_TFT_LTDC_microSD_PRINT_JPEG("PC_MAIN/image03.jpg",10,10,26485);
	HAL_Delay(2000);
	STM32_TFT_LTDC_microSD_PRINT_JPEG("PC_MAIN/image04.jpg",10,10,28868);
	HAL_Delay(2000);
	STM32_TFT_LTDC_microSD_PRINT_JPEG("PC_MAIN/image05.jpg",10,10,40477);
	HAL_Delay(2000);
	STM32_TFT_LTDC_microSD_PRINT_JPEG("PC_MAIN/image07.jpg",10,10,58622);
	HAL_Delay(2000);
	STM32_TFT_LTDC_microSD_PRINT_JPEG("PC_SYSTEM/111.jpg",0,0,94157);
	HAL_Delay(1000);

	//STM32_TFT_LTDC_WRITE_FILE_TO_microSD_BMP();

	STM32_TFT_LTDC_microSD_PRINT_JPEG_FULL("PC_MAIN/image10.jpg",136890);
	HAL_Delay(2000);
	STM32_TFT_LTDC_microSD_PRINT_JPEG_FULL("PC_MAIN/image11.jpg",94561);
	HAL_Delay(2000);
	STM32_TFT_LTDC_microSD_PRINT_JPEG_FULL("PC_MAIN/image12.jpg",71626);
	HAL_Delay(2000);
	STM32_TFT_LTDC_microSD_PRINT_JPEG_FULL("PC_MAIN/image13.jpg",193602);
	HAL_Delay(2000);
	STM32_TFT_LTDC_microSD_PRINT_JPEG_FULL("PC_MAIN/image14.jpg",106094);
	HAL_Delay(2000);

	STM32_TFT_LTDC_microSD_PRINT_AVI_NORMAL("PC_MAIN/video3_480_272_mjpeg.avi",0,0);
	HAL_Delay(2000);
	STM32_TFT_LTDC_microSD_PRINT_AVI_NORMAL("PC_MAIN/video2_320_236.avi",0,0);
	HAL_Delay(2000);
	STM32_TFT_LTDC_microSD_PRINT_AVI_WITH_DATA("PC_MAIN/video2_480_272_mjpeg_002.avi",0,0);
	HAL_Delay(2000);

	//STM32_TFT_LTDC_WRITE_FILE_TO_microSD_BMP();
	 */
	/*
	STM32_GUI_PRINT_SOURCE_W25Q(PIC_0);
	HAL_Delay(1000);
	STM32_GUI_PRINT_SOURCE_W25Q(GUI_1);
	HAL_Delay(1000);
	STM32_GUI_PRINT_SOURCE_W25Q(GUI_2);
	HAL_Delay(1000);

	STM32_GUI_PRINT_SOURCE_W25Q(PIC_3);
	HAL_Delay(1000);
	STM32_GUI_PRINT_SOURCE_W25Q(PIC_4);
	HAL_Delay(1000);
	STM32_GUI_PRINT_SOURCE_W25Q(PIC_5);
	HAL_Delay(1000);
	STM32_GUI_PRINT_SOURCE_W25Q(PIC_8);
	HAL_Delay(1000);

	STM32_GUI_PRINT_SOURCE_W25Q(GUI_5);
	HAL_Delay(1000);
	STM32_GUI_PRINT_SOURCE_W25Q(GUI_6);
	HAL_Delay(1000);
	//////////////////////
	STM32_GUI_PRINT_SOURCE_W25Q(PIC_10);
	HAL_Delay(1000);
	STM32_GUI_PRINT_SOURCE_W25Q(GUI_11);
	HAL_Delay(1000);
	////////////////////////////21 pictures for W25Q128JV
	STM32_GUI_PRINT_SOURCE_W25Q(GUI_12);
	HAL_Delay(1000);

	STM32_GUI_PRINT_SOURCE_W25Q(PIC_13);
	HAL_Delay(1000);
	STM32_GUI_PRINT_SOURCE_W25Q(PIC_14);
	HAL_Delay(1000);
	STM32_GUI_PRINT_SOURCE_W25Q(PIC_15);
	HAL_Delay(1000);
	STM32_GUI_PRINT_SOURCE_W25Q(PIC_18);
	HAL_Delay(1000);

	STM32_GUI_PRINT_SOURCE_W25Q(GUI_15);
	HAL_Delay(1000);
	STM32_GUI_PRINT_SOURCE_W25Q(GUI_16);
	HAL_Delay(1000);
	//////////////////////
	STM32_GUI_PRINT_SOURCE_W25Q(PIC_20);
	HAL_Delay(1000);
	STM32_GUI_PRINT_SOURCE_W25Q(GUI_21);
	HAL_Delay(1000);
	STM32_GUI_PRINT_SOURCE_W25Q(GUI_22);
	HAL_Delay(1000);

	STM32_GUI_PRINT_SOURCE_W25Q(PIC_23);
	HAL_Delay(1000);
	STM32_GUI_PRINT_SOURCE_W25Q(PIC_24);
	HAL_Delay(1000);
	STM32_GUI_PRINT_SOURCE_W25Q(PIC_25);
	HAL_Delay(1000);
	STM32_GUI_PRINT_SOURCE_W25Q(PIC_28);
	HAL_Delay(1000);

	STM32_GUI_PRINT_SOURCE_W25Q(GUI_25);
	HAL_Delay(1000);
	STM32_GUI_PRINT_SOURCE_W25Q(GUI_26);
	HAL_Delay(1000);
	//////////////////////
	STM32_GUI_PRINT_SOURCE_W25Q(PIC_30);
	HAL_Delay(1000);
	STM32_GUI_PRINT_SOURCE_W25Q(PIC_31);
	HAL_Delay(1000);
	STM32_GUI_PRINT_SOURCE_W25Q(PIC_32);
	HAL_Delay(1000);
	STM32_GUI_PRINT_SOURCE_W25Q(PIC_33);
	HAL_Delay(1000);
	////////////////////////////43 pictures for W25Q256JV

	STM32_GUI_PRINT_SOURCE_W25Q(PIC_40);
	HAL_Delay(1000);
	STM32_GUI_PRINT_SOURCE_W25Q(GUI_41);
	HAL_Delay(1000);
	STM32_GUI_PRINT_SOURCE_W25Q(GUI_42);
	HAL_Delay(1000);

	STM32_GUI_PRINT_SOURCE_W25Q(PIC_43);
	HAL_Delay(1000);
	STM32_GUI_PRINT_SOURCE_W25Q(PIC_44);
	HAL_Delay(1000);
	STM32_GUI_PRINT_SOURCE_W25Q(PIC_45);
	HAL_Delay(1000);
	STM32_GUI_PRINT_SOURCE_W25Q(PIC_48);
	HAL_Delay(1000);

	STM32_GUI_PRINT_SOURCE_W25Q(GUI_45);
	HAL_Delay(1000);
	STM32_GUI_PRINT_SOURCE_W25Q(GUI_46);
	HAL_Delay(1000);
	//////////////////////
	STM32_GUI_PRINT_SOURCE_W25Q(PIC_50);
	HAL_Delay(1000);
	STM32_GUI_PRINT_SOURCE_W25Q(GUI_51);
	HAL_Delay(1000);
	STM32_GUI_PRINT_SOURCE_W25Q(GUI_52);
	HAL_Delay(1000);

	STM32_GUI_PRINT_SOURCE_W25Q(PIC_53);
	HAL_Delay(1000);
	STM32_GUI_PRINT_SOURCE_W25Q(PIC_54);
	HAL_Delay(1000);
	STM32_GUI_PRINT_SOURCE_W25Q(PIC_55);
	HAL_Delay(1000);
	STM32_GUI_PRINT_SOURCE_W25Q(PIC_58);
	HAL_Delay(1000);

	STM32_GUI_PRINT_SOURCE_W25Q(GUI_55);
	HAL_Delay(1000);
	STM32_GUI_PRINT_SOURCE_W25Q(GUI_56);
	HAL_Delay(1000);
	//////////////////////
	STM32_GUI_PRINT_SOURCE_W25Q(PIC_60);
	HAL_Delay(1000);
	STM32_GUI_PRINT_SOURCE_W25Q(GUI_61);
	HAL_Delay(1000);
	STM32_GUI_PRINT_SOURCE_W25Q(GUI_62);
	HAL_Delay(1000);

	STM32_GUI_PRINT_SOURCE_W25Q(PIC_63);
	HAL_Delay(1000);
	STM32_GUI_PRINT_SOURCE_W25Q(PIC_64);
	HAL_Delay(1000);
	STM32_GUI_PRINT_SOURCE_W25Q(PIC_65);
	HAL_Delay(1000);
	STM32_GUI_PRINT_SOURCE_W25Q(PIC_68);
	HAL_Delay(1000);

	STM32_GUI_PRINT_SOURCE_W25Q(GUI_65);
	HAL_Delay(1000);
	STM32_GUI_PRINT_SOURCE_W25Q(GUI_66);
	HAL_Delay(1000);
	//////////////////////
	STM32_GUI_PRINT_SOURCE_W25Q(PIC_70);
	HAL_Delay(1000);
	STM32_GUI_PRINT_SOURCE_W25Q(PIC_71);
	HAL_Delay(1000);
	STM32_GUI_PRINT_SOURCE_W25Q(PIC_72);
	HAL_Delay(1000);
	STM32_GUI_PRINT_SOURCE_W25Q(PIC_73);
	HAL_Delay(1000);
	STM32_GUI_PRINT_SOURCE_W25Q(PIC_74);
	HAL_Delay(1000);*/
	////////////////////////////87 pictures for W25Q512JV

	STM32_UART_CONTROL_WRITE_POL_STRING("\rInitial complete");
	//STM32_SDRAM_TEST();
	HAL_Delay(1000);
	//STM32_SDRAM_TEST2();
	//STM32_TFT_LTDC_microSD_PRINT_JPEG_new("PC_SYSTEM/111.jpg",0,0,94157);
	//for(int i=0;i<2;i++)
	//{
		STM32_TFT_LTDC_microSD_PRINT_JPEG("PC_MAIN/image10.jpg",0,0,136890);
		HAL_Delay(2000);
		STM32_TFT_LTDC_microSD_PRINT_JPEG("PC_MAIN/image11.jpg",0,0,94561);
		HAL_Delay(2000);
		/*
		STM32_TFT_LTDC_microSD_PRINT_JPEG("PC_MAIN/image12.jpg",0,0,106094);
		HAL_Delay(2000);
		STM32_TFT_LTDC_microSD_PRINT_JPEG("PC_SYSTEM/111.jpg",0,0,94157);
		HAL_Delay(2000);
		STM32_TFT_LTDC_microSD_PRINT_JPEG("PC_MAIN/image.jpg",30,10,13905);
		HAL_Delay(2000);
		STM32_TFT_LTDC_microSD_PRINT_JPEG("PC_MAIN/240x320-HD-2.jpg",10,10,27217);
		HAL_Delay(2000);
		STM32_TFT_LTDC_microSD_PRINT_JPEG("PC_MAIN/house.jpg",10,10,29410);
		HAL_Delay(2000);
		STM32_TFT_LTDC_microSD_PRINT_JPEG("PC_MAIN/scr19-41-52.jpg",10,10,40945);
		HAL_Delay(2000);
		STM32_TFT_LTDC_microSD_PRINT_JPEG("PC_MAIN/1_16.jpg",10,10,10498);
		HAL_Delay(2000);
		STM32_TFT_LTDC_microSD_PRINT_JPEG("PC_MAIN/8_16.jpg",10,10,9437);
		HAL_Delay(2000);
		STM32_TFT_LTDC_microSD_PRINT_JPEG("PC_MAIN/12_16.jpg",10,10,11433);
		HAL_Delay(2000);
		STM32_TFT_LTDC_microSD_PRINT_JPEG("PC_MAIN/image01.jpg",10,10,16989);
		HAL_Delay(2000);
		STM32_TFT_LTDC_microSD_PRINT_BMP("PC_SYSTEM/butterfly-flower-wallpaper-800x480.bmp",0,0,768000);
		HAL_Delay(2000);
		STM32_TFT_LTDC_microSD_PRINT_BMP("PC_SYSTEM/kovalam-beach-800x480.bmp",0,0,768000);
		HAL_Delay(2000);
		STM32_TFT_LTDC_microSD_PRINT_BMP("PC_SYSTEM/nokia-n900-800x480-wallpaper-2169.bmp",0,0,768000);
		HAL_Delay(2000);
	//}
*/
	//STM32_TFT_LTDC_microSD_PRINT_JPEG("PC_MAIN/image10.jpg",0,0,136890);
	//HAL_Delay(2000);

	//STM32_TFT_LTDC_microSD_PRINT_AVI_NORMAL("PC_MAIN/Disturbed - The Light [Official Music Video]_mjpeg_002.avi",0,0);
	//STM32_TFT_LTDC_microSD_PRINT_AVI_NORMAL("PC_MAIN/2.avi",0,0); <-BEST MOVIE SIZE
	//STM32_TFT_LTDC_microSD_PRINT_AVI_WITH_DATA("PC_MAIN/Disturbed - The Light [Official Music Video]_mjpeg_002.avi",0,0);

	//f_open(&SDFile,"PC_SYSTEM/butterfly-flower-wallpaper-800x480.bmp",FA_READ);
	//f_lseek(&SDFile,70);
	//f_read(&SDFile,0xD0200000,768000,0);
	//f_close(&SDFile);	//Close the file object

	//STM32_TFT_LTDC_microSD_SAVE_BMP_IN_SDRAM("PC_SYSTEM/butterfly-flower-wallpaper-800x480.bmp",sdram_buffer_pic_1,768000);
	//STM32_TFT_LTDC_microSD_SAVE_BMP_IN_SDRAM("PC_SYSTEM/kovalam-beach-800x480.bmp",				sdram_buffer_pic_2,768000);
	//STM32_TFT_LTDC_microSD_SAVE_BMP_IN_SDRAM("PC_SYSTEM/nokia-n900-800x480-wallpaper-2169.bmp",	sdram_buffer_pic_3,768000);
	//HAL_Delay(5000);
	//STM32_TFT_LTDC_INTERNAL_FLASH_PRINT_BMP_565(sdram_buffer_pic_1,0,0,800,480);
	//HAL_Delay(2000);
	//STM32_TFT_LTDC_INTERNAL_FLASH_PRINT_BMP_565(sdram_buffer_pic_2,0,0,800,480);
	//HAL_Delay(2000);
	//STM32_TFT_LTDC_INTERNAL_FLASH_PRINT_BMP_565(sdram_buffer_pic_3,0,0,800,480);
	//HAL_Delay(2000);
}
