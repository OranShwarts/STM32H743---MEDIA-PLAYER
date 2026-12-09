//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                            		STM32   -   TFT LTDC PRINT BMP                                     		//
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

/*
 * The BMP files are 16 bit.
 *
 * All data are in hex:
 * Bitmap file header
 * ------------------
 * Identify the BMP
 * 0-'B'	1-'M'
 *
 * The size of the BMP file in bytes (example)
 * 2-46		3-B8		4-0B		5-00
 * 000BB846=768070 (800*480*2)
 *
 * Reserved (0)
 * 6-00		7-00		8-00		9-00
 *
 * Starting address of the pixel array
 * 10-46	11-00		12-00		13-00
 * 00000046=70 bytes (address)
 *
 * DIB header - due to 56 bytes=BITMAPV3INFOHEADER
 * -----------------------------------------------
 * Number of bytes in the DIB header (from this point)
 * 14-38	15-00		16-00		17-00
 * 00000038=56 bytes
 *
 * The bitmap width in pixels
 * 18-20	19-03		20-00		21-00
 * 00000320=800
 *
 * The bitmap height in pixels
 * 22-E0	23-01		24-00		25-00
 * 000001E0=480
 *
 * The number of color planes (must be 1)
 * 26-01	27-00
 * 0001=1
 *
 * The number of bits per pixel
 * 28-10	29-00
 * 0010=16 bits (RGB565)
 *
 * The compression method being used
 * 30-03	31-00		32-00		33-00
 * 00000003="BI_BITFIELDS"
 *
 * The image size (bytes)
 * 34-00	35-B8		36-0B		37-00
 * 000BB800=768000
 *
 * The horizontal resolution of the image (pixel per metre)
 * 38-XX	39-XX		40-00		41-00
 *
 * The vertical resolution of the image (pixel per metre)
 * 42-XX	43-XX		44-00		45-00
 *
 * The number of colors in the color palette (0)
 * 46-00	47-00		48-00		49-00
 *
 * The number of important colors used
 * 50-00	51-00		52-00		53-00
 * 00000000-every color is important
 *
 * Units for the horizontal and vertical resolutions (offsets 38 and 42)
 * 54-00	55-F8
 * F800
 *
 * Padding (0)
 * 56-00	57-00
 *
 * An enumerated value indicating the direction in which the bits fill the bitmap (X=0,Y=0)
 * 58-E0	59-07
 *
 * An enumerated value indicating a halftoning algorithm that should be used when rendering the image
 * 60-00	61-00
 *
 * Halftoning parameter 1
 * 62-1F	63-00		64-00		65-00
 *
 * Halftoning parameter 2
 * 66-00	67-00		68-00		69-00
 */

#define hLtdcHandler	hltdc

