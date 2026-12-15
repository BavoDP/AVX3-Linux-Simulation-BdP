/// PropulsionOutputController.
/// Owns Sources for Propulsion Output Control; and is linked to a PropulsionLine -
/// which is bound to a PCU or CCU.
///

#pragma once

// Includes
#include "AVX3SystemModel/Layout/Source/AutoSource.h"
#include "AVX3SystemModel/Layout/PropulsionLine/PropulsionLine.h"
#include "AVX3Protocol/Protocol.h"
#include "HamRTime/Memory/Heap.h"


// Types
namespace HamJet::Models::SystemModels::AVX3
{
    // Forward declaration of classes referenced by this class
    class Node;

    /// Collection of Powertrain related Output Sources
    /// Grouped together so they can be added or left out as a group
    struct PowertrainOutputSources
    {
        PowertrainOutputSources( AVX3PotentialSourceData& groupedSourceData );

        GroupedAutoSource<HamJet::Types::HJTypes::GearboxState> PhysicalGearboxOutput;
        GroupedAutoSource<HamJet::Types::HJTypes::GearboxState> ShaftEngagementOutput;
        GroupedAutoSource<HamJet::Types::HJTypes::Discrete> AuxiliaryClutchOutput;
        GroupedAutoSource<HamJet::Types::HJTypes::Discrete> GearboxHighRatioOutput;
        GroupedAutoSource<bool> ForceOpenLoopSteeringInBackup;
        GroupedAutoSource<bool> ForceOpenLoopReverseInBackup;
    };

    /// Collection of Waterjet related Output Sources
    /// Grouped together so they can be added or left out as a group
    struct LinearWaterjetOutputSources
    {
        LinearWaterjetOutputSources( AVX3PotentialSourceData& groupedSourceData );

        GroupedAutoSource<HamJet::Types::HJTypes::PercentageUnipolar> SteeringOutput;
        GroupedAutoSource<HamJet::Types::HJTypes::IncDec> SteeringIncDecOutput;
        GroupedAutoSource<HamJet::Types::HJTypes::PercentageUnipolar> ReverseOutput;
        GroupedAutoSource<HamJet::Types::HJTypes::IncDec> ReverseIncDecOutput;
        GroupedAutoSource<bool> SteeringOutputIsRamping;
        GroupedAutoSource<bool> ReverseOutputIsRamping;
    };

    /// Collection of Engine related Output Sources
    /// Grouped together so they can be added or left out as a group
    struct EngineOutputSources
    {
        EngineOutputSources( AVX3PotentialSourceData& groupedSourceData );

        GroupedAutoSource<HamJet::Types::HJTypes::PercentageUnipolar> ThrottleOutput;
        GroupedAutoSource<bool> ApplyThrottleRamp;
        GroupedAutoSource<bool> ThrottleIncrementOutput;
        GroupedAutoSource<bool> ThrottleDecrementOutput;
    };

    struct ControlResponseSources
    {
        ControlResponseSources( AVX3PotentialSourceData& groupedSourceData );

        GroupedAutoSource<HamJet::Types::HJTypes::UnityScalar> ThrustScalingFactor;
        GroupedAutoSource<HamJet::Types::HJTypes::PercentageBipolarShortish> SteeringOutput;
        GroupedAutoSource<HamJet::Types::HJTypes::PercentageBipolarShortish> ReverseOutput;
        GroupedAutoSource<HamJet::Types::HJTypes::PercentageShortFine> LinearThrottleOutput;
        GroupedAutoSource<HamJet::Types::HJTypes::RPM> JetShaftSpeedOutput;
    };

    /// Collection of Electric Machine related Output Sources
    /// Grouped together so they can be added or left out as a group
    struct ElectricMachineOutputSources
    {
        ElectricMachineOutputSources( AVX3PotentialSourceData& groupedSourceData );

        GroupedAutoSource<HamJet::Types::HJTypes::ElectricMachineMode> ModeOutput;
        GroupedAutoSource<HamJet::Types::HJTypes::RPMBipolar> RPMOutput;
        GroupedAutoSource<HamJet::Types::HJTypes::PowerUltraHighBipolar> PowerOutput;
        GroupedAutoSource<HamJet::Types::HJTypes::TorqueBipolar> TorqueOutput;
    };

