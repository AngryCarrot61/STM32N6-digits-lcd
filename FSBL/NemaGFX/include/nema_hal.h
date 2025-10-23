/*
 * File            : nema_hal.h
 * Function        : Part of the NemaGFX library for STM32
 * Modified        : 13-09-2025
 */

#ifndef __NEMA_HAL_H__
#define __NEMA_HAL_H__

/* Includes ----------------------------------------------------------------- */

#include "nema_sys_defs.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Defines ------------------------------------------------------------------ */

#if defined(STM32H7S7xx) || defined(STM32N647xx) || defined(STM32N657xx)
#define DISPLAY_SIZE_W                800
#define DISPLAY_SIZE_H                480
#define DISPLAY_BYTES_PER_PIXEL       2
#define DISPLAY_STRIDE                (DISPLAY_SIZE_W * DISPLAY_BYTES_PER_PIXEL)
#define DISPLAY_FRAMEBUFFER_SIZE      (DISPLAY_SIZE_W * DISPLAY_SIZE_H * DISPLAY_BYTES_PER_PIXEL)
#define DISPLAY_NO_OF_FRAMEBUFFERS    4
#define DISPLAY_GFXMMU_USED           0
#define NEMA_CACHED_MEMORY            0

/* Memory Pool IDs */
#define FB_MEM_POOL_ID 1
#define STENCIL_MEM_POOL_ID 2
#define ASSET_MEM_POOL_ID 3

/* Global variables --------------------------------------------------------- */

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

typedef struct {
  union {
    struct
    {
      /* Little-endian */
      /* LSB */
      uint8_t A; /* [7:0] */
      uint8_t B; /* [15:8] */
      uint8_t G; /* [23:16] */
      uint8_t R; /* [31:24] */
      /* MSB */
    };
    struct {
      /* Little-endian */
      uint32_t Uint32;
    };
  };
} Display_Color_RGB_24_t;

typedef struct {
  union {
    struct
    {
      /* Little-endian */
      /* LSB */
      uint8_t A; /* [7:0] */
      uint8_t B; /* [15:8] */
      uint8_t G; /* [23:16] */
      uint8_t R; /* [31:24] */
      /* MSB */
    };
    struct {
      /* Little-endian */
      uint32_t Uint32;
    };
  };
} Display_Color_RGBA_32_t;

/* NemaGFX frame buffer memory 0x90000000 */
//extern uint8_t FrameBuffer[DISPLAY_NO_OF_FRAMEBUFFERS][DISPLAY_FRAMEBUFFER_SIZE] __attribute__((section("Nemagfx_Framebuffer")));
//extern Color_RGB888_t FrameBuffer[DISPLAY_NO_OF_FRAMEBUFFERS][DISPLAY_SIZE_H][DISPLAY_SIZE_W] __attribute__((section("Nemagfx_Framebuffer")));
#if (DISPLAY_BYTES_PER_PIXEL == 2)
extern Color_RGB565_t FrameBuffer[DISPLAY_NO_OF_FRAMEBUFFERS][DISPLAY_SIZE_H][DISPLAY_SIZE_W] __attribute__((section("Nemagfx_Framebuffer")));
#elif (DISPLAY_BYTES_PER_PIXEL == 3)
extern Color_RGB888_t FrameBuffer[DISPLAY_NO_OF_FRAMEBUFFERS][DISPLAY_SIZE_H][DISPLAY_SIZE_W] __attribute__((section("Nemagfx_Framebuffer")));
#elif (DISPLAY_BYTES_PER_PIXEL == 4)
extern Color_RGBA8888_t FrameBuffer[DISPLAY_NO_OF_FRAMEBUFFERS][DISPLAY_SIZE_H][DISPLAY_SIZE_W] __attribute__((section("Nemagfx_Framebuffer")));
#endif

/* NemaGFX stencil buffer memory 0x90000000 */
extern uint8_t StencilBuffer[DISPLAY_FRAMEBUFFER_SIZE + 0x100] __attribute__((section("Nemagfx_Framebuffer")));

//extern NemaGFX_hal_t NemaGFX_hal __attribute__((section("Nemagfx_Memory_Pool_Buffer_RAM_CMD")));

#endif /* STM32H7S7xx */

/* Type definitions --------------------------------------------------------- */

typedef struct nema_buffer_t_
{
  int           size;                 /**< Size of buffer */
  int           fd;                   /**< File Descriptor of buffer */
  void         *base_virt;            /**< Virtual address of buffer */
  uintptr_t     base_phys;            /**< Physical address of buffer */
} nema_buffer_t;

#if defined(STM32H7S7xx)
  extern nema_buffer_t stencil_bo;
#endif

/* Private */
typedef struct nema_ringbuffer_t_
{
  nema_buffer_t bo;
  int           offset;               /**< Number of 32-bit entries */
  int           last_submission_id;
} nema_ringbuffer_t;

/* Function declarations ---------------------------------------------------- */

/** \brief Initialize system. Implementor defined. Called in nema_init()
 *
 * \param void
 * \return 0 if no errors occurred
 * \see nema_init()
 *
 */
