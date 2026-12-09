/* File: BusPort.i */
%module "BusPort"

%{
#include "HJDataLinkComms/BusPort.h"
%}

// Don't generate Send and Fetch as we don't want to have to SWIG CANFrameBuffer
// Instead use NetworkPort'
%ignore BusPort::Send;
%ignore BusPort::Fetch;

// This is necessary as C# SWIG doesn't support multiple inheritance 
// so we can't generate a proper wrapper for it,
// but we'll get a warning (401) if we don't give it something...
%ignore BusPortDiagnostics;
class BusPortDiagnostics {};

%nspace HamJet::Comms::DataLink::BusPort;
%include "HJDataLinkComms/BusPort.h"