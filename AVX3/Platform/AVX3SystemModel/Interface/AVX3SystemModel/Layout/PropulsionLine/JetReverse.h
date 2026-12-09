/// Jet Reverse.
/// Owns Sources for the Jet Reverse interface (as well as the Hydraulic Oil Sensors),
/// and is linked to a PropulsionLine ( which is bound to a Propulsion Control Unit or Combined Control Unit ) and may be bound to its own JCU
/// or CCU if present.
///

#pragma once

// Includes
#include "AVX3SystemModel/Layout/Source/AutoSource.h"
#include "AVX3Protocol/Protocol.h"
#include "HamRTime/Memory/Heap.h"


// Types
namespace HamJet::Models::SystemModels::AVX3
{
    // Forward declaration of classes referenced by this class
    class Node;
    class PropulsionLine;


    /// Collection of Jet Reverse Feedback related Sources
    /// Grouped together so they can be added or left out as a group
    struct LinearJetReverseFeedbackSources
    {
        explicit LinearJetReverseFeedbackSources( uint16_t timeout );

        /// PENDING: These AutoSources could be replaced with GroupedAutoSources if required as they all come from the same JetFeedback message.
        /// The reason they're not already is due to time constraints.
        AutoSource<HamJet::Types::HJTypes::IncDec> OpenLoopReverseFeedback;
        AutoSource<HamJet::Types::HJTypes::Signal> ReverseFeedback;
        AutoSource<bool> ClosedLoopControlIsOK;
    };

    /// Collection of Jet Hydraulic Oil Sensor related Sources
    /// Grouped together so they can be added or left out as a group
    struct HydraulicOilSensorSources
    {
        HydraulicOilSensorSources( AVX3PotentialSourceData& groupedSourceData );

        GroupedAutoSource<HamJet::Types::HJTypes::PercentageShort> OilLevel;
        GroupedAutoSource<HamJet::Types::HJTypes::PressureShort> OilPressure;
        GroupedAutoSource<HamJet::Types::HJTypes::TemperatureBipolarShortish> OilTemperature;
        GroupedAutoSource<bool> OilLevelOK;
        GroupedAutoSource<bool> OilPressureOK;
        GroupedAutoSource<bool> OilTemperatureOK;
    };


    /// Jet Reverse.
    /// Owns Sources for the Jet Reverse interface (as well as the Hydraulic Oil Sensors),
    /// and is linked to a PropulsionLine ( which is bound to a Propulsion Control Unit ) and may be bound to its own JCU if present.
    ///
    class JetReverse : public SystemFunction
    {
    public:
        JetReverse();

        /// @see ISystemFunction::Tick()
        void Tick() override;

        /// Source Owners must host Visitors of IModelItem& for all of the Sources
        /// and other Source Owners they own.
        /// @see ISystemFunction::IHost::Host()
        bool Host( HamJet::RTE::Patterns::IVisitor<IModelItem&>& visitor ) override;


        // Properties
        // -- None --

        /// The Control Feedback comes from the Jet Control Node with the Mux, unless the Mux holder
        /// is producing invalid values, then it may come from the Mux nonholder.
        /// If the Control Feedback is Non Functional, either all comms with the Jet Control Unit has been lost,
        /// or the value is Invalid.
        HamJet::Types::HJTypes::IncDec ControlOpenLoopReverseFeedback();
        HamJet::Types::HJTypes::Signal LinearControlReverseFeedback();
        bool ControlClosedLoopControlIsOK();

        /// The Indication Feedback will come from the  Jet Control Node without the Mux. This is according
        /// to the DNV requirement that Indication Feedback comes from the micro not in control.
        /// If the Indication Feedback is Non Functional, these will revert to using the Control Feedback.
        HamJet::Types::HJTypes::IncDec IndicationOpenLoopReverseFeedback();
        HamJet::Types::HJTypes::Signal LinearIndicationReverseFeedback();

