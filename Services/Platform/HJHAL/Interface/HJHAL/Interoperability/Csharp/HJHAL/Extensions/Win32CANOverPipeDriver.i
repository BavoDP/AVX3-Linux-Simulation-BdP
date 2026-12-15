/* File: Win32CANOverPipeDriver.i */
%module "EventGroup"

%{
#include "HJHAL\Extensions\Win32CANOverPipeDriver.h"
#include "HJHAL\CANDriver.h"
%}

%nspace HamJet::Drivers::CANOverPipeDriver;
// Import base class to supress warnings, but don't actually generate interface
%import "HamRTime/Extensions/Comms/Win32DataHandler.h";
// Supress a warning about multiple inheritence not being supported in C#
// For the purposes of the C# interface we don't care that CANOverPipeDriver inherits from DataHandler
%warnfilter(833) CANOverPipeDriver;
%ignore Dispatch;
%ignore Connected;
%include "HJHAL\Extensions\Win32CANOverPipeDriver.h"