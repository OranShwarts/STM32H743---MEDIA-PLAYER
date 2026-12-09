//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                            	STM32   -   microSD READ FILE PROPERTIES                                        	//
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_microSD_FATFS_READ_FILE_PROPERTIES(void);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_microSD_FATFS_READ_FILE_PROPERTIES(void)
{
	/*
	 * 'f_readdir()' function of FATFS has to call before this function,
	 * in order to get the data for 'FILINFO' (fno.???)!
	 */

	unsigned int data;

	STM32_UART_CONTROL_WRITE_POL_STRING("\r***********************\rmicroSD File properties\r***********************");

	STM32_UART_CONTROL_WRITE_POL_STRING("\rFile name:                ");
	data=strlen(fno.fname);
	STM32_UART_CONTROL_WRITE_POL_WITH_SIZE(fno.fname,data);

	STM32_UART_CONTROL_WRITE_POL_STRING("\rSize (bytes):             ");
	STM32_UART_CONTROL_WRITE_NORMAL_NUMBER(fno.fsize);

	STM32_UART_CONTROL_WRITE_POL_STRING("\rModified time (HH:MM:SS): ");
	data=fno.ftime;
	STM32_UART_CONTROL_WRITE_microSD_2_DIGITS((data & 0xf800) >> 11);				//Hours
	STM32_UART_CONTROL_WRITE_POL_STRING(":");
	STM32_UART_CONTROL_WRITE_microSD_2_DIGITS((data & 0x07e0) >> 5);				//Minutes
	STM32_UART_CONTROL_WRITE_POL_STRING(":");
	STM32_UART_CONTROL_WRITE_microSD_2_DIGITS(((data & 0x001f) * 2));				//Seconds

	STM32_UART_CONTROL_WRITE_POL_STRING("\rModified date:            ");
	data=fno.fdate;
	STM32_UART_CONTROL_WRITE_microSD_2_DIGITS(data & 0x001f);						//Day
	switch((data & 0x01e0) >> 5)													//Month
	{
		case 1:		STM32_UART_CONTROL_WRITE_POL_STRING(" January ");	break;
		case 2:		STM32_UART_CONTROL_WRITE_POL_STRING(" February ");	break;
		case 3:		STM32_UART_CONTROL_WRITE_POL_STRING(" March ");		break;
		case 4:		STM32_UART_CONTROL_WRITE_POL_STRING(" April ");		break;
		case 5:		STM32_UART_CONTROL_WRITE_POL_STRING(" May ");		break;
		case 6:		STM32_UART_CONTROL_WRITE_POL_STRING(" June ");		break;
		case 7:		STM32_UART_CONTROL_WRITE_POL_STRING(" July ");		break;
		case 8:		STM32_UART_CONTROL_WRITE_POL_STRING(" August ");	break;
		case 9:		STM32_UART_CONTROL_WRITE_POL_STRING(" September ");	break;
		case 10:	STM32_UART_CONTROL_WRITE_POL_STRING(" October ");	break;
		case 11:	STM32_UART_CONTROL_WRITE_POL_STRING(" November ");	break;
		case 12:	STM32_UART_CONTROL_WRITE_POL_STRING(" December ");	break;
	}
	data=((data & 0xfe00) >> 9) + 1980;
	if(data==1980)
	{
		data=0;
	}
	STM32_UART_CONTROL_WRITE_NORMAL_NUMBER(data);								//Year

	STM32_UART_CONTROL_WRITE_POL_STRING("\rFile attribute:           ");
	data=fno.fattrib;
	switch(data)
	{
		case 1:		STM32_UART_CONTROL_WRITE_POL_STRING("Read only-Y|Hidden-N|System file-N|Archive-N");	break;
		case 2:		STM32_UART_CONTROL_WRITE_POL_STRING("Read only-N|Hidden-Y|System file-N|Archive-N");	break;
		case 3:		STM32_UART_CONTROL_WRITE_POL_STRING("Read only-Y|Hidden-Y|System file-N|Archive-N");	break;
		case 4:		STM32_UART_CONTROL_WRITE_POL_STRING("Read only-N|Hidden-N|System file-Y|Archive-N");	break;
		case 5:		STM32_UART_CONTROL_WRITE_POL_STRING("Read only-Y|Hidden-N|System file-Y|Archive-N");	break;
		case 6:		STM32_UART_CONTROL_WRITE_POL_STRING("Read only-N|Hidden-Y|System file-Y|Archive-N");	break;
		case 7:		STM32_UART_CONTROL_WRITE_POL_STRING("Read only-Y|Hidden-Y|System file-Y|Archive-N");	break;
		case 32:	STM32_UART_CONTROL_WRITE_POL_STRING("Read only-N|Hidden-N|System file-N|Archive-Y");	break;
		case 33:	STM32_UART_CONTROL_WRITE_POL_STRING("Read only-Y|Hidden-N|System file-N|Archive-Y");	break;
		case 34:	STM32_UART_CONTROL_WRITE_POL_STRING("Read only-N|Hidden-Y|System file-N|Archive-Y");	break;
		case 35:	STM32_UART_CONTROL_WRITE_POL_STRING("Read only-Y|Hidden-Y|System file-N|Archive-Y");	break;
		case 36:	STM32_UART_CONTROL_WRITE_POL_STRING("Read only-N|Hidden-N|System file-Y|Archive-Y");	break;
		case 37:	STM32_UART_CONTROL_WRITE_POL_STRING("Read only-Y|Hidden-N|System file-Y|Archive-Y");	break;
		case 38:	STM32_UART_CONTROL_WRITE_POL_STRING("Read only-N|Hidden-Y|System file-Y|Archive-Y");	break;
		case 39:	STM32_UART_CONTROL_WRITE_POL_STRING("Read only-Y|Hidden-Y|System file-Y|Archive-Y");	break;
		default:	STM32_UART_CONTROL_WRITE_POL_STRING("Read only-N|Hidden-N|System file-N|Archive-N");	break;
	}
}
