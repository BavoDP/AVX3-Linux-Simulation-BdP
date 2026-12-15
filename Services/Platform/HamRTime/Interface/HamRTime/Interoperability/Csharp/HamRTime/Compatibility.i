/* File: Compatibility.i */
%module "Compatibility"

%{
#include "HamRTime\Compatibility.h"
#include "HamRTime\Junk.h"
%}

%include "HamRTime\Junk.h"

/* Compatibility has issues (ironically with compatibility) with its preprocessor
   of TOOLCHAIN_MSVS_v120 which I didnt work out, hence its not included. This is
   here so that Junk.h is included. */