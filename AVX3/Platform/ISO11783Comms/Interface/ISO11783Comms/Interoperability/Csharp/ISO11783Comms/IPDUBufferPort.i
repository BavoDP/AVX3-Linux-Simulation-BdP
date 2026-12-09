/* File: IPDUBufferPort.i */
%module "IPDUBufferPort"

%{
#include "ISO11783Comms/IPDUBufferPort.h"
%}

%nspace HamJet::Comms::ISO11783::IPDUBufferPort;
%include "ISO11783Comms/IPDUBufferPort.h"
