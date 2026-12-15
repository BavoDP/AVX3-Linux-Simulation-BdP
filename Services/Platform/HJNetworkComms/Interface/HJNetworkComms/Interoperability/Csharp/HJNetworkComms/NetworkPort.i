/* File: NetworkPort.i */
%module "NetworkPort"

%{
#include "HJNetworkComms/NetworkPort.h"
%}

// This is necessary as C# SWIG doesn't support multiple inheritance 
// so we can't generate a proper wrapper for it,
// but we'll get a warning (401) if we don't give it something...
%ignore NetworkPortDiagnostics;
class NetworkPortDiagnostics {};

%nspace HamJet::Comms::Network::NetworkPort;
%include "HJNetworkComms/NetworkPort.h"