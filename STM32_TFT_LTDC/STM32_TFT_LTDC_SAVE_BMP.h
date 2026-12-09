//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                            		STM32   -   TFT LTDC SAVE BMP                                     		//
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

/*
 * The BMP files are 16 bit.
 */

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_TFT_LTDC_WRITE_FILE_TO_microSD_BMP(void);
unsigned char STM32_TFT_LTDC_WRITE_BMP_HEADER(void);
unsigned char STM32_TFT_LTDC_SAVE_SCREEN(void);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_TFT_LTDC_WRITE_FILE_TO_microSD_BMP(void)
{
	unsigned char flag,comparing_flag;
	unsigned int count,number;
	signed long long file_size;

	if(microSD_CD_READ_PIN==0 && microSD_initialize_flag==microSD_INITIALIZE)
	{
		if(microSD_capacity_free>0)	//Check for free space for the file
		{
			STM32_UART_CONTROL_WRITE_POL_STRING("\r<<<<<SAVE BMP<<<<<");

			STM32_microSD_SLOW_SPEED();
			HAL_Delay(10);

			//Reset the buffers
			STM32_microSD_CLEAR_BUFFER_MaiN_BuFFeR();
			STM32_microSD_CLEAR_BUFFER_SeCoNdArY_BuFFeR();

			//Insert the folder's path (name) with '/' and name to the buffer
			MaiN_BuFFeR[0]='P';MaiN_BuFFeR[1]='C';
			MaiN_BuFFeR[2]='_';
			MaiN_BuFFeR[3]='M';MaiN_BuFFeR[4]='A';MaiN_BuFFeR[5]='I';MaiN_BuFFeR[6]='N';
			MaiN_BuFFeR[7]='/';
			MaiN_BuFFeR[8]='P';MaiN_BuFFeR[9]='i';MaiN_BuFFeR[10]='c';MaiN_BuFFeR[11]='t';MaiN_BuFFeR[12]='u';MaiN_BuFFeR[13]='r';MaiN_BuFFeR[14]='e';
			MaiN_BuFFeR[15]='_';
			MaiN_BuFFeR[16]='s';MaiN_BuFFeR[17]='a';MaiN_BuFFeR[18]='v';MaiN_BuFFeR[19]='e';
			MaiN_BuFFeR[20]='_';
			MaiN_BuFFeR[21]='0';MaiN_BuFFeR[22]='0';MaiN_BuFFeR[23]='0';MaiN_BuFFeR[24]='0';	//Current limit: 9999 files
			MaiN_BuFFeR[25]='.';
			MaiN_BuFFeR[26]='b';MaiN_BuFFeR[27]='m';MaiN_BuFFeR[28]='p';
			MaiN_BuFFeR[29]=0;	//Sign end of string

			//Copy the name for the "rename" function
			for(flag=0;flag<22;flag++)
			{
				fno.fname[flag]=MaiN_BuFFeR[flag + 8];
			}

			//Check if the file exist
			flag=0;
			count=1;
			do
			{
				retSD=f_stat(MaiN_BuFFeR,&fno);
				if(retSD==FR_OK)
				{
					STM32_UART_CONTROL_WRITE_POL_STRING("\rmicroSD copy file - already exist");

					//Add the number to the file's name
					number=count;
					MaiN_BuFFeR[21]=(number/1000)+0x30;	//Higher character
					number=number % 1000;
					MaiN_BuFFeR[22]=(number/100)+0x30;
					number=number % 100;
					MaiN_BuFFeR[23]=(number/10)+0x30;
					number=number % 10;
					MaiN_BuFFeR[24]=number+0x30;		//Smallest character

					count++;
				}
				else
				{
					flag=1;	//Stop
				}
			}
			while(flag==0);

			//Set the number for the "rename" function
			fno.fname[13]=MaiN_BuFFeR[21];
			fno.fname[14]=MaiN_BuFFeR[22];
			fno.fname[15]=MaiN_BuFFeR[23];
			fno.fname[16]=MaiN_BuFFeR[24];
			STM32_UART_CONTROL_WRITE_POL_STRING("\rmicroSD bmp file name as default: ");
			STM32_UART_CONTROL_WRITE_POL_STRING(fno.fname);

			retSD=f_open(&SDFile,MaiN_BuFFeR,FA_WRITE | FA_CREATE_ALWAYS);	//Create the new file + write

			if(retSD==FR_OK)
			{
				//Make the action - write to the file
				comparing_flag=STM32_TFT_LTDC_WRITE_BMP_HEADER();
				if(comparing_flag==1)
				{
					comparing_flag=STM32_TFT_LTDC_SAVE_SCREEN();
					if(comparing_flag==1)
					{
						file_size=(LCD_WIDTH * LCD_HEIGHT * 2) + 70;	//File size=800*480*2=768000 + BMP header (70 bytes)=768070
					}
					else
					{
						file_size=70;	//BMP header (70 bytes)
					}
				}
				else
				{
					file_size=70;	//BMP header (70 bytes)
				}

				/* Close open files */
				f_close(&SDFile);

				HAL_Delay(1);

				microSD_total_files_MAIN_folder++;

				STM32_microSD_FATFS_UPDATE_FREE_USED_SPACE(microSD_update_free_used_space_action_increase,file_size);

				if(comparing_flag==1)
				{
					STM32_microSD_FATFS_SET_TIMESTAMP(MaiN_BuFFeR);

					STM32_UART_CONTROL_WRITE_POL_STRING("\rmicroSD bmp file name: ");
					STM32_UART_CONTROL_WRITE_POL_STRING(fno.fname);

					STM32_microSD_FATFS_RENAME_FILE(microSD_scan_MAIN_folder);
				}

				STM32_UART_CONTROL_WRITE_POL_STRING("\rmicroSD write file done!");
			}
			else
			{
				STM32_UART_CONTROL_WRITE_POL_STRING("\rcreate file error!!!");
			}

			microSD_LED_FREE;

			STM32_microSD_HIGH_SPEED();
			HAL_Delay(10);
		}
		else
		{
			if(microSD_capacity_free==0)
			{
				STM32_UART_CONTROL_WRITE_POL_STRING("\rmicroSD full");
			}
		}
	}
	else
	{
		STM32_microSD_FATFS_CHECK_CONNECTION_AND_READY();
	}
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned char STM32_TFT_LTDC_WRITE_BMP_HEADER(void)
{
	unsigned char flag;

	MCUram_D3_buffer[0] ='B';	MCUram_D3_buffer[1]='M';
	MCUram_D3_buffer[2] =0x46;	MCUram_D3_buffer[3] =0x0B8;	MCUram_D3_buffer[4] =0x0B;	MCUram_D3_buffer[5] =0x00;
	MCUram_D3_buffer[6] =0x00;	MCUram_D3_buffer[7] =0x00;	MCUram_D3_buffer[8] =0x00;	MCUram_D3_buffer[9] =0x00;
	MCUram_D3_buffer[10]=0x46;	MCUram_D3_buffer[11]=0x00;	MCUram_D3_buffer[12]=0x00;	MCUram_D3_buffer[13]=0x00;

	MCUram_D3_buffer[14]=0x38;	MCUram_D3_buffer[15]=0x00;	MCUram_D3_buffer[16]=0x00;	MCUram_D3_buffer[17]=0x00;
	MCUram_D3_buffer[18]=0x20;	MCUram_D3_buffer[19]=0x03;	MCUram_D3_buffer[20]=0x00;	MCUram_D3_buffer[21]=0x00;
	MCUram_D3_buffer[22]=0xE0;	MCUram_D3_buffer[23]=0x01;	MCUram_D3_buffer[24]=0x00;	MCUram_D3_buffer[25]=0x00;
	MCUram_D3_buffer[26]=0x01;	MCUram_D3_buffer[27]=0x00;
	MCUram_D3_buffer[28]=0x10;	MCUram_D3_buffer[29]=0x00;
	MCUram_D3_buffer[30]=0x03;	MCUram_D3_buffer[31]=0x00;	MCUram_D3_buffer[32]=0x00;	MCUram_D3_buffer[33]=0x00;
	MCUram_D3_buffer[34]=0x00;	MCUram_D3_buffer[35]=0xB8;	MCUram_D3_buffer[36]=0x0B;	MCUram_D3_buffer[37]=0x00;
	MCUram_D3_buffer[38]=0xC4;	MCUram_D3_buffer[39]=0x0E;	MCUram_D3_buffer[40]=0x00;	MCUram_D3_buffer[41]=0x00;
	MCUram_D3_buffer[42]=0xC4;	MCUram_D3_buffer[43]=0x0E;	MCUram_D3_buffer[44]=0x00;	MCUram_D3_buffer[45]=0x00;
	MCUram_D3_buffer[46]=0x00;	MCUram_D3_buffer[47]=0x00;	MCUram_D3_buffer[48]=0x00;	MCUram_D3_buffer[49]=0x00;
	MCUram_D3_buffer[50]=0x00;	MCUram_D3_buffer[51]=0x00;	MCUram_D3_buffer[52]=0x00;	MCUram_D3_buffer[53]=0x00;
	MCUram_D3_buffer[54]=0x00;	MCUram_D3_buffer[55]=0xF8;
	MCUram_D3_buffer[56]=0x00;	MCUram_D3_buffer[57]=0x00;
	MCUram_D3_buffer[58]=0xE0;	MCUram_D3_buffer[59]=0x07;
	MCUram_D3_buffer[60]=0x00;	MCUram_D3_buffer[61]=0x00;
	MCUram_D3_buffer[62]=0x1F;	MCUram_D3_buffer[63]=0x00;	MCUram_D3_buffer[64]=0x00;	MCUram_D3_buffer[65]=0x00;
	MCUram_D3_buffer[66]=0x00;	MCUram_D3_buffer[67]=0x00;	MCUram_D3_buffer[68]=0x00;	MCUram_D3_buffer[69]=0x00;

	if(f_write(&SDFile,MCUram_D3_buffer,70,0)==FR_OK)
	{
		flag=1;	//Good
	}
	else
	{
		STM32_UART_CONTROL_WRITE_POL_STRING("\rBMP HEADER write error!!!");
		flag=0;	//Error
	}

	return flag;	//'0'-error, '1'-good
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned char STM32_TFT_LTDC_SAVE_SCREEN(void)
{
	unsigned char flag;
	unsigned int width,data;

	unsigned int x_place,y_place,pixel;

	width=LCD_WIDTH *2;

	microSD_led_busy_counter=0;

	for(y_place=0;y_place<LCD_HEIGHT;y_place++)
	{
		pixel=0;

		for(x_place=0;x_place<LCD_WIDTH;x_place++)
		{
			data=BSP_LCD_ReadPixel(x_place,y_place);
			MCUram_D3_buffer[pixel]=data;	//Low byte
			pixel++;
			data=data >> 8;
			MCUram_D3_buffer[pixel]=data;	//High byte
			pixel++;

			STM32_microSD_BUSY_LED();
		}

		if(f_write(&SDFile,MCUram_D3_buffer,width,0)==FR_OK)
		{
			flag=1;	//Good
		}
		else
		{
			STM32_UART_CONTROL_WRITE_POL_STRING("\rBMP DATA write error!!!");
			y_place=LCD_HEIGHT;	//Stop
			flag=0;	//Error
		}
	}

	return flag;	//'0'-error, '1'-good
}
