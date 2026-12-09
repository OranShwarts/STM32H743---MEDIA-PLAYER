//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                            				STM32   -   GUI                                  				//
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

/*
 * GUI CONSIST:
 * ------------
 * PICTURES:
 * 1. Full screen BMP from W25Q in "memory map" mode, very fast, 16 bit.
 *    Use: STM32_W25Q_READ_BMP(unsigned long w25q_address);
 * 2. Full screen JPEG file from microSD, slow + flashes.
 * 	  Use: STM32_TFT_LTDC_microSD_PRINT_JPEG_FULL(unsigned char *file_name,signed long long file_size);
 * 3. Full screen BMP file from microSD, slow, 16 bit.
 *    Use: STM32_TFT_LTDC_microSD_PRINT_BMP(unsigned char *file_name);
 * 4. JPEG file from microSD,limit to 512 x 480, very fast.
 * 	  Use: STM32_TFT_LTDC_microSD_PRINT_JPEG(unsigned char *file_name,unsigned int x,unsigned int y,signed long long file_size);
 * VIDEO:
 * 1. MJPEG file (.avi) from microSD limit to 512 x 480, very fast.
 *    Use: STM32_TFT_LTDC_microSD_PRINT_AVI_NORMAL(unsigned char *file_name,unsigned int x,unsigned int y);
 * DATA:
 * 1. Print time: STM32_TFT_LTDC_PRINT_TIME(UWORD Xstart,UWORD Ystart,sFONT* Font,UWORD Color_Background,UWORD Color_Foreground);
 * 2. Print date: STM32_TFT_LTDC_PRINT_DATE(UWORD Xstart,UWORD Ystart,sFONT* Font,UWORD Color_Background,UWORD Color_Foreground);
 * 3. print percentage: STM32_TFT_LTDC_PRINT_PERCENTAGE(UWORD Xstart,UWORD Ystart,sFONT* Font,UWORD Color_Background,UWORD Color_Foreground);
 * 4. Print character: Paint_DrawChar(UWORD Xstart, UWORD Ystart, const char Acsii_Char, sFONT* Font, UWORD Color_Background, UWORD Color_Foreground);
 * 5. Print string: Paint_DrawString_EN(UWORD Xstart, UWORD Ystart, const char * pString, sFONT* Font, UWORD Color_Background, UWORD Color_Foreground);
 * 6. Print number: Paint_DrawNum(UWORD Xpoint, UWORD Ypoint, int32_t Nummber, sFONT* Font, UWORD Color_Background, UWORD Color_Foreground);
 * DRAWING:
 * 1. Print pixel: Paint_DrawPoint(UWORD Xpoint, UWORD Ypoint, UWORD Color, DOT_PIXEL Dot_Pixel, DOT_STYLE Dot_FillWay);
 * 2. Print line: Paint_DrawLine(UWORD Xstart, UWORD Ystart, UWORD Xend, UWORD Yend, UWORD Color, LINE_STYLE Line_Style, DOT_PIXEL Dot_Pixel);
 * 3. Print rectangle: Paint_DrawRectangle(UWORD Xstart, UWORD Ystart, UWORD Xend, UWORD Yend, UWORD Color, DRAW_FILL Filled , DOT_PIXEL Dot_Pixel);
 * 4. Print circle: Paint_DrawCircle(UWORD X_Center, UWORD Y_Center, UWORD Radius, UWORD Color, DRAW_FILL Draw_Fill , DOT_PIXEL Dot_Pixel);
 */

