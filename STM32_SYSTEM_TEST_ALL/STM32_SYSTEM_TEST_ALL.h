//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                            		STM32   -   SYSTEM TEST ALL                                         	//
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_SYSTEM_TEST_ALL(void);
void STM32_SYSTEM_TEST_NEXT(void);
void STM32_SYSTEM_TEST_1_UART(void);
void STM32_SYSTEM_TEST_2_SPECIAL_FUNCTIONS(void);
void STM32_SYSTEM_TEST_3_CPU_FUNCTIONS(void);
void STM32_SYSTEM_TEST_4_SDRAM(void);
void STM32_SYSTEM_TEST_5_LTDC(void);
void STM32_SYSTEM_TEST_6_POINTER(void);
void STM32_SYSTEM_TEST_7_FREE_DRAW(void);
void STM32_SYSTEM_TEST_8_microSD(void);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_SYSTEM_TEST_ALL(void)
{
	HAL_Delay(100);

	STM32_UART_CONTROL_WRITE_POL_STRING("\r***************************************");
	STM32_UART_CONTROL_WRITE_POL_STRING("\r**    STM32H7 PC - SYSTEM_TEST_ALL   **");
	STM32_UART_CONTROL_WRITE_POL_STRING("\r***************************************");

	STM32_SYSTEM_TEST_1_UART();						STM32_SYSTEM_TEST_NEXT();
	STM32_SYSTEM_TEST_2_SPECIAL_FUNCTIONS();		STM32_SYSTEM_TEST_NEXT();
	STM32_SYSTEM_TEST_3_CPU_FUNCTIONS();			STM32_SYSTEM_TEST_NEXT();
	STM32_SYSTEM_TEST_4_SDRAM();					STM32_SYSTEM_TEST_NEXT();
	STM32_SYSTEM_TEST_5_LTDC();						STM32_SYSTEM_TEST_NEXT();
	STM32_SYSTEM_TEST_6_POINTER();					STM32_SYSTEM_TEST_NEXT();
	STM32_SYSTEM_TEST_7_FREE_DRAW();				STM32_SYSTEM_TEST_NEXT();
	STM32_SYSTEM_TEST_8_microSD();					STM32_SYSTEM_TEST_NEXT();




	STM32_UART_CONTROL_WRITE_POL_STRING("\rTEST ALL COMPLETE");
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_SYSTEM_TEST_NEXT(void)
{
	do
	{
		STM32_UART_CONTROL_READ_POL(1);
	}
	while(uart_buffer[0]!='N');
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_SYSTEM_TEST_1_UART(void)
{
	unsigned long ul;
	signed long sl;
	signed long long sll;
	float f;

	STM32_UART_CONTROL_WRITE_POL_STRING("\r1. UART");
	UART_SIGN_BELL;
	HAL_Delay(1000);
	UART_SIGN_BELL;
	HAL_Delay(1000);
	UART_SIGN_BELL;
	HAL_Delay(1000);
	UART_SIGN_DELETE_ONE_CHAR;
	UART_SIGN_CLEAR_SCREEN;
	UART_SIGN_TAB;
	UART_SIGN_NEXT_LINE;
	uart_buffer[0]='A';uart_buffer[1]='B';uart_buffer[2]='C';uart_buffer[3]='D';uart_buffer[4]='E';
	STM32_UART_CONTROL_WRITE_POL_WITH_SIZE(uart_buffer,5);
	sll=0;
	UART_SIGN_NEXT_LINE;
	STM32_UART_CONTROL_WRITE_NORMAL_NUMBER(sll);
	sll=123456789123;
	UART_SIGN_NEXT_LINE;
	STM32_UART_CONTROL_WRITE_NORMAL_NUMBER(sll);
	sl=214748;
	UART_SIGN_NEXT_LINE;
	STM32_UART_CONTROL_WRITE_POSITIVE_AND_NEGETIVE_NUMBER(sl);
	sl=2147483650;
	UART_SIGN_NEXT_LINE;
	STM32_UART_CONTROL_WRITE_POSITIVE_AND_NEGETIVE_NUMBER(sl);
	f=1234.56;
	UART_SIGN_NEXT_LINE;
	STM32_UART_CONTROL_WRITE_FLOAT_NUMBER(f);
	ul=12345;
	UART_SIGN_NEXT_LINE;
	STM32_UART_CONTROL_CONVERT_NUMBER_TO_HEX_OR_BCD(ul,4);
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_SYSTEM_TEST_2_SPECIAL_FUNCTIONS(void)
{
	signed int si[10];
	signed long sl;
	float f;

	STM32_UART_CONTROL_WRITE_POL_STRING("\r2. SPECIAL FUNCTIONS");
	f=1234.56;
	UART_SIGN_NEXT_LINE;
	STM32_CONVERT_FLOAT_TO_STRING(f,4,2);
	STM32_UART_CONTROL_WRITE_POL_STRING(convert_float_to_string_buffer);
	si[0]=3535;si[1]=758;si[2]=8329;si[3]=5967;si[4]=46546;
	sl=STM32_MAKE_AVERAGE(si,5);
	UART_SIGN_NEXT_LINE;
	STM32_UART_CONTROL_WRITE_NORMAL_NUMBER(sl);
	si[0]=324;
	UART_SIGN_NEXT_LINE;
	si[0]=STM32_READ_NUMBER_AS_POSIVE_OR_NEGETIVE(si[0]);
	STM32_UART_CONTROL_WRITE_POSITIVE_AND_NEGETIVE_NUMBER(si[0]);
	si[0]=46754;
	UART_SIGN_NEXT_LINE;
	si[0]=STM32_READ_NUMBER_AS_POSIVE_OR_NEGETIVE(si[0]);
	STM32_UART_CONTROL_WRITE_POSITIVE_AND_NEGETIVE_NUMBER(si[0]);
	UART_SIGN_NEXT_LINE;
	STM32_CALCULATE_PERCENTAGE(120,1200);
	STM32_UART_CONTROL_WRITE_NORMAL_NUMBER(precentage_calculation_data);
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_SYSTEM_TEST_3_CPU_FUNCTIONS(void)
{
	unsigned long ul;

	STM32_UART_CONTROL_WRITE_POL_STRING("\r3. CPU FUNCTIONS");
	STM32_CPU_READ_DEVICE_ID();
	STM32_CPU_READ_FLASH_SIZE();
	STM32_CPU_READ_PACKAGE_TYPE();
	STM32_CPU_READ_DEVICE_SIGNATURE();
	STM32_CPU_READ_DEVICE_REVISION();
	RNG_START;
	HAL_Delay(100);
	ul=STM32_RNG_READ_NUMBER();
	UART_SIGN_NEXT_LINE;
	STM32_UART_CONTROL_WRITE_NORMAL_NUMBER(ul);
	HAL_Delay(1000);
	ul=STM32_RNG_READ_NUMBER();
	UART_SIGN_NEXT_LINE;
	STM32_UART_CONTROL_WRITE_NORMAL_NUMBER(ul);
	HAL_Delay(1000);
	ul=STM32_RNG_READ_NUMBER();
	UART_SIGN_NEXT_LINE;
	STM32_UART_CONTROL_WRITE_NORMAL_NUMBER(ul);
	RNG_STOP;
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_SYSTEM_TEST_4_SDRAM(void)
{
	STM32_UART_CONTROL_WRITE_POL_STRING("\r4. SDRAM");
	STM32_SDRAM_TEST();
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_SYSTEM_TEST_5_LTDC(void)
{
	unsigned char uc;
	unsigned long ul;

	STM32_UART_CONTROL_WRITE_POL_STRING("\r5. LTDC");
	Paint_Clear(LCD_COLOR_BLUE);			HAL_Delay(500);
	Paint_Clear(LCD_COLOR_GREEN);			HAL_Delay(500);
	Paint_Clear(LCD_COLOR_RED);				HAL_Delay(500);
	Paint_Clear(LCD_COLOR_CYAN);			HAL_Delay(500);
	Paint_Clear(LCD_COLOR_MAGENTA);			HAL_Delay(500);
	Paint_Clear(LCD_COLOR_YELLOW);			HAL_Delay(500);
	Paint_Clear(LCD_COLOR_LIGHTBLUE);		HAL_Delay(500);
	Paint_Clear(LCD_COLOR_LIGHTGREEN);		HAL_Delay(500);
	Paint_Clear(LCD_COLOR_LIGHTRED);		HAL_Delay(500);
	Paint_Clear(LCD_COLOR_LIGHTCYAN);		HAL_Delay(500);
	Paint_Clear(LCD_COLOR_LIGHTMAGENTA);	HAL_Delay(500);
	Paint_Clear(LCD_COLOR_LIGHTYELLOW);		HAL_Delay(500);
	Paint_Clear(LCD_COLOR_DARKBLUE);		HAL_Delay(500);
	Paint_Clear(LCD_COLOR_DARKGREEN);		HAL_Delay(500);
	Paint_Clear(LCD_COLOR_DARKRED);			HAL_Delay(500);
	Paint_Clear(LCD_COLOR_DARKCYAN);		HAL_Delay(500);
	Paint_Clear(LCD_COLOR_DARKMAGENTA);		HAL_Delay(500);
	Paint_Clear(LCD_COLOR_DARKYELLOW);		HAL_Delay(500);
	Paint_Clear(LCD_COLOR_WHITE);			HAL_Delay(500);
	Paint_Clear(LCD_COLOR_LIGHTGRAY);		HAL_Delay(500);
	Paint_Clear(LCD_COLOR_GRAY);			HAL_Delay(500);
	Paint_Clear(LCD_COLOR_DARKGRAY);		HAL_Delay(500);
	Paint_Clear(LCD_COLOR_BLACK);			HAL_Delay(500);
	Paint_Clear(LCD_COLOR_BROWN);			HAL_Delay(500);
	Paint_Clear(LCD_COLOR_ORANGE);			HAL_Delay(500);
	Paint_Clear(WHITE);
	HAL_Delay(1000);
	Paint_DrawString_EN(10, 230, "1234567890", &Font24, 0x000f, 0xfff0);
	Paint_DrawString_EN(10, 260, "ABCDEFGHIJ", &Font24, BLUE, CYAN);
	Paint_DrawRectangle(200, 230, 300, 330, RED,DRAW_FILL_EMPTY, DOT_PIXEL_2X2 );
	Paint_DrawLine(200, 230, 300, 330, MAGENTA, LINE_STYLE_SOLID, DOT_PIXEL_2X2);
	Paint_DrawLine(300, 230, 200, 330, MAGENTA, LINE_STYLE_SOLID, DOT_PIXEL_2X2);
	Paint_DrawCircle(250, 280, 45, GREEN, DRAW_FILL_EMPTY, DOT_PIXEL_2X2);
	Paint_DrawPoint(300,300,BLUE,DOT_PIXEL_8X8,DOT_FILL_AROUND);
	HAL_Delay(2000);
	Paint_Clear(WHITE);
	HAL_Delay(1000);
	Paint_DrawString_EN(10,50, "1234567890",&Font8, LCD_COLOR_BLUE,LCD_COLOR_LIGHTYELLOW);
	Paint_DrawString_EN(10,100,"1234567890",&Font12,LCD_COLOR_BLUE,LCD_COLOR_LIGHTYELLOW);
	Paint_DrawString_EN(10,150,"1234567890",&Font16,LCD_COLOR_BLUE,LCD_COLOR_LIGHTYELLOW);
	Paint_DrawString_EN(10,200,"1234567890",&Font20,LCD_COLOR_BLUE,LCD_COLOR_LIGHTYELLOW);
	Paint_DrawString_EN(10,250,"1234567890",&Font24,LCD_COLOR_BLUE,LCD_COLOR_LIGHTYELLOW);
	HAL_Delay(2000);
	ul=1002003004;
	Paint_DrawNum(300,50, ul,&Font8, LCD_COLOR_YELLOW,LCD_COLOR_RED);
	Paint_DrawNum(300,100,ul,&Font12,LCD_COLOR_YELLOW,LCD_COLOR_RED);
	Paint_DrawNum(300,150,ul,&Font16,LCD_COLOR_YELLOW,LCD_COLOR_RED);
	Paint_DrawNum(300,200,ul,&Font20,LCD_COLOR_YELLOW,LCD_COLOR_RED);
	Paint_DrawNum(300,250,ul,&Font24,LCD_COLOR_YELLOW,LCD_COLOR_RED);
	for(uc=0;uc<101;uc++)
	{
		Paint_DrawNum(300,300,uc,&Font24,LCD_COLOR_RED,LCD_COLOR_DARKBLUE);
		HAL_Delay(100);
	}
	Paint_Clear(WHITE);
	HAL_Delay(1000);
	time_hour		=17;
	time_minutes	=30;
	time_seconds	=10;
	STM32_TFT_LTDC_PRINT_TIME(500,50,&Font24,LCD_COLOR_ORANGE,LCD_COLOR_MAGENTA);
	date_dayweek	=1;
	date_day		=28;
	date_month		=3;
	date_year		=21;
	STM32_TFT_LTDC_PRINT_DATE(500,100,&Font24,LCD_COLOR_ORANGE,LCD_COLOR_MAGENTA);
	HAL_Delay(2000);
	for(uc=0;uc<7;uc++)
	{
		date_dayweek	=uc;
		STM32_TFT_LTDC_PRINT_DATE(500,100,&Font24,LCD_COLOR_ORANGE,LCD_COLOR_MAGENTA);
		HAL_Delay(1000);
	}
	HAL_Delay(2000);
	for(uc=0;uc<32;uc++)
	{
		date_day		=uc;
		STM32_TFT_LTDC_PRINT_DATE(500,100,&Font24,LCD_COLOR_ORANGE,LCD_COLOR_MAGENTA);
		HAL_Delay(300);
	}
	HAL_Delay(2000);
	for(uc=0;uc<12;uc++)
	{
		date_month		=uc;
		STM32_TFT_LTDC_PRINT_DATE(500,100,&Font24,LCD_COLOR_ORANGE,LCD_COLOR_MAGENTA);
		HAL_Delay(1000);
	}
	HAL_Delay(2000);
	for(uc=0;uc<100;uc++)
	{
		date_year		=uc;
		STM32_TFT_LTDC_PRINT_DATE(500,100,&Font24,LCD_COLOR_ORANGE,LCD_COLOR_MAGENTA);
		HAL_Delay(100);
	}
	HAL_Delay(2000);
	Paint_Clear(WHITE);
	HAL_Delay(1000);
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
	HAL_Delay(2000);
	Paint_DrawImage(test, 0, 0, 800, 480);
	HAL_Delay(2000);
	Paint_SetRotate(ROTATE_0);
	Paint_DrawImage(test, 0, 0, 800, 480);
	HAL_Delay(2000);
	Paint_SetRotate(ROTATE_180);
	Paint_DrawImage(test, 0, 0, 800, 480);
	HAL_Delay(2000);
	Paint_SetRotate(ROTATE_0);
	Paint_DrawImage(test, 0, 0, 800, 480);
	HAL_Delay(2000);
	Paint_SetMirroring(MIRROR_NONE);
	Paint_DrawImage(test, 0, 0, 800, 480);
	HAL_Delay(2000);
	Paint_SetMirroring(MIRROR_HORIZONTAL);
	Paint_DrawImage(test, 0, 0, 800, 480);
	HAL_Delay(2000);
	Paint_SetMirroring(MIRROR_VERTICAL);
	Paint_DrawImage(test, 0, 0, 800, 480);
	HAL_Delay(2000);
	Paint_SetMirroring(MIRROR_ORIGIN);
	Paint_DrawImage(test, 0, 0, 800, 480);
	HAL_Delay(2000);
	Paint_SetRotate(ROTATE_0);
	Paint_SetMirroring(MIRROR_NONE);
	Paint_DrawImage(test, 0, 0, 800, 480);
	STM32_TFT_LTDC_SET_BRIGHTNESS();
	HAL_Delay(1000);
	tft_ltdc_brightness_50;	//Set the default brightness (50%)
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
STM32_SYSTEM_TEST_6_POINTER()
{
	STM32_UART_CONTROL_WRITE_POL_STRING("\r6. POINTER");
	//Paint_DrawImage(test, 0, 0, 800, 480);
	STM32_GT911_POINTER_INITIAL();
	STM32_UART_CONTROL_WRITE_POL_STRING("\rTouch the display and make sure the POINTER is moving and delete last places");
	STM32_UART_CONTROL_WRITE_POL_STRING("\rPress 'N' for next");
	STM32_SYSTEM_TEST_NEXT();
	STM32_GT911_POINTER_SETTINGS();
	STM32_UART_CONTROL_WRITE_POL_STRING("\rPress 'N' for next");
	STM32_SYSTEM_TEST_NEXT();
	STM32_UART_CONTROL_WRITE_POL_STRING("\rTouch disabled");
	STM32_GT911_DISABLE_TOUCH();
	STM32_UART_CONTROL_WRITE_POL_STRING("\rPress 'N' for next");
	STM32_SYSTEM_TEST_NEXT();
	STM32_UART_CONTROL_WRITE_POL_STRING("\rTouch enabled and reset");
	STM32_GT911_POINTER_INITIAL();
	STM32_UART_CONTROL_WRITE_POL_STRING("\rPress 'N' for next");
	STM32_SYSTEM_TEST_NEXT();
	STM32_UART_CONTROL_WRITE_POL_STRING("\rPOINTER FLASHES until a new touch");
	STM32_GT911_POINTER_FLASHES();
	STM32_GT911_POINTER_INITIAL();
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_SYSTEM_TEST_7_FREE_DRAW(void)
{
	STM32_UART_CONTROL_WRITE_POL_STRING("\r7. FREE DRAW");
	STM32_UART_CONTROL_WRITE_POL_STRING("\rTest with background of picture");
	STM32_FREE_DRAW_MAIN();
	STM32_UART_CONTROL_WRITE_POL_STRING("\rTest with background of color");
	STM32_FREE_DRAW_MAIN();
	Paint_DrawImage(test, 0, 0, 800, 480);
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_SYSTEM_TEST_8_microSD(void)
{
	STM32_UART_CONTROL_WRITE_POL_STRING("\r8. microSD");

	do
	{
		STM32_UART_CONTROL_READ_POL(1);
		switch(uart_buffer[0])
		{
			case 'a':	STM32_microSD_INITIAL();																break;
			case 'b':	STM32_microSD_UNINITIAL();																break;
			case 'c': 	STM32_microSD_READ_DESCRIPTION_DATA();													break;
			case 'd': 	STM32_microSD_FATFS_READ_CARD_LABEL();													break;
			case 'e': 	STM32_microSD_FATFS_SET_CARD_LABEL();													break;
			///////////////////////////////////////
			case 'f': 	STM32_microSD_FATFS_FILES_BROWSER_WITH_PROPERTIES(microSD_scan_MAIN_folder);			break;
			case 'g': 	STM32_microSD_FATFS_FILES_BROWSER_WITH_PROPERTIES(microSD_scan_BACKUP_folder);			break;
			case 'h': 	STM32_microSD_FATFS_FILES_BROWSER_WITH_PROPERTIES(microSD_scan_DELETED_FILES_folder);	break;
			///////////////////////////////////////
			case 'i': 	STM32_microSD_FATFS_FILES_BROWSER_LIST(5,microSD_scan_MAIN_folder);						break;
			case 'j': 	STM32_microSD_FATFS_FILES_BROWSER_LIST(5,microSD_scan_BACKUP_folder);					break;
			case 'k': 	STM32_microSD_FATFS_FILES_BROWSER_LIST(5,microSD_scan_DELETED_FILES_folder);			break;
			///////////////////////////////////////
			//Read a file directly - the fast way:
			case 'l':	STM32_microSD_FATFS_READ_FILE_WITH_UART("PC_MAIN/F_BIG_T2.txt",227579);					break;
			case 'm':	STM32_microSD_FATFS_READ_FILE_WITH_UART("PC_MAIN/6666666.txt",510);						break;
			case 'n':	STM32_microSD_FATFS_READ_FILE_WITH_UART("PC_MAIN/orans note.txt",510);					break;
			case 'o':	STM32_microSD_FATFS_READ_FILE_WITH_UART("PC_MAIN/txt test.txt",7);						break;
			case 'p':	STM32_microSD_FATFS_READ_FILE_WITH_UART("PC_MAIN/YOU_CHECK_AAAAAAAAAAA_LFN.txt",66858);	break;
			///////////////////////////////////////
			//Create a new file to write in it:
			case 'q':	STM32_microSD_FATFS_WRITE_TO_FILE(microSD_scan_MAIN_folder,microSD_write_to_file_new);	break;
		}
	}
	while(uart_buffer[0]!='z');

	STM32_UART_CONTROL_WRITE_POL_STRING("\rExit microSD test");
}
