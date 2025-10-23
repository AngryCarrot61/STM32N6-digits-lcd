/**
 * Filename        : nema_initialize.c
 */

/* Includes ----------------------------------------------------------------- */

#include "nema_initialize.h"
#include "gpu2d.h"

/* Global variables --------------------------------------------------------- */

Display_NemaGFX_t NemaGFX;

/* Function implementations ------------------------------------------------- */

/**
 * @brief      Initialize NemaGFX
 * @param[in]  None
 * @return     None
 */
void nema_initialize(void)
{
  /* Initialize GPU2D */
  hgpu2d.Instance = GPU2D;
  HAL_GPU2D_Init(&hgpu2d);

  nema_components_init();

  NemaGFX.fbo.w = DISPLAY_SIZE_W;
  NemaGFX.fbo.h = DISPLAY_SIZE_H;
  NemaGFX.fbo.stride = DISPLAY_STRIDE;
#if (DISPLAY_BYTES_PER_PIXEL == 2)
#if (NEMA_COLOR == NEMA_COLOR_ORDER_RGB)
  NemaGFX.fbo.format = NEMA_RGB565;
#else
  NemaGFX.fbo.format = NEMA_BGR565;
#endif
#elif (DISPLAY_BYTES_PER_PIXEL == 3)
#if (NEMA_COLOR == NEMA_COLOR_ORDER_RGB)
  NemaGFX.fbo.format = NEMA_RGB24;
#else
  NemaGFX.fbo.format = NEMA_BGR24;
#endif
#elif (DISPLAY_BYTES_PER_PIXEL == 4)
  NemaGFX.fbo.format = NEMA_BGRA8888;
#endif

  NemaGFX.fbo.bo = nema_select_framebuffer(NEMA_FRAMEBUFFER_NUMBER_0);
}

/* End of File -------------------------------------------------------------- */
