/* File: FormattedMessage.i */
%module "FormattedMessage"

%{
#include "BaseProtocol/FormattedMessage.h"
%}

%include <HamJet/arrayClasses.i>

%nspace HamJet::Protocols::BaseProtocol::FormattedMessage;
%nspace HamJet::Protocols::BaseProtocol::MessageFormat;
%include "BaseProtocol/FormattedMessage.h"
