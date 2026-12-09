//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                            		STM32   -   UART CONTROL                                        	    //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#include "stdio.h"

//Configuration for "printf":
#ifdef __GNUC__
	#define PUTCHAR_PROTOTYPE int __io_putchar(int ch)
#else
	#define PUTCHAR_PROTOTYPE int fputc(int ch,FILE *f)
#endif /* __GNUC__ */


PUTCHAR_PROTOTYPE
{
	HAL_UART_Transmit(&huart6,(uint8_t *)&ch,1,0xffff);

	return ch;
}

//Important! printf("%d\r\n"); is for 9 digits max!
/*
char i='y';
unsigned long n=0x0f123b;
unsigned char bbb[10]="hey man!";
signed long ii=32532678;
printf("Hey ORAN\r\n");
printf("Data: %d\r\n",ii);
printf("Data: %c\r\n",i);
printf("Data: %s\r\n",bbb);
printf("Data: %x | %d\r\n",n,n);
 */

unsigned char uart_control_key;

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_UART_CONTROL_INITIAL(void);
void STM32_UART_CONTROL_WRITE_POL_WITH_SIZE(unsigned char *data,unsigned int size);
void STM32_UART_CONTROL_WRITE_DMA_WITH_SIZE(unsigned char *data,unsigned int size);
void STM32_UART_CONTROL_WRITE_POL_STRING(char *data);
void STM32_UART_CONTROL_WRITE_DMA_STRING(char *data);
void STM32_UART_CONTROL_READ_POL(unsigned int bytes);
void STM32_UART_CONTROL_READ_DMA(unsigned int bytes);
void STM32_UART_CONTROL_STOP_DMA(void);	//Use after DMA, to disable interrupt and clear all flags
////////////////////
void STM32_UART_CONTROL_RECIEVE_1_BYTE_IRQ(void);
////////////////////
void STM32_UART_CONTROL_WRITE_NORMAL_NUMBER(signed long long number);
void STM32_UART_CONTROL_WRITE_POSITIVE_AND_NEGETIVE_NUMBER(signed long number);
void STM32_UART_CONTROL_WRITE_FLOAT_NUMBER(float data);
void STM32_UART_CONTROL_CONVERT_NUMBER_TO_HEX_OR_BCD(unsigned long data,unsigned char number_of_digits);
////////////////////
void STM32_UART_CONTROL_READ_KEY_MAIN_PROGRAM(void);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_UART_CONTROL_INITIAL(void)
{
	/*Disable UART 1*/
	if (HAL_UART_DeInit(&huart6) != HAL_OK)
	{
		Error_Handler();
	}

	huart6.Instance = USART6;
	huart6.Init.BaudRate = UART_BAUDRATE_115200;
	huart6.Init.WordLength = UART_WORDLENGTH_8B;
	huart6.Init.StopBits = UART_STOPBITS_1;
	huart6.Init.Parity = UART_PARITY_NONE;
	huart6.Init.Mode = UART_MODE_TX_RX;
	huart6.Init.HwFlowCtl = UART_HWCONTROL_NONE;
	huart6.Init.OverSampling = UART_OVERSAMPLING_8;
	huart6.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
	huart6.Init.ClockPrescaler = UART_PRESCALER_DIV1;
	huart6.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
	if (HAL_UART_Init(&huart6) != HAL_OK)
	{
		Error_Handler();
	}

	STM32_UART_CONTROL_WRITE_POL_STRING("\rUART CONTROL = 115200, 8n1");
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_UART_CONTROL_WRITE_POL_WITH_SIZE(unsigned char *data,unsigned int size)
{
	/*
	 * USE: write data to 'uart_buffer' (each byte):
	 * uart_buffer[0]=126;
	 * uart_buffer[1]=255;
	 * uart_buffer[2]=6;
	 * And than use this function.
	 *
	 * Polling mode:
	 * CPU waits until the transmit complete, and CAN'T do anything at this time!
	 */
	HAL_UART_Transmit(&huart6,data,size,1000);
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_UART_CONTROL_WRITE_DMA_WITH_SIZE(unsigned char *data,unsigned int size)
{
	/*
	 * USE: write data to 'uart_buffer' (each byte):
	 * uart_buffer[0]=126;
	 * uart_buffer[1]=255;
	 * uart_buffer[2]=6;
	 * And than use this function.
	 *
	 * DMA mode (used with interrupts):
	 * CPU start the transmit when the command 'HAL_UART_Transmit_DMA()' is called,
	 * DMA controller do the transmit while the CPU continue with the other code.
	 * THEY WORKS AT THE SAME TIME! 2 ACTIONS!!!
	 * When DMA controller finished half of the transmit, 'HAL_UART_TxHalfCpltCallback()' is called.
	 * When DMA controller complete the transmit, 'HAL_UART_TxCpltCallback()' is called.
	 */
	HAL_UART_Transmit_DMA(&huart6,data,size);
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_UART_CONTROL_WRITE_POL_STRING(char *data)
{
	/*
	 * USE: write string in this function in '*data': "Hey man how are you?"
	 *
	 * Polling mode:
	 * CPU waits until the transmit complete, and CAN'T do anything at this time!
	 */
	HAL_UART_Transmit(&huart6,data,strlen(data),1000);
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_UART_CONTROL_WRITE_DMA_STRING(char *data)
{
	/*
	 * USE: write string in this function in '*data': "Hey man how are you?"
	 *
	 * DMA mode (used with interrupts):
	 * CPU start the transmit when the command 'HAL_UART_Transmit_DMA()' is called,
	 * DMA controller do the transmit while the CPU continue with the other code.
	 * THEY WORKS AT THE SAME TIME! 2 ACTIONS!!!
	 * When DMA controller finished half of the transmit, 'HAL_UART_TxHalfCpltCallback()' is called.
	 * When DMA controller complete the transmit, 'HAL_UART_TxCpltCallback()' is called.
	 */
	HAL_UART_Transmit_DMA(&huart6,data,strlen(data));
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_UART_CONTROL_READ_POL(unsigned int bytes)
{
	/*
	 * USE: wait until all bytes have read, and save the data read in 'uart_buffer'.
	 *
	 * Polling mode:
	 * CPU waits until the reception complete, and CAN'T do anything at this time!
	 */
	HAL_UART_Receive(&huart6,uart_buffer,bytes,HAL_MAX_DELAY);
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_UART_CONTROL_READ_DMA(unsigned int bytes)
{
	/*
	 * USE: read data as interrupt, means that the CPU continue with the code,
	 * and when a character received, it save in 'uart_buffer', until all bytes have read.
	 *
	 * DMA mode (used with interrupts):
	 * When the command 'HAL_UART_Receive_DMA()' is called, everytime that a character received - an interrupt is made,
	 * and DMA controller save the character.
	 * DMA controller do the reception while the CPU continue with the other code.
	 * THEY WORKS AT THE SAME TIME! 2 ACTIONS!!!
	 * When DMA controller finished half of the reception, 'HAL_UART_RxHalfCpltCallback()' is called.
	 * When DMA controller complete the reception, 'HAL_UART_RxCpltCallback()' is called.
	 */
	HAL_UART_Receive_DMA(&huart6,uart_buffer,bytes);
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_UART_CONTROL_STOP_DMA(void)
{
	/*
	 * Use after DMA, to disable interrupt and clear all flags.
	 */
	HAL_UART_DMAStop(&huart6);
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_UART_CONTROL_RECIEVE_1_BYTE_IRQ(void)
{
	STM32_UART_CONTROL_WRITE_POL_STRING("\r\rD-M-A: ");
	STM32_UART_CONTROL_READ_POL(1);
	uart_control_key=uart_buffer[0];
	STM32_UART_CONTROL_WRITE_NORMAL_NUMBER(uart_control_key);
	STM32_UART_CONTROL_WRITE_POL_STRING("\rqiut");
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_UART_CONTROL_WRITE_NORMAL_NUMBER(signed long long number)
{
    /*The number is 12 digits max*/

	unsigned char digits=0,place,buffer[14];
	unsigned long long compare=1;

	//Calculate the number of digits
	if(number==0)
	{
		digits=1;
	}
	else
	{
		while(number>=compare)
		{
			digits++;

			compare=compare * 10;	//Increment by one digit
		}
	}

	//Organize the number in the buffer
	place=0;
	compare=compare / 10;
	for(;digits>0;digits--)
	{
		buffer[place]=(number/compare)+0x30;
		number=number % compare;
		compare=compare / 10;
		place++;
	}

    buffer[place]='\0';						//End of string sign

    STM32_UART_CONTROL_WRITE_POL_STRING(buffer);
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_UART_CONTROL_WRITE_POSITIVE_AND_NEGETIVE_NUMBER(signed long number)
{
	/*The number is from -2,147,483,648 to 2,147,483,647*/

	if(number>2147483648)
    {
        number=2147483648 - number;
        number=0 - number;
    }

	if(number<0)
	{
		uart_buffer[0]='-';
		number=number*(-1);
	}
	else
	{
		uart_buffer[0]='+';
	}

	uart_buffer[1]=(number/1000000000)+0x30;	//Higher character
    number=number % 1000000000;
    uart_buffer[2]=(number/100000000)+0x30;
    number=number % 100000000;
    uart_buffer[3]=(number/10000000)+0x30;
    number=number % 10000000;
    uart_buffer[4]=(number/1000000)+0x30;
    number=number % 1000000;
    uart_buffer[5]=(number/100000)+0x30;
    number=number % 100000;
    uart_buffer[6]=(number/10000)+0x30;
    number=number % 10000;
    uart_buffer[7]=(number/1000)+0x30;
    number=number % 1000;
    uart_buffer[8]=(number/100)+0x30;
    number=number % 100;
    uart_buffer[9]=(number/10)+0x30;
    number=number % 10;
    uart_buffer[10]=number+0x30;            	//Smallest character

    uart_buffer[11]='\0';						//End of string sign

    STM32_UART_CONTROL_WRITE_POL_STRING(uart_buffer);
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_UART_CONTROL_WRITE_FLOAT_NUMBER(float data)
{
	STM32_CONVERT_FLOAT_TO_STRING(data,6,2);

	STM32_UART_CONTROL_WRITE_POL_STRING(convert_float_to_string_buffer);
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_UART_CONTROL_CONVERT_NUMBER_TO_HEX_OR_BCD(unsigned long data,unsigned char number_of_digits)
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
void STM32_UART_CONTROL_READ_KEY_MAIN_PROGRAM(void)
{
	HAL_UART_Receive(&huart6,uart_buffer,1,1);	//If no key pressed, wait for 1ms (the lower time)
}
