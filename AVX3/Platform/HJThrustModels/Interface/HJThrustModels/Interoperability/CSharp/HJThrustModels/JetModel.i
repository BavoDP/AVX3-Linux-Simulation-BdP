/* File: JetModel.i */
%include "typemaps.i"
%include "carrays.i"

%module "JetModel"

%{
#include "HJThrustModels/JetModel.h"
%}

%array_functions(HamJet::RTE::Utilities::Point2D,Point2DArray)

%nspace HamJet::Models::Control::JetModel;

/* Ignore the non-SWIG Init (and therefore the SWIG-unfriendly Lookup classes)*/
%ignore Init;
/* Ignore the (unused by swig) HJ-typed part of the interface to avoid needing to swig HJTypes */
%ignore NozzleAngleInDegrees;
%ignore ReverseExtensionInMeters;
%ignore JetSurfaceVariables;
%ignore CalculateJetSurfaceVariables;
%ignore CalculateThrusts;

%include "HJThrustModels/JetModel.h"

/* Generate template instances for the Result types. The name used matches the typedef in JetModel.h */
%template(Models_Control_FloatResult) HamJet::Models::Control::Result<float>;
%template(Models_Control_JetThrustEnvelopeResult) HamJet::Models::Control::Result<HamJet::Models::Control::JetThrustEnvelope>;

%template(Models_Control_JetVariablesResult) HamJet::Models::Control::Result<HamJet::Models::Control::JetVariables>;

%template(Models_Control_JetThrustInNewtonsResult) HamJet::Models::Control::Result<HamJet::Models::Control::JetThrustInNewtons>;
%template(Models_Control_UnityScalarJetThrustResult) HamJet::Models::Control::Result<HamJet::Models::Control::UnityScalarJetThrust>;
