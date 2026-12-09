/// Conversion functions for converting between HJ Types.
///

#pragma once

// Includes
#include <stdint.h>
#include <optional>
#include "HJTypes/Types.h"


namespace HamJet::Types::HJTypes::Convert
{
    /// Conversion functions for converting between HJ Types.
    ///

    /// Translation from Unit GUID + Node Number => Node GUID
    ///
    GUID32 ToNodeGUID( GUID28 unitGUID, NodeNumber nodeNumber );

    /// Translation from Node GUID => Unit GUID
    ///
    GUID28 ToUnitGUID( GUID32 nodeGUID );

    /// Translation from Node GUID => Node Number
    ///
    NodeNumber ToNodeNumber( GUID32 nodeGUID );

    /// Convert an IPv4Address struct to a uint32_t
    ///
    uint32_t IPv4AddressToUInt32( const IPv4Address& address );

    /// Convert a uint32_t encoded IPv4Address to an IPv4Address struct
    ///
    IPv4Address UInt32ToIPv4Address( uint32_t address );

    /// Convert an array of 4 bytes representing an IPv4Address to an IPv4Address struct
    ///
    IPv4Address BytesToIPv4Address( const uint8_t( &address )[4] );

    /// Convert a subnet prefix to an IPv4Address struct representing the subnet mask.
    /// Returns nullopt if the subnet is out of range (i.e. > 32).
    ///
    std::optional<IPv4Address> ToSubnetMask( const IPv4SubnetPrefix subnet );

    /// Convert a PropulsionLineLocation to a Location based Electrical System Scope
    /// Note that other less-specific scopes may also encompass the given location
    ///
    ElectricalSystemScope ToLocationBasedElectricalSystemScope( PropulsionLineLocation location );

    /// Convert an Electrical System Scope to a Propulsion-Line Location
    /// Will return Unknown if the scope is less specific than a propulsion-line location (e.g. Vessel, Port or Starboard).
    ///
    PropulsionLineLocation ToPropulsionLineLocation( ElectricalSystemScope scope );

    /// Convert an Auxiliary Relay Function to a (more generic) OutputFunction.
    /// All Auxiliary Relay Functions are contained within Output Function, so this cannot fail.
    ///
    /// PENDING: This is scaffolding to support the new Output Function based IO, while leaving the
    /// Node Record unchanged. Once the Parameters are updated, this should be unnecessary.
    ///
    OutputFunction ToOutputFunction( RelayFunction function );

    /// Convert a Gearbox Feedback Source to a (more generic) InputFunction.
    /// All Gearbox Feedback Sources are contained within Input Function, so this cannot fail.
    ///
    /// PENDING: This is scaffolding to support the new Input Function based IO, while leaving the
    /// Node Record unchanged. Once the Parameters are updated, this should be unnecessary.
    ///
    InputFunction ToInputFunction( GearboxFeedbackSource source );

    /// Convert a Discrete to a Button State, treating On as IsPressed and Off as IsUp.
    /// This conversion represents a Discrete as a subset of Button State, so this can never fail.
    /// This will never return IsHeld or IsStuck.
    ///
    ButtonState ToButtonState( Discrete state );

    /// Convert an Operational Status to a Discrete.
    /// Pending Offline => On, Pending Online => Off
    Discrete ToDiscrete( OperationalStatus status );

    /// Convert a Discrete to an Operational State.
    /// Pending states cannot be reported.
    ///
    OperationalStatus ToOperationalStatus( Discrete state );

}
// namespace HamJet::Types::HJTypes::Convert
