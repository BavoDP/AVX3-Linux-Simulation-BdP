/// The top level Transfluid Lever-controlled Hybrid System Model
///

#include "TransfluidSystemModel/TransfluidSystemModel.h"

using namespace HamJet::Models::System::Transfluid;
using namespace HamJet::Models::System;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types;


void TransfluidSystemModel::Clear()
{
    // Clear all Top-Level Lists and Pointers
    _hybridPropulsionLineMap.SetAll( nullptr );
    _hybridPropulsionLines.Clear();
    _commandStations.Clear();

    // Doesn't have to do ANYTHING else - everything is constructed from NEW every time.
}

bool TransfluidSystemModel::Host( IVisitor<IModelItem&>& visitor )
{
    bool keepHosting = true;

    HostInAll( _hybridPropulsionLines, visitor, keepHosting );
    if ( keepHosting )
    {
        HostInAll( _commandStations, visitor, keepHosting );
    }

    return keepHosting;
}

void TransfluidSystemModel::Tick()
{
    // Record the Time of this Tick so 'Updates' can get half-Tick resolution on Expiries...
    TransfluidPotentialSourceData::RecordTimeOfModelTick();

    // Tick all Source Owners
    TickAll( _hybridPropulsionLines );
    TickAll( _commandStations );
}


void TransfluidSystemModel::AddHybridPropulsionLine( HybridPropulsionLine& item )
{
    if ( !IsValid( item.Location() ) )
    {
        return;
    }
    _hybridPropulsionLineMap[item.Location()] = &item;
    _hybridPropulsionLines.Add( item );
}


HybridPropulsionLine* TransfluidSystemModel::FindHybridPropulsionLine( uint32_t index )
{
    return _hybridPropulsionLines.ItemIfExists( index );
}

const HybridPropulsionLine* TransfluidSystemModel::FindHybridPropulsionLine( uint32_t index ) const
{
    return _hybridPropulsionLines.ItemIfExists( index );
}

HybridPropulsionLine* TransfluidSystemModel::FindHybridPropulsionLine( HJTypes::PropulsionLineLocation location )
{
    return _hybridPropulsionLineMap[location];
}

const HybridPropulsionLine* TransfluidSystemModel::FindHybridPropulsionLine( HJTypes::PropulsionLineLocation location ) const
{
    return _hybridPropulsionLineMap[location];
}

HybridPropulsionLine* TransfluidSystemModel::FindHybridPropulsionLine( TransfluidTypes::NodeID id )
{
    switch ( id )
    {
        case TransfluidTypes::NodeID::PortControlFeedback:
        case TransfluidTypes::NodeID::PortThrottleAttenuation:
            return FindHybridPropulsionLine( HJTypes::PropulsionLineLocation::PortOuter );
            break;
        case TransfluidTypes::NodeID::StarboardControlFeedback:
        case TransfluidTypes::NodeID::StarboardThrottleAttenuation:
            return FindHybridPropulsionLine( HJTypes::PropulsionLineLocation::StarboardOuter );
            break;
        default:
            break;
    }
    return nullptr;
}

const HybridPropulsionLine* TransfluidSystemModel::FindHybridPropulsionLine( TransfluidTypes::NodeID id ) const
{
    switch ( id )
    {
        case TransfluidTypes::NodeID::PortControlFeedback:
        case TransfluidTypes::NodeID::PortThrottleAttenuation:
            return FindHybridPropulsionLine( HJTypes::PropulsionLineLocation::PortOuter );
            break;
        case TransfluidTypes::NodeID::StarboardControlFeedback:
        case TransfluidTypes::NodeID::StarboardThrottleAttenuation:
            return FindHybridPropulsionLine( HJTypes::PropulsionLineLocation::StarboardOuter );
            break;
        default:
            break;
    }
    return nullptr;
}

CommandStation* TransfluidSystemModel::FindCommandStation( uint32_t index )
{
    return _commandStations.ItemIfExists( index );
}

const CommandStation* TransfluidSystemModel::FindCommandStation( uint32_t index ) const
{
    return _commandStations.ItemIfExists( index );
}

CommandStation* TransfluidSystemModel::FindCommandStation( TransfluidTypes::NodeID id )
{
    for ( const auto& station : _commandStations )
    {
        if ( station.Item().ID() == id )
        {
            return &station.Item();
        }
    }
    return nullptr;
}

const CommandStation* TransfluidSystemModel::FindCommandStation( TransfluidTypes::NodeID id ) const
{
    for ( const auto& station : _commandStations )
    {
        if ( station.Item().ID() == id )
        {
            return &station.Item();
        }
    }
    return nullptr;
}

CommandStation* TransfluidSystemModel::FindCommandStationInCommand()
{
    for ( const auto& station : _commandStations )
    {
        // 'Disabled' Sources return the fallback.
        // A Station cannot be in-command if it is Disabled - Even if that means NO Station is now in-command.
        // Such is the way of these things...
        if ( station.Item().IsInCommand().Value( false ) )
        {
            return &station.Item();
        }
    }
    return nullptr;
}

const CommandStation* TransfluidSystemModel::FindCommandStationInCommand() const
{
    for ( const auto& station : _commandStations )
    {
        // 'Disabled' Sources return the fallback.
        // A Station cannot be in-command if it is Disabled - Even if that means NO Station is now in-command.
        // Such is the way of these things...
        if ( station.Item().IsInCommand().Value( false ) )
        {
            return &station.Item();
        }
    }
    return nullptr;
}
