/* File: Event.i */
%module "Event"

%{
#include "HamRTime/Blocking/Event.h"
%}

%ignore Event(Event&& other);

%nspace HamJet::RTE::Blocking::Event;
%include "HamRTime/Blocking/Event.h"