unsigned long bmp_screen_size=LCD_WIDTH * LCD_HEIGHT * 2;

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_TFT_LTDC_microSD_PRINT_BMP(unsigned char *file_name,unsigned int x,unsigned int y,signed long long file_size);
///////////////////////////////
unsigned char STM32_TFT_LTDC_READ_BMP_HEADER_FROM_microSD(void);
void STM32_TFT_LTDC_microSD_SAVE_BMP_IN_SDRAM(unsigned char *file_name,unsigned long sdram_address,signed long long file_size);
void STM32_TFT_LTDC_INTERNAL_FLASH_PRINT_BMP_565(unsigned char *data,unsigned int x,unsigned int y,unsigned int width,unsigned int height);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_TFT_LTDC_microSD_PRINT_BMP(unsigned char *file_name,unsigned int x,unsigned int y,signed long long file_size)
{
	unsigned char flag;

	if(f_open(&SDFile,file_name,FA_READ)==FR_OK)	//Open the file object with read access
	{
		STM32_UART_CONTROL_WRITE_POL_STRING("\r>>>>>PRINT BMP>>>>>");

		flag=STM32_TFT_LTDC_READ_BMP_HEADER_FROM_microSD();	//Read the width and height of the picture

		if(flag==1)	//Do when there isn't error while reading the BMP HEADER
		{
			f_lseek(&SDFile,70);	//Move to offset of 70 from top of the file, after the BMP header
			f_read(&SDFile,sdram_buffer_main,file_size,0);
			f_close(&SDFile);	//Close the file object

			STM32_TFT_LTDC_INTERNAL_FLASH_PRINT_BMP_565(sdram_buffer_main,x,y,picture_width,picture_height);
		}
	}
	else
	{
		STM32_UART_CONTROL_WRITE_POL_STRING("\ropen file error");
	}
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned char STM32_TFT_LTDC_READ_BMP_HEADER_FROM_microSD(void)
{
	unsigned char flag;

	f_lseek(&SDFile,0);	//Move to offset of 0 from top of the file, the BMP header start

	if(f_read(&SDFile,MCUram_D3_buffer,70,0)==FR_OK)
	{
		//for(flag=0;flag<70;flag++)
		//{
		//	STM32_UART_CONTROL_WRITE_NORMAL_NUMBER(flag);
		//	STM32_UART_CONTROL_WRITE_POL_STRING("=");
		//	STM32_UART_CONTROL_CONVERT_NUMBER_TO_HEX_OR_BCD(LTDC_buffer[flag],2);
		//	STM32_UART_CONTROL_WRITE_POL_STRING(" | ");
		//}

		//Take the resolution of the picture
		picture_width=(MCUram_D3_buffer[19] << 8) + MCUram_D3_buffer[18];
		picture_height=(MCUram_D3_buffer[23] << 8) + MCUram_D3_buffer[22];
		STM32_UART_CONTROL_WRITE_POL_STRING("\rResolution: ");
		STM32_UART_CONTROL_WRITE_NORMAL_NUMBER(picture_width);
		STM32_UART_CONTROL_WRITE_POL_STRING(" x ");
		STM32_UART_CONTROL_WRITE_NORMAL_NUMBER(picture_height);

		//Check if the resolution is not above the TFT
		if(picture_width<=LCD_WIDTH && picture_height<=LCD_HEIGHT)
		{
			STM32_UART_CONTROL_WRITE_POL_STRING(" - OK");
			flag=1;	//Good
		}
		else
		{
			STM32_UART_CONTROL_WRITE_POL_STRING(" - ABOVE RESOLUTION");
			flag=0;	//Error
		}
	}
	else
	{
		STM32_UART_CONTROL_WRITE_POL_STRING("\rread error!!!");
		flag=0;	//Error
	}

	return flag;	//'0'-error, '1'-good
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_TFT_LTDC_microSD_SAVE_BMP_IN_SDRAM(unsigned char *file_name,unsigned long sdram_address,signed long long file_size)
{
	unsigned char flag;

	if(f_open(&SDFile,file_name,FA_READ)==FR_OK)	//Open the file object with read access
	{
		STM32_UART_CONTROL_WRITE_POL_STRING("\r>>>>>PRINT BMP>>>>>");

		flag=STM32_TFT_LTDC_READ_BMP_HEADER_FROM_microSD();	//Read the width and height of the picture

		if(flag==1)	//Do when there isn't error while reading the BMP HEADER
		{
			f_lseek(&SDFile,70);	//Move to offset of 70 from top of the file, after the BMP header
			f_read(&SDFile,sdram_address,file_size,0);
			f_close(&SDFile);	//Close the file object
		}
	}
	else
	{
		STM32_UART_CONTROL_WRITE_POL_STRING("\ropen file error");
	}

	//Note: in order to print the BMP on LTDC, use, not in this function:
	//STM32_TFT_LTDC_INTERNAL_FLASH_PRINT_BMP_565(??? sdram_address ???,x,y,picture_width,picture_height);
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_TFT_LTDC_INTERNAL_FLASH_PRINT_BMP_565(unsigned char *data,unsigned int x,unsigned int y,unsigned int width,unsigned int height)
{
	/* RGB565 TO RGB565 */
	uint32_t destination = ((uint32_t *)(hLtdcHandler.LayerCfg[0].FBStartAdress)) + (x + y * BSP_LCD_GetXSize()) * 2;

	hdma2d.Init.Mode=DMA2D_M2M;	//Memory to memory
	hdma2d.Init.OutputOffset = BSP_LCD_GetXSize() - width;

	hdma2d.LayerCfg[1].AlphaMode = DMA2D_NO_MODIF_ALPHA;
	hdma2d.LayerCfg[1].InputColorMode = DMA2D_INPUT_RGB565;
	hdma2d.LayerCfg[1].InputOffset = 0;

	/* DMA2D Initialization */
	HAL_DMA2D_Init(&hdma2d);
	HAL_DMA2D_ConfigLayer(&hdma2d,1);
	HAL_DMA2D_Start(&hdma2d,data,destination,width,height);
	HAL_DMA2D_PollForTransfer(&hdma2d,10);
}
