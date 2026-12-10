// CrossWorks Tasking Library - Cortex M3/M4 specific code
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
#if defined(__USE_SVC__)
      .global SVC_Handler
#endif
      .global PendSV_Handler
      .global PendSV_ISR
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

  user stack layout - high to low address with FP saved
      fpscr
      s15
      ....
      s0
      psr
      r15
      r14
      r12
      r3
      ....
      r0
      r11
      ....
      r4
      s31
      ....
sp+1->s16
*/

// void ctl_private_init_registers(Task *t, 
//                            void *(*entrypoint)(void *),
//                            void *parameter)
        .thumb_func
ctl_private_init_registers:
        stmfd r13!, {r0}     // save t for later       
        ldr r0, [r0]         // r0=t->stackPointer
#ifdef __ARM_EABI__
        bic r0, r0, #0x7        
#endif
        mov r3, #(1<<24)
        str r3, [r0, #-4]!   // push cpsr  
        str r1, [r0, #-4]!   // push pc value (entry point)           
        ldr r3, =ctl_task_return
        str r3, [r0, #-4]!   // push lr value (exit point)        
        mov r3, #12
        str r3, [r0, #-4]!   // push r12 value
        mov r3, #3
        str r3, [r0, #-4]!   // push r3 value
        mov r3, #2
        str r3, [r0, #-4]!   // push r2 value
        mov r3, #1
        str r3, [r0, #-4]!   // push r1 value
        str r2, [r0, #-4]!   // push r0 value (parameter)
        // save r11-r4
        mov r1, #11         
l0:        
        str r1, [r0, #-4]!       
        sub r1, r1, #1
        cmp r1, #3
        bne l0

        ldmfd r13!, {r1}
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
        ldr r0, [r0, #4]   // r0 = stack_start
        ldr r1, =__tbss_end__
        ldr r2, =__tbss_start__ // r1=n
        sub r1, r1, r2
        add r1, r0 // r1 = tbss_end
        mov r2, #0 // r2=0
l1:
        cmp r0, r1
        beq l2
        strb r2, [r0], #1
        b l1
l2:
        // init tdata
        ldr r1, =__tdata_load_end__
        ldr r2, =__tdata_load_start__
        subs r1, r1, r2
        it eq
        bxeq lr
        // r2 = src, r0 = dest, r1 = count
l3:
        ldrb r3, [r2], #+1
        strb r3, [r0], #+1
        subs r1, r1, #1
        bne l3
        // align r0
        add r0, #3
        and r0, #-4
        bx lr

        .thumb_func
__aeabi_read_tp:
        ldr r0, =ctl_task_executing
        ldr r0, [r0]
        cmp r0, #0
        ite eq
        ldreq r0, =__tbss_start__
        ldrne r0, [r0, #4]
        sub.w r0, r0, #8
        bx lr

        .thumb_func
ctl_private_reschedule_from_api_call:
#if defined(__USE_SVC__)
        svc 0
        bx lr
#else
        ldr r0, =0xe000ed04
        ldr r1, =#(1<<28) // PENDSVSET
        str r1, [r0]
        dsb
        isb
        bx lr
#endif

#if defined(__USE_SVC__)
        .thumb_func
SVC_Handler:
#endif
        .thumb_func
PendSV_Handler:
        .thumb_func
PendSV_ISR:
        .thumb_func
PendSV:       
        push {lr}
#if !defined(__NO_USE_INTRINSICS__)
        mov r0, #0x80
#ifdef Errata837070
        cpsid i
#endif
        msr basepri, r0
#ifdef Errata837070
        cpsie i
#endif
#else
        ldr r0, =0
        bl ctl_global_interrupts_set // ctl_global_interrupts_disable()      
#endif
        bl ctl_private_reschedule
        pop {lr}
        cmp r0, #0
        beq no_switch_needed
        
        // save registers to process stack pointer
        mrs r1, psp
        // check there's enough room
        ldr r2, =ctl_task_executing
        ldr r2, [r2]
        ldr r2, [r2, #8]
#if defined(__ARM_ARCH_FPV4_SP_D16__) || defined(__ARM_ARCH_FPV5_SP_D16__) || defined(__ARM_ARCH_FPV5_D16__)
        sub r3, r1, #(8+8)*4
#else
        sub r3, r1, #8*4
#endif
        cmp r2, r3
        itt cs
        movcs r0, #10
        blcs ctl_handle_error

        stmfd r1!, {r4-r11}
#if defined(__ARM_ARCH_FPV4_SP_D16__) || defined(__ARM_ARCH_FPV5_SP_D16__) || defined(__ARM_ARCH_FPV5_D16__)
        // save the high FP registers if required
        tst lr, #0x10
        ittt eq
        vstmdbeq r1!, {s16-s31}
        // set the bottom bit of the saved stack pointer to indicate that FP registers have been saved
        addeq r1, #1
        // ensure that bit[4] of EXC_RETURN is set
        orreq lr, #0x10
#endif                
        // ctl_task_executing->stack_pointer = stack
        ldr r2, =ctl_task_executing
        ldr r3, [r2]
        str r1, [r3]
        // ctl_task_executing = r0
        str r0, [r2]
        // restore registers from new task        
        ldr r1, [r0]
#if defined(__ARM_ARCH_FPV4_SP_D16__) || defined(__ARM_ARCH_FPV5_SP_D16__) || defined(__ARM_ARCH_FPV5_D16__)
        // check the bottom bit of the saved stack pointer and clear it, restore FP registers and clear bit[4] of EXC_RETURN if required
        tst r1, #0x1
        ittt ne
        bicne r1, #0x1
        vldmiane r1!,{s16-s31}        
        bicne lr, #0x10
#endif
        ldmfd r1!, {r4-r11}
        msr psp, r1
#if defined(PSPLIM)
        ldr r1, [r0, #4]
        msr psplim, r1
#endif

no_switch_needed:        
#if !defined(__NO_USE_INTRINSICS__)
        mov r0, #0x00
        msr basepri, r0
#else
        push {lr}
        ldr r0, =1
        bl ctl_global_interrupts_set // ctl_global_interrupts_enable()
        pop {lr}
#endif        
        bx lr
