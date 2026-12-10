/// MBU-specific notification lamp database
/// PENDING: code-gen this using NotificationDatabase.xml
///

// Includes
#include "NotificationLamp.h"

using namespace HamJet::Types::AVX3Types;
using namespace HamJet::RTE::Collections;

namespace AVX3
{
    const StaticMap<NotificationID, NotificationData::NotificationLevel> NotificationLamp::NotificationMap[] =
    {
        { NotificationID::AlarmJETanchorFault, NotificationData::NotificationLevel::Alarm },
        { NotificationID::AlarmJETanchorPoorGPSQuality, NotificationData::NotificationLevel::Alarm },
        { NotificationID::WarnJETanchorNoDifferentialGPS, NotificationData::NotificationLevel::Warning },
        { NotificationID::AlarmJETanchorMaximumThrust, NotificationData::NotificationLevel::Alarm },
        { NotificationID::WarnJETanchorMaximumThrust, NotificationData::NotificationLevel::Warning },
        { NotificationID::AlarmJETanchorCannotHoldPosition, NotificationData::NotificationLevel::Alarm },
        { NotificationID::WarnJETanchorCannotHoldPosition, NotificationData::NotificationLevel::Warning },
        { NotificationID::AlarmJETanchorCannotHoldHeading, NotificationData::NotificationLevel::Alarm },
        { NotificationID::WarnJETanchorCannotHoldHeading, NotificationData::NotificationLevel::Warning },
        { NotificationID::AlarmDisallowedGPSSoftwareVersion, NotificationData::NotificationLevel::Alarm },
        { NotificationID::AlarmJETanchorPrecludedFault, NotificationData::NotificationLevel::Alarm }
    };
    const uint_fast8_t NotificationLamp::NotificationMapCount = NUM_ELEMS( NotificationMap );
}
// namespace AVX3
