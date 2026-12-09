/**
  ******************************************************************************
  * @file    JPEG/JPEG_MJPEG_VideoDecoding/Inc//AVI_parser.h
  * @author  MCD Application Team  
  * @brief   Header for AVI_parser.c file
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2017 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under BSD 3-Clause license,
  * the "License"; You may not use this file except in compliance with the
  * License. You may obtain a copy of the License at:
  *                        opensource.org/licenses/BSD-3-Clause
  *
  ******************************************************************************
  */

/* Define to prevent recursive inclusion -------------------------------------*/

//#ifndef  __GUI_AVI_H
//#define  __GUI_AVI_H

//#include "main.h"
//#include <string.h>
    
#if defined(__cplusplus)
extern "C" {     /* Make sure we have C-declarations in C++ programs */
#endif

/* Exported variables --------------------------------------------------------*/
/* Exported constants --------------------------------------------------------*/
#define AVI_RIFF_ID      0x46464952  
#define AVI_AVI_ID       0x20495641
#define AVI_LIST_ID      0x5453494C  
#define AVI_HDRL_ID      0x6C726468  
#define AVI_MOVI_ID      0x69766F6D   
#define AVI_STRL_ID      0x6C727473  

#define AVI_AVIH_ID      0x68697661   
#define AVI_STRH_ID      0x68727473  
#define AVI_STRF_ID      0x66727473   
#define AVI_STRD_ID      0x64727473   

#define AVI_VIDS_STREAM            0x73646976    
#define AVI_AUDS_STREAM            0x73647561     
                                        
                                        
#define AVI_VIDS_FLAG            0x6463      
#define AVI_AUDS_FLAG            0x7762 


#define AVI_FORMAT_MJPG            0x47504A4D 


#define  AVI_END_FILE     0
#define  AVI_VIDEO_FRAME  1
#define  AVI_AUDIO_FRAME  2
#define  AVI_ERROR        3
  
/* Exported macro ------------------------------------------------------------*/
#define   AVI_MAKEWORD(ptr)  (uint16_t)(((uint16_t)*((uint8_t*)(ptr))<<8)|(uint16_t)*(uint8_t*)((ptr)+1))
#define  AVI_MAKEDWORD(ptr)  (uint32_t)(((uint16_t)*(uint8_t*)(ptr)|(((uint16_t)*(uint8_t*)(ptr+1))<<8)|\
            (((uint16_t)*(uint8_t*)(ptr+2))<<16)|(((uint16_t)*(uint8_t*)(ptr+3))<<24)))   
/* Exported types ------------------------------------------------------------*/  
typedef enum {
  AVI_OK   =0,      
  AVI_RIFF_ERR,      
  AVI_AVI_ERR,      
  AVI_LIST_ERR,      
  AVI_HDRL_ERR,      
  AVI_AVIH_ERR,      
  AVI_STRL_ERR,      
  AVI_STRH_ERR,      
  AVI_STRF_ERR,      
  AVI_MOVI_ERR,      
  AVI_FORMAT_ERR,      
  AVI_STREAM_ERR,      
}AVISTATUS;


typedef struct  
{  
  uint32_t RiffID;      
  uint32_t FileSize;      
  uint32_t AviID;      
}AVI_HEADER;

typedef struct
{  
  uint32_t FrameID;      
  uint32_t FrameSize;      
}FRAME_HEADER;

typedef struct
{  
  uint32_t ListID;      
  uint32_t BlockSize;      
  uint32_t ListType;      
}LIST_HEADER;

typedef struct
{  
  uint32_t BlockID;    
  uint32_t BlockSize;    
  uint32_t SecPerFrame;  
  uint32_t MaxByteSec;   
  uint32_t PaddingGranularity; 
  uint32_t Flags;    
  uint32_t TotalFrame;    
  uint32_t InitFrames;    
  uint32_t Streams;    
  uint32_t RefBufSize;    
  uint32_t Width;    
  uint32_t Height;    
  uint32_t Reserved[4];  
}AVIH_HEADER;


