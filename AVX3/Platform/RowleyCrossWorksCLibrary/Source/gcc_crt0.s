// Rowley CrossWorks, runtime support.
//
//  Copyright (c) 2001-2025 Rowley Associates Limited.
//
// This file may be distributed under the terms of the License Agreement
// provided with this software.
//
// THIS FILE IS PROVIDED AS IS WITH NO WARRANTY OF ANY KIND, INCLUDING THE
// WARRANTY OF DESIGN, MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE.

.macro FUNCTION label=
.weak \label
#if defined(__thumb2__) || defined(__ARCH_V6M) || defined(__ARM_ARCH_6M__)
  .thumb_func
#else
  .type \label, function
#endif
\label:
.endm

  .syntax unified
  .text

  FUNCTION _start

  bl __libc_init_array

  bl main

  bl __libc_fini_array

  FUNCTION exit
  b .

  FUNCTION __assert
  b .

  FUNCTION __aeabi_read_tp
  ldr r0, =__errno__-8
  bx lr

  .bss
__errno__:
  .word 
