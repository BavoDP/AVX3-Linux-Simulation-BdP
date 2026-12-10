// Rowley CrossWorks, runtime support.
//
//  Copyright (c) 2001-2025 Rowley Associates Limited.
//
// This file may be distributed under the terms of the License Agreement
// provided with this software.
//
// THIS FILE IS PROVIDED AS IS WITH NO WARRANTY OF ANY KIND, INCLUDING THE
// WARRANTY OF DESIGN, MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE.

function allocated(start, end)
{
  while (start < end)
    {
      var s = TargetInterface.peekWord(start);
      WScript.Echo(s.toString() + " bytes allocated at 0x" + (start+4).toString(16) + "\n");
      start += s;
    }
}

function heapwalk()
{   
  var heap_start = Debug.evaluate("__heap_start__");
  var heap_end = Debug.evaluate("__heap_end__");
  var heap_size = Debug.evaluate("__heap_size__");
  var heap = Debug.evaluate("heap");
  if (heap == 0)
    {
      WScript.Echo("heap is full\n");
      allocated(heap_start, heap_end);      
    }
  else if (heap == heap_start && TargetInterface.peekWord(heap_start+4)==heap_size)
    {
      WScript.Echo("heap is empty "+heap_size+ " bytes free\n");
    }
  else  
    {
      var freelist = [];
      var h = heap;
      while (h)
        {
          var n = TargetInterface.peekWord(h);
          var s = TargetInterface.peekWord(h+4);
          WScript.Echo(s.toString()+ " bytes free at 0x"+h.toString(16)+"\n");
          freelist.push(h);
          freelist.push(h+s);
          h = n;
        }
      freelist.sort(function(a, b){return a-b});
      s = heap_start;
      for (i=0;i<freelist.length;i+=2)
        {
          if (s != freelist[i])
            allocated(s, freelist[i]);
          s = freelist[i+1];
        }
      allocated(s, heap_end);
    }
} 

