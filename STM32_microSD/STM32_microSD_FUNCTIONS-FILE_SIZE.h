//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                            	STM32   -   microSD FUNCTIONS-FILE_SIZE                                    	//
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
signed long long STM32_microSD_FATFS_CONVERT_FILE_SIZE_TO_CLUSTERS(signed long long file_size);
void STM32_microSD_FATFS_UPDATE_FREE_USED_SPACE(unsigned char action,signed long long file_size);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
signed long long STM32_microSD_FATFS_CONVERT_FILE_SIZE_TO_CLUSTERS(signed long long file_size)
{
	unsigned long number_of_clusters;
	unsigned long long check;

	if(file_size!=-1)	//file_size=-1 mean that the file size in cluster hasn't changed
	{
		//Convert the original file size (real size) to size in FAT32 (size in clusters)
		number_of_clusters=file_size / (microSD_FAT32_Sectors_per_Cluster * 512);

		check=microSD_FAT32_Sectors_per_Cluster * 512;
		check=check * number_of_clusters;

		if(check<file_size)
		{
			number_of_clusters++;	//Add one more cluster
		}

		STM32_UART_CONTROL_WRITE_POL_STRING("\rnumber_of_clusters: ");
		STM32_UART_CONTROL_WRITE_NORMAL_NUMBER(number_of_clusters);

		//The size in FAT32
		file_size=microSD_FAT32_Sectors_per_Cluster * 512;
		file_size=file_size * number_of_clusters;
	}

	return file_size;
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_microSD_FATFS_UPDATE_FREE_USED_SPACE(unsigned char action,signed long long file_size)
{
	file_size=STM32_microSD_FATFS_CONVERT_FILE_SIZE_TO_CLUSTERS(file_size);

	if(file_size!=-1)	//file_size=-1 mean that the file size in cluster hasn't changed
	{
		switch(action)
		{
			case microSD_update_free_used_space_action_increase:	//For "COPY FILE", "WRITE FILE"
				microSD_capacity_free=microSD_capacity_free - file_size;
				break;
			case microSD_update_free_used_space_action_decrease:	//For "DELETE FILE"
				microSD_capacity_free=microSD_capacity_free + file_size;
				break;
		}

		microSD_capacity_used=microSD_capacity - microSD_capacity_free;
	}

	STM32_UART_CONTROL_WRITE_POL_STRING("\rmicroSD capacity free: ");
	STM32_UART_CONTROL_WRITE_NORMAL_NUMBER(microSD_capacity_free);
	STM32_UART_CONTROL_WRITE_POL_STRING("\rmicroSD_capacity_used: ");
	STM32_UART_CONTROL_WRITE_NORMAL_NUMBER(microSD_capacity_used);
}
