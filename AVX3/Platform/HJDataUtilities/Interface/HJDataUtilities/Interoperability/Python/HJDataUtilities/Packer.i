/* File: Packer.i */
%module "Packer"

%{
#include "HJDataUtilities/Packer.h"
%}

%include <HamJet/arrayClasses.i>

%include "HJDataUtilities/IPackable.h"

%rename("Data_Utilities_Packer") HamJet::Data::Utilities::Packer;
%include "HJDataUtilities/Packer.h"