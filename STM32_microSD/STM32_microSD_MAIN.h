//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                            			STM32   -   microSD MAIN                                         	//
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//Set in CUBEMX the GPIO in "project manager" as LL and not as HAL!

/*
 * microSD speed:
 * --------------
 * There are the actions that need the speed to be slower in order to succeed the action:
 * 1) Copy file ("STM32_microSD_FATFS_COPY_FILE();").
 * 2) Move file ("STM32_microSD_FATFS_MOVE_FILE();").
 * 3) Rename file ("STM32_microSD_FATFS_RENAME_FILE();").
 * 4) Change file attribute ("STM32_microSD_FATFS_CHANGE_FILE_ATTRIBUTE();").
 * 5) Delete file ("STM32_microSD_FATFS_DELETE_FILE();").
 *
 * Algorithm architecture:
 * -----------------------
 * 1) Initial the microSD card: "STM32_microSD_MAIN.h" -> "STM32_microSD_INITIAL();"
 * 		(SDIO MCU initial,
 * 		Read CID & CSD registers for size,
 * 		initial with FATFS,
 * 		Check if folders exist,
 * 		Total files and total size)
 * 2) Uninitial the microSD card: "STM32_microSD_MAIN.h" -> "STM32_microSD_UNINITIAL();"
 * 		(SDIO MCU uninitial and unmount FATFS)
 * 3) Read microSD label: "STM32_microSD_LABEL.h" -> "STM32_microSD_FATFS_READ_CARD_LABEL();"
 * 4) Set the microSD label: "STM32_microSD_LABEL.h" -> "STM32_microSD_FATFS_SET_CARD_LABEL();"
 * 5) Read microSD description data: "STM32_microSD_MAIN.h" -> "STM32_microSD_READ_DESCRIPTION_DATA();"
 * 		(CID register,
 * 		CSD register and more)
 * 6) Read file from microSD (fast way, without browser):
 * "STM32_microSD_READ_FILE.h" -> "STM32_microSD_FATFS_READ_FILE_WITH_UART();"
 * "STM32_TFT_ILI9341_SPI_ACTIONS.h" -> "STM32_microSD_FATFS_READ_FILE_WITH_ILI9341();"
 * 7) Create a new file and write: "STM32_microSD_WRITE_FILE.h" -> "STM32_microSD_FATFS_WRITE_TO_FILE();"
 * 8) microSD files browser (properties): "STM32_microSD_FILES_BROWSER.h" -> "STM32_microSD_FATFS_FILES_BROWSER_WITH_PROPERTIES();"
 * 9) microSD files browser (list): "STM32_microSD_FILES_BROWSER.h" -> "STM32_microSD_FATFS_FILES_BROWSER_LIST();"
 *
 * If FATFS error: "FR_DISK_ERR" appear, set another value for "SDMMCCLK clock divide factor" on the STM32CUBMX.
 * For STM32H743IIT: "SDMMCCLK clock divide factor" = 12 (max speed is '0'), when clock=200Mhz.
 *
 * There are 4 variables in FATFS that I used (Inc/fatfs.h):
 * extern uint8_t retSD; 	- Return value for SD
 * extern char SDPath[4];	- SD logical drive path
 * extern FATFS SDFatFS; 	- File system object for SD logical drive
 * extern FIL SDFile; 		- File object for SD
 *
 *			Don't use 'printf()' function with this driver, due to very large numbers (signed long long)!!!
 *
 * 			Before turning-off the power, pull-out the microSD and use "STM32_microSD_UNINITIAL()",
 * 			or the next time you turn-on the power, the microSD driver won't work properly!!!
 */

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*
 * STM32CUBEMX:
 *
 * Driver used: HAL SDMMC1.
 *
 * Driver used: FATFS and HAL DMA.
 */
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//--------------SET PINS:
#define microSD_CD_pin_port			GPIOC
#define microSD_CD_pin_number		LL_GPIO_PIN_13
#define microSD_LED_1_pin_port		GPIOI
#define microSD_LED_1_pin_number	GPIO_PIN_4
#define microSD_LED_2_pin_port		GPIOI
#define microSD_LED_2_pin_number	GPIO_PIN_5

//--------------PINS COMBINATIONS:
#define microSD_CD_READ_PIN			LL_GPIO_IsInputPinSet(microSD_CD_pin_port,microSD_CD_pin_number)
#define microSD_LED_INIT            LL_GPIO_SetOutputPin(microSD_LED_1_pin_port,microSD_LED_1_pin_number);
#define microSD_LED_UNINIT     		LL_GPIO_ResetOutputPin(microSD_LED_1_pin_port,microSD_LED_1_pin_number);
#define microSD_LED_BUSY            LL_GPIO_SetOutputPin(microSD_LED_2_pin_port,microSD_LED_2_pin_number);
#define microSD_LED_FREE     		LL_GPIO_ResetOutputPin(microSD_LED_2_pin_port,microSD_LED_2_pin_number);

