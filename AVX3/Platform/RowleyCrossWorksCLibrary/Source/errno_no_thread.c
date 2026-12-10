// Rowley CrossWorks, runtime support.
//
//  Copyright (c) 2001-2025 Rowley Associates Limited.
//
// This file may be distributed under the terms of the License Agreement
// provided with this software.
//
// THIS FILE IS PROVIDED AS IS WITH NO WARRANTY OF ANY KIND, INCLUDING THE
// WARRANTY OF DESIGN, MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE.

#include "errno.h"

static volatile int errno_val;

#ifdef __ARM_EABI__

volatile int *__aeabi_errno_addr(void)
{
  return &errno_val;
}

#else

volatile int *__errno(void)
{
  return &errno_val;
}

#endif
