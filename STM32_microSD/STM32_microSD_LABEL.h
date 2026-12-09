//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                            			STM32   -   microSD LABEL                                         	//
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_microSD_FATFS_READ_CARD_LABEL(void);
void STM32_microSD_FATFS_SET_CARD_LABEL(void);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_microSD_FATFS_READ_CARD_LABEL(void)
{
	unsigned char card_label[12]="0";	//Card label max characters is 11!

	if(microSD_CD_READ_PIN==0 && microSD_initialize_flag==microSD_INITIALIZE)
	{
		retSD=f_getlabel(SDPath,card_label,0);	//Get the label of the SD drive
		if(retSD==FR_OK)
		{
			STM32_UART_CONTROL_WRITE_POL_STRING("\rmicroSD card label: ");
			if(card_label[0]!=0 && card_label[1]!=0)
			{
				STM32_UART_CONTROL_WRITE_POL_WITH_SIZE(card_label,strlen(card_label));
			}
			else
			{
				STM32_UART_CONTROL_WRITE_POL_STRING("No label!");
			}
		}
		else
		{
			STM32_UART_CONTROL_WRITE_POL_STRING("\rmicroSD read card label error");
		}
	}
	else
	{
		STM32_microSD_FATFS_CHECK_CONNECTION_AND_READY();
	}
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_microSD_FATFS_SET_CARD_LABEL(void)
{
	/* Card label max characters is 11! */
	unsigned char flag;

	if(microSD_CD_READ_PIN==0 && microSD_initialize_flag==microSD_INITIALIZE)
	{
		STM32_UART_CONTROL_WRITE_POL_STRING("\rmicroSD set new card label: ");

		flag=STM32_microSD_GET_CHARACTERS(11);
		if(flag!=1 && flag!=3)
		{
			retSD=f_setlabel(SeCoNdArY_BuFFeR);//Set the label for the SD drive
			if(retSD==FR_OK)
			{
				STM32_microSD_FATFS_READ_CARD_LABEL();
			}
			else
			{
				STM32_UART_CONTROL_WRITE_POL_STRING("\rmicroSD set card label error");
			}
		}
	}
	else
	{
		STM32_microSD_FATFS_CHECK_CONNECTION_AND_READY();
	}
}
