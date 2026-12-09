//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                            		STM32   -   microSD WRITE FILE                                         	//
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_microSD_FATFS_WRITE_TO_FILE(unsigned char folder,unsigned char mode);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_microSD_FATFS_WRITE_TO_FILE(unsigned char folder,unsigned char mode)
{
	unsigned char exit_flag,file_kind=0,flag=0,comparing_flag;
	unsigned int buffer_place,keep_buffer_place,count,limit,file_size_befor_action;
	signed long long file_size;

	if(microSD_CD_READ_PIN==0 && microSD_initialize_flag==microSD_INITIALIZE)
	{
		if(microSD_capacity_free>0)	//Check for free space for the file
		{
			//Reset the buffers
			STM32_microSD_CLEAR_BUFFER_MaiN_BuFFeR();
			STM32_microSD_CLEAR_BUFFER_SeCoNdArY_BuFFeR();

			//Insert the folder's path (name) with '/' to the buffer
			MaiN_BuFFeR[0]='P';
			MaiN_BuFFeR[1]='C';
			MaiN_BuFFeR[2]='_';

			switch(folder)
			{
				case microSD_scan_MAIN_folder:
					MaiN_BuFFeR[3]='M';MaiN_BuFFeR[4]='A';MaiN_BuFFeR[5]='I';MaiN_BuFFeR[6]='N';MaiN_BuFFeR[7]='/';
					buffer_place=8;
					break;
				case microSD_scan_BACKUP_folder:
					MaiN_BuFFeR[3]='B';MaiN_BuFFeR[4]='A';MaiN_BuFFeR[5]='C';MaiN_BuFFeR[6]='K';MaiN_BuFFeR[7]='U';MaiN_BuFFeR[8]='P';MaiN_BuFFeR[9]='/';
					buffer_place=10;
					break;
				case microSD_scan_DELETED_FILES_folder:
					MaiN_BuFFeR[3]='D';MaiN_BuFFeR[4]='E';MaiN_BuFFeR[5]='L';MaiN_BuFFeR[6]='E';MaiN_BuFFeR[7]='T';MaiN_BuFFeR[8]='E';MaiN_BuFFeR[9]='D';
					MaiN_BuFFeR[10]='_';MaiN_BuFFeR[11]='F';MaiN_BuFFeR[12]='I';MaiN_BuFFeR[13]='L';MaiN_BuFFeR[14]='E';MaiN_BuFFeR[15]='S';MaiN_BuFFeR[16]='/';
					buffer_place=17;
					break;
			}

			keep_buffer_place=buffer_place;
			exit_flag=0;

			if(mode==microSD_write_to_file_new)	//For new file
			{
				//Set the file's kind
				STM32_UART_CONTROL_WRITE_POL_STRING("\rChoose the new file kind:");
				STM32_UART_CONTROL_WRITE_POL_STRING("\r1 - NOTE (txt)\r2 - PICTURE (bmp)\r3 - AUDIO (wav)");
				do
				{
					STM32_UART_CONTROL_READ_POL(1);
				}
				while(uart_buffer[0]!='1' && uart_buffer[0]!='2' && uart_buffer[0]!='3');
				file_kind=uart_buffer[0];

				do
				{
					buffer_place=keep_buffer_place;

					//Set the new file's name
					STM32_UART_CONTROL_WRITE_POL_STRING("\rmicroSD set new file name: ");

					flag=STM32_microSD_GET_CHARACTERS(255);
					if(flag!=1 && flag!=3)
					{
						//Add the file's name to the buffer
						limit=strlen(SeCoNdArY_BuFFeR);
						for(count=0;count<limit;count++)
						{
							MaiN_BuFFeR[buffer_place]=SeCoNdArY_BuFFeR[count];

							buffer_place++;
						}

						//Add the file's kind
						MaiN_BuFFeR[buffer_place]='.';
						buffer_place++;

						switch(file_kind)
						{
							case '1':	MaiN_BuFFeR[buffer_place]='t';	buffer_place++;
										MaiN_BuFFeR[buffer_place]='x';	buffer_place++;
										MaiN_BuFFeR[buffer_place]='t';	buffer_place++;
										break;
							case '2':	MaiN_BuFFeR[buffer_place]='b';	buffer_place++;
										MaiN_BuFFeR[buffer_place]='m';	buffer_place++;
										MaiN_BuFFeR[buffer_place]='p';	buffer_place++;
										break;
							case '3':	MaiN_BuFFeR[buffer_place]='w';	buffer_place++;
										MaiN_BuFFeR[buffer_place]='a';	buffer_place++;
										MaiN_BuFFeR[buffer_place]='v';	buffer_place++;
										break;
						}

						//Sign the end of string
						MaiN_BuFFeR[buffer_place]=0;

						//////////////////
						limit=strlen(MaiN_BuFFeR);
						STM32_UART_CONTROL_WRITE_POL_STRING("\rfile's name (new):");
						STM32_UART_CONTROL_WRITE_POL_WITH_SIZE(MaiN_BuFFeR,limit);
						//////////////////

						//Check if any file with this name exist
						retSD=f_stat(MaiN_BuFFeR,&fno);
						if(retSD==FR_OK)
						{
							STM32_UART_CONTROL_WRITE_POL_STRING("\rmicroSD create file - already exist with this name");
						}
					}
					else
					{
						exit_flag=1;	//Stop due to exit or error
					}
				}
				while(retSD==FR_OK && exit_flag==0);	//Do until the new file name is ok
			}
			else
			{
				//Add the file's name to the buffer
				limit=strlen(fno.fname);
				for(count=0;count<limit;count++)
				{
					MaiN_BuFFeR[buffer_place]=fno.fname[count];

					buffer_place++;
				}

				//Sign the end of string
				MaiN_BuFFeR[buffer_place]=0;

				//////////////////
				limit=strlen(MaiN_BuFFeR);
				STM32_UART_CONTROL_WRITE_POL_STRING("\rfile's name (continue):");
				STM32_UART_CONTROL_WRITE_POL_WITH_SIZE(MaiN_BuFFeR,limit);
				//////////////////

				//Check the kind of the file
				buffer_place=0;
				for(count=limit;MaiN_BuFFeR[count]!='.' && count>0;count--){}

				count++;

				for(;count<limit;count++)
				{
					SeCoNdArY_BuFFeR[buffer_place]=MaiN_BuFFeR[count];

					buffer_place++;
				}

				//Sign the end of string
				SeCoNdArY_BuFFeR[buffer_place]=0;

				//////////////////
				limit=strlen(SeCoNdArY_BuFFeR);
				STM32_UART_CONTROL_WRITE_POL_STRING("\rFile's kind:");
				STM32_UART_CONTROL_WRITE_POL_WITH_SIZE(SeCoNdArY_BuFFeR,limit);
				//////////////////

				if((SeCoNdArY_BuFFeR[0]=='T' || SeCoNdArY_BuFFeR[0]=='t') && (SeCoNdArY_BuFFeR[1]=='X' || SeCoNdArY_BuFFeR[1]=='x') && (SeCoNdArY_BuFFeR[2]=='T' || SeCoNdArY_BuFFeR[2]=='t'))
				{
					STM32_UART_CONTROL_WRITE_POL_STRING(" - text file");
					file_kind='1';
				}
				else
				{
					if((SeCoNdArY_BuFFeR[0]=='B' || SeCoNdArY_BuFFeR[0]=='b') && (SeCoNdArY_BuFFeR[1]=='M' || SeCoNdArY_BuFFeR[1]=='m') && (SeCoNdArY_BuFFeR[2]=='P' || SeCoNdArY_BuFFeR[2]=='p'))
					{
						STM32_UART_CONTROL_WRITE_POL_STRING(" - picture file");
						file_kind='2';
					}
					else
					{
						if(((SeCoNdArY_BuFFeR[0]=='W' || SeCoNdArY_BuFFeR[0]=='w') && (SeCoNdArY_BuFFeR[1]=='A' || SeCoNdArY_BuFFeR[1]=='a') && (SeCoNdArY_BuFFeR[2]=='V' || SeCoNdArY_BuFFeR[2]=='v')) ||
						   ((SeCoNdArY_BuFFeR[0]=='M' || SeCoNdArY_BuFFeR[0]=='m') && (SeCoNdArY_BuFFeR[1]=='P' || SeCoNdArY_BuFFeR[1]=='p') && (SeCoNdArY_BuFFeR[2]=='3')))
						{
							STM32_UART_CONTROL_WRITE_POL_STRING(" - audio file");
							file_kind='3';
						}
						else
						{
							STM32_UART_CONTROL_WRITE_POL_STRING("\rmicroSD unknown kind of file");
						}
					}
				}
			}

			if(flag!=1 && flag!=3)
			{
				if(mode==microSD_write_to_file_new)	//For new file
				{
					retSD=f_open(&SDFile,MaiN_BuFFeR,FA_WRITE | FA_CREATE_ALWAYS);	//Create the new file + write

					file_size_befor_action=0;
				}
				else
				{
					retSD=f_open(&SDFile,MaiN_BuFFeR,FA_READ | FA_WRITE);	//Read + write

					file_size_befor_action=fno.fsize;
				}

				if(retSD==FR_OK)
				{
					//Make the action - write to the file
					switch(file_kind)
					{
						case '1':	//TXT
							if(mode==microSD_write_to_file_new)	//For new file
							{
								STM32_UART_CONTROL_WRITE_POL_STRING("\rCreated the new TXT file...");
							}

							file_size=STM32_microSD_FATFS_NOTPAD(MaiN_BuFFeR,file_size_befor_action);

							//'0'- no change, '1'- increase size
							if(file_size_befor_action==0 && file_size>0)
							{
								comparing_flag=1;	//Add the cluster
							}
							else
							{
								comparing_flag=0;	//No change
							}
							break;
						case '2':	//BMP
							//ILI9341_SPI_SAVE_SCREEN_STATUS();
							file_size=153670;	//File size=320*240*2=153600 + BMP header (70 bytes)=153670
							comparing_flag=1;
							break;
						case '3':	//AUDIO
							//VS1003B_RECORDING();
							file_size=new_file_size;
							comparing_flag=1;
							break;
					}

					/* Close open files */
					f_close(&SDFile);

					HAL_Delay(1);

					if(mode==microSD_write_to_file_new)	//For new file
					{
						switch(folder)
						{
							case microSD_scan_MAIN_folder:			microSD_total_files_MAIN_folder++;			break;
							case microSD_scan_BACKUP_folder:		microSD_total_files_BACKUP_folder++;		break;
							case microSD_scan_DELETED_FILES_folder:	microSD_total_files_DELETED_FILES_folder++;	break;
						}
					}

					switch(comparing_flag)	//'0'- no change, '1'- add size
					{
						case 0:
							STM32_microSD_FATFS_UPDATE_FREE_USED_SPACE(microSD_update_free_used_space_action_increase,-1);
							break;
						case 1:
							STM32_microSD_FATFS_UPDATE_FREE_USED_SPACE(microSD_update_free_used_space_action_increase,file_size);
							break;
					}

					if(file_size_befor_action!=file_size)
					{
						STM32_microSD_FATFS_SET_TIMESTAMP(MaiN_BuFFeR);
					}

					STM32_UART_CONTROL_WRITE_POL_STRING("\rmicroSD write file done!");
				}
				else
				{
					STM32_UART_CONTROL_WRITE_POL_STRING("\rcreate file error!!!");
				}
			}
		}
		else
		{
			if(microSD_capacity_free==0)
			{
				STM32_UART_CONTROL_WRITE_POL_STRING("\rmicroSD full");
			}
		}
	}
	else
	{
		STM32_microSD_FATFS_CHECK_CONNECTION_AND_READY();
	}
}
