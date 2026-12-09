//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                            		STM32   -   microSD VARIABLES                                         	//
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//SD_HandleTypeDef hsd1;

//Main flag:
#define microSD_NO_SD           		0					//microSD not connected
#define microSD_NO_ERROR				1					//microSD connected, no error
#define microSD_ERROR           		2					//microSD connected, there is an error
unsigned char microSD_flag      		=microSD_NO_SD;

#define microSD_NOT_INITIALIZE  		0
#define microSD_INITIALIZE				1
unsigned char microSD_initialize_flag	=microSD_NOT_INITIALIZE;

//CID data, copied from: "stm32f7xx_hal_sd.h"
typedef struct
{
	unsigned char	ManufacturerID;			/*!< Manufacturer ID       */
	unsigned int 	OEM_AppliID;     		/*!< OEM/Application ID    */
	unsigned long	ProdName1;       		/*!< Product Name part1    */
	unsigned char 	ProdName2;       		/*!< Product Name part2    */
	unsigned char 	ProdRev;         		/*!< Product Revision      */
	unsigned long 	ProdSN;          		/*!< Product Serial Number */
	unsigned char 	Reserved1;       		/*!< Reserved1             */
	unsigned int 	ManufactDate;    		/*!< Manufacturing Date    */
	unsigned char 	CID_CRC;         		/*!< CID CRC               */
	unsigned char 	Reserved2;       		/*!< Always 1              */
};

//CSD data, copied from: "stm32f7xx_hal_sd.h"
typedef struct
{
	unsigned char	CSDStruct;            	/*!< CSD structure                         */
	unsigned char  	SysSpecVersion;       	/*!< System specification version          */
	unsigned char  	Reserved1;            	/*!< Reserved                              */
	unsigned char  	TAAC;                 	/*!< Data read access time 1               */
	unsigned char  	NSAC;                 	/*!< Data read access time 2 in CLK cycles */
	unsigned char  	MaxBusClkFrec;        	/*!< Max. bus clock frequency              */
	unsigned int 	CardComdClasses;      	/*!< Card command classes                  */
	unsigned char  	RdBlockLen;           	/*!< Max. read data block length           */
	unsigned char   WrBlockMisalign;      	/*!< Write block misalignment              */
	unsigned char  	RdBlockMisalign;      	/*!< Read block misalignment               */
	unsigned char  	DSRImpl;              	/*!< DSR implemented                       */
	unsigned char  	Reserved2;            	/*!< Reserved                              */
	unsigned long 	DeviceSize;           	/*!< Device Size                           */
	unsigned char  	MaxRdCurrentVDDMin;		/*!< Max. read current @ VDD min           */
	unsigned char  	MaxRdCurrentVDDMax;   	/*!< Max. read current @ VDD max           */
	unsigned char  	MaxWrCurrentVDDMin;   	/*!< Max. write current @ VDD min          */
	unsigned char  	MaxWrCurrentVDDMax;   	/*!< Max. write current @ VDD max          */
	unsigned char  	DeviceSizeMul;        	/*!< Device size multiplier                */
	unsigned char  	EraseGrSize;          	/*!< Erase group size                      */
	unsigned char  	EraseGrMul;           	/*!< Erase group size multiplier           */
	unsigned char  	WrProtectGrSize;      	/*!< Write protect group size              */
	unsigned char  	WrProtectGrEnable;    	/*!< Write protect group enable            */
	unsigned char  	ManDeflECC;           	/*!< Manufacturer default ECC              */
	unsigned char  	WrSpeedFact;          	/*!< Write speed factor                    */
	unsigned char  	MaxWrBlockLen;        	/*!< Max. write data block length          */
  	unsigned char  	WriteBlockPaPartial;  	/*!< Partial blocks for write allowed      */
  	unsigned char  	Reserved3;            	/*!< Reserved                              */
  	unsigned char  	ContentProtectAppli;  	/*!< Content protection application        */
  	unsigned char  	FileFormatGrouop;     	/*!< File format group                     */
  	unsigned char  	CopyFlag;             	/*!< Copy flag (OTP)                       */
  	unsigned char  	PermWrProtect;        	/*!< Permanent write protection            */
  	unsigned char  	TempWrProtect;        	/*!< Temporary write protection            */
  	unsigned char  	FileFormat;           	/*!< File format                           */
  	unsigned char  	ECC;                  	/*!< ECC code                              */
  	unsigned char  	CSD_CRC;              	/*!< CSD CRC                               */
  	unsigned char  	Reserved4;            	/*!< Always 1                              */
};

//General use:
unsigned long long microSD_number_of_sectors_on_card=0;     //Sectors
unsigned long long microSD_capacity=0;                      //Bytes
unsigned long long microSD_capacity_used=0;                 //Bytes
unsigned long long microSD_capacity_free=0;                 //Bytes
////////////////////
unsigned long microSD_FAT32_file_INDEX=0;                   //Index for files
unsigned long number_of_files;								//Temporary variable to keep number of files for browsers

DIR dir;
static FILINFO fno;

unsigned char MaiN_BuFFeR[513];
unsigned char SeCoNdArY_BuFFeR[513];

unsigned char fatfs_flag=0;

signed long long new_file_size;							//Use with VS1003B

#define microSD_scan_MAIN_folder						1
#define microSD_scan_BACKUP_folder						2
#define microSD_scan_DELETED_FILES_folder				3
#define microSD_scan_SYSTEM_folder						4

unsigned long microSD_total_files_MAIN_folder=0;
unsigned long microSD_total_files_BACKUP_folder=0;
unsigned long microSD_total_files_DELETED_FILES_folder=0;
unsigned long microSD_total_files_SYSTEM_folder=0;

unsigned long microSD_FAT32_Sectors_per_Cluster=0;			//Sectors

#define microSD_update_free_used_space_action_increase	1
#define microSD_update_free_used_space_action_decrease	2

#define microSD_write_to_file_new						1
#define microSD_write_to_file_continue					2

unsigned char microSD_led_busy=0;
unsigned char microSD_led_busy_counter=0;
