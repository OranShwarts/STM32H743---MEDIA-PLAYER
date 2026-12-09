//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                           STM32   -   microSD FILES BROWSER PROPERTIES                             	    //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

/*
 * The function 'STM32_microSD_FATFS_FILES_BROWSER_WITH_PROPERTIES()',
 * is a browser for files, to show their properties, one file on the screen.
 */

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_microSD_FATFS_FILES_BROWSER_WITH_PROPERTIES(unsigned char folder);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_microSD_FATFS_FILES_BROWSER_WITH_PROPERTIES(unsigned char folder)
{
	unsigned char found;
	signed long long file_size;

	if(microSD_CD_READ_PIN==0 && microSD_initialize_flag==microSD_INITIALIZE)
	{
		STM32_UART_CONTROL_WRITE_POL_STRING("\rFATFS browser (PROPERTIES) for ");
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

		if(number_of_files>0)
		{
			/* Scan all files in the folder */
			microSD_FAT32_file_INDEX=1;	//Reset

			do
			{
				STM32_UART_CONTROL_WRITE_POL_STRING("\r\rFile index:");
				STM32_UART_CONTROL_WRITE_NORMAL_NUMBER(microSD_FAT32_file_INDEX);
				STM32_UART_CONTROL_WRITE_POL_STRING(" / ");
				STM32_UART_CONTROL_WRITE_NORMAL_NUMBER(number_of_files);

				found=STM32_microSD_FATFS_FIND_FILE_BY_INDEX(folder,microSD_FAT32_file_INDEX);
				if(found==1)
				{
					STM32_microSD_FATFS_READ_FILE_PROPERTIES();
				}

				do
				{
					STM32_UART_CONTROL_READ_POL(1);
				}
				while(uart_buffer[0]!='u'
					  && uart_buffer[0]!='d'
					  && uart_buffer[0]!='r'
					  && uart_buffer[0]!='t'
					  && uart_buffer[0]!='y'
					  && uart_buffer[0]!='c'
					  && uart_buffer[0]!='j'
					  && uart_buffer[0]!='k'
					  && uart_buffer[0]!='p'
					  && uart_buffer[0]!='e');

				switch(uart_buffer[0])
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
	                	break;
	                case 'd':                                       /*INDEX DOWN*/
	                	if(microSD_FAT32_file_INDEX>1)
	                	{
	                		microSD_FAT32_file_INDEX--;
	                	}
	                	else
	                	{
	                		microSD_FAT32_file_INDEX=number_of_files;   //Reset the index
	                	}
	                	break;
				}

				STM32_microSD_FATFS_BROWSER_ACTIONS(folder,uart_buffer[0]);
			}
			while(uart_buffer[0]!='e');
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
