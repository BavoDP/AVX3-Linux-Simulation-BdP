/* File: CANDriver.i */
%module "EventGroup"

%{
#include "HJHAL/CANDriver.h"
%}

%nspace HamJet::Drivers::SendStatus;
%nspace HamJet::Drivers::CANDriver;
%include "HJHAL/CANDriverDiagnostics.h"
%include "HJHAL/CANDriver.h"
