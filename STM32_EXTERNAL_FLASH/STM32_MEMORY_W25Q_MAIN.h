//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                               STM32   -   EXTERNAL FLASH W25Q128JV / W25Q256JV / W25Q512JV                      			//
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

/*
 * 'hqspi.Init.ClockPrescaler = 1;' (from: 'Src'->'quadspi.c') => 200MHz/(ClockPrescaler+1)= 200MHz/(1+1)=100MHz
 * The QSPI COCK = 100MHz * 4 bits = 400MHz
 */

#define MEMORY_W25Q128JV_16Mbyte		1
#define MEMORY_W25Q256JV_32Mbyte		2
#define MEMORY_W25Q512JV_64Mbyte		3

//Select only one device
//#include "STM32_EXTERNAL_FLASH/W25Q128JV.h"
//#include "STM32_EXTERNAL_FLASH/W25Q256JV.h"
#include "STM32_EXTERNAL_FLASH/W25Q512JV.h"

#define W25Q_STATUS_REGISTER_1			1
#define W25Q_STATUS_REGISTER_2			2
#define W25Q_STATUS_REGISTER_3			3

QSPI_CommandTypeDef 					s_command;
QSPI_AutoPollingTypeDef 				s_config;
QSPI_MemoryMappedTypeDef				sMemMappedCfg;

#define W25Q_ERASE_4KBYTES				0x20
#define W25Q_ERASE_32KBYTES				0x52
#define W25Q_ERASE_64KBYTES				0xd8
#define W25Q_ERASE_CHIP					0xc7

#define W25Q_ERROR_WRITE_ENABNLE		STM32_UART_CONTROL_WRITE_POL_STRING("\rERROR (WriteEnable)");
#define W25Q_ERROR_COMMAND				STM32_UART_CONTROL_WRITE_POL_STRING("\rERROR (Command)");
#define W25Q_ERROR_MEMORY_READY			STM32_UART_CONTROL_WRITE_POL_STRING("\rERROR (MemReady)");
#define W25Q_ERROR_RECEIVE				STM32_UART_CONTROL_WRITE_POL_STRING("\rERROR (Receive)");
#define W25Q_ERROR_MEMORY_MAP			STM32_UART_CONTROL_WRITE_POL_STRING("\rERROR (Memory map)");

