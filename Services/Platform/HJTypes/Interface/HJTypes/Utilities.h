/// Utility functions for operating on HJ Types.
///

#pragma once

// Includes
#include <stdint.h>
#include "HJTypes/Types.h"


namespace HamJet::Types::HJTypes::Utilities
{
    /// Utility functions for operating on HJ Types.
    ///

    constexpr bool ButtonIsUsable( const HamJet::Types::HJTypes::ButtonState state )
    {
        // Button is NOT usable when it is
        //  - Not there (NotFitted), or
        //  - Not sure (Unknown), or
        //  - Not bounce back
        return ( state == HamJet::Types::HJTypes::ButtonState::IsUp ) ||
               ( state == HamJet::Types::HJTypes::ButtonState::IsPressed ) ||
               ( state == HamJet::Types::HJTypes::ButtonState::IsHeld );
    }

    bool IsPortSide( const HamJet::Types::HJTypes::PropulsionLineLocation location );
    bool IsStarboardSide( const HamJet::Types::HJTypes::PropulsionLineLocation location );
    HamJet::Types::HJTypes::PropulsionLineLocation CounterLocation( const HamJet::Types::HJTypes::PropulsionLineLocation location );
    bool IsConnected( const HamJet::Types::HJTypes::EnergyStorageSystemStatus status );
    bool IsOK( GenericStatus status );
    bool IsNotOK( GenericStatus status );
    bool IsOpenOrNotOK( SwitchState state );
    bool IsClosedOrNotFitted( SwitchState state );
    bool IsOffOrError( Discrete state );
    bool IsOffOrOn( Discrete state );
    bool IsOnOrError( Discrete state );
    /// Combine two operational statuses into a single status.
    ///   - If they are the same, returns that status.
    ///   - If either is NotFitted, returns the other.
    ///   - If either is Invalid, returns Invalid.
    ///   - If one is Online and the other is PendingOnline, returns PendingOnline.
    ///   - If either is PendingOffline, returns PendingOffline.
    ///   - Otherwise, returns Offline.
    ///
    OperationalStatus CombinedStatus( OperationalStatus status1, OperationalStatus status2 );

    /// Aggregate an operational status with an existing aggregated status.
    /// Note that the aggregation rules are slightly different here to CombinedStatus:
    ///   - If either status is Online the aggregated status will be Online.
    ///   - Or else the aggregated status will be PendingOnline if either is PendingOnline.
    ///   - Or else the aggregated status will be Offline if either is Offline.
    ///   - Otherwise the aggregated status will be unchanged
    void AggregateStatusAnyOnline( OperationalStatus status, OperationalStatus& aggregatedStatus );

    constexpr bool GearIsNeutral( HamJet::Types::HJTypes::GearboxState gear )
    {
        // We don't include 'Not Fitted' as that effectively counts as 'Drive' (ALWAYS engaged)...
        return ( gear == HamJet::Types::HJTypes::GearboxState::Neutral ) ||
               ( gear == HamJet::Types::HJTypes::GearboxState::AutoNeutral );
    }

    constexpr bool GearIsDrive( HamJet::Types::HJTypes::GearboxState gear )
    {
        // We include 'Not Fitted' as that effectively counts as 'Drive' (ALWAYS engaged)...
        return ( gear == HamJet::Types::HJTypes::GearboxState::Drive ) ||
               ( gear == HamJet::Types::HJTypes::GearboxState::AutoDrive ) ||
               ( gear == HamJet::Types::HJTypes::GearboxState::NotFitted );
    }

    constexpr bool IsBoostRole( HamJet::Types::HJTypes::JetRole role )
    {
        return ( role == HamJet::Types::HJTypes::JetRole::Boost ) ||
               ( role == HamJet::Types::HJTypes::JetRole::SteeringBoost );
    }

    constexpr bool RoleHasSteering( HamJet::Types::HJTypes::JetRole role )
    {
        // If we're not sure (e.g. Role = 'Unknown') - assume 'Yes'!
        return ( role != HamJet::Types::HJTypes::JetRole::Boost );
    }

    constexpr bool RoleHasReverse( HamJet::Types::HJTypes::JetRole role )
    {
        // If we're not sure (e.g. Role = 'Unknown') - assume 'Yes'!
        return !IsBoostRole( role );
    }

