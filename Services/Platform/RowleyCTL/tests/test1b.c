// Copyright (c) 2008-2013 Rowley Associates Limited.
//
// This file may be distributed under the terms of the License Agreement
// provided with this software.
//
// THIS FILE IS PROVIDED AS IS WITH NO WARRANTY OF ANY KIND, INCLUDING THE
// WARRANTY OF DESIGN, MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE.
//
// test1a 
// A CTL application that creates two tasks that wait on an mutex whilst the main task loops.
// This application illustrates the use of a mutex to share access to a resource.

#include <ctl_api.h>
#include <string.h>

CTL_TASK_t mainTask,other1Task,other2Task;
int othercount;

#define CALLSTACKSIZE 16 // this is only required for AVR builds
#define STACKSIZE (32+CTL_CPU_STATE_WORD_SIZE)
unsigned other1Stack[STACKSIZE], other2Stack[STACKSIZE];
CTL_MUTEX_t mutex;

void 
other(void *p)
{
  unsigned v=0;
  while (1)
    {
      v++;
      ctl_mutex_lock(&mutex, 0, 0);
      ctl_mutex_lock(&mutex, 0, 0);
      ctl_timeout_wait(ctl_get_current_time()+ctl_get_ticks_per_second()/2);
      v++;
      v--;     
      ctl_mutex_unlock(&mutex);
      ctl_mutex_unlock(&mutex);   
      ctl_timeout_wait(ctl_get_current_time()+ctl_get_ticks_per_second()/2);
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
  int i;
  ctl_board_init();
  ctl_task_init(&mainTask, 255, "main"); 
  ctl_start_timer(ctl_increment_tick_from_isr);
  ctl_mutex_init(&mutex);
  ctl_task_run(&other1Task, 1, other, 0, "other1", STACKSIZE, other1Stack, CALLSTACKSIZE);
  ctl_task_run(&other2Task, 2, other, 0, "other2", STACKSIZE, other2Stack, CALLSTACKSIZE);
  ctl_task_set_priority(&mainTask, 0);
  while (1)
    {
      ;
    }
}
