/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include <extmem.h>
#include <stdio.h>
#include "main.h"
#include "extmem_manager.h"
#include "gpu2d.h"
#include "jpeg.h"
#include "mdf.h"
#include "tim.h"
#include "usart.h"
#include "xspi.h"
#include "xspim.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <nema_hal.h>
#include <nema_core.h>
#include <nema_vg_core.h>
#include <nema_initialize.h>
#include <string.h>

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
//typedef struct
//{
//  img_obj_t                     fbo;
//  img_obj_t                     fbos[DISPLAY_NO_OF_FRAMEBUFFERS];
//  nema_cmdlist_t                cl;
//  NEMA_VG_PAINT_HANDLE          paint;
//  NEMA_VG_PATH_HANDLE           path;
//  NEMA_VG_GRAD_HANDLE           gradient;
//  nema_matrix3x3_t              m;
//  nema_matrix3x3_t              m_paint;
//  nema_matrix3x3_t              m_path;
//} Display_NemaGFX_t;

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */

uint8_t aTxBuffer[BUFFERSIZE] __attribute__((section("Test_Buffer")));
//Display_NemaGFX_t NemaGFX __attribute__((section("Nemagfx_Memory_Pool_Buffer")));
//Display_NemaGFX_t NemaGFX;

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
void PeriphCommonClock_Config(void);
static void MPU_Config(void);
static void SystemIsolation_Config(void);

/* USER CODE BEGIN PFP */

#if 0
int __io_putchar(int ch)
{
  HAL_UART_Transmit(&huart1, (uint8_t *)&ch, 1, HAL_MAX_DELAY);
  return ch;
}
#endif

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
#if 0
typedef struct
{
  /* Little-endian */
  /* LSB */
  uint16_t B:5;
  uint16_t G:6;
  uint16_t R:5;
  /* MSB */
} __attribute__((packed)) Color_RGB565_t;

typedef struct
{
  /* Little-endian */
  /* LSB */
  uint8_t B;
  uint8_t G;
  uint8_t R;
  /* MSB */
} __attribute__((packed)) Color_RGB888_t;

typedef struct
{
  /* Little-endian */
  /* LSB */
  uint8_t B;
  uint8_t G;
  uint8_t R;
  uint8_t A;
  /* MSB */
} Color_RGBA8888_t;

#define DISPLAY_SIZE_W                800
#define DISPLAY_SIZE_H                480
#define DISPLAY_BYTES_PER_PIXEL       2
#define DISPLAY_STRIDE                (DISPLAY_SIZE_W * DISPLAY_BYTES_PER_PIXEL)
#define DISPLAY_FRAMEBUFFER_SIZE      (DISPLAY_SIZE_W * DISPLAY_SIZE_H * DISPLAY_BYTES_PER_PIXEL)
#define DISPLAY_NO_OF_FRAMEBUFFERS    2

#if (DISPLAY_BYTES_PER_PIXEL == 2)
Color_RGB565_t FrameBuffer[DISPLAY_NO_OF_FRAMEBUFFERS][DISPLAY_SIZE_H][DISPLAY_SIZE_W] __attribute__((section("Nemagfx_Framebuffer")));
#elif (DISPLAY_BYTES_PER_PIXEL == 3)
Color_RGB888_t FrameBuffer[DISPLAY_NO_OF_FRAMEBUFFERS][DISPLAY_SIZE_H][DISPLAY_SIZE_W] __attribute__((section("Nemagfx_Framebuffer")));
#elif (DISPLAY_BYTES_PER_PIXEL == 4)
Color_RGBA8888_t FrameBuffer[DISPLAY_NO_OF_FRAMEBUFFERS][DISPLAY_SIZE_H][DISPLAY_SIZE_W] __attribute__((section("Nemagfx_Framebuffer")));
#endif

#endif

uint8_t buffer_pixel = 0;

void draw_pixel(int16_t x, int16_t y, uint8_t r, uint8_t g, uint8_t b)
{
#if (DISPLAY_BYTES_PER_PIXEL == 2)
  FrameBuffer[buffer_pixel][y][x].B = b >> 3;   /* Blue */
  FrameBuffer[buffer_pixel][y][x].G = g >> 2;   /* Green */
  FrameBuffer[buffer_pixel][y][x].R = r >> 3;   /* Red */
#else
  FrameBuffer[buffer_pixel][y][x].B = b;        /* Blue */
  FrameBuffer[buffer_pixel][y][x].G = g;        /* Green */
  FrameBuffer[buffer_pixel][y][x].R = r;        /* Red */
#if (DISPLAY_BYTES_PER_PIXEL == 4)
  FrameBuffer[buffer_pixel][y][x].A = 0xFF;     /* A */
#endif
#endif
}



#if 1
typedef struct RgbColor
{
  unsigned char r;
  unsigned char g;
  unsigned char b;
} RgbColor;

typedef struct HsvColor
{
  unsigned char h;
  unsigned char s;
  unsigned char v;
} HsvColor;

RgbColor HsvToRgb(HsvColor hsv)
{
  RgbColor rgb;
  unsigned char region, remainder, p, q, t;

  if (hsv.s == 0)
  {
    rgb.r = hsv.v;
    rgb.g = hsv.v;
    rgb.b = hsv.v;
    return rgb;
  }

  region = hsv.h / 43;
  remainder = (hsv.h - (region * 43)) * 6;

  p = (hsv.v * (255 - hsv.s)) >> 8;
  q = (hsv.v * (255 - ((hsv.s * remainder) >> 8))) >> 8;
  t = (hsv.v * (255 - ((hsv.s * (255 - remainder)) >> 8))) >> 8;

  switch (region)
  {
  case 0:
    rgb.r = hsv.v; rgb.g = t; rgb.b = p;
    break;
  case 1:
    rgb.r = q; rgb.g = hsv.v; rgb.b = p;
    break;
  case 2:
    rgb.r = p; rgb.g = hsv.v; rgb.b = t;
    break;
  case 3:
    rgb.r = p; rgb.g = q; rgb.b = hsv.v;
    break;
  case 4:
    rgb.r = t; rgb.g = p; rgb.b = hsv.v;
    break;
  default:
    rgb.r = hsv.v; rgb.g = p; rgb.b = q;
    break;
  }

  return rgb;
}