    /// Collection of Externally-Controlled Hybrid related Output Sources
    /// Grouped together so they can be added or left out as a group
    struct ExternalHybridOutputSources
    {
        ExternalHybridOutputSources( AVX3PotentialSourceData& groupedSourceData );

        GroupedAutoSource<HamJet::Types::AVX3Types::VesselPowerMode> ModeOutput;
        GroupedAutoSource<uint8_t> ModeSequenceOutput;
        GroupedAutoSource<HamJet::Types::HJTypes::PercentageUnipolar> ThrottleOutput;
    };

    /// Collection of Extended IO Output Function Sources
    /// Grouped together so they can be added or left out as a group
    struct ExtendedOutputSources
    {
    public:
        explicit ExtendedOutputSources( AVX3PotentialSourceData& groupedSourceData );

        static constexpr uint32_t NumOfDigitalIOs = HamJet::Protocols::AVX3Protocol::PropulsionLineExtendedOutput::DigitalOutputsCapacity;
        static constexpr uint32_t NumOfAnalogOutputs = HamJet::Protocols::AVX3Protocol::PropulsionLineExtendedOutput::AnalogOutputsCapacity;

        GroupedAutoSource<HamJet::Types::HJTypes::Discrete> DigitalOutputState[NumOfDigitalIOs];
        GroupedAutoSource<bool> Relay1OutputState;
        GroupedAutoSource<bool> Relay2OutputState;
        GroupedAutoSource<HamJet::Types::HJTypes::PercentageShortishish> AnalogOutput[NumOfAnalogOutputs];
    };


    struct HybridModeLimitSources
    {
        HybridModeLimitSources( AVX3PotentialSourceData& groupedSourceData );

        GroupedAutoSource<HamJet::Types::HJTypes::RPM> MaximumElectricRPM;
        GroupedAutoSource<HamJet::Types::HJTypes::RPM> MaximumDieselRPM;
        GroupedAutoSource<HamJet::Types::HJTypes::RPM> MaximumGenerationRPM;
        GroupedAutoSource<HamJet::Types::HJTypes::RPM> MaximumBoostRPM;
        GroupedAutoSource<HamJet::Types::HJTypes::RPMUnipolarCoarse> MaximumGenerationPowerRPM;
    };

    struct PowertrainLimitSources
    {
        PowertrainLimitSources( AVX3PotentialSourceData& groupedSourceData );

        GroupedAutoSource<HamJet::Types::HJTypes::RPM> IdleRPM;
        GroupedAutoSource<HamJet::Types::HJTypes::RPM> MaximumRPM;
    };


    /// PropulsionOutputController.
    /// Owns Sources for Propulsion Output Control; and is linked to a PropulsionLine -
    /// which is bound to a PCU.
    ///
    class PropulsionOutputController : public ChildSystemFunction<PropulsionLine>
    {
    public:
        PropulsionOutputController();

        /// @see ISystemFunction::Tick()
        void Tick() override;

        /// Source Owners must host Visitors of IModelItem& for all of the Sources
        /// and other Source Owners they own.
        /// @see ISystemFunction::IHost::Host()
        bool Host( HamJet::RTE::Patterns::IVisitor<IModelItem&>& visitor ) override;

        // Properties
        // -- None --

        // Sources
        // All sources are optional
        Source<HamJet::Types::HJTypes::GearboxState>& PhysicalGearboxOutput();
        const Source<HamJet::Types::HJTypes::GearboxState>& PhysicalGearboxOutput() const;
        Source<HamJet::Types::HJTypes::GearboxState>& ShaftEngagementOutput();
        const Source<HamJet::Types::HJTypes::GearboxState>& ShaftEngagementOutput() const;
        Source<HamJet::Types::HJTypes::Discrete>& AuxiliaryClutchOutput();
        const Source<HamJet::Types::HJTypes::Discrete>& AuxiliaryClutchOutput() const;
        Source<HamJet::Types::HJTypes::Discrete>& GearboxHighRatioOutput();
        const Source<HamJet::Types::HJTypes::Discrete>& GearboxHighRatioOutput() const;
        const Source<bool>& ForceOpenLoopSteeringInBackup() const;
        const Source<bool>& ForceOpenLoopReverseInBackup() const;
        void AddPowertrainOutputSources( HamJet::RTE::Memory::Heap& sourceHeap );
        static const uint32_t SizeOfPowertrainOutputSources = sizeof( PowertrainOutputSources );

