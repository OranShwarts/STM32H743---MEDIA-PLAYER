//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                            		STM32   -   microSD DELETE FILE                                        	//
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_microSD_FATFS_DELETE_FILE(unsigned char folder);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_microSD_FATFS_DELETE_FILE(unsigned char folder)
{
	unsigned long long file_size;

	if(microSD_CD_READ_PIN==0 && microSD_initialize_flag==microSD_INITIALIZE)
	{
		if(fno.fattrib==AM_ARC || fno.fattrib==AM_HID || (fno.fattrib==AM_ARC + AM_HID))	//ARCHIVE or HIDDEN
		{
			STM32_microSD_SLOW_SPEED();
			HAL_Delay(10);

			STM32_microSD_FATFS_SET_SOURCE_FILE_NAME(folder);

			STM32_UART_CONTROL_WRITE_POL_STRING("\rPress 'y'/'n'");
			STM32_UART_CONTROL_WRITE_POL_STRING("\r(If pressing 'y' - the file will delete forever)");
			do
			{
				STM32_UART_CONTROL_READ_POL(1);
			}
			while(uart_buffer[0]!='y' && uart_buffer[0]!='n');

			if(uart_buffer[0]=='y')
			{
				if(f_unlink(MaiN_BuFFeR)==FR_OK)
				{
					STM32_UART_CONTROL_WRITE_POL_STRING("\rthe file deleted!");

					switch(folder)
					{
						case microSD_scan_MAIN_folder:			microSD_total_files_MAIN_folder--;			break;
						case microSD_scan_BACKUP_folder:		microSD_total_files_BACKUP_folder--;		break;
						case microSD_scan_DELETED_FILES_folder:	microSD_total_files_DELETED_FILES_folder--;	break;
					}

					file_size=fno.fsize;

					STM32_microSD_FATFS_UPDATE_FREE_USED_SPACE(microSD_update_free_used_space_action_decrease,file_size);
				}
				else
				{
					STM32_UART_CONTROL_WRITE_POL_STRING("\rmicroSD delete file failed!");
				}
			}
			else
			{
				STM32_UART_CONTROL_WRITE_POL_STRING("\rmicroSD delete file canceled");
			}

			STM32_microSD_HIGH_SPEED();
			HAL_Delay(10);
		}
		else
		{
			STM32_UART_CONTROL_WRITE_POL_STRING("\rmicroSD delete can't be done! due to:");
			STM32_microSD_FATFS_ATTRIBUTE_ERROR();
		}
	}
	else
	{
		STM32_microSD_FATFS_CHECK_CONNECTION_AND_READY();
	}
}
