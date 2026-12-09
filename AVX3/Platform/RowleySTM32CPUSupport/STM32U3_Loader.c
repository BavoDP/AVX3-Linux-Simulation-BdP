/*****************************************************************************
 *                                                                           *
 * Copyright (c) Rowley Associates Limited.                                  *
 *                                                                           *
 * This file may be distributed under the terms of the License Agreement     *
 * provided with this software.                                              *
 *                                                                           *
 * THIS FILE IS PROVIDED AS IS WITH NO WARRANTY OF ANY KIND, INCLUDING THE   *
 * WARRANTY OF DESIGN, MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE. *
 *****************************************************************************/

#include <libmem.h>
#include <stm32u3xx.h>
#include <libmem_loader.h>

extern unsigned char __RAM_segment_start__[];
extern unsigned char __RAM_segment_used_end__[];

#define FLASH_START_ADDRESS (uint8_t*)0x08000000
#define FLASH_START_ADDRESS2 (uint8_t*)0x0C000000

static unsigned char write_buffer[16];
static libmem_driver_paged_write_ctrlblk_t paged_write_ctrlblk;
static libmem_geometry_t geometry[2];

#define KEEPALIVE IWDG->KR=0xAAAA
#define TZ_DISABLED !(FLASH->OPTR & FLASH_OPTR_TZEN)

static int
flash_write_page(libmem_driver_handle_t *h, unsigned char *dest, const unsigned char *src)
{  
  if (TZ_DISABLED)
    {
      FLASH->CR = FLASH_CR_PG;
      *(unsigned *)dest = *(unsigned *)src;
      *(unsigned *)(dest+4) = *(unsigned *)(src+4);
      *(unsigned *)(dest+8) = *(unsigned *)(src+8);
      *(unsigned *)(dest+12) = *(unsigned *)(src+12);
      __asm("dsb");
      while (FLASH->SR & FLASH_SR_BSY) KEEPALIVE;
      FLASH->CR &= ~FLASH_CR_PG;
      if (FLASH->SR & 0xffff)
        return LIBMEM_STATUS_ERROR;
      else
        return LIBMEM_STATUS_SUCCESS;
    }
  else
    {
      FLASH->SCR = FLASH_SCR_PG;
      *(unsigned *)dest = *(unsigned *)src;
      *(unsigned *)(dest+4) = *(unsigned *)(src+4);
      *(unsigned *)(dest+8) = *(unsigned *)(src+8);
      *(unsigned *)(dest+12) = *(unsigned *)(src+12);
      __asm("dsb");
      while (FLASH->SSR & FLASH_SSR_BSY) KEEPALIVE;
      FLASH->SCR &= ~FLASH_SCR_PG;
      if (FLASH->SSR & 0xffff)
        return LIBMEM_STATUS_ERROR;
      else
        return LIBMEM_STATUS_SUCCESS;
    }
}

static int
libmem_write_impl(libmem_driver_handle_t *h, uint8_t *dest, const uint8_t *src, size_t size)
{
   return libmem_driver_paged_write(h, dest, src, size, &paged_write_ctrlblk);
}

