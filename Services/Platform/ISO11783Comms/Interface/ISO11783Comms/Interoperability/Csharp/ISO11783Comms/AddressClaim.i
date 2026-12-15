/* File: AddressClaim.i */
%module "AddressClaim"

%{
#include "ISO11783Comms/AddressClaimSTM.h"
%}

%nspace HamJet::Comms::ISO11783::AddressClaimNameData;
%nspace HamJet::Comms::ISO11783::AddressClaimSTM;

// Suppress the warning about not knowing about the BaseAddressClaimSTM base class
// -- we don't actually care at this level
%warnfilter(401) AddressClaimSTM;

// Ignore some of the inconvenient functions we don't need to call in C# anyway
// Just plain ignore isn't good enough as this seems to apply globally, so unrelated functions like
// Requestor::Start get removed with the naive approach. This ignores based on the fully qualified name.
%rename("$ignore", regextarget=1, fullname=1) "HamJet::Comms::ISO11783::AddressClaimSTM::Configure";
%rename("$ignore", regextarget=1, fullname=1) "HamJet::Comms::ISO11783::AddressClaimSTM::Start";
%rename("$ignore", regextarget=1, fullname=1) "HamJet::Comms::ISO11783::AddressClaimSTM::Changed";
%rename("$ignore", regextarget=1, fullname=1) "HamJet::Comms::ISO11783::AddressClaimSTM::Emit";
%rename("$ignore", regextarget=1, fullname=1) "HamJet::Comms::ISO11783::AddressClaimSTM::StateChanged";
%rename("$ignore", regextarget=1, fullname=1) "HamJet::Comms::ISO11783::AddressClaimSTM::SignalEmitted";

%include "ISO11783Comms/AddressClaimSTM.h"