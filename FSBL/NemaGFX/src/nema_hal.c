/*
 * File            : nema_hal.c
 *
 *
 * 1. Setting up memory pools so the NemaGFX library can allocate memory dynamically.
 *
 * Command list and ring buffer memory - This needs to be your fastest memory
 * seen from the GPU2D. It is the easiest if you make this pool ID 0.
 * The size of the pool is typically around 16kB.
 *
 * Stencil buffer - This pool needs to be the size of you bound output destination,
 * in you case it will be one byte per pixel in your framebuffer.
 * Ideally you will need the stencil buffer in internal SRAM if possible, but it
 * will also work in external memory it will just have a performance penalty.
 *
 * Frame buffer - It is optional if you want to allocate the framebuffers in the
 * same way as the two other memory categories. The TouchGFX implementation chose
 * to allocate the framebuffer without the use of nema_buffer_create_pool(), but
 * then you need another way of making sure it is 8 bytes aligned.
 *
 * The initialization of the pools are happening in nema_sys_init(). You already
 * have this in the your nema_hal.c. Try to debug the inputs to the calls to
 * tsi_malloc_init_pool_aligned(). In your current implementation every attempt
 * to allocate from pool zero will return the address of FrameBuffer[0].
 * This will not work, multiple variable s needed by the nemagfx lib will use
 * the same memory. I recommend using the tsi_malloc solution, but it is entirely
 * up to you, it is only a memory allocator.
 *
 *
 * 2. Setting up cache management when drawing vector graphics.
 *
 * Setting up the ICACHE (Texture cache) is of course a step in the right direction.
 * When the ICACHE is enabled the cache maintenance is needed. On the other side if
 * the ICACHE is disabled it is not important. So if your initial setup did not configure
 * the texture cache then you have not seen these problems yet. When  texture cache
 * is enabled and you are drawing with eg. nema_vg_draw_ring() you should see calls to:
 *
 * void platform_disable_cache(void)
 * {
 *   nema_ext_hold_assert(2, 1);
 * }
 *
 * void platform_invalidate_cache(void)
 * {
 *   nema_ext_hold_assert(3, 1);
 * }
 *
 * It seems from your code that the nema_ext_hold signals are enabled. Try to set
 * breakpoints in these function and excise the nema_vg_draw_xxx calls. If you are
 * still seeing the breakpoints being hit, then check if your application is linking
 * the correct nemagfx library. The STM32H7S7 is a Cortex M7  so the lib you need
 * will be in this folder:
 * \YOUR_STM32H7S78_TOUCHGFX_APP\Appli\Middlewares\ST\touchgfx_components\gpu2d\NemaGFX\lib\core\cortex_m7\
 * If you are running another compiler than the TBS, you can find the full set of
 * libs and headers here:
 * C:\TouchGFX\4.26.0\touchgfx_components\gpu2d\NemaGFX_NemaP_m7_r01\
 *
 *
 * 3. GFXMMU config
 *
 * The initialization of the GFXMMU I mentioned previously only links some physical
 * memory to be mapped by the GFXMMU virtual buffers. To access the 32bpp version of
 * the framebuffers you should go through the memory mapped addresses,
 * GFXMMU_VIRTUAL_BUFFER0_BASE and GFXMMU_VIRTUAL_BUFFER1_BASE.
 *
 * So in code you will have something like:
 *
 * nema_bind_dst_tex(GFXMMU_VIRTUAL_BUFFER0_BASE , 800, 480, NEMA_RGBA8888, -1);
 *
 * If you are rendering to framebuffer 0.
 * You do not need to have the LTDC access the framebuffer through the virtual buffers,
 * but of course make sure the LTDC reads the physical memory as 24BPP like you did on STM32U5G9.
 *
 * I hope it makes you go further. In any circumstance you have a working template
 * in the TouchGFX application.
 */

/* Includes ----------------------------------------------------------------- */

