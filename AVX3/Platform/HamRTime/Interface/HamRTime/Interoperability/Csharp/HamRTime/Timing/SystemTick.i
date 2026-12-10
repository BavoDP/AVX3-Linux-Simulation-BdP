/* File: SystemTick.i */
%module "SystemTick"

%{
#include "HamRTime\Timing\SystemTick.h"
%}

%nspace HamJet::RTE::Timing::SystemTick;
%include "HamRTime\Timing\SystemTick.h"
