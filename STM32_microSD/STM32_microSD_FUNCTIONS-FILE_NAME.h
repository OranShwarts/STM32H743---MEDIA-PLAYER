//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                            STM32   -   microSD FUNCTIONS-FILE_NAME                                      	//
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned int STM32_microSD_FATFS_SET_SOURCE_FILE_NAME(unsigned char folder);
unsigned int STM32_microSD_FATFS_SET_DESTINATION_FILE_NAME(unsigned char folder);
void STM32_microSD_CLEAR_BUFFER_MaiN_BuFFeR(void);
void STM32_microSD_CLEAR_BUFFER_SeCoNdArY_BuFFeR(void);
unsigned char STM32_microSD_GET_CHARACTERS(unsigned int limit);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned int STM32_microSD_FATFS_SET_SOURCE_FILE_NAME(unsigned char folder)
{
	unsigned int place,keep_place,count,limit;

	//Reset the buffer
	STM32_microSD_CLEAR_BUFFER_MaiN_BuFFeR();

	//Insert the folder's path (name) with '/' to the buffer
	MaiN_BuFFeR[0]='P';	MaiN_BuFFeR[1]='C';	MaiN_BuFFeR[2]='_';

	switch(folder)
	{
		case microSD_scan_MAIN_folder:
			MaiN_BuFFeR[3]='M';MaiN_BuFFeR[4]='A';MaiN_BuFFeR[5]='I';MaiN_BuFFeR[6]='N';MaiN_BuFFeR[7]='/';
			place=8;
			break;
		case microSD_scan_BACKUP_folder:
			MaiN_BuFFeR[3]='B';MaiN_BuFFeR[4]='A';MaiN_BuFFeR[5]='C';MaiN_BuFFeR[6]='K';MaiN_BuFFeR[7]='U';MaiN_BuFFeR[8]='P';MaiN_BuFFeR[9]='/';
			place=10;
			break;
		case microSD_scan_DELETED_FILES_folder:
			MaiN_BuFFeR[3]='D';MaiN_BuFFeR[4]='E';MaiN_BuFFeR[5]='L';MaiN_BuFFeR[6]='E';MaiN_BuFFeR[7]='T';MaiN_BuFFeR[8]='E';MaiN_BuFFeR[9]='D';
			MaiN_BuFFeR[10]='_';MaiN_BuFFeR[11]='F';MaiN_BuFFeR[12]='I';MaiN_BuFFeR[13]='L';MaiN_BuFFeR[14]='E';MaiN_BuFFeR[15]='S';MaiN_BuFFeR[16]='/';
			place=17;
			break;
	}

	keep_place=place;

	//Copy the name of file to the path
	limit=strlen(fno.fname);
	for(count=0;count<limit;count++)
	{
		MaiN_BuFFeR[place]=fno.fname[count];

		place++;
	}

	//Sign the end of string for the buffer
	MaiN_BuFFeR[place]=0;

	//////////////////
	limit=strlen(MaiN_BuFFeR);
	STM32_UART_CONTROL_WRITE_POL_STRING("\rPath (source):");
	STM32_UART_CONTROL_WRITE_POL_WITH_SIZE(MaiN_BuFFeR,limit);
	//////////////////

	return keep_place;	//Return the place where the name starts
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned int STM32_microSD_FATFS_SET_DESTINATION_FILE_NAME(unsigned char folder)
{
	unsigned int place,keep_place,count,limit;

	//Reset the buffer
	STM32_microSD_CLEAR_BUFFER_SeCoNdArY_BuFFeR();

	//Insert the folder's path (name) with '/' to the buffer
	SeCoNdArY_BuFFeR[0]='P';	SeCoNdArY_BuFFeR[1]='C';	SeCoNdArY_BuFFeR[2]='_';

	switch(folder)
	{
		case microSD_scan_MAIN_folder:
			SeCoNdArY_BuFFeR[3]='M';SeCoNdArY_BuFFeR[4]='A';SeCoNdArY_BuFFeR[5]='I';SeCoNdArY_BuFFeR[6]='N';SeCoNdArY_BuFFeR[7]='/';
			place=8;
			break;
		case microSD_scan_BACKUP_folder:
			SeCoNdArY_BuFFeR[3]='B';SeCoNdArY_BuFFeR[4]='A';SeCoNdArY_BuFFeR[5]='C';SeCoNdArY_BuFFeR[6]='K';SeCoNdArY_BuFFeR[7]='U';SeCoNdArY_BuFFeR[8]='P';SeCoNdArY_BuFFeR[9]='/';
			place=10;
			break;
		case microSD_scan_DELETED_FILES_folder:
			SeCoNdArY_BuFFeR[3]='D';SeCoNdArY_BuFFeR[4]='E';SeCoNdArY_BuFFeR[5]='L';SeCoNdArY_BuFFeR[6]='E';SeCoNdArY_BuFFeR[7]='T';SeCoNdArY_BuFFeR[8]='E';SeCoNdArY_BuFFeR[9]='D';
			SeCoNdArY_BuFFeR[10]='_';SeCoNdArY_BuFFeR[11]='F';SeCoNdArY_BuFFeR[12]='I';SeCoNdArY_BuFFeR[13]='L';SeCoNdArY_BuFFeR[14]='E';SeCoNdArY_BuFFeR[15]='S';SeCoNdArY_BuFFeR[16]='/';
			place=17;
			break;
	}

	keep_place=place;

	//Copy the name of file to the path
	limit=strlen(fno.fname);
	for(count=0;count<limit;count++)
	{
		SeCoNdArY_BuFFeR[place]=fno.fname[count];

		place++;
	}

	//Sign the end of string for the buffer
	SeCoNdArY_BuFFeR[place]=0;

	//////////////////
	limit=strlen(SeCoNdArY_BuFFeR);
	STM32_UART_CONTROL_WRITE_POL_STRING("\rPath (destination):");
	STM32_UART_CONTROL_WRITE_POL_WITH_SIZE(SeCoNdArY_BuFFeR,limit);
	//////////////////

	return keep_place;	//Return the place where the name starts
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_microSD_CLEAR_BUFFER_MaiN_BuFFeR(void)
{
	unsigned int place;

	for(place=0;place<513;place++)
	{
		MaiN_BuFFeR[place]=0;
	}
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_microSD_CLEAR_BUFFER_SeCoNdArY_BuFFeR(void)
{
	unsigned int place;

	for(place=0;place<513;place++)
	{
		SeCoNdArY_BuFFeR[place]=0;
	}
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned char STM32_microSD_GET_CHARACTERS(unsigned int limit)
{
	/*
	 * This function get characters until 'limit',
	 * check each one for correction,
	 * and save in the 'SeCoNdArY_BuFFeR[place]' global.
	 */
	unsigned int place,flag=0;

	STM32_microSD_CLEAR_BUFFER_SeCoNdArY_BuFFeR();

	STM32_UART_CONTROL_WRITE_POL_STRING("\rPlease insert characters (limit=");
	STM32_UART_CONTROL_WRITE_NORMAL_NUMBER(limit);
	STM32_UART_CONTROL_WRITE_POL_STRING(")\r");

	for(place=0;place<limit && flag==0;place++)
	{
    	STM32_UART_CONTROL_READ_POL(1);
    	//Ascii that can't be on the file name are \ / : * ? " < > | (as in WINDOWS) and 'delete_file'
    	if(uart_buffer[0]!=13
    	   && uart_buffer[0]!=8
    	   && uart_buffer[0]!=9
		   && uart_buffer[0]!=0xe5
		   && uart_buffer[0]!=0x5c
		   && uart_buffer[0]!=0x2f
		   && uart_buffer[0]!=0x3a
		   && uart_buffer[0]!=0x2a
		   && uart_buffer[0]!=0x3f
		   && uart_buffer[0]!=0x22
		   && uart_buffer[0]!=0x3c
		   && uart_buffer[0]!=0x3e
		   && uart_buffer[0]!=0x7c)
    	{
    		SeCoNdArY_BuFFeR[place]=uart_buffer[0];
    	}
    	else
    	{
    		switch(uart_buffer[0])
    		{
    			case 13:					//'ENTER' key - for OK
    				flag=2;					//Stop
    				place--;
    				break;
    			case 8:						//'BACKSPACE' key - for delete one character
    				if(place>0)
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
    				flag=3;					//Stop
    				STM32_microSD_CLEAR_BUFFER_SeCoNdArY_BuFFeR();
    				STM32_UART_CONTROL_WRITE_POL_STRING("\rExit");
    				break;
    			default:
    				flag=1;					//Error, one of the wrong character inserted
    				break;
    		}
    	}

		STM32_UART_CONTROL_WRITE_POL_STRING("\rCurrent: ");
		STM32_UART_CONTROL_WRITE_POL_WITH_SIZE(SeCoNdArY_BuFFeR,place+1);
	}

	switch(flag)
	{
		case 0:
		case 2:
			STM32_UART_CONTROL_WRITE_POL_STRING("\rFinal:");
			STM32_UART_CONTROL_WRITE_POL_WITH_SIZE(SeCoNdArY_BuFFeR,place);
			break;
		case 1:
			STM32_UART_CONTROL_WRITE_POL_STRING("\rWrong character inserted");
			break;
	}

	return flag;	//'0'/'2'-characters are good, '1'-wrong character inserted, '3'-exit
}
