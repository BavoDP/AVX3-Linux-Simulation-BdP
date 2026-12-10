/// External Hybrid Control Interface
/// Owns Sources for External Hybrid Control Interface; and is linked to a PropulsionLine and bound to XCIU
///

#pragma once

#include "AVX3SystemModel/Layout/Source/AutoSource.h"
#include "AVX3Protocol/Protocol.h"
#include "HamRTime/Memory/Heap.h"


namespace HamJet::Models::SystemModels::AVX3
{
    // Forward declaration of classes referenced by this class
    class Node;
    class PropulsionLine;

    class ExternalHybridControlInterface : public SystemFunction
    {
    public:

        explicit ExternalHybridControlInterface( HamJet::Types::HJTypes::PropulsionLineLocation location );

        /// @see ISystemFunction::Tick()
        void Tick() override;

        /// Source Owners must host Visitors of IModelItem& for all of the Sources
        /// and other Source Owners they own.
        /// @see ISystemFunction::IHost::Host()
        bool Host( HamJet::RTE::Patterns::IVisitor<IModelItem&>& visitor ) override;

        // Properties
        HamJet::Types::HJTypes::PropulsionLineLocation Location() const { return _location; }

        // Sources
        //
        Source<HamJet::Types::AVX3Types::PropulsionLinePowerMode>& PowerMode() { return _powerMode; }
        Source<bool>& DieselModeAvailable() { return _dieselModeAvailable; }
        Source<bool>& ElectricModeAvailable() { return _electricModeAvailable; }
        Source<bool>& BoostModeAvailable() { return _boostModeAvailable; }
        Source<bool>& GenerationModeAvailable() { return _generationModeAvailable; }
        Source<HamJet::Types::HJTypes::RPM>& PropulsionLineRPM() { return _propulsionLineRPM; }
        Source<HamJet::Types::HJTypes::PercentageUnipolar>& ThrottleLimit() { return _throttleLimit; }
        Source<HamJet::Types::HJTypes::PercentageUnipolar>& ThrottleAttenuation() { return _throttleAttenuation; }

        // Model
        void SetParent( PropulsionLine& parent ) { _pparent = &(parent); }
        PropulsionLine* Parent() const { return _pparent; }

        // Source Updaters - Update Sources by processing incoming messages
        // ALL must be 'static' so they are removed if not used!

        /// Update Sources by processing ExternalHybridFeedback messages
        /// (expected from XCIUControlInterface Nodes)
        static void Update( const HamJet::Protocols::AVX3Protocol::ExternalHybridFeedback& message,
                            AVX3::Node* psourceNode, uint8_t sourceNetwork );

        bool DriveModeIsAvailable( HamJet::Types::AVX3Types::PropulsionLinePowerMode powerMode );

    private:

        // Triggers
        /// @attribute Trigger(ExternalHybridFeedbackUpdated, Function)
        ///
        static void ExternalHybridFeedbackUpdated( ExternalHybridControlInterface& owner, const SourceEvents& eventFlags );

        // Properties
        HamJet::Types::HJTypes::PropulsionLineLocation _location;

        // Sources
        AVX3PotentialSourceData _externalHybridControlGroupData;
        GroupedAutoSource<HamJet::Types::AVX3Types::PropulsionLinePowerMode> _powerMode;
        GroupedAutoSource<bool> _dieselModeAvailable;
        GroupedAutoSource<bool> _electricModeAvailable;
        GroupedAutoSource<bool> _boostModeAvailable;
        GroupedAutoSource<bool> _generationModeAvailable;
        GroupedAutoSource<HamJet::Types::HJTypes::PercentageUnipolar> _throttleLimit;
        GroupedAutoSource<HamJet::Types::HJTypes::PercentageUnipolar> _throttleAttenuation;
        GroupedAutoSource<HamJet::Types::HJTypes::RPM> _propulsionLineRPM;

        // Model
        PropulsionLine* _pparent;
    };
}
// namespace HamJet::Models::SystemModels::AVX3