        const Source<HamJet::Types::HJTypes::PercentageUnipolar>& LinearSteeringOutput() const;
        const Source<HamJet::Types::HJTypes::IncDec>& SteeringIncDecOutput() const;
        const Source<HamJet::Types::HJTypes::PercentageUnipolar>& LinearReverseOutput() const;
        const Source<HamJet::Types::HJTypes::IncDec>& ReverseIncDecOutput() const;
        const Source<bool>& SteeringOutputIsRamping() const;
        const Source<bool>& ReverseOutputIsRamping() const;
        void AddLinearWaterjetOutputSources( HamJet::RTE::Memory::Heap& sourceHeap );
        static const uint32_t SizeOfLinearWaterjetOutputSources = sizeof( LinearWaterjetOutputSources );

        Source<bool>& HydraulicPowerIsPresent();
        const Source<bool>& HydraulicPowerIsPresent() const;
        void AddHydraulicPowerIsPresentSource( HamJet::RTE::Memory::Heap& sourceHeap );
        static const uint32_t SizeOfHydraulicPowerIsPresentSource = sizeof( GroupedAutoSource<bool> );

        const Source<HamJet::Types::HJTypes::PercentageUnipolar>& ThrottleOutput() const;
        const Source<bool>& ApplyThrottleRamp() const;
        const Source<bool>& ThrottleIncrementOutput() const;
        const Source<bool>& ThrottleDecrementOutput() const;
        void AddEngineOutputSources( HamJet::RTE::Memory::Heap& sourceHeap );
        static const uint32_t SizeOfEngineOutputSources = sizeof( EngineOutputSources );

        const Source<HamJet::Types::HJTypes::UnityScalar>& ControlResponseThrustScalingFactor() const;
        const Source<HamJet::Types::HJTypes::PercentageBipolarShortish>& ControlResponseSteeringOutput() const;
        Source<HamJet::Types::HJTypes::PercentageBipolarShortish>& ControlResponseReverseOutput();
        const Source<HamJet::Types::HJTypes::PercentageBipolarShortish>& ControlResponseReverseOutput() const;
        const Source<HamJet::Types::HJTypes::RPM>& ControlResponseRPMOutput() const;
        Source<HamJet::Types::HJTypes::PercentageShortFine>& ControlResponseLinearThrottleOutput();
        const Source<HamJet::Types::HJTypes::PercentageShortFine>& ControlResponseLinearThrottleOutput() const;
        void AddControlResponseSources( HamJet::RTE::Memory::Heap& sourceHeap );
        static const uint32_t SizeOfControlResponseSources = sizeof( ControlResponseSources );

        const Source<HamJet::Types::HJTypes::ElectricMachineMode>& ElectricMachineModeOutput() const;
        const Source<HamJet::Types::HJTypes::RPMBipolar>& ElectricMachineRPMOutput() const;
        const Source<HamJet::Types::HJTypes::PowerUltraHighBipolar>& ElectricMachinePowerOutput() const;
        const Source<HamJet::Types::HJTypes::TorqueBipolar>& ElectricMachineTorqueOutput() const;
        void AddElectricMachineOutputSources( HamJet::RTE::Memory::Heap& sourceHeap );
        static const uint32_t SizeOfElectricMachineOutputSources = sizeof( ElectricMachineOutputSources );

        const Source<HamJet::Types::AVX3Types::VesselPowerMode>& ExternalHybridModeOutput() const;
        const Source<uint8_t>& ExternalHybridModeSequenceOutput() const;
        const Source<HamJet::Types::HJTypes::PercentageUnipolar>& ExternalHybridThrottleOutput() const;
        void AddExternalHybridOutputSources( HamJet::RTE::Memory::Heap& sourceHeap );
        static const uint32_t SizeOfExternalHybridOutputSources = sizeof( ExternalHybridOutputSources );