#include "STM32_microSD_VARIABLES.h"
#include "STM32_microSD_REGISTERS_CID_CSD.h"
#include "STM32_microSD_FUNCTIONS-ERROR_HANDLING.h"
#include "STM32_microSD_FUNCTIONS-FILE_NAME.h"
#include "STM32_microSD_FUNCTIONS-FILE_SIZE.h"
#include "STM32_microSD_FUNCTIONS-FILES_BROWSER.h"
#include "STM32_microSD_FUNCTIONS-PRINT.h"
#include "STM32_microSD_FILES_BROWSER_PROPERTIES.h"
#include "STM32_microSD_FILES_BROWSER_LIST.h"
#include "STM32_microSD_SET_TIMESTAMP.h"
#include "STM32_microSD_CHECK_IF_FOLDERS_EXIST.h"
#include "STM32_microSD_TOTAL_FILES_TOTAL_SIZE.h"
#include "STM32_microSD_READ_FILE_PROPERTIES.h"
#include "STM32_microSD_LABEL.h"
#include "STM32_microSD_RENAME_FILE.h"
#include "STM32_microSD_CHANGE_FILE_ATTRIBUTE.h"
#include "STM32_microSD_MOVE_FILE.h"
#include "STM32_microSD_COPY_FILE.h"
#include "STM32_microSD_DELETE_FILE.h"
#include "STM32_microSD_READ_FILE.h"
#include "STM32_microSD_NOTPAD.h"
#include "STM32_microSD_WRITE_FILE.h"

