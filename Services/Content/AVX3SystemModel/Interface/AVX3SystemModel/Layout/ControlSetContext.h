/// Class that indicates the "System Context" (indices and Type) of a Control Set.
///

#pragma once

// Includes
#include <stdint.h>

#include "AVX3SystemModel/SystemConstraints.h"
#include "HJTypes/Types.h"
#include "HJDataUtilities/BaseTypes.h"
#include "HamRTime/Math/Arithmetic.h"


// Types
namespace HamJet::Models::SystemModels::AVX3
{
    /// Class that indicates the "System Context" (indices and Type) of a Control Set.
    ///
    class ControlSetContext
    {
    public:
        // Must be default constructible to satisfy HamJet::Types::Default<T>, for the DiagnosticValue method
        constexpr ControlSetContext() :
            _areaIndex( HamJet::Types::HJTypes::AreaIndex::None ),
            _controlStationIndex( HamJet::Types::HJTypes::ControlStationIndex::None ),
            _operatingPositionIndex( HamJet::Types::HJTypes::OperatingPositionIndex::None ),
            _controlSetIndex( HamJet::Types::HJTypes::ControlSetIndex::None ),
            _type( HamJet::Types::HJTypes::ControlSetType::None )
        { }

        ControlSetContext( HamJet::Types::HJTypes::AreaIndex areaIndex,
                           HamJet::Types::HJTypes::ControlStationIndex controlStationIndex,
                           HamJet::Types::HJTypes::OperatingPositionIndex operatingPositionIndex,
                           HamJet::Types::HJTypes::ControlSetIndex controlSetIndex,
                           HamJet::Types::HJTypes::ControlSetType type ) :
            _areaIndex( areaIndex ),
            _controlStationIndex( controlStationIndex ),
            _operatingPositionIndex( operatingPositionIndex ),
            _controlSetIndex( controlSetIndex ),
            _type( type )
        { }

        // Functions to compare for a match between a given area/control station/operating position/control set
        // and that of this one

        bool AreaMatches( HamJet::Types::HJTypes::AreaIndex area ) const
        {
            return ( area == _areaIndex );
        }

        bool ControlStationMatches( HamJet::Types::HJTypes::AreaIndex area,
                                    HamJet::Types::HJTypes::ControlStationIndex controlStation ) const
        {
            return ( ( area == _areaIndex ) &&
                     ( controlStation == _controlStationIndex ) );
        }

        bool OperatingPositionMatches( HamJet::Types::HJTypes::AreaIndex area,
                                       HamJet::Types::HJTypes::ControlStationIndex controlStation,
                                       HamJet::Types::HJTypes::OperatingPositionIndex operatingPosition ) const
        {
            return ( ( area == _areaIndex ) &&
                     ( controlStation == _controlStationIndex ) &&
                     ( operatingPosition == _operatingPositionIndex ) );
        }

        bool ControlSetMatches( HamJet::Types::HJTypes::AreaIndex area,
                                HamJet::Types::HJTypes::ControlStationIndex controlStation,
                                HamJet::Types::HJTypes::OperatingPositionIndex operatingPosition,
                                HamJet::Types::HJTypes::ControlSetIndex controlSet,
                                HamJet::Types::HJTypes::ControlSetType type ) const
        {
            return ( ( area == _areaIndex ) &&
                     ( controlStation == _controlStationIndex ) &&
                     ( operatingPosition == _operatingPositionIndex ) &&
                     ( controlSet == _controlSetIndex ) &&
                     ( type == _type ) );
        }

        bool operator == ( const ControlSetContext& rhs ) const
        {
            return ControlSetMatches( rhs._areaIndex, rhs._controlStationIndex, rhs._operatingPositionIndex, rhs._controlSetIndex, rhs._type );
        }

        bool operator != (const ControlSetContext& rhs) const
        {
            return !ControlSetMatches(rhs._areaIndex, rhs._controlStationIndex, rhs._operatingPositionIndex, rhs._controlSetIndex, rhs._type);
        }

        HamJet::Types::HJTypes::AreaIndex AreaIndex() const { return _areaIndex; }

        HamJet::Types::HJTypes::ControlStationIndex ControlStationIndex() const { return _controlStationIndex; }

