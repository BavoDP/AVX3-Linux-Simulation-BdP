/* File: PDUBuffer.i */
%module "PDUBuffer"

%{
#include "ISO11783Comms/PDUBuffer.h"
%}

%nspace HamJet::Comms::ISO11783::PDUBuffer;
%include "ISO11783Comms/PDUBuffer.h"
