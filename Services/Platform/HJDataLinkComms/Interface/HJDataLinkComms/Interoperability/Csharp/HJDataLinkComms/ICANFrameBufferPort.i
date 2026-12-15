/* File: ICANFrameBufferPort.i */
%module "ICANFrameBufferPort"

%{
#include "HJDataLinkComms/ICANFrameBufferPort.h"
%}

// Don't generate Send and Fetch as we don't want to have to SWIG CANFrameBuffer
// Instead use NetworkPort'
%ignore HamJet::Comms::DataLink::ICANFrameBufferPort::Send;
%ignore HamJet::Comms::DataLink::ICANFrameBufferPort::Fetch;

// This is necessary as C# SWIG doesn't support multiple inheritance 
// so we can't generate a proper wrapper for it,
// but we'll get a warning (401) if we don't give it something...
%ignore CANFrameBufferPortDiagnostics;
class CANFrameBufferPortDiagnostics {};

%nspace HamJet::Comms::DataLink::ICANFrameBufferPort;
%include "HJDataLinkComms/ICANFrameBufferPort.h"
