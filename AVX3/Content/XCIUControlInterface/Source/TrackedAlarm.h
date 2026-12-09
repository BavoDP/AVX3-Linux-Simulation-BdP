#pragma once

#include "AVX3SystemModel/Layout/Source/ListSource.h"
#include "AVX3Types/Types.h"
#include "HamRTime/Utilities/ChangeDetection.h"
#include "XCTypes/Types.h"

#include "NotificationData.h"

namespace AVX3
{
   struct TrackedAlarm
    {
    public:
        // A useless default constructor - just here to satisfy the List constructor...
        TrackedAlarm() :
            ID( HamJet::Types::AVX3Types::NotificationID::None ),
            SubCode(),
            Level( NotificationData::NotificationLevel::None ),
            OwnerFunction( HamJet::Types::XCTypes::Function::Invalid ),
            OwnerInstance( 0 ),
            Origin( HamJet::Types::XCTypes::AlarmOrigin::NotApplicable ),
            Acknowledged( false ), Cleared( false ), Silenced( false ), Retriggered( false ),
            TriggerID( 0 )
        { }

        TrackedAlarm( HamJet::Types::AVX3Types::NotificationID id,
                      const HamJet::Models::SystemModels::AVX3::NotificationSubCode& subCode,
                      NotificationData::NotificationLevel level,
                      uint_fast8_t initialTriggerID = 0 ) :
            ID( id ),
            SubCode( subCode ),
            Level( level ),
            OwnerFunction( DetermineFunction( subCode ) ),
            OwnerInstance( DetermineInstance( subCode ) ),
            Origin( DetermineOrigin( subCode ) ),
            Acknowledged( false ), Cleared( false ), Silenced( false ), Retriggered( false ),
            TriggerID( initialTriggerID )
        { }

        const HamJet::Types::AVX3Types::NotificationID ID;
        const HamJet::Models::SystemModels::AVX3::NotificationSubCode SubCode;
        const NotificationData::NotificationLevel Level;
        const HamJet::Types::XCTypes::Function OwnerFunction;
        const uint8_t OwnerInstance;
        const HamJet::Types::XCTypes::AlarmOrigin Origin;
        bool Acknowledged;
        bool Cleared;
        bool Silenced;
        bool Retriggered;
        HamJet::RTE::Utilities::ChangeDetector<uint8_t> TriggerID;

        HamJet::Types::XCTypes::AlarmCode::BaseT AlarmCode() const { return (HamJet::Types::XCTypes::AlarmCode::BaseT) ID; }
        HamJet::Types::XCTypes::AlarmSubcode::BaseT AlarmSubcode() const;

    private:
        // AVX Alarm Sub-Code => XCP Alarm data mappings...
        static constexpr uint_fast8_t _OriginAreaMask = 0x38;
        static constexpr uint_fast8_t _OriginStationMask = 0x07;
        static constexpr uint_fast8_t _OriginPositionMask = 0xE0;
        static constexpr uint_fast8_t _OriginControlSetMask = 0x1C;
        static constexpr uint_fast8_t _OriginControlTypeMask = 0x03;
        // For most Alarms, the Subcode can consist of Location, Mode, Action and Input Target
        // (though in practice not all at the same time)
        static constexpr uint16_t _SubcodeHasLocation = 0x0008;
        static constexpr uint16_t _SubcodeLocationMask = 0x0007;
        static constexpr uint16_t _SubcodeHasModeAndAction = 0x0800;
        static constexpr uint16_t _SubcodeActionMask = 0x0300;
        static constexpr uint16_t _SubcodeModeMask = 0x00F0;
        static constexpr uint16_t _SubcodeHasInputTarget = 0x8000;
        static constexpr uint16_t _SubcodeInputTargetMask = 0x7000;
        // For Alarms with a Source of Electrical System Error Controller the SubCode
        // can consist of:
        //    - An Electrical-System Scope and System Instance and SubSystem Instance
        //      (if the _SubCodeHasSystemandSubsystemInstance bit is set)
        //    - An Electrical-System Scope and Instance
        //      (if the  _SubCodeHasSystemandSubsystemInstance bit is NOT set)
        // Note that Electrical System SubCodes overlap with Mode and Input, but we never set those simultaneously
        // with Electrical System Scope and Instance
        static constexpr uint16_t _SubcodeElectricalSystemScopeMask = 0x00F0;
        static constexpr uint16_t _SubcodeInstanceMask = 0x7F00;
        static constexpr uint16_t _SubcodeSystemInstanceMask = 0x0700;
        static constexpr uint16_t _SubcodeSubSystemInstanceMask = 0x7800;
        static constexpr uint16_t _SubcodeHasSystemAndSubSystemInstance = 0x8000;

        static HamJet::Types::XCTypes::Function DetermineFunction( const HamJet::Models::SystemModels::AVX3::NotificationSubCode& subCode );
        static uint_fast8_t DetermineInstance( const HamJet::Models::SystemModels::AVX3::NotificationSubCode& subCode );
        static HamJet::Types::XCTypes::AlarmOrigin::BaseT DetermineOrigin(
        const HamJet::Models::SystemModels::AVX3::NotificationSubCode& subCode );
    };
}
