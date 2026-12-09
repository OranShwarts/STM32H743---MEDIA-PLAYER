//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                            		STM32   -   microSD MOVE FILE                                        	//
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_microSD_FATFS_MOVE_FILE(unsigned char source_folder,unsigned char destination_folder);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_microSD_FATFS_MOVE_FILE(unsigned char source_folder,unsigned char destination_folder)
{
	if(microSD_CD_READ_PIN==0 && microSD_initialize_flag==microSD_INITIALIZE)
	{
		if(fno.fattrib==AM_ARC || fno.fattrib==AM_HID || (fno.fattrib==AM_ARC + AM_HID))	//ARCHIVE or HIDDEN
		{
			STM32_microSD_SLOW_SPEED();
			HAL_Delay(10);

			STM32_microSD_FATFS_SET_SOURCE_FILE_NAME(source_folder);
			STM32_microSD_FATFS_SET_DESTINATION_FILE_NAME(destination_folder);

			microSD_LED_BUSY;

			//Make the action to move the file
			retSD=f_rename(MaiN_BuFFeR,SeCoNdArY_BuFFeR);

			microSD_LED_FREE;

			if(retSD==FR_OK)
			{
				//Update to number of files
				switch(source_folder)
				{
					case microSD_scan_MAIN_folder:			microSD_total_files_MAIN_folder--;			break;
					case microSD_scan_BACKUP_folder:		microSD_total_files_BACKUP_folder--;		break;
					case microSD_scan_DELETED_FILES_folder:	microSD_total_files_DELETED_FILES_folder--;	break;
				}
				switch(destination_folder)
				{
					case microSD_scan_MAIN_folder:			microSD_total_files_MAIN_folder++;			break;
					case microSD_scan_BACKUP_folder:		microSD_total_files_BACKUP_folder++;		break;
					case microSD_scan_DELETED_FILES_folder:	microSD_total_files_DELETED_FILES_folder++;	break;
				}

				STM32_microSD_FATFS_SET_TIMESTAMP(SeCoNdArY_BuFFeR);

				STM32_UART_CONTROL_WRITE_POL_STRING("\rmicroSD move file done!");
			}
			else
			{
				if(retSD==FR_EXIST)
				{
					STM32_UART_CONTROL_WRITE_POL_STRING("\rmicroSD move file - already exist");
				}
				else
				{
					STM32_UART_CONTROL_WRITE_POL_STRING("\rmicroSD move file error");
				}
			}

			STM32_microSD_HIGH_SPEED();
			HAL_Delay(10);
		}
		else
		{
			STM32_UART_CONTROL_WRITE_POL_STRING("\rmicroSD move can't be done! due to:");
			STM32_microSD_FATFS_ATTRIBUTE_ERROR();
		}
	}
	else
	{
		STM32_microSD_FATFS_CHECK_CONNECTION_AND_READY();
	}
}
