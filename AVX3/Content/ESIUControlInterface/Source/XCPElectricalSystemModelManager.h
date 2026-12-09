/// Manages the XCP Electrical System Model
/// Note that as this model is only used in one place, this class also acts
/// as a "source manager", handling incoming XCP messages and updating system model sources.
///

#pragma once

#include <stdint.h>

#include "XCProtocol/Protocol.h"
#include "HJNetworkComms/NetworkPort.h"
#include "HamRTime/Memory/Heap.h"

#include "XCPElectricalSystemModel.h"


namespace AVX3
{
class XCPElectricalSystemModelManager : public HamJet::RTE::Patterns::Highlander<XCPElectricalSystemModelManager>
{

public:
    XCPElectricalSystemModelManager() :
        _modelItemHeap( _modelItemMemory, _RequiredSizeOfModelItemHeap ),
        _model{ HamJet::Types::HJTypes::ElectricalSystemScope::Unknown },
        _dyfunctionalSourceID{ HamJet::Types::HJTypes::DiagnosticCode::None }
    {
    }


    /// Handle new parameters are loaded - calls UpdateSystemModel
    ///
    /// @attribute Handler(NewParametersLoaded, Function)
    ///
    static void HandleNewParametersLoaded();


    /// Tick the model belonging to this Manager. Used to expire sources.
    /// Ticked at BaseSource::ModelTickPeriod rate.
    ///
    /// @attribute Handler(CommandTick, 100)
    ///
    static void Tick();

    /// (Re)Build the SystemModel
    ///
    void UpdateSystemModel();

    /// Check if any sources in this Model are dysfunctional
    ///
    bool AnySourceDysfunctional();

    /// Check all of the Heaps we own to see if any have failed to acquire
    ///
    bool FailedToAcquire() const
    {
        return _modelItemHeap.FailedToAcquire();
    }

    XCPElectricalSystemModel::ElectricalSystemModel& SystemModel() { return _model; }

    ///
    /// @attribute Handler(CommandPG, HamJet::Protocols::XCProtocol::PGNumber::PGNElectricMachineFeedback)
    ///
    static void HandleElectricMachineFeedback( const HamJet::Protocols::XCProtocol::ElectricMachineFeedback& message,
                                               HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                               HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

    ///
    /// @attribute Handler(CommandPG, HamJet::Protocols::XCProtocol::PGNumber::PGNElectricMachineFeedbackFlagBased)
    ///
    static void HandleElectricMachineFeedbackFlagBased( const HamJet::Protocols::XCProtocol::ElectricMachineFeedbackFlagBased& message,
                                                        HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                        HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

    ///
    /// @attribute Handler(CommandPG, HamJet::Protocols::XCProtocol::PGNumber::PGNElectricPropulsionFaults)
    ///
    static void HandleElectricPropulsionFaults( const HamJet::Protocols::XCProtocol::ElectricPropulsionFaults& message,
                                                HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

    ///
    /// @attribute Handler(CommandPG, HamJet::Protocols::XCProtocol::PGNumber::PGNElectricalSystemFaults)
    ///
    static void HandleElectricalSystemFaults( const HamJet::Protocols::XCProtocol::ElectricalSystemFaults& message,
                                              HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                              HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

    ///
    /// @attribute Handler(CommandPG, HamJet::Protocols::XCProtocol::PGNumber::PGNEnergyStorageSystemStatus)
    ///
    static void HandleEnergyStorageSystemStatus( const HamJet::Protocols::XCProtocol::EnergyStorageSystemStatus& message,
                                                 HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                 HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

    static constexpr HamJet::Types::HJTypes::PropulsionLineLocation ToLocation( HamJet::Types::XCTypes::Address address )
    {
        switch ( address )
        {
        case HamJet::Types::XCTypes::Address::Engine1:
            return HamJet::Types::HJTypes::PropulsionLineLocation::PortOuter;
        case HamJet::Types::XCTypes::Address::Engine2:
            return HamJet::Types::HJTypes::PropulsionLineLocation::StarboardOuter;
        default:
            return HamJet::Types::HJTypes::PropulsionLineLocation::Unknown;
        }
    }

    static constexpr HamJet::Types::XCTypes::Address ToAddress( HamJet::Types::HJTypes::PropulsionLineLocation location )
    {
        switch ( location )
        {
        case HamJet::Types::HJTypes::PropulsionLineLocation::PortOuter:
            return HamJet::Types::XCTypes::Address::Engine1;
        case HamJet::Types::HJTypes::PropulsionLineLocation::StarboardOuter:
            return HamJet::Types::XCTypes::Address::Engine2;
        default:
            return HamJet::Types::XCTypes::Address::Null;
        }
    }

    static constexpr HamJet::Types::HJTypes::ElectricalSystemScope ToScope( HamJet::Types::XCTypes::Address address )
    {
        switch ( address )
        {
        case HamJet::Types::XCTypes::Address::Engine1:
            return HamJet::Types::HJTypes::ElectricalSystemScope::Port;
        case HamJet::Types::XCTypes::Address::Engine2:
            return HamJet::Types::HJTypes::ElectricalSystemScope::Starboard;
        // The released AVX With Hybrid Interface protocol specifies "Global = 0xFF"
        // for Vessel scope, but the Wainakaura release  _only_ accepted "Null = 0xFE". To maintain
        // backwards compatibility, we accept both here.
        case HamJet::Types::XCTypes::Address::Null:
        case HamJet::Types::XCTypes::Address::Global:
            return HamJet::Types::HJTypes::ElectricalSystemScope::Vessel;
        default:
            return HamJet::Types::HJTypes::ElectricalSystemScope::Unknown;
        }
    }
private:
    static const bool _Trace = false;

    /// Clear the contained model, and reclaim everything it acquired back into
    /// the model item heap. Doesn't have to do anything else - everything is
    /// constructed from new every time.
    ///
    void ClearModel();

    /// Build a model of a control system from Binding Data.
    /// Protected so inheriting classes can decide whether to build directly, or from a Trigger.
    ///
    void BuildSystemModel();

    XCPElectricalSystemModel::ElectricalSystemController* BuildElectricalSystemController();
    XCPElectricalSystemModel::ElectricPropulsionLine* BuildElectricPropulsionLine( uint32_t index );
    XCPElectricalSystemModel::EnergyStorageSystem* BuildEnergyStorageSystem();

    /// Notify other classes that the System Model this class manages has been updated
    ///
    /// @attribute Trigger(XCPElectricalSystemModelUpdated, Function)
    ///
    static void XCPElectricalSystemModelUpdated();

    // Model item heap
    HamJet::RTE::Memory::Heap _modelItemHeap;
    static const uint32_t _RequiredSizeOfModelItemHeap =
        ( sizeof( XCPElectricalSystemModel::ElectricPropulsionLine ) * XCPElectricalSystemModel::MaximumElectricPropulsionLines ) +
        ( sizeof( XCPElectricalSystemModel::ElectricalSystemController ) * XCPElectricalSystemModel::MaximumElectricalSystemControllers ) +
        ( sizeof( XCPElectricalSystemModel::EnergyStorageSystem ) * XCPElectricalSystemModel::MaximumEnergyStorageSystems );
    uint8_t _modelItemMemory[_RequiredSizeOfModelItemHeap];

    XCPElectricalSystemModel::ElectricalSystemModel _model;

    HamJet::Types::HJTypes::DiagnosticCode _dyfunctionalSourceID;
};

}
