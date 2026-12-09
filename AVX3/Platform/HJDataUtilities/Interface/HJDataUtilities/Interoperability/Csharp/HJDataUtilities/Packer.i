/* File: Packer.i */
%module "Packer"

%{
#include "HJDataUtilities/Packer.h"
%}

%include <HamJet/arrayClasses.i>

%nspace HamJet::Data::Utilities;

%include "HJDataUtilities/IPackable.h"

%rename(NativePacker) Packer;
%include "HJDataUtilities/Packer.h"
