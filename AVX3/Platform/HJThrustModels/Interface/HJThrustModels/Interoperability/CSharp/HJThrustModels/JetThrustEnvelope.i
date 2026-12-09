/* File: JetThrustEnvelope.i */
%module "JetThrustEnvelope"

%{
#include "HJThrustModels/JetThrustEnvelope.h"
%}

%nspace HamJet::Models::Control::JetThrustEnvelope;
%include "HJThrustModels/JetThrustEnvelope.h"
