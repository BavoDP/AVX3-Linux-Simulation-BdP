// Copyright (c) 2004-2013 Rowley Associates Limited.
//
// This file may be distributed under the terms of the License Agreement
// provided with this software.
//
// THIS FILE IS PROVIDED AS IS WITH NO WARRANTY OF ANY KIND, INCLUDING THE
// WARRANTY OF DESIGN, MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE.

#include <string.h>
#include <ctl_api.h>

CTL_TASK_t main_task, timer_task, blink_task;
CTL_EVENT_SET_t e1;

#define CALLSTACKSIZE 16 // this is only required for AVR builds
#define TIMER_STACKSIZE (32+CTL_CPU_STATE_WORD_SIZE)
#define BLINK_STACKSIZE (32+CTL_CPU_STATE_WORD_SIZE)
unsigned timer_stack[TIMER_STACKSIZE];
unsigned blink_stack[BLINK_STACKSIZE];

__thread unsigned int v;

void 
timer(void *p)
{  
  while (1)
    {      
      ctl_timeout_wait(ctl_get_current_time() + ctl_get_ticks_per_second());  
      ctl_events_set_clear(&e1, 1, 0);
      v++;
    }  
}

void 
blink(void *p)
{  
  unsigned led = 0xFFFFFFFF;
  while (1)
    { 
      ctl_events_wait(CTL_EVENT_WAIT_ALL_EVENTS, &e1, 1, 0, 0);     
      ctl_events_set_clear(&e1, 0, 1);  
      ctl_board_set_leds(led);
      led ^= 0xFFFFFFFF;
      v++;   
    }
}

void
ctl_handle_error(CTL_ERROR_CODE_t e)
{
  while (1);
}

int main(void)
{
  ctl_board_init();
  ctl_task_init(&main_task, 255, "main");
  ctl_start_timer(ctl_increment_tick_from_isr);  
  ctl_task_run(&timer_task, 1, timer, 0, "timer", TIMER_STACKSIZE, timer_stack, CALLSTACKSIZE);
  ctl_task_run(&blink_task, 1, blink, 0, "blink", BLINK_STACKSIZE, blink_stack, CALLSTACKSIZE);
  ctl_task_set_priority(&main_task, 0);
  while (1)
    {
      v++;
    }
  return 0;
}