#include "string.h"
#include "stdlib.h"

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_microSD_INITIAL(void);	//Check if microSD inserted, and initial (SDIO + FAT)
void STM32_microSD_UNINITIAL(void);	//To remove the microSD, and place on the system's initial
void STM32_microSD_FATFS_INITIAL(void);
void STM32_microSD_FATFS_UNINITIAL(void);
/////////////////////
void STM32_microSD_READ_DESCRIPTION_DATA(void);
/////////////////////
void STM32_microSD_SLOW_SPEED(void);
void STM32_microSD_HIGH_SPEED(void);
/////////////////////
void STM32_microSD_BUSY_LED(void);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_microSD_INITIAL(void)
{
	microSD_initialize_flag=microSD_NOT_INITIALIZE;

	//Check if microSD inserted (CD pin - card detect)
	if(microSD_CD_READ_PIN==0)
	{
		if(microSD_flag==microSD_NO_SD)
		{
			STM32_microSD_SLOW_SPEED();

			STM32_microSD_FATFS_INITIAL();	//Initial microSD with FAT
			fatfs_flag=1;					//Sign that the drive mounted

			microSD_flag=microSD_NO_ERROR;
			STM32_UART_CONTROL_WRITE_POL_STRING("\r****************\rmicroSD SDIO\r****************");
			STM32_UART_CONTROL_WRITE_POL_STRING("\rmicroSD inserted!");

			STM32_microSD_READ_CID_DATA();
			STM32_microSD_READ_CSD_DATA();

			STM32_microSD_FATFS_CHECK_IF_FOLDERS_EXIST();

			STM32_microSD_FATFS_TOTAL_FILES_AND_TOTAL_SIZE();

			if(microSD_flag==microSD_NO_ERROR)
			{
				microSD_initialize_flag=microSD_INITIALIZE;
				STM32_UART_CONTROL_WRITE_POL_STRING("\r");
				STM32_UART_CONTROL_WRITE_POL_STRING("microSD_INITIALIZE");

				microSD_LED_INIT;

				STM32_microSD_HIGH_SPEED();
			}
		}
	}
	else	//If the microSD removed by force
	{
		if(fatfs_flag==1)	//Check only once
		{
			if(HAL_SD_DeInit(&hsd1)==HAL_OK)
			{
				STM32_microSD_FATFS_UNINITIAL();
				STM32_UART_CONTROL_WRITE_POL_STRING("\rmicroSD REMOVED");
			}

			microSD_flag=microSD_NO_SD;

			fatfs_flag=0;	//Sign that the drive unmounted

			microSD_LED_UNINIT;
		}
	}
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_microSD_UNINITIAL(void)
{
	//Uninstall microSD by software
	if(microSD_flag==microSD_NO_ERROR || microSD_flag==microSD_ERROR)
	{
		if(HAL_SD_DeInit(&hsd1)==HAL_OK)
		{
			STM32_microSD_FATFS_UNINITIAL();

			STM32_UART_CONTROL_WRITE_POL_STRING("\rmicroSD can be REMOVED: ");
			while(microSD_CD_READ_PIN==0);	//Wait for the microSD removed
			STM32_UART_CONTROL_WRITE_POL_STRING("Done!");
		}
		else
		{
			STM32_UART_CONTROL_WRITE_POL_STRING("\rmicroSD ERROR unintalling, remove now: ");
			while(microSD_CD_READ_PIN==0);	//Wait for the microSD removed
			STM32_UART_CONTROL_WRITE_POL_STRING("Done!");
		}
	}
	else	//For the system initial, to disable microSD and FAT
	{
		HAL_SD_DeInit(&hsd1);
		STM32_microSD_FATFS_UNINITIAL();
	}

	microSD_flag=microSD_NO_SD;

	microSD_initialize_flag=microSD_NOT_INITIALIZE;

	microSD_LED_UNINIT;
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_microSD_FATFS_INITIAL(void)
{
	retSD = f_mount(&SDFatFS,SDPath,0);	//Mount the SD drive
	if(retSD)
	{
		STM32_UART_CONTROL_WRITE_POL_STRING("\rFATFS mount error");
		Error_Handler();
	}
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_microSD_FATFS_UNINITIAL(void)
{
	retSD = f_mount(0,SDPath,0);	//Unmount the SD drive
	if(retSD)
	{
		STM32_UART_CONTROL_WRITE_POL_STRING("\rFATFS unmount error");
		Error_Handler();
	}
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_microSD_READ_DESCRIPTION_DATA(void)
{
	if(microSD_CD_READ_PIN==0)
	{
		STM32_microSD_READ_CID_DATA();
		STM32_microSD_READ_CSD_DATA();
		STM32_microSD_FATFS_TOTAL_FILES_AND_TOTAL_SIZE();
	}
	else
	{
		microSD_flag=microSD_NO_SD;
		STM32_UART_CONTROL_WRITE_POL_STRING("\rmicroSD NO SD");

		microSD_LED_UNINIT;
	}
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_microSD_SLOW_SPEED(void)
{
	/* USER CODE BEGIN SDMMC1_Init 0 */

	/* USER CODE END SDMMC1_Init 0 */

	/* USER CODE BEGIN SDMMC1_Init 1 */

	/* USER CODE END SDMMC1_Init 1 */
	hsd1.Instance = SDMMC1;
	hsd1.Init.ClockEdge = SDMMC_CLOCK_EDGE_RISING;
	hsd1.Init.ClockPowerSave = SDMMC_CLOCK_POWER_SAVE_DISABLE;
	hsd1.Init.BusWide = SDMMC_BUS_WIDE_4B;
	hsd1.Init.HardwareFlowControl = SDMMC_HARDWARE_FLOW_CONTROL_DISABLE;
	hsd1.Init.ClockDiv = 20;	//SDMMC1,2 = 200MHz => 200/(20 * 2) = 5MHz
	//hsd1.Init.TranceiverPresent = SDMMC_TRANSCEIVER_NOT_PRESENT;
	/* USER CODE BEGIN SDMMC1_Init 2 */

	/* USER CODE END SDMMC1_Init 2 */

	if(HAL_SD_DeInit(&hsd1)==HAL_OK)
	{
		HAL_Delay(100);

		if (HAL_SD_Init(&hsd1) == HAL_OK)
		{
			STM32_UART_CONTROL_WRITE_POL_STRING("\rmicroSD slow speed");
		}
	}

	printf("(=%d)\n",hsd1.Init.ClockDiv);
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_microSD_HIGH_SPEED(void)
{
	HAL_Delay(100);

	hsd1.Init.ClockDiv = 4;
	STM32_UART_CONTROL_WRITE_POL_STRING("\rmicroSD high speed");

	HAL_Delay(100);

	printf("(=%d)\n",hsd1.Init.ClockDiv);
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_microSD_BUSY_LED(void)
{
	microSD_led_busy_counter++;

	if(microSD_led_busy_counter==10)	//Every 10 sectors
	{
		switch(microSD_led_busy)
		{
			case 0:	microSD_LED_BUSY;	break;
			case 1:	microSD_LED_FREE;	break;
		}

		microSD_led_busy_counter=0;	//Reset

		microSD_led_busy=!microSD_led_busy;
	}
}
