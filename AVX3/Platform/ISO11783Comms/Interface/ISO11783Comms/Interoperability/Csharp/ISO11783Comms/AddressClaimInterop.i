/* File: AddressClaimInterop.i */
%module "AddressClaimInterop"

%{
#include "ISO11783Comms/Interoperability/Csharp/AddressClaimInterop.h"
%}

%nspace HamJet::Comms::ISO11783::AddressClaimInterop;

%include "ISO11783Comms/Interoperability/Csharp/AddressClaimInterop.h"
