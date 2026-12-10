// CrossWorks Tasking Library - ARM specific code
//
// Copyright (c) 2009 Rowley Associates Limited.
//
// This file may be distributed under the terms of the License Agreement
// provided with this software.
//
// THIS FILE IS PROVIDED AS IS WITH NO WARRANTY OF ANY KIND, INCLUDING THE
// WARRANTY OF DESIGN, MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE.

	.section .text.libctl.ctl_global_interrupts_set, "ax", %progbits 
	.code 32
	.align 0

        .global ctl_global_interrupts_set        

        .type ctl_global_interrupts_set, function
ctl_global_interrupts_set:
        mrs r3, cpsr
        cmp r0, #0 
        orreq r2, r3, #0x80 // r0==0 disable IRQ
        bicne r2, r3, #0x80 // r0==1 enable IRQ
        msr cpsr_c, r2  
        ands r2, r3, #0x80  
        moveq r0, #1  
        movne r0, #0
        bx lr
