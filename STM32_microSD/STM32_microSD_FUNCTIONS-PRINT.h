//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                            	STM32   -   microSD FUNCTIONS-PRINT                                        	//
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_microSD_CONVERT_DATA_TO_HEX_OR_BCD_AND_PRINT(unsigned long data,unsigned char number_of_digits);
void STM32_UART_CONTROL_WRITE_microSD_2_DIGITS(unsigned char number);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_microSD_CONVERT_DATA_TO_HEX_OR_BCD_AND_PRINT(unsigned long data,unsigned char number_of_digits)
{
	unsigned char hex[9],place;

	/*
	 * Read the number ("data") as HEX, by divide it to digits with 4 bits each.
	 */

	for(place=number_of_digits;place>0;place--)
	{
		hex[place-1]=data & 0x0f;				//Delete high 4 bits

		if(hex[place-1]>=0 && hex[place-1]<=9)	//0-9
		{
			hex[place-1]=hex[place-1] + 0x30;	//convert to ASCII
		}
		else									//A-F
		{
			hex[place-1]=hex[place-1] + 0x37;	//convert to ASCII
		}

		data=data>>4;
	}

	STM32_UART_CONTROL_WRITE_POL_WITH_SIZE(hex,number_of_digits);
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_UART_CONTROL_WRITE_microSD_2_DIGITS(unsigned char number)
{
    uart_buffer[0]=(number/10)+0x30;	//Higher character
    number=number % 10;
    uart_buffer[1]=number+0x30;         //Smallest character

    uart_buffer[2]='\0';				//End of string sign

    STM32_UART_CONTROL_WRITE_POL_STRING(uart_buffer);
}
