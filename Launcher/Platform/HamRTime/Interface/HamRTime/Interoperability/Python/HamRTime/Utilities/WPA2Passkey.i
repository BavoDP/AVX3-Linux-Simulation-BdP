/* File: WPA2Passkey.i */
%module "WPA2Passkey"

%{
#include "HamRTime/Utilities/WPA2Passkey.h"
%}

%include <HamJet/arrayClasses.i>

%rename("RTE_Utilities_WPA2Passkey") HamJet::RTE::Utilities::WPA2Passkey;
%include "HamRTime/Utilities/WPA2Passkey.h"