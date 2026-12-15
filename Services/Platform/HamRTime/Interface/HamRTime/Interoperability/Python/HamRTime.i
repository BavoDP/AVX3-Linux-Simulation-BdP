/* File: HamRTime.i */
%module "HamRTime_interop"
%{
#include <stdint.h>
%}

%include <stdint.i>
%include <windows.i>

%include "HamRTime\Utilities\CRC32STM.i"
%include "HamRTime\Utilities\Packer.i"
%include "HamRTime\Utilities\Unpacker.i"