typedef struct
{  
  uint32_t BlockID;      
  uint32_t BlockSize;      
  uint32_t StreamType;      
  uint32_t Handler;      
  uint32_t Flags;        
  uint16_t Priority;      
  uint16_t Language;      
  uint32_t InitFrames;      
  uint32_t Scale;      
  uint32_t Rate;       
  uint32_t Start;      
  uint32_t Length;      
  uint32_t RefBufSize;      
  uint32_t Quality;      
  uint32_t SampleSize;      
  struct        
  {        
    uint16_t  Left;
    uint16_t  Top;
    uint16_t  Right;
    uint16_t  Bottom;
  }Frame;        
}STRH_HEADER;


typedef struct
{
  uint32_t     BmpSize;    
  uint32_t     Width;      
  uint32_t     Height;      
  uint16_t     Planes;      
  uint16_t     BitCount;      
  uint32_t     Compression;    
  uint32_t     SizeImage;      
  uint32_t     XpixPerMeter;    
  uint32_t     YpixPerMeter;    
  uint32_t     ClrUsed;      
  uint32_t     ClrImportant;    
}BMP_HEADER;


typedef struct 
{
  uint8_t  rgbBlue;      
  uint8_t  rgbGreen;       
  uint8_t  rgbRed;       
  uint8_t  rgbReserved;    
}AVIRGBQUAD;

typedef struct 
{
  uint32_t BlockID;    
  uint32_t BlockSize;    
  BMP_HEADER bmiHeader;    
  AVIRGBQUAD bmColors[1];  
}STRF_BMPHEADER;  


typedef struct 
{
  uint32_t BlockID;      
  uint32_t BlockSize;      
  uint16_t FormatTag;      
  uint16_t Channels;        
  uint32_t SampleRate;     
  uint32_t BaudRate;       
  uint16_t BlockAlign;     
  uint16_t Size;      
}STRF_WAVHEADER;


typedef struct
{    
  uint32_t  SecPerFrame;    
  uint32_t  TotalFrame;
  uint32_t  FrameRate;
  uint32_t  Width;      
  uint32_t  Height;      
  uint32_t  SampleRate;     
  uint16_t  Channels;        
  uint16_t  AudioBufSize;    
  uint16_t  AudioType;        
  uint16_t  StreamID;      
  uint32_t  StreamSize;      
  uint8_t*  VideoFLAG;      
  uint8_t*  AudioFLAG;      
}AVI_INFO;

typedef struct
{
  AVI_INFO  aviInfo;       
  uint32_t  CurrentImage;              
  uint32_t  FrameSize;
  uint8_t   *pVideoBuffer;  
  uint32_t  VideoBufferSize;      
  uint8_t   *pAudioBuffer;    
  uint32_t  AudioBufferSize;    
  uint32_t  FileSize;                 
  
} AVI_CONTEXT;




/* Exported functions ------------------------------------------------------- */  
uint32_t AVI_ParserInit(AVI_CONTEXT * pavi, FIL *file, uint8_t *pVideoBuffer, uint32_t VideoBufferSize, uint8_t *pAudioBuffer, uint32_t AudioBufferSize);
uint32_t AVI_GetFrame(AVI_CONTEXT * pavi, FIL *file);


#if defined(__cplusplus)
}
#endif

//#endif

uint8_t* const AVI_VIDS_FLAG_TBL[2]={(uint8_t*)"00dc",(uint8_t*)"01dc"};
uint8_t* const AVI_AUDS_FLAG_TBL[2]={(uint8_t*)"00wb",(uint8_t*)"01wb"};
/* Private functions ---------------------------------------------------------*/
AVISTATUS __AVI_Init( AVI_CONTEXT * pavi, uint8_t *buf, uint32_t size);
uint32_t  __AVI_SearchID(uint8_t* buf,  uint32_t size, uint8_t *id);
AVISTATUS __AVI_GetStreamInfo( AVI_CONTEXT * pavi, uint8_t* buf);


