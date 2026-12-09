//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                            	STM32   -   microSD SET TIMESTAMP                                         	//
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_microSD_FATFS_SET_TIMESTAMP(unsigned char *file_path);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_microSD_FATFS_SET_TIMESTAMP(unsigned char *file_path)
{
	unsigned int limit;

	if(microSD_CD_READ_PIN==0)
	{
		//limit=STM32_RTC_SRAM_READ_DATA(RTC_SRAM_WATCH_FLAG);	//Read if the WATCH is calibrating
		//if(limit==0x32F2)
		//{
			//////////////////
			limit=strlen(file_path);
			STM32_UART_CONTROL_WRITE_POL_STRING("\rFile to set timestamp:");
			STM32_UART_CONTROL_WRITE_POL_WITH_SIZE(file_path,limit);
			//////////////////

			//HAL_RTC_GetTime (&hrtc,&sTime,RTC_FORMAT_BIN);
			//HAL_RTC_GetDate (&hrtc,&sDate,RTC_FORMAT_BIN);

			//STM32_UART_3_WRITE_POL_STRING("\rTime: ");
			//Time
			//STM32_UART_3_WRITE_microSD_2_DIGITS(sTime.Hours);
			//STM32_UART_3_WRITE_POL_STRING(":");
			//STM32_UART_3_WRITE_microSD_2_DIGITS(sTime.Minutes);
			//STM32_UART_3_WRITE_POL_STRING(":");
			//STM32_UART_3_WRITE_microSD_2_DIGITS(sTime.Seconds);

			//STM32_UART_3_WRITE_POL_STRING(" Date: ");
			//Date
			//STM32_UART_3_WRITE_microSD_2_DIGITS(sDate.Date);
			//STM32_UART_3_WRITE_POL_STRING("/");
			//STM32_UART_3_WRITE_microSD_2_DIGITS(sDate.Month);
			//STM32_UART_3_WRITE_POL_STRING("/");
			//STM32_UART_3_WRITE_NORMAL_NUMBER(sDate.Year);

			//Organize the data
			//fno.ftime=(sTime.Seconds / 2) + (sTime.Minutes<<5) + (sTime.Hours<<11);
			//fno.fdate=sDate.Date + (sDate.Month<<5) + ((2000 + sDate.Year - 1980) <<9);
			fno.ftime=(30) + (40<<5) + (10<<11);
			fno.fdate=3 + (4<<5) + (1980 <<9);

			//Update the timestamp
			if(f_utime(file_path,&fno)==FR_OK)
			{
				STM32_UART_CONTROL_WRITE_POL_STRING("\rmicroSD timestamp updated!");
			}
			else
			{
				STM32_UART_CONTROL_WRITE_POL_STRING("\rmicroSD timestamp updated failed!");
			}
		//}
		//else
		//{
		//	STM32_UART_3_WRITE_POL_STRING("\rmicroSD timestamp failed due to RTC doesn't calibrating");
		//}
	}
	else
	{
		STM32_microSD_FATFS_CHECK_CONNECTION_AND_READY();
	}
}