HsvColor RgbToHsv(RgbColor rgb)
{
  HsvColor hsv;
  unsigned char rgbMin, rgbMax;

  rgbMin = rgb.r < rgb.g ? (rgb.r < rgb.b ? rgb.r : rgb.b) : (rgb.g < rgb.b ? rgb.g : rgb.b);
  rgbMax = rgb.r > rgb.g ? (rgb.r > rgb.b ? rgb.r : rgb.b) : (rgb.g > rgb.b ? rgb.g : rgb.b);

  hsv.v = rgbMax;
  if (hsv.v == 0)
  {
    hsv.h = 0;
    hsv.s = 0;
    return hsv;
  }
  hsv.s = 255 * (rgbMax - rgbMin) / hsv.v;
  if (hsv.s == 0)
  {
    hsv.h = 0;
    return hsv;
  }

  if (rgbMax == rgb.r)
  {
    hsv.h = 0 + 43 * (rgb.g - rgb.b) / (rgbMax - rgbMin);
  }
  else if (rgbMax == rgb.g)
  {
    hsv.h = 85 + 43 * (rgb.b - rgb.r) / (rgbMax - rgbMin);
  }
  else
  {
    hsv.h = 171 + 43 * (rgb.r - rgb.g) / (rgbMax - rgbMin);
  }

  return hsv;
}

void yuv2rgb(uint8_t y, uint8_t u, uint8_t v,
             uint8_t *r, uint8_t *g, uint8_t *b)
{
  int32_t rr,gg,bb,yy;

  yy =  y << 16;

  bb = yy + 91947*v;
  gg = yy - 22544*u - 46792*v;
  rr = yy + 115998*u;

  *r = (uint8_t) (rr >> 12);
  *g = (uint8_t) (gg >> 12);
  *b = (uint8_t) (bb >> 12);
}

typedef struct
{
  uint8_t y, u, v;
} PIXEL_TypeDef;

void mandelbrot(float resx, float resy, float x, float y, PIXEL_TypeDef *result)
{
  float x0, y0;
  float xn, yn;
  float x2, y2;
#if 1
  /* position of our mandelbrot image */
  // -8192, 12288, -4096, 8192
  float startx = -2 , lengthx = 3, starty = -1, lengthy = 2;
//  float startx = -1.2 , lengthx = 3/4, starty = -0.5, lengthy = 2/4;
#else
  /* another "nice area" */
  //const float startx = -1.25, lengthx = 0.00625, starty = -0.0925, lengthy = 0.0075;
//  int32_t startx = -5700, lengthx = 800, starty = -578, lengthy = 480;
  int32_t startx = 1300, lengthx = 800, starty = 480, lengthy = 480;
#endif

  const unsigned int maxiterations = 48;
  int i;

  /* start position for iterations */
  xn = startx + x * lengthx / resx;
  x0 = xn;
  yn = starty + y * lengthy / resy;
  y0 = yn;
  /* xn^2, yn^2 */
  x2 = (x0 * x0);
  y2 = (y0 * y0);
  x2 = x2 ;
  y2 = y2;

  /* F(n) = F(n-1)^2 + F0 */
  for (i = 0; i < (int)maxiterations; i++)
  {
    /* Examine limit */
    if ((x2 + y2) > 4)
    {
      break;
    }
    yn = (xn * (yn * 2)) + y0;
    xn = x2 - y2 + x0;

    x2 = xn * xn;
    x2 = x2 ;
    y2 = yn * yn;
    y2 = y2;
  }

  /* Black, or add nice color */
  if ( i == (int)maxiterations )
  {
    result->y = 0;
    result->u = 0;
    result->v = 0;
  }
  else
  {
    result->y = 255 - (i % 255);
    result->u = (255 * i / maxiterations) / 2;
    result->v = (i + 50) % 255;
  }
}

PIXEL_TypeDef pix;
uint8_t r,g,b;

void drawbrot(float offset_x, float offset_y, float scale)
{
  HsvColor hsv;
  RgbColor rgb;

  float offset_xc = (scale-1.0)*(DISPLAY_SIZE_W/2) + (offset_x * 800); /* +0.5 shifts half to the right */
  float offset_yc = (scale-1.0)*(DISPLAY_SIZE_H/2) + (offset_y * 480);

  /* iterate over  lines */
  for (int y = 0; y < DISPLAY_SIZE_H; y++ )
  {
    /* iterate over pixels on each line */
    for (int x = 0; x < DISPLAY_SIZE_W; x++ )
    {
      /* calculate mandelbrot at this _pixel_ position */
      mandelbrot(DISPLAY_SIZE_W*scale, DISPLAY_SIZE_H*scale, x+offset_xc, y+offset_yc, &pix); /* (5-1.0)*(480/2)=960 */

      hsv.h = pix.u;
      hsv.s = 255;
      hsv.v = pix.y;
      rgb = HsvToRgb(hsv);
      draw_pixel(x, y, rgb.r, rgb.g, rgb.b);
//      yuv2rgb(pix.y, pix.u, pix.v, &r, &g, &b);
//      draw_pixel(x, y, r, g, b);
    }
//    __DSB();
    SCB_CleanDCache();
//    SCB_CleanInvalidateDCache();
//    SCB_InvalidateDCache();
  }
}
#endif

LTDC_HandleTypeDef hltdc;

