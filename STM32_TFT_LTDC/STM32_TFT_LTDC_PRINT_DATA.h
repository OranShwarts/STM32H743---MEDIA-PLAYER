//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                            		STM32   -   TFT LTDC PRINT DATA                                     	//
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_TFT_LTDC_PRINT_TIME(UWORD Xstart,UWORD Ystart,sFONT* Font,UWORD Color_Background,UWORD Color_Foreground);
void STM32_TFT_LTDC_PRINT_DATE(UWORD Xstart,UWORD Ystart,sFONT* Font,UWORD Color_Background,UWORD Color_Foreground);
void STM32_TFT_LTDC_PRINT_PERCENTAGE(UWORD Xstart,UWORD Ystart,sFONT* Font,UWORD Color_Background,UWORD Color_Foreground);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_TFT_LTDC_PRINT_TIME(UWORD Xstart,UWORD Ystart,sFONT* Font,UWORD Color_Background,UWORD Color_Foreground)
{
    UWORD Dx = Font->Width;

    Paint_DrawChar(Xstart                           ,Ystart,(time_hour / 10) + 0x30		,Font,Color_Background,Color_Foreground);
    Paint_DrawChar(Xstart + Dx                      ,Ystart,(time_hour % 10) + 0x30		,Font,Color_Background,Color_Foreground);
    Paint_DrawChar(Xstart + Dx  + Dx / 4 + Dx / 2   ,Ystart,':'           				,Font,Color_Background,Color_Foreground);
    Paint_DrawChar(Xstart + Dx * 2 + Dx / 2         ,Ystart,(time_minutes / 10) + 0x30	,Font,Color_Background,Color_Foreground);
    Paint_DrawChar(Xstart + Dx * 3 + Dx / 2         ,Ystart,(time_minutes % 10) + 0x30 	,Font,Color_Background,Color_Foreground);
    Paint_DrawChar(Xstart + Dx * 4 + Dx / 2 - Dx / 4,Ystart, ':'               			,Font,Color_Background,Color_Foreground);
    Paint_DrawChar(Xstart + Dx * 5                  ,Ystart,(time_seconds / 10) + 0x30 	,Font,Color_Background,Color_Foreground);
    Paint_DrawChar(Xstart + Dx * 6                  ,Ystart,(time_seconds % 10) + 0x30 	,Font,Color_Background,Color_Foreground);
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_TFT_LTDC_PRINT_DATE(UWORD Xstart,UWORD Ystart,sFONT* Font,UWORD Color_Background,UWORD Color_Foreground)
{
    UWORD Dx = Font->Width;

    switch(date_dayweek)
    {
    	case 0:	Paint_DrawString_EN(Xstart,Ystart,"SUN ",Font,Color_Background,Color_Foreground);	break;
    	case 1:	Paint_DrawString_EN(Xstart,Ystart,"MON ",Font,Color_Background,Color_Foreground);	break;
    	case 2:	Paint_DrawString_EN(Xstart,Ystart,"TUE ",Font,Color_Background,Color_Foreground);	break;
    	case 3:	Paint_DrawString_EN(Xstart,Ystart,"WED ",Font,Color_Background,Color_Foreground);	break;
    	case 4:	Paint_DrawString_EN(Xstart,Ystart,"THU ",Font,Color_Background,Color_Foreground);	break;
    	case 5:	Paint_DrawString_EN(Xstart,Ystart,"FRI ",Font,Color_Background,Color_Foreground);	break;
    	case 6:	Paint_DrawString_EN(Xstart,Ystart,"SAT ",Font,Color_Background,Color_Foreground);	break;
    }

    Paint_DrawChar(Xstart + Dx * 4,Ystart,(date_day / 10) + 0x30,Font,Color_Background,Color_Foreground);
    Paint_DrawChar(Xstart + Dx * 5,Ystart,(date_day % 10) + 0x30,Font,Color_Background,Color_Foreground);
    Paint_DrawChar(Xstart + Dx * 6,Ystart,' ',Font,Color_Background,Color_Foreground);
    switch(date_month)
    {
    	case 0:		Paint_DrawString_EN(Xstart + Dx * 6 + Dx / 2,Ystart,"JAN",Font,Color_Background,Color_Foreground);	break;
    	case 1:		Paint_DrawString_EN(Xstart + Dx * 6 + Dx / 2,Ystart,"FEB",Font,Color_Background,Color_Foreground);	break;
    	case 2:		Paint_DrawString_EN(Xstart + Dx * 6 + Dx / 2,Ystart,"MAR",Font,Color_Background,Color_Foreground);	break;
    	case 3:		Paint_DrawString_EN(Xstart + Dx * 6 + Dx / 2,Ystart,"APR",Font,Color_Background,Color_Foreground);	break;
    	case 4:		Paint_DrawString_EN(Xstart + Dx * 6 + Dx / 2,Ystart,"MAY",Font,Color_Background,Color_Foreground);	break;
    	case 5:		Paint_DrawString_EN(Xstart + Dx * 6 + Dx / 2,Ystart,"JUN",Font,Color_Background,Color_Foreground);	break;
    	case 6:		Paint_DrawString_EN(Xstart + Dx * 6 + Dx / 2,Ystart,"JUL",Font,Color_Background,Color_Foreground);	break;
    	case 7:		Paint_DrawString_EN(Xstart + Dx * 6 + Dx / 2,Ystart,"AUG",Font,Color_Background,Color_Foreground);	break;
    	case 8:		Paint_DrawString_EN(Xstart + Dx * 6 + Dx / 2,Ystart,"SEP",Font,Color_Background,Color_Foreground);	break;
    	case 9:		Paint_DrawString_EN(Xstart + Dx * 6 + Dx / 2,Ystart,"OCT",Font,Color_Background,Color_Foreground);	break;
    	case 10:	Paint_DrawString_EN(Xstart + Dx * 6 + Dx / 2,Ystart,"NOV",Font,Color_Background,Color_Foreground);	break;
    	case 11:	Paint_DrawString_EN(Xstart + Dx * 6 + Dx / 2,Ystart,"DEC",Font,Color_Background,Color_Foreground);	break;
    }
    Paint_DrawChar(Xstart + Dx * 9 + Dx / 2,Ystart,' ',Font,Color_Background,Color_Foreground);
    Paint_DrawString_EN(Xstart + Dx * 10,Ystart,"20",Font,Color_Background,Color_Foreground);
    Paint_DrawChar(Xstart + Dx * 12,Ystart,(date_year / 10) + 0x30,Font,Color_Background,Color_Foreground);
    Paint_DrawChar(Xstart + Dx * 13,Ystart,(date_year % 10) + 0x30,Font,Color_Background,Color_Foreground);
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_TFT_LTDC_PRINT_PERCENTAGE(UWORD Xstart,UWORD Ystart,sFONT* Font,UWORD Color_Background,UWORD Color_Foreground)
{
    UWORD Dx = Font->Width;

    Paint_DrawChar(Xstart               ,Ystart,(precentage_calculation_data / 100) + 0x30	,Font,Color_Background,Color_Foreground);
    precentage_calculation_data=precentage_calculation_data % 100;
    Paint_DrawChar(Xstart + Dx          ,Ystart,(precentage_calculation_data / 10) + 0x30	,Font,Color_Background,Color_Foreground);
    Paint_DrawChar(Xstart + Dx  + Dx    ,Ystart,(precentage_calculation_data % 10) + 0x30	,Font,Color_Background,Color_Foreground);
    Paint_DrawChar(Xstart + Dx * 2 + Dx	,Ystart,'%'											,Font,Color_Background,Color_Foreground);
}