        const Source<HamJet::Types::HJTypes::Discrete>& DigitalOutputState( uint_fast8_t index ) const;
        const Source<bool>& Relay1OutputState() const;
        const Source<bool>& Relay2OutputState() const;
        const Source<HamJet::Types::HJTypes::PercentageShortishish>& AnalogOutput( uint_fast8_t index ) const;
        void AddExtendedOutputSources( HamJet::RTE::Memory::Heap& sourceHeap );
        static const uint32_t SizeOfExtendedOutputSources = sizeof( ExtendedOutputSources );

        const Source<HamJet::Types::HJTypes::RPM>& HybridMaximumElectricRPM() const;
        const Source<HamJet::Types::HJTypes::RPM>& HybridMaximumDieselRPM() const;
        const Source<HamJet::Types::HJTypes::RPM>& HybridMaximumGenerationRPM() const;
        const Source<HamJet::Types::HJTypes::RPM>& HybridMaximumBoostRPM() const;
        const Source<HamJet::Types::HJTypes::RPMUnipolarCoarse>& MaximumGenerationPowerRPM() const;
        void AddHybridModeLimitSources( HamJet::RTE::Memory::Heap& sourceHeap );
        static const uint32_t SizeOfHybridModeLimitSources = sizeof( HybridModeLimitSources );

        const Source<HamJet::Types::HJTypes::RPM>& IdleRPM() const;
        const Source<HamJet::Types::HJTypes::RPM>& MaximumRPM() const;
        void AddPowertrainLimitSources( HamJet::RTE::Memory::Heap& sourceHeap );
        static const uint32_t SizeOfPowertrainLimitSources = sizeof( PowertrainLimitSources );

        void AddAllNonElectricOptionalSources( HamJet::RTE::Memory::Heap& sourceHeap );
        // NOTE: We do NOT include 'ExtendedOutputSources' here as it is such a niche use-case
        static const uint32_t SizeOfAllNonElectricOptionalSources =
            SizeOfPowertrainOutputSources +
            SizeOfLinearWaterjetOutputSources +
            SizeOfEngineOutputSources +
            SizeOfControlResponseSources;


        // Model
        void SetParent( PropulsionLine& parent ) { _pparent = &(parent); }
        PropulsionLine* Parent() const { return _pparent; }


        // Source Updaters - Update Sources by processing incoming messages
        // ALL must be 'static' so they are removed if not used!

        static void UpdatePropulsionOutput( const HamJet::Protocols::AVX3Protocol::LinearPropulsionLineOutput& message,
                AVX3::Node* psourceNode, uint8_t sourceNetwork, bool pullTrigger );

        static void Update( const HamJet::Protocols::AVX3Protocol::PowertrainOutput& message,
                AVX3::Node* psourceNode, uint8_t sourceNetwork, bool pullTrigger );

        static void UpdatePropulsionControlResponse( const HamJet::Protocols::AVX3Protocol::PropulsionControlResponse& message,
                AVX3::Node* psourceNode, uint8_t sourceNetwork, bool pullTrigger );

        static void UpdateElectricMachineOutput( const HamJet::Protocols::AVX3Protocol::ElectricMachineOutput& message,
                AVX3::Node* psourceNode, uint8_t sourceNetwork, bool pullTrigger );

        static void UpdateExternalHybridOutput( const HamJet::Protocols::AVX3Protocol::ExternalHybridOutput& message,
                AVX3::Node* psourceNode, uint8_t sourceNetwork, bool pullTrigger );

        /// Update ExtendedOutput Sources by processing PropulsionLineExtendedOutput messages
        /// (expected from Propulsion Line Control Nodes *OR* Combined Control Nodes)
        static void Update( const HamJet::Protocols::AVX3Protocol::PropulsionLineExtendedOutput& message,
                            AVX3::Node* psourceNode, uint8_t sourceNetwork, bool pullTrigger );

        static void UpdateHybridModeLimits( const HamJet::Protocols::AVX3Protocol::HybridModeLimits& message,
                AVX3::Node* psourceNode, uint8_t sourceNetwork, bool pullTrigger );

        static void UpdatePowertrainLimits( const HamJet::Protocols::AVX3Protocol::PowertrainLimits& message,
                AVX3::Node* psourceNode, uint8_t sourceNetwork, bool pullTrigger );