//#include <display.h>
#include <stdlib.h>
//#include <stm32h7s7xx.h>
#include <string.h>
#include "tsi_malloc.h"
#include "nema_sys_defs.h"
#include "nema_core.h"
#include "nema_vg.h"
#include "main.h"
//#include "gpu2d.h"
//#include "gfxmmu.h"

/* Include platform-specific header files ----------------------------------- */

#if defined(STM32V7R7xx) || defined(STM32V7R5xx) || defined(STM32V7S7xx) || defined(STM32V7S5xx)
  #include "stm32v7xx_hal.h"
  #include "stm32v7xx_hal_gpu2d.h"
#elif defined(STM32H7S7xx)
  #include "stm32h7rsxx_hal.h"
  #include "stm32h7rsxx_hal_gpu2d.h"
#elif defined(STM32N647xx) || defined(STM32N657xx)
  #include "stm32n6xx_hal.h"
  #include "stm32n6xx_hal_gpu2d.h"
#elif defined(STM32U599xx) || defined(STM32U5A9xx) || defined(STM32U5G9xx)
  #include "stm32u5xx_hal.h"
  #include "stm32u5xx_hal_gpu2d.h"
#else
  #error "Unsupported Platform"
#endif /* STM32V7R7xx | STM32V7R5xx | STM32V7S7xx | STM32V7S5xx */

/* Defines ------------------------------------------------------------------ */

#define RING_SIZE                   1024    /* Ring Buffer Size in byte */
#define NEMAGFX_MEM_POOL_SIZE       24320   /* NemaGFX byte pool size in byte */
#define NEMAGFX_STENCIL_POOL_SIZE   389120  /* NemaGFX stencil buffer pool size in byte 800*480+5120 */

#if defined(STM32H7S7xx) || defined(STM32N647xx) || defined(STM32N657xx)
/* RAM_CMD */
static uint8_t nemagfx_pool_mem[NEMAGFX_MEM_POOL_SIZE] __attribute__((section("Nemagfx_Memory_Pool_Buffer"))); /* NemaGFX memory pool */
static uint8_t nemagfx_stencil_buffer_mem[NEMAGFX_STENCIL_POOL_SIZE] __attribute__((section("Nemagfx_Stencil_Buffer"))); /* NemaGFX stencil buffer memory */
//static uint8_t nemagfx_ring_buffer_mem[RING_SIZE] __attribute__((section("Nemagfx_Ring_buffer")));

/* NemaGFX frame buffer memory 0x90000000 */
#if (DISPLAY_BYTES_PER_PIXEL == 2)
  Color_RGB565_t FrameBuffer[DISPLAY_NO_OF_FRAMEBUFFERS][DISPLAY_SIZE_H][DISPLAY_SIZE_W] __attribute__((section("Nemagfx_Framebuffer")));
#elif (DISPLAY_BYTES_PER_PIXEL == 3)
  Color_RGB888_t FrameBuffer[DISPLAY_NO_OF_FRAMEBUFFERS][DISPLAY_SIZE_H][DISPLAY_SIZE_W] __attribute__((section("Nemagfx_Framebuffer")));
#elif (DISPLAY_BYTES_PER_PIXEL == 4)
  Color_RGBA8888_t FrameBuffer[DISPLAY_NO_OF_FRAMEBUFFERS][DISPLAY_SIZE_H][DISPLAY_SIZE_W] __attribute__((section("Nemagfx_Framebuffer")));
#endif /* DISPLAY_BYTES_PER_PIXEL */
#endif /* STM32H7S7xx */

/* NemaGFX ring buffer memory */
static nema_ringbuffer_t ring_buffer_str = {{0}};

static volatile int last_cl_id = -1;

/* Function implementations ------------------------------------------------- */

#if (USE_HAL_GPU2D_REGISTER_CALLBACKS == 1)
static void GPU2D_CommandListCpltCallback(GPU2D_HandleTypeDef* hgpu2d, uint32_t CmdListID)
#else /* USE_HAL_GPU2D_REGISTER_CALLBACKS = 0 */
void HAL_GPU2D_CommandListCpltCallback(GPU2D_HandleTypeDef* hgpu2d, uint32_t CmdListID)
#endif /* USE_HAL_GPU2D_REGISTER_CALLBACKS = 1 */
{
  UNUSED(hgpu2d);

  last_cl_id = CmdListID;
}

