// CrossWorks Tasking Library - ARM specific code
//
// Copyright (c) 2004-2013 Rowley Associates Limited.
//
// This file may be distributed under the terms of the License Agreement
// provided with this software.
//
// THIS FILE IS PROVIDED AS IS WITH NO WARRANTY OF ANY KIND, INCLUDING THE
// WARRANTY OF DESIGN, MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE.

        .section .text.libctl, "ax", %progbits 
        .code 32
        .align 0
        .syntax unified
  
        .global ctl_private_init_registers               
        .global ctl_private_reschedule_from_api_call           
        .global ctl_exit_isr 
        .global ctl_private_init_thread_local_storage
        .global ctl_private_get_stack_start
        .global ctl_private_get_thread_local_storage
        .global __aeabi_read_tp

      .type ctl_private_get_stack_start, function
ctl_private_get_stack_start:
      ldr r0, =__stack_start__
      bx lr

      .type ctl_private_get_thread_local_storage, function
ctl_private_get_thread_local_storage:
      ldr r0, =__tbss_start__      
      bx lr

/*
  user stack layout - high to low address
      psr    +15*4
      r15    +14*4
      r14    +13*4
      r12    +12*4
      r3     +11*4
      ...
      r0     +8*4
      r11    +7*4
      ....
  sp->r4     +0*4

  user stack layout - high to low address with FP saved
      fpscr
      d7
      ....
      d0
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
      d15/d31
      ....
sp+1/3->d8
*/

// void ctl_private_init_registers(Task *t, 
//                            void *(*entrypoint)(void *),
//                            void *parameter)
        .type ctl_private_init_registers, function
ctl_private_init_registers:      
        stmdb r13!, {r0}    // save t for later
        ldr r0, [r0]        // r0 = t->stackPointer
#ifdef __ARM_EABI__
        bic r0, r0, #0x7
