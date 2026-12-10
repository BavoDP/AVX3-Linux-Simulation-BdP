/* File: LoopbackPort.i */
%module "LoopbackPort"

%{
#include "HJNetworkComms/LoopbackPort.h"
%}

%nspace HamJet::Comms::Network::LoopbackPort;
%include "HJNetworkComms/LoopbackPort.h"