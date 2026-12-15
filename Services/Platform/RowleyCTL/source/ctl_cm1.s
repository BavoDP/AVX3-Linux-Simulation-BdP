// CrossWorks Tasking Library - Cortex M0/M1 specific code
//
// Copyright (c) 2007-2013 Rowley Associates Limited.
//
// This file may be distributed under the terms of the License Agreement
// provided with this software.
//
// THIS FILE IS PROVIDED AS IS WITH NO WARRANTY OF ANY KIND, INCLUDING THE
// WARRANTY OF DESIGN, MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE.

      .section .text.libctl, "ax", %progbits 
      .code 16
      .align 0
      .syntax unified

      .global ctl_private_init_registers        	
      .global ctl_private_reschedule_from_api_call       
      .global PendSV_ISR
      .global PendSV_Handler
      .global PendSV
      .global ctl_private_init_thread_local_storage
      .global ctl_private_get_stack_start
      .global ctl_private_get_thread_local_storage
      .global __aeabi_read_tp
                     
      .thumb_func
ctl_private_get_stack_start:
      ldr r0, =__stack_process_start__
      bx lr

      .thumb_func
ctl_private_get_thread_local_storage:
      ldr r0, =__tbss_start__      
      bx lr

/*
  user stack layout - high to low address
      psr
      r15
      r14
      r12
      r3
      ....
      r0
      r11
      ....
  sp->r4
*/

// void ctl_private_init_registers(Task *t, 
//                            void *(*entrypoint)(void *),
//                            void *parameter)
        .thumb_func
ctl_private_init_registers:
        push {r0}     // save t for later       
        ldr r0, [r0]         // r0=t->stackPointer 
#ifdef __ARM_EABI__
        movs r3, #0x7
        bics r0, r3
#endif
        ldr r3, =#(1<<24)     
        subs r0, #4   
        str r3, [r0]  // push cpsr
        subs r0, #4   
        str r1, [r0]   // push pc value (entry point)            
        ldr r3, =ctl_task_return
        subs r0, #4  
        str r3, [r0]   // push lr value (exit point)                 
        movs r3, #12
        subs r0, #4   
        str r3, [r0]  // push r12 value        
        movs r3, #3
        subs r0, #4
        str r3, [r0]  // push r3 value           
        movs r3, #2
        subs r0, #4
        str r3, [r0]  // push r2 value
        subs r0, #4 
        movs r3, #1
        str r3, [r0]  // push r1 value               
        subs r0, #4  
        str r2, [r0]   // push r0 value (parameter)           
        // save r11-r4
        movs r1, #11           
l0:        
        subs r0, #4
        str r1, [r0]                  
        subs r1, r1, #1
        cmp r1, #3
        bne l0

        pop {r1}
        str r0, [r1]        // t->stackPointer=r0       
        bx lr

        .thumb_func
ctl_task_return:
        ldr r1, =ctl_task_die;
        bx r1

// void ctl_private_init_thread_local_storage(Task *t)
        .thumb_func
ctl_private_init_thread_local_storage:
        // zero tbss        
        ldr r0, [r0, #4]   // r0 = thread_local_storage
        ldr r1, =__tbss_end__
        ldr r2, =__tbss_start__ // r1=n
        subs r1, r1, r2
        add r1, r0 // r1 = tbss_end
        movs r2, #0 // r2=0
l1:
        cmp r0, r1
        beq l2
        strb r2, [r0]
        adds r0, #1
        b l1
l2:
        // init tdata
        ldr r1, =__tdata_load_end__
        ldr r2, =__tdata_load_start__
        subs r1, r1, r2
        beq l4
        // r2 = src, r0 = dest, r1 = count
l3:
        ldrb r3, [r2]
        adds r2, #1
        strb r3, [r0]
        adds r0, #1
        subs r1, r1, #1
        bne l3
l4:
        // align r0
        adds r0, #3
        movs r1, #0
        subs r1, #4       
        ands r0, r1
        bx lr

        .thumb_func
__aeabi_read_tp:
        ldr r0, =ctl_task_executing
        ldr r0, [r0]
        cmp r0, #0
        beq l5
        ldr r0, [r0, #4]
        subs r0, #8
        bx lr
l5:
        ldr r0, =__tbss_start__-8
        bx lr

        .thumb_func
ctl_private_reschedule_from_api_call:
        ldr r0, =0xe000ed04
        ldr r1, =#(1<<28) // PENDSVSET
        str r1, [r0]
        dsb
        isb
        bx lr
  
        .thumb_func
PendSV_Handler:
        .thumb_func
PendSV_ISR:
        .thumb_func
PendSV:
        push {lr}
#if !defined(__NO_USE_INTRINSICS__)
        cpsid i
#else
        ldr r0, =0
        bl ctl_global_interrupts_set // ctl_global_interrupts_disable()
#endif
        bl ctl_private_reschedule
        pop {r2}
        mov lr, r2
        cmp r0, #0
        beq no_switch_needed
       
        mov r2, sp

        // save registers to process stack
        mrs r1, psp
        mov sp, r1

        // check there's enough room
        ldr r3, =ctl_task_executing
        ldr r3, [r3]
        ldr r3, [r3, #8]
        subs r1, r1, #8*4
        cmp r3, r1
        bcs stack_overflow

        // save registers
        mov r1, r11
        push {r1}
        mov r1, r10
        push {r1}
        mov r1, r9
        push {r1}
        mov r1, r8
        push {r1}
        push {r4-r7}
        // ctl_task_executing->stack_pointer = stack
        ldr r1, =ctl_task_executing
        ldr r3, [r1]
        mov r1, sp
        str r1, [r3]
        // ctl_task_executing = r0
        ldr r1, =ctl_task_executing
        str r0, [r1]
        // restore registers from new task        
        ldr r1, [r0]
        mov sp, r1  
        pop {r4-r7}
        pop {r1}
        mov r8, r1
        pop {r1}
        mov r9, r1
        pop {r1}
        mov r10, r1
        pop {r1}
        mov r11, r1

        mov r1, sp
        msr psp, r1        

        mov sp, r2                      

no_switch_needed:        
#if !defined(__NO_USE_INTRINSICS__)
        cpsie i
#else
        push {lr}
        ldr r0, =1
        bl ctl_global_interrupts_set // ctl_global_interrupts_enable()
        pop {r2}
        mov lr, r2
#endif
        bx lr

stack_overflow:
        movs r0, #10
        bl ctl_handle_error