void HAL_GPU2D_ErrorCallback(GPU2D_HandleTypeDef *hgpu2d)
{
#if 1
  uint32_t val = nema_reg_read(GPU2D_SYS_INTERRUPT); /* clear the ER interrupt */
  nema_reg_write(GPU2D_SYS_INTERRUPT, val);

  /* external GPU2D cache maintenance */
  if (val & (1UL << 2))
  {
      HAL_ICACHE_Disable();
      nema_ext_hold_deassert_imm(2);
  }
  if (val & (1UL << 3))
  {
      HAL_ICACHE_Enable();
      HAL_ICACHE_Invalidate();
      nema_ext_hold_deassert_imm(3);
  }
#endif
}

int32_t nema_sys_init(void)
{
  /*
   * NEMA| GFX includes the following API calls for memory allocation, deallocation and mapping:
   * - nema_buffer_create() - Allocate memory
   * - nema_buffer_create_pool() - Allocate memory from specific memory pool
   * - nema_buffer_map() - Map allocated memory space for CPU access
   * - nema_buffer_unmap() - Unmap previously mapped memory space
   * - nema_buffer_destroy() - Deallocate memory space
   *
   */
  int error_code = 0;

  /* Initialize GPU2D */
  hgpu2d.Instance = GPU2D;
  HAL_GPU2D_Init(&hgpu2d);

#if (USE_HAL_GPU2D_REGISTER_CALLBACKS == 1)
  /* Register Command List Complete Callback */
  HAL_GPU2D_RegisterCommandListCpltCallback(&hgpu2d, GPU2D_CommandListCpltCallback);
#endif /* USE_HAL_GPU2D_REGISTER_CALLBACKS = 1 */

  /* Initialize Mem Space */
  error_code = tsi_malloc_init_pool_aligned(0, (void*)nemagfx_pool_mem, (uintptr_t)nemagfx_pool_mem, NEMAGFX_MEM_POOL_SIZE, 1, 8);
  assert(error_code == 0);
  error_code = tsi_malloc_init_pool_aligned(1, (void*)nemagfx_stencil_buffer_mem, (uintptr_t)nemagfx_stencil_buffer_mem, NEMAGFX_STENCIL_POOL_SIZE, 1, 8);
  assert(error_code == 0);

  /* Allocate ring_buffer memory */
#if 1
//  ring_buffer_str.bo = nema_buffer_create_pool(0, RING_SIZE);
  ring_buffer_str.bo = nema_buffer_create(RING_SIZE);
#else
#if defined(STM32U599xx) || defined(STM32U5A9xx) || defined(STM32U5G9xx)
  bo.base_virt = malloc(size);
#elif defined(STM32H7S7xx)
  bo.base_virt = tsi_malloc_pool(pool, size);
#elif defined(STM32N647xx) || defined(STM32N657xx)
  ring_buffer_str.bo.base_virt = nemagfx_ring_buffer_mem;
//  ring_buffer_str.bo.base_virt = tsi_malloc_pool(2, RING_SIZE);
//  bo.base_virt = malloc(size);
#endif
  ring_buffer_str.bo.base_phys = (uint32_t)ring_buffer_str.bo.base_virt;
  ring_buffer_str.bo.size      = RING_SIZE;
  ring_buffer_str.bo.fd        = 0;
#endif
  assert(ring_buffer_str.bo.base_virt);

  /* Initialize Ring Buffer */
  error_code = nema_rb_init(&ring_buffer_str, 1);
  if (error_code < 0)
  {
    return error_code;
  }

  /* Reset last_cl_id counter */
  last_cl_id = 0;

  return error_code;
}