extern touch_y_m;
extern touch_x_m;

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_GUI_PROGRAM(void);
void STM32_GUI_PRINT_SOURCE_W25Q(unsigned long address);
void STM32_GUI_PRINT_SOURCE_microSD(unsigned long address);
void STM32_GUI_MAIN(void);
void STM32_GUI_TEST(void);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_GUI_PROGRAM(void)
{
	unsigned long address,picture_size;

	STM32_UART_CONTROL_WRITE_POL_STRING("\r****************\rGUI\r****************");

	STM32_W25Q_ERASE(W25Q_ERASE_CHIP,0);

	program_bytes=0;	//Reset
	pictures_saved=0;	//Reset

	//Address on W25Q					//Name of the BMP											//Size of the BMP
	address=0;							STM32_W25Q_PROGRAM_BMP("PC_MAIN/200.bmp",address);		picture_size=768000;
	address=picture_size;				STM32_W25Q_PROGRAM_BMP("PC_MAIN/201.bmp",address);		picture_size=768000;
	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_MAIN/202.bmp",address);		picture_size=768000;
	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_MAIN/203.bmp",address);		picture_size=768000;
	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_MAIN/204.bmp",address);		picture_size=768000;
	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_MAIN/205.bmp",address);		picture_size=768000;
	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_MAIN/208.bmp",address);		picture_size=768000;

	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_SYSTEM/gui_1.bmp",address);	picture_size=768000;
	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_SYSTEM/gui_2.bmp",address);	picture_size=768000;
	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_SYSTEM/gui_3.bmp",address);	picture_size=768000;
	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_SYSTEM/gui_4.bmp",address);	picture_size=768000;
	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_SYSTEM/gui_5.bmp",address);	picture_size=768000;
	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_SYSTEM/gui_6.bmp",address);	picture_size=768000;

	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_MAIN/200.bmp",address);		picture_size=768000;
	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_MAIN/201.bmp",address);		picture_size=768000;
	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_MAIN/202.bmp",address);		picture_size=768000;
	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_MAIN/203.bmp",address);		picture_size=768000;
	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_MAIN/204.bmp",address);		picture_size=768000;
	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_MAIN/205.bmp",address);		picture_size=768000;
	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_MAIN/208.bmp",address);		picture_size=768000;

	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_SYSTEM/gui_1.bmp",address);	picture_size=768000;
	////////////////////////////21 pictures for W25Q128JV
	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_SYSTEM/gui_2.bmp",address);	picture_size=768000;
	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_SYSTEM/gui_3.bmp",address);	picture_size=768000;
	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_SYSTEM/gui_4.bmp",address);	picture_size=768000;
	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_SYSTEM/gui_5.bmp",address);	picture_size=768000;
	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_SYSTEM/gui_6.bmp",address);	picture_size=768000;

	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_MAIN/200.bmp",address);		picture_size=768000;
	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_MAIN/201.bmp",address);		picture_size=768000;
	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_MAIN/202.bmp",address);		picture_size=768000;
	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_MAIN/203.bmp",address);		picture_size=768000;
	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_MAIN/204.bmp",address);		picture_size=768000;
	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_MAIN/205.bmp",address);		picture_size=768000;
	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_MAIN/208.bmp",address);		picture_size=768000;

	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_SYSTEM/gui_1.bmp",address);	picture_size=768000;
	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_SYSTEM/gui_2.bmp",address);	picture_size=768000;
	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_SYSTEM/gui_3.bmp",address);	picture_size=768000;
	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_SYSTEM/gui_4.bmp",address);	picture_size=768000;
	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_SYSTEM/gui_5.bmp",address);	picture_size=768000;
	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_SYSTEM/gui_6.bmp",address);	picture_size=768000;

	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_MAIN/200.bmp",address);		picture_size=768000;
	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_MAIN/201.bmp",address);		picture_size=768000;
	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_MAIN/202.bmp",address);		picture_size=768000;
	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_MAIN/203.bmp",address);		picture_size=768000;
	////////////////////////////43 pictures for W25Q256JV
	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_MAIN/200.bmp",address);		picture_size=768000;
	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_MAIN/201.bmp",address);		picture_size=768000;
	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_MAIN/202.bmp",address);		picture_size=768000;
	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_MAIN/203.bmp",address);		picture_size=768000;
	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_MAIN/204.bmp",address);		picture_size=768000;
	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_MAIN/205.bmp",address);		picture_size=768000;
	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_MAIN/208.bmp",address);		picture_size=768000;

	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_SYSTEM/gui_1.bmp",address);	picture_size=768000;
	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_SYSTEM/gui_2.bmp",address);	picture_size=768000;
	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_SYSTEM/gui_3.bmp",address);	picture_size=768000;
	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_SYSTEM/gui_4.bmp",address);	picture_size=768000;
	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_SYSTEM/gui_5.bmp",address);	picture_size=768000;
	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_SYSTEM/gui_6.bmp",address);	picture_size=768000;

	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_MAIN/200.bmp",address);		picture_size=768000;
	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_MAIN/201.bmp",address);		picture_size=768000;
	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_MAIN/202.bmp",address);		picture_size=768000;
	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_MAIN/203.bmp",address);		picture_size=768000;
	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_MAIN/204.bmp",address);		picture_size=768000;
	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_MAIN/205.bmp",address);		picture_size=768000;
	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_MAIN/208.bmp",address);		picture_size=768000;

	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_SYSTEM/gui_1.bmp",address);	picture_size=768000;
	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_SYSTEM/gui_2.bmp",address);	picture_size=768000;
	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_SYSTEM/gui_3.bmp",address);	picture_size=768000;
	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_SYSTEM/gui_4.bmp",address);	picture_size=768000;
	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_SYSTEM/gui_5.bmp",address);	picture_size=768000;
	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_SYSTEM/gui_6.bmp",address);	picture_size=768000;

	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_MAIN/200.bmp",address);		picture_size=768000;
	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_MAIN/201.bmp",address);		picture_size=768000;
	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_MAIN/202.bmp",address);		picture_size=768000;
	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_MAIN/203.bmp",address);		picture_size=768000;
	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_MAIN/204.bmp",address);		picture_size=768000;
	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_MAIN/205.bmp",address);		picture_size=768000;
	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_MAIN/208.bmp",address);		picture_size=768000;

	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_SYSTEM/gui_1.bmp",address);	picture_size=768000;
	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_SYSTEM/gui_2.bmp",address);	picture_size=768000;
	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_SYSTEM/gui_3.bmp",address);	picture_size=768000;
	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_SYSTEM/gui_4.bmp",address);	picture_size=768000;
	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_SYSTEM/gui_5.bmp",address);	picture_size=768000;
	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_SYSTEM/gui_6.bmp",address);	picture_size=768000;

	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_MAIN/200.bmp",address);		picture_size=768000;
	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_MAIN/201.bmp",address);		picture_size=768000;
	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_MAIN/202.bmp",address);		picture_size=768000;
	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_MAIN/203.bmp",address);		picture_size=768000;
	address=address + picture_size;		STM32_W25Q_PROGRAM_BMP("PC_MAIN/204.bmp",address);		picture_size=768000;
	////////////////////////////87 pictures for W25Q512JV

	STM32_UART_CONTROL_WRITE_POL_STRING("\rW25Q TOLTAL PICTURES SAVED: ");
	STM32_UART_CONTROL_WRITE_NORMAL_NUMBER(pictures_saved);
	STM32_UART_CONTROL_WRITE_POL_STRING("\rPlease reset the system");
}

