/// Jet Steering.
/// Owns Sources for the Jet Steering interface (as well as the Bearing Sensors and RPM Sensor),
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


    /// Collection of Jet Steering Feedback related Sources
    /// Grouped together so they can be added or left out as a group
    struct LinearJetSteeringFeedbackSources
    {
        explicit LinearJetSteeringFeedbackSources( uint16_t timeout );

        /// PENDING: These AutoSources could be replaced with GroupedAutoSources if required as they all come from the same JetFeedback message.
        /// The reason they're not already is due to time constraints.
        AutoSource<HamJet::Types::HJTypes::IncDec> OpenLoopSteeringFeedback;
        AutoSource<HamJet::Types::HJTypes::Signal> SteeringFeedback;
        AutoSource<HamJet::Types::HJTypes::RPM> ShaftSpeed;
        AutoSource<bool> ClosedLoopControlIsOK;
    };

    /// Collection of Jet Thrust Bearing Oil Sensor related Sources
    /// Grouped together so they can be added or left out as a group
    struct BearingOilSensorSources
    {
        BearingOilSensorSources( AVX3PotentialSourceData& groupedSourceData );

        GroupedAutoSource<HamJet::Types::HJTypes::PercentageShort> OilLevel;
        GroupedAutoSource<HamJet::Types::HJTypes::PressureShort> OilPressure;
        GroupedAutoSource<HamJet::Types::HJTypes::TemperatureBipolarShortish> OilTemperature;
        GroupedAutoSource<bool> OilLevelOK;
        GroupedAutoSource<bool> OilPressureOK;
        GroupedAutoSource<bool> OilTemperatureOK;
    };


    /// Jet Steering.
    /// Owns Sources for the Jet Steering interface (as well as the Bearing Sensors and RPM Sensor),
    /// and is linked to a PropulsionLine ( which is bound to a Propulsion Control Unit ) and may be bound to its own JCU if present.
    ///
    class JetSteering : public SystemFunction
    {
    public:
        JetSteering();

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
        HamJet::Types::HJTypes::IncDec ControlOpenLoopSteeringFeedback();
        HamJet::Types::HJTypes::Signal LinearControlSteeringFeedback();
        HamJet::Types::HJTypes::RPM ControlShaftSpeed();
        bool ControlClosedLoopControlIsOK();

        /// The Indication Feedback will come from the Jet Control Node without the Mux. This is according
        /// to the DNV requirement that Indication Feedback comes from the micro not in control.
        /// If the Indication Feedback is Non Functional, these will revert to using the Control Feedback.
        HamJet::Types::HJTypes::IncDec IndicationOpenLoopSteeringFeedback();
        HamJet::Types::HJTypes::Signal LinearIndicationSteeringFeedback();
        HamJet::Types::HJTypes::RPM IndicationShaftSpeed();

        // Sources
        Source<HamJet::Types::HJTypes::IncDec>& OpenLoopSteeringFeedback();
        Source<HamJet::Types::HJTypes::Signal>& LinearSteeringFeedback();
        Source<HamJet::Types::HJTypes::RPM>& ShaftSpeed();
        Source<bool>& ClosedLoopControlIsOK();
        void AddLinearJetFeedbackSources( HamJet::RTE::Memory::Heap& sourceHeap );
        static const uint32_t SizeOfLinearJetFeedbackSources = sizeof( LinearJetSteeringFeedbackSources );

        Source<HamJet::Types::HJTypes::PercentageShort>& BearingOilLevel();
        Source<HamJet::Types::HJTypes::PressureShort>& BearingOilPressure();
        Source<HamJet::Types::HJTypes::TemperatureBipolarShortish>& BearingOilTemperature();
        Source<bool>& BearingOilLevelOK();
        Source<bool>& BearingOilPressureOK();
        Source<bool>& BearingOilTemperatureOK();
        void AddBearingOilSources( HamJet::RTE::Memory::Heap& sourceHeap );
        static const uint32_t SizeOfBearingOilSources = sizeof( BearingOilSensorSources );

        void AddAllOptionalSources( HamJet::RTE::Memory::Heap& sourceHeap );
        static const uint32_t SizeOfAllOptionalSources =
                SizeOfLinearJetFeedbackSources + SizeOfBearingOilSources;

        // Model
        void SetParent( PropulsionLine& parent ) { _pparent = &(parent); }
        PropulsionLine* Parent() const { return _pparent; }


        // Source Updaters - Update Sources by processing incoming messages
        // ALL must be 'static' so they are removed if not used!

        static void UpdateJetFeedbackSources( const HamJet::Protocols::AVX3Protocol::LinearJetFeedback& message,
                                              AVX3::Node* psourceNode, uint8_t sourceNetwork );

        /// Update JetOilSensors Sources by processing JetOilStatus messages
        /// (expected from JCUControl Nodes)
        static void UpdateJetOilSensors( const HamJet::Protocols::AVX3Protocol::JetOilStatus& message,
                                         AVX3::Node* psourceNode, uint8_t sourceNetwork );

    private:
        // Triggers

        /// Indicates, to any handlers, that the Jet Control Steering Feedback sources have been updated,
        /// or have been 'Ticked'
        ///
        /// @attribute Trigger(JetControlSteeringFeedbackUpdated, Function)
        ///
        static void JetControlSteeringFeedbackUpdated( JetSteering& owner, const SourceEvents& eventFlags );

        /// Indicates, to any handlers, that the Jet Indication Feedback sources have been updated,
        /// or have been 'Ticked'
        ///
        /// @attribute Trigger(JetIndicationSteeringFeedbackUpdated, Function)
        ///
        static void JetIndicationSteeringFeedbackUpdated( JetSteering& owner, const SourceEvents& eventFlags );

        /// Indicates, to any handlers, that the Jet Bearing Oil Sensor sources have been updated,
        /// or have been 'Ticked'
        ///
        /// @attribute Trigger(JetBearingOilSensorsUpdated, Function)
        ///
        static void JetBearingOilSensorsUpdated( JetSteering& owner, const SourceEvents& eventFlags );


        // Properties
        // -- None --

        // Sources
        LinearJetSteeringFeedbackSources* _plinearJetFeedbackSources;
        AVX3PotentialSourceData _JetOilStatusGroupData;
        BearingOilSensorSources* _pbearingOilSensorSources;

        // Model
        PropulsionLine* _pparent;

        // PENDING: What should expiry time be?
        static const uint16_t _FeedbackExpiryTime = 1000u;
    };

}
// namespace HamJet::Models::SystemModels::AVX3