/**
  * @brief  Search AVI ID
  * @param  buf:
  * @param  size:
  * @param  id:
  * @retval ID
  */
uint32_t __AVI_SearchID(uint8_t* buf,  uint32_t size, uint8_t *id)
{
 uint16_t i;
  size-=4;
  for(i=0;i<size;i++)
  {
    if(buf[i] == id[0])
      if(buf[i+1] == id[1])
        if(buf[i+2] == id[2])
          if(buf[i+3] == id[3])
            return i;
  }
  return 0;
}

/**
  * @brief  Get AVI file information
  * @param  havi: AVI handle
  * @param  buf:
  * @retval AVI status
  */
AVISTATUS __AVI_GetStreamInfo( AVI_CONTEXT * pavi, uint8_t* buf)
{

  pavi->aviInfo.StreamID = AVI_MAKEWORD (buf+2);
  pavi->aviInfo.StreamSize = AVI_MAKEDWORD (buf+4);

  if(pavi->aviInfo.StreamSize%2)
    pavi->aviInfo.StreamSize++;

  if((pavi->aviInfo.StreamID  ==  AVI_VIDS_FLAG) || (pavi->aviInfo.StreamID  ==  AVI_AUDS_FLAG))
  {
	  return AVI_OK;
  }

  return AVI_STREAM_ERR;
}

/**
  * @brief  Initialize AVI
  * @param  havi: AVI context
  * @param  buf:
  * @param  size: AVI file size
  * @retval AVI status
  */
