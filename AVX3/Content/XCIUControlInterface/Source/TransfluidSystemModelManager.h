/// XCIU Control Interface Transfluid System Model Manager
///
/// Manages the model of the Transfluid Lever-controlled Hybrid System that an XCIUControlInterface has
///

#pragma once

// Includes
#include "HamRTime/Memory/Heap.h"
#include "HamRTime/Patterns/Highlander.h"

#include "TransfluidSystemModel/TransfluidSystemModel.h"
#include "TransfluidProtocol/Protocol.h"


namespace AVX3
{

class TransfluidSystemModelManager : public HamJet::RTE::Patterns::Highlander<TransfluidSystemModelManager>
{
public:
    TransfluidSystemModelManager() :
        _modelItemHeap( _modelItemMemory, _RequiredSizeOfModelItemHeap )
    { }


    /// Tick the model belonging to this Manager. Used to expire sources.
    /// Ticked at ModelTickPeriod rate.
    ///
    /// @attribute Handler(CommandTick, 100)
    ///
    static void Tick();

    /// Handle new parameters being loaded - calls UpdateSystemModel()
    ///
    /// @attribute Handler(NewParametersLoaded, Function)
    ///
    static void HandleNewParametersLoaded();

    /// (Re)Build the SystemModel
    ///
    void UpdateSystemModel();

    /// Check if any sources in this Model have lost functionality
    ///
    bool LostFunctionality();

    /// Check all of the Heaps we own to see if any have failed to acquire
    ///
    bool FailedToAcquire() const
    {
        return _modelItemHeap.FailedToAcquire();
    }

    HamJet::Models::System::Transfluid::TransfluidSystemModel& SystemModel() { return _theModel; }


    /// Message Handlers:

    /// @attribute Handler(CommandPG, HamJet::Protocols::TransfluidProtocol::PGNumber::PGNDrivetrainControl)
    static void HandleMessage( const HamJet::Protocols::TransfluidProtocol::DrivetrainControl& message );
    /// @attribute Handler(CommandPG, HamJet::Protocols::TransfluidProtocol::PGNumber::PGNDrivetrainControlRequestTF)
    static void HandleMessage( const HamJet::Protocols::TransfluidProtocol::DrivetrainControlRequestTF& message );
    /// @attribute Handler(CommandPG, HamJet::Protocols::TransfluidProtocol::PGNumber::PGNDrivetrainControlRequestHJ)
    static void HandleMessage( const HamJet::Protocols::TransfluidProtocol::DrivetrainControlRequestHJ& message );
    /// @attribute Handler(CommandPG, HamJet::Protocols::TransfluidProtocol::PGNumber::PGNControlFeedbackPort)
    static void HandleMessage( const HamJet::Protocols::TransfluidProtocol::ControlFeedbackPort& message );
    /// @attribute Handler(CommandPG, HamJet::Protocols::TransfluidProtocol::PGNumber::PGNControlFeedbackStarboard)
    static void HandleMessage( const HamJet::Protocols::TransfluidProtocol::ControlFeedbackStarboard& message );
    /// @attribute Handler(CommandPG, HamJet::Protocols::TransfluidProtocol::PGNumber::PGNThrottleAttenuationPort)
    static void HandleMessage( const HamJet::Protocols::TransfluidProtocol::ThrottleAttenuationPort& message );
    /// @attribute Handler(CommandPG, HamJet::Protocols::TransfluidProtocol::PGNumber::PGNThrottleAttenuationStarboard)
    static void HandleMessage( const HamJet::Protocols::TransfluidProtocol::ThrottleAttenuationStarboard& message );

private:
    static constexpr bool _Trace = true;

    /// Clear the contained model, and reclaim everything it acquired back into the model item heap.
    /// Doesn't have to do anything else - everything is constructed from new every time.
    ///
    void ClearModel();

    /// Build a model of a control system from Binding Data.
    /// Protected so inheriting classes can decide whether to build directly, or from a Trigger.
    ///
    void BuildSystemModel();

    HamJet::Models::System::Transfluid::HybridPropulsionLine* BuildHybridPropulsionLine( uint32_t index );
    HamJet::Models::System::Transfluid::CommandStation* BuildCommandStation( uint32_t index );


    /// Notify other classes that the System Model this class manages has been updated
    ///
    /// @attribute Trigger(TransfluidSystemModelUpdated, Function)
    ///
    static void TransfluidSystemModelUpdated();


    /// Model Item Heap Sizing Helpers.
    /// The Model Item Source Owner Heap for a given inheriting class can be sized by summing the sizes below for all of the required items
    /// in the particular model.

    static constexpr uint32_t _MaximumHybridPropulsionLineHeapSize =
        sizeof( HamJet::Models::System::Transfluid::HybridPropulsionLine ) * HamJet::Models::System::Transfluid::SystemConstraints::MaximumHybridPropulsionLines;

    static constexpr uint32_t _MaximumCommandStationHeapSize =
        sizeof( HamJet::Models::System::Transfluid::CommandStation ) * HamJet::Models::System::Transfluid::SystemConstraints::MaximumCommandStations;

    // Model item heap
    HamJet::RTE::Memory::Heap _modelItemHeap;
    static const uint32_t _RequiredSizeOfModelItemHeap = _MaximumHybridPropulsionLineHeapSize +
                                                         _MaximumCommandStationHeapSize;
    uint8_t _modelItemMemory[_RequiredSizeOfModelItemHeap];

    HamJet::Models::System::Transfluid::TransfluidSystemModel _theModel;

    HamJet::Types::HJTypes::DiagnosticCode _dysfunctionalSourceID;

};

}
// namespace AVX3
