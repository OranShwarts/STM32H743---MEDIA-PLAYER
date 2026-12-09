//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                            		STM32   -   microSD RENAME FILE                                        	//
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_microSD_FATFS_RENAME_FILE(unsigned char folder);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_microSD_FATFS_RENAME_FILE(unsigned char folder)
{
	/*
	 * This function takes the name of a file and the attributes from 'FILINFO' (fno.fname).
	 *
	 * buffer #1 - old file's name
	 * buffer #2 - new file's name
	 */

	unsigned char exist_flag,flag,buffer_2_place,save_place,old_name[273];
	unsigned int place,count,limit;

	if(microSD_CD_READ_PIN==0 && microSD_initialize_flag==microSD_INITIALIZE)
	{
		if(fno.fattrib==AM_ARC || fno.fattrib==AM_HID || (fno.fattrib==AM_ARC + AM_HID))	//ARCHIVE or HIDDEN
		{
			STM32_microSD_SLOW_SPEED();
			HAL_Delay(10);

			//Reset the both buffers
			STM32_microSD_CLEAR_BUFFER_MaiN_BuFFeR();
			STM32_microSD_CLEAR_BUFFER_SeCoNdArY_BuFFeR();

			//Insert the folder's path (name) with '/' to buffer #2
			MaiN_BuFFeR[0]='P';
			MaiN_BuFFeR[1]='C';
			MaiN_BuFFeR[2]='_';

			switch(folder)
			{
				case microSD_scan_MAIN_folder:
					MaiN_BuFFeR[3]='M';MaiN_BuFFeR[4]='A';MaiN_BuFFeR[5]='I';MaiN_BuFFeR[6]='N';MaiN_BuFFeR[7]='/';
					buffer_2_place=8;
					break;
				case microSD_scan_BACKUP_folder:
					MaiN_BuFFeR[3]='B';MaiN_BuFFeR[4]='A';MaiN_BuFFeR[5]='C';MaiN_BuFFeR[6]='K';MaiN_BuFFeR[7]='U';MaiN_BuFFeR[8]='P';MaiN_BuFFeR[9]='/';
					buffer_2_place=10;
					break;
				case microSD_scan_DELETED_FILES_folder:
					MaiN_BuFFeR[3]='D';MaiN_BuFFeR[4]='E';MaiN_BuFFeR[5]='L';MaiN_BuFFeR[6]='E';MaiN_BuFFeR[7]='T';MaiN_BuFFeR[8]='E';MaiN_BuFFeR[9]='D';
					MaiN_BuFFeR[10]='_';MaiN_BuFFeR[11]='F';MaiN_BuFFeR[12]='I';MaiN_BuFFeR[13]='L';MaiN_BuFFeR[14]='E';MaiN_BuFFeR[15]='S';MaiN_BuFFeR[16]='/';
					buffer_2_place=17;
					break;
			}

			//Sign the end of string for buffer #2
			MaiN_BuFFeR[buffer_2_place]=0;

			//Copy the folder's path (name) with '/' from buffer #2 to buffer #1
			limit=strlen(MaiN_BuFFeR);
			for(count=0;count<limit;count++)
			{
				old_name[count]=MaiN_BuFFeR[count];	//Copy the folder's name
			}

			//Sign the end of string for buffer #1
			old_name[count]=0;

			//Add the file's name to buffer #1
			place=buffer_2_place;
			count=0;
			limit=strlen(fno.fname);
			for(;count<limit;place++)
			{
				old_name[place]=fno.fname[count];

				count++;
			}

			//Sign the end of string for buffer #1
			old_name[place]=0;

			//////////////////
			limit=strlen(old_name);
			STM32_UART_CONTROL_WRITE_POL_STRING("\rFile old name:");
			STM32_UART_CONTROL_WRITE_POL_WITH_SIZE(old_name,limit);
			//////////////////

			exist_flag=0;
			save_place=buffer_2_place;

			do
			{
				flag=STM32_microSD_GET_CHARACTERS(255);
				if(flag!=1 && flag!=3)
				{
					//Add the file's name to buffer #2
					count=0;
					limit=strlen(SeCoNdArY_BuFFeR);
					for(;count<limit;buffer_2_place++)
					{
						MaiN_BuFFeR[buffer_2_place]=SeCoNdArY_BuFFeR[count];

						count++;
					}

					//Sign the end of string for buffer #2
					MaiN_BuFFeR[buffer_2_place]=0;

					//////////////////
					limit=strlen(MaiN_BuFFeR);
					STM32_UART_CONTROL_WRITE_POL_STRING("\rFile new name:");
					STM32_UART_CONTROL_WRITE_POL_WITH_SIZE(MaiN_BuFFeR,limit);
					//////////////////

					//Make the action to rename the file's name
					retSD=f_rename(old_name,MaiN_BuFFeR);
					if(retSD==FR_OK)
					{
						exist_flag=1;	//Stop
						STM32_UART_CONTROL_WRITE_POL_STRING("\rmicroSD rename file done!");
					}
					else
					{
						if(retSD==FR_EXIST)
						{
							buffer_2_place=save_place;
							STM32_UART_CONTROL_WRITE_POL_STRING("\rmicroSD rename file - name already exist");
						}
						else
						{
							exist_flag=1;	//Stop
							STM32_UART_CONTROL_WRITE_POL_STRING("\rmicroSD rename file error");
						}
					}
				}
			}
			while(exist_flag==0 && flag!=3);

			STM32_microSD_HIGH_SPEED();
			HAL_Delay(10);
		}
		else
		{
			STM32_UART_CONTROL_WRITE_POL_STRING("\rmicroSD rename can't be done! due to:");
			STM32_microSD_FATFS_ATTRIBUTE_ERROR();
		}
	}
	else
	{
		STM32_microSD_FATFS_CHECK_CONNECTION_AND_READY();
	}
}
