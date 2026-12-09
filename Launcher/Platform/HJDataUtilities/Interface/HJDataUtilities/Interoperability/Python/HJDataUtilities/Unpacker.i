/* File: Unpacker.i */
%module "Unpacker"

%{
#include "HJDataUtilities/Unpacker.h"
%}

%include <HamJet/arrayClasses.i>

%include "HJDataUtilities/IPackable.h"

%rename("Data_Utilities_Unpacker") HamJet::Data::Utilities::Unpacker;
%include "HJDataUtilities/Unpacker.h"