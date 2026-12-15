/* File: GroupFunctionManager.i */
%module "GroupFunctionManager"

%{
#include "NMEA2000Comms/GroupFunctionManager.h"
%}

%nspace HamJet::Comms::NMEA2000::GroupFunctionManager;
%include "NMEA2000Comms/GroupFunctionManager.h"
