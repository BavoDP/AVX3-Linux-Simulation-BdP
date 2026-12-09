/// An Electrical System Error Based Status is an XCTypes "MonitoredStatus" value, based on the presence of certain ElectricalSystemErrorIDs.
/// Preferentially, if any Errors within the alarmErrorIDs set are present (matching the given subCode) the status will be Alarm.
/// If not, the Errors within the warningErrorID set are checked, and if any are present, the status will be Warning.
/// If none of the relevant Errors with a matching subCode are present the status will be returned as OK.
/// This has the limitation that if there are Too Many Errors for the ElectricalSystemErrorController to deal with, a Warning or Alarm Status
/// will not be able to be detected even if the underlying component value is faulty.
/// This problem is shared with Alarms, so at least it will be consistent.
///

#pragma once

#include "AVX3Types/Types.h"
#include "XCTypes/Types.h"
#include "ElectricalSystemSubCode.h"
#include "HamRTime/Collections/Span.h"

namespace AVX3
{
    HamJet::Types::XCTypes::MonitoredStatus ElectricalSystemErrorBasedStatus( HamJet::RTE::Collections::Span<const HamJet::Types::AVX3Types::ElectricalSystemErrorID*> alarmErrorIDs,
                                                                              HamJet::RTE::Collections::Span<const HamJet::Types::AVX3Types::ElectricalSystemErrorID*> warningErrorIDs,
                                                                              ElectricalSystemSubCode subCode );
}