        // Sources
        Source<HamJet::Types::HJTypes::IncDec>& OpenLoopReverseFeedback();
        Source<HamJet::Types::HJTypes::Signal>& LinearReverseFeedback();
        Source<bool>& ClosedLoopControlIsOK();

        void AddLinearJetFeedbackSources( HamJet::RTE::Memory::Heap& sourceHeap );
        static const uint32_t SizeOfLinearJetFeedbackSources = sizeof( LinearJetReverseFeedbackSources );


        Source<HamJet::Types::HJTypes::PercentageShort>& HydraulicOilLevel();
        Source<HamJet::Types::HJTypes::PressureShort>& HydraulicOilPressure();
        Source<HamJet::Types::HJTypes::TemperatureBipolarShortish>& HydraulicOilTemperature();
        Source<bool>& HydraulicOilLevelOK();
        Source<bool>& HydraulicOilPressureOK();
        Source<bool>& HydraulicOilTemperatureOK();
        void AddHydraulicOilSources( HamJet::RTE::Memory::Heap& sourceHeap );
        static const uint32_t SizeOfHydraulicOilSources = sizeof( HydraulicOilSensorSources );

        void AddAllOptionalSources( HamJet::RTE::Memory::Heap& sourceHeap );
        static const uint32_t SizeOfAllOptionalSources =
                SizeOfLinearJetFeedbackSources + SizeOfHydraulicOilSources;

        // Model
        void SetParent( PropulsionLine& parent ) { _pparent = &(parent); }
        PropulsionLine* Parent() const { return _pparent; }


        // Source Updaters - Update Sources by processing incoming messages
        // ALL must be 'static' so they are removed if not used!

        /// Update JetFeedback-related Sources by processing JetFeedback messages
        /// (expected from Jet Control Nodes)
        static void UpdateJetFeedbackSources( const HamJet::Protocols::AVX3Protocol::LinearJetFeedback& message,
                                              AVX3::Node* psourceNode, uint8_t sourceNetwork );

        /// Update JetOilSensors Sources by processing JetOilStatus messages
        /// (expected from Jet Control Nodes)
        static void UpdateJetOilSensors( const HamJet::Protocols::AVX3Protocol::JetOilStatus& message,
                                         AVX3::Node* psourceNode, uint8_t sourceNetwork );

    private:
        // Triggers

        /// Indicates, to any handlers, that the Jet Control Reverse Feedback sources have been updated,
        /// or have been 'Ticked'
        ///
        /// @attribute Trigger(JetControlReverseFeedbackUpdated, Function)
        ///
        static void JetControlReverseFeedbackUpdated( JetReverse& owner, const SourceEvents& eventFlags );

        /// Indicates, to any handlers, that the Jet Indication Reverse Feedback sources have been updated,
        /// or have been 'Ticked'
        ///
        /// @attribute Trigger(JetIndicationReverseFeedbackUpdated, Function)
        ///
        static void JetIndicationReverseFeedbackUpdated( JetReverse& owner, const SourceEvents& eventFlags );

        /// Indicates, to any handlers, that the Jet Hydraulic Oil Sensor sources have been updated,
        /// or have been 'Ticked'
        ///
        /// @attribute Trigger(JetHydraulicOilSensorsUpdated, Function)
        ///
        static void JetHydraulicOilSensorsUpdated( JetReverse& owner, const SourceEvents& eventFlags );


        // Properties
        // -- None --

        // Sources
        LinearJetReverseFeedbackSources* _plinearJetFeedbackSources;
        AVX3PotentialSourceData _JetOilStatusGroupData;
        HydraulicOilSensorSources* _phydraulicOilSensorSources;

        // Model
        PropulsionLine* _pparent;

        // PENDING: What should expiry time be?
        static const uint16_t _FeedbackExpiryTime = 1000u;
    };

}
// namespace HamJet::Models::SystemModels::AVX3
