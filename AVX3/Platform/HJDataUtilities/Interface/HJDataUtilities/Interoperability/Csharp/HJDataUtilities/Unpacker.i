/* File: Unpacker.i */
%module "Unpacker"

%{
#include "HJDataUtilities/Unpacker.h"
%}

%include <HamJet/arrayClasses.i>

%nspace HamJet::Data::Utilities;

%include "HJDataUtilities/IPackable.h"

%rename(NativeUnpacker) Unpacker;
%include "HJDataUtilities/Unpacker.h"