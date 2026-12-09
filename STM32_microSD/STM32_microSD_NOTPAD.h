//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                            		STM32   -   microSD NOTPAD                 		                    	//
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned int STM32_microSD_FATFS_NOTPAD(unsigned char *file_name,unsigned int file_size);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned int STM32_microSD_FATFS_NOTPAD(unsigned char *file_name,unsigned int file_size)
{
	unsigned char flag=0;
	unsigned int place,keep_file_size;

	if(microSD_CD_READ_PIN==0 && microSD_initialize_flag==microSD_INITIALIZE)
	{
		if(fno.fattrib==AM_ARC || fno.fattrib==AM_HID || (fno.fattrib==AM_ARC + AM_HID))	//ARCHIVE or HIDDEN
		{
			keep_file_size=file_size;

			if(file_size>0)	//Not new file
			{
				//Read the file and upload to the buffer
				retSD=f_read(&SDFile,SeCoNdArY_BuFFeR,file_size,0);	//Read one sector, or less
				if(retSD==FR_OK)
				{
					STM32_UART_CONTROL_WRITE_POL_STRING("\rData read (");
				}
				else
				{
					STM32_UART_CONTROL_WRITE_POL_STRING("\rread file error");
				}
			}
			else	//New file
			{
				STM32_UART_CONTROL_WRITE_POL_STRING("\rCurrent data (");

				retSD=FR_OK;
			}

			if(retSD==FR_OK)
			{
				STM32_UART_CONTROL_WRITE_NORMAL_NUMBER(file_size);
				STM32_UART_CONTROL_WRITE_POL_STRING("/510): ");
				STM32_UART_CONTROL_WRITE_POL_WITH_SIZE(SeCoNdArY_BuFFeR,file_size);

				//Write to the file
				for(place=file_size;place<510 && flag==0;place++)
				{
					STM32_UART_CONTROL_READ_POL(1);
					if(uart_buffer[0]!=13 && uart_buffer[0]!=8 && uart_buffer[0]!=9)
					{
						SeCoNdArY_BuFFeR[place]=uart_buffer[0];
					}
					else
					{
						switch(uart_buffer[0])
						{
		    				case 13:					//'ENTER' key - for OK
		    					place--;
		    					if(place>keep_file_size)
		    					{
		    						flag=1;				//Stop
		    					}
		    					break;
		    				case 8:						//'BACKSPACE' key - for delete one character
		    					if(place>keep_file_size)
		    					{
		    						place=place - 2;	//Return one place backward (=delete one character)
		    						SeCoNdArY_BuFFeR[place+1]=0;
		    					}
		    					else
		    					{
		    						place--;
		    					}
		    					break;
		    				case 9:						//'TAB' key - for exit
		    					flag=2;					//Stop
		    					STM32_microSD_CLEAR_BUFFER_SeCoNdArY_BuFFeR();
		    					STM32_UART_CONTROL_WRITE_POL_STRING("\rExit");
		    					break;
						}
					}

					if(uart_buffer[0]!=9)
					{
						file_size=place + 1;
						STM32_UART_CONTROL_WRITE_POL_STRING("\rCurrent data (");
						STM32_UART_CONTROL_WRITE_NORMAL_NUMBER(file_size);
						STM32_UART_CONTROL_WRITE_POL_STRING("/510): ");
						STM32_UART_CONTROL_WRITE_POL_WITH_SIZE(SeCoNdArY_BuFFeR,place+1);
					}
				}

				/*
				 * flag='0': 510 bytes wrote
				 * flag='1': exit and save
				 * flag='2': exit without saving
				 */
				switch(flag)
				{
					case 0:
						STM32_UART_CONTROL_WRITE_POL_STRING("\rDo you want to save changes? (Y/N)");
						do
						{
							STM32_UART_CONTROL_READ_POL(1);
						}
						while(uart_buffer[0]!='Y' && uart_buffer[0]!='N');
						if(uart_buffer[0]=='N')
						{
							file_size=keep_file_size;
							break;
						}
					case 1:
						STM32_UART_CONTROL_WRITE_POL_STRING("\rFinal:");
						STM32_UART_CONTROL_WRITE_POL_WITH_SIZE(SeCoNdArY_BuFFeR,place);

						if(f_lseek(&SDFile,0)==FR_OK)
						{
							if(f_write(&SDFile,SeCoNdArY_BuFFeR,file_size,0)==FR_OK)
							{
								STM32_UART_CONTROL_WRITE_POL_STRING("\rDATA SAVED!");
							}
							else
							{
								STM32_UART_CONTROL_WRITE_POL_STRING("\rSAVED ERROR");
							}
						}
						else
						{
							STM32_UART_CONTROL_WRITE_POL_STRING("\rPointer ERROR");
						}
						break;
					case 2:
						STM32_UART_CONTROL_WRITE_POL_STRING("\rWrite to the file canceled");

						file_size=keep_file_size;
						break;
				}
			}
		}
		else
		{
			STM32_UART_CONTROL_WRITE_POL_STRING("\rmicroSD write can't be done! due to:");
			STM32_microSD_FATFS_ATTRIBUTE_ERROR();
		}
	}
	else
	{
		STM32_microSD_FATFS_CHECK_CONNECTION_AND_READY();
	}

	return file_size;
}
