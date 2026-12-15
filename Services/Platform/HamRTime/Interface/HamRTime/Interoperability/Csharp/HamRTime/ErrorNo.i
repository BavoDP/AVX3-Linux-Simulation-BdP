/* File: ErrorNo.i */
%module "ErrorNo"

%{
#include "HamRTime/ErrorNo.h"
%}

%include <HamJet/arrayClasses.i>

// Pending - In C++, ErrorNo is in the global namespace
// Is this what we want for C#? It seems a bit odd not to have
// a "using" directive..
%include "HamRTime/ErrorNo.h"
