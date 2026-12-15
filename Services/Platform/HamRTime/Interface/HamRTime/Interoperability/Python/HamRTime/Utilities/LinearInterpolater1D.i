/* File: LinearInterpolater1D.i */
%module "LinearInterpolater1D"

%{
#include "HamRTime/Utilities/LinearInterpolater1D.h"
%}

%include "HamRTime/Utilities/LinearInterpolater1D.h"
/* Instantiate a few different versions of the template */
%template(LinearInterpolater1D15) HamJet::RTE::Utilities::LinearInterpolater1D<15>;
%template(LinearInterpolater1D11) HamJet::RTE::Utilities::LinearInterpolater1D<11>;
