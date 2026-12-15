/*****************************************************************************
 * Copyright (c) 2012, Rowley Associates Limited.                            *
 *                                                                           *
 * This file may be distributed under the terms of the License Agreement     *
 * provided with this software.                                              *
 *                                                                           *
 * THIS FILE IS PROVIDED AS IS WITH NO WARRANTY OF ANY KIND, INCLUDING THE   *
 * WARRANTY OF DESIGN, MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE. *
 *****************************************************************************/

// This is a CTL example of auto preserving the VFP register state

#include <string.h>
#include <ctl_api.h>

CTL_TASK_t main_task, new_task;

#define CALLSTACKSIZE 16 // this is only required for AVR builds
#ifdef __ARM_ARCH_VFP3_D32__
#define STACKSIZE 64+65
#else
#define STACKSIZE 64+33
#endif
unsigned new_task_stack[1+STACKSIZE+1];

void 
new_task_code(void *p)
{  
  double v=10;
  while (1)
    {      
      // task logic goes here      
      v++;
      ctl_task_reschedule();
    }  
}

void
ctl_handle_error(CTL_ERROR_CODE_t e)
{
  while (1);
}

void 
buttonPressedISR(void)
{
  static double v = 30;
  v++;
}

int main(void)
{
  double v=20; 
  ctl_board_init();
  ctl_task_init(&main_task, 255, "main"); // create subsequent tasks whilst running at the highest priority.
  ctl_start_timer(ctl_increment_tick_from_isr); // start the timer 
  ctl_board_on_button_pressed(buttonPressedISR);
  memset(new_task_stack, 0xcd, sizeof(new_task_stack));  // write known values into the stack
  new_task_stack[0]=new_task_stack[1+STACKSIZE]=0xfacefeed; // put marker values at the words before/after the stack
  ctl_task_run(&new_task, 1, new_task_code, 0, "new_task", STACKSIZE, new_task_stack+1, CALLSTACKSIZE);
  ctl_task_set_priority(&main_task, 1);
  while (1)
    {    
      // power down can go here if supported      
      v++;
      ctl_task_reschedule();
    }
  return 0;
}
