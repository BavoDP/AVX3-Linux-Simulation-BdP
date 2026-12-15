/* File: CRC32STM.i */
%module "CRC32STM"

%{
#include "HamRTime/Utilities/CRC32STM.h"
%}

%rename("RTE_Utilities_CRC32STM") HamJet::RTE::Utilities::CRC32STM;
%include "HamRTime/Utilities/CRC32STM.h"