//Pictures list:
//      Name		Address on W25Q
#define PIC_0		0
#define PIC_1		768000
#define PIC_2		1536000
#define PIC_3		2304000
#define PIC_4		3072000
#define PIC_5		3840000
#define PIC_8		4608000

#define GUI_1		5376000
#define GUI_2		6144000
#define GUI_3		6912000
#define GUI_4		7680000
#define GUI_5		8448000
#define GUI_6		9216000

#define PIC_10		9984000
#define PIC_11		10752000
#define PIC_12		11520000
#define PIC_13		12288000
#define PIC_14		13056000
#define PIC_15		13824000
#define PIC_18		14592000

#define GUI_11		15360000
////////////////////////////21 pictures for W25Q128JV
#define GUI_12		16128000
#define GUI_13		16896000
#define GUI_14		17664000
#define GUI_15		18432000
#define GUI_16		19200000

#define PIC_20		19968000
#define PIC_21		20736000
#define PIC_22		21504000
#define PIC_23		22272000
#define PIC_24		23040000
#define PIC_25		23808000
#define PIC_28		24576000

#define GUI_21		25344000
#define GUI_22		26112000
#define GUI_23		26880000
#define GUI_24		27648000
#define GUI_25		28416000
#define GUI_26		29184000

#define PIC_30		29952000
#define PIC_31		30720000
#define PIC_32		31488000
#define PIC_33		32256000
////////////////////////////43 pictures for W25Q256JV
#define PIC_40		33024000
#define PIC_41		33792000
#define PIC_42		34560000
#define PIC_43		35328000
#define PIC_44		36096000
#define PIC_45		36864000
#define PIC_48		37632000

#define GUI_41		38400000
#define GUI_42		39168000
#define GUI_43		39936000
#define GUI_44		40704000
#define GUI_45		41472000
#define GUI_46		42240000

#define PIC_50		43008000
#define PIC_51		43776000
#define PIC_52		44544000
#define PIC_53		45312000
#define PIC_54		46080000
#define PIC_55		46848000
#define PIC_58		47616000

#define GUI_51		48384000
#define GUI_52		49152000
#define GUI_53		49920000
#define GUI_54		50688000
#define GUI_55		51456000
#define GUI_56		52224000

#define PIC_60		52992000
#define PIC_61		53760000
#define PIC_62		54528000
#define PIC_63		55296000
#define PIC_64		56064000
#define PIC_65		56832000
#define PIC_68		57600000

#define GUI_61		58368000
#define GUI_62		59136000
#define GUI_63		59904000
#define GUI_64		60672000
#define GUI_65		61440000
#define GUI_66		62208000

#define PIC_70		62976000
#define PIC_71		63744000
#define PIC_72		64512000
#define PIC_73		65280000
#define PIC_74		66048000
////////////////////////////87 pictures for W25Q512JV

#define PIC_49 		STM32_TFT_LTDC_microSD_PRINT_JPEG("PC_SYSTEM/111.jpg",0,0,94157);