/* LTDC init function */
void MX_LTDC_Init_2(void)
{

  /* USER CODE BEGIN LTDC_Init 0 */

  /* USER CODE END LTDC_Init 0 */

  LTDC_LayerCfgTypeDef pLayerCfg1 = {0};
  LTDC_LayerCfgTypeDef pLayerCfg2 = {0};

  /* USER CODE BEGIN LTDC_Init 1 */

  /* USER CODE END LTDC_Init 1 */
  hltdc.Instance = LTDC;
  hltdc.Init.HSPolarity = LTDC_HSPOLARITY_AL;
  hltdc.Init.VSPolarity = LTDC_VSPOLARITY_AL;
  hltdc.Init.DEPolarity = LTDC_DEPOLARITY_AL;
  hltdc.Init.PCPolarity = LTDC_PCPOLARITY_IPC;
  hltdc.Init.HorizontalSync = 3;
  hltdc.Init.VerticalSync = 3;
  hltdc.Init.AccumulatedHBP = 7;
  hltdc.Init.AccumulatedVBP = 7;
  hltdc.Init.AccumulatedActiveW = 807;
  hltdc.Init.AccumulatedActiveH = 487;
  hltdc.Init.TotalWidth = 811;
  hltdc.Init.TotalHeigh = 491;
  hltdc.Init.Backcolor.Blue = 0;
  hltdc.Init.Backcolor.Green = 0;
  hltdc.Init.Backcolor.Red = 0;
  if (HAL_LTDC_Init(&hltdc) != HAL_OK)
  {
    Error_Handler();
  }

#if 1
  pLayerCfg1.WindowX0 = 0;
  pLayerCfg1.WindowX1 = 0;
  pLayerCfg1.WindowY0 = 0;
  pLayerCfg1.WindowY1 = 0;
#if (DISPLAY_BYTES_PER_PIXEL == 2)
  pLayerCfg1.PixelFormat = LTDC_PIXEL_FORMAT_RGB565;
#elif (DISPLAY_BYTES_PER_PIXEL == 3)
  pLayerCfg1.PixelFormat = LTDC_PIXEL_FORMAT_RGB888;
#elif (DISPLAY_BYTES_PER_PIXEL == 4)
  pLayerCfg1.PixelFormat = LTDC_PIXEL_FORMAT_ARGB8888;
#endif
  pLayerCfg1.Alpha = 0;
  pLayerCfg1.Alpha0 = 0;
  pLayerCfg1.BlendingFactor1 = LTDC_BLENDING_FACTOR1_CA;
  pLayerCfg1.BlendingFactor2 = LTDC_BLENDING_FACTOR2_CA;
  pLayerCfg1.FBStartAdress = (uint32_t)FrameBuffer[0];
  pLayerCfg1.ImageWidth = 0;
  pLayerCfg1.ImageHeight = 0;
  pLayerCfg1.Backcolor.Blue = 0;
  pLayerCfg1.Backcolor.Green = 0;
  pLayerCfg1.Backcolor.Red = 0;
  if (HAL_LTDC_ConfigLayer(&hltdc, &pLayerCfg1, LTDC_LAYER_1) != HAL_OK)
  {
    Error_Handler();
  }
  pLayerCfg2.WindowX0 = 0;
  pLayerCfg2.WindowX1 = 0;
  pLayerCfg2.WindowY0 = 0;
  pLayerCfg2.WindowY1 = 0;
#if (DISPLAY_BYTES_PER_PIXEL == 2)
  pLayerCfg2.PixelFormat = LTDC_PIXEL_FORMAT_RGB565;
#elif (DISPLAY_BYTES_PER_PIXEL == 3)
  pLayerCfg2.PixelFormat = LTDC_PIXEL_FORMAT_RGB888;
#elif (DISPLAY_BYTES_PER_PIXEL == 4)
  pLayerCfg2.PixelFormat = LTDC_PIXEL_FORMAT_ARGB8888;
#endif
  pLayerCfg2.Alpha = 0;
  pLayerCfg2.Alpha0 = 0;
  pLayerCfg2.BlendingFactor1 = LTDC_BLENDING_FACTOR1_CA;
  pLayerCfg2.BlendingFactor2 = LTDC_BLENDING_FACTOR2_CA;
  pLayerCfg2.FBStartAdress = (uint32_t)FrameBuffer[1];
  pLayerCfg2.ImageWidth = 0;
  pLayerCfg2.ImageHeight = 0;
  pLayerCfg2.Backcolor.Blue = 0;
  pLayerCfg2.Backcolor.Green = 0;
  pLayerCfg2.Backcolor.Red = 0;
  if (HAL_LTDC_ConfigLayer(&hltdc, &pLayerCfg2, LTDC_LAYER_2) != HAL_OK)
  {
    Error_Handler();
  }
#endif

  /* USER CODE BEGIN LTDC_Init 2 */

  /* USER CODE END LTDC_Init 2 */

}

/* USER CODE END 0 */

/**
  * @brief  Main program
  * @param  None
  * @retval None
  */
