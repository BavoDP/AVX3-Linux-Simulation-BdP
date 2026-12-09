// CrossWorks Tasking Library - Cortex M3/M4 specific code
//
// Copyright (c) 2009, 2010 Rowley Associates Limited.
//
// This file may be distributed under the terms of the License Agreement
// provided with this software.
//
// THIS FILE IS PROVIDED AS IS WITH NO WARRANTY OF ANY KIND, INCLUDING THE
// WARRANTY OF DESIGN, MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE.

	.section .text.libctl.ctl_global_interrupts_set, "ax", %progbits
	.code 16
	.align 0
        .syntax unified

        .global ctl_global_interrupts_set

// int ctl_global_interrupts_set(int enabled);
        .thumb_func
ctl_global_interrupts_set:
        mrs r1, basepri
        cmp r0, #0
        bne en
        mov r0, #0x80
#ifdef Errata837070
        cpsid i
#endif
        msr basepri, r0
#ifdef Errata837070
        cpsie i
#endif
        b ret
en:
        mov r0, #0x00
        msr basepri, r0
ret:
        cmp r1, #0x80
        ite eq
        moveq r0, #0
        movne r0, #1
        bx lr
