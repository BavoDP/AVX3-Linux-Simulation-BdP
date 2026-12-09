/* File: ProtocolDefinitions.i */
%module "ProtocolDefinitions"

%{
#include "ISO11783Protocol/ProtocolDefinitions.h"
%}

%nspace HamJet::Protocols::ISO11783Protocol::Address;
%nspace HamJet::Protocols::ISO11783Protocol::Priority;
%include "ISO11783Protocol/ProtocolDefinitions.h"