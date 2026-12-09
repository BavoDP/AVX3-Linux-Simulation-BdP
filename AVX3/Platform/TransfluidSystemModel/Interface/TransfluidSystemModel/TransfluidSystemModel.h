/// The top level Transfluid Lever-controlled Hybrid System Model
///

#pragma once

#include "HJTypes/Types.h"
#include "SystemModelBase/IModelItem.h"
#include "SystemModelBase/SystemModel.h"

#include "TransfluidSystemModel/TransfluidSystemModelDefinitions.h"
#include "TransfluidSystemModel/HybridPropulsionLine.h"
#include "TransfluidSystemModel/CommandStation.h"
#include "TransfluidSystemModel/SystemConstraints.h"

namespace HamJet::Models::System::Transfluid
{

class TransfluidSystemModel : public SystemModel, ITickingSystemFunction
{
public:
    TransfluidSystemModel() = default;

    /// Clear the model to an original state (empty all the Lists).
    /// Doesn't have to do anything else - everything is constructed from new every time.
    ///
    /// @see SystemModel::Clear()
    void Clear() override;

    /// Model items must host Visitors of IModelItem& for all of the Sources and other Source Owners they own.
    ///
    /// @see HamJet::RTE::Patterns::IHost::Host()
    bool Host( HamJet::RTE::Patterns::IVisitor<IModelItem&>& visitor ) override;

    /// @see ITickingSystemFunction::Tick()
    void Tick() override;

    // Properties
    HybridPropulsionLine* FindHybridPropulsionLine( uint32_t index );
    const HybridPropulsionLine* FindHybridPropulsionLine( uint32_t index ) const;
    HybridPropulsionLine* FindHybridPropulsionLine( HamJet::Types::HJTypes::PropulsionLineLocation location );
    const HybridPropulsionLine* FindHybridPropulsionLine( HamJet::Types::HJTypes::PropulsionLineLocation location ) const;
    HybridPropulsionLine* FindHybridPropulsionLine( HamJet::Types::TransfluidTypes::NodeID id );
    const HybridPropulsionLine* FindHybridPropulsionLine( HamJet::Types::TransfluidTypes::NodeID id ) const;
    CommandStation* FindCommandStation( uint32_t index );
    const CommandStation* FindCommandStation( uint32_t index ) const;
    CommandStation* FindCommandStation( HamJet::Types::TransfluidTypes::NodeID id );
    const CommandStation* FindCommandStation( HamJet::Types::TransfluidTypes::NodeID id ) const;

    CommandStation* FindCommandStationInCommand();
    const CommandStation* FindCommandStationInCommand() const;

    // Model
    const HybridPropulsionLineVector& HybridPropulsionLines() const { return _hybridPropulsionLines; }
    const CommandStationVector& CommandStations() const { return _commandStations; }

    void AddHybridPropulsionLine( HybridPropulsionLine& item );
    void AddCommandStation( CommandStation& item ) { _commandStations.Add( item ); }

private:
    HybridPropulsionLineMap _hybridPropulsionLineMap;
    HybridPropulsionLineVector _hybridPropulsionLines;
    CommandStationVector _commandStations;
};

}
// namespace HamJet::Models::System::Transfluid
