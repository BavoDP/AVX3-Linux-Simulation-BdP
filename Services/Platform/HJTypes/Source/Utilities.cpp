/// Utility functions for operating on HJ Types.
///

// Includes
#include "HJTypes/Utilities.h"
#include "HJTypes/Convert.h"


using namespace HamJet::Types::HJTypes;

// Global Functions

bool Utilities::IsPortSide( const PropulsionLineLocation location )
{
    return ( location == PropulsionLineLocation::PortOuter ) ||
           ( location == PropulsionLineLocation::PortInner ) ||
           ( location == PropulsionLineLocation::CentrePort );
}

bool Utilities::IsStarboardSide( const PropulsionLineLocation location )
{
    return ( location == PropulsionLineLocation::StarboardOuter ) ||
           ( location == PropulsionLineLocation::StarboardInner ) ||
           ( location == PropulsionLineLocation::CentreStarboard );
}

PropulsionLineLocation Utilities::CounterLocation( const PropulsionLineLocation location )
{
    return ( location == PropulsionLineLocation::PortOuter ) ? PropulsionLineLocation::StarboardOuter :
           ( location == PropulsionLineLocation::PortInner ) ? PropulsionLineLocation::StarboardInner :
           ( location == PropulsionLineLocation::CentrePort ) ? PropulsionLineLocation::CentreStarboard :
           // No counter for Centre
           ( location == PropulsionLineLocation::CentreStarboard ) ? PropulsionLineLocation::CentrePort :
           ( location == PropulsionLineLocation::StarboardInner ) ? PropulsionLineLocation::PortInner :
           ( location == PropulsionLineLocation::StarboardOuter ) ? PropulsionLineLocation::PortOuter :
           PropulsionLineLocation::Unknown;
}

bool Utilities::IsConnected( const EnergyStorageSystemStatus status )
{
    return status == EnergyStorageSystemStatus::Discharging ||
           status == EnergyStorageSystemStatus::ShoreCharging ||
           status == EnergyStorageSystemStatus::VesselCharging;
}


const char* Utilities::ToString( PropulsionLineLocation location, JetRole role, bool abbreviated /*=false*/ )
{
    // Avoid compiler warnings:
    (void)abbreviated;

    if ( !IsBoostRole( role ) )
    {
        return ToString( location, abbreviated );
    }
    // Yes, there is duplication from the generated HJTypes::ToString( PropulsionLineLocation ) but I can't find a good way around that
    // for things which require a single `const char*` and for which there is no opportunity to combine / concatenate strings (as that
    // requires some RAM storage).
    switch( location )
    {
    case PropulsionLineLocation::PortOuter:
        return abbreviated ? "Port Out Bst" : "Port Outer Boost";
    case PropulsionLineLocation::StarboardOuter:
        return abbreviated ? "Stbd Out Bst" : "Starboard Outer Boost";
    case PropulsionLineLocation::PortInner:
        return abbreviated ? "Port In Bst" : "Port Inner Boost";
    case PropulsionLineLocation::StarboardInner:
        return abbreviated ? "Stbd In Bst" : "Starboard Inner Boost";
    case PropulsionLineLocation::Centre:
        return "Centre Boost";
    case PropulsionLineLocation::CentrePort:
        return abbreviated ? "Ctr Port Bst" : "Centre Port Boost";
    case PropulsionLineLocation::CentreStarboard:
        return abbreviated ? "Ctr Stbd Bst" : "Centre Starboard Boost";
    case PropulsionLineLocation::Unknown:
        // case PropulsionLineLocation::Count: // Duplicate value - can not get the string
        return "Unknown Boost";
    default:
        return nullptr;
    }
}

bool Utilities::IsOK( GenericStatus status )
{
    return ( ( status == GenericStatus::NotFitted ) ||
             ( status == GenericStatus::PendingOnline ) ||
             ( status == GenericStatus::Online ) ||
             ( status == GenericStatus::PendingOffline ) ||
             ( status == GenericStatus::Offline ) );
}

bool Utilities::IsNotOK( GenericStatus status )
{
    return ( ( status == GenericStatus::Fault ) ||
             ( status == GenericStatus::InLocal ) ||
             ( status == GenericStatus::Invalid ) );
}

bool Utilities::IsOpenOrNotOK( SwitchState state )
{
    return ( ( state == SwitchState::Open ) || !HamJet::Types::IsValid( state ) );
}

