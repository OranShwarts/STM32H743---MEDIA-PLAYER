/**
  ******************************************************************************
  * @file    n25q128a.h
  * @author  MCD Application Team
  * @version V1.0.0
  * @date    29-May-2015
  * @brief   This file contains all the description of the N25Q128A QSPI memory.
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; COPYRIGHT(c) 2015 STMicroelectronics</center></h2>
  *
  * Redistribution and use in source and binary forms, with or without modification,
  * are permitted provided that the following conditions are met:
  *   1. Redistributions of source code must retain the above copyright notice,
  *      this list of conditions and the following disclaimer.
  *   2. Redistributions in binary form must reproduce the above copyright notice,
  *      this list of conditions and the following disclaimer in the documentation
  *      and/or other materials provided with the distribution.
  *   3. Neither the name of STMicroelectronics nor the names of its contributors
  *      may be used to endorse or promote products derived from this software
  *      without specific prior written permission.
  *
  * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
  * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
  * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
  * DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE
  * FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
  * DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
  * SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER
  * CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY,
  * OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
  * OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
  *
  ******************************************************************************
  */ 

/* Define to prevent recursive inclusion -------------------------------------*/
//#ifndef __W25Q_H
//#define __W25Q_H

#ifdef __cplusplus
 extern "C" {
#endif 

/* Includes ------------------------------------------------------------------*/
#include "stm32H7xx_hal.h"
#include "quadspi.h"
/** @addtogroup BSP
  * @{
  */ 

/** @addtogroup Components
  * @{
  */ 
  
/** @addtogroup W25Q
  * @{
  */

/** @defgroup W25Q_Exported_Types
  * @{
  */
   
/**
  * @}
  */ 

/** @defgroup W25Q_Exported_Constants
  * @{
  */
   
/** 
  * @brief  W25Q Configuration
  */
//////////////////////////////////////////////////////////////////////////////////////////
#define EXTERNAL_FLASH_MEMORY_SELECTION		MEMORY_W25Q512JV_64Mbyte
#define EXTERNAL_FLASH_ADDRESS_BITS			QSPI_ADDRESS_32_BITS
#define EXTERNAL_SIZE						W25Q512_SIZE
//////////////////////////////////////////////////////////////////////////////////////////
#define W25Q_FLASH_SIZE                  	0x4000000 /* 512 MBits => 64MBytes */
#define W25Q_SECTOR_SIZE                 	0x10000   /* 512 sectors of 64KBytes */
#define W25Q_SUBSECTOR_SIZE              	0x1000    /* 8192 subsectors of 4kBytes */
#define W25Q_PAGE_SIZE                   	0x100     /* 131072 pages of 256 bytes */

#define W25Q_DUMMY_CYCLES_READ           	4
#define W25Q_DUMMY_CYCLES_READ_QUAD      	8

#define W25Q_BULK_ERASE_MAX_TIME         	250000
#define W25Q_SECTOR_ERASE_MAX_TIME       	3000
#define W25Q_SUBSECTOR_ERASE_MAX_TIME    	800

/** 
  * @brief  W25Q Commands
  */  
/* Reset Operations */
#define RESET_ENABLE_CMD                     0x66
#define RESET_MEMORY_CMD                     0x99

#define ENTER_QPI_MODE_CMD                   0x38
#define EXIT_QPI_MODE_CMD                    0xFF

/* Identification Operations */
#define READ_ID_CMD                          0x90
#define DUAL_READ_ID_CMD                     0x92
#define QUAD_READ_ID_CMD                     0x94
#define READ_JEDEC_ID_CMD                    0x9F

/* Read Operations */
#define READ_CMD                             0x03
#define FAST_READ_CMD                        0x0B
#define DUAL_OUT_FAST_READ_CMD               0x3B
#define DUAL_INOUT_FAST_READ_CMD             0xBB
#define QUAD_OUT_FAST_READ_CMD               0x6B
#define QUAD_INOUT_FAST_READ_CMD             0xEB

/* Write Operations */
#define WRITE_ENABLE_CMD                     0x06
#define WRITE_DISABLE_CMD                    0x04

/* Register Operations */
#define READ_STATUS_REG1_CMD                  0x05
#define READ_STATUS_REG2_CMD                  0x35
#define READ_STATUS_REG3_CMD                  0x15

#define WRITE_STATUS_REG1_CMD                 0x01
#define WRITE_STATUS_REG2_CMD                 0x31
#define WRITE_STATUS_REG3_CMD                 0x11

/* Program Operations */
#define PAGE_PROG_CMD                        0x02
#define QUAD_INPUT_PAGE_PROG_CMD             0x32
#define INPUT_PAGE_PROG_4_ADDRESS_CMD		 0x34

/* Erase Operations */
#define SECTOR_ERASE_CMD                     0x20
#define CHIP_ERASE_CMD                       0xC7

#define PROG_ERASE_RESUME_CMD                0x7A
#define PROG_ERASE_SUSPEND_CMD               0x75

/* 4 bytes address mode */
#define ENTER_4_BYTE_ADDRESS_MODE            0xB7

/* Flag Status Register */
#define W25Q_FSR_BUSY                    	((uint8_t)0x01)    /*!< busy */
#define W25Q_FSR_WREN                    	((uint8_t)0x02)    /*!< write enable */
#define W25Q_FSR_QE                      	((uint8_t)0x02)    /*!< quad enable */
#define W25Q_FSR_ADP                     	((uint8_t)0x02)    /*!< 4 byte address enable */
/**
  * @}
  */
  
/** @defgroup W25Q_Exported_Functions
  * @{
  */ 
/**
  * @}
  */ 
      
/**
  * @}
  */ 

/**
  * @}
  */ 

/**
  * @}
  */

 /* Includes ------------------------------------------------------------------*/

 /** @addtogroup STM32746G_DISCOVERY_QSPI
   * @{
   */


 /* Exported constants --------------------------------------------------------*/
 /** @defgroup STM32746G_DISCOVERY_QSPI_Exported_Constants STM32746G_DISCOVERY_QSPI Exported Constants
   * @{
   */
 /* QSPI Error codes */
 #define QSPI_OK            ((uint8_t)0x00)
 #define QSPI_ERROR         ((uint8_t)0x01)
 #define QSPI_BUSY          ((uint8_t)0x02)
 #define QSPI_NOT_SUPPORTED ((uint8_t)0x04)
 #define QSPI_SUSPENDED     ((uint8_t)0x08)


 /* W25Q Micron memory */
 /* Size of the flash */
 #define QSPI_FLASH_SIZE            25     /* Address bus width to access whole memory space */
 #define QSPI_PAGE_SIZE             256

 /**
   * @}
   */

 /* Exported types ------------------------------------------------------------*/
 /** @defgroup STM32746G_DISCOVERY_QSPI_Exported_Types STM32746G_DISCOVERY_QSPI Exported Types
   * @{
   */
 /* QSPI Info */
 typedef struct {
   uint32_t FlashSize;          /*!< Size of the flash */
   uint32_t EraseSectorSize;    /*!< Size of sectors for the erase operation */
   uint32_t EraseSectorsNumber; /*!< Number of sectors for the erase operation */
   uint32_t ProgPageSize;       /*!< Size of pages for the program operation */
   uint32_t ProgPagesNumber;    /*!< Number of pages for the program operation */
 } QSPI_Info;

 /**
   * @}
   */


 /* Exported functions --------------------------------------------------------*/
 /** @addtogroup STM32746G_DISCOVERY_QSPI_Exported_Functions
   * @{
   */
 uint8_t BSP_QSPI_Init       (void);
 uint8_t BSP_QSPI_Read       (uint8_t* pData, uint32_t ReadAddr, uint32_t Size);
 uint8_t BSP_QSPI_Write      (uint8_t* pData, uint32_t WriteAddr, uint32_t Size);
 uint8_t BSP_QSPI_Erase_Block(uint32_t BlockAddress);
 uint8_t BSP_QSPI_Erase_Chip (void);
 uint8_t BSP_QSPI_GetStatus  (void);
 uint8_t BSP_QSPI_GetInfo    (QSPI_Info* pInfo);
 uint8_t BSP_QSPI_MemoryMappedMode(void);

 //QSPI_HandleTypeDef QSPIHandle;
 #define QSPIHandle hqspi
 /**
   * @}
   */



 /* Private functions ---------------------------------------------------------*/

 /** @defgroup STM32746G_DISCOVERY_QSPI_Private_Functions STM32746G_DISCOVERY QSPI Private Functions
   * @{
   */
 static uint8_t QSPI_ResetMemory          (void);
 static uint8_t QSPI_WriteEnable          (void);
 static uint8_t QSPI_4_byte_address_mode  (void);
 static uint8_t QSPI_AutoPollingMemReady1  (uint32_t Timeout);

 /**
   * @}
   */

 /** @defgroup STM32746G_DISCOVERY_QSPI_Exported_Functions STM32746G_DISCOVERY QSPI Exported Functions
   * @{
   */

 /**
   * @brief  Initializes the QSPI interface.
   * @retval QSPI memory status
   */
 uint8_t BSP_QSPI_Init(void)
 {
	 unsigned char reg;

 	QSPI_CommandTypeDef s_command;
 	uint8_t value = W25Q_FSR_QE;

   /* QSPI memory reset */
   if (QSPI_ResetMemory() != QSPI_OK)
   {
     return QSPI_NOT_SUPPORTED;
   }

 	/* Enable write operations */
 	if (QSPI_WriteEnable() != QSPI_OK)
 	{
 		return QSPI_ERROR;
 	}

 	/* Set status register for Quad Enable,the Quad IO2 and IO3 pins are enable */
 	s_command.InstructionMode   = QSPI_INSTRUCTION_1_LINE;
   s_command.Instruction       = WRITE_STATUS_REG2_CMD;
   s_command.AddressMode       = QSPI_ADDRESS_NONE;
   s_command.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
   s_command.DataMode          = QSPI_DATA_1_LINE;
   s_command.DummyCycles       = 0;
   s_command.NbData            = 1;
   s_command.DdrMode           = QSPI_DDR_MODE_DISABLE;
   s_command.DdrHoldHalfCycle  = QSPI_DDR_HHC_ANALOG_DELAY;
   s_command.SIOOMode          = QSPI_SIOO_INST_EVERY_CMD;
 	/* Configure the command */
   if (HAL_QSPI_Command(&hqspi, &s_command, HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
   {
     return QSPI_ERROR;
   }
 	/* Transmit the data */
 	if (HAL_QSPI_Transmit(&hqspi, &value, HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
   {
     return QSPI_ERROR;
   }

   /* automatic polling mode to wait for memory ready */
   if (QSPI_AutoPollingMemReady1(W25Q_SUBSECTOR_ERASE_MAX_TIME) != QSPI_OK)
   {
     return QSPI_ERROR;
   }

   return QSPI_OK;
 }

 /**
   * @brief  Reads an amount of data from the QSPI memory.
   * @param  pData: Pointer to data to be read
   * @param  ReadAddr: Read start address
   * @param  Size: Size of data to read
   * @retval QSPI memory status
   */
 uint8_t BSP_QSPI_Read(uint8_t* pData, uint32_t ReadAddr, uint32_t Size)
 {
 	QSPI_CommandTypeDef s_command;

 	/* Initialize the read command */
   s_command.InstructionMode   = QSPI_INSTRUCTION_1_LINE;
   s_command.Instruction       = READ_CMD;
   s_command.AddressMode       = QSPI_ADDRESS_1_LINE;
   s_command.AddressSize       = QSPI_ADDRESS_24_BITS;
   s_command.Address           = ReadAddr;
   s_command.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
   s_command.DataMode          = QSPI_DATA_1_LINE;
   s_command.DummyCycles       = 0;
   s_command.NbData            = Size;
   s_command.DdrMode           = QSPI_DDR_MODE_DISABLE;
   s_command.DdrHoldHalfCycle  = QSPI_DDR_HHC_ANALOG_DELAY;
   s_command.SIOOMode          = QSPI_SIOO_INST_EVERY_CMD;

   /* Configure the command */
   if (HAL_QSPI_Command(&QSPIHandle, &s_command, HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
   {
     return QSPI_ERROR;
   }

   /* Reception of the data */
   if (HAL_QSPI_Receive(&QSPIHandle, pData, HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
   {
     return QSPI_ERROR;
   }

   return QSPI_OK;
 }

 /**
   * @brief  Writes an amount of data to the QSPI memory.
   * @param  pData: Pointer to data to be written
   * @param  WriteAddr: Write start address
   * @param  Size: Size of data to write
   * @retval QSPI memory status
   */
 uint8_t BSP_QSPI_Write(uint8_t* pData, uint32_t WriteAddr, uint32_t Size)
 {
   QSPI_CommandTypeDef s_command;
   uint32_t end_addr, current_size, current_addr;

   /* Calculation of the size between the write address and the end of the page */
   current_addr = 0;

   while (current_addr <= WriteAddr)
   {
     current_addr += W25Q_PAGE_SIZE;
   }
   current_size = current_addr - WriteAddr;

   /* Check if the size of the data is less than the remaining place in the page */
   if (current_size > Size)
   {
     current_size = Size;
   }

   /* Initialize the adress variables */
   current_addr = WriteAddr;
   end_addr = WriteAddr + Size;

   /* Initialize the program command */
   s_command.InstructionMode   = QSPI_INSTRUCTION_1_LINE;
   s_command.Instruction       = INPUT_PAGE_PROG_4_ADDRESS_CMD;
   s_command.AddressMode       = QSPI_ADDRESS_1_LINE;
   s_command.AddressSize       = QSPI_ADDRESS_32_BITS;
   s_command.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
   s_command.DataMode          = QSPI_DATA_4_LINES;
   s_command.DummyCycles       = 0;
   s_command.DdrMode           = QSPI_DDR_MODE_DISABLE;
   s_command.DdrHoldHalfCycle  = QSPI_DDR_HHC_ANALOG_DELAY;
   s_command.SIOOMode          = QSPI_SIOO_INST_EVERY_CMD;

   /* Perform the write page by page */
   do
   {
     s_command.Address = current_addr;
     s_command.NbData  = current_size;

     /* Enable write operations */
     if (QSPI_WriteEnable() != QSPI_OK)
     {
       return QSPI_ERROR;
     }

     /* Configure the command */
     if (HAL_QSPI_Command(&QSPIHandle, &s_command, HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
     {
       return QSPI_ERROR;
     }

     /* Transmission of the data */
     if (HAL_QSPI_Transmit(&QSPIHandle, pData, HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
     {
       return QSPI_ERROR;
     }

     /* Configure automatic polling mode to wait for end of program */
     if (QSPI_AutoPollingMemReady1(HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != QSPI_OK)
     {
       return QSPI_ERROR;
     }

     /* Update the address and size variables for next page programming */
     current_addr += current_size;
     pData += current_size;
     current_size = ((current_addr + W25Q_PAGE_SIZE) > end_addr) ? (end_addr - current_addr) : W25Q_PAGE_SIZE;
   } while (current_addr < end_addr);

   return QSPI_OK;
 }

 /**
   * @brief  Erases the specified block of the QSPI memory.
   * @param  BlockAddress: Block address to erase
   * @retval QSPI memory status
   */
 uint8_t BSP_QSPI_Erase_Block(uint32_t BlockAddress)
 {
   QSPI_CommandTypeDef s_command;

   /* Initialize the erase command */
   s_command.InstructionMode   = QSPI_INSTRUCTION_1_LINE;
   s_command.Instruction       = SECTOR_ERASE_CMD;
   s_command.AddressMode       = QSPI_ADDRESS_1_LINE;
   s_command.AddressSize       = QSPI_ADDRESS_24_BITS;
   s_command.Address           = BlockAddress;
   s_command.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
   s_command.DataMode          = QSPI_DATA_NONE;
   s_command.DummyCycles       = 0;
   s_command.DdrMode           = QSPI_DDR_MODE_DISABLE;
   s_command.DdrHoldHalfCycle  = QSPI_DDR_HHC_ANALOG_DELAY;
   s_command.SIOOMode          = QSPI_SIOO_INST_EVERY_CMD;

   /* Enable write operations */
   if (QSPI_WriteEnable() != QSPI_OK)
   {
 		return QSPI_ERROR;
   }

   /* Send the command */
   if (HAL_QSPI_Command(&QSPIHandle, &s_command, HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
   {
 		return QSPI_ERROR;
   }

   /* Configure automatic polling mode to wait for end of erase */
   if (QSPI_AutoPollingMemReady1(W25Q_SUBSECTOR_ERASE_MAX_TIME) != QSPI_OK)
   {
     return QSPI_ERROR;
   }

   return QSPI_OK;
 }

 /**
   * @brief  Erases the entire QSPI memory.
   * @retval QSPI memory status
   */
 uint8_t BSP_QSPI_Erase_Chip(void)
 {
   QSPI_CommandTypeDef s_command;

   /* Initialize the erase command */
   s_command.InstructionMode   = QSPI_INSTRUCTION_1_LINE;
   s_command.Instruction       = CHIP_ERASE_CMD;
   s_command.AddressMode       = QSPI_ADDRESS_NONE;
   s_command.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
   s_command.DataMode          = QSPI_DATA_NONE;
   s_command.DummyCycles       = 0;
   s_command.DdrMode           = QSPI_DDR_MODE_DISABLE;
   s_command.DdrHoldHalfCycle  = QSPI_DDR_HHC_ANALOG_DELAY;
   s_command.SIOOMode          = QSPI_SIOO_INST_EVERY_CMD;

   /* Enable write operations */
   if (QSPI_WriteEnable() != QSPI_OK)
   {
     return QSPI_ERROR;
   }

   /* Send the command */
   if (HAL_QSPI_Command(&QSPIHandle, &s_command, HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
   {
     return QSPI_ERROR;
   }

   /* Configure automatic polling mode to wait for end of erase */
   if (QSPI_AutoPollingMemReady1(W25Q_BULK_ERASE_MAX_TIME) != QSPI_OK)
   {
     return QSPI_ERROR;
   }

   return QSPI_OK;
 }

 /**
   * @brief  Reads current status of the QSPI memory.
   * @retval QSPI memory status
   */
 uint8_t BSP_QSPI_GetStatus(void)
 {
   QSPI_CommandTypeDef s_command;
   uint8_t reg;

   /* Initialize the read flag status register command */
   s_command.InstructionMode   = QSPI_INSTRUCTION_1_LINE;
   s_command.Instruction       = READ_STATUS_REG1_CMD;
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

   /* Check the value of the register */
   if((reg & W25Q_FSR_BUSY) != 0)
   {
     return QSPI_BUSY;
   }
 	else
 	{
 		return QSPI_OK;
 	}
 }

 /**
   * @brief  Return the configuration of the QSPI memory.
   * @param  pInfo: pointer on the configuration structure
   * @retval QSPI memory status
   */
 uint8_t BSP_QSPI_GetInfo(QSPI_Info* pInfo)
 {
   /* Configure the structure with the memory configuration */
   pInfo->FlashSize          = W25Q_FLASH_SIZE;
   pInfo->EraseSectorSize    = W25Q_SUBSECTOR_SIZE;
   pInfo->EraseSectorsNumber = (W25Q_FLASH_SIZE/W25Q_SUBSECTOR_SIZE);
   pInfo->ProgPageSize       = W25Q_PAGE_SIZE;
   pInfo->ProgPagesNumber    = (W25Q_FLASH_SIZE/W25Q_PAGE_SIZE);

   return QSPI_OK;
 }

 /**
   * @brief  This function reset the QSPI memory.
   * @param  hqspi: QSPI handle
   * @retval None
   */
 static uint8_t QSPI_ResetMemory()
 {
   QSPI_CommandTypeDef s_command;

   /* Initialize the reset enable command */
   s_command.InstructionMode   = QSPI_INSTRUCTION_1_LINE;
   s_command.Instruction       = RESET_ENABLE_CMD;
   s_command.AddressMode       = QSPI_ADDRESS_NONE;
   s_command.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
   s_command.DataMode          = QSPI_DATA_NONE;
   s_command.DummyCycles       = 0;
   s_command.DdrMode           = QSPI_DDR_MODE_DISABLE;
   s_command.DdrHoldHalfCycle  = QSPI_DDR_HHC_ANALOG_DELAY;
   s_command.SIOOMode          = QSPI_SIOO_INST_EVERY_CMD;

   /* Send the command */
   if (HAL_QSPI_Command(&QSPIHandle, &s_command, HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
   {
     return QSPI_ERROR;
   }

   /* Send the reset memory command */
   s_command.Instruction = RESET_MEMORY_CMD;
   if (HAL_QSPI_Command(&QSPIHandle, &s_command, HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
   {
     return QSPI_ERROR;
   }

   /* Configure automatic polling mode to wait the memory is ready */
   if (QSPI_AutoPollingMemReady1(HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != QSPI_OK)
   {
     return QSPI_ERROR;
   }

   return QSPI_OK;
 }


 /**
   * @brief  This function send a Write Enable and wait it is effective.
   * @param  hqspi: QSPI handle
   * @retval None
   */
 static uint8_t QSPI_WriteEnable()
 {
   QSPI_CommandTypeDef     s_command;
   QSPI_AutoPollingTypeDef s_config;

   /* Enable write operations */
   s_command.InstructionMode   = QSPI_INSTRUCTION_1_LINE;
   s_command.Instruction       = WRITE_ENABLE_CMD;
   s_command.AddressMode       = QSPI_ADDRESS_NONE;
   s_command.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
   s_command.DataMode          = QSPI_DATA_NONE;
   s_command.DummyCycles       = 0;
   s_command.DdrMode           = QSPI_DDR_MODE_DISABLE;
   s_command.DdrHoldHalfCycle  = QSPI_DDR_HHC_ANALOG_DELAY;
   s_command.SIOOMode          = QSPI_SIOO_INST_EVERY_CMD;

   if (HAL_QSPI_Command(&QSPIHandle, &s_command, HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
   {
     return QSPI_ERROR;
   }

   /* Configure automatic polling mode to wait for write enabling */
   s_config.Match           = W25Q_FSR_WREN;
   s_config.Mask            = W25Q_FSR_WREN;
   s_config.MatchMode       = QSPI_MATCH_MODE_AND;
   s_config.StatusBytesSize = 1;
   s_config.Interval        = 0x10;
   s_config.AutomaticStop   = QSPI_AUTOMATIC_STOP_ENABLE;

   s_command.Instruction    = READ_STATUS_REG1_CMD;
   s_command.DataMode       = QSPI_DATA_1_LINE;
 	s_command.NbData         = 1;

   if (HAL_QSPI_AutoPolling(&QSPIHandle, &s_command, &s_config, HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
   {
     return QSPI_ERROR;
   }

   return QSPI_OK;
 }

 static uint8_t QSPI_4_byte_address_mode()
 {
   QSPI_CommandTypeDef     s_command;
   QSPI_AutoPollingTypeDef s_config;

   QSPI_WriteEnable();

   /* Enable write operations */
   s_command.InstructionMode   = QSPI_INSTRUCTION_1_LINE;
   s_command.Instruction       = ENTER_4_BYTE_ADDRESS_MODE;
   s_command.AddressMode       = QSPI_ADDRESS_NONE;
   s_command.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
   s_command.DataMode          = QSPI_DATA_NONE;
   s_command.DummyCycles       = 0;
   s_command.DdrMode           = QSPI_DDR_MODE_DISABLE;
   s_command.DdrHoldHalfCycle  = QSPI_DDR_HHC_ANALOG_DELAY;
   s_command.SIOOMode          = QSPI_SIOO_INST_EVERY_CMD;

   if (HAL_QSPI_Command(&QSPIHandle, &s_command, HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
   {
     return QSPI_ERROR;
   }

   HAL_Delay(10000);	//Do we need the big delay?

   return QSPI_OK;
 }

 /**
   * @brief  This function read the SR of the memory and wait the EOP.
   * @param  hqspi: QSPI handle
   * @param  Timeout
   * @retval None
   */
 static uint8_t QSPI_AutoPollingMemReady1(uint32_t Timeout)
 {
   QSPI_CommandTypeDef     s_command;
   QSPI_AutoPollingTypeDef s_config;

   /* Configure automatic polling mode to wait for memory ready */
   s_command.InstructionMode   = QSPI_INSTRUCTION_1_LINE;
   s_command.Instruction       = READ_STATUS_REG1_CMD;
   s_command.AddressMode       = QSPI_ADDRESS_NONE;
   s_command.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
   s_command.DataMode          = QSPI_DATA_1_LINE;
   s_command.DummyCycles       = 0;
   s_command.DdrMode           = QSPI_DDR_MODE_DISABLE;
   s_command.DdrHoldHalfCycle  = QSPI_DDR_HHC_ANALOG_DELAY;
   s_command.SIOOMode          = QSPI_SIOO_INST_EVERY_CMD;

   s_config.Match           = 0x00;
   s_config.Mask            = W25Q_FSR_BUSY;
   s_config.MatchMode       = QSPI_MATCH_MODE_AND;
   s_config.StatusBytesSize = 1;
   s_config.Interval        = 0x10;
   s_config.AutomaticStop   = QSPI_AUTOMATIC_STOP_ENABLE;

   if (HAL_QSPI_AutoPolling(&QSPIHandle, &s_command, &s_config, Timeout) != HAL_OK)
   {
     return QSPI_ERROR;
   }

   return QSPI_OK;
 }
  
#ifdef __cplusplus
}
#endif

//#endif /* __N25Q128A_H */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