int main(void)
{
  /* USER CODE BEGIN 1 */
  SCB_InvalidateDCache();
  SCB_InvalidateICache();

  /* USER CODE END 1 */

  /* MPU Configuration--------------------------------------------------------*/
  MPU_Config();

  /* Enable the CPU Cache */

  /* Enable I-Cache-----------------------------------------------------------*/
  SCB_EnableICache();

  /* Enable D-Cache-----------------------------------------------------------*/
  SCB_EnableDCache();

  /* MCU Configuration--------------------------------------------------------*/

  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
//  SystemClock_Config();

  /* Configure the peripherals common clocks */
  PeriphCommonClock_Config();

  MX_USART1_UART_Init();

  printf("\nHello STM32N6\n");

//  MX_JPEG_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* USER CODE BEGIN SysInit */

  SystemIsolation_Config();

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  /* USER CODE BEGIN 2 */
//  MX_GPU2D_Init();
  BSP_LED_Init(LED_RED);
  BSP_LED_Init(LED_GREEN);
//  MX_JPEG_Init();
  MX_XSPI1_Init();
  MX_XSPI2_Init();
//  MX_EXTMEM_MANAGER_Init();
//  MX_EXTMEM_Init();

#if 1
  printf("Configure_APMemory\n");
  Map_APMemory();
#endif

  BSP_LCD_Init(0, LCD_ORIENTATION_LANDSCAPE);
//  MX_LTDC_Init_2();

  printf("Clear framebuffers\n");
  memset(FrameBuffer[0], 0, sizeof(FrameBuffer[0]));
  memset(FrameBuffer[1], 0, sizeof(FrameBuffer[1]));

  UTIL_LCD_SetFuncDriver(&LCD_Driver);

  UTIL_LCD_Clear(UTIL_LCD_COLOR_ST_BLUE_DARK);
#if 0
  // Font config
  UTIL_LCD_SetFont(&Font24);
  UTIL_LCD_SetBackColor(UTIL_LCD_COLOR_BLUE);
  UTIL_LCD_SetTextColor(UTIL_LCD_COLOR_ST_GRAY_LIGHT);

  uint32_t x_size;
  uint32_t y_size;

  printf("STM32N6-digits running!\n");

  printf("BSP_LCD_FillRect\n");
  BSP_LCD_GetXSize(0, &x_size);
  BSP_LCD_GetYSize(0, &y_size);
  BSP_LCD_FillRect(0, 0, 0, x_size, 45, UTIL_LCD_COLOR_BLUE);
//  SCB_CleanInvalidateDCache();
  UTIL_LCD_DisplayStringAt(0, 10, (uint8_t *)"STM32N6 Jack Test", CENTER_MODE);
  SCB_CleanInvalidateDCache();
#endif

#if 1
  printf("PSRAM RW Test\n");
  uint32_t *psram = (uint32_t*)XSPI1_BASE;
  psram[0] = 0x12345678;
  if (psram[0] == 0x12345678)
  {
    printf("PSRAM mapped OK!\n");
  }
  else
  {
    printf("PSRAM test failed.\n");
  }
#endif

  /* USER CODE BEGIN 2 */

#if 1
  printf("----------\n");
  printf("Accessing external memory ");
  *((uint32_t *) XSPI1_BASE) = 0x12345678;
  uint32_t data = *((uint32_t *) XSPI1_BASE);
  if (data == 0x12345678)
  {
    printf("PASSED!\n");
  }
  else
  {
    printf("FAILED!\n");
  }
  printf("----------\n");
//  uint32_t *ptr;
//  ptr = (uint32_t*)FrameBuffer[0];
//  ptr[96200] = 0xFFFFFFFF;
//  ptr[96201] = 0xFFFFFFFF;
//  ptr[96202] = 0xFFFFFFFF;
//  *((uint32_t *) XSPI1_BASE + 96200) = 0xFFFFFFFF;
//  *((uint32_t *) XSPI1_BASE + 96201) = 0xFFFFFFFF;
//  *((uint32_t *) XSPI1_BASE + 96202) = 0xFFFFFFFF;
#endif

#if 0
  uint32_t index = ((DISPLAY_SIZE_W * DISPLAY_SIZE_H / 2 + DISPLAY_SIZE_W / 2) * DISPLAY_BYTES_PER_PIXEL) / 4; // 96200
  for (uint32_t i = 0; i < 4; i++)
  {
    *((uint32_t *) XSPI1_BASE + index + i) = 0xFFFFFFFF;
  }
#endif

#if 0
  __IO uint8_t *mem_addr;
  uint16_t errorBuffer = 0;
  uint32_t index, index_K;

  /* Fill aTxBuffer */
  printf("Memory Fill Buffer\n");
  for (index_K = 0; index_K < 10; index_K++)
  {
    for (index = (index_K * KByte); index < ((index_K + 1) * KByte); index++)
    {
      aTxBuffer[index]=index + index_K;
    }
  }
  /* Writing Sequence ----------------------------------------------- */
  printf("Memory Writing Sequence\n");
  index_K=0;
  for (index_K = 0; index_K < 10; index_K++)
  {
    mem_addr = (uint8_t *)(XSPI1_BASE + (index_K * KByte));
    for (index = (index_K * KByte); index < ((index_K + 1) * KByte); index++)
    {
      *mem_addr = aTxBuffer[index];
      mem_addr++;
    }

    /* In memory-mapped mode, not possible to check if the memory is ready
    after the programming. So a delay corresponding to max page programming
    time is added */
    HAL_Delay(1);
  }

  /* Reading Sequence ----------------------------------------------- */
  printf("Memory Reading Sequence\n");

  /* Create fault */
//  aTxBuffer[512]=0x55;

  index_K = 0;
  for (index_K = 0; index_K < 2; index_K++)
  {
    mem_addr = (uint8_t *)(XSPI1_BASE + (index_K * KByte));
    for (index = (index_K * KByte); index < ((index_K + 1) * KByte); index++)
    {
      if (*mem_addr != aTxBuffer[index])
      {
        BSP_LED_On(LED_RED);
        errorBuffer++;
        break;
      }
      mem_addr++;
    }

    /* In memory-mapped mode, not possible to check if the memory is ready
    after the programming. So a delay corresponding to max page programming
    time is added */
//    HAL_Delay(1);
  }
  if (errorBuffer == 0)
  {
    /* Turn GREEN on */
    BSP_LED_Toggle(LED_GREEN);
    printf("Memory Compare PASSED!\n");
  }
  else
  {
    printf("Memory Compare FAILED!\n");
  }
#endif


  printf("Draw pixels\n");
  for (uint16_t y = 0; y < 40; y++)
  {
    for (uint16_t x = 0; x < 40; x++)
    {
      draw_pixel(x+100, y+80, 0xFF, 0, 0);
    }
  }
  for (uint16_t y = 0; y < 40; y++)
  {
    for (uint16_t x = 0; x < 40; x++)
    {
      draw_pixel(x+150, y+80, 0, 0xFF, 0);
    }
  }
  for (uint16_t y = 0; y < 40; y++)
  {
    for (uint16_t x = 0; x < 40; x++)
    {
      draw_pixel(x+200, y+80, 0, 0, 0xFF);
    }
  }
  printf("Done\n");

  SCB_CleanInvalidateDCache();
//  HAL_Delay(2000);

#if 0
  printf("Draw brot\n");
//  float cx = -1.0;
//  float cy = 0.75;
//  float scale = 8.0;
  float cx = 0.0; /* 0.5 moves 50% to the left */
  float cy = 0.0; /* -0.25 moves 25% to the bottom */
  float scale = 1.0;
  drawbrot(cx, cy, scale);
  printf("Done\n");
#else
  HAL_Delay(500);
#endif

#if 1
  /* GPU2D */
//  printf("MX_GPU2D_Init\n");
//  MX_GPU2D_Init();
#if 0
  printf("nema_components_init\n");
  nema_components_init();
  printf("Done\n");

  NemaGFX.fbo.w = DISPLAY_SIZE_W;
  NemaGFX.fbo.h = DISPLAY_SIZE_H;
  NemaGFX.fbo.stride = DISPLAY_STRIDE;
#if (DISPLAY_BYTES_PER_PIXEL == 2)
//  NemaGFX.fbo.format = NEMA_BGR565;
  NemaGFX.fbo.format = NEMA_RGB565;
#elif (DISPLAY_BYTES_PER_PIXEL == 3)
  NemaGFX.fbo.format = NEMA_BGR24;
//  NemaGFX.fbo.format = NEMA_BGRA8888;
//  NemaGFX.fbo.stride = 800*4;
#elif (DISPLAY_BYTES_PER_PIXEL == 4)
  NemaGFX.fbo.format = NEMA_BGRA8888;
#endif
#endif

  printf("nema_initialize\n");
  nema_initialize();
  printf("Done\n");

//  NemaGFX.fbo.format = NEMA_BGR565;
//  NemaGFX.fbo.stride = 800*2;

//  MX_LTDC_Reset_FrameBufferLayer2(1);

  printf("nema_calls...\n");

  /* Circle */

//  NemaGFX.fbos[buffer_pixel].bo = nema_select_framebuffer(buffer_pixel);
  NemaGFX.fbo.bo = nema_select_framebuffer(buffer_pixel);


  printf("nema_cl_create_sized\n");
  NemaGFX.cl = nema_cl_create_sized(8192);
  nema_cl_bind_circular(&NemaGFX.cl);

  printf("nema_bind_dst_tex\n");

//  nema_bind_dst_tex(NemaGFX.fbo.bo.base_phys, NemaGFX.fbo.w, NemaGFX.fbo.h, NemaGFX.fbo.format, NemaGFX.fbo.stride);
//  nema_bind_src_tex(NemaGFX.fbo.bo.base_phys, NemaGFX.fbo.w, NemaGFX.fbo.h, NemaGFX.fbo.format, NemaGFX.fbo.stride, NEMA_FILTER_PS);
#if (DISPLAY_BYTES_PER_PIXEL == 3)
  nema_bind_dst_tex(GFXMMU_VIRTUAL_BUFFER0_BASE, NemaGFX.fbo.w, NemaGFX.fbo.h, NEMA_RGBA8888, -1);
  nema_bind_src_tex(GFXMMU_VIRTUAL_BUFFER0_BASE, NemaGFX.fbo.w, NemaGFX.fbo.h, NEMA_RGBA8888, -1, NEMA_FILTER_PS);
#else
  nema_bind_dst_tex(NemaGFX.fbo.bo.base_phys, NemaGFX.fbo.w, NemaGFX.fbo.h, NemaGFX.fbo.format, NemaGFX.fbo.stride);
//  nema_bind_dst_tex(NemaGFX.fbo.bo.base_phys, NemaGFX.fbo.w, NemaGFX.fbo.h, NemaGFX.fbo.format, -1);
  nema_bind_src_tex(NemaGFX.fbo.bo.base_phys, NemaGFX.fbo.w, NemaGFX.fbo.h, NemaGFX.fbo.format, NemaGFX.fbo.stride, NEMA_FILTER_PS);
//  nema_bind_src2_tex(NemaGFX.fbo.bo.base_phys, NemaGFX.fbo.w, NemaGFX.fbo.h, NemaGFX.fbo.format, NemaGFX.fbo.stride, NEMA_FILTER_BL);
#endif

  printf("nema_set_clip\n");
  nema_set_clip(0, 0, DISPLAY_SIZE_W, DISPLAY_SIZE_H);

//  printf("nema_enable_depth\n");
//  nema_enable_depth(0);
//  printf("nema_debug_overdraws\n");
//  nema_debug_overdraws(0);

//  nema_set_const_color(0xFF0000FF);
//  nema_set_src_color_key(0xFF0000FF);
//  nema_set_dst_color_key(0xFF0000FF);
//  nema_set_recolor_color(0xFF0000FF);

//  nema_set_blend_fill(NEMA_BL_SIMPLE);
  nema_set_blend_fill(NEMA_BL_SRC_OVER);
//  nema_set_blend_fill(0x00000000);
//  nema_set_blend_blit(NEMA_BL_SRC_OVER);
//  nema_blending_mode(nema_blend_factor_t src, nema_blend_factor_t dst, nema_blend_op_t ops);

//  nema_blending_mode(NEMA_BF_DESTCOLOR, NEMA_BF_INVSRCALPHA, NEMA_BLOP_SRC_PREMULT);
//  nema_set_blend_blit(nema_blending_mode(NEMA_BF_ONE, NEMA_BF_INVSRCALPHA, NEMA_BLOP_SRC_PREMULT));
//  nema_set_blend_blit(nema_blending_mode(NEMA_BF_SRCALPHA, NEMA_BF_INVSRCALPHA, NEMA_BLOP_MODULATE_A));
  nema_blending_mode(NEMA_BF_SRCALPHA, NEMA_BF_INVSRCALPHA, NEMA_BLOP_MODULATE_A);

  printf("nema_vg_paint_create\n");

  NemaGFX.paint = nema_vg_paint_create();
  nema_vg_paint_clear(NemaGFX.paint);

  nema_mat3x3_load_identity(NemaGFX.m);
  nema_mat3x3_translate(NemaGFX.m, 0.0, 0.0);
  nema_mat3x3_rotate(NemaGFX.m, 0.0);
  nema_mat3x3_scale(NemaGFX.m, 1.0, 1.0);

  printf("nema_vg_paint_set_type\n");

  nema_vg_paint_set_type(NemaGFX.paint, NEMA_VG_PAINT_COLOR);
  nema_vg_paint_set_opacity(NemaGFX.paint, 1.0);
  nema_vg_paint_set_paint_color(NemaGFX.paint, nema_rgba(0xFF, 0x00, 0xFF, 0xFF));
  nema_vg_stroke_set_width(15.0);

//  nema_vg_set_fill_rule(NEMA_VG_FILL_EVEN_ODD);
  nema_vg_set_blend(NEMA_BL_SRC_OVER | NEMA_BLOP_SRC_PREMULT);
//  nema_vg_set_blend(NEMA_BL_SRC_OVER); /* No sharp rectangle! */
//  nema_vg_set_blend(NEMA_BL_SRC_OVER | NEMA_BLOP_RECOLOR); /* No sharp rectangle! */
//  nema_vg_set_blend(NEMA_BL_SRC_OVER | NEMA_BLOP_STENCIL_XY);
//  nema_vg_set_blend(NEMA_BL_SRC_OVER | NEMA_BLOP_NO_USE_ROPBL);
//  nema_vg_set_blend(NEMA_BL_SRC_OVER | NEMA_BLOP_MODULATE_RGB); /* No sharp rectangle! */
//  nema_vg_set_blend(NEMA_BL_SRC_OVER | NEMA_BLOP_SRC_CKEY);
//  nema_vg_set_blend(NEMA_BL_SRC_OVER| NEMA_BLOP_SRC_PREMULT | NEMA_BLOP_SRC_CKEY);
//  nema_vg_set_blend(nema_blending_mode(NEMA_BF_SRCALPHA, NEMA_BF_INVSRCALPHA, NEMA_BLOP_MODULATE_A));
//  nema_vg_set_blend(nema_blending_mode(NEMA_BF_SRCALPHA, NEMA_BF_INVSRCALPHA, NEMA_BLOP_MODULATE_RGB | NEMA_BLOP_MODULATE_A));  /* Takes A, non-AA */

//  nema_set_blend_fill_compose(NEMA_BL_SRC_OVER);

#if 1
  printf("nema_enable_aa_flags\n");
  nema_enable_aa_flags(1);
  nema_enable_aa(1, 1, 1, 1);
#endif

#if 1
  /* This is required to get well rounded corners and avoid displaying a 45 degrees rotated square! */
  printf("nema_vg_set_quality\n");
  nema_vg_set_quality(NEMA_VG_QUALITY_MAXIMUM);
#endif

  nema_vg_set_fill_rule(NEMA_VG_FILL_NON_ZERO);

  printf("Erase the screen\n");
  nema_vg_paint_set_paint_color(NemaGFX.paint, nema_rgba(0x00, 0x00, 0x00, 0xFF)); // Black
  nema_vg_draw_rect(0, 0, 800, 480, NemaGFX.m, NemaGFX.paint);

  nema_vg_set_fill_rule(NEMA_VG_STROKE);
  nema_vg_paint_set_paint_color(NemaGFX.paint, nema_rgba(0xFF, 0x00, 0xFF, 0xFF));

#if 0
  printf("nema_vg_draw_rect\n");
  nema_vg_draw_rect(80, 140, 200, 200, NemaGFX.m, NemaGFX.paint);
#endif

#if 0
  printf("nema_vg_draw_circle\n");
  nema_vg_draw_circle(400, 240, 100, NemaGFX.m, NemaGFX.paint);
#endif

#if 1
  printf("nema_vg_draw_rounded_rect\n");
  nema_vg_draw_rounded_rect(520, 140, 200, 200, 40, 40, NemaGFX.m, NemaGFX.paint);
#endif

  printf("nema_cl_unbind\n");
  nema_cl_unbind();
  printf("nema_cl_submit\n");
  nema_cl_submit(&NemaGFX.cl);
  printf("nema_cl_wait\n");
  nema_cl_wait(&NemaGFX.cl);
  printf("nema_cl_destroy\n");
  nema_cl_destroy(&NemaGFX.cl);

  printf("nema_vg_paint_destroy\n");
  nema_vg_paint_destroy(NemaGFX.paint);

  printf("Done\n");

//  HAL_Delay(5000);
//  SCB_CleanInvalidateDCache();

#endif

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  printf("Entering mainloop\n");
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
    BSP_LED_Toggle(LED_RED);
    BSP_LED_Toggle(LED_GREEN);
    //HAL_GPIO_TogglePin(LED1_GPIO_Port, LED1_Pin);
    HAL_Delay(100);
  }
  /* USER CODE END 3 */
}
/* USER CODE BEGIN CLK 1 */
/* USER CODE END CLK 1 */

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the System Power Supply
  */
  if (HAL_PWREx_ConfigSupply(PWR_EXTERNAL_SOURCE_SUPPLY) != HAL_OK)
  {
    Error_Handler();
  }

  /* Enable HSI */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSIDiv = RCC_HSI_DIV1;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL1.PLLState = RCC_PLL_NONE;
  RCC_OscInitStruct.PLL2.PLLState = RCC_PLL_NONE;
  RCC_OscInitStruct.PLL3.PLLState = RCC_PLL_NONE;
  RCC_OscInitStruct.PLL4.PLLState = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /* Wait HSE stabilization time before its selection as PLL source. */
  HAL_Delay(HSE_STARTUP_TIMEOUT);

  /** Get current CPU/System buses clocks configuration and if necessary switch
 to intermediate HSI clock to ensure target clock can be set
  */
  HAL_RCC_GetClockConfig(&RCC_ClkInitStruct);
  if ((RCC_ClkInitStruct.CPUCLKSource == RCC_CPUCLKSOURCE_IC1) ||
     (RCC_ClkInitStruct.SYSCLKSource == RCC_SYSCLKSOURCE_IC2_IC6_IC11))
  {
    RCC_ClkInitStruct.ClockType = (RCC_CLOCKTYPE_CPUCLK | RCC_CLOCKTYPE_SYSCLK);
    RCC_ClkInitStruct.CPUCLKSource = RCC_CPUCLKSOURCE_HSI;
    RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
    if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct) != HAL_OK)
    {
      /* Initialization Error */
      Error_Handler();
    }
  }

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL1.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL1.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL1.PLLM = 4;
  RCC_OscInitStruct.PLL1.PLLN = 100;
  RCC_OscInitStruct.PLL1.PLLFractional = 0;
  RCC_OscInitStruct.PLL1.PLLP1 = 1;
  RCC_OscInitStruct.PLL1.PLLP2 = 1;
  RCC_OscInitStruct.PLL2.PLLState = RCC_PLL_NONE;
  RCC_OscInitStruct.PLL3.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL3.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL3.PLLM = 1;
  RCC_OscInitStruct.PLL3.PLLN = 25;
  RCC_OscInitStruct.PLL3.PLLFractional = 0;
  RCC_OscInitStruct.PLL3.PLLP1 = 1;
  RCC_OscInitStruct.PLL3.PLLP2 = 1;
  RCC_OscInitStruct.PLL4.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL4.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL4.PLLM = 3;
  RCC_OscInitStruct.PLL4.PLLN = 250;
  RCC_OscInitStruct.PLL4.PLLFractional = 0;
  RCC_OscInitStruct.PLL4.PLLP1 = 1;
  RCC_OscInitStruct.PLL4.PLLP2 = 1;

  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_CPUCLK|RCC_CLOCKTYPE_HCLK
                              |RCC_CLOCKTYPE_SYSCLK|RCC_CLOCKTYPE_PCLK1
                              |RCC_CLOCKTYPE_PCLK2|RCC_CLOCKTYPE_PCLK5
                              |RCC_CLOCKTYPE_PCLK4;
  RCC_ClkInitStruct.CPUCLKSource = RCC_CPUCLKSOURCE_IC1;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_IC2_IC6_IC11;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_APB1_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_APB2_DIV1;
  RCC_ClkInitStruct.APB4CLKDivider = RCC_APB4_DIV1;
  RCC_ClkInitStruct.APB5CLKDivider = RCC_APB5_DIV1;
  RCC_ClkInitStruct.IC1Selection.ClockSelection = RCC_ICCLKSOURCE_PLL1;
  RCC_ClkInitStruct.IC1Selection.ClockDivider = 2;
  RCC_ClkInitStruct.IC2Selection.ClockSelection = RCC_ICCLKSOURCE_PLL1;
  RCC_ClkInitStruct.IC2Selection.ClockDivider = 4;
  RCC_ClkInitStruct.IC6Selection.ClockSelection = RCC_ICCLKSOURCE_PLL4;
  RCC_ClkInitStruct.IC6Selection.ClockDivider = 2;
  RCC_ClkInitStruct.IC11Selection.ClockSelection = RCC_ICCLKSOURCE_PLL1;
  RCC_ClkInitStruct.IC11Selection.ClockDivider = 2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief Peripherals Common Clock Configuration
  * @retval None
  */