bool Utilities::IsClosedOrNotFitted( SwitchState state )
{
    return ( ( state == SwitchState::Closed ) ||
             ( state == SwitchState::NotFitted ) );
}

bool Utilities::IsOffOrError( Discrete value )
{
    return ( ( value == Discrete::Off ) ||
             ( value == Discrete::Error ) );
}

bool Utilities::IsOffOrOn( Discrete value )
{
    return ( ( value == Discrete::Off ) ||
             ( value == Discrete::On ) );
}

bool Utilities::IsOnOrError( Discrete value )
{
    return ( ( value == Discrete::On ) ||
             ( value == Discrete::Error ) );
}

OperationalStatus Utilities::CombinedStatus( OperationalStatus status1, OperationalStatus status2 )
{
    if ( status1 == status2 )
    {
        // Easy case
        return status1;
    }
    else if ( status1 == OperationalStatus::NotFitted )
    {
        // Status 1 NotFitted - use Status 2
        return status2;
    }
    else if ( status2 == OperationalStatus::NotFitted )
    {
        // Status 2 NotFitted - use Status 1
        return status1;
    }
    else if ( ( status1 == OperationalStatus::Invalid || status2 == OperationalStatus::Invalid ) )
    {
        // Invalid if either is Invalid
        return OperationalStatus::Invalid;
    }
    else if ( ( status1 == OperationalStatus::Online || status2 == OperationalStatus::Online ) &&
              ( status1 == OperationalStatus::PendingOnline || status2 == OperationalStatus::PendingOnline ) )
    {
        // PendingOnline if one is PendingOnline and the other is Online
        return OperationalStatus::PendingOnline;
    }
    else if ( ( status1 == OperationalStatus::PendingOffline || status2 == OperationalStatus::PendingOffline ) )
    {
        // PendingOffline if either is PendingOffline
        return OperationalStatus::PendingOffline;
    }
    else
    {
        // Must be Offline
        return OperationalStatus::Offline;
    }
}

void Utilities::AggregateStatusAnyOnline( OperationalStatus status, OperationalStatus& aggregatedStatus )
{
    switch ( status )
    {
    case OperationalStatus::Online:
        // Online if either status is Online
        aggregatedStatus = OperationalStatus::Online;
        break;
    case OperationalStatus::PendingOnline:
        if ( aggregatedStatus != OperationalStatus::Online )
        {
            // PendingOnline if either status PendingOnline, but not either are Online
            aggregatedStatus = OperationalStatus::PendingOnline;
        }
        break;
    case OperationalStatus::PendingOffline:
        if ( aggregatedStatus != OperationalStatus::Online &&
             aggregatedStatus != OperationalStatus::PendingOnline )
        {
            // PendingOffline so long as neither status is Online or PendingOnline
            aggregatedStatus = OperationalStatus::PendingOffline;
        }
        break;
    case OperationalStatus::Offline:
        if ( aggregatedStatus != OperationalStatus::Online &&
             aggregatedStatus != OperationalStatus::PendingOnline &&
             aggregatedStatus != OperationalStatus::PendingOffline )
        {
            // Offline so long as neither status is Online, PendingOnline or PendingOffline
            aggregatedStatus = OperationalStatus::Offline;
        }
        break;
    default:
        // Either Invalid of NotFitted. Leave aggregated status unchanged.
        break;
    }
}

bool Utilities::ScopesAreCompatible( ElectricalSystemScope scope1, ElectricalSystemScope scope2 )
{
    if ( !IsValid( scope1 ) || !IsValid( scope2 ) ||
         ( scope1 == ElectricalSystemScope::None ) ||
         ( scope2 == ElectricalSystemScope::None ) )
    {
        // One or both are invalid or Unknown  or None - not compatible
        return false;
    }
    if ( scope1 == scope2 )
    {
        // Easy case - they're the same and therefore compatible
        return true;
    }
    bool scope1IsPropulsionLineSpecific = Convert::ToPropulsionLineLocation( scope1 ) != PropulsionLineLocation::Unknown;
    bool scope2IsPropulsionLineSpecific = Convert::ToPropulsionLineLocation( scope2 ) != PropulsionLineLocation::Unknown;

    // We are OK if one is propulsion-line specific and the other is not
    // - a Vessel or Port/Starboard Electrical System can supply power to any propulsion-line
    // Both propulsion-line specific but not the same is not compatible
    // Both being Vessel/Port/Starboard but not the same is not compatible
    return ( scope1IsPropulsionLineSpecific != scope2IsPropulsionLineSpecific );
}


