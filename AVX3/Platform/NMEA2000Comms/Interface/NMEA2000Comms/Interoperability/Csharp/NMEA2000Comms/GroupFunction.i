/* File: GroupFunction.i */
%module(directors="1") "GroupFunction"

%{
#include "NMEA2000Comms/GroupFunction.h"
%}

// This is necessary as C# SWIG doesn't support multiple inheritance 
// so we can't generate a proper wrapper for it,
// but we'll get a warning (401) if we don't give it something...
%ignore HamJet::RTE::Collections::LinkedListNode;
class HamJet::RTE::Collections::LinkedListNode {};

%nspace HamJet::Comms::NMEA2000::GroupFunction;
// Make it so that we can override virtual functions
%feature ("director") GroupFunction;
%include "NMEA2000Comms/GroupFunction.h"
