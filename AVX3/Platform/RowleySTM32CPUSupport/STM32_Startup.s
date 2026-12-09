/*****************************************************************************
 * Copyright (c) 2007 - 2014 Rowley Associates Limited.                      *
 *                                                                           *
 * This file may be distributed under the terms of the License Agreement     *
 * provided with this software.                                              *
 *                                                                           *
 * THIS FILE IS PROVIDED AS IS WITH NO WARRANTY OF ANY KIND, INCLUDING THE   *
 * WARRANTY OF DESIGN, MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE. *
 *****************************************************************************/

/*****************************************************************************
 *                           Preprocessor Definitions
 *                           ------------------------
 *
 * STARTUP_FROM_RESET
 *
 *   If defined, the program will startup from power-on/reset. If not defined
 *   the program will just loop endlessly from power-on/reset.
 *
 *   This definition is not defined by default on this target because the
 *   debugger is unable to reset this target and maintain control of it over the
 *   JTAG interface. The advantage of doing this is that it allows the debugger
 *   to reset the CPU and run programs from a known reset CPU state on each run.
 *   It also acts as a safety net if you accidently download a program in FLASH
 *   that crashes and prevents the debugger from taking control over JTAG
 *   rendering the target unusable over JTAG. The obvious disadvantage of doing
 *   this is that your application will not startup without the debugger.
 *
 *   We advise that on this target you keep STARTUP_FROM_RESET undefined whilst
 *   you are developing and only define STARTUP_FROM_RESET when development is
 *   complete.
 *
 * __NO_SYSTEM_INIT
 *
 *   If defined, the SystemInit() function will NOT be called. By default SystemInit()
 *   is called after reset to enable the clocks and memories to be initialised
 *   prior to any C startup initialisation.
 *
 * VECTORS_IN_RAM
 *
 *   If defined then the exception vectors are copied from Flash to RAM
 *
 * __TARGET_*
 *
 *  Interrupt vectors table selection
 *
 * __NO_FPU
 *
 *   If defined do NOT turn on the FPU for F4xx/F3xx parts
 *
 * __NO_RUNFAST_MODE
 *
 *   If defined do NOT turn on flush-to-zero and default NaN modes
 *
 *****************************************************************************/

.macro ISR_HANDLER name=
  .section .vectors, "ax"
  .word \name
  .section .init, "ax"
  .thumb_func
  .weak \name
\name:
1: b 1b /* endless loop */
.endm

.macro ISR_RESERVED
  .section .vectors, "ax"
  .word 0
.endm

  .syntax unified
  .global reset_handler

/*CWFH: Provide a stubbed-out "Boot-Block" that simply jumps to the application.
    This can be used to allow code built in Release configuration to run at
    power-up on boards without a Boot-Loader.
    If you want to use it, you will need to instruct the Linker to 'Keep' the
    'boot_block_stub' symbol. */
  .section .boot_vectors, "ax"
  .code 16
  .global boot_block_stub

boot_block_stub:
  .word __stack_end__
#ifdef STARTUP_FROM_RESET
  .word reset_handler
#else
  .word reset_wait
#endif /* STARTUP_FROM_RESET */
/*END:CWFH*/

  .section .vectors, "ax"
  .code 16
  .global _vectors

_vectors:
g_pfnVectors:
__vector_table:
  .word __stack_end__
#ifdef STARTUP_FROM_RESET
  .word reset_handler
#else
  .word reset_wait
#endif /* STARTUP_FROM_RESET */
/*CWFH: Replace the use of ISR_HANDLER for these exceptions with Handlers for
     each different exception type (so the main code can work it out later). */
/* OLD Code...
ISR_HANDLER NMI_Handler
ISR_HANDLER HardFault_Handler
ISR_HANDLER MemManage_Handler
ISR_HANDLER BusFault_Handler
ISR_HANDLER UsageFault_Handler
ISR_RESERVED
ISR_RESERVED
ISR_RESERVED
ISR_RESERVED
ISR_HANDLER SVC_Handler
/*CWFH: NEW Code... */
  .word NMI_Handler
  .word HardFault_Handler
  .word MemManage_Handler
  .word BusFault_Handler
  .word UsageFault_Handler
  .word 0 // Reserved
  .word 0 // Reserved
  .word 0 // Reserved
  .word 0 // Reserved
  .word SVC_Handler

  .section .init, "ax"
  .thumb_func
