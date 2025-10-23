/**
 * Filename        : nema_initialize.h
 */

/* Define to prevent recursive inclusion ------------------------------------ */

#ifndef __NEMA_VARS_H__
#define __NEMA_VARS_H__

/* Includes ----------------------------------------------------------------- */

#include <nema_cmdlist.h>
#include <nema_matrix3x3.h>
#include <nema_matrix4x4.h>
#include <nema_vg_context.h>

/* C++ detection */
#ifdef __cplusplus
extern "C"
{
#endif /* __cplusplus */

/* Enums -------------------------------------------------------------------- */

/**
 * Enumeration of the framebuffer number
 */
typedef enum
{
  DISPLAY_FRAMEBUFFER_NUMBER_0,
  DISPLAY_FRAMEBUFFER_NUMBER_1,
  DISPLAY_FRAMEBUFFER_NUMBER_2
} Display_Framebuffer_Number_t;

/* Type definitions --------------------------------------------------------- */

typedef struct
{
  img_obj_t                     fbo;
  img_obj_t                     fbos[DISPLAY_NO_OF_FRAMEBUFFERS];
  nema_cmdlist_t                cl;
  NEMA_VG_PAINT_HANDLE          paint;
  NEMA_VG_PATH_HANDLE           path;
  NEMA_VG_GRAD_HANDLE           gradient;
  nema_matrix3x3_t              m;
  nema_matrix3x3_t              m_paint;
  nema_matrix3x3_t              m_path;
  nema_matrix4x4_t              m4x4;
  nema_matrix4x4_t              m4x4_paint;
  nema_matrix4x4_t              m4x4_path;
} Display_NemaGFX_t;

extern Display_NemaGFX_t NemaGFX;

/* Function declarations ---------------------------------------------------- */

/**
 * @brief      Initialize NemaGFX
 * @param[in]  None
 * @return     None
 */
void nema_initialize(void);

/* C++ detection */
#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* __NEMA_VARS_H__ */

/* End of File -------------------------------------------------------------- */
