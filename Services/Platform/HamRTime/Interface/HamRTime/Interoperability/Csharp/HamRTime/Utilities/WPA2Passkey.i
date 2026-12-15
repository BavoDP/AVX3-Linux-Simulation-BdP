/* File: WPA2Passkey.i */
%module "WPA2Passkey"

%{
#include "HamRTime/Utilities/WPA2Passkey.h"
%}

%include <HamJet/arrayClasses.i>

%nspace HamJet::RTE::Utilities::WPA2Passkey;
%include "HamRTime/Utilities/WPA2Passkey.h"