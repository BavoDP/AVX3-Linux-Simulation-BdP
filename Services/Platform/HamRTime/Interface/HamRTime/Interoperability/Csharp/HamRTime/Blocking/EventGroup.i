/* File: EventGroup.i */
%module "EventGroup"

%{
#include "HamRTime/Blocking/EventGroup.h"
%}

%nspace HamJet::RTE::Blocking::EventGroup;
%include "HamRTime/Blocking/EventGroup.h"