static int
flash_erase_sector(libmem_driver_handle_t *h, libmem_sector_info_t *si)
{
  int res = LIBMEM_STATUS_SUCCESS;
  if (TZ_DISABLED)
    {
      FLASH->SR = (FLASH_SR_OPERR  | FLASH_SR_PROGERR | FLASH_SR_WRPERR  | FLASH_SR_PGAERR | FLASH_SR_SIZERR | FLASH_SR_PGSERR | FLASH_SR_OPTWERR); 
      if ((FLASH->OPTR & FLASH_OPTR_DUALBANK) && (si->number >= geometry[0].count/2))
        FLASH->CR = FLASH_CR_PER | FLASH_CR_BKER | (si->number - (geometry[0].count/2) << 3);
      else
        FLASH->CR = FLASH_CR_PER | (si->number << 3);
      FLASH->CR |= FLASH_CR_STRT;
      while (FLASH->SR & FLASH_SR_BSY) KEEPALIVE;
      FLASH->CR = 0;
      if (FLASH->SR & FLASH_SR_WRPERR)
        res = LIBMEM_STATUS_LOCKED;
      else if (FLASH->SR & 0xffff)
        res = LIBMEM_STATUS_ERROR;
    }
  else
    {
      FLASH->SSR = (FLASH_SSR_OPERR  | FLASH_SSR_PROGERR | FLASH_SSR_WRPERR  | FLASH_SSR_PGAERR | FLASH_SSR_SIZERR | FLASH_SSR_PGSERR);     
      if ((FLASH->OPTR & FLASH_OPTR_DUALBANK) && (si->number >= geometry[0].count/2))
        FLASH->SCR = FLASH_SCR_PER | FLASH_SCR_BKER | (si->number - (geometry[0].count/2) << 3);
      else
        FLASH->SCR = FLASH_SCR_PER | (si->number << 3);
      FLASH->SCR |= FLASH_SCR_STRT;
      while (FLASH->SSR & FLASH_SSR_BSY) KEEPALIVE;
      FLASH->SCR = 0;
      if (FLASH->SSR & FLASH_SSR_WRPERR)
        res = LIBMEM_STATUS_LOCKED;
      else if (FLASH->SSR & 0xffff)
        res = LIBMEM_STATUS_ERROR;
    }
  return res;
}

static int
libmem_erase_impl(libmem_driver_handle_t *h, uint8_t *start, size_t size, uint8_t **erased_start, size_t *erased_size)
{
  int res = LIBMEM_STATUS_SUCCESS;
  if (LIBMEM_RANGE_WITHIN_RANGE(h->start, h->start + h->size - 1, start, start + size - 1))
    {
      if (erased_start)
        *erased_start = h->start;
      if (erased_size)
        *erased_size = h->size;
      // erase all
      if (TZ_DISABLED)
        {
          FLASH->SR = (FLASH_SR_OPERR  | FLASH_SR_PROGERR | FLASH_SR_WRPERR | FLASH_SR_PGAERR | FLASH_SR_SIZERR | FLASH_SR_PGSERR);
          FLASH->CR = FLASH_CR_MER1 | FLASH_CR_MER2;
          FLASH->CR |= FLASH_CR_STRT;
          while (FLASH->SR & FLASH_SR_BSY) KEEPALIVE;
          FLASH->CR &= ~(FLASH_CR_MER1 | FLASH_CR_MER2);
          if (FLASH->SR & FLASH_SR_WRPERR) 
            res = LIBMEM_STATUS_LOCKED;
          else if (FLASH->SR & 0xffff)
            res = LIBMEM_STATUS_ERROR;
        }
      else
        {
          FLASH->SSR = (FLASH_SSR_OPERR  | FLASH_SSR_PROGERR | FLASH_SSR_WRPERR | FLASH_SSR_PGAERR | FLASH_SSR_SIZERR | FLASH_SSR_PGSERR);
          FLASH->SCR = FLASH_SCR_MER1 | FLASH_SCR_MER2;
          FLASH->SCR |= FLASH_SCR_STRT;
          while (FLASH->SSR & FLASH_SSR_BSY) KEEPALIVE;
          FLASH->SCR &= ~(FLASH_SCR_MER1 | FLASH_SCR_MER2);
          if (FLASH->SSR & FLASH_SSR_WRPERR) 
            res = LIBMEM_STATUS_LOCKED;
          else if (FLASH->SSR & 0xffff)
            res = LIBMEM_STATUS_ERROR;
        }
    }
  else
    {
      uint8_t *start2;
      if ((unsigned)start & 0x04000000)
        start2 = (uint8_t*)((unsigned)start & ~0x04000000);
      else
        start2 = start;
      res = libmem_foreach_sector_in_range(h, start2, size, flash_erase_sector, erased_start, erased_size);
      if (erased_start && start2 != start)
        *(unsigned*)erased_start |= 0x04000000;
    }
  return res;
}

static int
libmem_flush_impl(libmem_driver_handle_t *h)
{
  return libmem_driver_paged_write_flush(h, &paged_write_ctrlblk);
}