int32_t nema_sys_init(void);

void nema_components_init();

/** \brief Read Hardware register
 *
 * \param reg Register to read
 * \return Value read from the register
 * \see nema_reg_write
 *
 */
uint32_t nema_reg_read(uint32_t reg);

/** \brief Write Hardware Register
 *
 * \param reg Register to write
 * \param value Value to be written
 * \return void()
 * \see nema_reg_read()
 *
 */
void nema_reg_write(uint32_t reg, uint32_t value);

/** \brief Initialize stencil buffer.
 *
 * \param void
 * \return void
 *
 */
void nema_stencil_init(void);

/** \brief Initialize frame buffers.
 *
 * \param void
 * \return void
 *
 */
void nema_init_framebuffers(void);

/** \brief Wait for interrupt from the GPU
 *
 * \param void
 * \return 0 on success
 *
 */
int nema_wait_irq(void);

/** \brief Wait for a Command List to finish
 *
 * \param cl_id Command List ID
 * \return 0 on success
 *
 */
int nema_wait_irq_cl(int cl_id);

/** \brief Wait for a Breakpoint
 *
 * \param cl_id Breakpoint ID
 * \return 0 on success
 *
 */
int nema_wait_irq_brk(int brk_id);

/** \brief Free memory previously allocated with nema_host_malloc()
 *
 * \param ptr Pointer to allocated memory (virtual)
 * \return void
 * \see nema_host_malloc()
 *
 */
void  nema_host_free(void *ptr );

/** \brief Allocate memory for CPU to use (typically, standard malloc() is called)
 *
 * \param size Size in bytes
 * \return Pointer to allocated memory (virtual)
 * \see nema_host_free()
 *
 */
void *nema_host_malloc(size_t size);

/** \brief Create memory buffer
 *
 * \param size Size of buffer in bytes
 * \return nema_buffer_t struct
 *
 */
nema_buffer_t nema_buffer_create(int size);

/** \brief Create memory buffer at a specific pool
 * \note Used to select the framebuffer
 *
 * \param pool ID of the desired memory pool
 * \param size Size of buffer in bytes
 * \return nema_buffer_t struct
 *
 */
nema_buffer_t nema_buffer_create_pool(int pool, int size);

#if (DISPLAY_GFXMMU_USED)
void MX_GFXMMU_Select_FB(uint8_t index);
#endif

/** \brief Create memory buffer at a specific pool
 * \note Used to select the framebuffer
 *
 * \param pool ID of the desired memory pool
 * \param size Size of buffer in bytes
 * \return nema_buffer_t struct
 *
 */
nema_buffer_t nema_select_framebuffer(int index);

/** \brief Maps buffer
 *
 * \param bo Pointer to buffer struct
 * \return Virtual pointer of the buffer (same as in bo->base_virt)
 *
 */
void *nema_buffer_map(nema_buffer_t *bo);

/** \brief Unmaps buffer
 *
 * \param bo Pointer to buffer struct
 * \return void
 *
 */
void nema_buffer_unmap(nema_buffer_t *bo);

/** \brief Destroy/deallocate buffer
 *
 * \param bo Pointer to buffer struct
 * \return void
 *
 */
void nema_buffer_destroy(nema_buffer_t *bo);

/** \brief Get physical (GPU) base address of a given buffer
 *
 * \param bo Pointer to buffer struct
 * \return Physical base address of a given buffer
 *
 */
uintptr_t nema_buffer_phys(nema_buffer_t *bo);

/** \brief Write-back buffer from cache to main memory
 *
 * \param bo Pointer to buffer struct
 * \return void
 *
 */
void nema_buffer_flush(nema_buffer_t * bo);

/** \brief Initialize Ring Buffer. Should be called from inside nema_sys_init().
 *   This is a private function, the user should never call it.
 *
 * \param *rb 	Pointer to nema_ring_buffer_t struct
 * \param reset Resets the Ring Buffer if non-zero
 * \return 		Negative number on error
 * \see nema_sys_init()
 *
 */
/** \private */
int nema_rb_init(nema_ringbuffer_t *rb, int reset);

#define MUTEX_RB     0
#define MUTEX_MALLOC 1
#define MUTEX_FLUSH  2
#define MUTEX_MAX    2

/** \brief Mutex Lock for multiple processes/threads
 *
 * \param MUTEX_RB or MUTEX_MALLOC
 * \return int
 *
 */
int nema_mutex_lock(int mutex_id);

/** \brief Mutex Unlock for multiple processes/threads
 *
 * \param MUTEX_RB or MUTEX_MALLOC
 * \return int
 *
 */
int nema_mutex_unlock(int mutex_id);

/** \brief Disable DCache
 *
 * \param MUTEX_RB or MUTEX_MALLOC
 * \return int
 *
 */
void platform_disable_cache(void);

/** \brief Invalidate DCache
 *
 * \param MUTEX_RB or MUTEX_MALLOC
 * \return int
 *
 */
void platform_invalidate_cache(void);

#ifdef __cplusplus
}
#endif

#endif  /* __NEMA_HAL_H__ */

/* End of File -------------------------------------------------------------- */
