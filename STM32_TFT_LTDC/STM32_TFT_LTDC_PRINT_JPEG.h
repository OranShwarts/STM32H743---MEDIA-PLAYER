//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                            		STM32   -   TFT LTDC PRINT JPEG                                    		//
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

JPEG_ConfTypeDef    	JPEG_Info;
extern JPEG_HandleTypeDef 	hjpeg;

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_TFT_LTDC_microSD_PRINT_JPEG(unsigned char *file_name,unsigned int x,unsigned int y,signed long long file_size);
///////////////////////////////
void STM32_TFT_LTDC_microSD_JPEG_INFO(void);
void STM32_TFT_LTDC_DMA2D_INITIAL(unsigned int xsize,unsigned long ChromaSampling);
void STM32_TFT_LTDC_DMA2D_WRITE(unsigned long *pSrc,unsigned int x,unsigned int y,unsigned int xsize,unsigned int ysize);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_TFT_LTDC_microSD_PRINT_JPEG(unsigned char *file_name,unsigned int x,unsigned int y,signed long long file_size)
{
	/*
	 * Read JPEG file from microSD,
	 * decode the JPEG file and convert it to YCBCR arr,
	 * than use DMA2D to convert the YCBCR arr to RGB565 arr,
	 * and print it on LTDC.
	 *
	 * THIS FUNCTION IS ONLY FOR SIZE OF PICTURE 800 x 480!
	 * VERY IMPORTANT! BEFOR THE PICTURE SHOWN THERE IS A REFRASH!
	 */

	unsigned char jpeg_buffer[500000];

	if(f_open(&SDFile,file_name,FA_READ)==FR_OK)	//Open the file object with read access
	{
		STM32_UART_CONTROL_WRITE_POL_STRING("\r>>>>>PRINT JPEG>>>>>");

		if(f_read(&SDFile,jpeg_buffer,file_size,0)==FR_OK)
		{
			//Convert YCBCR to RGB twice to fix the broken pixels
			HAL_JPEG_Decode(&hjpeg,jpeg_buffer,file_size,sdram_buffer_main,bmp_screen_size,HAL_MAX_DELAY);

			STM32_TFT_LTDC_microSD_JPEG_INFO();

			STM32_TFT_LTDC_DMA2D_INITIAL(JPEG_Info.ImageWidth,JPEG_Info.ChromaSubsampling);
			STM32_TFT_LTDC_DMA2D_WRITE(sdram_buffer_main,x,y,JPEG_Info.ImageWidth,JPEG_Info.ImageHeight);
		}
		else
		{
			STM32_UART_CONTROL_WRITE_POL_STRING("\rread error!!!");
		}

        f_close(&SDFile);	//Close the file object
	}
	else
	{
		STM32_UART_CONTROL_WRITE_POL_STRING("\ropen file error");
	}
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_TFT_LTDC_microSD_JPEG_INFO(void)
{
	HAL_JPEG_GetInfo(&hjpeg,&JPEG_Info);
    STM32_UART_CONTROL_WRITE_POL_STRING("\rJPEG file info:");

    STM32_UART_CONTROL_WRITE_POL_STRING("\rWidth             = ");
    STM32_UART_CONTROL_WRITE_NORMAL_NUMBER(JPEG_Info.ImageWidth);

    STM32_UART_CONTROL_WRITE_POL_STRING("\rHeight            = ");
    STM32_UART_CONTROL_WRITE_NORMAL_NUMBER(JPEG_Info.ImageHeight);

    STM32_UART_CONTROL_WRITE_POL_STRING("\rChromaSubsampling = ");
    switch(JPEG_Info.ChromaSubsampling)
    {
    	case JPEG_444_SUBSAMPLING:	STM32_UART_CONTROL_WRITE_POL_STRING("4:4:4");			break;
    	case JPEG_420_SUBSAMPLING:	STM32_UART_CONTROL_WRITE_POL_STRING("4:2:0");			break;
    	case JPEG_422_SUBSAMPLING:	STM32_UART_CONTROL_WRITE_POL_STRING("4:2:2");			break;
    }

    STM32_UART_CONTROL_WRITE_POL_STRING("\rColorSpace        = ");
    switch(JPEG_Info.ColorSpace)
    {
    	case JPEG_GRAYSCALE_COLORSPACE:	STM32_UART_CONTROL_WRITE_POL_STRING("GRAYSCALE");	break;
    	case JPEG_YCBCR_COLORSPACE:		STM32_UART_CONTROL_WRITE_POL_STRING("YCBCR");		break;
    	case JPEG_CMYK_COLORSPACE:		STM32_UART_CONTROL_WRITE_POL_STRING("CMYK");		break;
    }

    STM32_UART_CONTROL_WRITE_POL_STRING("\rImageQuality (%)  = ");
    STM32_UART_CONTROL_WRITE_NORMAL_NUMBER(JPEG_Info.ImageQuality);
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_TFT_LTDC_DMA2D_INITIAL(unsigned int xsize,unsigned long ChromaSampling)
{
	unsigned long cssMode =DMA2D_CSS_420,inputLineOffset=0;

	if(ChromaSampling == JPEG_420_SUBSAMPLING)
	{
		cssMode = DMA2D_CSS_420;

		inputLineOffset = xsize % 16;
		if(inputLineOffset != 0)
		{
			inputLineOffset = 16 - inputLineOffset;
		}
	}
	else if(ChromaSampling == JPEG_444_SUBSAMPLING)
	{
		cssMode = DMA2D_NO_CSS;

		inputLineOffset = xsize % 8;
		if(inputLineOffset != 0)
		{
			inputLineOffset = 8 - inputLineOffset;
		}
	}
	else if(ChromaSampling == JPEG_422_SUBSAMPLING)
	{
		cssMode = DMA2D_CSS_422;

		inputLineOffset = xsize % 16;
		if(inputLineOffset != 0)
		{
			inputLineOffset = 16 - inputLineOffset;
		}
	}

	hdma2d.Init.Mode=DMA2D_M2M_PFC;	//Memory to memory convert
	hdma2d.Init.OutputOffset = BSP_LCD_GetXSize() - xsize;

	hdma2d.LayerCfg[1].AlphaMode = DMA2D_NO_MODIF_ALPHA;
	hdma2d.LayerCfg[1].InputColorMode = DMA2D_INPUT_YCBCR;
	hdma2d.LayerCfg[1].ChromaSubSampling = cssMode;
	hdma2d.LayerCfg[1].InputOffset = inputLineOffset;

	/* DMA2D Initialization */
	HAL_DMA2D_Init(&hdma2d);
	HAL_DMA2D_ConfigLayer(&hdma2d,1);
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_TFT_LTDC_DMA2D_WRITE(unsigned long *pSrc,unsigned int x,unsigned int y,unsigned int xsize,unsigned int ysize)
{
	unsigned long destination=((uint32_t *)(hLtdcHandler.LayerCfg[0].FBStartAdress)) + (x + y * BSP_LCD_GetXSize()) * 2;

	HAL_DMA2D_Start(&hdma2d,(uint32_t)pSrc,destination,xsize,ysize);
	HAL_DMA2D_PollForTransfer(&hdma2d,10);
}
