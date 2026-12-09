//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                            STM32   -   microSD CHANGE FILE ATTRIBUTE                                  	//
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_microSD_FATFS_CHANGE_FILE_ATTRIBUTE(unsigned char folder);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_microSD_FATFS_CHANGE_FILE_ATTRIBUTE(unsigned char folder)
{
	unsigned char flag,data,last_1,last_2,last_3;
	unsigned int place,count,limit;

	if(microSD_CD_READ_PIN==0 && microSD_initialize_flag==microSD_INITIALIZE)
	{
		STM32_microSD_SLOW_SPEED();
		HAL_Delay(10);

		STM32_microSD_FATFS_SET_SOURCE_FILE_NAME(folder);

		STM32_UART_CONTROL_WRITE_POL_STRING("\rAttribute setting:");
		STM32_UART_CONTROL_WRITE_POL_STRING("\rRead only-1|Hidden-2|Archive-3|EXIT-e");
		flag=0;
		data=0;
		last_1=0;
		last_2=0;
		last_3=0;
		do
		{
			do
			{
				STM32_UART_CONTROL_READ_POL(1);
			}
			while(uart_buffer[0]!='1' && uart_buffer[0]!='2' && uart_buffer[0]!='3' && uart_buffer[0]!='e');
			switch(uart_buffer[0])
			{
				case '1':
					last_1=!last_1;
					if(last_1==1)
					{
						data=data + AM_RDO;	STM32_UART_CONTROL_WRITE_POL_STRING("\rRead only-Y");
					}
					else
					{
						data=data - AM_RDO;	STM32_UART_CONTROL_WRITE_POL_STRING("\rRead only-N");
					}
					break;
				case '2':
					last_2=!last_2;
					if(last_2==1)
					{
						data=data + AM_HID;	STM32_UART_CONTROL_WRITE_POL_STRING("\rHidden-Y");
					}
					else
					{
						data=data - AM_HID;	STM32_UART_CONTROL_WRITE_POL_STRING("\rHidden-N");
					}
					break;
				case '3':
					last_3=!last_3;
					if(last_3==1)
					{
						data=data + AM_ARC;	STM32_UART_CONTROL_WRITE_POL_STRING("\rArchive-Y");
					}
					else
					{
						data=data - AM_ARC;	STM32_UART_CONTROL_WRITE_POL_STRING("\rArchive-N");
					}
					break;
				case 'e':
					flag=1;	//Stop
					break;
			}
		}
		while(flag==0);

		uart_buffer[0]=0;

		STM32_UART_CONTROL_WRITE_POL_STRING("\rmicroSD change attribute data=");
		STM32_UART_CONTROL_WRITE_NORMAL_NUMBER(data);

		//Reset attribute settings
		if(f_chmod(MaiN_BuFFeR,0,AM_RDO | AM_HID | AM_SYS | AM_ARC)==FR_OK)
		{
			STM32_UART_CONTROL_WRITE_POL_STRING("\rmicroSD change attribute reset");

			HAL_Delay(1);

			//Set the new attribute
			if(f_chmod(MaiN_BuFFeR,data,data)==FR_OK)
			{
				STM32_UART_CONTROL_WRITE_POL_STRING("\rmicroSD change attribute done");
			}
			else
			{
				STM32_UART_CONTROL_WRITE_POL_STRING("\rmicroSD change attribute error");
			}
		}
		else
		{
			STM32_UART_CONTROL_WRITE_POL_STRING("\rmicroSD change attribute reset error");
		}

		STM32_microSD_HIGH_SPEED();
		HAL_Delay(10);
	}
	else
	{
		STM32_microSD_FATFS_CHECK_CONNECTION_AND_READY();
	}
}
