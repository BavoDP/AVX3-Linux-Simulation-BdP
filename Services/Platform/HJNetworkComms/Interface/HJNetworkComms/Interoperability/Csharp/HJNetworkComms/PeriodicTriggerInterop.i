/* File: PeriodicTriggerInterop.i */
%module "PeriodicTriggerInterop"

%{
#include "HJNetworkComms/Interoperability/Csharp/PeriodicTriggerInterop.h"
%}

%nspace HamJet::Comms::Network::PeriodicTriggerInterop;
%include "HJNetworkComms/Interoperability/Csharp/PeriodicTriggerInterop.h"
