//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                            	   STM32   -   SYSTEM MAIN PROGRAM                                         	//
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_SYSTEM_MAIN_PROGRAM(void);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_SYSTEM_MAIN_PROGRAM(void)
{
	unsigned char data[3];
	unsigned int x,y;
	unsigned *p;
	unsigned long address;

	STM32_UART_CONTROL_WRITE_POL_STRING("\rMain program");

	while(1)
	{
		//MX_TouchGFX_Process();

		//USB
	    MX_USB_HOST_Process();
	    HID_MenuProcess();

	    //UART KEY
	    STM32_UART_CONTROL_READ_KEY_MAIN_PROGRAM();
		switch(uart_buffer[0])
		{
			case 'a':	STM32_microSD_INITIAL();				break;
			case 'b':	STM32_microSD_UNINITIAL();				break;
			case 'c': 	STM32_microSD_READ_DESCRIPTION_DATA();	break;
			case 'd': 	STM32_microSD_FATFS_READ_CARD_LABEL();	break;
			case 'e': 	STM32_microSD_FATFS_SET_CARD_LABEL();	break;
			case 'z':	STM32_GUI_PROGRAM();					break;
			case 'g':
				STM32_microSD_FATFS_FILES_BROWSER_WITH_PROPERTIES(microSD_scan_MAIN_folder);
				break;
			case 'h':
				STM32_microSD_FATFS_FILES_BROWSER_WITH_PROPERTIES(microSD_scan_BACKUP_folder);
				break;
			case 'i':
				STM32_microSD_FATFS_FILES_BROWSER_WITH_PROPERTIES(microSD_scan_DELETED_FILES_folder);
				break;
			case 'j':
				STM32_microSD_FATFS_FILES_BROWSER_LIST(5,microSD_scan_MAIN_folder);
				break;
			case 'k':
				STM32_microSD_FATFS_FILES_BROWSER_LIST(5,microSD_scan_BACKUP_folder);
				break;
			case 'l':
				STM32_microSD_FATFS_FILES_BROWSER_LIST(5,microSD_scan_DELETED_FILES_folder);
				break;
				//Read a file directly - the fast way:
			case 'm':
				STM32_microSD_FATFS_READ_FILE_WITH_UART("PC_MAIN/F_BIG_T2.txt",227579);
				break;
				//Create a new file to write in it:
			case 'n':
				//STM32_microSD_FATFS_WRITE_TO_FILE(microSD_scan_MAIN_folder,microSD_write_to_file_new);
				break;
			case 'o':
				STM32_TFT_LTDC_microSD_PRINT_AVI_NORMAL("PC_MAIN/Disturbed - Bad Man [Official Music Video]_mjpeg_003.avi",0,0);
				//STM32_TFT_LTDC_microSD_PRINT_BMP("PC_SYSTEM/61BUF5JcKyL.bmp",0,0);
				//HAL_Delay(2000);
				//STM32_TFT_LTDC_microSD_PRINT_BMP("PC_SYSTEM/butterfly-flower-wallpaper-800x480.bmp",0,0);
				//HAL_Delay(2000);
				//STM32_TFT_LTDC_microSD_PRINT_BMP("PC_SYSTEM/kovalam-beach-800x480.bmp",0,0);
				//HAL_Delay(2000);
				//STM32_TFT_LTDC_microSD_PRINT_BMP("PC_SYSTEM/nokia-n900-800x480-wallpaper-2169.bmp",0,0);
				//HAL_Delay(2000);
				//STM32_TFT_LTDC_microSD_PRINT_JPEG("PC_SYSTEM/111.jpg",0,0,94157);
				//HAL_Delay(2000);
				//STM32_TFT_LTDC_microSD_PRINT_AVI_WITH_DATA("PC_MAIN/Disturbed - The Light [Official Music Video]_mjpeg_002.avi",0,0);
				break;
			case 'p':	STM32_GT911_POINTER_SETTINGS();			break;
			case 'q':	STM32_GT911_POINTER_FLASHES();			break;
			case 'r':
				STM32_TFT_LTDC_microSD_PRINT_JPEG("PC_MAIN/image10.jpg",0,0,136890);
				HAL_Delay(2000);
				STM32_TFT_LTDC_microSD_PRINT_JPEG("PC_MAIN/image11.jpg",0,0,94561);
				HAL_Delay(2000);
				STM32_TFT_LTDC_microSD_PRINT_JPEG("PC_MAIN/image14.jpg",0,0,106094);
				break;
			case 's':
				BSP_LCD_SelectLayer(0);
			  /* Clear the LCD Foreground layer */
			  BSP_LCD_SetLayerVisible(0, DISABLE);
			  /* Set Foreground Layer */
			  BSP_LCD_SelectLayer(1);
			  BSP_LCD_SetLayerVisible(1, ENABLE);
			  Paint_Clear(BLACK);
			  HAL_Delay(2000);
			  Paint_Clear(RED);
			  HAL_Delay(2000);
			  Paint_Clear(GREEN);
			  HAL_Delay(2000);
			  break;
		}
		uart_buffer[0]=0;
	}





	//Paint_SetMirroring(MIRROR_VERTICAL);

	STM32_GT911_POINTER_INITIAL();
	while(1)
	{
		STM32_GUI_MAIN();
	}

	while(1)
	{
		STM32_UART_CONTROL_READ_POL(1);
		switch(uart_buffer[0])
		{
			case 'a':	//STM32_SYSTEM_TEST_ALL();
				STM32_microSD_FATFS_FILES_BROWSER_WITH_PROPERTIES(microSD_scan_MAIN_folder);
				break;
			case 'b':
				//STM32_FREE_DRAW_MAIN();
				//STM32_TFT_LTDC_WRITE_FILE_TO_microSD_BMP();
				break;

			case 'c':	STM32_microSD_INITIAL();				break;
			case 'd':	STM32_microSD_UNINITIAL();				break;
			case 'e': 	STM32_microSD_READ_DESCRIPTION_DATA();	break;
			case 'f': 	STM32_microSD_FATFS_READ_CARD_LABEL();	break;
			case 'g': 	STM32_microSD_FATFS_SET_CARD_LABEL();	break;

			case '0':
				//STM32_TFT_LTDC_microSD_PRINT_BMP("PC_MAIN/200.bmp",0,0);
				time_hour		=17;
				time_minutes	=30;
				time_seconds	=10;
				date_dayweek	=1;
				date_day		=28;
				date_month		=3;
				date_year		=21;
				STM32_TFT_LTDC_PRINT_TIME(100,50,&Font8,LCD_COLOR_ORANGE,LCD_COLOR_MAGENTA);
				STM32_TFT_LTDC_PRINT_DATE(400,50,&Font8,LCD_COLOR_ORANGE,LCD_COLOR_MAGENTA);
				STM32_TFT_LTDC_PRINT_TIME(100,100,&Font12,LCD_COLOR_ORANGE,LCD_COLOR_MAGENTA);
				STM32_TFT_LTDC_PRINT_DATE(400,100,&Font12,LCD_COLOR_ORANGE,LCD_COLOR_MAGENTA);
				STM32_TFT_LTDC_PRINT_TIME(100,150,&Font16,LCD_COLOR_ORANGE,LCD_COLOR_MAGENTA);
				STM32_TFT_LTDC_PRINT_DATE(400,150,&Font16,LCD_COLOR_ORANGE,LCD_COLOR_MAGENTA);
				STM32_TFT_LTDC_PRINT_TIME(100,200,&Font20,LCD_COLOR_ORANGE,LCD_COLOR_MAGENTA);
				STM32_TFT_LTDC_PRINT_DATE(400,200,&Font20,LCD_COLOR_ORANGE,LCD_COLOR_MAGENTA);
				STM32_TFT_LTDC_PRINT_TIME(100,250,&Font24,LCD_COLOR_ORANGE,LCD_COLOR_MAGENTA);
				STM32_TFT_LTDC_PRINT_DATE(400,250,&Font24,LCD_COLOR_ORANGE,LCD_COLOR_MAGENTA);
				break;
			case '1':
				/*STM32_TFT_LTDC_microSD_PRINT_BMP("PC_SYSTEM/61BUF5JcKyL.bmp",0,0);
				break;
			case '2':
				STM32_TFT_LTDC_microSD_PRINT_BMP("PC_SYSTEM/nokia-n900-800x480-wallpaper-2169.bmp",0,0);
				break;
			case '3':
				STM32_TFT_LTDC_microSD_PRINT_BMP("PC_SYSTEM/kovalam-beach-800x480.bmp",0,0);
				break;
			case '4':
				STM32_TFT_LTDC_microSD_PRINT_BMP("PC_SYSTEM/butterfly-flower-wallpaper-800x480.bmp",0,0);
				break;
			case '5':
				STM32_TFT_LTDC_microSD_PRINT_BMP("PC_SYSTEM/gui_3.bmp",0,0);
				break;
			case '6':
				STM32_TFT_LTDC_microSD_PRINT_BMP("PC_SYSTEM/gui_4.bmp",0,0);
				break;
			case '7':
				STM32_TFT_LTDC_microSD_PRINT_BMP("PC_SYSTEM/gui_6.bmp",0,0);
				break;
			case '8':
				STM32_TFT_LTDC_microSD_PRINT_BMP("PC_SYSTEM/gui_1.bmp",0,0);
				break;
			case '9':
				STM32_TFT_LTDC_microSD_PRINT_BMP("PC_SYSTEM/gui_2.bmp",0,0);
				break;
			case 'h':
				STM32_TFT_LTDC_microSD_PRINT_BMP("PC_MAIN/4-ltdc.bmp",0,0);*/
				break;
			case 'i':
				//STM32_TFT_LTDC_microSD_PRINT_BMP("PC_MAIN/5-ltdc.bmp");
				/*STM32_TFT_LTDC_microSD_PRINT_BMP("PC_MAIN/Picture_save_0000.bmp",0,0);
				HAL_Delay(1000);
				STM32_TFT_LTDC_microSD_PRINT_BMP("PC_MAIN/Picture_save_0001.bmp",0,0);
				HAL_Delay(1000);
				STM32_TFT_LTDC_microSD_PRINT_BMP("PC_MAIN/Picture_save_0002.bmp",0,0);
				HAL_Delay(1000);
				STM32_TFT_LTDC_microSD_PRINT_BMP("PC_MAIN/Picture_save_0003.bmp",0,0);
				HAL_Delay(1000);
				STM32_TFT_LTDC_microSD_PRINT_BMP("PC_MAIN/Picture_save_0004.bmp",0,0);
				HAL_Delay(1000);
				STM32_TFT_LTDC_microSD_PRINT_BMP("PC_MAIN/Picture_save_0005.bmp",0,0);
				HAL_Delay(1000);
				STM32_TFT_LTDC_microSD_PRINT_BMP("PC_MAIN/Picture_save_0006.bmp",0,0);
				HAL_Delay(1000);
				STM32_TFT_LTDC_microSD_PRINT_BMP("PC_MAIN/Picture_save_0007.bmp",0,0);
				HAL_Delay(1000);
				STM32_TFT_LTDC_microSD_PRINT_BMP("PC_MAIN/Picture_save_0008.bmp",0,0);
				HAL_Delay(1000);
				STM32_TFT_LTDC_microSD_PRINT_BMP("PC_MAIN/Picture_save_0009.bmp",0,0);
				HAL_Delay(1000);
				STM32_TFT_LTDC_microSD_PRINT_BMP("PC_MAIN/Picture_save_0010.bmp",0,0);
				HAL_Delay(1000);
				STM32_TFT_LTDC_microSD_PRINT_BMP("PC_MAIN/Picture_save_0011.bmp",0,0);
				HAL_Delay(1000);
				STM32_TFT_LTDC_microSD_PRINT_BMP("PC_MAIN/Picture_save_0012.bmp",0,0);*/
				break;

			case 'j':	Paint_DrawImage(test, 0, 0, 800, 480);
				break;
			case 'k':
				STM32_TFT_LTDC_WRITE_FILE_TO_microSD_BMP();
				break;
			case 'l':
				//STM32_TFT_LTDC_microSD_PRINT_JPEG_test("PC_MAIN/201_1.jpg");
				//STM32_TFT_LTDC_microSD_PRINT_JPEG_test_new();
				//DMA2D_FillRect(LCD_COLOR_BLUE, 0, 0,800,480);
				//Paint_DrawImage_new(test, 0, 0, 800, 480);

				//STM32_TFT_LTDC_COLOR_DISPLAY(LCD_COLOR_YELLOW);
				//STM32_TFT_LTDC_INTERNAL_FLASH_PRINT_BMP(test, 0, 0, 800, 480);
				//STM32_TFT_LTDC_microSD_PRINT_JPEG_new("PC_MAIN/image.jpg",13905);
				x=240;
				y=320;
				STM32_TFT_LTDC_INTERNAL_FLASH_PRINT_BMP_565(test,10,10,x,y);
				HAL_Delay(1000);
				x=320;
				y=240;
				STM32_TFT_LTDC_INTERNAL_FLASH_PRINT_BMP_565(test_2,40,20,x,y);
				HAL_Delay(1000);
				x=240;
				y=320;
				STM32_TFT_LTDC_INTERNAL_FLASH_PRINT_BMP_565(test_3,70,30,x,y);
				break;
			case 'm':
				//DMA2D_DrawImage(test,0,0,800,480);
				STM32_TFT_LTDC_COLOR_DISPLAY(LCD_COLOR_RED);
				break;
			case 'n':
				//DMA2D_DrawImage(test,0,0,800,480);
				STM32_TFT_LTDC_COLOR_DISPLAY(LCD_COLOR_GREEN);
				break;
			//case 'o':
				//x=320;
				//y=240;
				//STM32_TFT_LTDC_INTERNAL_FLASH_PRINT_BMP_888(test_4,0,0,x,y);
				//HAL_Delay(1000);
				//STM32_TFT_LTDC_INTERNAL_FLASH_PRINT_BMP_888(test_4,30,30,x,y);
				//HAL_Delay(1000);
				//STM32_TFT_LTDC_INTERNAL_FLASH_PRINT_BMP_888(test_4,70,20,x,y);
				//break;
			case 'p':
				//STM32_TFT_LTDC_microSD_PRINT_JPEG("PC_MAIN/201_1.jpg",85577);
				//for(x=0;x<30;x++)
				//{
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
					//STM32_TFT_LTDC_microSD_PRINT_JPEG("PC_MAIN/image10.jpg",10,10,136890);
					//HAL_Delay(2000);
				//}
				break;
			//case 'q':
				//STM32_TFT_LTDC_microSD_PRINT_JPEG_FULL("PC_MAIN/image10.jpg",0,0,136890);
				//HAL_Delay(2000);
				//STM32_TFT_LTDC_microSD_PRINT_JPEG_FULL("PC_MAIN/image11.jpg",0,0,94561);
				//HAL_Delay(2000);
				//STM32_TFT_LTDC_microSD_PRINT_JPEG_FULL("PC_MAIN/image12.jpg",0,0,71626);
				//HAL_Delay(2000);
				//STM32_TFT_LTDC_microSD_PRINT_JPEG_FULL("PC_MAIN/image13.jpg",0,0,193602);
				//HAL_Delay(2000);
				//STM32_TFT_LTDC_microSD_PRINT_JPEG_FULL("PC_MAIN/image14.jpg",0,0,106094);
				//HAL_Delay(2000);
				//break;
			case 't':
				//STM32_TFT_LTDC_microSD_PRINT_AVI("PC_MAIN/video3_480_272_mjpeg.avi",0,0);
				//STM32_TFT_LTDC_microSD_PRINT_JPEG("PC_MAIN/FastLaners-512x384-11.jpg",0,0,94157);
				//PIC_9;
				for(x=0;x<30;x++)
				{
					Paint_DrawRectangle(x,10,x+50,60,LCD_COLOR_GREEN,DRAW_FILL_FULL,DOT_PIXEL_1X1);
					STM32_TFT_LTDC_microSD_PRINT_JPEG("PC_SYSTEM/arrow-back-icon.jpg",x,10   ,7378);
					HAL_Delay(10);
				}
				for(x=0;x<30;x++)
				{
					Paint_DrawRectangle(x,70,x+50,120,LCD_COLOR_GREEN,DRAW_FILL_FULL,DOT_PIXEL_1X1);
					STM32_TFT_LTDC_microSD_PRINT_JPEG("PC_SYSTEM/donate2.jpg"        ,x,70  ,6233);
					HAL_Delay(10);
				}
				for(x=160;x>130;x--)
				{
					Paint_DrawRectangle(x,10,x-50,60,LCD_COLOR_GREEN,DRAW_FILL_FULL,DOT_PIXEL_1X1);
					STM32_TFT_LTDC_microSD_PRINT_JPEG("PC_SYSTEM/home-movies-2.jpg"  ,x,10   ,6287);
					HAL_Delay(10);
				}
				for(x=160;x>130;x--)
				{
					Paint_DrawRectangle(x,70,x-50,120,LCD_COLOR_GREEN,DRAW_FILL_FULL,DOT_PIXEL_1X1);
					STM32_TFT_LTDC_microSD_PRINT_JPEG("PC_SYSTEM/images.jpg"         ,x,70  ,6955);
					HAL_Delay(10);
				}
				break;
			case 'u':
				//STM32_TFT_LTDC_microSD_PRINT_AVI_NORMAL("PC_MAIN/video1_480_272_mjpeg.avi",0,0);
				//STM32_TFT_LTDC_microSD_PRINT_AVI("PC_MAIN/BehindTheDemo.avi",0,0);
				STM32_TFT_LTDC_microSD_PRINT_AVI_NORMAL("PC_MAIN/video2_480_272_mjpeg_002.avi",0,0);
				break;
			case 'o':
				//STM32_TFT_LTDC_microSD_PRINT_AVI("PC_MAIN/video2_320_236.avi",0,0);
				//STM32_TFT_LTDC_microSD_PRINT_AVI_WITH_DATA("PC_MAIN/video2_480_272_mjpeg_002.avi",0,0);
				//STM32_W25Q128FV_test1();
				STM32_GUI_PROGRAM();
				break;
			case 'q':
				STM32_TFT_LTDC_microSD_PRINT_AVI_NORMAL("PC_MAIN/Plane_240x200.avi",0,0);
				//STM32_TFT_LTDC_microSD_PRINT_AVI("PC_MAIN/Plane_480x272.avi",0,0);
				//STM32_TFT_LTDC_microSD_PRINT_AVI("PC_MAIN/NycTraffic.avi",0,0);
				//STM32_TFT_LTDC_microSD_PRINT_AVI("PC_MAIN/video0_640_480.avi",0,0);
				//STM32_TFT_LTDC_microSD_PRINT_AVI("PC_MAIN/Plane_480x272.avi",0,0);
				//STM32_TFT_LTDC_microSD_PRINT_AVI_NORMAL("PC_MAIN/Plane_640x480_mjpeg.avi",0,0);
				//STM32_W25Q128FV_MEMORY_MAP_SET_MODE();
				break;
			case 'r':
				//STM32_TFT_LTDC_microSD_PRINT_AVI("PC_MAIN/video0_480_272_mjpeg_001.avi",0,0);
				//STM32_TFT_LTDC_microSD_PRINT_AVI_NORMAL("PC_MAIN/Disturbed - What Are You Waiting For [Official Lyric Video]_mjpeg_003.avi",0,0);
				//STM32_TFT_LTDC_microSD_PRINT_AVI_NORMAL("PC_MAIN/Eminem - Till I Collapse [HD]_mjpeg.avi",0,0);
				//STM32_W25Q128FV_ENTER_LOW_POWER_MODE();
				//STM32_W25Q128FV_test2();
				STM32_W25Q128FV_READ_BMP(0);
				//touch_x_m=0;
				//touch_y_m=0;
				x=0;
				//do
				//{
				//	if((touch_x_m>500 && touch_x_m<600) && (touch_y_m>200 && touch_y_m<300))
				//	{
				//		x=1;
				//	}
				//}
				while(x==0);
				STM32_TFT_LTDC_COLOR_DISPLAY(LCD_COLOR_BLUE);
				HAL_Delay(100);
				//touch_x_m=0;
				//touch_y_m=0;
				x=0;
				//do
				//{
				//	if((touch_x_m>500 && touch_x_m<600) && (touch_y_m>200 && touch_y_m<300))
				//	{
				//		x=1;
				//	}
				//}
				while(x==0);
				STM32_TFT_LTDC_COLOR_DISPLAY(LCD_COLOR_ORANGE);
				HAL_Delay(100);
				//touch_x_m=0;
				//touch_y_m=0;
				x=0;
				//do
				//{
				//	if((touch_x_m>500 && touch_x_m<600) && (touch_y_m>200 && touch_y_m<300))
				//	{
				//		x=1;
				//	}
				//}
				while(x==0);
				STM32_W25Q128FV_READ_BMP(0);
				break;
			case 's':
				//STM32_TFT_LTDC_microSD_PRINT_AVI("PC_MAIN/BehindTheDemo.avi",0,0);
				//STM32_TFT_LTDC_microSD_PRINT_AVI_NORMAL("PC_MAIN/video3_640_480_mjpeg.avi",0,0);
				//STM32_TFT_LTDC_microSD_PRINT_AVI_WITH_DATA("PC_MAIN/Eminem - Till I Collapse [HD]_mjpeg.avi",0,0);
				//STM32_W25Q128FV_EXIT_LOW_POWER_MODE();
				//STM32_TFT_LTDC_microSD_PRINT_JPEG_FULL("PC_MAIN/image10.jpg",136890);
				//STM32_W25Q128FV_ERASE(W25Q128FV_ERASE_CHIP,0);
				//STM32_W25Q128FV_TEST_SECTOR_ReadEraseReadWrite();
				//PIC_0;	HAL_Delay(1000);
				//PIC_1;	HAL_Delay(1000);
				//PIC_2;	HAL_Delay(1000);
				//PIC_3;	HAL_Delay(1000);
				//PIC_4;	HAL_Delay(1000);
				//PIC_5;	HAL_Delay(1000);
				//PIC_8;	HAL_Delay(1000);
				break;
			case 'v':
				//STM32_TFT_LTDC_microSD_PRINT_AVI_WITH_DATA("PC_MAIN/Disturbed - The Light [Official Music Video]_mjpeg_002.avi",0,0);
				//STM32_W25Q128FV_test2();
				//STM32_W25Q128FV_TEST_SECTOR_Read1wire();
				//STM32_W25Q128FV_TEST_SECTOR_Read4wires();
				//STM32_W25Q128FV_TEST_SECTOR_MemorymapRead();
				//STM32_TFT_LTDC_microSD_PRINT_BMP("PC_SYSTEM/61BUF5JcKyL.bmp",0,0);
				HAL_Delay(2000);
				//STM32_TFT_LTDC_microSD_PRINT_BMP("PC_SYSTEM/butterfly-flower-wallpaper-800x480.bmp",0,0);
				HAL_Delay(2000);
				//STM32_TFT_LTDC_microSD_PRINT_BMP("PC_SYSTEM/kovalam-beach-800x480.bmp",0,0);
				HAL_Delay(2000);
				//STM32_TFT_LTDC_microSD_PRINT_BMP("PC_SYSTEM/nokia-n900-800x480-wallpaper-2169.bmp",0,0);
				HAL_Delay(2000);
				STM32_TFT_LTDC_microSD_PRINT_JPEG("PC_SYSTEM/111.jpg",0,0,94157);
				break;
			case 'z':
				Paint_SetRotate(0);
				Paint_DrawImage(0x90000000, 0, 0, 800, 480);
				Paint_SetRotate(180);
				Paint_DrawImage(0x90000000, 0, 0, 800, 480);
				break;
		}
	}
}
