/* File: CANComms.i */
%module "HamJet_Protocol_Interop_v1_Python"
%{
#include <stdint.h>
%}

%include <stdint.i>
%include <windows.i>

%include "HamRTime/Interoperability/Python/HamRTime/Utilities/CRC32STM.i"

%include "HJDataUtilities/Interoperability/Python/HJDataUtilities/Packer.i"
%include "HJDataUtilities/Interoperability/Python/HJDataUtilities/Unpacker.i"