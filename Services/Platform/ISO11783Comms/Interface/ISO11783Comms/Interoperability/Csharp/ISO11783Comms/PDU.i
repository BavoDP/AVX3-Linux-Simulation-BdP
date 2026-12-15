/* File: PDU.i */
%module "PDU"

%{
#include "ISO11783Comms/PDU.h"
%}

%nspace HamJet::Comms::ISO11783::PDU;
%include "ISO11783Comms/PDU.h"
