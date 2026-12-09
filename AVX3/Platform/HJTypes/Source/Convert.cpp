/// Conversion functions for converting between HJ Types.
///

// Includes
#include "HJTypes/Convert.h"

namespace HamJet::Types::HJTypes::Convert
{

GUID32 ToNodeGUID( GUID28 unitGUID, NodeNumber nodeNumber )
{
    return (GUID32)( ( (uint32_t)unitGUID << 4 ) | (uint32_t)nodeNumber );
}

GUID28 ToUnitGUID( GUID32 nodeGUID )
{
    return (GUID28)( (uint32_t)nodeGUID >> 4 );
}

NodeNumber ToNodeNumber( GUID32 nodeGUID )
{
    return (NodeNumber)( ((uint32_t)nodeGUID) & 0x0000000F );
}

uint32_t IPv4AddressToUInt32( const IPv4Address& address )
{
    return ( ( (uint32_t)address.Address0 & 0xFF ) |
             ( ( (uint32_t)address.Address1 & 0xFF ) << 8 ) |
             ( ( (uint32_t)address.Address2 & 0xFF ) << 16 ) |
             ( ( (uint32_t)address.Address3 & 0xFF ) << 24 ) );
}

IPv4Address UInt32ToIPv4Address( uint32_t address )
{
    return
    {
        uint8_t( static_cast<uint8_t>( address >> 0 ) & static_cast<uint8_t>( 0xFF ) ),
        uint8_t( static_cast<uint8_t>( address >> 8 ) & static_cast<uint8_t>( 0xFF ) ),
        uint8_t( static_cast<uint8_t>( address >> 16 ) & static_cast<uint8_t>( 0xFF ) ),
        uint8_t( static_cast<uint8_t>( address >> 24 ) & static_cast<uint8_t>( 0xFF ) )
    };
}

IPv4Address BytesToIPv4Address( const uint8_t( &address )[4] )
{
    return
    {
        address[0],
        address[1],
        address[2],
        address[3]
    };
}

std::optional<IPv4Address> ToSubnetMask( const IPv4SubnetPrefix subnet )
{
    if ( !subnet.IsInRange() )
    {
        return {};
    }
    else if ( subnet == 0 )
    {
        // Avoid shifting by 32, which is undefined behaviour.
        // The subnet mask for a /0 is 0.0.0.0, which we call "Invalid".
        // This is truly invalid for an IP Address, but not actually invalid for a subnet mask.
        return IPv4Address::Invalid;
    }
    else
    {
        return UInt32ToIPv4Address( 0xFFFFFFFF << ( 32 - subnet ) );
    }
}

ElectricalSystemScope ToLocationBasedElectricalSystemScope( PropulsionLineLocation location )
{
    switch ( location )
    {
    case PropulsionLineLocation::PortOuter:
        return ElectricalSystemScope::PortOuter;
        break;
    case PropulsionLineLocation::PortInner:
        return ElectricalSystemScope::PortInner;
        break;
    case PropulsionLineLocation::StarboardOuter:
        return ElectricalSystemScope::StarboardOuter;
        break;
    case PropulsionLineLocation::StarboardInner:
        return ElectricalSystemScope::StarboardInner;
        break;
    case PropulsionLineLocation::Centre:
        return ElectricalSystemScope::Centre;
        break;
    case PropulsionLineLocation::CentrePort:
        return ElectricalSystemScope::CentrePort;
        break;
    case PropulsionLineLocation::CentreStarboard:
        return ElectricalSystemScope::CentreStarboard;
        break;
    case PropulsionLineLocation::Unknown:
    default:
        return ElectricalSystemScope::Unknown;
        break;
    }
}

PropulsionLineLocation ToPropulsionLineLocation( ElectricalSystemScope scope )
{
    switch ( scope )
    {
    case ElectricalSystemScope::PortOuter:
        return PropulsionLineLocation::PortOuter;
        break;
    case ElectricalSystemScope::PortInner:
        return PropulsionLineLocation::PortInner;
        break;
    case ElectricalSystemScope::StarboardOuter:
        return PropulsionLineLocation::StarboardOuter;
        break;
    case ElectricalSystemScope::StarboardInner:
        return PropulsionLineLocation::StarboardInner;
        break;
    case ElectricalSystemScope::Centre:
        return PropulsionLineLocation::Centre;
        break;
    case ElectricalSystemScope::CentrePort:
        return PropulsionLineLocation::CentrePort;
        break;
    case ElectricalSystemScope::CentreStarboard:
        return PropulsionLineLocation::CentreStarboard;
        break;
    case ElectricalSystemScope::Vessel:
    case ElectricalSystemScope::Port:
    case ElectricalSystemScope::Starboard:
    default:
        return PropulsionLineLocation::Unknown;
        break;
    }
}

OutputFunction ToOutputFunction( RelayFunction function )
{
    switch ( function )
    {
    case RelayFunction::Output24V:
        return OutputFunction::AlwaysActive;
    case RelayFunction::TrimTabPark:
        return OutputFunction::TrimTabPark;
    case RelayFunction::EngineIgnition:
        return OutputFunction::EngineIgnition;
    case RelayFunction::EngineStart:
        return OutputFunction::EngineStart;
    case RelayFunction::PropulsionLineFault:
        return OutputFunction::PropulsionLineFault;
    case RelayFunction::SystemFault:
        return OutputFunction::SystemFault;
    case RelayFunction::JetFault:
        return OutputFunction::JetFault;
    case RelayFunction::RunLubricationPump:
        return OutputFunction::RunLubricationPump;
    case RelayFunction::LocalControl:
        return OutputFunction::PropulsionLineInLocalControl;
    case RelayFunction::StartInterlock:
        return OutputFunction::EngineStartInterlock;
    case RelayFunction::IdleSwitch:
        return OutputFunction::IdleSwitch;
    case RelayFunction::HighThrottleSwitch:
        return OutputFunction::HighThrottleSwitch;
    case RelayFunction::BowThrusterEnable:
        return OutputFunction::BowThrusterEnable;
    case RelayFunction::NotFitted:
    default:
        return OutputFunction::NotFitted;
    }
}

InputFunction ToInputFunction( GearboxFeedbackSource source )
{
    switch ( source )
    {
    case GearboxFeedbackSource::Drive:
        return InputFunction::DriveGearboxFeedback;
    case GearboxFeedbackSource::Neutral:
        return InputFunction::NeutralGearboxFeedback;
    case GearboxFeedbackSource::Backflush:
        return InputFunction::BackflushGearboxFeedback;
    case GearboxFeedbackSource::NotFitted:
    case GearboxFeedbackSource::Invalid:
    default:
        return InputFunction::NotFitted;
    }
}

ButtonState ToButtonState( Discrete state )
{
    switch ( state )
    {
        case Discrete::Off:
            return ButtonState::IsUp;
        case Discrete::On:
            return ButtonState::IsPressed;
        case Discrete::NotFitted:
            return ButtonState::IsNotFitted;
        case Discrete::Error:
        default:
            return ButtonState::IsUnknown;
    }
}

Discrete ToDiscrete( OperationalStatus status )
{
    switch ( status )
    {
        case OperationalStatus::Offline:
        case OperationalStatus::PendingOnline:
            return Discrete::Off;
        case OperationalStatus::Online:
        case OperationalStatus::PendingOffline:
            return Discrete::On;
        case OperationalStatus::NotFitted:
            return Discrete::NotFitted;
        case OperationalStatus::Invalid:
        default:
            return Discrete::Error;
    }
}

OperationalStatus ToOperationalStatus( Discrete state )
{
    switch ( state )
    {
        case Discrete::Off:
            return OperationalStatus::Offline;
        case Discrete::On:
            return OperationalStatus::Online;
        case Discrete::NotFitted:
            return OperationalStatus::NotFitted;
        case Discrete::Error:
        default:
            return OperationalStatus::Invalid;

    }
}

}
// namespace HamJet::Types::HJTypes::Convert
