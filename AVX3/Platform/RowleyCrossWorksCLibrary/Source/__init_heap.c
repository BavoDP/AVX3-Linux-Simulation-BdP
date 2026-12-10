// Rowley CrossWorks, runtime support.
//
//  Copyright (c) 2001-2025 Rowley Associates Limited.
//
// This file may be distributed under the terms of the License Agreement
// provided with this software.
//
// THIS FILE IS PROVIDED AS IS WITH NO WARRANTY OF ANY KIND, INCLUDING THE
// WARRANTY OF DESIGN, MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE.

#if defined(__SES_ARM) || defined(__SES_RISCV)
void __SEGGER_RTL_init_heap(void *, unsigned);
#endif

#ifdef WITH_END_ESTACK_MIN_HEAP_SIZE

// Requires linker symbol definitions
//
// __heap_start__=_end
// __heap_end__=_end+_Min_Heap_Size

__attribute__((__constructor__))
static void __init_heap(void)
{
  extern unsigned _end;
  extern unsigned _Min_Heap_Size;
#if defined(__SES_ARM) || defined(__SES_RISCV) 
  __SEGGER_RTL_init_heap(&_end, (unsigned)&_Min_Heap_Size);
#else 
  (&_end)[0] = 0;
  (&_end)[1] = (unsigned)&_Min_Heap_Size;
#endif  
}

#endif

#ifdef WITH_HEAPBASE_HEAPLIMIT

// Requires linker symbol definitions
//
// __heap_start__=__HeapBase
// __heap_end__=__HeapLimit

__attribute__((__constructor__))
static void __init_heap(void)
{
  extern unsigned __HeapBase;
  extern unsigned __HeapLimit;
#if defined(__SES_ARM) || defined(__SES_RISCV)
  __SEGGER_RTL_init_heap(&__HeapBase, (unsigned char *)&__HeapLimit-(unsigned char *)&__HeapBase);
#else
  (&__HeapBase)[0] = 0;
  (&__HeapBase)[1] = (unsigned char *)&__HeapLimit-(unsigned char *)&__HeapBase;
#endif
}
#endif
