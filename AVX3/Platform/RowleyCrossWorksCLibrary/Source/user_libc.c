// Rowley CrossWorks, runtime support.
//
//  Copyright (c) 2001-2025 Rowley Associates Limited.
//
// This file may be distributed under the terms of the License Agreement
// provided with this software.
//
// THIS FILE IS PROVIDED AS IS WITH NO WARRANTY OF ANY KIND, INCLUDING THE
// WARRANTY OF DESIGN, MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE.

#include <__libc.h>

#if defined(__CROSSWORKS_ARM) || defined(__SES_ARM)

extern unsigned char __tbss_start__[];

unsigned char * __aeabi_read_tp(void)
{
  return (__tbss_start__)-8;
}

#elif defined(__CROSSWORKS_AVR) || defined(__CROSSWORKS_MAXQ30) || defined(__CROSSWORKS_MSP430)

unsigned char * __RAL_read_tp(void)
{
  return 0;
}

#endif

void 
__heap_lock(void)
{
}

void 
__heap_unlock(void)
{
}

void 
__printf_lock(void)
{
}

void 
__printf_unlock(void)
{
}

void 
__scanf_lock(void)
{
}

void 
__scanf_unlock(void)
{
}

void 
__debug_io_lock(void)
{
}

void 
__debug_io_unlock(void)
{
}