AVISTATUS __AVI_Init( AVI_CONTEXT * pavi, uint8_t *buf, uint32_t size)
{
  uint16_t offset;
  uint8_t *tbuf;
  AVISTATUS   res = AVI_OK;
  AVI_HEADER *aviheader;
  LIST_HEADER *listheader;
  AVIH_HEADER *avihheader;
  STRH_HEADER *strhheader;

  STRF_BMPHEADER *bmpheader;
  STRF_WAVHEADER *wavheader;

  tbuf=buf;
  aviheader=(AVI_HEADER*)buf;
  if(aviheader->RiffID != AVI_RIFF_ID)
  {
    return AVI_RIFF_ERR;
  }

  if(aviheader->AviID != AVI_AVI_ID)
  {
    return AVI_AVI_ERR;
  }

  buf+=sizeof(AVI_HEADER);
  listheader=(LIST_HEADER*)(buf);

  if(listheader->ListID != AVI_LIST_ID)
  {
    return AVI_LIST_ERR;
  }

  if(listheader->ListType != AVI_HDRL_ID)
  {
    return AVI_HDRL_ERR;
  }

  buf+=sizeof(LIST_HEADER);
  avihheader=(AVIH_HEADER*)(buf);
  if(avihheader->BlockID != AVI_AVIH_ID)
  {
    return AVI_AVIH_ERR;
  }

  pavi->aviInfo.SecPerFrame=avihheader->SecPerFrame;
  pavi->aviInfo.TotalFrame=avihheader->TotalFrame;
  buf+=avihheader->BlockSize+8;
  listheader=(LIST_HEADER*)(buf);

  /////////////////////////////////////////////////////////
  avi_picture_time=pavi->aviInfo.SecPerFrame;
  avi_total_frame=pavi->aviInfo.TotalFrame;
  /////////////////////////////////////////////////////////

  if(listheader->ListID != AVI_LIST_ID)
  {
    return AVI_LIST_ERR;
  }

  if(listheader->ListType != AVI_STRL_ID)
  {
    return AVI_STRL_ERR;
  }

  strhheader=(STRH_HEADER*)(buf+12);
  if(strhheader->BlockID != AVI_STRH_ID)
  {
    return AVI_STRH_ERR;
  }

  if(strhheader->StreamType == AVI_VIDS_STREAM)
  {
    if(strhheader->Handler != AVI_FORMAT_MJPG)
    {
      return AVI_FORMAT_ERR;
    }

    pavi->aviInfo.VideoFLAG=(uint8_t*)AVI_VIDS_FLAG_TBL[0];
    pavi->aviInfo.AudioFLAG=(uint8_t*)AVI_AUDS_FLAG_TBL[1];
    bmpheader=(STRF_BMPHEADER*)(buf+12+strhheader->BlockSize+8);
    if(bmpheader->BlockID != AVI_STRF_ID)
    {
      return AVI_STRF_ERR;
    }

    pavi->aviInfo.Width=bmpheader->bmiHeader.Width;
    pavi->aviInfo.Height=bmpheader->bmiHeader.Height;
    buf+=listheader->BlockSize+8;
    listheader=(LIST_HEADER*)(buf);
    if(listheader->ListID != AVI_LIST_ID)
    {
      pavi->aviInfo.SampleRate=0;
      pavi->aviInfo.Channels=0;
      pavi->aviInfo.AudioType=0;

    }else
    {
      if(listheader->ListType != AVI_STRL_ID)
      {
        return AVI_STRL_ERR;
      }

      strhheader=(STRH_HEADER*)(buf+12);
      if(strhheader->BlockID != AVI_STRH_ID)
      {
        return AVI_STRH_ERR;
      }

      if(strhheader->StreamType != AVI_AUDS_STREAM)
      {
        return AVI_FORMAT_ERR;
      }

      wavheader=(STRF_WAVHEADER*)(buf+12+strhheader->BlockSize+8);
      if(wavheader->BlockID != AVI_STRF_ID)
      {
        return AVI_STRF_ERR;
      }

      pavi->aviInfo.SampleRate=wavheader->SampleRate;
      pavi->aviInfo.Channels=wavheader->Channels;
      pavi->aviInfo.AudioType=wavheader->FormatTag;
    }
  }else if(strhheader->StreamType == AVI_AUDS_STREAM)
  {
    pavi->aviInfo.VideoFLAG=(uint8_t*)AVI_VIDS_FLAG_TBL[1];
    pavi->aviInfo.AudioFLAG=(uint8_t*)AVI_AUDS_FLAG_TBL[0];
    wavheader=(STRF_WAVHEADER*)(buf+12+strhheader->BlockSize+8);
    if(wavheader->BlockID != AVI_STRF_ID)
    {
      return AVI_STRF_ERR;
    }

    pavi->aviInfo.SampleRate=wavheader->SampleRate;
    pavi->aviInfo.Channels=wavheader->Channels;
    pavi->aviInfo.AudioType=wavheader->FormatTag;
    buf+=listheader->BlockSize+8;
    listheader=(LIST_HEADER*)(buf);
    if(listheader->ListID != AVI_LIST_ID)
    {
      return AVI_LIST_ERR;
    }

    if(listheader->ListType != AVI_STRL_ID)
    {
      return AVI_STRL_ERR;
    }

    strhheader=(STRH_HEADER*)(buf+12);
    if(strhheader->BlockID != AVI_STRH_ID)
    {
      return AVI_STRH_ERR;
    }

    if(strhheader->StreamType != AVI_VIDS_STREAM)
    {
      return AVI_FORMAT_ERR;
    }

    bmpheader=(STRF_BMPHEADER*)(buf+12+strhheader->BlockSize+8);
    if(bmpheader->BlockID != AVI_STRF_ID)
    {
      return AVI_STRF_ERR;
    }

    if(bmpheader->bmiHeader.Compression != AVI_FORMAT_MJPG)
    {
      return AVI_FORMAT_ERR;
    }

    pavi->aviInfo.Width=bmpheader->bmiHeader.Width;
    pavi->aviInfo.Height=bmpheader->bmiHeader.Height;
  }
  offset= __AVI_SearchID(tbuf,size,(uint8_t*)"movi");
  if(offset == 0)
  {
    return AVI_MOVI_ERR;
  }

  if(pavi->aviInfo.SampleRate)
  {
    tbuf+=offset;
    offset= __AVI_SearchID(tbuf,size,pavi->aviInfo.AudioFLAG);
    if(offset == 0)
    {
      return AVI_STREAM_ERR;
    }

    tbuf+=offset+4;
    pavi->aviInfo.AudioBufSize=*((uint16_t*)tbuf);
  }

  return res;
}


