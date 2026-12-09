/* File: CANFrame.i */
%module "CANFrame"

%{
#include "BaseProtocol\CANFrame.h"
%}

%include <HamJet\arrayClasses.i>

%nspace HamJet::Protocols::BaseProtocol::CANFrame;
%include "BaseProtocol\CANFrame.h"