        HamJet::Types::HJTypes::OperatingPositionIndex OperatingPositionIndex() const { return _operatingPositionIndex; }

        HamJet::Types::HJTypes::ControlSetIndex ControlSetIndex() const { return _controlSetIndex; }

        HamJet::Types::HJTypes::ControlSetType Type() const { return _type; }

        /// This is required for easy compatibility with old files that didn't specify this
        void SetType( HamJet::Types::HJTypes::ControlSetType type ) { _type = type; }

        // Due to the template in BaseTypes, the presence of the IsValid (but not IsInRange) member function means this type
        // will work with the standard HamJet::Types::IsValid free function.
        constexpr bool IsValid() const
        {
            return ( _areaIndex <= SystemConstraints::MaximumAreas &&
                     _controlStationIndex <= SystemConstraints::MaximumControlStationsPerArea &&
                     _operatingPositionIndex <= SystemConstraints::MaximumOperatingPositionsPerControlStation &&
                     _controlSetIndex <= SystemConstraints::MaximumRemoteControlSetsPerOperatingPosition &&
                     HamJet::Types::IsValid( _type ) );
        }

        explicit operator uint16_t() const
        {
            // PENDING - this is needed to support the DiagnosticValue interface
            // Would be better to encode the ControlSet indices as a uint16_t
            return UINT16_MAX;
        }

    private:
        HamJet::Types::HJTypes::AreaIndex _areaIndex;
        HamJet::Types::HJTypes::ControlStationIndex _controlStationIndex;
        HamJet::Types::HJTypes::OperatingPositionIndex _operatingPositionIndex;
        HamJet::Types::HJTypes::ControlSetIndex _controlSetIndex;
        HamJet::Types::HJTypes::ControlSetType _type;
    };

    class ExtendedControlSetContext : public ControlSetContext
    {
    public:
        ExtendedControlSetContext() :
            _secondaryControlSetIndexCount( 0 )
        {}

        ExtendedControlSetContext( HamJet::Types::HJTypes::AreaIndex areaIndex,
                                   HamJet::Types::HJTypes::ControlStationIndex controlStationIndex,
                                   HamJet::Types::HJTypes::OperatingPositionIndex operatingPositionIndex,
                                   HamJet::Types::HJTypes::ControlSetIndex primaryControlSetIndex,
                                   HamJet::Types::HJTypes::ControlSetIndex* psecondaryControlSetIndexArray,
                                   uint32_t secondaryControlSetIndexArrayCount,
                                   HamJet::Types::HJTypes::ControlSetType type ) :
            ControlSetContext( areaIndex, controlStationIndex, operatingPositionIndex, primaryControlSetIndex, type ),
            _secondaryControlSetIndexCount( HamJet::RTE::Math::Min( secondaryControlSetIndexArrayCount,
                                                                    SystemConstraints::MaximumSharedDualInputSecondaryParents ) )
        {
            for ( uint32_t i = 0; i < _secondaryControlSetIndexCount; i++ )
            {
                _secondaryControlSetIndex[i] = psecondaryControlSetIndexArray[i];
            }
        }

        /// Compare this Extended Control Set Context to a non-extended Control Set Context.
        /// It will match if any of the Control Set Indices (including Extended Control Sets) match.
        ///
        bool Matches( const ControlSetContext& context ) const
        {
            // Check Primary Context:
            bool matchesAny = ( context.ControlSetMatches( AreaIndex(),
                                                           ControlStationIndex(),
                                                           OperatingPositionIndex(),
                                                           ControlSetIndex(),
                                                           Type() ) );

            // Check all Secondary Contexts:
            for ( uint_fast8_t i = 0; ( ( i < _secondaryControlSetIndexCount ) && !matchesAny ); i++ )
            {
                matchesAny = ( context.ControlSetMatches( AreaIndex(),
                                                          ControlStationIndex(),
                                                          OperatingPositionIndex(),
                                                          _secondaryControlSetIndex[i],
                                                          Type() ) );
            }
            return matchesAny;
        }

    private:
        uint32_t _secondaryControlSetIndexCount;
        HamJet::Types::HJTypes::ControlSetIndex _secondaryControlSetIndex[SystemConstraints::MaximumSharedDualInputSecondaryParents];
    };

}
// namespace HamJet::Models::SystemModels::AVX3