/**
  * @brief  parse AVI file header
  * @param  pavi: AVI context
  * @param  file:   AVI file
  * @param  pVideoBuffer   : video buffer
  * @param  VideoBufferSize: video buffer size
  * @param  pAudioBuffer   : audio buffer
  * @param  AudioBufferSize: audio buffer size
* @retval AVI status (0 : no Error, 1: Error occured)
  */
uint32_t AVI_ParserInit(AVI_CONTEXT * pavi, FIL *file, uint8_t *pVideoBuffer, uint32_t VideoBufferSize, uint8_t *pAudioBuffer, uint32_t AudioBufferSize)
{
  uint32_t readSize= 0;

  pavi->pVideoBuffer = pVideoBuffer;
  pavi->VideoBufferSize = VideoBufferSize;

  pavi->pAudioBuffer = pAudioBuffer;
  pavi->AudioBufferSize = AudioBufferSize;

  f_lseek(file, 0 );

  f_read(file, pavi->pVideoBuffer, VideoBufferSize,(UINT*) &readSize );
  if(readSize != VideoBufferSize)
  {
    return 1;
  }
  else if(__AVI_Init(pavi, pavi->pVideoBuffer, VideoBufferSize) != AVI_OK)
  {
    return 1;
  }

  pavi->FileSize= f_size(file);
  pavi->CurrentImage=0;

  return  0;
}

/**
  * @brief  Get AVI frame
  * @param  pavi: AVI context
  * @param  file:   AVI file
  * @retval type of frame  (audio frame or video frame )
  */
uint32_t AVI_GetFrame(AVI_CONTEXT * pavi, FIL *file)
{
  uint32_t  offset ;
  uint32_t readSize = 0;

  if(pavi->CurrentImage== 0 )
  {

    f_lseek(file, 0 ); /* Go to the file start */
    /* Read data*/
    f_read(file, pavi->pVideoBuffer, pavi->VideoBufferSize, (UINT*)&readSize );

    /* Check for "movi" tag */
    offset = __AVI_SearchID(pavi->pVideoBuffer,pavi->VideoBufferSize,(uint8_t*)"movi");
    /* Read first Frame info*/
    __AVI_GetStreamInfo(pavi, pavi->pVideoBuffer + offset +4);
    /* go to the first frame offset in the avi file*/
    f_lseek(file, offset + 12 );

  }

  /* Get the current frame size */
  pavi->FrameSize = pavi->aviInfo.StreamSize;

  if(pavi->aviInfo.StreamID  ==  AVI_VIDS_FLAG)
  {
    /* the Frame is a Video Frame */

    /* Read The current frame + the header of the next frame (8 bytes) */
    f_read(file, pavi->pVideoBuffer, pavi->FrameSize + 8 , (UINT*)&readSize );

    /* Get the info of the next frame */
    __AVI_GetStreamInfo(pavi, pavi->pVideoBuffer + pavi->aviInfo.StreamSize );
    /* Return VIDEO frame */
    return AVI_VIDEO_FRAME;
  }
  if (pavi->aviInfo.StreamID  ==  AVI_AUDS_FLAG)
  { /* the Frame is an Audio Frame */

    /* Read The current frame + the header of the next frame (8 bytes) */
    f_read(file, pavi->pAudioBuffer, pavi->FrameSize + 8, (UINT*)&readSize );

    /* Get the info of the next frame */
    __AVI_GetStreamInfo(pavi, pavi->pAudioBuffer + pavi->aviInfo.StreamSize );
    /* Return VIDEO frame */
    return AVI_AUDIO_FRAME;

  }

  return 0;
}

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
