//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                            		STM32   -   TFT LTDC PRINT AVI                                    		//
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#include <stdint.h>
#include <string.h>
#include <stdio.h>

#define USE_FRAMERATE_REGULATION

unsigned long avi_picture_time;
unsigned long avi_total_frame;

#include "AVI_parser.h"

static uint32_t FrameRate;

AVI_CONTEXT AVI_Handel;  /* AVI Parser Handle*/

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_TFT_LTDC_microSD_PRINT_AVI_NORMAL(unsigned char *file_name,unsigned int x,unsigned int y);	//Print only AVI
void STM32_TFT_LTDC_microSD_PRINT_AVI_WITH_DATA(unsigned char *file_name,unsigned int x,unsigned int y);//Print timer & progress
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_TFT_LTDC_microSD_PRINT_AVI_NORMAL(unsigned char *file_name,unsigned int x,unsigned int y)
{
	//unsigned char jpeg_buffer_out[500000];	//512 x 480 x 2=491520 byte
	unsigned char jpeg_buffer[500000];
	unsigned long isfirstFrame=0,startTime=0;
	uint32_t FrameType = 0;

	unsigned char picture_per_second;

	if(f_open(&SDFile,file_name,FA_READ)==FR_OK)	//Open the file object with read access
	{
		STM32_UART_CONTROL_WRITE_POL_STRING("\r>>>>>PRINT AVI>>>>>");;

		isfirstFrame = 1;
        FrameRate = 0;

        /* parse the AVI file Header*/
        if(AVI_ParserInit(&AVI_Handel,&SDFile,jpeg_buffer,sizeof(jpeg_buffer),0,0) != 0)
        {
          Error_Handler();
        }
        startTime = HAL_GetTick();

        STM32_UART_CONTROL_WRITE_POL_STRING("\rAVI file info:");
        avi_picture_time=avi_picture_time / 1000;
        STM32_UART_CONTROL_WRITE_POL_STRING("\rPicture time       = ");
        STM32_UART_CONTROL_WRITE_NORMAL_NUMBER(avi_picture_time);
        STM32_UART_CONTROL_WRITE_POL_STRING(" ms");
        STM32_UART_CONTROL_WRITE_POL_STRING("\rTotal frame        = ");
        STM32_UART_CONTROL_WRITE_NORMAL_NUMBER(avi_total_frame);
        picture_per_second=1000 / avi_picture_time;
        STM32_UART_CONTROL_WRITE_POL_STRING("\rPicture per second = ");
        STM32_UART_CONTROL_WRITE_NORMAL_NUMBER(picture_per_second);

        do
        {
        	FrameType = AVI_GetFrame(&AVI_Handel, &SDFile);

        	if(FrameType == AVI_VIDEO_FRAME)
        	{
        		AVI_Handel.CurrentImage ++;

        		HAL_JPEG_Decode(&hjpeg,jpeg_buffer,sizeof(jpeg_buffer),sdram_buffer_main,bmp_screen_size,HAL_MAX_DELAY);

        		if(isfirstFrame == 1)
        		{
        			isfirstFrame = 0;

        			STM32_TFT_LTDC_microSD_JPEG_INFO();

        			STM32_TFT_LTDC_DMA2D_INITIAL(JPEG_Info.ImageWidth,JPEG_Info.ChromaSubsampling);
        		}

        		STM32_TFT_LTDC_DMA2D_WRITE(sdram_buffer_main,x,y,JPEG_Info.ImageWidth,JPEG_Info.ImageHeight);

        		#ifdef USE_FRAMERATE_REGULATION
        		/* Regulate the frame rate to the video native frame rate by inserting delays */
        		FrameRate =  (HAL_GetTick() - startTime) + 1;
        		if(FrameRate < ((AVI_Handel.aviInfo.SecPerFrame/1000) * AVI_Handel.CurrentImage))
        		{
        			HAL_Delay(((AVI_Handel.aviInfo.SecPerFrame /1000) * AVI_Handel.CurrentImage) - FrameRate);
        		}
				#endif /* USE_FRAMERATE_REGULATION */
        	}
        }
        while(AVI_Handel.CurrentImage  <  AVI_Handel.aviInfo.TotalFrame);

        STM32_UART_CONTROL_WRITE_POL_STRING("\rDone playing AVI");

        f_close(&SDFile);	//Close the file object
	}
	else
	{
		STM32_UART_CONTROL_WRITE_POL_STRING("\ropen file error");
	}
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_TFT_LTDC_microSD_PRINT_AVI_WITH_DATA(unsigned char *file_name,unsigned int x,unsigned int y)
{
	unsigned char jpeg_buffer[500000];	//512 x 480 x 2=491520 byte
	unsigned long isfirstFrame=0,startTime=0;
	uint32_t FrameType = 0;

	unsigned char frame_rate=0;
	unsigned long frame_number=0;
	unsigned char picture_per_second;

	//Print TIMER and PERCENTAGE (on start)
	time_hour	=0;
	time_minutes=0;
	time_seconds=0;
	STM32_TFT_LTDC_PRINT_TIME(600,100,&Font24,LCD_COLOR_ORANGE,LCD_COLOR_MAGENTA);
	precentage_calculation_data=0;
	STM32_TFT_LTDC_PRINT_PERCENTAGE(600,150,&Font24,LCD_COLOR_ORANGE,LCD_COLOR_MAGENTA);

	if(f_open(&SDFile,file_name,FA_READ)==FR_OK)	//Open the file object with read access
	{
		STM32_UART_CONTROL_WRITE_POL_STRING("\r>>>>>PRINT AVI>>>>>");;

		isfirstFrame = 1;
        FrameRate = 0;

        /* parse the AVI file Header*/
        if(AVI_ParserInit(&AVI_Handel,&SDFile,jpeg_buffer,sizeof(jpeg_buffer),0,0) != 0)
        {
          Error_Handler();
        }
        startTime = HAL_GetTick();

        STM32_UART_CONTROL_WRITE_POL_STRING("\rAVI file info:");
        avi_picture_time=avi_picture_time / 1000;
        STM32_UART_CONTROL_WRITE_POL_STRING("\rPicture time       = ");
        STM32_UART_CONTROL_WRITE_NORMAL_NUMBER(avi_picture_time);
        STM32_UART_CONTROL_WRITE_POL_STRING(" ms");
        STM32_UART_CONTROL_WRITE_POL_STRING("\rTotal frame        = ");
        STM32_UART_CONTROL_WRITE_NORMAL_NUMBER(avi_total_frame);
        picture_per_second=1000 / avi_picture_time;
        STM32_UART_CONTROL_WRITE_POL_STRING("\rPicture per second = ");
        STM32_UART_CONTROL_WRITE_NORMAL_NUMBER(picture_per_second);

        do
        {
        	FrameType = AVI_GetFrame(&AVI_Handel, &SDFile);

        	if(FrameType == AVI_VIDEO_FRAME)
        	{
        		AVI_Handel.CurrentImage ++;

        		HAL_JPEG_Decode(&hjpeg,jpeg_buffer,sizeof(jpeg_buffer),sdram_buffer_main,bmp_screen_size,HAL_MAX_DELAY);

        		if(isfirstFrame == 1)
        		{
        			isfirstFrame = 0;

        			STM32_TFT_LTDC_microSD_JPEG_INFO();

        			STM32_TFT_LTDC_DMA2D_INITIAL(JPEG_Info.ImageWidth,JPEG_Info.ChromaSubsampling);
        		}

        		STM32_TFT_LTDC_DMA2D_WRITE(sdram_buffer_main,x,y,JPEG_Info.ImageWidth,JPEG_Info.ImageHeight);

        		#ifdef USE_FRAMERATE_REGULATION
        		/* Regulate the frame rate to the video native frame rate by inserting delays */
        		FrameRate =  (HAL_GetTick() - startTime) + 1;
        		if(FrameRate < ((AVI_Handel.aviInfo.SecPerFrame/1000) * AVI_Handel.CurrentImage))
        		{
        			HAL_Delay(((AVI_Handel.aviInfo.SecPerFrame /1000) * AVI_Handel.CurrentImage) - FrameRate);
        		}
				#endif /* USE_FRAMERATE_REGULATION */
        	}

        	//Print TIMER and PERCENTAGE (while playing)
        	frame_rate++;
        	if(frame_rate==picture_per_second)
        	{
            	frame_number=frame_number + picture_per_second;
            	STM32_CALCULATE_PERCENTAGE(frame_number,avi_total_frame);

        		frame_rate=0;

        		time_seconds++;
        		if(time_seconds==60)
        		{
        			time_seconds=0;
        			time_minutes++;
            		if(time_minutes==60)
            		{
            			time_minutes=0;
            			time_hour++;
            		}
        		}

            	STM32_TFT_LTDC_PRINT_TIME(600,100,&Font24,LCD_COLOR_ORANGE,LCD_COLOR_MAGENTA);
            	STM32_TFT_LTDC_PRINT_PERCENTAGE(600,150,&Font24,LCD_COLOR_ORANGE,LCD_COLOR_MAGENTA);
        	}
        }
        while(AVI_Handel.CurrentImage  <  AVI_Handel.aviInfo.TotalFrame);

        STM32_UART_CONTROL_WRITE_POL_STRING("\rDone playing AVI");

        f_close(&SDFile);	//Close the file object
	}
	else
	{
		STM32_UART_CONTROL_WRITE_POL_STRING("\ropen file error");
	}
}