static int
libmem_inrange_impl(libmem_driver_handle_t *h, const uint8_t *dest)
{
  return LIBMEM_ADDRESS_IN_RANGE(dest, (uint8_t *)FLASH_START_ADDRESS, (uint8_t *)(FLASH_START_ADDRESS + FLASH_SIZE - 1)) ||
         LIBMEM_ADDRESS_IN_RANGE(dest, (uint8_t *)FLASH_START_ADDRESS2, (uint8_t *)(FLASH_START_ADDRESS2 + FLASH_SIZE - 1));
}

static const libmem_driver_functions_t driver_functions =
{       
  libmem_write_impl,
  0,
  libmem_erase_impl, 
  0,
  0,
  libmem_flush_impl
};

static const libmem_ext_driver_functions_t ext_driver_functions =
{
  libmem_inrange_impl,
  0,
  0
};

int
main(unsigned long param0)
{   
  unsigned ramsize=64*1024;
  unsigned sectorsize;
  switch (DBGMCU->IDCODE & 0xFFF)
    {
      case 0x454: // STM32U375xx/STM32U385xx
        sectorsize = 4 * 1024;
        break;
      default:
        libmem_rpc_loader_exit(LIBMEM_STATUS_ERROR, "Unsupported device");
        break;
    }
  RCC->AHB1ENR2 = 4;
  PWR->SVMCR |= 0x20000000; // IO2SV
  PWR->VOSR = 0x1;// R1EN
  while (!(PWR->VOSR & 0x10000)); // R1RDY
  RCC->AHB1ENR2 = 0;
  geometry[0].count = FLASH_SIZE/sectorsize;
  geometry[0].size = sectorsize;
  // Unlock
  if (TZ_DISABLED)
    {
      FLASH->KEYR = 0x45670123;
      FLASH->KEYR = 0xCDEF89AB;
    }
  else
    {
      if (FLASH->OPTR & FLASH_OPTR_DUALBANK)
        {
          FLASH->SECBB1R1 = 0xffffffff;
          FLASH->SECBB1R2 = 0xffffffff;
          FLASH->SECBB1R3 = 0xffffffff;
          FLASH->SECBB1R4 = 0xffffffff;
          FLASH->SECBB2R1 = 0xffffffff;
          FLASH->SECBB2R2 = 0xffffffff;
          FLASH->SECBB2R3 = 0xffffffff;
          FLASH->SECBB2R4 = 0xffffffff;
        }
      else
        {
          FLASH->SECBB1R1 = 0xffffffff;
          FLASH->SECBB1R1 = 0xffffffff;
          FLASH->SECBB1R1 = 0xffffffff;
          FLASH->SECBB1R1 = 0xffffffff;
        }
      FLASH->SKEYR = 0x45670123;
      FLASH->SKEYR = 0xCDEF89AB;   
    }
  libmem_driver_handle_t h;
  libmem_register_driver(&h, FLASH_START_ADDRESS, FLASH_SIZE, geometry, 0, &driver_functions, &ext_driver_functions);
  libmem_driver_paged_write_init(&paged_write_ctrlblk, write_buffer, sizeof(write_buffer), flash_write_page, 4, 0);
#ifdef QUADSPI_LOADER
  libmem_register_quadspi_driver();
#endif
#if 0
  {
    uint8_t *erase_start=(uint8_t*)0x08001000;
    size_t erase_size;    
    static unsigned char buffer[0xa80/*1024*/];
    for (int i=0;i<sizeof(buffer);i++)
      buffer[i] = i+1;
    int res = libmem_erase(erase_start, sizeof(buffer), &erase_start, &erase_size);
    if (res != LIBMEM_STATUS_SUCCESS)
      while (1);
    res = libmem_write(erase_start, buffer, sizeof(buffer));    
    res = libmem_flush();
    //memset(buffer, 0x00, sizeof(buffer));
    //res = libmem_read(buffer, erase_start, sizeof(buffer));
    //if (libmem_crc32(erase_start, sizeof(buffer), 0xFFFFFFFF) != libmem_crc32(buffer, sizeof(buffer), 0xFFFFFFFF))
    //  while (1);  
  }
#endif
  int res = libmem_rpc_loader_start(__RAM_segment_used_end__, __RAM_segment_start__ + ramsize - 1); 
  libmem_rpc_loader_exit(res, 0);
  return 0;
}
