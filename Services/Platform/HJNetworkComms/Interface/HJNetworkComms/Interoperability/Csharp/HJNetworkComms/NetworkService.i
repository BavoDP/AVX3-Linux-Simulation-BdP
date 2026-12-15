/* File: NetworkService.i */
%module "NetworkService"

%{
#include "HJNetworkComms/NetworkService.h"
%}

%nspace HamJet::Comms::Network::NetworkService;
%include "HJNetworkComms/NetworkService.h"