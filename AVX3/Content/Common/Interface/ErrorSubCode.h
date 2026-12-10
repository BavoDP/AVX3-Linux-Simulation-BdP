/// Common structures for dealing with AVX3 Errors and their SubCodes.
/// Useful both in creating and consuming Errors.
///

#pragma once

#include <stdint.h>
#include "AVX3Types/Types.h"
#include "HJTypes/Types.h"
#include "HJDataUtilities/BitArithmetic.h"
#include "HamRTime/Math/Binary.h"
#include "HJDataUtilities/Enum.h"

namespace AVX3
{
    struct ErrorSubCode
    {
        using KeyBaseT = HamJet::Types::AVX3Types::ErrorSubCodeKey::BaseT;

        ErrorSubCode() = default;

        explicit ErrorSubCode( uint8_t value ) :
            _key( value )
        {}

        explicit ErrorSubCode( HamJet::Types::HJTypes::PropulsionLineLocation location ) :
            _key( SubCodeType::LocationBased |
                   ( ( uint8_t )location << BIT_POSN( ( uint32_t )SubCodeType::LocationMask ) ) )
        {}

        // PENDING: DP: Does this really need 'Location'??? Does it hurt???
        ErrorSubCode( HamJet::Types::HJTypes::PropulsionLineLocation location,
                      HamJet::Types::HJTypes::DirectPropulsionControlPriority dpPriority ) :
            Value( SubCodeType::LocationAndDPPriorityBased |
                   ( ( uint8_t )location << BIT_POSN( ( uint32_t )SubCodeType::LocationMask ) ) |
                   ( ( uint8_t )dpPriority << BIT_POSN( ( uint32_t )SubCodeType::DPPriorityMask ) ) )
        {}

        explicit ErrorSubCode( HamJet::Types::HJTypes::ElectricalSystemScope scope ) :
            _key( SubCodeType::ElectricalSystemScopeBased |
                  ( (uint8_t)scope << BIT_POSN( (uint32_t)SubCodeType::ElectricalSystemScopeMask ) ) )
        {}

        ErrorSubCode( HamJet::Types::HJTypes::AreaIndex areaIndex,
                      HamJet::Types::HJTypes::ControlStationIndex controlStationIndex ) :
            _key( SubCodeType::StationBased |
                   ( ( uint8_t )areaIndex << BIT_POSN( ( uint32_t )SubCodeType::AreaMask ) ) |
                   ( ( uint8_t )controlStationIndex << BIT_POSN( ( uint32_t )SubCodeType::ControlStationMask ) ) )
        {}

        bool IsStationBased() const
        {
            return ( _key & SubCodeType::BasedMask ) == SubCodeType::StationBased;
        }

        bool IsLocationBased() const
        {
            return ( _key & SubCodeType::BasedMask ) == SubCodeType::LocationBased;
        }

        bool IsLocationAndDPPriorityBased() const
        {
            return ( Value & SubCodeType::BasedMask ) == SubCodeType::LocationAndDPPriorityBased;
        }

        bool IsElectricalSystemScopeBased() const
        {
            return ( _key & SubCodeType::BasedMask ) == SubCodeType::ElectricalSystemScopeBased;
        }

        HamJet::Types::HJTypes::AreaIndex AreaIndex() const
        {
            HamJet::Types::HJTypes::AreaIndex index = HamJet::Types::HJTypes::AreaIndex::None;
            if ( IsStationBased() )
            {
                index = static_cast< HamJet::Types::HJTypes::AreaIndex >(
                    ( _key & SubCodeType::AreaMask ) >> BIT_POSN( ( uint32_t )SubCodeType::AreaMask ) );
            }
            return index;
        }

        HamJet::Types::HJTypes::ControlStationIndex ControlStationIndex() const
        {
            HamJet::Types::HJTypes::ControlStationIndex index = HamJet::Types::HJTypes::ControlStationIndex::None;
            if ( IsStationBased() )
            {
                index = static_cast< HamJet::Types::HJTypes::ControlStationIndex >(
                    ( _key & SubCodeType::ControlStationMask ) >> BIT_POSN( ( uint32_t )SubCodeType::ControlStationMask ) );
            }
            return index;
        }

