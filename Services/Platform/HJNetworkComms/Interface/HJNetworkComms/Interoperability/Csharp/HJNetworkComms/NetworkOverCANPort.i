/* File: NetworkOverCANPort.i */
%module "NetworkOverCANPort"

%{
#include "HJNetworkComms/NetworkOverCANPort.h"
%}

%nspace HamJet::Comms::Network::NetworkOverCANPort;
%include "HJNetworkComms/NetworkOverCANPort.h"