    const char* ToString( HamJet::Types::HJTypes::PropulsionLineLocation location, HamJet::Types::HJTypes::JetRole role, bool abbreviated =false );

    constexpr bool JETfighterIsActive( HamJet::Types::HJTypes::JETfighterState state )
    {
        // NOTE that this EXCLUDES 'Priming' - we don't consider that as 'Active'...
        // 'Active' basically means "actively pumping water"...
        return ( ( state == HJTypes::JETfighterState::Active ) ||
                 ( state == HJTypes::JETfighterState::PumpStationMode ) );
    }

    constexpr bool JETfighterIsActivated( HamJet::Types::HJTypes::JETfighterState state )
    {
        return JETfighterIsActive( state ) || ( state == HJTypes::JETfighterState::Priming );
    }

    constexpr bool JETfighterIsUnavailable( HamJet::Types::HJTypes::JETfighterState state )
    {
        return ( ( state == HJTypes::JETfighterState::Unavailable ) ||
                 ( state == HJTypes::JETfighterState::ThrottleShutdown ) ||
                 ( state == HJTypes::JETfighterState::NotFitted ) ||
                 ( state == HJTypes::JETfighterState::Unknown ) );
    }

    constexpr bool IsAdvancedControl( HamJet::Types::HJTypes::ControlMode controlMode )
    {
        return ( ( controlMode == HamJet::Types::HJTypes::ControlMode::AdvancedControlExternal ) ||
                 ( controlMode == HamJet::Types::HJTypes::ControlMode::StationKeeping ) ||
                 ( controlMode == HamJet::Types::HJTypes::ControlMode::VirtualAnchor ) ||
                 ( controlMode == HamJet::Types::HJTypes::ControlMode::Velocity ) ||
                 ( controlMode == HamJet::Types::HJTypes::ControlMode::StabilisedHelm ) ||
                 ( controlMode == HamJet::Types::HJTypes::ControlMode::HeadingAndVelocity ) );
    }

    // Small convenience class to clean up some repeated operations
    //
    struct OverallResult
    {
        void AddResult( bool success )
        {
            if ( success )
            {
                // At least one succeeded, but don't overwrite earlier failures
                if ( Value == Discrete::NotFitted )
                {
                    Value = Discrete::On;
                }
            }
            else
            {
                // At least one has failed
                Value = Discrete::Off;
            }
        }

        // Represents the tri-state:
        //  NotFitted -> RegisterSuccess never called
        //  On -> RegisterSuccess only called with true
        //  Off -> RegisterSuccess called with false at least once
        Discrete Value = Discrete::NotFitted;
    };

    /// Combine two operational statuses into a single status.
    ///   - If they are the same, returns that status.
    ///   - If either is NotFitted, returns the other.
    ///   - If either is Invalid, returns Invalid.
    ///   - If one is Online and the other is PendingOnline, returns PendingOnline.
    ///   - If either is PendingOffline, returns PendingOffline.
    ///   - Otherwise, returns Offline.
    ///
    OperationalStatus CombinedStatus( OperationalStatus status1, OperationalStatus status2 );

    /// Aggregate an operational status with an existing aggregated status.
    /// Note that the aggregation rules are slightly different here to CombinedStatus:
    ///   - If either status is Online the aggregated status will be Online.
    ///   - Or else the aggregated status will be PendingOnline if either is PendingOnline.
    ///   - Or else the aggregated status will be Offline if either is Offline.
    ///   - Otherwise the aggregated status will be unchanged
    void AggregateStatusAnyOnline( OperationalStatus status, OperationalStatus& aggregatedStatus );

    /// Check whether two scopes are "compatible", i.e. could possibly relate to the same Electrical System
    /// Could be made constexpr, but the implementation uses HJTypes::Convert, and including that in the header
    /// forces an include for all users of this header which creates a lot of namespace conflicts in exising code.
    ///
    bool ScopesAreCompatible( HamJet::Types::HJTypes::ElectricalSystemScope scope1,
                              HamJet::Types::HJTypes::ElectricalSystemScope scope2 );

}
// namespace HamJet::Types::HJTypes::Utilities
