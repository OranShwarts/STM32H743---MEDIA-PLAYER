//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                            		STM32   -   CPU FUNCTIONS                                         	    //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#define RNG_START	LL_RNG_Enable(RNG);
#define RNG_STOP	LL_RNG_Disable(RNG);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*
 * STM32CUBEMX:
 *
 * For "DEVICE ID", "FLASH SIZE", "PACKAGE TYPE":
 * Driver used: LL UTILS.
 *
 * For "DEVICE SIGNATURE", "DEVICE REVISION":
 * Driver used: LL SYSTEM.
 *
 * Driver used: LL RNG.
 */
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_CPU_READ_DEVICE_ID(void);
void STM32_CPU_READ_FLASH_SIZE(void);
void STM32_CPU_READ_PACKAGE_TYPE(void);
void STM32_CPU_READ_DEVICE_SIGNATURE(void);
void STM32_CPU_READ_DEVICE_REVISION(void);
//////////////////////
unsigned long STM32_RNG_READ_NUMBER(void);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_CPU_READ_DEVICE_ID(void)
{
	//DEVICE-ID is 96 bits (3*32 bits)
	unsigned long data;

	//Read DEVICE ID no.0
	data=LL_GetUID_Word0();
	STM32_UART_CONTROL_WRITE_POL_STRING("\rDEVICE ID 0:      ");
	STM32_UART_CONTROL_CONVERT_NUMBER_TO_HEX_OR_BCD(data,8);
	//Read DEVICE ID no.1
	data=LL_GetUID_Word1();
	STM32_UART_CONTROL_WRITE_POL_STRING("\rDEVICE ID 1:      ");
	STM32_UART_CONTROL_CONVERT_NUMBER_TO_HEX_OR_BCD(data,8);
	//Read DEVICE ID no.2
	data=LL_GetUID_Word2();
	STM32_UART_CONTROL_WRITE_POL_STRING("\rDEVICE ID 2:      ");
	STM32_UART_CONTROL_CONVERT_NUMBER_TO_HEX_OR_BCD(data,8);
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_CPU_READ_FLASH_SIZE(void)
{
	unsigned long data;

	data=LL_GetFlashSize();	//Get the size in Kbytes
	STM32_UART_CONTROL_WRITE_POL_STRING("\rFLASH SIZE:       ");
	switch(data)
	{
		case 1024:	STM32_UART_CONTROL_WRITE_POL_STRING("1Mbytes");			break;
		case 2048:	STM32_UART_CONTROL_WRITE_POL_STRING("2Mbytes");			break;
		default:	STM32_UART_CONTROL_WRITE_POL_STRING("Unknown size");	break;
	}
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_CPU_READ_PACKAGE_TYPE(void)
{
	unsigned long data;

	data=LL_GetPackageType();
	STM32_UART_CONTROL_WRITE_POL_STRING("\rPACKAGE TYPE:     ");

	switch(data)
	{
		case LL_UTILS_PACKAGETYPE_LQFP100:			STM32_UART_CONTROL_WRITE_POL_STRING("LQFP100");	break;
		case LL_UTILS_PACKAGETYPE_TQFP144:			STM32_UART_CONTROL_WRITE_POL_STRING("LQFP144");	break;
		case LL_UTILS_PACKAGETYPE_TQFP176_UFBGA176:	STM32_UART_CONTROL_WRITE_POL_STRING("LQFP176");	break;
		case LL_UTILS_PACKAGETYPE_LQFP208_TFBGA240:	STM32_UART_CONTROL_WRITE_POL_STRING("LQFP176");	break;
		default:									STM32_UART_CONTROL_WRITE_POL_STRING("Unknown");	break;
	}
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_CPU_READ_DEVICE_SIGNATURE(void)
{
	//DEVICE SIGNATURE is 12 bits (3 characters in hex)
	unsigned long data;

	data=LL_DBGMCU_GetDeviceID();
	STM32_UART_CONTROL_WRITE_POL_STRING("\rDEVICE SIGNATURE: ");
	STM32_UART_CONTROL_CONVERT_NUMBER_TO_HEX_OR_BCD(data,3);
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_CPU_READ_DEVICE_REVISION(void)
{
	//DEVICE REVISION is 16 bits (4 characters in hex)
	unsigned long data;

	data=LL_DBGMCU_GetRevisionID();
	STM32_UART_CONTROL_WRITE_POL_STRING("\rDEVICE REVISION:  ");
	STM32_UART_CONTROL_CONVERT_NUMBER_TO_HEX_OR_BCD(data,4);
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned long STM32_RNG_READ_NUMBER(void)
{
	unsigned long number=0;

	if((LL_RNG_IsActiveFlag_CECS(RNG)==0) && (LL_RNG_IsActiveFlag_SECS(RNG)==0))	//Check if there aren't any errors
	{
		if(LL_RNG_IsActiveFlag_DRDY(RNG)==1)										//Check if the data is ready
		{
			number=LL_RNG_ReadRandData32(RNG);										//Read the RNG number
		}
	}

	return number;
}