void nema_components_init()
{
  /* Initialize NemaGFX library */
  nema_init();

  nema_reg_write(0xFFC, 0x7E); /* Enable bus error interrupts */
  nema_vg_init_stencil_pool(DISPLAY_SIZE_W, DISPLAY_SIZE_H, 1);
//  nema_vg_init(DISPLAY_SIZE_W, DISPLAY_SIZE_H);

  nema_vg_handle_large_coords(1, 1);
  nema_ext_hold_enable(2);
  nema_ext_hold_irq_enable(2);
  nema_ext_hold_enable(3);
  nema_ext_hold_irq_enable(3);

  nema_sys_init();
}

uint32_t nema_reg_read(uint32_t reg)
{
  return HAL_GPU2D_ReadRegister(&hgpu2d, reg);
}

void nema_reg_write(uint32_t reg, uint32_t value)
{
  HAL_GPU2D_WriteRegister(&hgpu2d, reg, value);
}

int nema_wait_irq(void)
{
  /* Wait indefinitely for a free semaphore - baremetal, not implemented */
  return 0;
}

int nema_wait_irq_cl(int cl_id)
{
  while (last_cl_id < cl_id)
  {
    (void)nema_wait_irq();
  }

  return 0;
}

int nema_wait_irq_brk(int brk_id)
{
  UNUSED(brk_id);
  while (nema_reg_read(GPU2D_BREAKPOINT) == 0U)
  {
    (void)nema_wait_irq();
  }

  return 0;
}

void nema_host_free(void *ptr)
{
  if (ptr)
  {
#if defined(STM32U599xx) || defined(STM32U5A9xx) || defined(STM32U5G9xx)
    free(ptr);
#elif defined(STM32H7S7xx) || defined(STM32N647xx) || defined(STM32N657xx)
    tsi_free(ptr);
#endif
  }
}

void *nema_host_malloc(unsigned size)
{
#if defined(STM32U599xx) || defined(STM32U5A9xx) || defined(STM32U5G9xx)
  return malloc(size);
#elif defined(STM32H7S7xx) || defined(STM32N647xx) || defined(STM32N657xx)
  return tsi_malloc(size);
#endif
}

nema_buffer_t nema_buffer_create(int size)
{
  nema_buffer_t bo;
  memset(&bo, 0, sizeof(bo));
#if defined(STM32U599xx) || defined(STM32U5A9xx) || defined(STM32U5G9xx)
  bo.base_virt = malloc(size);
#elif defined(STM32H7S7xx) || defined(STM32N647xx) || defined(STM32N657xx)
  bo.base_virt = tsi_malloc(size);
#endif
  bo.base_phys = (uint32_t)bo.base_virt;
  bo.size      = size;
  assert(bo.base_virt != 0 && "Unable to allocate memory in nema_buffer_create");

  return bo;
}

nema_buffer_t nema_buffer_create_pool(int pool, int size)
{
  nema_buffer_t bo;
  memset(&bo, 0, sizeof(bo));
#if defined(STM32U599xx) || defined(STM32U5A9xx) || defined(STM32U5G9xx)
  bo.base_virt = malloc(size);
#elif defined(STM32H7S7xx) || defined(STM32N647xx) || defined(STM32N657xx)
  bo.base_virt = tsi_malloc_pool(pool, size);
#endif
  bo.base_phys = (uint32_t)bo.base_virt;
  bo.size      = size;
  bo.fd        = 0;
  assert(bo.base_virt != 0 && "Unable to allocate memory in nema_buffer_create_pool");

  return bo;
}

