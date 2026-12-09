//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                           STM32   -   microSD FUNCTIONS-FILES BROWSER                              	    //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_microSD_FATFS_BROWSER_ACTIONS(unsigned char folder,unsigned char action);
unsigned char STM32_microSD_FATFS_FIND_FILE_BY_INDEX(unsigned char folder,unsigned long file_index);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_microSD_FATFS_BROWSER_ACTIONS(unsigned char folder,unsigned char action)
{
	switch(action)
	{
		case 'r':
			if(folder==microSD_scan_MAIN_folder)
			{
				STM32_microSD_FATFS_RENAME_FILE(folder);
			}
			break;
		case 't':
			STM32_microSD_FATFS_CHANGE_FILE_ATTRIBUTE(folder);
			break;
		case 'y':
			switch(folder)
			{
				case microSD_scan_MAIN_folder:
					STM32_UART_CONTROL_WRITE_POL_STRING("\rMove file to trash:");
					STM32_microSD_FATFS_MOVE_FILE(microSD_scan_MAIN_folder,microSD_scan_DELETED_FILES_folder);
					number_of_files=microSD_total_files_MAIN_folder;
					break;
				case microSD_scan_BACKUP_folder:
					STM32_UART_CONTROL_WRITE_POL_STRING("\rMove file to trash:");
					STM32_microSD_FATFS_MOVE_FILE(microSD_scan_BACKUP_folder,microSD_scan_DELETED_FILES_folder);
					number_of_files=microSD_total_files_BACKUP_folder;
					break;
				case microSD_scan_DELETED_FILES_folder:
					STM32_UART_CONTROL_WRITE_POL_STRING("\rRestore file from trash:");
					STM32_microSD_FATFS_MOVE_FILE(microSD_scan_DELETED_FILES_folder,microSD_scan_MAIN_folder);
					number_of_files=microSD_total_files_DELETED_FILES_folder;
					break;
			}

			if(number_of_files==0)
			{
				uart_buffer[0]='e';	//Stop
				STM32_UART_CONTROL_WRITE_POL_STRING("\rFATFS the folder is empty");
			}
			else
			{
				microSD_FAT32_file_INDEX=1;	//Reset
			}
			break;
		case 'c':
			if(folder==microSD_scan_MAIN_folder)
			{
				STM32_microSD_FATFS_COPY_FILE(microSD_scan_MAIN_folder,microSD_scan_BACKUP_folder);
			}
			break;
		case 'j':
			if(folder==microSD_scan_DELETED_FILES_folder)
			{
				STM32_microSD_FATFS_DELETE_FILE(folder);

				number_of_files=microSD_total_files_DELETED_FILES_folder;

				if(number_of_files==0)
				{
					uart_buffer[0]='e';	//Stop
					STM32_UART_CONTROL_WRITE_POL_STRING("\rFATFS the folder is empty");
				}
				else
				{
					microSD_FAT32_file_INDEX=1;	//Reset
				}
			}
			break;
		case 'k':
			STM32_microSD_FATFS_READ_FILE_FROM_BROWSER(folder);
			break;
		case 'p':
			STM32_microSD_FATFS_WRITE_TO_FILE(folder,microSD_write_to_file_continue);
			break;
	}
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned char STM32_microSD_FATFS_FIND_FILE_BY_INDEX(unsigned char folder,unsigned long file_index)
{
	/*
	 * Scan for the file, and upload the file properties ('FILINFO' (fno.???)).
	 */
	unsigned char flag=0;
	unsigned long count=1;

	switch(folder)
	{
		case microSD_scan_MAIN_folder:			retSD=f_opendir(&dir,"PC_MAIN");			break;
		case microSD_scan_BACKUP_folder:		retSD=f_opendir(&dir,"PC_BACKUP");			break;
		case microSD_scan_DELETED_FILES_folder:	retSD=f_opendir(&dir,"PC_DELETED_FILES");	break;
		case microSD_scan_SYSTEM_folder:		retSD=f_opendir(&dir,"PC_SYSTEM");			break;
	}

	if(retSD==FR_OK)
	{
		do
		{
			retSD=f_readdir(&dir,&fno);
			if(retSD==FR_OK && fno.fname[0]!=0)
			{
				if(count<file_index)
				{
					count++;
				}
				else
				{
					flag=1;	//Stop
				}
			}
		}
		while(fno.fname[0]!=0 && flag==0);
	}
	else
	{
		STM32_UART_CONTROL_WRITE_POL_STRING("\rFATFS open folder error");
	}

	f_closedir(&dir);

	return flag;	//'0'-the file wasn't found, '1'-the file found
}
