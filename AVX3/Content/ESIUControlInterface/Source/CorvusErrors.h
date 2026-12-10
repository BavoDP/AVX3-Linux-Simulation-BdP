/// Functions used internally to the Code-Gen CorvusErrorCheckers implementation,
/// and other places that need to map from a cycler to a component.
///

#pragma once

#include "CorvusESSModelManager.h"
#include "Cyclers.h"

namespace AVX3::CorvusErrors
{
    // The code-gen'd implementation for checking Corvus errors depends on having a set of functions/overloads satisfying the following:
    // 1) A function to Find the relevant component, based on the Cycler type, for each Cycler
    // 2) An overload set of ContainsAny functions, one per Flag type
    // 3) Type aliases so that the convention of <Some>FlagID-><Some>Flags works for code-gen:

    // 1) Find functions to direct the Cycler type to the correct component:
    inline const HamJet::Models::System::CorvusESS::BatteryStringGroup* Find( const BatteryStringGroupCycler& cycler )
    {
        if ( !HamJet::Types::IsValid( cycler.Scope() ) )
        {
            return nullptr;
        }

        auto& energyStorageSystemModel = CorvusESSModelManager::Instance().SystemModel();
        // We don't intend to support multiple Energy Storage Systems on a single ESIU, but if we ever did, this code would need to change.
        if ( cycler.Scope() != energyStorageSystemModel.Scope() )
        {
            // Should never happen, but just in case:
            _DEBUG_ASSERT_( false );
            return nullptr;
        }
        return energyStorageSystemModel.BatteryStringGroups().ItemIfExists( cycler.StringGroup() );
    }

    inline const HamJet::Models::System::CorvusESS::BatteryString* Find( const BatteryStringCycler& cycler )
    {
        if ( !HamJet::Types::IsValid( cycler.Scope() ) )
        {
            return nullptr;
        }

        auto& energyStorageSystemModel = CorvusESSModelManager::Instance().SystemModel();
        // We don't intend to support multiple Energy Storage Systems on a single ESIU, but if we ever did, this code would need to change.
        if ( cycler.Scope() != energyStorageSystemModel.Scope() )
        {
            // Should never happen, but just in case:
            _DEBUG_ASSERT_( false );
            return nullptr;
        }
        return energyStorageSystemModel.AllBatteryStrings().ItemIfExists( cycler.String() );
    }

    inline const HamJet::Models::System::CorvusESS::BatteryStack* Find( const BatteryStackCycler& cycler )
    {
        if ( !HamJet::Types::IsValid( cycler.Scope() ) )
        {
            return nullptr;
        }

        auto& energyStorageSystemModel = CorvusESSModelManager::Instance().SystemModel();
        // We don't intend to support multiple Energy Storage Systems on a single ESIU, but if we ever did, this code would need to change.
        if ( cycler.Scope() != energyStorageSystemModel.Scope() )
        {
            // Should never happen, but just in case:
            _DEBUG_ASSERT_( false );
            return nullptr;
        }
        // This code assumes that there are no duplicate Stacks to consider in the flattened BatteryStacks vector.
        static_assert( HamJet::Models::System::CorvusESS::SystemConstraints::MaximumBatteryStringGroupsPerStack == 1 );

        return energyStorageSystemModel.AllBatteryStacks().ItemIfExists( cycler.Stack() );
    }

    // 2) ContainsAny functions to direct the Flags to the correct accessor function:
    inline bool ContainsAny( const HamJet::Models::System::CorvusESS::BatteryStringGroup& stringGroup,
                             HamJet::Models::System::CorvusESS::BSCFaults1Flags flags )
    {
        return stringGroup.BatterySystemController().Faults1().ValueOr( {} ).ContainsAny( flags );
    }

    inline bool ContainsAny( const HamJet::Models::System::CorvusESS::BatteryStringGroup& stringGroup,
                             HamJet::Models::System::CorvusESS::BSCFaults2Flags flags )
    {
        return stringGroup.BatterySystemController().Faults2().ValueOr( {} ).ContainsAny( flags );
    }

    inline bool ContainsAny( const HamJet::Models::System::CorvusESS::BatteryStringGroup& stringGroup,
                             HamJet::Models::System::CorvusESS::BSCFaults3Flags flags )
    {
        return stringGroup.BatterySystemController().Faults3().ValueOr( {} ).ContainsAny( flags );
    }

    inline bool ContainsAny( const HamJet::Models::System::CorvusESS::BatteryStringGroup& stringGroup,
                             HamJet::Models::System::CorvusESS::Gen4BSCFaultFlags flags )
    {
        return stringGroup.BatterySystemController().Gen4Faults().ValueOr( {} ).ContainsAny( flags );
    }

