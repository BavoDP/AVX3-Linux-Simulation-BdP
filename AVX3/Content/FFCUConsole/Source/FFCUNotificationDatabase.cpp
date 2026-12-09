/// FFCU-specific notification lamp database
/// PENDING: code-gen this using NotificationDatabase.xml
///

// Includes
#include "NotificationLamp.h"
#include "Context.h"

using namespace HamJet::Types;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::RTE::Collections;

namespace AVX3
{
    const StaticMap<NotificationID, NotificationData::NotificationLevel> NotificationLamp::NotificationMap[] =
    {
        { NotificationID::AlarmJETfighterPumpClutchActive, NotificationData::NotificationLevel::Alarm },
        { NotificationID::AlarmJETfighterThrottleInputFault, NotificationData::NotificationLevel::Alarm },
        { NotificationID::AlarmJETfighterOnOffInputFault, NotificationData::NotificationLevel::Alarm },
        { NotificationID::AlarmJETfighterThrottleIdleInputFault, NotificationData::NotificationLevel::Alarm },
        { NotificationID::WarnJETfighterExternalFaultInput, NotificationData::NotificationLevel::Warning },
        { NotificationID::AlarmJETfighterExternalThrottleDemandTooHigh, NotificationData::NotificationLevel::Alarm },
        { NotificationID::AlarmJETfighterExternalThrottleDemandTooLow, NotificationData::NotificationLevel::Alarm },
    };
    const uint_fast8_t NotificationLamp::NotificationMapCount = NUM_ELEMS( NotificationMap );
}
// namespace AVX3
