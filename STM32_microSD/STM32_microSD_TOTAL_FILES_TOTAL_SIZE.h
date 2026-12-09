//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                            STM32   -   microSD TOTAL FILES TOTAL SIZE                                  	//
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_microSD_FATFS_TOTAL_FILES_AND_TOTAL_SIZE(void);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_microSD_FATFS_TOTAL_FILES_AND_TOTAL_SIZE(void)
{
	unsigned char flag,percentage,count;
	unsigned long files_number,cluster_size;
	unsigned long long temp;

	if(microSD_CD_READ_PIN==0 && microSD_flag==microSD_NO_ERROR)
	{
		STM32_UART_CONTROL_WRITE_POL_STRING("\r**********************************\rmicroSD total files and total size\r**********************************");

		/*
		 * Count the files in "PC_MAIN", and count the total size of all files:
		 */
		files_number=0;
		microSD_capacity_used=0;
		cluster_size=SDFatFS.csize * 512;

		do
		{
			flag=STM32_microSD_FATFS_FIND_FILE_BY_INDEX(microSD_scan_MAIN_folder,(files_number + 1));
			if(flag==1)
			{
				files_number++;

				microSD_capacity_used=microSD_capacity_used + fno.fsize;
				temp=fno.fsize % cluster_size;
				if(temp>0)
				{
					microSD_capacity_used=microSD_capacity_used + cluster_size;
				}
			}
		}
		while(flag==1);
		microSD_total_files_MAIN_folder=files_number;

		/*
		 * Count the files in "PC_BACKUP", and count the total size of all files:
		 */
		files_number=0;
		do
		{
			flag=STM32_microSD_FATFS_FIND_FILE_BY_INDEX(microSD_scan_BACKUP_folder,(files_number + 1));
			if(flag==1)
			{
				files_number++;

				microSD_capacity_used=microSD_capacity_used + fno.fsize;
				temp=fno.fsize % cluster_size;
				if(temp>0)
				{
					microSD_capacity_used=microSD_capacity_used + cluster_size;
				}
			}
		}
		while(flag==1);
		microSD_total_files_BACKUP_folder=files_number;

		/*
		 * Count the files in "PC_DELETED_FILES", and count the total size of all files:
		 */
		files_number=0;
		do
		{
			flag=STM32_microSD_FATFS_FIND_FILE_BY_INDEX(microSD_scan_DELETED_FILES_folder,(files_number + 1));
			if(flag==1)
			{
				files_number++;

				microSD_capacity_used=microSD_capacity_used + fno.fsize;
				temp=fno.fsize % cluster_size;
				if(temp>0)
				{
					microSD_capacity_used=microSD_capacity_used + cluster_size;
				}
			}
		}
		while(flag==1);
		microSD_total_files_DELETED_FILES_folder=files_number;

		/*
		 * Count the files in "PC_SYSTEM", and count the total size of all files:
		 */
		files_number=0;
		do
		{
			flag=STM32_microSD_FATFS_FIND_FILE_BY_INDEX(microSD_scan_SYSTEM_folder,(files_number + 1));
			if(flag==1)
			{
				files_number++;

				microSD_capacity_used=microSD_capacity_used + fno.fsize;
				temp=fno.fsize % cluster_size;
				if(temp>0)
				{
					microSD_capacity_used=microSD_capacity_used + cluster_size;
				}
			}
		}
		while(flag==1);
		microSD_total_files_SYSTEM_folder=files_number;

		/* Print the data*/
		STM32_UART_CONTROL_WRITE_POL_STRING("\r'PC_MAIN':          ");
		STM32_UART_CONTROL_WRITE_NORMAL_NUMBER(microSD_total_files_MAIN_folder);
		STM32_UART_CONTROL_WRITE_POL_STRING("\r'PC_BACKUP':        ");
		STM32_UART_CONTROL_WRITE_NORMAL_NUMBER(microSD_total_files_BACKUP_folder);
		STM32_UART_CONTROL_WRITE_POL_STRING("\r'PC_DELETED_FILES': ");
		STM32_UART_CONTROL_WRITE_NORMAL_NUMBER(microSD_total_files_DELETED_FILES_folder);
		STM32_UART_CONTROL_WRITE_POL_STRING("\r'PC_SYSTEM': 	    ");
		STM32_UART_CONTROL_WRITE_NORMAL_NUMBER(microSD_total_files_SYSTEM_folder);
		STM32_UART_CONTROL_WRITE_POL_STRING("\r**********************************");

		microSD_FAT32_Sectors_per_Cluster=SDFatFS.csize;
		STM32_UART_CONTROL_WRITE_POL_STRING("\rSectors_per_Cluster: ");
		STM32_UART_CONTROL_WRITE_NORMAL_NUMBER(microSD_FAT32_Sectors_per_Cluster);

		STM32_UART_CONTROL_WRITE_POL_STRING("\rmicroSD capacity used: ");
		STM32_UART_CONTROL_WRITE_NORMAL_NUMBER(microSD_capacity_used);
		STM32_UART_CONTROL_WRITE_POL_STRING(" bytes   percentage: ");
		/*
		 * Take the microSD capacity and divide by 100, in order to get the value for 1%.
		 * Than, divide the free capacity or the used capacity by the value of 1%.
		 */
		temp=microSD_capacity / 100;

		percentage=microSD_capacity_used / temp;
		STM32_UART_CONTROL_WRITE_NORMAL_NUMBER(percentage);
		STM32_UART_CONTROL_WRITE_POL_STRING(" %");

		microSD_capacity_free=microSD_capacity - microSD_capacity_used;
		STM32_UART_CONTROL_WRITE_POL_STRING("\rmicroSD capacity free: ");
		STM32_UART_CONTROL_WRITE_NORMAL_NUMBER(microSD_capacity_free);
		STM32_UART_CONTROL_WRITE_POL_STRING(" bytes   percentage: ");
		count=0;
		for(;percentage<100;percentage++)
		{
			count++;
		}
		STM32_UART_CONTROL_WRITE_NORMAL_NUMBER(count);
		STM32_UART_CONTROL_WRITE_POL_STRING(" %");

		STM32_microSD_FATFS_UNINITIAL();
		HAL_Delay(1);
		STM32_microSD_FATFS_INITIAL();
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
			STM32_UART_CONTROL_WRITE_POL_STRING("\rTOTAL FILES AND TOTAL SIZE error!!!");
		}
	}
}

