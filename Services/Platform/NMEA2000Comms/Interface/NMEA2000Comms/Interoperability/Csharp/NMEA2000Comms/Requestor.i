/* File: Requestor.i */
%module(directors="1")  "Requestor"

%{
#include "NMEA2000Comms/Requestor.h"
%}

%nspace HamJet::Comms::NMEA2000::Requestor;

// Make it so that we can override virtual functions
%feature ("director") HamJet::Comms::NMEA2000::Requestor;

// Ensure that C#'s garbage collector doesn't collect the BaseParameterPairs
// from C#, as the underlying C++ class expects it to live till OnRemove.
// See http://www.swig.org/Doc3.0/CSharp.html#CSharp_memory_management_objects
//
%typemap(csin) HamJet::Protocols::BaseProtocol::BaseParameterPairs *pfields "getCPtrAndAddReference($csinput)"
%typemap(cscode) HamJet::Comms::NMEA2000::Requestor %{
  private HamJet.Protocols.BaseProtocol.BaseParameterPairs fieldsReference;
  private global::System.Runtime.InteropServices.HandleRef getCPtrAndAddReference(HamJet.Protocols.BaseProtocol.BaseParameterPairs fields) {
    fieldsReference = fields;
    return HamJet.Protocols.BaseProtocol.BaseParameterPairs.getCPtr(fields);
  }
%}

%include "NMEA2000Comms/Requestor.h"
