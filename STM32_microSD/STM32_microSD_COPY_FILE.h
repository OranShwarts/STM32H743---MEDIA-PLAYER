//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                            		STM32   -   microSD COPY FILE                                         	//
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

/*
 * Very important:
 * Copying a file won't copy the attribute to the new file, it will be only "archive".
 */

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_microSD_FATFS_COPY_FILE(unsigned char source_folder,unsigned char destination_folder);
void STM32_microSD_FATFS_COPY_FILE_PROGRES(unsigned long long current_file_size,unsigned long long original_file_size);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_microSD_FATFS_COPY_FILE(unsigned char source_folder,unsigned char destination_folder)
{
	FIL fsrc,fdst;

	unsigned char buffer_2_place,save_place,flag,keep_file_name[256];
	unsigned int count,number,limit;
	signed long long file_size,keep_file_size;

	if(microSD_CD_READ_PIN==0 && microSD_initialize_flag==microSD_INITIALIZE)
	{
		if(fno.fattrib==AM_ARC || fno.fattrib==AM_HID || (fno.fattrib==AM_ARC + AM_HID))	//ARCHIVE or HIDDEN
		{
			STM32_microSD_SLOW_SPEED();
			HAL_Delay(10);

			STM32_microSD_FATFS_SET_SOURCE_FILE_NAME(source_folder);
			save_place=STM32_microSD_FATFS_SET_DESTINATION_FILE_NAME(destination_folder);

			keep_file_size=fno.fsize;

			//Check for free space for the file
			if(keep_file_size<microSD_capacity_free)
			{
				//Add the file's name to the buffer
				limit=strlen(fno.fname);
				for(count=0;count<limit;count++)
				{
					keep_file_name[count]=fno.fname[count];
				}

				//Sign the end of string
				keep_file_name[count]=0;

				//////////////////
				STM32_UART_CONTROL_WRITE_POL_STRING("\rFile saved name:");
				STM32_UART_CONTROL_WRITE_POL_WITH_SIZE(keep_file_name,limit);
				//////////////////

				//Check if the file exist
				flag=0;
				count=1;
				do
				{
					retSD=f_stat(SeCoNdArY_BuFFeR,&fno);
					if(retSD==FR_OK)
					{
						STM32_UART_CONTROL_WRITE_POL_STRING("\rmicroSD copy file - already exist");

						buffer_2_place=save_place;

						//Add the number to the file's name
						number=count;
						SeCoNdArY_BuFFeR[buffer_2_place]=(number/1000)+0x30;	//Higher character
						buffer_2_place++;
						number=number % 1000;
						SeCoNdArY_BuFFeR[buffer_2_place]=(number/100)+0x30;
						buffer_2_place++;
						number=number % 100;
						SeCoNdArY_BuFFeR[buffer_2_place]=(number/10)+0x30;
						buffer_2_place++;
						number=number % 10;
						SeCoNdArY_BuFFeR[buffer_2_place]=number+0x30;         //Smallest character
						buffer_2_place++;

						SeCoNdArY_BuFFeR[buffer_2_place]='_';         //Smallest character
						buffer_2_place++;

						//Add the file's name to buffer #2
						limit=strlen(keep_file_name);
						for(number=0;number<limit;number++)
						{
							SeCoNdArY_BuFFeR[buffer_2_place]=keep_file_name[number];

							buffer_2_place++;
						}

						//Sign the end of string
						SeCoNdArY_BuFFeR[buffer_2_place]=0;

						count++;
					}
					else
					{
						flag=1;	//Stop
					}
				}
				while(flag==0);

				//Make the action to copy the file
				STM32_UART_CONTROL_WRITE_POL_STRING("\rProcessing...");

				//Open source file
				retSD=f_open(&fsrc,MaiN_BuFFeR,FA_READ);
				if(retSD==FR_OK)
				{
					//Create destination file
					retSD=f_open(&fdst,SeCoNdArY_BuFFeR,FA_WRITE | FA_CREATE_ALWAYS);
					if(retSD==FR_OK)
					{
						//Copy source to destination
						file_size=keep_file_size;

						microSD_led_busy=0;

						while(file_size>0)
						{
							STM32_microSD_BUSY_LED();

							STM32_microSD_FATFS_COPY_FILE_PROGRES(file_size,keep_file_size);

							if(file_size>=512)
							{
								count=512;
							}
							else
							{
								count=file_size;
							}

							if(f_read(&fsrc,MaiN_BuFFeR,count,0)==FR_OK)	//Read one sector, or less
							{
								retSD=f_write(&fdst,MaiN_BuFFeR,count,0);	//Write one sector, or less
								if(retSD==FR_OK)
								{
									file_size=file_size - 512;
								}
								else
								{
									STM32_UART_CONTROL_WRITE_POL_STRING("\rwrite error!!!");
									keep_file_size=keep_file_size - file_size;
									file_size=-2000;	//Stop
								}
							}
							else
							{
								STM32_UART_CONTROL_WRITE_POL_STRING("\rread error!!!");
								keep_file_size=keep_file_size - file_size;
								file_size=-2000;	//Stop
							}
						}
					}
					else
					{
						STM32_UART_CONTROL_WRITE_POL_STRING("\rcreate file error!!!");
						file_size=-1000;	//Error
					}
				}
				else
				{
					STM32_UART_CONTROL_WRITE_POL_STRING("\ropen source file error!!!");
					file_size=-1000;	//Error
				}

				/* Close open files */
				f_close(&fsrc);
				f_close(&fdst);

				HAL_Delay(1);

				if(file_size==-2000)	//An error found during the copy
				{
					if(f_unlink(SeCoNdArY_BuFFeR)==FR_OK)
					{
						STM32_UART_CONTROL_WRITE_POL_STRING("\rthe file deleted");
					}
					else
					{
						STM32_UART_CONTROL_WRITE_POL_STRING("\rerror - couldn't delete the file");

						switch(destination_folder)
						{
							case microSD_scan_MAIN_folder:			microSD_total_files_MAIN_folder++;			break;
							case microSD_scan_BACKUP_folder:		microSD_total_files_BACKUP_folder++;		break;
							case microSD_scan_DELETED_FILES_folder:	microSD_total_files_DELETED_FILES_folder++;	break;
						}

						STM32_microSD_FATFS_UPDATE_FREE_USED_SPACE(microSD_update_free_used_space_action_increase,keep_file_size);
					}
				}

				if(file_size<=0 && file_size!=-1000 && file_size!=-2000)	//File copied without errors
				{
					switch(destination_folder)
					{
						case microSD_scan_MAIN_folder:			microSD_total_files_MAIN_folder++;			break;
						case microSD_scan_BACKUP_folder:		microSD_total_files_BACKUP_folder++;		break;
						case microSD_scan_DELETED_FILES_folder:	microSD_total_files_DELETED_FILES_folder++;	break;
					}

					STM32_microSD_FATFS_UPDATE_FREE_USED_SPACE(microSD_update_free_used_space_action_increase,keep_file_size);

					STM32_microSD_FATFS_SET_TIMESTAMP(SeCoNdArY_BuFFeR);

					STM32_UART_CONTROL_WRITE_POL_STRING("\rmicroSD copy file done!");
				}
				else
				{
					STM32_UART_CONTROL_WRITE_POL_STRING("\rmicroSD copy file failed!");
				}
			}
			else
			{
				STM32_UART_CONTROL_WRITE_POL_STRING("\rmicroSD copy file denied - no free space");
			}

			microSD_LED_FREE;

			STM32_microSD_HIGH_SPEED();
			HAL_Delay(10);
		}
		else
		{
			STM32_UART_CONTROL_WRITE_POL_STRING("\rmicroSD copy can't be done! due to:");
			STM32_microSD_FATFS_ATTRIBUTE_ERROR();
		}
	}
	else
	{
		STM32_microSD_FATFS_CHECK_CONNECTION_AND_READY();
	}
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_microSD_FATFS_COPY_FILE_PROGRES(unsigned long long current_file_size,unsigned long long original_file_size)
{
	unsigned char progres;
    float cal;

    cal=(current_file_size * 100.0) / original_file_size;
    progres=(int)cal;

    STM32_UART_CONTROL_WRITE_POL_STRING(" ");
    STM32_UART_CONTROL_WRITE_NORMAL_NUMBER(100 - progres);
    STM32_UART_CONTROL_WRITE_POL_STRING("%...");
}

