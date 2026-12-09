//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                            	STM32   -   EXTERNAL FLASH W25Q128FV                                  		//
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#define W25Q128_SIZE	16777216	//Bytes
#define W25Q256_SIZE	33554432	//Bytes
#define W25Q512_SIZE	67108864	//Bytes

unsigned long program_bytes;
unsigned long pictures_saved;
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_W25Q_PROGRAM_BMP(unsigned char *file_name,unsigned long w25q_address);
void STM32_W25Q_READ_BMP(unsigned long w25q_address);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_W25Q_PROGRAM_BMP(unsigned char *file_name,unsigned long w25q_address)
{
	unsigned char flag;
	unsigned long max,size,place,bytes_to_read;

	if(f_open(&SDFile,file_name,FA_READ)==FR_OK)	//Open the file object with read access
	{
		STM32_UART_CONTROL_WRITE_POL_STRING("\r>>>>>PROGRAM W25Q>>>>>");
		STM32_UART_CONTROL_WRITE_POL_STRING("\rADDRESS: ");
		STM32_UART_CONTROL_WRITE_NORMAL_NUMBER(w25q_address);

		flag=STM32_TFT_LTDC_READ_BMP_HEADER_FROM_microSD();	//Read the width and height of the picture

		if(flag==1)	//Do when there isn't error while reading the BMP HEADER
		{
			f_lseek(&SDFile,70);	//Move to offset of 70 from top of the file, after the BMP header

			max=picture_width * picture_height * 2;

			for(place=max;place>0;)
			{
				if(place<280000)
				{
					bytes_to_read=place;
				}
				else
				{
					bytes_to_read=280000;
				}

				if(f_read(&SDFile,MCUram_D2_buffer,bytes_to_read,0)==FR_OK)
				{
					if(STM32_W25Q_WAIT_BUSY()==HAL_OK)
					{
						STM32_W25Q_WRITE(MCUram_D2_buffer,w25q_address,bytes_to_read);
					}
					else
					{
						place=0;	//Stop
						STM32_UART_CONTROL_WRITE_POL_STRING("\rprogram error!!!");
					}
				}
				else
				{
					place=0;	//Stop
					STM32_UART_CONTROL_WRITE_POL_STRING("\rread error!!!");
				}

				w25q_address=w25q_address + bytes_to_read;
				place=place - bytes_to_read;

				program_bytes=program_bytes + bytes_to_read;
				STM32_CALCULATE_PERCENTAGE(program_bytes,EXTERNAL_SIZE);
				STM32_UART_CONTROL_WRITE_POL_STRING("\rW25Q MEMORY CAPACITY USED: ");
				STM32_UART_CONTROL_WRITE_NORMAL_NUMBER(precentage_calculation_data);
				STM32_UART_CONTROL_WRITE_POL_STRING(" %");
			}
		}

		pictures_saved++;

		f_close(&SDFile);	//Close the file object
	}
	else
	{
		STM32_UART_CONTROL_WRITE_POL_STRING("\ropen file error");
	}
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_W25Q_READ_BMP(unsigned long w25q_address)
{
	unsigned int x=0,y=0,width=800,height=480;

	uint32_t destination = ((uint32_t *)(hLtdcHandler.LayerCfg[0].FBStartAdress)) + (x + y * BSP_LCD_GetXSize()) * 2;

	hdma2d.Init.Mode=DMA2D_M2M;	//Memory to memory
	hdma2d.Init.OutputOffset = BSP_LCD_GetXSize() - width;

	hdma2d.LayerCfg[1].AlphaMode = DMA2D_NO_MODIF_ALPHA;
	hdma2d.LayerCfg[1].InputColorMode = DMA2D_INPUT_RGB565;
	hdma2d.LayerCfg[1].InputOffset = 0;

	/* DMA2D Initialization */
	HAL_DMA2D_Init(&hdma2d);
	HAL_DMA2D_ConfigLayer(&hdma2d,1);
	HAL_DMA2D_Start(&hdma2d,0x90000000 + w25q_address,destination,width,height);
	HAL_DMA2D_PollForTransfer(&hdma2d,10);
}
