/* File: ISettable.i */
%module "ISettable"

%{
#include "HamRTime/Blocking/ISettable.h"
%}

%nspace HamJet::RTE::Blocking::ISettable;
%include "HamRTime/Blocking/ISettable.h"