#endif
        mrs r12, cpsr
        bic r12, #0x3f
        tst r1, #0x1        // test the bottom bit of the entrypoint
        orrne r12, #0x3f    // THUMB in system mode
        orreq r12, #0x1f    // ARM in system mode
        str r12, [r0, #-4]! // push psr           
        str r1, [r0, #-4]!  // push pc value (entrypoint)
        ldr r3, =ctl_task_return
        str r3, [r0, #-4]!  // push lr value (exitpoint)
        mov r12, #12
        str r12, [r0, #-4]! // push r12 value
        mov r12, #3
        str r12, [r0, #-4]! // push r3 value
        mov r12, #2
        str r12, [r0, #-4]! // push r2 value
        mov r12, #1
        str r12, [r0, #-4]! // push r1 value
        str r2, [r0, #-4]!  // push r0 value (parameter)
        // save r11-r4
        mov r1, #11
l0:
        str r1, [r0, #-4]!
        sub r1, r1, #1
        cmp r1, #3
        bne l0         
        
        ldm r13!, {r1}
        str r0, [r1]       // t->stackPointer=r0

        bx lr

ctl_task_return:
        ldr r1, =ctl_task_die;
        bx r1

// void ctl_private_init_thread_local_storage(Task *t)
        .type ctl_private_init_thread_local_storage, function
ctl_private_init_thread_local_storage:
        // zero tbss        
        ldr r0, [r0, #4]   // r0 = thread_local_storage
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

        .type __aeabi_read_tp, function
__aeabi_read_tp:
        ldr r0, =ctl_task_executing    
        ldr r0, [r0]
        cmp r0, #0        
        ldreq r0, =__tbss_start__
        ldrne r0, [r0, #4]       
        sub r0, r0, #8
        bx lr

        .type ctl_private_reschedule_from_api_call, function
ctl_private_reschedule_from_api_call:  
        mrs r1, cpsr
        bic r0, r1, #0x1f
        orr r0, r0, #0x12|0x80 // irq mode, IRQ disabled
        msr cpsr_cxsf, r0
        ldr lr, =ctl_private_reschedule_from_api_call_return       
        stmdb sp!, {r0-r3, r12, lr}        
        msr spsr_cxsf, r1
        b do_switch_if_needed

        .type ctl_exit_isr, function
ctl_exit_isr:
        // if (r0) {spsr, r0-r12, lr} are on the irq stack ctl v1 style
        // change to ctl v2 style of {r0-r3, r12, user_pc}
        cmp r0, #0
        addne sp, #4
        ldmne sp!, {r0-r12, lr}
        subne lr, #4
        stmdbne sp!, {r0-r3, r12, lr}
        // if (--ctl_interrupt_count==0 && ctl_reschedule_on_last_isr_exit) 
        //   ctl_reschedule_on_last_isr_exit = 0
        //   do_switch_if_needed
        ldr r0, =ctl_interrupt_count
        ldrb r1, [r0]
        subs r1, r1, #1
        strb r1, [r0]
        bne no_switch_needed
        ldr r0, =ctl_reschedule_on_last_isr_exit
        ldrb r1, [r0]
        cmp r1, #0
        beq no_switch_needed
        mov r1, #0
        strb r1, [r0]

#if defined(__ARM_ARCH_VFP__) || defined(__ARM_ARCH_VFP3_D16__) || defined(__ARM_ARCH_VFP4_D16__) || defined(__ARM_ARCH_FPV5_SP_D16__)
#define HAS_VFP16
#elif defined(__ARM_ARCH_VFP3_D32__) || defined(__ARM_ARCH_VFP4_D32__) || defined(__ARM_ARCH_FP_ARMv8__)
#define HAS_VFP32
#endif

do_switch_if_needed:
        // running on irq stack with irq disabled, {r0-r3, r12, user_pc} are on irq stack       
        ldr r0, =ctl_private_reschedule
        mov lr, pc
        bx r0
        cmp r0, #0
        beq no_switch_needed
        // r0 points to the new task to run
        // save registers of the running task
        stmdb sp, {sp, lr}^ // *(sp-4) has user_lr, *(sp-8) has user_sp
        ldr r1, [sp, #-8]   // r1 == user_sp

        // check there's enough room
        ldr r2, =ctl_task_executing
        ldr r2, [r2]
        ldr r2, [r2, #8]
#if defined(HAS_VFP16)
        sub r3, r1, #(16+32)*4
#elif defined(HAS_VFP32)
        sub r3, r1, #(16+64)*4
#else
        sub r3, r1, #16*4
#endif
        cmp r2, r3
        itt cs
        movcs r0, #10
        blcs ctl_handle_error

#if defined(HAS_VFP16) || defined(HAS_VFP32)
        vmrs r2, fpscr
        stmdb r1!, {r2}
        vstmdb r1!, {d0-d7}
#endif
        ldr r3, [sp, #-4]   // r3 == user_lr
        ldr r2, [sp, #4*4]  // r2 == saved r12        
        ldr r12, [sp, #5*4] // r12 == user_pc
        mrs r14, spsr       // r14 == user_cpsr
        bic r14, r14, #0xC0 // ensure that IRQ and FIQ are enabled
        stmdb r1!, {r2, r3, r12, r14}  // push user_sp {r12,user_lr,user_pc,user_cpsr}
        ldm sp!, {r2, r3, r12, r14}  // pop irq_sp {r0-r3}
        stmdb r1!, {r2, r3, r12, r14}  // push user_sp {r0-r3} 
        stmdb r1!, {r4-r11}            // push user_sp {r4-r11} 
#if defined(HAS_VFP16)
        vstmdb r1!, {d8-d15}
        add r1, #1
#elif defined(HAS_VFP32)
        vstmdb r1!, {d8-d15}
        vstmdb r1!, {d16-d31}
        add r1, #3
#endif
        add sp, #8                     // irq_sp empty
        // ctl_task_executing->stack_pointer = user_stack
        ldr r2, =ctl_task_executing
        ldr r3, [r2]
        str r1, [r3]

        // ctl_task_executing = r0
        str r0, [r2]
        // restore registers from new task
        ldr lr, [r0]     
#if defined(HAS_VFP16)
        tst lr, #1
        bicne lr, #1
        vldmne lr!, {d8-d15}
        addne r0, lr, #(16+17)*4   // r0 == saved_sp
        addeq r0, lr, #16*4   // r0 == saved_sp
#elif defined(HAS_VFP32)
        tst lr, #3
        bicne lr, #3
        vldmne lr!, {d16-d31}
        vldmne lr!, {d8-d15}        
        addne r0, lr, #(16+17)*4   // r0 == saved_sp
        addeq r0, lr, #16*4   // r0 == saved_sp
#else         
        add r0, lr, #16*4   // r0 == saved_sp
#endif
        ldr r1, [lr, #13*4] // r1 == saved_lr
        stmdb sp!, {r0,r1}  // push irq_sp { saved_sp, saved_lr }
#if 0 // ARM920T/ARM946 doesn't like this instruction
        ldm sp, {r13,r14}^ // user_sp = saved_sp, user_lr = saved_lr
        nop
        add sp, #8
#else
        ldm sp, {r13}^
        nop
        add sp, #4
        ldm sp, {r14}^
        nop
        add sp, #4
#endif
#if defined(__ARM_ARCH_6__) || defined(__ARM_ARCH_7A__) || defined(__ARM_ARCH_7R__)
        // rfe will restore cpsr from stack
#else
        ldr r0, [lr, #15*4]
        msr spsr_cxsf, r0
#endif
        // r4-r11, r0-r3, r12
        ldm lr!, {r4-r11}    // pop user_sp {r4-r11}
        ldm lr!, {r0-r3,r12} // pop user_sp {r0-r3,r12}
#if defined(HAS_VFP16) || defined(HAS_VFP32)
        pushne {lr}
        addne lr, lr, #3*4
        vldmne lr!, {d0-d7}
        ldrne lr, [lr]
        vmsrne fpscr, lr
        popne {lr}
#endif        
#if defined(__ARM_ARCH_6__) || defined(__ARM_ARCH_7A__) || defined(__ARM_ARCH_7R__)
        add lr, lr, #4
        rfe lr
#else
        ldr lr, [lr, #4]
        movs pc, lr
#endif

no_switch_needed:
        ldm sp!, {r0-r3, r12, lr}
        movs pc, lr
 
ctl_private_reschedule_from_api_call_return:
        bx lr
end:
  .type ctl_private_reschedule_from_api_call_return, function
  .section .debug_frame,"",%progbits
  // CIE
.Lframe0:
  .4byte .LECIE0-.LSCIE0 // length
.LSCIE0:
  .4byte 0xffffffff // CIE_id
  .byte	0x1         // version
  .ascii "\000"     // augmentation
  .uleb128 0x1      // code_alignment_factor
  .sleb128 -4       // data_alignment_factor
  .byte 0xe         // r14
  .byte	0xc         // DW_CFA_def_cfa
  .uleb128 0xd      // register
  .uleb128 0x0      // offset
  .align 2
.LECIE0:
  // FDE
.LSFDE0:
  .4byte  .LEFDE0-.LASFDE0 // length
.LASFDE0:
  .4byte .Lframe0   // CIE_pointer
  .4byte ctl_private_reschedule_from_api_call_return     // initial_location
  .4byte end-ctl_private_reschedule_from_api_call_return  // address_range
  .align 2
.LEFDE0:
