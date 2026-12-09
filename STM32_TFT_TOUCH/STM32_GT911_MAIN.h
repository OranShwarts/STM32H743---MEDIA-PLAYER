//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                            		STM32   -   GT911 MAIN                                        		    //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

unsigned int pointer_color;
unsigned int pointer_style;
unsigned int pointer_size;
extern unsigned char touch_flag;
unsigned int touch_x_m;
unsigned int touch_y_m;
unsigned int touch_x_s;
unsigned int touch_y_s;

#define TOUCH_POINTER	0
#define TOUCH_FREE_DRAW	1
unsigned char gt911_touch_mode;	//'0'-POINTER, '1'-circle filled (FREE DRAW)
#define TOUCH_POINTER_NO_FLASHES	0
#define TOUCH_POINTER_FLASHES		1
unsigned char pointer_flahes_flag;	//'0'-No flashes, '1'-flashes

unsigned char free_draw_ponter_radius;

extern GT911_Dev Dev_Now;
GT911_Dev Dev_Now,Dev_Backup;
extern touch_indicator;

#include "STM32_TFT_TOUCH/STM32_TFT_POINTER_MAIN.h"

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin);
void STM32_GT911_GET_TOUCH_POINT(void);
void STM32_GT911_DISABLE_TOUCH(void);
void STM32_GT911_ENABLE_TOUCH(void);
unsigned char STM32_GT911_TOUCH_AREA(unsigned int x_low,unsigned int x_high,unsigned int y_low,unsigned int y_high);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
	if((GPIO_Pin==GPIO_PIN_7)&&(Dev_Now.Touch==0))
	{
		Dev_Now.Touch=1;

		STM32_GT911_GET_TOUCH_POINT();
	}
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_GT911_GET_TOUCH_POINT(void)
{
	unsigned char flag=0,buf[41],Clearbuf=0,i;

	//Determine if the interruption is generated
	if(Dev_Now.Touch==1)
	{
		if(gt911_touch_mode==TOUCH_POINTER && pointer_flahes_flag==TOUCH_POINTER_FLASHES)	//For POINTER & flashes
		{
			pointer_flahes_flag=TOUCH_POINTER_NO_FLASHES;	//Stop the flashes
			STM32_GT911_POINTER_PRINT_AREA(touch_x_m-16,touch_y_m-16,touch_x_m+20,touch_y_m+25);
			STM32_GT911_POINTER_PUT();
		}

		GT911_RD_Reg(GT911_READ_XY_REG,buf,1);

		if((buf[0]&0x80)==0x00)
		{
			GT911_WR_Reg(GT911_READ_XY_REG,(uint8_t *)&Clearbuf, 1);
			DEV_Delay_ms(10);
		}
		else
		{
			Dev_Now.TouchpointFlag=buf[0];
			Dev_Now.TouchCount=buf[0]&0x0f;
			if(Dev_Now.TouchCount > 5 || Dev_Now.TouchCount  == 0)
			{
				GT911_WR_Reg(GT911_READ_XY_REG,(uint8_t *)&Clearbuf,1);
				Dev_Now.Touch=0;
				return;
			}

			GT911_RD_Reg(GT911_READ_XY_REG+1,&buf[1],Dev_Now.TouchCount*8);
			GT911_WR_Reg(GT911_READ_XY_REG,(uint8_t *)&Clearbuf,1);

			Dev_Now.Touchkeytrackid[0] = buf[1];
			Dev_Now.X[0] = ((uint16_t)buf[3] << 8) + buf[2];
			Dev_Now.Y[0] = ((uint16_t)buf[5] << 8) + buf[4];
			Dev_Now.S[0] = ((uint16_t)buf[7] << 8) + buf[6];

			Dev_Now.Touchkeytrackid[1] = buf[9];
			Dev_Now.X[1] = ((uint16_t)buf[11] << 8) + buf[10];
			Dev_Now.Y[1] = ((uint16_t)buf[13] << 8) + buf[12];
			Dev_Now.S[1] = ((uint16_t)buf[15] << 8) + buf[14];

			Dev_Now.Touchkeytrackid[2] = buf[17];
			Dev_Now.X[2] = ((uint16_t)buf[19] << 8) + buf[18];
			Dev_Now.Y[2] = ((uint16_t)buf[21] << 8) + buf[20];
			Dev_Now.S[2] = ((uint16_t)buf[23] << 8) + buf[22];

			Dev_Now.Touchkeytrackid[3] = buf[25];
			Dev_Now.X[3] = ((uint16_t)buf[27] << 8) + buf[26];
			Dev_Now.Y[3] = ((uint16_t)buf[29] << 8) + buf[28];
			Dev_Now.S[3] = ((uint16_t)buf[31] << 8) + buf[30];

			Dev_Now.Touchkeytrackid[4] = buf[33];
			Dev_Now.X[4] = ((uint16_t)buf[35] << 8) + buf[34];
			Dev_Now.Y[4] = ((uint16_t)buf[37] << 8) + buf[36];
			Dev_Now.S[4] = ((uint16_t)buf[39] << 8) + buf[38];

			for(i=0;i<Dev_Now.TouchCount;i++)
			{
				Dev_Backup.X[i]=Dev_Now.X[i];
				Dev_Backup.Y[i]=Dev_Now.Y[i];
				Dev_Backup.TouchCount=Dev_Now.TouchCount;
				//printf("x = %d[%d]   y=  %d[%d] \r\n",Dev_Now.X[i],i,Dev_Now.Y[i],i);

				//Clear the last displayed coordinates
				if(gt911_touch_mode==TOUCH_POINTER)
				{
					if(x[i] != Dev_Now.X[i] || y[i]  != Dev_Now.Y[i])
					{
						touch_flag=1;

						if((Dev_Now.X[i]>=3) && (Dev_Now.Y[i]>=3) && ((Dev_Now.X[i]+20)<LCD_WIDTH) && ((Dev_Now.Y[i]+25)<LCD_HEIGHT))
						{
							STM32_GT911_POINTER_PRINT_AREA(touch_x_m-3,touch_y_m-3,touch_x_m+20,touch_y_m+25);
							flag=1;
						}
						else
						{
							STM32_UART_CONTROL_WRITE_POL_STRING("\rPointer ERROR\a");	//Message & sound (='\a')
						}
					}
				}

				x[i]=Dev_Now.X[i];
				y[i]=Dev_Now.Y[i];
			}

			z=Dev_Now.TouchCount;

			switch(gt911_touch_mode)
			{
				case TOUCH_POINTER:
					if(flag==1)
					{
						//Save for the POINTER
						touch_x_m=Dev_Now.X[0];
						touch_y_m=Dev_Now.Y[0];

						//Save for the GUI touch area
						touch_x_s=touch_x_m;
						touch_y_s=touch_y_m;

						STM32_GT911_POINTER_SAVE_AREA(touch_x_m-3,touch_y_m-3,touch_x_m+20,touch_y_m+25);
						STM32_GT911_POINTER_PUT();
					}
					break;
				case TOUCH_FREE_DRAW:
					Paint_DrawCircle(Dev_Now.X[0]+3 , Dev_Now.Y[0]+3 , free_draw_ponter_radius, pointer_color, DRAW_FILL_FULL, DOT_PIXEL_1X1);
					break;
			}
		}

		Dev_Now.Touch = 0;
	}
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_GT911_DISABLE_TOUCH(void)
{
	/* EXTI interrupt init*/
	HAL_NVIC_DisableIRQ(EXTI9_5_IRQn);
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_GT911_ENABLE_TOUCH(void)
{
	/* EXTI interrupt init*/
	HAL_NVIC_SetPriority(EXTI9_5_IRQn, 6, 0);
	HAL_NVIC_EnableIRQ(EXTI9_5_IRQn);
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned char STM32_GT911_TOUCH_AREA(unsigned int x_low,unsigned int x_high,unsigned int y_low,unsigned int y_high)
{
	unsigned char answer=0;
	unsigned int save_a,save_b,save_c;

	if((touch_x_s>x_low && touch_x_s<x_high) && (touch_y_s>y_low && touch_y_s<y_high))
	{
		STM32_UART_CONTROL_WRITE_POL_STRING("\rPointer TOUCH\a");	//Message & sound (='\a')

		answer=1;

		//Reset
		touch_x_s=0;
		touch_y_s=0;

		STM32_GT911_DISABLE_TOUCH();

		STM32_GT911_POINTER_PRINT_AREA(touch_x_m-3,touch_y_m-3,touch_x_m+20,touch_y_m+25);
		STM32_GT911_POINTER_SAVE_AREA(touch_x_m-3,touch_y_m-3,touch_x_m+20,touch_y_m+25);

		save_a=pointer_size;
		save_b=pointer_style;
		save_c=pointer_color;

		//Change the color and size of the POINTER due to touch
		pointer_size=	DOT_PIXEL_2X2;
		pointer_style=	LINE_STYLE_SOLID;
		pointer_color=	RED;

		STM32_GT911_POINTER_PUT();

		HAL_Delay(500);	//Delay between pressed

		pointer_size=save_a;
		pointer_style=save_b;
		pointer_color=save_c;

		STM32_GT911_POINTER_PRINT_AREA(touch_x_m-3,touch_y_m-3,touch_x_m+20,touch_y_m+25);
		STM32_GT911_POINTER_PUT();

		STM32_GT911_ENABLE_TOUCH();
	}

	return answer;	//'0'= NOT in the area, '1'= Yes in the area
}