NMI_Handler:
  mov r1, #2                // ID = this vector number
load_reset_vector_id:
  /* Disable interrupts */
  cpsid i
  /* Store the reset vector identifier (from r1) in a safe place. */
  /* NOTE that this is just a number - it is up to application
     code to map this to a cause of reset. */
  ldr r0, =CortexMResetVectorId
  strh r1, [r0]
  /* Set SYSRESETREQ bit in AIRC to do the actual RESET */
  ldr r0, =0xE000ED0C
  ldr r1, =0x05FA0004
  str r1, [r0]
loop_forever:
  nop
  b loop_forever

  .thumb_func
HardFault_Handler:
  mov r1, #3                // ID = this vector number
  /* HardFault Handler stores PC/LR information */
load_reset_fault_data:
  /* Determine which stack we are using (MSP or PSP) */
  movs r0, #4
  movs r2, lr
  tst r0, r2
  beq read_MSP
  mrs r0, psp
  b store_data
read_MSP:
  mrs r0, msp
store_data:
  ldr r2, [r0, #20]
  sub r2, #3
  ldr r3, =CortexMResetFaultLR
  str r2, [r3]
  ldr r2, [r0, #24]
  ldr r3, =CortexMResetFaultPC
  str r2, [r3]
  /* Load and save CFSR */
  ldr r0, =0xE000ED28
  ldr r2, [r0]
  ldr r3, =CortexMResetFaultCFSR
  str r2, [r3]
  b load_reset_vector_id

  .thumb_func
MemManage_Handler:
  mov r1, #4                // ID = this vector number
  /* MemManage Fault Handler stores PC/LR information */
  b load_reset_fault_data

  .thumb_func
BusFault_Handler:
  mov r1, #5                // ID = this vector number
  /* BusFault Handler stores PC/LR information */
  b load_reset_fault_data

  .thumb_func
UsageFault_Handler:
  mov r1, #6                // ID = this vector number
  /* UsageFault Handler stores PC/LR information */
  b load_reset_fault_data

  .thumb_func
SVC_Handler:
  /* 'SVC' Call Handler does NOT store PC/LR information - instead
    it stores the SVC code alongside the Vector ID. This is what is
    used for Trace::Assert() so we already have the Assertion Record. */
  /* Determine which stack we are using (MSP or PSP) */
  movs r0, #4
  movs r2, lr
  tst r0, r2
  beq svc_read_MSP
  mrs r0, psp               // Get the stack
  b svc_store_data
svc_read_MSP:
  mrs r0, msp               // Get the stack
svc_store_data:
  ldr r1, [r0, #24]         // Get the stacked PC
  ldrb r1, [r1, #-2]        // Get the operand from the SVC instruction
  lsl r1, #8                // Store in upper 8 bits
  orr r1, #11               // OR in this vector number
  b load_reset_vector_id

/*END:CWFH - End of NEW code */
ISR_HANDLER DebugMon_Handler
ISR_RESERVED
ISR_HANDLER PendSV_Handler
ISR_HANDLER SysTick_Handler
#include __VECTORS
  .section .vectors, "ax"
_vectors_end:

#ifdef VECTORS_IN_RAM
  .section .vectors_ram, "ax"
_vectors_ram:
  .space _vectors_end-_vectors, 0
#endif

  .section .init, "ax"
  .thumb_func

reset_handler:

/*CWFH: We NEVER use their SystemInit() function, so we comment this out
    instead of polluting our pre-processor definitions. */
/*
#ifndef __NO_SYSTEM_INIT
#if defined(__ARM_ARCH_8M_MAINLINE__) || defined(__ARM_ARCH_81M_MAINLINE__)
  ldr r0, =__stack_start__
  msr msplim, r0
  ldr r0, =__stack_end__
  mov sp, r0
#else
  ldr r0, =__RAM_segment_end__
  mov sp, r0
#endif
  bl SystemInit
#endif
*/
/*END:CWFH*/

#ifdef VECTORS_IN_RAM
  ldr r0, =__vectors_load_start__
  ldr r1, =__vectors_load_end__
  ldr r2, =_vectors_ram
l0:
  cmp r0, r1
  beq l1
  ldr r3, [r0]
  str r3, [r2]
  adds r0, r0, #4
  adds r2, r2, #4
  b l0
l1:
#endif

#if !defined(__NO_FPU) && !defined(__SOFTFP__)
  // Enable CP11 and CP10 with CPACR |= (0xf<<20)
  movw r0, 0xED88
  movt r0, 0xE000
  ldr r1, [r0]
  orrs r1, r1, #(0xf << 20)
  str r1, [r0]
#ifndef __NO_RUNFAST_MODE
  isb
  dsb
  vmrs r0, fpscr
  orrs r0, r0, #(0x3 << 24) // FZ and DN
  vmsr fpscr, r0
  // clear the CONTROL.FPCA bit
  mov r0, #0
  msr control, r0
  // FPDSCR similarly
  movw r1, 0xEF3C
  movt r1, 0xE000
  ldr r0, [r1]
  orrs r0, r0, #(0x3 << 24) // FZ and DN
  str r0, [r1]
#endif
#endif

#ifndef __ARM_ARCH_6M__
  /* Configure vector table offset register */
  ldr r0, =0xE000ED08
#ifdef VECTORS_IN_RAM
  ldr r1, =_vectors_ram
#else
  ldr r1, =_vectors
#endif
  str r1, [r0]
#endif

#ifdef __SYSTEM_STM32F4XX
  /* Ensure the CCM Data RAM is ENABLED! */
  ldr r0, =0x40023830
  ldr r1, =0x00100000
  str r1, [r0]
#endif

  b _start

/*CWFH: We NEVER use their SystemInit() function, so we comment this out
    instead of polluting our pre-processor definitions. */
/*
#ifndef __NO_SYSTEM_INIT
  .thumb_func
  .weak SystemInit
SystemInit:
  bx lr
#endif
*/
/*END:CWFH*/

#ifndef STARTUP_FROM_RESET
  .thumb_func
reset_wait:
1: b 1b /* endless loop */
#endif /* STARTUP_FROM_RESET */

/*CWFH: Specialist reset support. */
  .section .warm_reset_safe
/*An array of 2 uint16's for doing the 'Reset to Boot' */
  .global BootReset
BootReset:
/* Reserved for 'Boot Reset Magic Number' */
  .short 0
/* Reserved for 'Boot Reset Reset Count' (Delay Multiplier) */
  .short 0
/* Cortex-M3/4 processor Reset Vector Id  - so main code knows which type of reset
    it was. Must be in 'warm_reset_safe' section so neither Boot-Loader
    nor Start-up code messes with it (so we can reliably detect 'Reset-To-Boot'). */
  .global CortexMResetVectorId
CortexMResetVectorId:
  .short 0
/* Reserved for 'Boot Run Reason' */
  .short 0
/* There are 8 bytes remaining in this 16-byte section! */
  .long 0
  .long 0

  .section .non_init
/* Records of what triggered an abnormal Reset.
    Must be in 'non_init' section so they will survive the Reset - but don't need
    to survive a 'Reset-To-Boot'. */
/* Hard/Mem-Manage/Bus/Usage-Fault Program Counter (pc) position */
  .global CortexMResetFaultPC
CortexMResetFaultPC:
  .long 0
/* Hard/Mem-Manage/Bus/Usage-Fault Link Register (lr) contents */
  .global CortexMResetFaultLR
CortexMResetFaultLR:
  .long 0
/* Hard/Mem-Manage/Bus/Usage-Fault Configurable Fault Status Register (CFSR) */
  .global CortexMResetFaultCFSR
CortexMResetFaultCFSR:
  .long 0
/*END:CWFH*/