//Define the QSPI memory map address
__IO uint8_t *qspi_addr = (__IO uint8_t *)(0x90000000);

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_W25Q_INITIAL(void);
void STM32_W25Q_ENTER_LOW_POWER_MODE(void);
void STM32_W25Q_EXIT_LOW_POWER_MODE(void);
void STM32_W25Q_ERASE(unsigned char erase_action,unsigned long address);
void STM32_W25Q_WRITE(unsigned char *data,unsigned long address,unsigned long size);
void STM32_W25Q_READ(unsigned char *data,unsigned long address,unsigned long size);
void STM32_W25Q_MEMORY_MAP_SET_MODE(void);
void STM32_W25Q_MEMORY_MAP_SET_ADDRESS(unsigned long address);
unsigned char STM32_W25Q_READ_STATUS_REGISTER(unsigned char status_register);
unsigned char STM32_W25Q_WAIT_BUSY(void);
void STM32_W25Q_WRITE_STATUS_REGISTER(unsigned char status_register,unsigned char data);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_W25Q_INITIAL(void)
{
	unsigned char data[10],place,flag=0,id1,id2,id3,id4,reg;

	switch(EXTERNAL_FLASH_MEMORY_SELECTION)
	{
		case MEMORY_W25Q128JV_16Mbyte:
			STM32_UART_CONTROL_WRITE_POL_STRING("\rW25Q128FV INITIAL");
			id1=0xef;	id2=0x17;	id3=0x40;	id4=0x18;
			break;
		case MEMORY_W25Q256JV_32Mbyte:
			STM32_UART_CONTROL_WRITE_POL_STRING("\rW25Q256FV INITIAL");
			id1=0xef;	id2=0x18;	id3=0x40;	id4=0x19;
			break;
		case MEMORY_W25Q512JV_64Mbyte:
			STM32_UART_CONTROL_WRITE_POL_STRING("\rW25Q512FV INITIAL");
			id1=0xef;	id2=0x19;	id3=0x40;	id4=0x20;
			break;
	}

	BSP_QSPI_Init();

	/* Read Manufacture/Device ID - 1 line */
	s_command.InstructionMode   = QSPI_INSTRUCTION_1_LINE;
	s_command.Instruction       = READ_ID_CMD;
	s_command.AddressMode       = QSPI_ADDRESS_1_LINE;
	s_command.AddressSize       = QSPI_ADDRESS_24_BITS;
	s_command.Address           = 0x000000;
  	s_command.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
  	s_command.DataMode          = QSPI_DATA_1_LINE;
  	s_command.DummyCycles       = 0;
  	s_command.NbData            = 2;
  	s_command.DdrMode           = QSPI_DDR_MODE_DISABLE;
  	s_command.DdrHoldHalfCycle  = QSPI_DDR_HHC_ANALOG_DELAY;
  	s_command.SIOOMode          = QSPI_SIOO_INST_EVERY_CMD;

  	if(HAL_QSPI_Command(&hqspi, &s_command, HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
  	{
		W25Q_ERROR_COMMAND;
  	}
	if(HAL_QSPI_Receive(&hqspi, data, HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
	{
		W25Q_ERROR_RECEIVE;
	}
	STM32_UART_CONTROL_WRITE_POL_STRING("\rRead Device ID (1 line)           - ");
	if(data[0]==id1 && data[1]==id2)
	{
		STM32_UART_CONTROL_WRITE_POL_STRING("OK");
		flag++;
	}
	else
	{
		STM32_UART_CONTROL_WRITE_POL_STRING("ERROR");
	}
	STM32_UART_CONTROL_WRITE_POL_STRING(", (");
	STM32_UART_CONTROL_CONVERT_NUMBER_TO_HEX_OR_BCD(data[0],2);
	STM32_UART_CONTROL_CONVERT_NUMBER_TO_HEX_OR_BCD(data[1],2);
	STM32_UART_CONTROL_WRITE_POL_STRING(")");
	/////////////////////////////////////////////////////////////////////
	/* Read Manufacture/Device ID Dual I/O - 2 lines */
	s_command.InstructionMode   = QSPI_INSTRUCTION_1_LINE;
	s_command.Instruction       = DUAL_READ_ID_CMD;
	s_command.AddressMode       = QSPI_ADDRESS_2_LINES;
	s_command.AddressSize       = QSPI_ADDRESS_24_BITS;
	s_command.Address           = 0x000000;
	s_command.AlternateByteMode = QSPI_ALTERNATE_BYTES_2_LINES;
	s_command.AlternateBytesSize= QSPI_ALTERNATE_BYTES_8_BITS;
	s_command.AlternateBytes    = 0;
	s_command.DataMode          = QSPI_DATA_2_LINES;
	s_command.DummyCycles       = 0;
	s_command.NbData            = 2;
	s_command.DdrMode           = QSPI_DDR_MODE_DISABLE;
	s_command.DdrHoldHalfCycle  = QSPI_DDR_HHC_ANALOG_DELAY;
	s_command.SIOOMode          = QSPI_SIOO_INST_EVERY_CMD;

	if(HAL_QSPI_Command(&hqspi, &s_command, HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
	{
		W25Q_ERROR_COMMAND;
	}
	if(HAL_QSPI_Receive(&hqspi, data, HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
	{
		W25Q_ERROR_RECEIVE;
	}
	STM32_UART_CONTROL_WRITE_POL_STRING("\rRead Device ID (2 lines)          - ");
	if(data[0]==id1 && data[1]==id2)
	{
		STM32_UART_CONTROL_WRITE_POL_STRING("OK");
		flag++;
	}
	else
	{
		STM32_UART_CONTROL_WRITE_POL_STRING("ERROR");
	}
	STM32_UART_CONTROL_WRITE_POL_STRING(", (");
	STM32_UART_CONTROL_CONVERT_NUMBER_TO_HEX_OR_BCD(data[0],2);
	STM32_UART_CONTROL_CONVERT_NUMBER_TO_HEX_OR_BCD(data[1],2);
	STM32_UART_CONTROL_WRITE_POL_STRING(")");
	/////////////////////////////////////////////////////////////////////
	/* Read Manufacture/Device ID Quad I/O - 4 lines */
	s_command.InstructionMode   = QSPI_INSTRUCTION_1_LINE;
	s_command.Instruction       = QUAD_READ_ID_CMD;
	s_command.AddressMode       = QSPI_ADDRESS_4_LINES;
	s_command.AddressSize       = QSPI_ADDRESS_24_BITS;
	s_command.Address           = 0x000000;
	s_command.AlternateByteMode = QSPI_ALTERNATE_BYTES_4_LINES;
	s_command.AlternateBytesSize= QSPI_ALTERNATE_BYTES_8_BITS;
	s_command.AlternateBytes    = 0x00;
	s_command.DataMode          = QSPI_DATA_4_LINES;
	s_command.DummyCycles       = 12;
	s_command.NbData            = 2;
	s_command.DdrMode           = QSPI_DDR_MODE_DISABLE;
	s_command.DdrHoldHalfCycle  = QSPI_DDR_HHC_ANALOG_DELAY;
	s_command.SIOOMode          = QSPI_SIOO_INST_EVERY_CMD;

	if(HAL_QSPI_Command(&hqspi, &s_command, HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
	{
		W25Q_ERROR_COMMAND;
	}
	if(HAL_QSPI_Receive(&hqspi, data, HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
	{
		W25Q_ERROR_RECEIVE;
	}
	STM32_UART_CONTROL_WRITE_POL_STRING("\rRead Device ID (4 lines)          - ");
	if(data[0]==id1 && data[1]==id2)
	{
		STM32_UART_CONTROL_WRITE_POL_STRING("OK");
		flag++;
	}
	else
	{
		STM32_UART_CONTROL_WRITE_POL_STRING("ERROR");
	}
	STM32_UART_CONTROL_WRITE_POL_STRING(", (");
	STM32_UART_CONTROL_CONVERT_NUMBER_TO_HEX_OR_BCD(data[0],2);
	STM32_UART_CONTROL_CONVERT_NUMBER_TO_HEX_OR_BCD(data[1],2);
	STM32_UART_CONTROL_WRITE_POL_STRING(")");
	/////////////////////////////////////////////////////////////////////
	/* Read JEDEC ID */
	s_command.InstructionMode   = QSPI_INSTRUCTION_1_LINE;
	s_command.Instruction       = READ_JEDEC_ID_CMD;
	s_command.AddressMode       = QSPI_ADDRESS_NONE;
	s_command.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
	s_command.DataMode          = QSPI_DATA_1_LINE;
	s_command.DummyCycles       = 0;
	s_command.NbData            = 3;
	s_command.DdrMode           = QSPI_DDR_MODE_DISABLE;
	s_command.DdrHoldHalfCycle  = QSPI_DDR_HHC_ANALOG_DELAY;
	s_command.SIOOMode          = QSPI_SIOO_INST_EVERY_CMD;

	if(HAL_QSPI_Command(&hqspi, &s_command, HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
	{
		W25Q_ERROR_COMMAND;
	}
	if(HAL_QSPI_Receive(&hqspi, data, HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
	{
		W25Q_ERROR_RECEIVE;
	}
	STM32_UART_CONTROL_WRITE_POL_STRING("\rRead JEDEC ID (1 line)            - ");
	if(data[0]==id1 && data[1]==id3 && data[2]==id4)
	{
		STM32_UART_CONTROL_WRITE_POL_STRING("OK");
		flag++;
	}
	else
	{
		STM32_UART_CONTROL_WRITE_POL_STRING("ERROR");
	}
	STM32_UART_CONTROL_WRITE_POL_STRING(", (");
	STM32_UART_CONTROL_CONVERT_NUMBER_TO_HEX_OR_BCD(data[0],2);
	STM32_UART_CONTROL_CONVERT_NUMBER_TO_HEX_OR_BCD(data[1],2);
	STM32_UART_CONTROL_CONVERT_NUMBER_TO_HEX_OR_BCD(data[2],2);
	STM32_UART_CONTROL_WRITE_POL_STRING(")");
	/////////////////////////////////////////////////////////////////////
	/* Read register_2 - to make sure 'QE' bit is set */
	s_command.InstructionMode   = QSPI_INSTRUCTION_1_LINE;
	s_command.Instruction       = READ_STATUS_REG2_CMD;
	s_command.AddressMode       = QSPI_ADDRESS_NONE;
	s_command.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
	s_command.DataMode          = QSPI_DATA_1_LINE;
  	s_command.DummyCycles       = 0;
  	s_command.NbData            = 1;
  	s_command.DdrMode           = QSPI_DDR_MODE_DISABLE;
  	s_command.DdrHoldHalfCycle  = QSPI_DDR_HHC_ANALOG_DELAY;
  	s_command.SIOOMode          = QSPI_SIOO_INST_EVERY_CMD;

  	if(HAL_QSPI_Command(&hqspi, &s_command, HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
  	{
		W25Q_ERROR_COMMAND;
  	}
	if(HAL_QSPI_Receive(&hqspi, data, HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
	{
		W25Q_ERROR_RECEIVE;
	}
	STM32_UART_CONTROL_WRITE_POL_STRING("\rRead STATUS REGISTER 2 (1 line)   - ");
	data[0]=data[0] & 0x02;
	if(data[0]==0x02)
	{
		STM32_UART_CONTROL_WRITE_POL_STRING("OK");
		flag++;
	}
	else
	{
		STM32_UART_CONTROL_WRITE_POL_STRING("ERROR");
	}
	STM32_UART_CONTROL_WRITE_POL_STRING(", (");
	STM32_UART_CONTROL_CONVERT_NUMBER_TO_HEX_OR_BCD(data[0],2);
	STM32_UART_CONTROL_WRITE_POL_STRING(")");
	/////////////////////////////////////////////////////////////////////
	/* Read Unique ID number */
	s_command.InstructionMode   = QSPI_INSTRUCTION_1_LINE;
	s_command.Instruction       = 0x4b;
	s_command.AddressMode       = QSPI_ADDRESS_NONE;
	s_command.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
	s_command.DataMode          = QSPI_DATA_1_LINE;
  	s_command.DummyCycles       = 24;
  	s_command.NbData            = 9;
  	s_command.DdrMode           = QSPI_DDR_MODE_DISABLE;
  	s_command.DdrHoldHalfCycle  = QSPI_DDR_HHC_ANALOG_DELAY;
  	s_command.SIOOMode          = QSPI_SIOO_INST_EVERY_CMD;

  	if(HAL_QSPI_Command(&hqspi, &s_command, HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
  	{
		W25Q_ERROR_COMMAND;
  	}
	if(HAL_QSPI_Receive(&hqspi, data, HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
	{
		W25Q_ERROR_RECEIVE;
	}
	STM32_UART_CONTROL_WRITE_POL_STRING("\rRead Unique ID number (1 line)    = ");
	for(place=1;place<9;place++)
	{
		STM32_UART_CONTROL_CONVERT_NUMBER_TO_HEX_OR_BCD(data[place],2);
	}

	if(flag==5)
	{
		switch(EXTERNAL_FLASH_MEMORY_SELECTION)
		{
			case MEMORY_W25Q128JV_16Mbyte:
				STM32_UART_CONTROL_WRITE_POL_STRING("\rW25Q128FV READY");
				break;
			case MEMORY_W25Q256JV_32Mbyte:
				STM32_UART_CONTROL_WRITE_POL_STRING("\rW25Q256FV READY");
				QSPI_4_byte_address_mode();
				break;
			case MEMORY_W25Q512JV_64Mbyte:
				STM32_UART_CONTROL_WRITE_POL_STRING("\rW25Q512FV READY");
				QSPI_4_byte_address_mode();
				break;
		}
	}
	else
	{
		STM32_UART_CONTROL_WRITE_POL_STRING("\rW25Q128FV ERROR");
	}
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_W25Q_ENTER_LOW_POWER_MODE(void)
{
	/* Power down */
	s_command.InstructionMode   = QSPI_INSTRUCTION_1_LINE;
	s_command.Instruction       = 0xb9;
	s_command.AddressMode       = QSPI_ADDRESS_NONE;
	s_command.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
	s_command.DataMode          = QSPI_DATA_NONE;
  	s_command.DdrMode           = QSPI_DDR_MODE_DISABLE;
  	s_command.DdrHoldHalfCycle  = QSPI_DDR_HHC_ANALOG_DELAY;
  	s_command.SIOOMode          = QSPI_SIOO_INST_EVERY_CMD;

  	if(HAL_QSPI_Command(&hqspi, &s_command, HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
  	{
		W25Q_ERROR_COMMAND;
  	}

  	HAL_Delay(3);

	STM32_UART_CONTROL_WRITE_POL_STRING("\rEntered power down mode");
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_W25Q_EXIT_LOW_POWER_MODE(void)
{
	unsigned char data[2];

	/* Release power down/Device ID */
	s_command.InstructionMode   = QSPI_INSTRUCTION_1_LINE;
	s_command.Instruction       = 0xab;
	s_command.AddressMode       = QSPI_ADDRESS_NONE;
	s_command.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
	s_command.DataMode          = QSPI_DATA_1_LINE;
  	s_command.DummyCycles       = 24;
  	s_command.NbData            = 2;
  	s_command.DdrMode           = QSPI_DDR_MODE_DISABLE;
  	s_command.DdrHoldHalfCycle  = QSPI_DDR_HHC_ANALOG_DELAY;
  	s_command.SIOOMode          = QSPI_SIOO_INST_EVERY_CMD;

  	if(HAL_QSPI_Command(&hqspi, &s_command, HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
  	{
		W25Q_ERROR_COMMAND;
  	}
	if(HAL_QSPI_Receive(&hqspi, data, HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
	{
		W25Q_ERROR_RECEIVE;
	}

	HAL_Delay(5);

	STM32_UART_CONTROL_WRITE_POL_STRING("\rExit power down mode: ");

	if(data[0]==0x17)
	{
		STM32_UART_CONTROL_WRITE_POL_STRING("OK");
	}
	else
	{
		STM32_UART_CONTROL_WRITE_POL_STRING("ERROR");
	}
	STM32_UART_CONTROL_WRITE_POL_STRING(", (");
	STM32_UART_CONTROL_CONVERT_NUMBER_TO_HEX_OR_BCD(data[0],2);
	STM32_UART_CONTROL_WRITE_POL_STRING(")");
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_W25Q_ERASE(unsigned char erase_action,unsigned long address)
{
	unsigned long wait_time;

	if(STM32_W25Q_WAIT_BUSY()==HAL_OK)
	{
		switch(EXTERNAL_FLASH_MEMORY_SELECTION)
		{
			case MEMORY_W25Q128JV_16Mbyte:	STM32_UART_CONTROL_WRITE_POL_STRING("\rW25Q128FV Erase: ");	break;
			case MEMORY_W25Q256JV_32Mbyte:	STM32_UART_CONTROL_WRITE_POL_STRING("\rW25Q256FV Erase: ");	break;
			case MEMORY_W25Q512JV_64Mbyte:	STM32_UART_CONTROL_WRITE_POL_STRING("\rW25Q512FV Erase: ");	break;
		}

		switch(erase_action)
		{
			case W25Q_ERASE_4KBYTES:	wait_time=W25Q_SUBSECTOR_ERASE_MAX_TIME;	break;
			case W25Q_ERASE_32KBYTES:
			case W25Q_ERASE_64KBYTES:	wait_time=W25Q_SECTOR_ERASE_MAX_TIME;		break;
			case W25Q_ERASE_CHIP:		wait_time=W25Q_BULK_ERASE_MAX_TIME;			break;
		}

		/* Initialize the erase command */
		s_command.InstructionMode   = QSPI_INSTRUCTION_1_LINE;
		s_command.Instruction       = erase_action;

		if(erase_action!=W25Q_ERASE_CHIP)
		{
			s_command.AddressMode       = QSPI_ADDRESS_1_LINE;
			s_command.AddressSize       = EXTERNAL_FLASH_ADDRESS_BITS;
			s_command.Address           = address;
		}

		switch(EXTERNAL_FLASH_MEMORY_SELECTION)
		{
			case MEMORY_W25Q128JV_16Mbyte:	STM32_UART_CONTROL_WRITE_POL_STRING("(take about 40 seconds): ");	break;
			case MEMORY_W25Q256JV_32Mbyte:	STM32_UART_CONTROL_WRITE_POL_STRING("(take about 1.2 minutes): ");	break;
			case MEMORY_W25Q512JV_64Mbyte:	STM32_UART_CONTROL_WRITE_POL_STRING("(take about 3.3 minutes): ");	break;
		}

		s_command.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
		s_command.DataMode          = QSPI_DATA_NONE;
		s_command.DummyCycles       = 0;
		s_command.DdrMode           = QSPI_DDR_MODE_DISABLE;
		s_command.DdrHoldHalfCycle  = QSPI_DDR_HHC_ANALOG_DELAY;
		s_command.SIOOMode          = QSPI_SIOO_INST_EVERY_CMD;

		if(QSPI_WriteEnable() != HAL_OK)
		{
			W25Q_ERROR_WRITE_ENABNLE;
		}
		if(HAL_QSPI_Command(&QSPIHandle, &s_command, HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
		{
			W25Q_ERROR_COMMAND;
		}
		if(QSPI_AutoPollingMemReady1(wait_time) != HAL_OK)
		{
			W25Q_ERROR_MEMORY_READY;
		}

		STM32_UART_CONTROL_WRITE_POL_STRING("Done");
	}
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_W25Q_WRITE(unsigned char *data,unsigned long address,unsigned long size)
{
	STM32_UART_CONTROL_WRITE_POL_STRING("\rWrite: ");
	BSP_QSPI_Write(data,address,size);
	STM32_UART_CONTROL_WRITE_POL_STRING("Done");
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_W25Q_READ(unsigned char *data,unsigned long address,unsigned long size)
{
	STM32_UART_CONTROL_WRITE_POL_STRING("\rRead: ");

	/* Initialize the read command */
	s_command.InstructionMode   = QSPI_INSTRUCTION_1_LINE;
	s_command.Instruction       = QUAD_OUT_FAST_READ_CMD;
	s_command.AddressMode       = QSPI_ADDRESS_1_LINE;
	s_command.AddressSize       = EXTERNAL_FLASH_ADDRESS_BITS;
	s_command.Address           = address;
	s_command.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
	s_command.DataMode          = QSPI_DATA_4_LINES;
	s_command.DummyCycles       = W25Q_DUMMY_CYCLES_READ_QUAD;
	s_command.NbData            = size;
	s_command.DdrMode           = QSPI_DDR_MODE_DISABLE;
	s_command.DdrHoldHalfCycle  = QSPI_DDR_HHC_ANALOG_DELAY;
	s_command.SIOOMode          = QSPI_SIOO_INST_EVERY_CMD;

	if(HAL_QSPI_Command(&QSPIHandle, &s_command, HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
	{
		W25Q_ERROR_COMMAND;
	}
	if(HAL_QSPI_Receive(&QSPIHandle, data, HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
	{
		W25Q_ERROR_RECEIVE;
	}

	STM32_UART_CONTROL_WRITE_POL_STRING("Done");
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_W25Q_MEMORY_MAP_SET_MODE(void)
{
	STM32_UART_CONTROL_WRITE_POL_STRING("\rW25Q128FV Memory map: ");

	//QSPI_4_byte_address_mode();

	/* Initialize the read command */
	s_command.InstructionMode   = QSPI_INSTRUCTION_1_LINE;
	s_command.Instruction       = QUAD_OUT_FAST_READ_CMD;
	s_command.AddressMode       = QSPI_ADDRESS_1_LINE;
	s_command.AddressSize       = EXTERNAL_FLASH_ADDRESS_BITS;
	s_command.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
	s_command.DataMode          = QSPI_DATA_4_LINES;
	s_command.DummyCycles       = W25Q_DUMMY_CYCLES_READ_QUAD;
	s_command.DdrMode           = QSPI_DDR_MODE_DISABLE;
	s_command.DdrHoldHalfCycle  = QSPI_DDR_HHC_ANALOG_DELAY;
	s_command.SIOOMode          = QSPI_SIOO_INST_EVERY_CMD;
    /* Reading Sequence */

    sMemMappedCfg.TimeOutActivation = QSPI_TIMEOUT_COUNTER_DISABLE;

    if(HAL_QSPI_MemoryMapped(&QSPIHandle, &s_command, &sMemMappedCfg) != HAL_OK)
    {
    	W25Q_ERROR_MEMORY_MAP;
    }

	STM32_UART_CONTROL_WRITE_POL_STRING("Done");
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_W25Q_MEMORY_MAP_SET_ADDRESS(unsigned long address)
{
	qspi_addr = (__IO uint8_t *)(0x90000000 + address);

	/* Example for reading:
	 * for(i=0;i<10;i++)
	 * {
	 * 		STM32_UART_CONTROL_WRITE_NORMAL_NUMBER(*qspi_addr);		//'*qspi_addr' read from the current address
	 * 		STM32_UART_CONTROL_WRITE_POL_STRING("-");
	 * 		qspi_addr++;											//Increment the QSPI address
	 * }
	 */
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned char STM32_W25Q_READ_STATUS_REGISTER(unsigned char status_register)
{
	unsigned char data,reg;

	QSPI_CommandTypeDef s_command;

	STM32_UART_CONTROL_WRITE_POL_STRING("\rW25Q read status register ");

	/* Initialize the read command */
	s_command.InstructionMode   = QSPI_INSTRUCTION_1_LINE;

	switch(status_register)
	{
		case W25Q_STATUS_REGISTER_1:	data=READ_STATUS_REG1_CMD;	STM32_UART_CONTROL_WRITE_POL_STRING("1");	break;
		case W25Q_STATUS_REGISTER_2:	data=READ_STATUS_REG2_CMD;	STM32_UART_CONTROL_WRITE_POL_STRING("2");	break;
		case W25Q_STATUS_REGISTER_3:	data=READ_STATUS_REG3_CMD;	STM32_UART_CONTROL_WRITE_POL_STRING("3");	break;
	}

	   /* Initialize the read flag status register command */
	   s_command.AddressMode       = QSPI_ADDRESS_NONE;
	   s_command.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
	   s_command.DataMode          = QSPI_DATA_1_LINE;
	   s_command.DummyCycles       = 0;
	   s_command.NbData            = 1;
	   s_command.DdrMode           = QSPI_DDR_MODE_DISABLE;
	   s_command.DdrHoldHalfCycle  = QSPI_DDR_HHC_ANALOG_DELAY;
	   s_command.SIOOMode          = QSPI_SIOO_INST_EVERY_CMD;

	   /* Configure the command */
	   if (HAL_QSPI_Command(&QSPIHandle, &s_command, HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
	   {
	     return QSPI_ERROR;
	   }

	   /* Reception of the data */
	   if (HAL_QSPI_Receive(&QSPIHandle, &reg, HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
	   {
	     return QSPI_ERROR;
	   }

	return reg;
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned char STM32_W25Q_WAIT_BUSY(void)
{
	/* Configure automatic polling mode to wait the memory is ready */
	if (QSPI_AutoPollingMemReady1(HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != QSPI_OK)
	{
		return HAL_ERROR;
	}

	return HAL_OK;
}

#include "STM32_EXTERNAL_FLASH/STM32_microSD_W25Q.h"