void PeriphCommonClock_Config(void)
{
  RCC_PeriphCLKInitTypeDef PeriphClkInitStruct = {0};

  /** Initializes the peripherals clock
  */
  PeriphClkInitStruct.PeriphClockSelection = RCC_PERIPHCLK_TIM;
  PeriphClkInitStruct.TIMPresSelection = RCC_TIMPRES_DIV1;
  if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInitStruct) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief RIF Initialization Function
  * @param None
  * @retval None
  */
static void SystemIsolation_Config(void)
{

/* USER CODE BEGIN RIF_Init 0 */
  /* Place in secure main.c */
//  NVIC->ITNS[(uint32_t)LTDC_IRQn >> 5] |= 1UL << ((uint32_t)LTDC_IRQn & 31);

/* USER CODE END RIF_Init 0 */

  /* Update the RIF config for the used peripherals */

  /* Set all required IPs as secure privileged */
  __HAL_RCC_RIFSC_CLK_ENABLE();

  RIMC_MasterConfig_t RIMC_master = {0};
  RIMC_master.MasterCID = RIF_CID_1;
  RIMC_master.SecPriv = RIF_ATTRIBUTE_SEC | RIF_ATTRIBUTE_PRIV;
  uint32_t SecPriv = GPIO_PIN_SEC | GPIO_PIN_NPRIV;

  /*RIMC configuration*/
  HAL_RIF_RIMC_ConfigMasterAttributes(RIF_MASTER_INDEX_DMA2D, &RIMC_master);
  HAL_RIF_RIMC_ConfigMasterAttributes(RIF_MASTER_INDEX_GPU2D, &RIMC_master);
  HAL_RIF_RIMC_ConfigMasterAttributes(RIF_MASTER_INDEX_LTDC1, &RIMC_master);
  HAL_RIF_RIMC_ConfigMasterAttributes(RIF_MASTER_INDEX_LTDC2, &RIMC_master);

  /*RISUP configuration*/
  HAL_RIF_RISC_SetSlaveSecureAttributes(RIF_RISC_PERIPH_INDEX_I2C1 , RIMC_master.SecPriv);
  HAL_RIF_RISC_SetSlaveSecureAttributes(RIF_RISC_PERIPH_INDEX_DMA2D, RIMC_master.SecPriv);
  HAL_RIF_RISC_SetSlaveSecureAttributes(RIF_RISC_PERIPH_INDEX_GPU2D, RIMC_master.SecPriv);
  HAL_RIF_RISC_SetSlaveSecureAttributes(RIF_RISC_PERIPH_INDEX_LTDC, RIMC_master.SecPriv);
  HAL_RIF_RISC_SetSlaveSecureAttributes(RIF_RISC_PERIPH_INDEX_LTDCL1, RIMC_master.SecPriv);
  HAL_RIF_RISC_SetSlaveSecureAttributes(RIF_RISC_PERIPH_INDEX_LTDCL2, RIMC_master.SecPriv);
  HAL_RIF_RISC_SetSlaveSecureAttributes(RIF_RISC_PERIPH_INDEX_JPEG, RIMC_master.SecPriv);
  HAL_RIF_RISC_SetSlaveSecureAttributes(RIF_RISC_PERIPH_INDEX_USART1, RIMC_master.SecPriv);

  /* RIF-Aware IPs Config */

  /* set up GPIO configuration */
  HAL_GPIO_ConfigPinAttributes(GPIOA, GPIO_PIN_0, SecPriv);
  HAL_GPIO_ConfigPinAttributes(GPIOA, GPIO_PIN_1, SecPriv);
  HAL_GPIO_ConfigPinAttributes(GPIOA, GPIO_PIN_2, SecPriv);
  HAL_GPIO_ConfigPinAttributes(GPIOA, GPIO_PIN_7, SecPriv);
  HAL_GPIO_ConfigPinAttributes(GPIOA, GPIO_PIN_8, SecPriv);
  HAL_GPIO_ConfigPinAttributes(GPIOA, GPIO_PIN_15, SecPriv);
  HAL_GPIO_ConfigPinAttributes(GPIOB, GPIO_PIN_2, SecPriv);
  HAL_GPIO_ConfigPinAttributes(GPIOB, GPIO_PIN_4, SecPriv);
  HAL_GPIO_ConfigPinAttributes(GPIOB, GPIO_PIN_11, SecPriv);
  HAL_GPIO_ConfigPinAttributes(GPIOB, GPIO_PIN_12, SecPriv);
  HAL_GPIO_ConfigPinAttributes(GPIOB, GPIO_PIN_13, SecPriv);
  HAL_GPIO_ConfigPinAttributes(GPIOB, GPIO_PIN_14, SecPriv);
  HAL_GPIO_ConfigPinAttributes(GPIOB, GPIO_PIN_15, SecPriv);
  HAL_GPIO_ConfigPinAttributes(GPIOC, GPIO_PIN_10, SecPriv);
  HAL_GPIO_ConfigPinAttributes(GPIOC, GPIO_PIN_11, SecPriv);
  HAL_GPIO_ConfigPinAttributes(GPIOC, GPIO_PIN_12, SecPriv);
  HAL_GPIO_ConfigPinAttributes(GPIOC, GPIO_PIN_13, SecPriv);
  HAL_GPIO_ConfigPinAttributes(GPIOD, GPIO_PIN_8, SecPriv);
  HAL_GPIO_ConfigPinAttributes(GPIOD, GPIO_PIN_9, SecPriv);
  HAL_GPIO_ConfigPinAttributes(GPIOD, GPIO_PIN_15, SecPriv);
  HAL_GPIO_ConfigPinAttributes(GPIOE, GPIO_PIN_5, SecPriv);
  HAL_GPIO_ConfigPinAttributes(GPIOE, GPIO_PIN_6, SecPriv);
  HAL_GPIO_ConfigPinAttributes(GPIOE, GPIO_PIN_11, SecPriv);
  HAL_GPIO_ConfigPinAttributes(GPIOG, GPIO_PIN_0, SecPriv);
  HAL_GPIO_ConfigPinAttributes(GPIOG, GPIO_PIN_1, SecPriv);
  HAL_GPIO_ConfigPinAttributes(GPIOG, GPIO_PIN_6, SecPriv);
  HAL_GPIO_ConfigPinAttributes(GPIOG, GPIO_PIN_8, SecPriv);
  HAL_GPIO_ConfigPinAttributes(GPIOG, GPIO_PIN_11, SecPriv);
  HAL_GPIO_ConfigPinAttributes(GPIOG, GPIO_PIN_12, SecPriv);
  HAL_GPIO_ConfigPinAttributes(GPIOG, GPIO_PIN_13, SecPriv);
  HAL_GPIO_ConfigPinAttributes(GPIOG, GPIO_PIN_15, SecPriv);
  HAL_GPIO_ConfigPinAttributes(GPIOH, GPIO_PIN_2, SecPriv);
  HAL_GPIO_ConfigPinAttributes(GPIOH, GPIO_PIN_3, SecPriv);
  HAL_GPIO_ConfigPinAttributes(GPIOH, GPIO_PIN_4, SecPriv);
  HAL_GPIO_ConfigPinAttributes(GPIOH, GPIO_PIN_6, SecPriv);
  HAL_GPIO_ConfigPinAttributes(GPION, GPIO_PIN_0, SecPriv);
  HAL_GPIO_ConfigPinAttributes(GPION, GPIO_PIN_1, SecPriv);
  HAL_GPIO_ConfigPinAttributes(GPION, GPIO_PIN_2, SecPriv);
  HAL_GPIO_ConfigPinAttributes(GPION, GPIO_PIN_3, SecPriv);
  HAL_GPIO_ConfigPinAttributes(GPION, GPIO_PIN_4, SecPriv);
  HAL_GPIO_ConfigPinAttributes(GPION, GPIO_PIN_5, SecPriv);
  HAL_GPIO_ConfigPinAttributes(GPION, GPIO_PIN_6, SecPriv);
  HAL_GPIO_ConfigPinAttributes(GPION, GPIO_PIN_8, SecPriv);
  HAL_GPIO_ConfigPinAttributes(GPION, GPIO_PIN_9, SecPriv);
  HAL_GPIO_ConfigPinAttributes(GPION, GPIO_PIN_10, SecPriv);
  HAL_GPIO_ConfigPinAttributes(GPION, GPIO_PIN_11, SecPriv);
  HAL_GPIO_ConfigPinAttributes(GPIOO, GPIO_PIN_0, SecPriv);
  HAL_GPIO_ConfigPinAttributes(GPIOO, GPIO_PIN_1, SecPriv);
  HAL_GPIO_ConfigPinAttributes(GPIOO, GPIO_PIN_2, SecPriv);
  HAL_GPIO_ConfigPinAttributes(GPIOO, GPIO_PIN_3, SecPriv);
  HAL_GPIO_ConfigPinAttributes(GPIOO, GPIO_PIN_4, SecPriv);
  HAL_GPIO_ConfigPinAttributes(GPIOP, GPIO_PIN_0, SecPriv);
  HAL_GPIO_ConfigPinAttributes(GPIOP, GPIO_PIN_1, SecPriv);
  HAL_GPIO_ConfigPinAttributes(GPIOP, GPIO_PIN_2, SecPriv);
  HAL_GPIO_ConfigPinAttributes(GPIOP, GPIO_PIN_3, SecPriv);
  HAL_GPIO_ConfigPinAttributes(GPIOP, GPIO_PIN_4, SecPriv);
  HAL_GPIO_ConfigPinAttributes(GPIOP, GPIO_PIN_5, SecPriv);
  HAL_GPIO_ConfigPinAttributes(GPIOP, GPIO_PIN_6, SecPriv);
  HAL_GPIO_ConfigPinAttributes(GPIOP, GPIO_PIN_7, SecPriv);
  HAL_GPIO_ConfigPinAttributes(GPIOP, GPIO_PIN_8, SecPriv);
  HAL_GPIO_ConfigPinAttributes(GPIOP, GPIO_PIN_9, SecPriv);
  HAL_GPIO_ConfigPinAttributes(GPIOP, GPIO_PIN_10, SecPriv);
  HAL_GPIO_ConfigPinAttributes(GPIOP, GPIO_PIN_11, SecPriv);
  HAL_GPIO_ConfigPinAttributes(GPIOP, GPIO_PIN_12, SecPriv);
  HAL_GPIO_ConfigPinAttributes(GPIOP, GPIO_PIN_13, SecPriv);
  HAL_GPIO_ConfigPinAttributes(GPIOP, GPIO_PIN_14, SecPriv);
  HAL_GPIO_ConfigPinAttributes(GPIOP, GPIO_PIN_15, SecPriv);
  HAL_GPIO_ConfigPinAttributes(GPIOQ, GPIO_PIN_3, SecPriv);
  HAL_GPIO_ConfigPinAttributes(GPIOQ, GPIO_PIN_6, SecPriv);

/* USER CODE BEGIN RIF_Init 1 */

/* USER CODE END RIF_Init 1 */
/* USER CODE BEGIN RIF_Init 2 */

/* USER CODE END RIF_Init 2 */

}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

 /* MPU Configuration */