#if (DISPLAY_GFXMMU_USED)
/* Used to select the framebuffer */
void MX_GFXMMU_Select_FB(uint8_t index)
{
  GFXMMU_PackingTypeDef pPacking = {0};

  hgfxmmu.Instance = GFXMMU;
  hgfxmmu.Init.BlockSize = GFXMMU_12BYTE_BLOCKS;
  hgfxmmu.Init.DefaultValue = 0;
  hgfxmmu.Init.AddressTranslation = DISABLE;
  hgfxmmu.Init.Buffers.Buf0Address = (uint32_t)FrameBuffer[index];
  hgfxmmu.Init.Buffers.Buf1Address = (uint32_t)FrameBuffer[index] + 0x00200000; /* 2MB ahead 0x00200000 */
  hgfxmmu.Init.Buffers.Buf2Address = 0;
  hgfxmmu.Init.Buffers.Buf3Address = 0;
  hgfxmmu.Init.Interrupts.Activation = DISABLE;
  if (HAL_GFXMMU_Init(&hgfxmmu) != HAL_OK)
  {
    Error_Handler();
  }

  pPacking.Buffer0Activation = ENABLE;
  pPacking.Buffer0Mode = GFXMMU_PACKING_MSB_REMOVE;
  pPacking.Buffer1Activation = ENABLE;
  pPacking.Buffer1Mode = GFXMMU_PACKING_MSB_REMOVE;
  pPacking.Buffer2Activation = DISABLE;
  pPacking.Buffer2Mode = GFXMMU_PACKING_MSB_REMOVE;
  pPacking.Buffer3Activation = DISABLE;
  pPacking.Buffer3Mode = GFXMMU_PACKING_MSB_REMOVE;
  pPacking.DefaultAlpha = 0xFF;
  if (HAL_GFXMMU_ConfigPacking(&hgfxmmu, &pPacking) != HAL_OK)
  {
    Error_Handler();
  }
}
#endif

/* Used to select the framebuffer */
nema_buffer_t nema_select_framebuffer(int index)
{
  nema_buffer_t bo;

  memset(&bo, 0, sizeof(bo));

#if defined(STM32U599xx) || defined(STM32U5A9xx) || defined(STM32U5G9xx)
  /* STM32U5 */
  bo.base_virt = FrameBuffer[index];
#elif defined(STM32H7S7xx)
  /* STM32H7S7 */
#if (DISPLAY_BYTES_PER_PIXEL == 3) || defined(STM32N657xx)
  MX_GFXMMU_Select_FB(index);
  bo.base_virt = (void *)GFXMMU_VIRTUAL_BUFFER0_BASE;
#else
  bo.base_virt = FrameBuffer[index];
#endif
#elif defined(STM32N647xx) || defined(STM32N657xx)
  /* STM32N6 */
  bo.base_virt = FrameBuffer[index];
#endif
  bo.base_phys = (uint32_t)bo.base_virt;
  bo.size      = DISPLAY_FRAMEBUFFER_SIZE;
  bo.fd        = 0; /* Buffer allocated */

  return bo;
}

void *nema_buffer_map(nema_buffer_t *bo)
{
  return bo->base_virt;
}

void nema_buffer_unmap(nema_buffer_t *bo)
{
  UNUSED(bo);
}

void nema_buffer_destroy(nema_buffer_t *bo)
{
  if (bo->fd == -1)
  {
    return; /* Buffer wasn't allocated! */
  }

#if defined(STM32U599xx) || defined(STM32U5A9xx) || defined(STM32U5G9xx)
  free(bo->base_virt);
#else
  tsi_free(bo->base_virt);
#endif

  bo->base_virt = (void*)0;
  bo->base_phys = 0;
  bo->size      = 0;
  bo->fd        = -1; /* Buffer not allocated */
}

uintptr_t nema_buffer_phys(nema_buffer_t *bo)
{
  return bo->base_phys;
}

void nema_buffer_flush(nema_buffer_t * bo)
{
  UNUSED(bo);
#if 1
#if defined(NEMA_CACHED_MEMORY)
  SCB_CleanInvalidateDCache_by_Addr((uint32_t *)bo->base_virt, bo->size + 32);
#else /* !NEMA_CACHED_MEMORY */
  UNUSED(bo);
#endif /* NEMA_CACHED_MEMORY */
#endif
}

int nema_mutex_lock(int mutex_id)
{
  UNUSED(mutex_id);

  return 0;
}

int nema_mutex_unlock(int mutex_id)
{
  UNUSED(mutex_id);

  return 0;
}

void platform_disable_cache(void)
{
  nema_ext_hold_assert(2, 1);
}

void platform_invalidate_cache(void)
{
  nema_ext_hold_assert(3, 1);
}

/* End of File -------------------------------------------------------------- */
