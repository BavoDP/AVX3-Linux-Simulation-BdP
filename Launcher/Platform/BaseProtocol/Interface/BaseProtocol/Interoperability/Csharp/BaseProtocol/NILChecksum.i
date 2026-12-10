/* File: NILChecksum.i */
%module "NILChecksum"

%{
#include "BaseProtocol/NILChecksum.h"
%}

%nspace HamJet::Protocols::BaseProtocol::NILChecksum;
%include "BaseProtocol/NILChecksum.h"
