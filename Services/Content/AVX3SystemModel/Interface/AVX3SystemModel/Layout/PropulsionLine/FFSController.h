/// FFSController.
/// Owns Sources for Fire Fighting System Controller; and is linked to a PropulsionLine.
///

#pragma once

// Includes
#include "AVX3SystemModel/Layout/Source/AutoSource.h"
#include "AVX3SystemModel/Physical/Nodes/Node.h"
#include "AVX3Protocol/Protocol.h"
#include "HamRTime/Memory/Heap.h"


// Types
namespace HamJet::Models::SystemModels::AVX3
{
    // Forward declaration of classes referenced by this class
    class PropulsionLine;

    /// Collection of FFS External Input related Sources
    /// Grouped together so they can be added or left out as a group
    struct FFSExternalInputSources
    {
        FFSExternalInputSources( AVX3PotentialSourceData& groupedSourceData );

        GroupedAutoSource<bool> FFSClutchEngaged;
        GroupedAutoSource<bool> RequestingPumpStationMode;
        GroupedAutoSource<HamJet::Types::HJTypes::Signal> PumpStationThrottleDemand;
    };

    class FFSController : public ISystemFunction
    {
    public:
        FFSController();

        /// Bound to the Unit of the Parent PropulsionLine
        /// @see ISystemFunction::BoundUnit()
        const Unit* BoundUnit() const override;

        /// @see ISystemFunction::Tick()
        void Tick() override;

        /// Source Owners must host Visitors of IModelItem& for all of the Sources
        /// and other Source Owners they own.
        /// @see ISystemFunction::IHost::Host()
        bool Host( HamJet::RTE::Patterns::IVisitor<IModelItem&>& visitor ) override;

        // Properties
        // -- None --

        // Sources
        // These Sources are MANDATORY - no need to Add them
        const Source<HamJet::Types::HJTypes::JETfighterState>& State() const { return _state; }
        // Non-const version for unit test purpose
        Source<HamJet::Types::HJTypes::JETfighterState>& State() { return _state; }
        const Source<HamJet::Types::HJTypes::JETfighterRequestDeniedReason>& RequestDeniedReason() const { return _requestDeniedReason; }
        const Source<bool>& FiFiRequestInputIsActive() const { return _fifiRequestInputIsActive; }

        // Optional Sources
        const Source<bool>& FFSClutchEngaged() const;
        const Source<bool>& RequestingPumpStationMode() const;
        const Source<HamJet::Types::HJTypes::Signal>& PumpStationThrottleDemand() const;
        void AddFFSExternalInputSources( HamJet::RTE::Memory::Heap& sourceHeap );
        static const uint32_t SizeOfFFSExternalInputSources = sizeof( FFSExternalInputSources );

        // Model
        void SetParent( PropulsionLine& parent ) { _pparent = &(parent); }
        PropulsionLine* Parent() const { return _pparent; }

        // Source Updaters - Update Sources by processing incoming messages
        // ALL must be 'static' so they are removed if not used!

        /// Update Sources by processing FFSStatus messages
        static void Update( const HamJet::Protocols::AVX3Protocol::FFSStatus& message,
                            AVX3::Node* psourceNode, uint8_t sourceNetwork, bool pullTrigger );

    private:
        // Triggers

        /// Indicates, to any handlers, that the FFS Status sources has been updated,
        /// or has been 'Ticked'.
        ///
        /// @attribute Trigger(FFSStatusUpdated, Function)
        ///
        static void FFSStatusUpdated( FFSController& ffsController, const SourceEvents& eventFlags );

        /// Indicates, to any handlers, that the FFS ExternalInput sources has been updated,
        /// or has been 'Ticked'.
        ///
        /// @attribute Trigger(FFSExternalInputUpdated, Function)
        ///
        static void FFSExternalInputUpdated( FFSController& ffsController, const SourceEvents& eventFlags );

        // Properties
        // -- None --

        // Sources
        AVX3PotentialSourceData _ffsStatusGroupData;

        GroupedAutoSource<HamJet::Types::HJTypes::JETfighterState> _state;
        GroupedAutoSource<HamJet::Types::HJTypes::JETfighterRequestDeniedReason> _requestDeniedReason;
        GroupedAutoSource<bool> _fifiRequestInputIsActive;

        FFSExternalInputSources* _pffsExternalInputSources;

        // Model
        PropulsionLine* _pparent;

    };

}
