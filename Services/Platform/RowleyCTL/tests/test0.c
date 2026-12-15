// Copyright (c) 2004-2013 Rowley Associates Limited.
//
// This file may be distributed under the terms of the License Agreement
// provided with this software.
//
// THIS FILE IS PROVIDED AS IS WITH NO WARRANTY OF ANY KIND, INCLUDING THE
// WARRANTY OF DESIGN, MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE.
//
// test0
// A CTL application that creates two tasks that wait on a timer whilst the main task loops.

#include <string.h>
#include <ctl_api.h>

CTL_TASK_t mainTask,other1Task,other2Task;
int othercount;

#define CALLSTACKSIZE 16 // this is only required for AVR builds
#define STACKSIZE (32+CTL_CPU_STATE_WORD_SIZE)
unsigned other1Stack[STACKSIZE], other2Stack[STACKSIZE];

void 
other(void *p)
{
  while (1)
    {
      othercount++;
      ctl_timeout_wait(ctl_get_current_time()+ctl_get_ticks_per_second());      
    }  
}

void
ctl_handle_error(CTL_ERROR_CODE_t e)
{
  while (1);
}

int
main(void)
{  
  ctl_board_init();  
  // turn main into a task
  ctl_task_init(&mainTask, 255, "main");
  // start the timer running
  ctl_start_timer(ctl_increment_tick_from_isr);
  // let the tasks go - add 1 to the stack to keep the marker value
  ctl_task_run(&other1Task, 1, other, 0, "other1", STACKSIZE, other1Stack, CALLSTACKSIZE);
  ctl_task_run(&other2Task, 1, other, 0, "other2", STACKSIZE, other2Stack, CALLSTACKSIZE);
  // drop down to lowest priority to let everything run
  ctl_task_set_priority(&mainTask, 0);
  // main now becomes the idle task - this could go into low-power mode if supported by the processor
  while (1)
    {
      ;
    }
}
