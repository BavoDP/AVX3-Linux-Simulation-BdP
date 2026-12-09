/// A helper class for System Models that deal with propulsion line mapping.
///

// Includes
#include "SystemModelBase/PropulsionLineMap.h"
#include "HamRTime/Diagnostics/Debug.h"

using namespace HamJet::Types::HJTypes;
using HamJet::Models::System::PropulsionLineMap;

namespace
{
    // Binary 0-6 maps to PO, SO, PI, SI, C/CP, CS
    static constexpr uint8_t CentreJetIndexMask =          ( 1 << PropulsionLineMap::Index( PropulsionLineLocation::Centre ) );
    static constexpr uint8_t PortOuterJetIndexMask =       ( 1 << PropulsionLineMap::Index( PropulsionLineLocation::PortOuter ) );
    static constexpr uint8_t StarboardOuterJetIndexMask =  ( 1 << PropulsionLineMap::Index( PropulsionLineLocation::StarboardOuter ) );
    static constexpr uint8_t PortInnerJetIndexMask =       ( 1 << PropulsionLineMap::Index( PropulsionLineLocation::PortInner ) );
    static constexpr uint8_t StarboardInnerJetIndexMask =  ( 1 << PropulsionLineMap::Index( PropulsionLineLocation::StarboardInner ) );
    static constexpr uint8_t CentrePortJetIndexMask =      ( 1 << PropulsionLineMap::Index( PropulsionLineLocation::CentrePort ) );
    static constexpr uint8_t CentreStarboardJetIndexMask = ( 1 << PropulsionLineMap::Index( PropulsionLineLocation::CentreStarboard ) );

    static constexpr uint8_t TwinJetIndexMap =   ( PortOuterJetIndexMask + StarboardOuterJetIndexMask );
    static constexpr uint8_t TripleJetIndexMap = ( PortOuterJetIndexMask + StarboardOuterJetIndexMask + CentreJetIndexMask );
    static constexpr uint8_t QuadJetIndexMap =   ( PortOuterJetIndexMask + StarboardOuterJetIndexMask + PortInnerJetIndexMask + StarboardInnerJetIndexMask );
    static constexpr uint8_t QuinJetIndexMap =   ( PortOuterJetIndexMask + StarboardOuterJetIndexMask + PortInnerJetIndexMask +
                                                   StarboardInnerJetIndexMask + CentreJetIndexMask );
    static constexpr uint8_t HexJetIndexMap =    ( PortOuterJetIndexMask + StarboardOuterJetIndexMask + PortInnerJetIndexMask +
                                                   StarboardInnerJetIndexMask + CentrePortJetIndexMask + CentreStarboardJetIndexMask );

    static constexpr uint8_t PropulsionLineIndexMap[] = { CentreJetIndexMask, TwinJetIndexMap, TripleJetIndexMap, QuadJetIndexMap, QuinJetIndexMap, HexJetIndexMap };
}

// Functions
namespace HamJet::Models::System
{

bool PropulsionLineMap::PropulsionLineIndexIsRelevant( uint32_t numberOfPropulsionLines, uint_fast8_t index )
{
    uint8_t indexMap = 0;

    if ( ( numberOfPropulsionLines >= 1 ) && ( numberOfPropulsionLines <= 6 ) )
    {
        indexMap = PropulsionLineIndexMap[numberOfPropulsionLines - 1];
    }
    else
    {
        // Unusable P-Line Count given
        HamJet::RTE::Diagnostics::Debug::Assert( false );
    }

    return ( ( ( indexMap >> index ) & 1 ) == 1 );
}

std::optional<uint32_t> PropulsionLineMap::PortStarboardIndex( PropulsionLineLocation location,
                                                               uint8_t propulsionLineCount )
{
    if ( propulsionLineCount == 0 )
    {
        // No Jets - Not Bound
        return {};
    }
    switch ( location )
    {
    case PropulsionLineLocation::Centre:
        if ( ( propulsionLineCount & 1 ) == 1 )
        {
            // Odd number - there IS a Centre Jet! This will correctly generate the right instance...
            return propulsionLineCount / 2;
        }
        // No such Jet
        break;

    case PropulsionLineLocation::CentrePort:
        if ( propulsionLineCount == 6 )
        {
            // Only case where there IS a Centre-Port Jet!
            return 2;
        }
        // No such Jet
        break;

    case PropulsionLineLocation::CentreStarboard:
        if ( propulsionLineCount == 6 )
        {
            // Only case where there IS a Centre-Starboard Jet!
            return 3;
        }
        // No such Jet
        break;

    case PropulsionLineLocation::PortOuter:
        if ( propulsionLineCount > 1 )
        {
            // There IS a Port-Outer Jet! It's always at the same place...
            return 0;
        }
        // No such Jet
        break;

    case PropulsionLineLocation::PortInner:
        if ( propulsionLineCount > 3 )
        {
            // There IS a Port-Inner Jet! It's always at the same place...
            return 1;
        }
        // No such Jet
        break;

    case PropulsionLineLocation::StarboardInner:
        if ( propulsionLineCount > 3 )
        {
            // There IS a Starboard-Inner Jet! This will correctly generate the right instance...
            return propulsionLineCount - 2;
        }
        // No such Jet
        break;

    case PropulsionLineLocation::StarboardOuter:
        if ( propulsionLineCount > 1 )
        {
            // There IS a Starboard-Outer Jet! This will correctly generate the right instance...
            return propulsionLineCount - 1;
        }
        // No such Jet
        break;

    default:
        break;
    }

    return {};
}

}
