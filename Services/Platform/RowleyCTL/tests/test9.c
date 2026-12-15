// Copyright (c) 2010-2013 Rowley Associates Limited.
//
// This file may be distributed under the terms of the License Agreement
// provided with this software.
//
// THIS FILE IS PROVIDED AS IS WITH NO WARRANTY OF ANY KIND, INCLUDING THE
// WARRANTY OF DESIGN, MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE.
//
// test9
// A CTL application that creates N tasks of the same priority that do co-operative scheduling

#include <string.h>
#include <ctl_api.h>

#define N 4

char otherName[N][7];
CTL_TASK_t mainTask,otherTask[N];
CTL_TASK_t highTask;
int othercount;

#define CALLSTACKSIZE 16 // this is only required for AVR builds
#define STACKSIZE (32+CTL_CPU_STATE_WORD_SIZE)
unsigned otherStack[N][STACKSIZE];
unsigned highStack[STACKSIZE];

CTL_SEMAPHORE_t s1=0;

void 
other(void *p)
{
  while (1)
    {
      othercount++;
      ctl_task_reschedule();      
    }  
}

void
high(void *p)
{
  ctl_semaphore_wait(&s1, 0, 0);
}

void
ctl_handle_error(CTL_ERROR_CODE_t e)
{
  while (1);
}

int
main(void)
{  
  int i;
  ctl_board_init();  
  // turn main into a task
  ctl_task_init(&mainTask, 255, "main");
  // start the timer running
  ctl_start_timer(ctl_increment_tick_from_isr);
  // create a higher priority task  
  ctl_task_run(&highTask, 2, high, 0, "high", STACKSIZE, highStack, CALLSTACKSIZE);
  for (i=0;i<N;i++)
    {      
      strcpy(otherName[i], "other");
      otherName[i][5] = i+'0';
      otherName[i][6] = 0;
      ctl_task_run(&otherTask[i], 1, other, 0, otherName[i], STACKSIZE, otherStack[i], CALLSTACKSIZE);
    }
  // drop down to lowest priority to let everything run
  ctl_task_set_priority(&mainTask, 0);
  // main now becomes the idle task - this could go into low-power mode if supported by the processor
  while (1)
    {
      ;
    }
}
