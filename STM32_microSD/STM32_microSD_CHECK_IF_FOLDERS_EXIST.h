//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                            STM32   -   microSD CHECK IF FOLDERS EXIST                                 	//
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_microSD_FATFS_CHECK_IF_FOLDERS_EXIST(void);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_microSD_FATFS_CHECK_IF_FOLDERS_EXIST(void)
{
	unsigned char folder;

	if(microSD_CD_READ_PIN==0 && microSD_flag==microSD_NO_ERROR)
	{
		STM32_UART_CONTROL_WRITE_POL_STRING("\r**********************************\rmicroSD check if folder exist\r**********************************");

		for(folder=1;folder<5;folder++)
		{
			switch(folder)
			{
				case microSD_scan_MAIN_folder:			retSD=f_stat("PC_MAIN",&fno);			break;
				case microSD_scan_BACKUP_folder:		retSD=f_stat("PC_BACKUP",&fno);			break;
				case microSD_scan_DELETED_FILES_folder:	retSD=f_stat("PC_DELETED_FILES",&fno);	break;
				case microSD_scan_SYSTEM_folder:		retSD=f_stat("PC_SYSTEM",&fno);			break;
			}

			if(retSD==FR_OK)
			{
				STM32_UART_CONTROL_WRITE_POL_STRING("\rFolder found: ");
				switch(folder)
				{
					case microSD_scan_MAIN_folder:			STM32_UART_CONTROL_WRITE_POL_STRING("'PC_MAIN'");			break;
					case microSD_scan_BACKUP_folder:		STM32_UART_CONTROL_WRITE_POL_STRING("'PC_BACKUP'");			break;
					case microSD_scan_DELETED_FILES_folder:	STM32_UART_CONTROL_WRITE_POL_STRING("'PC_DELETED_FILES'");	break;
					case microSD_scan_SYSTEM_folder:		STM32_UART_CONTROL_WRITE_POL_STRING("'PC_SYSTEM'");			break;
				}

				microSD_flag=microSD_NO_ERROR;
			}
			else
			{
				if(retSD==FR_NO_FILE)
				{
					STM32_UART_CONTROL_WRITE_POL_STRING("\rFolder didn't found: ");
					switch(folder)
					{
						case microSD_scan_MAIN_folder:
							STM32_UART_CONTROL_WRITE_POL_STRING("'PC_MAIN'");
							if(f_mkdir("PC_MAIN")==FR_OK)
							{
								microSD_flag=microSD_NO_ERROR;

								STM32_microSD_FATFS_SET_TIMESTAMP("PC_MAIN");

								STM32_UART_CONTROL_WRITE_POL_STRING(" - created!");
							}
							else
							{
								microSD_flag=microSD_ERROR;
								STM32_UART_CONTROL_WRITE_POL_STRING(" - couldn't created! error!");
							}
							break;
						case microSD_scan_BACKUP_folder:
							STM32_UART_CONTROL_WRITE_POL_STRING("'PC_BACKUP'");
							if(f_mkdir("PC_BACKUP")==FR_OK)
							{
								microSD_flag=microSD_NO_ERROR;

								STM32_microSD_FATFS_SET_TIMESTAMP("PC_BACKUP");

								STM32_UART_CONTROL_WRITE_POL_STRING(" - created!");
							}
							else
							{
								microSD_flag=microSD_ERROR;
								STM32_UART_CONTROL_WRITE_POL_STRING(" - couldn't created! error!");
							}
							break;
						case microSD_scan_DELETED_FILES_folder:
							STM32_UART_CONTROL_WRITE_POL_STRING("'PC_DELETED_FILES'");
							if(f_mkdir("PC_DELETED_FILES")==FR_OK)
							{
								microSD_flag=microSD_NO_ERROR;

								STM32_microSD_FATFS_SET_TIMESTAMP("PC_DELETED_FILES");

								STM32_UART_CONTROL_WRITE_POL_STRING(" - created!");
							}
							else
							{
								microSD_flag=microSD_ERROR;
								STM32_UART_CONTROL_WRITE_POL_STRING(" - couldn't created! error!");
							}
							break;
						case microSD_scan_SYSTEM_folder:
							STM32_UART_CONTROL_WRITE_POL_STRING("'PC_SYSTEM'");
							if(f_mkdir("PC_SYSTEM")==FR_OK)
							{
								microSD_flag=microSD_NO_ERROR;

								STM32_microSD_FATFS_SET_TIMESTAMP("PC_SYSTEM");

								STM32_UART_CONTROL_WRITE_POL_STRING(" - created!");
							}
							else
							{
								microSD_flag=microSD_ERROR;
								STM32_UART_CONTROL_WRITE_POL_STRING(" - couldn't created! error!");
							}
							break;
					}
				}
				else
				{
					microSD_flag=microSD_ERROR;

					STM32_UART_CONTROL_WRITE_POL_STRING("\rCheck the folder failed: ");
					switch(folder)
					{
						case microSD_scan_MAIN_folder:			STM32_UART_CONTROL_WRITE_POL_STRING("'PC_MAIN'");			break;
						case microSD_scan_BACKUP_folder:		STM32_UART_CONTROL_WRITE_POL_STRING("'PC_BACKUP'");			break;
						case microSD_scan_DELETED_FILES_folder:	STM32_UART_CONTROL_WRITE_POL_STRING("'PC_DELETED_FILES'");	break;
						case microSD_scan_SYSTEM_folder:		STM32_UART_CONTROL_WRITE_POL_STRING("'PC_SYSTEM'");			break;
					}
				}
			}
		}
	}
	else
	{
		if(microSD_CD_READ_PIN==1)
		{
			microSD_flag=microSD_NO_SD;
			STM32_UART_CONTROL_WRITE_POL_STRING("\rmicroSD NO SD");
		}

		if(microSD_flag==microSD_ERROR)
		{
			STM32_UART_CONTROL_WRITE_POL_STRING("\rCHECK_IF_FOLDERS_EXIST error!!!");
		}
	}
}
