//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                            		STM32   -   microSD READ FILE                                         	//
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

/*
 * There are 2 options to read a file:
 * -----------------------------------
 * 1) Read a file directly - the fast way:
 * 	  '*file_name' -> the path of the file, including folder if exist:
 * 	  "123.bmp", "PC_MAIN/bbb.bmp"
 *	  'file_size' -> the size of file in bytes, actual size, not in clusters.
 *	  The functions:
 * 		* "STM32_microSD_FATFS_READ_FILE_WITH_UART()"
 * 		* "STM32_microSD_FATFS_READ_FILE_WITH_ILI9341()"
 *
 * 2) Read a file with browser (properties or list) - the slow way:
 * 		"STM32_microSD_FATFS_READ_FILE_FROM_BROWSER()"
 */

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_microSD_FATFS_READ_FILE_FROM_BROWSER(unsigned char folder);
void STM32_microSD_FATFS_READ_FILE_WITH_UART(unsigned char *file_name,signed long long file_size);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_microSD_FATFS_READ_FILE_FROM_BROWSER(unsigned char folder)
{
	unsigned int count,limit,buffer_place;
	signed long long file_size;

	if(microSD_CD_READ_PIN==0 && microSD_initialize_flag==microSD_INITIALIZE)
	{
		//Reset the buffers
		STM32_microSD_CLEAR_BUFFER_SeCoNdArY_BuFFeR();
		STM32_microSD_CLEAR_BUFFER_MaiN_BuFFeR();

		//Insert the folder's path (name) with '/' to the buffer
		SeCoNdArY_BuFFeR[0]='P';
		SeCoNdArY_BuFFeR[1]='C';
		SeCoNdArY_BuFFeR[2]='_';

		switch(folder)
		{
			case microSD_scan_MAIN_folder:
				SeCoNdArY_BuFFeR[3]='M';SeCoNdArY_BuFFeR[4]='A';SeCoNdArY_BuFFeR[5]='I';SeCoNdArY_BuFFeR[6]='N';SeCoNdArY_BuFFeR[7]='/';
				buffer_place=8;
				break;
			case microSD_scan_BACKUP_folder:
				SeCoNdArY_BuFFeR[3]='B';SeCoNdArY_BuFFeR[4]='A';SeCoNdArY_BuFFeR[5]='C';SeCoNdArY_BuFFeR[6]='K';SeCoNdArY_BuFFeR[7]='U';SeCoNdArY_BuFFeR[8]='P';SeCoNdArY_BuFFeR[9]='/';
				buffer_place=10;
				break;
			case microSD_scan_DELETED_FILES_folder:
				SeCoNdArY_BuFFeR[3]='D';SeCoNdArY_BuFFeR[4]='E';SeCoNdArY_BuFFeR[5]='L';SeCoNdArY_BuFFeR[6]='E';SeCoNdArY_BuFFeR[7]='T';SeCoNdArY_BuFFeR[8]='E';SeCoNdArY_BuFFeR[9]='D';
				SeCoNdArY_BuFFeR[10]='_';SeCoNdArY_BuFFeR[11]='F';SeCoNdArY_BuFFeR[12]='I';SeCoNdArY_BuFFeR[13]='L';SeCoNdArY_BuFFeR[14]='E';SeCoNdArY_BuFFeR[15]='S';SeCoNdArY_BuFFeR[16]='/';
				buffer_place=17;
				break;
		}

		//Add the file's name to the buffer
		limit=strlen(fno.fname);
		for(count=0;count<limit;count++)
		{
			SeCoNdArY_BuFFeR[buffer_place]=fno.fname[count];

			buffer_place++;
		}

		//Sign the end of string
		SeCoNdArY_BuFFeR[buffer_place]=0;

		//////////////////
		limit=strlen(SeCoNdArY_BuFFeR);
		STM32_UART_CONTROL_WRITE_POL_STRING("\rFile to read:");
		STM32_UART_CONTROL_WRITE_POL_WITH_SIZE(SeCoNdArY_BuFFeR,limit);
		//////////////////

		//Check the kind of the file
		buffer_place=0;
		for(count=limit;SeCoNdArY_BuFFeR[count]!='.' && count>0;count--){}

		count++;

		for(;count<limit;count++)
		{
			MaiN_BuFFeR[buffer_place]=SeCoNdArY_BuFFeR[count];

			buffer_place++;
		}

		//Sign the end of string
		MaiN_BuFFeR[buffer_place]=0;

		//////////////////
		limit=strlen(MaiN_BuFFeR);
		STM32_UART_CONTROL_WRITE_POL_STRING("\rFile's kind:");
		STM32_UART_CONTROL_WRITE_POL_WITH_SIZE(MaiN_BuFFeR,limit);
		//////////////////

		file_size=fno.fsize;

		//Make the action - read the file
		if((MaiN_BuFFeR[0]=='T' || MaiN_BuFFeR[0]=='t') && (MaiN_BuFFeR[1]=='X' || MaiN_BuFFeR[1]=='x') && (MaiN_BuFFeR[2]=='T' || MaiN_BuFFeR[2]=='t'))
		{
			STM32_UART_CONTROL_WRITE_POL_STRING(" - text file");
			STM32_microSD_FATFS_READ_FILE_WITH_UART(SeCoNdArY_BuFFeR,file_size);
			STM32_UART_CONTROL_WRITE_POL_STRING("\rDONE");
		}
		else
		{
			if((MaiN_BuFFeR[0]=='B' || MaiN_BuFFeR[0]=='b') && (MaiN_BuFFeR[1]=='M' || MaiN_BuFFeR[1]=='m') && (MaiN_BuFFeR[2]=='P' || MaiN_BuFFeR[2]=='p'))
			{
				STM32_UART_CONTROL_WRITE_POL_STRING(" - picture file");
				//STM32_ILI9341_PRINT_PICTURE_FULL_SCREEN_FROM_microSD(SeCoNdArY_BuFFeR,file_size);
				STM32_UART_CONTROL_WRITE_POL_STRING("\rDONE");
			}
			else
			{
				if((MaiN_BuFFeR[0]=='M' || MaiN_BuFFeR[0]=='m') && (MaiN_BuFFeR[1]=='P' || MaiN_BuFFeR[1]=='p') && (MaiN_BuFFeR[2]=='3')
				   || (MaiN_BuFFeR[0]=='W' || MaiN_BuFFeR[0]=='w') && (MaiN_BuFFeR[1]=='A' || MaiN_BuFFeR[1]=='a') && (MaiN_BuFFeR[2]=='V' || MaiN_BuFFeR[2]=='v'))
				{
					//VS1003B_PLAY_MUSIC(SeCoNdArY_BuFFeR,file_size,1);	//'1 '= show music info and key
				}
				else
				{
					STM32_UART_CONTROL_WRITE_POL_STRING("\rmicroSD unknown kind of file");
				}
			}
		}
	}
	else
	{
		STM32_microSD_FATFS_CHECK_CONNECTION_AND_READY();
	}
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_microSD_FATFS_READ_FILE_WITH_UART(unsigned char *file_name,signed long long file_size)
{
	unsigned int bytes_to_read;

	if(f_open(&SDFile,file_name,FA_READ)==FR_OK)	//Open the file object with read access
	{
		f_lseek(&SDFile,0);	//Move to offset of 0 from top of the file

		while(file_size>0)
		{
			if(file_size>=512)
			{
				bytes_to_read=512;
			}
			else
			{
				bytes_to_read=file_size;
			}

			if(f_read(&SDFile,SeCoNdArY_BuFFeR,bytes_to_read,0)==FR_OK)	//Read one sector, or less
			{
				STM32_UART_CONTROL_WRITE_POL_STRING("\rread Data :");
				STM32_UART_CONTROL_WRITE_POL_WITH_SIZE(SeCoNdArY_BuFFeR,bytes_to_read);

				file_size=file_size - 512;
			}
			else
			{
				file_size=-1000;	//Stop
				STM32_UART_CONTROL_WRITE_POL_STRING("\rread error!!!");
			}
		}

		f_close(&SDFile);	//Close the file object
	}
	else
	{
		STM32_UART_CONTROL_WRITE_POL_STRING("\ropen file error");
	}
}
