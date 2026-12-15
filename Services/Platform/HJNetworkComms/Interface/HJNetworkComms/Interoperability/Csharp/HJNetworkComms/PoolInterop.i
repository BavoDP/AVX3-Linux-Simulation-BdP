/* File: PoolInterop.i */
%module "PoolInterop"

%{
#include "HJNetworkComms/Interoperability/Csharp/PoolInterop.h"
%}

%nspace HamJet::Comms::Network::PoolInterop;
%include "HJNetworkComms/Interoperability/Csharp/PoolInterop.h"
