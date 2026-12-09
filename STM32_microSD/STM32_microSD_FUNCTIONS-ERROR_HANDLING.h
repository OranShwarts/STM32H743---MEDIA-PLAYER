//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                         	STM32   -   microSD FUNCTIONS-ERROR_HANDLING                              		//
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_microSD_FATFS_CHECK_CONNECTION_AND_READY(void);
void STM32_microSD_FATFS_ATTRIBUTE_ERROR(void);
void STM32_microSD_FATFS_error(FRESULT res);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_microSD_FATFS_CHECK_CONNECTION_AND_READY(void)
{
	if(microSD_CD_READ_PIN==1)
	{
		microSD_flag=microSD_NO_SD;
		STM32_UART_CONTROL_WRITE_POL_STRING("\rmicroSD NO SD");

		microSD_LED_UNINIT;
	}

	if(microSD_initialize_flag!=microSD_INITIALIZE)
	{
		STM32_UART_CONTROL_WRITE_POL_STRING("\rmicroSD not initialize!!!");
	}
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_microSD_FATFS_ATTRIBUTE_ERROR(void)
{
	switch(fno.fattrib)
	{
		case 1:		STM32_UART_CONTROL_WRITE_POL_STRING("Read only");					break;
		case 3:		STM32_UART_CONTROL_WRITE_POL_STRING("Read only");					break;
		case 4:		STM32_UART_CONTROL_WRITE_POL_STRING("System file");					break;
		case 5:		STM32_UART_CONTROL_WRITE_POL_STRING("Read only and System file");	break;
		case 6:		STM32_UART_CONTROL_WRITE_POL_STRING("System file");					break;
		case 7:		STM32_UART_CONTROL_WRITE_POL_STRING("Read only and System file");	break;
		case 33:	STM32_UART_CONTROL_WRITE_POL_STRING("Read only");					break;
		case 35:	STM32_UART_CONTROL_WRITE_POL_STRING("Read only");					break;
		case 36:	STM32_UART_CONTROL_WRITE_POL_STRING("System file");					break;
		case 37:	STM32_UART_CONTROL_WRITE_POL_STRING("Read only and System file");	break;
		case 38:	STM32_UART_CONTROL_WRITE_POL_STRING("System file");					break;
		case 39:	STM32_UART_CONTROL_WRITE_POL_STRING("Read only and System file");	break;
		default:	STM32_UART_CONTROL_WRITE_POL_STRING("attribute is missing");		break;
	}
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_microSD_FATFS_error(FRESULT res)
{
	switch(res)
	{
		case FR_OK:					STM32_UART_CONTROL_WRITE_POL_STRING("\rFR_OK");					break;
		case FR_DISK_ERR:			STM32_UART_CONTROL_WRITE_POL_STRING("\rFR_DISK_ERR");			break;
		case FR_INT_ERR:			STM32_UART_CONTROL_WRITE_POL_STRING("\rFR_INT_ERR");			break;
		case FR_NOT_READY:			STM32_UART_CONTROL_WRITE_POL_STRING("\rFR_NOT_READY");			break;
		case FR_NO_FILE:			STM32_UART_CONTROL_WRITE_POL_STRING("\rFR_NO_FILE");			break;
		case FR_NO_PATH:			STM32_UART_CONTROL_WRITE_POL_STRING("\rFR_NO_PATH");			break;
		case FR_INVALID_NAME:		STM32_UART_CONTROL_WRITE_POL_STRING("\rFR_INVALID_NAME");		break;
		case FR_DENIED:				STM32_UART_CONTROL_WRITE_POL_STRING("\rFR_DENIED");				break;
		case FR_EXIST:				STM32_UART_CONTROL_WRITE_POL_STRING("\rFR_EXIST");				break;
		case FR_INVALID_OBJECT:		STM32_UART_CONTROL_WRITE_POL_STRING("\rFR_INVALID_OBJECT");		break;
		case FR_WRITE_PROTECTED:	STM32_UART_CONTROL_WRITE_POL_STRING("\rFR_WRITE_PROTECTED");	break;
		case FR_INVALID_DRIVE:		STM32_UART_CONTROL_WRITE_POL_STRING("\rFR_INVALID_DRIVE");		break;
		case FR_NOT_ENABLED:		STM32_UART_CONTROL_WRITE_POL_STRING("\rFR_NOT_ENABLED");		break;
		case FR_NO_FILESYSTEM:		STM32_UART_CONTROL_WRITE_POL_STRING("\rFR_NO_FILESYSTEM");		break;
		case FR_TIMEOUT:			STM32_UART_CONTROL_WRITE_POL_STRING("\rFR_TIMEOUT");			break;
		case FR_LOCKED:				STM32_UART_CONTROL_WRITE_POL_STRING("\rFR_LOCKED");				break;
		case FR_NOT_ENOUGH_CORE:	STM32_UART_CONTROL_WRITE_POL_STRING("\rFR_NOT_ENOUGH_CORE");	break;
		case FR_INVALID_PARAMETER:	STM32_UART_CONTROL_WRITE_POL_STRING("\rFR_INVALID_PARAMETER");	break;
	}
}