#define GUI_7 		STM32_TFT_LTDC_microSD_PRINT_JPEG("PC_SYSTEM/depositphotos_459797146-stock-illustration-wooden-pop-window-options-game.jpg",0,0,48491);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_GUI_PRINT_SOURCE_W25Q(unsigned long address)
{
	STM32_GT911_DISABLE_TOUCH();

	STM32_W25Q_READ_BMP(address);

	HAL_Delay(100);

	STM32_GT911_POINTER_SAVE_AREA(touch_x_m-3,touch_y_m-3,touch_x_m+20,touch_y_m+25);
	STM32_GT911_POINTER_PUT();

	STM32_GT911_ENABLE_TOUCH();
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_GUI_PRINT_SOURCE_microSD(unsigned long address)
{
	STM32_GT911_DISABLE_TOUCH();

	STM32_TFT_LTDC_microSD_PRINT_JPEG("PC_SYSTEM/111.jpg",0,0,94157);

	HAL_Delay(100);

	STM32_GT911_POINTER_SAVE_AREA(touch_x_m-3,touch_y_m-3,touch_x_m+20,touch_y_m+25);
	STM32_GT911_POINTER_PUT();

	STM32_GT911_ENABLE_TOUCH();
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_GUI_MAIN(void)
{
	unsigned char a,answer;

	STM32_UART_CONTROL_WRITE_POL_STRING("\r****************\rGUI MAIN\r****************");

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
	HAL_Delay(100);

	STM32_GUI_PRINT_SOURCE_W25Q(GUI_5);
	Paint_DrawRectangle(500,200,600,300,GBLUE,DRAW_FILL_EMPTY, DOT_PIXEL_1X1);
	answer=0;
	do
	{
		answer=STM32_GT911_TOUCH_AREA(500,600,200,300);
		HAL_Delay(100);
	}
	while(answer==0);

	STM32_GUI_PRINT_SOURCE_W25Q(GUI_1);
	Paint_DrawRectangle(200,200,300,300,GBLUE,DRAW_FILL_EMPTY, DOT_PIXEL_1X1);
	answer=0;
	do
	{
		answer=STM32_GT911_TOUCH_AREA(200,300,200,300);
		HAL_Delay(100);
	}
	while(answer==0);

	STM32_GUI_PRINT_SOURCE_microSD(0);
	Paint_DrawRectangle(500,200,600,300,GBLUE,DRAW_FILL_EMPTY, DOT_PIXEL_1X1);
	answer=0;
	do
	{
		answer=STM32_GT911_TOUCH_AREA(500,600,200,300);
		HAL_Delay(100);
	}
	while(answer==0);

	STM32_GUI_TEST();

	STM32_GUI_PRINT_SOURCE_W25Q(GUI_2);
	Paint_DrawRectangle(200,200,300,300,RED,DRAW_FILL_EMPTY, DOT_PIXEL_1X1);
	Paint_DrawRectangle(500,200,600,300,GBLUE,DRAW_FILL_EMPTY, DOT_PIXEL_1X1);
	answer=0;
	do
	{
		answer=STM32_GT911_TOUCH_AREA(500,600,200,300);
		if(answer==1)
		{
			answer=1;
			STM32_microSD_FATFS_READ_CARD_LABEL();
		}
		else
		{
			answer=STM32_GT911_TOUCH_AREA(200,300,200,300);
			if(answer==1)
			{
				answer=2;
				STM32_microSD_UNINITIAL();
			}
		}
	}
	while(answer==0);
}
void STM32_GUI_TEST(void)
{
	unsigned char i,a=0,answer;

	STM32_GUI_PRINT_SOURCE_W25Q(GUI_1);
	Paint_DrawRectangle(200,200,300,300,GBLUE,DRAW_FILL_EMPTY, DOT_PIXEL_1X1);
	Paint_DrawRectangle(500,200,600,300,GBLUE,DRAW_FILL_EMPTY, DOT_PIXEL_1X1);

	for(i=0;i<10;i++)
	{
		answer=0;
		do
		{
			answer=STM32_GT911_TOUCH_AREA(500,600,200,300);
			if(answer==1)
			{
				answer=1;
			}
			else
			{
				answer=STM32_GT911_TOUCH_AREA(200,300,200,300);
				if(answer==1)
				{
					answer=2;
				}
			}
		}
		while(answer==0);

		switch(answer)
		{
			case 1:	a++;	break;
			case 2:	a--;	break;
		}

		STM32_UART_CONTROL_WRITE_POL_STRING("\ra= ");
		STM32_UART_CONTROL_WRITE_NORMAL_NUMBER(a);
	}
}
