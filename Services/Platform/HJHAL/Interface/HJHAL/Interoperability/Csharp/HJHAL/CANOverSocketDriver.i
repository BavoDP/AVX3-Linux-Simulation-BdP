/* File: CANOverSocketDriver.i */
%module "IFunctor"

%{
#include "HJHAL\CANOverSocketDriver.h"
#include "HJHAL\CANDriver.h"
%}

%ignore CANRingOverSocketDriver;
%ignore RingDriver;
class RingDriver {};

%nspace HamJet::Drivers::CANOverSocketDriver;
%include "HJHAL\CANOverSocketDriver.h"