    inline bool ContainsAny( const HamJet::Models::System::CorvusESS::BatteryStringGroup& stringGroup,
                             HamJet::Models::System::CorvusESS::Gen4BSCWarningFlags flags )
    {
        return stringGroup.BatterySystemController().Gen4Warnings().ValueOr( {} ).ContainsAny( flags );
    }

    inline bool ContainsAny( const HamJet::Models::System::CorvusESS::BatteryStringGroup& stringGroup,
                             HamJet::Models::System::CorvusESS::PackControllerStatusFlags flags )
    {
        return stringGroup.BatterySystemController().PackControllerStatus().ValueOr( {} ).ContainsAny( flags );
    }

    inline bool ContainsAny( const HamJet::Models::System::CorvusESS::BatteryString& string,
                             HamJet::Models::System::CorvusESS::BatteryString::BatteryStringStatusFlags flags )
    {
        return string.Gen4Status().ContainsAny( flags );
    }

    inline bool ContainsAny( const HamJet::Models::System::CorvusESS::BatteryString& string,
                             HamJet::Models::System::CorvusESS::BatteryString::Gen4StringWarningFlags flags )
    {
        return string.Warnings().ValueOr( {} ).ContainsAny( flags );
    }

    inline bool ContainsAny( const HamJet::Models::System::CorvusESS::BatteryString& string,
                             HamJet::Models::System::CorvusESS::BatteryString::Gen4StringFaultFlags flags )
    {
        return string.Faults().ValueOr( {} ).ContainsAny( flags );
    }

    inline bool ContainsAny( const HamJet::Models::System::CorvusESS::BatteryString& string,
                             HamJet::Models::System::CorvusESS::BatteryString::BatteryStringRedundancyStatusFlags flags )
    {
        return string.Gen4RedundancyStatus().ValueOr( {} ).ContainsAny( flags );
    }

    inline bool ContainsAny( const HamJet::Models::System::CorvusESS::BatteryString& string,
                             HamJet::Models::System::CorvusESS::BatteryString::StringPreChargeStatusFlags flags )
    {
        return string.PrechargeStatus().ContainsAny( flags );
    }

    inline bool ContainsAny( const HamJet::Models::System::CorvusESS::BatteryStack& stack,
                             HamJet::Models::System::CorvusESS::BatteryStack::StatusAlarmFlags flags )
    {
        return stack.StackAlarmStatus().ContainsAny( flags );
    }

    // All BatteryString ContainsAny functions can also be considered in aggregate:
    template <typename FlagsT>
    bool ContainsAny( HamJet::RTE::Collections::Span<HamJet::RTE::Collections::ConstVectorIterator<HamJet::Models::System::CorvusESS::BatteryString>> strings,
                      FlagsT flags )
    {
        return std::any_of( strings.begin(), strings.end(),
                            [flags] ( const HamJet::RTE::Collections::ConstVectorIterator<HamJet::Models::System::CorvusESS::BatteryString>& iterator )
                            {
                                return ContainsAny( iterator.Item(), flags );
                            } );
    }

    // 3) Type aliases so that the convention of <Some>FlagID-><Some>Flags works for code-gen:
    using Faults1Flags = HamJet::Models::System::CorvusESS::BSCFaults1Flags;
    using Faults2Flags = HamJet::Models::System::CorvusESS::BSCFaults2Flags;
    using Faults3Flags = HamJet::Models::System::CorvusESS::BSCFaults3Flags;

    using Gen4WarningsFlags = HamJet::Models::System::CorvusESS::Gen4BSCWarningFlags;
    using Gen4FaultsFlags = HamJet::Models::System::CorvusESS::Gen4BSCFaultFlags;

    using Gen4StringStatusFlags = HamJet::Models::System::CorvusESS::BatteryString::BatteryStringStatusFlags;
    using Gen4StringWarningsFlags = HamJet::Models::System::CorvusESS::BatteryString::Gen4StringWarningFlags;
    using Gen4StringFaultsFlags = HamJet::Models::System::CorvusESS::BatteryString::Gen4StringFaultFlags;
    using StringRedundancyStatusFlags = HamJet::Models::System::CorvusESS::BatteryString::BatteryStringRedundancyStatusFlags;
    using StringPreChargeStatusFlags = HamJet::Models::System::CorvusESS::BatteryString::StringPreChargeStatusFlags;
    using StackAlarmStatusFlags = HamJet::Models::System::CorvusESS::BatteryStack::StatusAlarmFlags;
}
