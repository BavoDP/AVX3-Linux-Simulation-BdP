/// A map of Electrical System Notifications to Electrical System Function
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ErrorAndNotificationsGen/Source/ErrorAndNotificationsGen.py
/// XML Model:
///     BuildTools/CodeGen/ErrorAndNotificationsGen/Source/ErrorAndNotificationsCodeModel.py
/// Generator Command Line:
///     -t Templates/ElectricalSystemNotificationDatabase.h.tmpl -o Interface/Generated/ElectricalSystemNotificationDatabase.h -d ../../Platform/AVX3Types/Definitions/Types.xml,../../Platform/HJTypes/Definitions/Types.xml,../../Platform/XCTypes/Definitions/Types.xml ../../Platform/AVX3NotificationDefinitions/ElectricalSystemErrorsAndNotifications.xml ../../Platform/AVX3NotificationDefinitions/NotificationDatabase.xml
///



#pragma once

#include "HamRTime/Collections/StaticMap.h"
#include "AVX3Types/Types.h"
#include "HJTypes/Types.h"

namespace AVX3
{
    using ElectricalSystemComponentMap = HamJet::RTE::Collections::StaticMap<HamJet::Types::AVX3Types::NotificationID,
                                                                             HamJet::Types::HJTypes::ElectricalSystemComponent>;
    class ElectricalSystemNotificationDatabase
    {
    public:
        static constexpr uint32_t Count = 157;
        static const ElectricalSystemComponentMap ComponentMap[Count];
    };
}