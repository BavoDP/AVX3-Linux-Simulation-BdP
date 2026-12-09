// CrossWorks Tasking Library - Cortex M0/M1 specific code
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
        mrs r3, primask
        cmp r0, #0 
        bne en
        cpsid i  // r0==0 disable IRQ
        b ret
en:
        cpsie i  // r0==1 enable IRQ                 
ret:      
        movs r0, #1
        eors r0, r3       
        bx lr