    private:
        // Triggers

        /// Indicates, to any handlers, that the Propulsion Output sources have been updated,
        /// or have been 'Ticked'
        ///
        /// @attribute Trigger(PropulsionOutputUpdated, Function)
        ///
        static void PropulsionOutputUpdated( PropulsionOutputController& propulsionOutputController, const SourceEvents& eventFlags );

        /// Indicates, to any handlers, that the Powertrain Output sources have been updated,
        /// or have been 'Ticked'.
        ///
        /// @attribute Trigger(PowertrainOutputUpdated, Function)
        ///
        static void PowertrainOutputUpdated( PropulsionOutputController& propulsionOutputController, const SourceEvents& eventFlags );

        /// Indicates, to any handlers, that the Control Response sources have been updated,
        /// or has been 'Ticked'
        ///
        /// @attribute Trigger(PropulsionControlResponseUpdated, Function)
        ///
        static void PropulsionControlResponseUpdated( PropulsionOutputController& propulsionOutputController, const SourceEvents& eventFlags );

        /// Indicates, to any handlers, that the Electric Machine Output sources have been updated,
        /// or have been 'Ticked'
        ///
        /// @attribute Trigger(ElectricMachineOutputUpdated, Function)
        ///
        static void ElectricMachineOutputUpdated( PropulsionOutputController& propulsionOutputController, const SourceEvents& eventFlags );

        /// Indicates, to any handlers, that the External Hybrid Output sources have been updated,
        /// or have been 'Ticked'
        ///
        /// @attribute Trigger(ExternalHybridOutputUpdated, Function)
        ///
        static void ExternalHybridOutputUpdated( PropulsionOutputController& propulsionOutputController, const SourceEvents& eventFlags );

        /// Indicates, to any handlers, that the Extended Output sources have been updated, or have been 'Ticked'
        ///
        /// @attribute Trigger(ExtendedIOOutputUpdated, Function)
        ///
        static void ExtendedIOOutputUpdated( PropulsionOutputController& owner, const SourceEvents& eventFlags );


        /// Indicates, to any handlers, that the Hybrid Mode Limit sources have been updated,
        /// or have been 'Ticked'
        ///
        /// @attribute Trigger(HybridModeLimitsUpdated, Function)
        ///
        static void HybridModeLimitsUpdated( PropulsionOutputController& propulsionOutputController, const SourceEvents& eventFlags );

        /// Indicates, to any handlers, that the Hybrid Powertrain Limit sources have been updated,
        /// or have been 'Ticked'
        ///
        /// @attribute Trigger(PowertrainLimitsUpdated, Function)
        ///
        static void PowertrainLimitsUpdated( PropulsionOutputController& propulsionOutputController, const SourceEvents& eventFlags );

        // Properties
        // -- None --

        // Sources
        AVX3PotentialSourceData _propulsionLineOutputGroupData;
        LinearWaterjetOutputSources* _plinearWaterjetOutputSources;
        GroupedAutoSource<bool>* _phydraulicPowerIsPresent;
        EngineOutputSources* _pengineOutputSources;

        AVX3PotentialSourceData _powertrainOutputGroupData;
        PowertrainOutputSources* _ppowertrainOutputSources;

        AVX3PotentialSourceData _electricMachineOutputGroupData;
        ElectricMachineOutputSources* _pelectricMachineOutputSources;

        AVX3PotentialSourceData _externalHybridOutputGroupData;
        ExternalHybridOutputSources* _pexternalHybridOutputSources;

        AVX3PotentialSourceData _hybridModeLimitsGroupData;
        HybridModeLimitSources* _phybridModeLimitsSources;

        AVX3PotentialSourceData _powertrainLimitsGroupData;
        PowertrainLimitSources* _ppowertrainLimitsSources;

        AVX3PotentialSourceData _controlResponseGroupData;
        ControlResponseSources* _ppropulsionControlResponseSources;

        AVX3PotentialSourceData _extendedOutputGroupData;
        ExtendedOutputSources* _pextendedOutputSources;

    };

}
// namespace HamJet::Models::SystemModels::AVX3
