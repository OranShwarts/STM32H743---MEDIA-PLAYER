//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                            		STM32   -   POWER MODES                                         	    //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*
 * STM32CUBEMX:
 * Driver used: HAL PWR.
 */
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_LOW_POWER_SLEEP_MODE(void);	//Don't use it!
void STM32_LOW_POWER_STANDBY_MODE(void);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_LOW_POWER_SLEEP_MODE(void)
{
	/*
	 * CLOCKS 	- on
	 * CPU 		- off
	 * GPIO 	- on
	 * MODULES 	- on
	 *
	 * Wake-up options:
	 * Any interrupt/event.
	 *
	 * Wake-up position:
	 * Continue from last command.
	 */

	STM32_UART_CONTROL_WRITE_POL_STRING("\rSLEEP MODE");

	//List of modules to disable:
	STM32_GT911_DISABLE_TOUCH();

	HAL_Delay(2000);

	HAL_SuspendTick();

	//Enter to SLEEP mode:
	HAL_PWR_EnterSLEEPMode(PWR_MAINREGULATOR_ON,PWR_SLEEPENTRY_WFI);

	HAL_ResumeTick();
	STM32_UART_CONTROL_WRITE_POL_STRING("\rWAKE-UP");
	//List of modules to enable:
	STM32_GT911_ENABLE_TOUCH();
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_LOW_POWER_STANDBY_MODE(void)
{
	/*
	 * CLOCKS 	- off
	 * CPU 		- off
	 * GPIO 	- off
	 * MODULES 	- off (only RTC continue)
	 *
	 * Wake-up options:
	 * WAKEUP pin, RTC alarm.
	 *
	 * Wake-up position:
	 * As on reset.
	 */

	STM32_UART_CONTROL_WRITE_POL_STRING("\rSTANDBY MODE");
	HAL_Delay(2000);

	//Wake-up pin1 (PA0):
	HAL_PWR_DisableWakeUpPin(PWR_WAKEUP_PIN1);
	HAL_PWREx_ClearWakeupFlag(PWR_WAKEUP_FLAG1);
	HAL_PWR_EnableWakeUpPin(PWR_WAKEUP_PIN1_HIGH);

	//Enter to STANDBY mode:
	HAL_PWR_EnterSTANDBYMode();

	HAL_PWR_DisableWakeUpPin(PWR_WAKEUP_PIN1);
}