static void MPU_Config(void)
{
  /*
   * XSPI2 0x70000000 128MB FLASH (1-Gbit   Octo-SPI)
   * XSPI1 0x90000000  32MB PSRAM (256-Mbit Hexadeca-SPI)
   */
  MPU_Region_InitTypeDef default_config = {0};
  MPU_Attributes_InitTypeDef attr_config = {0};
  uint32_t primask_bit = __get_PRIMASK();
  __disable_irq();

  /* disable the MPU */
  HAL_MPU_Disable();

  /* create an attribute configuration for the MPU */
  attr_config.Attributes = INNER_OUTER(MPU_WRITE_BACK | MPU_NON_TRANSIENT | MPU_RW_ALLOCATE);
  attr_config.Number = MPU_ATTRIBUTES_NUMBER0;

  HAL_MPU_ConfigMemoryAttributes(&attr_config);

  /* Create a region associated with memory address 0x70000000 */
  /*Normal memory type, code execution allowed */
  default_config.Number = MPU_REGION_NUMBER0;
  default_config.Enable = MPU_REGION_ENABLE;
  default_config.BaseAddress = XSPI2_BASE; /* FLASH 128MB 0x70000000 */
  default_config.LimitAddress = XSPI2_BASE + 0x08000000-1;
  default_config.DisableExec = MPU_INSTRUCTION_ACCESS_ENABLE;
  default_config.AccessPermission = MPU_REGION_ALL_RO;
  default_config.IsShareable = MPU_ACCESS_NOT_SHAREABLE;
  default_config.AttributesIndex = MPU_ATTRIBUTES_NUMBER0;
  HAL_MPU_ConfigRegion(&default_config);

  /* Ensure the FSBL enables MPU access for the PSRAM region before mapping it: */
  default_config.Number = MPU_REGION_NUMBER1;
  default_config.Enable = MPU_REGION_ENABLE;
  default_config.BaseAddress = XSPI1_BASE; /* PSRAM 32MB 0x90000000 */
  default_config.LimitAddress = XSPI1_BASE + 0x02000000-1;
  default_config.DisableExec = MPU_INSTRUCTION_ACCESS_DISABLE;
  default_config.AccessPermission = MPU_REGION_ALL_RW;
  default_config.IsShareable = MPU_ACCESS_INNER_SHAREABLE | MPU_ACCESS_OUTER_SHAREABLE;
  default_config.AttributesIndex = MPU_ATTRIBUTES_NUMBER0;
  HAL_MPU_ConfigRegion(&default_config);

  /* enable the MPU */
  HAL_MPU_Enable(MPU_PRIVILEGED_DEFAULT);

  /* Exit critical section to lock the system and avoid any issue around MPU mechanism */
  __set_PRIMASK(primask_bit);
}

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
//  __disable_irq();
  while(1)
  {
    HAL_GPIO_TogglePin(LED1_GPIO_Port, LED1_Pin);
    HAL_GPIO_TogglePin(LED2_GPIO_Port, LED2_Pin);
//    for (volatile uint32_t i = 0; i < 1000000; i++);
    HAL_Delay(200);
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */

  /* Infinite loop */
  while (1)
  {
  }
}
#endif /* USE_FULL_ASSERT */