        HamJet::Types::HJTypes::PropulsionLineLocation Location() const
        {
            HamJet::Types::HJTypes::PropulsionLineLocation location = HamJet::Types::HJTypes::PropulsionLineLocation::Unknown;
            if ( IsLocationBased() || IsLocationAndDPPriorityBased() )
            {
                location = static_cast< HamJet::Types::HJTypes::PropulsionLineLocation>(
                    ( _key & SubCodeType::LocationMask ) >> BIT_POSN( ( uint32_t )SubCodeType::LocationMask ) );
            }
            return location;
        }

        HamJet::Types::HJTypes::DirectPropulsionControlPriority DPPriority() const
        {
            HamJet::Types::HJTypes::DirectPropulsionControlPriority result = HamJet::Types::HJTypes::DirectPropulsionControlPriority::None;
            if ( IsLocationAndDPPriorityBased() )
            {
                result = static_cast<HamJet::Types::HJTypes::DirectPropulsionControlPriority>(
                    ( Value & SubCodeType::DPPriorityMask ) >> BIT_POSN( (uint32_t)SubCodeType::DPPriorityMask ) );
            }
            return result;
        }

        HamJet::Types::HJTypes::ElectricalSystemScope ElectricalSystemScope() const
        {
            HamJet::Types::HJTypes::ElectricalSystemScope scope = HamJet::Types::HJTypes::ElectricalSystemScope::Unknown;
            if ( IsElectricalSystemScopeBased() )
            {
                scope = static_cast<HamJet::Types::HJTypes::ElectricalSystemScope>(
                    ( _key & SubCodeType::ElectricalSystemScopeMask ) >> BIT_POSN( (uint32_t)SubCodeType::ElectricalSystemScopeMask ) );
            }
            return scope;
        }
        uint8_t Value = 0;
        HamJet::Types::AVX3Types::ErrorSubCodeKey Key() const { return _key; }

    private:
        // PENDING: Does this belong in 'ErrorListItem' in the new "AVX3SystemModel/Layout/Source/ListSourceItems.h"?
        enum SubCodeType : uint8_t
        {
            // Top 2 bits for discriminant:
            // 0b11 => Electrical System Scope
            // 0b10 => Area + Station
            // 0b01 => Location
            // 0b00 => Unused (if the rest is also all 0s => ErrorSubCodeKey::Invalid)
            ElectricalSystemScopeBased = 0xC0,
            StationBased = 0x80,
            LocationBased = 0x40,
            // PENDING: DP: Does this really need 'Location'??? Does it hurt???
            LocationAndDPPriorityBased = 0xC0,
            BasedMask = 0xC0,

            // Bottom 6 bits:
            // ElectricalSystemScopeBased: Unused (2 bits) + Electrical System Scope (4 bits)
            ElectricalSystemScopeMask = 0x0F,

            // StationBased: Area (3 bits) + Station (3 bits)
            ControlStationMask = 0x07,
            AreaMask = 0x38,

            // LocationBased: Unused (2 bits) + Location (3 bits) + Marked As Location but actually unused (1 bit)
            LocationMask = 0x0F,
            DPPriorityMask = 0x30
        };

        const HamJet::Types::AVX3Types::ErrorSubCodeKey _key = HamJet::Types::AVX3Types::ErrorSubCodeKey::Invalid;

        static_assert( HamJet::Types::HJTypes::AreaIndex::Width <=
                       HamJet::RTE::Math::CountSetBits( ( uint8_t )SubCodeType::AreaMask ),
                       "Incorrect assumption regarding Area mask" );
        static_assert( HamJet::Types::HJTypes::ControlStationIndex::Width <=
                       HamJet::RTE::Math::CountSetBits( ( uint8_t )SubCodeType::ControlStationMask ),
                       "Incorrect assumption regarding Control Station mask" );
        static_assert( HamJet::Types::HJTypes::PropulsionLineLocationWidth <=
                       HamJet::RTE::Math::CountSetBits( ( uint8_t )SubCodeType::LocationMask ),
                       "Incorrect assumption regarding Propulsion Line Location mask" );
        static_assert( HamJet::Types::HJTypes::ElectricalSystemScopeWidth <=
                       HamJet::RTE::Math::CountSetBits( (uint8_t)SubCodeType::ElectricalSystemScopeMask ),
                       "Incorrect assumption regarding Electrical System Scope mask" );
    };

}
