//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                            	STM32   -   microSD REGISTERS CID CSD                                  	    //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_microSD_READ_CID_DATA(void);
void STM32_microSD_READ_CSD_DATA(void);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_microSD_READ_CID_DATA(void)
{
	unsigned char data[6];
	unsigned long temp;

	if(microSD_CD_READ_PIN==0 && microSD_flag==microSD_NO_ERROR)
	{
		HAL_SD_CardCIDTypedef pCID;
		HAL_SD_GetCardCID(&hsd1,&pCID);

		STM32_UART_CONTROL_WRITE_POL_STRING("\r****************\rmicroSD CID data\r****************");

		//Manufacturer ID (HEX) - 0-F
		temp=pCID.ManufacturerID;
		STM32_UART_CONTROL_WRITE_POL_STRING("\rManufacturer ID:            ");
		STM32_microSD_CONVERT_DATA_TO_HEX_OR_BCD_AND_PRINT(temp,2);
		STM32_UART_CONTROL_WRITE_POL_STRING(" Hex");
		switch(temp)
		{
			case 0x01:	STM32_UART_CONTROL_WRITE_POL_STRING(" - Panasonic");		break;
			case 0x02:	STM32_UART_CONTROL_WRITE_POL_STRING(" - Toshiba");			break;
			case 0x03:	STM32_UART_CONTROL_WRITE_POL_STRING(" - SanDisk");			break;
			case 0x1b:	STM32_UART_CONTROL_WRITE_POL_STRING(" - Samsung");			break;
			case 0x1d:	STM32_UART_CONTROL_WRITE_POL_STRING(" - AData");			break;
			case 0x27:	STM32_UART_CONTROL_WRITE_POL_STRING(" - Phison");			break;
			case 0x28:	STM32_UART_CONTROL_WRITE_POL_STRING(" - Lexar");			break;
			case 0x31:	STM32_UART_CONTROL_WRITE_POL_STRING(" - Silicon Power");	break;
			case 0x41:	STM32_UART_CONTROL_WRITE_POL_STRING(" - Kingston");			break;
			case 0x74:	STM32_UART_CONTROL_WRITE_POL_STRING(" - Transcend");		break;
			case 0x76:	STM32_UART_CONTROL_WRITE_POL_STRING(" - Patriot");			break;
			case 0x82:	STM32_UART_CONTROL_WRITE_POL_STRING(" - Sony");				break;
			default:	STM32_UART_CONTROL_WRITE_POL_STRING(" - Unknown");			break;
		}

		//Product Name
		temp=pCID.ProdName1;
		STM32_UART_CONTROL_WRITE_POL_STRING("\rProduct Name:               ");
		data[4]=temp & 0x000000ff;	temp=temp>>8;
		data[3]=temp & 0x000000ff;	temp=temp>>8;
		data[2]=temp & 0x000000ff;	temp=temp>>8;
		data[1]=temp & 0x000000ff;
		temp=pCID.ProdName2;
		data[0]=temp & 0x000000ff;
		STM32_UART_CONTROL_WRITE_POL_WITH_SIZE(data,5);

		//Product Revision (BCD) - 0-F
		temp=pCID.ProdRev;
		STM32_UART_CONTROL_WRITE_POL_STRING("\rProduct Revision:           ");
		STM32_microSD_CONVERT_DATA_TO_HEX_OR_BCD_AND_PRINT((temp>>4) & 0x0f,1);
		STM32_UART_CONTROL_WRITE_POL_STRING(".");
		STM32_microSD_CONVERT_DATA_TO_HEX_OR_BCD_AND_PRINT(temp & 0x0f,1);

		//Serial Number (HEX) - 0-F
		temp=pCID.ProdSN;
		STM32_UART_CONTROL_WRITE_POL_STRING("\rSerial Number:              ");
		STM32_microSD_CONVERT_DATA_TO_HEX_OR_BCD_AND_PRINT(temp,8);
		STM32_UART_CONTROL_WRITE_POL_STRING(" Hex");

		//Manufacture Date Code (BCD) - 0-F
		temp=pCID.ManufactDate;
		STM32_UART_CONTROL_WRITE_POL_STRING("\rManufacture Date Code:      ");
		switch(temp & 0x0f)													//Month
		{
			case 1:		STM32_UART_CONTROL_WRITE_POL_STRING("January");	break;
			case 2:		STM32_UART_CONTROL_WRITE_POL_STRING("February");	break;
			case 3:		STM32_UART_CONTROL_WRITE_POL_STRING("March");		break;
			case 4:		STM32_UART_CONTROL_WRITE_POL_STRING("April");		break;
			case 5:		STM32_UART_CONTROL_WRITE_POL_STRING("May");		break;
			case 6:		STM32_UART_CONTROL_WRITE_POL_STRING("June");		break;
			case 7:		STM32_UART_CONTROL_WRITE_POL_STRING("July");		break;
			case 8:		STM32_UART_CONTROL_WRITE_POL_STRING("August");	break;
			case 9:		STM32_UART_CONTROL_WRITE_POL_STRING("September");	break;
			case 10:	STM32_UART_CONTROL_WRITE_POL_STRING("October");	break;
			case 11:	STM32_UART_CONTROL_WRITE_POL_STRING("November");	break;
			case 12:	STM32_UART_CONTROL_WRITE_POL_STRING("December");	break;
		}
		STM32_UART_CONTROL_WRITE_POL_STRING(" 2");
		temp=temp>>4;														//Take the year only
		STM32_microSD_CONVERT_DATA_TO_HEX_OR_BCD_AND_PRINT((temp / 100),1);	//Year high digit
		temp=temp % 100;
		STM32_microSD_CONVERT_DATA_TO_HEX_OR_BCD_AND_PRINT((temp / 10),1);	//Year medium digit
		temp=temp % 10;
		STM32_microSD_CONVERT_DATA_TO_HEX_OR_BCD_AND_PRINT(temp,1);			//Year low digit
	}
	else
	{
		if(microSD_CD_READ_PIN==1)
		{
			microSD_flag=microSD_NO_SD;
			STM32_UART_CONTROL_WRITE_POL_STRING("\rmicroSD NO SD");
		}

		if(microSD_flag==microSD_ERROR)
		{
			STM32_UART_CONTROL_WRITE_POL_STRING("\rRead CID error!!!");
		}
	}
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_microSD_READ_CSD_DATA(void)
{
	unsigned long temp,calculation;

	if(microSD_CD_READ_PIN==0 && microSD_flag==microSD_NO_ERROR)
	{
		HAL_SD_CardCSDTypedef pCSD;
		HAL_SD_GetCardCSD(&hsd1,&pCSD);

		STM32_UART_CONTROL_WRITE_POL_STRING("\r****************\rmicroSD CSD data\r****************");

		//Max bus clock frequency
		temp=pCSD.MaxBusClkFrec;
		STM32_UART_CONTROL_WRITE_POL_STRING("\rMax bus clock frequency:    ");
		switch(temp & 0x07)	//Compare bits 0-2
		{
			case 0:	calculation=100000;		break;	//100Kb/s
			case 1:	calculation=1000000;	break;	//1Mb/s
			case 2:	calculation=10000000;	break;	//10Mb/s
			case 3:	calculation=100000000;	break;	//100Mb/s
		}
		temp=temp>>3;
		switch(temp & 0x0f)	//Compare bits 3-6
		{
			case 1:		calculation=calculation * 1;	break;
			case 2:		calculation=calculation * 1.2;	break;
			case 3:		calculation=calculation * 1.3;	break;
			case 4:		calculation=calculation * 1.5;	break;
			case 5:		calculation=calculation * 2;	break;
			case 6:		calculation=calculation * 2.5;	break;
			case 7:		calculation=calculation * 3;	break;
			case 8:		calculation=calculation * 3.5;	break;
			case 9:		calculation=calculation * 4;	break;
			case 10:	calculation=calculation * 4.5;	break;
			case 11:	calculation=calculation * 5;	break;
			case 12:	calculation=calculation * 5.5;	break;
			case 13:	calculation=calculation * 6;	break;
			case 14:	calculation=calculation * 7;	break;
			case 15:	calculation=calculation * 8;	break;
		}
		STM32_UART_CONTROL_WRITE_NORMAL_NUMBER(calculation);
		STM32_UART_CONTROL_WRITE_POL_STRING(" Hz");

		//Max read data block length
		/*
		 * microSD with FAT32 (4Gbytes - 32Gbytes) has sectors with 512 bytes,
		 * all other values are in microSD 2Gbytes or less with FAT16 - that can't use with this driver!
		 */

		temp=pCSD.RdBlockLen;
		STM32_UART_CONTROL_WRITE_POL_STRING("\rMax read data block length: ");
		temp=temp & 0x0f;	//Delete high bits
		switch(temp)
		{
			case 9:
				STM32_UART_CONTROL_WRITE_POL_STRING("512 bytes");
				break;
			case 10:
				STM32_UART_CONTROL_WRITE_POL_STRING("1024 bytes, insert another microSD!");
				microSD_flag=microSD_ERROR;
				break;
			case 11:
				STM32_UART_CONTROL_WRITE_POL_STRING("2048 bytes, insert another microSD!");
				microSD_flag=microSD_ERROR;
				break;
			default:
				STM32_UART_CONTROL_WRITE_POL_STRING("insert another microSD!");
				microSD_flag=microSD_ERROR;
		}

		//Device Size
		temp=pCSD.DeviceSize;
		STM32_UART_CONTROL_WRITE_POL_STRING("\rDevice Size:                ");
		microSD_capacity=temp * 512;
		microSD_capacity=microSD_capacity * 512;
		microSD_capacity=microSD_capacity * 2;
		STM32_UART_CONTROL_WRITE_NORMAL_NUMBER(microSD_capacity);
		STM32_UART_CONTROL_WRITE_POL_STRING(" bytes");
		//Print the microSD capacity in gigabytes
		if(microSD_capacity>=3000000000 && microSD_capacity<=5000000000)
		{
			STM32_UART_CONTROL_WRITE_POL_STRING(" (4 Gbytes)");
		}
		else
		{
			if(microSD_capacity>=7000000000 && microSD_capacity<=9000000000)
			{
				STM32_UART_CONTROL_WRITE_POL_STRING(" (8 Gbytes)");
			}
			else
			{
				if(microSD_capacity>=15000000000 && microSD_capacity<=17000000000)
				{
					STM32_UART_CONTROL_WRITE_POL_STRING(" (16 Gbytes)");
				}
				else
				{
					if(microSD_capacity>=31000000000 && microSD_capacity<=33000000000)
					{
						STM32_UART_CONTROL_WRITE_POL_STRING(" (32 Gbytes)");
					}
				}
			}
		}
		//Number of sectors on microSD
		STM32_UART_CONTROL_WRITE_POL_STRING("\rNumber_of_sectors:          ");
		microSD_number_of_sectors_on_card=microSD_capacity / 512;
		STM32_UART_CONTROL_WRITE_NORMAL_NUMBER(microSD_number_of_sectors_on_card);
	}
	else
	{
		if(microSD_CD_READ_PIN==1)
		{
			microSD_flag=microSD_NO_SD;
			STM32_UART_CONTROL_WRITE_POL_STRING("\rmicroSD NO SD");
		}

		if(microSD_flag==microSD_ERROR)
		{
			STM32_UART_CONTROL_WRITE_POL_STRING("\rRead CSD error!!!");
		}
	}
}
