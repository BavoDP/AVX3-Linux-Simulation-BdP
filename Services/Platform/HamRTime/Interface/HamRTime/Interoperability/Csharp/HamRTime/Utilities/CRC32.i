/* File: CRC32.i */
%module "CRC32"

%{
#include "HamRTime\Utilities\CRC32.h"
%}

%nspace HamJet::RTE::Utilities::CRC32;
%include "HamRTime\Utilities\CRC32.h"