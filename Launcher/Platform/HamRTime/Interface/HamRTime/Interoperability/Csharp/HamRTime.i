/* File: HamRTime.i */
%module "HamRTime_interop"
%{
#include <stdint.h>
#include <windows.h>
%}

%include <stdint.i>
%include <windows.i>

%include "HamRTime\Junk.i"
%include "HamRTime\Compatibility.i"
%include "HamRTime\Utilities\CRC32STM.i"