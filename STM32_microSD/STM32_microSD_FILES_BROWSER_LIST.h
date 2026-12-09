//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                           STM32   -   microSD FILES BROWSER LIST                                    	    //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

/*
 * The function 'STM32_microSD_FATFS_FILES_BROWSER_LIST()',
 * is a browser for files, as a list, with 2 files or more on the screen.
 */

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_microSD_FATFS_FILES_BROWSER_LIST(unsigned char files_on_screen,unsigned char folder);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_microSD_FATFS_FILES_BROWSER_LIST(unsigned char files_on_screen,unsigned char folder)
{
	unsigned char found,count,selection,limit;
	unsigned int data;
	unsigned long last_screen,screen_index,screen_max,selected_file,compare,save_file_index;

	if(microSD_CD_READ_PIN==0 && microSD_initialize_flag==microSD_INITIALIZE)
	{
		STM32_UART_CONTROL_WRITE_POL_STRING("\rFATFS browser (LIST) for ");
		switch(folder)
		{
			case microSD_scan_MAIN_folder:
				number_of_files=microSD_total_files_MAIN_folder;
				STM32_UART_CONTROL_WRITE_POL_STRING("'PC_MAIN':");
				break;
			case microSD_scan_BACKUP_folder:
				number_of_files=microSD_total_files_BACKUP_folder;
				STM32_UART_CONTROL_WRITE_POL_STRING("'PC_BACKUP':");
				break;
			case microSD_scan_DELETED_FILES_folder:
				number_of_files=microSD_total_files_DELETED_FILES_folder;
				STM32_UART_CONTROL_WRITE_POL_STRING("'PC_DELETED_FILES':");
				break;
		}

		/* Calculate the number of files on the last screen */
		last_screen=number_of_files / files_on_screen;
		last_screen=last_screen * files_on_screen;
		last_screen=number_of_files - last_screen;	//The number of files on the last screen
		if(last_screen==0)
		{
			last_screen=files_on_screen;

		}

		/* Calculate the number of screens to show all files */
		screen_max=number_of_files / files_on_screen;
		screen_index=number_of_files % files_on_screen;
		if(screen_index>0)
		{
			screen_max++;	//Add the last screen
		}

		if(number_of_files>0)
		{
			/* Scan all files in the folder */
			microSD_FAT32_file_INDEX=1;	//Reset

			screen_index=1;	//Reset

			do
			{
				STM32_UART_CONTROL_WRITE_POL_STRING("\r\r*************\rSCREEN index: ");
				STM32_UART_CONTROL_WRITE_NORMAL_NUMBER(screen_index);
				STM32_UART_CONTROL_WRITE_POL_STRING(" / ");
				STM32_UART_CONTROL_WRITE_NORMAL_NUMBER(screen_max);
				STM32_UART_CONTROL_WRITE_POL_STRING("   Total files: ");
				STM32_UART_CONTROL_WRITE_NORMAL_NUMBER(number_of_files);
				STM32_UART_CONTROL_WRITE_POL_STRING("\r*************");

				found=1;

				for(count=0;count<files_on_screen && found==1 && microSD_FAT32_file_INDEX<=number_of_files;count++)
				{
					STM32_UART_CONTROL_WRITE_POL_STRING("\rFATFS index:  ");
					STM32_UART_CONTROL_WRITE_NORMAL_NUMBER(microSD_FAT32_file_INDEX);

					found=STM32_microSD_FATFS_FIND_FILE_BY_INDEX(folder,microSD_FAT32_file_INDEX);
					if(found==1)
					{
						STM32_UART_CONTROL_WRITE_POL_STRING(" name: ");
						data=strlen(fno.fname);
						STM32_UART_CONTROL_WRITE_POL_WITH_SIZE(fno.fname,data);

						microSD_FAT32_file_INDEX++;
					}
					else
					{
						found=0;
					}
				}

				microSD_FAT32_file_INDEX--;

				if(screen_index==screen_max)
				{
					limit=last_screen;
				}
				else
				{
					limit=files_on_screen;
				}

				/*
				 * To go to the next screen, press 'u' and 'enter'.
				 * To go to the next previous, press 'd' and 'enter'.
				 * To exit, press 'e' and 'enter'.
				 * To choose a file from the list in each screen, press the number of it's place,
				 * than 'enter'.
				 */
				do
				{
					STM32_microSD_GET_CHARACTERS(2);

					//Not up, down or exit - it's a number of file:
					if(SeCoNdArY_BuFFeR[0]!='u' && SeCoNdArY_BuFFeR[0]!='d' && SeCoNdArY_BuFFeR[0]!='e')
					{
						selection=atoi(SeCoNdArY_BuFFeR);	//Convert string to int
						STM32_UART_CONTROL_WRITE_POL_STRING("\rFile number:");
						STM32_UART_CONTROL_WRITE_NORMAL_NUMBER(selection);

						if(selection>limit)
						{
							STM32_UART_CONTROL_WRITE_POL_STRING("\rFile selected is out of range!");
						}
					}
				}
				while(SeCoNdArY_BuFFeR[0]!='u' && SeCoNdArY_BuFFeR[0]!='d' && SeCoNdArY_BuFFeR[0]!='e' &&
					 (selection<0 || selection>limit));

				if(SeCoNdArY_BuFFeR[0]=='u' || SeCoNdArY_BuFFeR[0]=='d' || SeCoNdArY_BuFFeR[0]=='e')
				{
					STM32_UART_CONTROL_WRITE_POL_STRING("\rup/down/exit");
					switch(SeCoNdArY_BuFFeR[0])
					{
	                	case 'u':                                       /*INDEX UP*/
	                		if(microSD_FAT32_file_INDEX<number_of_files)
	                		{
	                			microSD_FAT32_file_INDEX++;
	                		}
	                		else
	                		{
	                			microSD_FAT32_file_INDEX=1;   //Reset the index
	                		}

	                		screen_index++;
	                		if(screen_index>screen_max)	//The last screen
	                		{
	                			screen_index=1;	//Reset
	                		}
	                		break;
	                	case 'd':                                       /*INDEX DOWN*/
	                		if(screen_index==screen_max && screen_index>1)	//The last screen
	                		{
	                			screen_index--;

	                			//One screen backward from last screen
	                			microSD_FAT32_file_INDEX=number_of_files - last_screen - files_on_screen + 1;
	                		}
	                		else	//Not the last screen
	                		{
	                			if(screen_index>1)	//We have at list 1 more screen backward
	                			{
	                				screen_index--;

	                				//One screen backward from current screen
	                				microSD_FAT32_file_INDEX=microSD_FAT32_file_INDEX - (files_on_screen * 2) + 1;
	                			}
	                			else
	                			{
	                				screen_index=screen_max;	//The last screen

	                				//Return to the last screen
	                				if(last_screen==0)
	                				{
	                					microSD_FAT32_file_INDEX=1;
	                				}
	                				else
	                				{
	                					microSD_FAT32_file_INDEX=number_of_files - last_screen + 1;
	                				}
	                			}
	                		}
					}
				}
				else
				{
					STM32_UART_CONTROL_WRITE_POL_STRING("\rselected file: ");
					selected_file=files_on_screen - selection;
					selected_file=(screen_index * files_on_screen) - selected_file;
					STM32_UART_CONTROL_WRITE_NORMAL_NUMBER(selected_file);

					found=STM32_microSD_FATFS_FIND_FILE_BY_INDEX(folder,selected_file);
					if(found==1)
					{
						STM32_UART_CONTROL_WRITE_POL_STRING("\rselect the action");

						do
						{
							STM32_UART_CONTROL_READ_POL(1);
						}
						while(uart_buffer[0]!='r'
								&& uart_buffer[0]!='t'
								&& uart_buffer[0]!='y'
								&& uart_buffer[0]!='c'
								&& uart_buffer[0]!='j'
								&& uart_buffer[0]!='k'
								&& uart_buffer[0]!='p'
								&& uart_buffer[0]!='v'
								&& uart_buffer[0]!='e');

						if(uart_buffer[0]!='e')
						{
							compare=number_of_files;

							/* Save the file index before the actions */
							save_file_index=microSD_FAT32_file_INDEX;

							STM32_microSD_FATFS_BROWSER_ACTIONS(folder,uart_buffer[0]);

							/* Return the file index after the actions */
							microSD_FAT32_file_INDEX=save_file_index;

							if(uart_buffer[0]=='v')
							{
								STM32_microSD_FATFS_READ_FILE_PROPERTIES();

								do
								{
									STM32_UART_CONTROL_READ_POL(1);
								}
								while(uart_buffer[0]!='e');
							}
						}
						else
						{
							STM32_UART_CONTROL_WRITE_POL_STRING("\rOptions exit");
						}

						if(number_of_files>0)
						{
							if(number_of_files==compare)	//The number of file has not changed
							{
								if(screen_index==screen_max)	//The last screen
								{
									microSD_FAT32_file_INDEX=microSD_FAT32_file_INDEX - last_screen + 1;
								}
								else	//Not the last screen
								{
									microSD_FAT32_file_INDEX=microSD_FAT32_file_INDEX - files_on_screen + 1;
								}
							}
							else	//The number of file has changed
							{
								/* Calculate the number of files on the last screen */
								last_screen=number_of_files / files_on_screen;
								last_screen=last_screen * files_on_screen;
								last_screen=number_of_files - last_screen;	//The number of files on the last screen
								if(last_screen==0)
								{
									last_screen=files_on_screen;
								}

								/* Calculate the number of screens to show all files */
								screen_max=number_of_files / files_on_screen;
								screen_index=number_of_files % files_on_screen;
								if(screen_index>0)
								{
									screen_max++;	//Add the last screen
								}

								microSD_FAT32_file_INDEX=1;	//Reset

								screen_index=1;	//Reset
							}
						}
						else
						{
							SeCoNdArY_BuFFeR[0]='e';	//Stop
							STM32_UART_CONTROL_WRITE_POL_STRING("\rFATFS the folder is empty");
						}
					}
				}
			}
			while(SeCoNdArY_BuFFeR[0]!='e');
			STM32_UART_CONTROL_WRITE_POL_STRING("\rFATFS browser exit");
		}
		else
		{
			STM32_UART_CONTROL_WRITE_POL_STRING("\rFATFS the folder is empty");
		}

		//Reset the FATFS
		STM32_microSD_FATFS_UNINITIAL();
		HAL_Delay(100);
		STM32_microSD_FATFS_INITIAL();
	}
	else
	{
		STM32_microSD_FATFS_CHECK_CONNECTION_AND_READY();
	}
}
