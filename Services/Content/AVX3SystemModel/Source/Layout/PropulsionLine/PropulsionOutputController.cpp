/// PropulsionOutputController.
/// Owns Sources for Propulsion Output Control; and is linked to a PropulsionLine -
/// which is bound to a PCU or CCU.
///

// Includes
#include "AVX3SystemModel/Caster.h"
#include "AVX3SystemModel/Layout/PropulsionLine/PropulsionOutputController.h"
#include "AVX3SystemModel/Layout/PropulsionLine/PropulsionLine.h"

using namespace HamJet::Models::System;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::RTE::Memory;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types;

// Functions
namespace HamJet::Models::SystemModels::AVX3
{
    PowertrainOutputSources::PowertrainOutputSources( AVX3PotentialSourceData& groupedSourceData ) :
        PhysicalGearboxOutput( AVX3Types::DiagnosticCode::PhysicalGearboxOutput, groupedSourceData ),
        ShaftEngagementOutput( AVX3Types::DiagnosticCode::ShaftEngagementOutput, groupedSourceData ),
        AuxiliaryClutchOutput( AVX3Types::DiagnosticCode::AuxiliaryClutchOutput, groupedSourceData ),
        GearboxHighRatioOutput( AVX3Types::DiagnosticCode::GearboxHighRatioOutput, groupedSourceData ),
        ForceOpenLoopSteeringInBackup( AVX3Types::DiagnosticCode::ForceOpenLoopSteeringInBackup, groupedSourceData ),
        ForceOpenLoopReverseInBackup( AVX3Types::DiagnosticCode::ForceOpenLoopReverseInBackup, groupedSourceData )
    { }

    LinearWaterjetOutputSources::LinearWaterjetOutputSources( AVX3PotentialSourceData& groupedSourceData ) :
        SteeringOutput( AVX3Types::DiagnosticCode::LinearSteeringOutput, groupedSourceData ),
        SteeringIncDecOutput( AVX3Types::DiagnosticCode::SteeringIncDecOutput, groupedSourceData ),
        ReverseOutput( AVX3Types::DiagnosticCode::LinearReverseOutput, groupedSourceData ),
        ReverseIncDecOutput( AVX3Types::DiagnosticCode::ReverseIncDecOutput, groupedSourceData ),
        SteeringOutputIsRamping( AVX3Types::DiagnosticCode::ApplySteeringRamp, groupedSourceData ),
        ReverseOutputIsRamping( AVX3Types::DiagnosticCode::ApplyReverseRamp, groupedSourceData )
    { }

    EngineOutputSources::EngineOutputSources( AVX3PotentialSourceData& groupedSourceData ) :
        ThrottleOutput( AVX3Types::DiagnosticCode::ThrottleOutput, groupedSourceData ),
        ApplyThrottleRamp( AVX3Types::DiagnosticCode::ApplyThrottleRamp, groupedSourceData ),
        ThrottleIncrementOutput( AVX3Types::DiagnosticCode::ThrottleIncrementOutput, groupedSourceData ),
        ThrottleDecrementOutput( AVX3Types::DiagnosticCode::ThrottleDecrementOutput, groupedSourceData )
    { }

    ControlResponseSources::ControlResponseSources( AVX3PotentialSourceData& groupedSourceData ) :
        ThrustScalingFactor( AVX3Types::DiagnosticCode::ThrustScalingFactor, groupedSourceData ),
        SteeringOutput( AVX3Types::DiagnosticCode::SteeringOutput, groupedSourceData ),
        ReverseOutput( AVX3Types::DiagnosticCode::ReverseOutput, groupedSourceData ),
        LinearThrottleOutput( AVX3Types::DiagnosticCode::LinearThrottleOutput, groupedSourceData ),
        JetShaftSpeedOutput( AVX3Types::DiagnosticCode::JetShaftSpeedOutput, groupedSourceData )
    { }

    ElectricMachineOutputSources::ElectricMachineOutputSources( AVX3PotentialSourceData& groupedSourceData ) :
        ModeOutput( AVX3Types::DiagnosticCode::ElectricMachineModeOutput, groupedSourceData ),
        RPMOutput( AVX3Types::DiagnosticCode::ElectricMachineRPMOutput, groupedSourceData ),
        PowerOutput( AVX3Types::DiagnosticCode::ElectricMachinePowerOutput, groupedSourceData ),
        TorqueOutput( AVX3Types::DiagnosticCode::ElectricMachineTorqueOutput, groupedSourceData )
    { }

    ExternalHybridOutputSources::ExternalHybridOutputSources( AVX3PotentialSourceData& groupedSourceData ) :
        ModeOutput( AVX3Types::DiagnosticCode::ExternalHybridPowerModeOutput, groupedSourceData ),
        ModeSequenceOutput( AVX3Types::DiagnosticCode::ExternalHybridPowerModeSequenceOutput, groupedSourceData ),
        ThrottleOutput( AVX3Types::DiagnosticCode::ExternalHybridThrottleOutput, groupedSourceData )
    { }

    ExtendedOutputSources::ExtendedOutputSources( AVX3PotentialSourceData& groupedSourceData ) :
        DigitalOutputState{ { AVX3Types::DiagnosticCode::ExtendedDigitalOutputState, groupedSourceData },
                            { AVX3Types::DiagnosticCode::ExtendedDigitalOutputState, groupedSourceData },
                            { AVX3Types::DiagnosticCode::ExtendedDigitalOutputState, groupedSourceData },
                            { AVX3Types::DiagnosticCode::ExtendedDigitalOutputState, groupedSourceData },
                            { AVX3Types::DiagnosticCode::ExtendedDigitalOutputState, groupedSourceData },
                            { AVX3Types::DiagnosticCode::ExtendedDigitalOutputState, groupedSourceData },
                            { AVX3Types::DiagnosticCode::ExtendedDigitalOutputState, groupedSourceData },
                            { AVX3Types::DiagnosticCode::ExtendedDigitalOutputState, groupedSourceData },
                            { AVX3Types::DiagnosticCode::ExtendedDigitalOutputState, groupedSourceData },
                            { AVX3Types::DiagnosticCode::ExtendedDigitalOutputState, groupedSourceData } },
        Relay1OutputState( AVX3Types::DiagnosticCode::ExtendedRelayOutputState, groupedSourceData ),
        Relay2OutputState( AVX3Types::DiagnosticCode::ExtendedRelayOutputState, groupedSourceData ),
        AnalogOutput{ { AVX3Types::DiagnosticCode::ExtendedAnalogOutput, groupedSourceData },
                      { AVX3Types::DiagnosticCode::ExtendedAnalogOutput, groupedSourceData } }
    {}
    HybridModeLimitSources::HybridModeLimitSources( AVX3PotentialSourceData& groupedSourceData ) :
        MaximumElectricRPM( AVX3Types::DiagnosticCode::HybridMaximumElectricRPM, groupedSourceData ),
        MaximumDieselRPM( AVX3Types::DiagnosticCode::HybridMaximumDieselRPM, groupedSourceData ),
        MaximumGenerationRPM( AVX3Types::DiagnosticCode::HybridMaximumGenerationRPM, groupedSourceData ),
        MaximumBoostRPM( AVX3Types::DiagnosticCode::HybridMaximumBoostRPM, groupedSourceData ),
        MaximumGenerationPowerRPM(AVX3Types::DiagnosticCode::MaximumGenerationPowerRPM, groupedSourceData )
    { }

    PowertrainLimitSources::PowertrainLimitSources( AVX3PotentialSourceData& groupedSourceData ) :
        IdleRPM(AVX3Types::DiagnosticCode::IdleRPM, groupedSourceData ),
        MaximumRPM(AVX3Types::DiagnosticCode::MaximumRPM, groupedSourceData )
    { }

    PropulsionOutputController::PropulsionOutputController() :
        _propulsionLineOutputGroupData( SystemConstraints::FastRateExpiryTime, SystemConstraints::FastRateOvertime ),
        _plinearWaterjetOutputSources( nullptr ),
        _phydraulicPowerIsPresent( nullptr ),
        _pengineOutputSources( nullptr ),
        _powertrainOutputGroupData( SystemConstraints::SlowRateExpiryTime, SystemConstraints::SlowRateOvertime ),
        _ppowertrainOutputSources( nullptr ),
        _electricMachineOutputGroupData( SystemConstraints::FastRateExpiryTime, SystemConstraints::FastRateOvertime ),
        _pelectricMachineOutputSources( nullptr ),
        _externalHybridOutputGroupData( SystemConstraints::FastRateExpiryTime, SystemConstraints::FastRateOvertime ),
        _pexternalHybridOutputSources( nullptr ),
        _hybridModeLimitsGroupData(),
        _phybridModeLimitsSources( nullptr ),
        _powertrainLimitsGroupData(),
        _ppowertrainLimitsSources( nullptr ),
        // PENDING - ControlResponse is fast-rate, so shouldn't this use the Fast-Rate Expiry Time?
        _controlResponseGroupData(),
        _ppropulsionControlResponseSources( nullptr ),
        _extendedOutputGroupData(),
        _pextendedOutputSources( nullptr )
    { }

    Source<GearboxState>& PropulsionOutputController::ShaftEngagementOutput()
    {
        _TRACE_ASSERT_( _ppowertrainOutputSources != nullptr );
        return _ppowertrainOutputSources->ShaftEngagementOutput;
    }

    const Source<GearboxState>& PropulsionOutputController::ShaftEngagementOutput() const
    {
        _TRACE_ASSERT_( _ppowertrainOutputSources != nullptr );
        return _ppowertrainOutputSources->ShaftEngagementOutput;
    }

    Source<GearboxState>& PropulsionOutputController::PhysicalGearboxOutput()
    {
        _TRACE_ASSERT_( _ppowertrainOutputSources != nullptr );
        return _ppowertrainOutputSources->PhysicalGearboxOutput;
    }

    const Source<GearboxState>& PropulsionOutputController::PhysicalGearboxOutput() const
    {
        _TRACE_ASSERT_( _ppowertrainOutputSources != nullptr );
        return _ppowertrainOutputSources->PhysicalGearboxOutput;
    }

    Source<Discrete>& PropulsionOutputController::AuxiliaryClutchOutput()
    {
        _TRACE_ASSERT_( _ppowertrainOutputSources != nullptr );
        return _ppowertrainOutputSources->AuxiliaryClutchOutput;
    }

    const Source<Discrete>& PropulsionOutputController::AuxiliaryClutchOutput() const
    {
        _TRACE_ASSERT_( _ppowertrainOutputSources != nullptr );
        return _ppowertrainOutputSources->AuxiliaryClutchOutput;
    }

    Source<Discrete>& PropulsionOutputController::GearboxHighRatioOutput()
    {
        _TRACE_ASSERT_( _ppowertrainOutputSources != nullptr );
        return _ppowertrainOutputSources->GearboxHighRatioOutput;
    }

    const Source<Discrete>& PropulsionOutputController::GearboxHighRatioOutput() const
    {
        _TRACE_ASSERT_( _ppowertrainOutputSources != nullptr );
        return _ppowertrainOutputSources->GearboxHighRatioOutput;
    }

    const Source<bool>& PropulsionOutputController::ForceOpenLoopSteeringInBackup() const
    {
        _TRACE_ASSERT_( _ppowertrainOutputSources != nullptr );
        return _ppowertrainOutputSources->ForceOpenLoopSteeringInBackup;
    }

    const Source<bool>& PropulsionOutputController::ForceOpenLoopReverseInBackup() const
    {
        _TRACE_ASSERT_( _ppowertrainOutputSources != nullptr );
        return _ppowertrainOutputSources->ForceOpenLoopReverseInBackup;
    }


    const Source<PercentageUnipolar>& PropulsionOutputController::LinearSteeringOutput() const
    {
        _TRACE_ASSERT_( _plinearWaterjetOutputSources != nullptr );
        return _plinearWaterjetOutputSources->SteeringOutput;
    }

    const Source<bool>& PropulsionOutputController::SteeringOutputIsRamping() const
    {
        _TRACE_ASSERT_( _plinearWaterjetOutputSources != nullptr );
        return _plinearWaterjetOutputSources->SteeringOutputIsRamping;
    }

    const Source<IncDec>& PropulsionOutputController::SteeringIncDecOutput() const
    {
        _TRACE_ASSERT_( _plinearWaterjetOutputSources != nullptr );
        return _plinearWaterjetOutputSources->SteeringIncDecOutput;
    }

    const Source<PercentageUnipolar>& PropulsionOutputController::LinearReverseOutput() const
    {
        _TRACE_ASSERT_( _plinearWaterjetOutputSources != nullptr );
        return _plinearWaterjetOutputSources->ReverseOutput;
    }

    const Source<bool>& PropulsionOutputController::ReverseOutputIsRamping() const
    {
        _TRACE_ASSERT_( _plinearWaterjetOutputSources != nullptr );
        return _plinearWaterjetOutputSources->ReverseOutputIsRamping;
    }

    const Source<IncDec>& PropulsionOutputController::ReverseIncDecOutput() const
    {
        _TRACE_ASSERT_( _plinearWaterjetOutputSources != nullptr );
        return _plinearWaterjetOutputSources->ReverseIncDecOutput;
    }

    Source<bool>& PropulsionOutputController::HydraulicPowerIsPresent()
    {
        _TRACE_ASSERT_( _phydraulicPowerIsPresent != nullptr );
        return *_phydraulicPowerIsPresent;
    }

    const Source<bool>& PropulsionOutputController::HydraulicPowerIsPresent() const
    {
        _TRACE_ASSERT_( _phydraulicPowerIsPresent != nullptr );
        return *_phydraulicPowerIsPresent;
    }

    const Source<PercentageUnipolar>& PropulsionOutputController::ThrottleOutput() const
    {
        _TRACE_ASSERT_( _pengineOutputSources != nullptr );
        return _pengineOutputSources->ThrottleOutput;
    }

    const Source<bool>& PropulsionOutputController::ApplyThrottleRamp() const
    {
        _TRACE_ASSERT_( _pengineOutputSources != nullptr );
        return _pengineOutputSources->ApplyThrottleRamp;
    }

    const Source<bool>& PropulsionOutputController::ThrottleIncrementOutput() const
    {
        _TRACE_ASSERT_( _pengineOutputSources != nullptr );
        return _pengineOutputSources->ThrottleIncrementOutput;
    }

    const Source<bool>& PropulsionOutputController::ThrottleDecrementOutput() const
    {
        _TRACE_ASSERT_( _pengineOutputSources != nullptr );
        return _pengineOutputSources->ThrottleDecrementOutput;
    }

    const Source<HJTypes::UnityScalar>& PropulsionOutputController::ControlResponseThrustScalingFactor() const
    {
        _TRACE_ASSERT_( _ppropulsionControlResponseSources != nullptr );
        return _ppropulsionControlResponseSources->ThrustScalingFactor;
    }

    const Source<HJTypes::PercentageBipolarShortish>& PropulsionOutputController::ControlResponseSteeringOutput() const
    {
        _TRACE_ASSERT_( _ppropulsionControlResponseSources != nullptr );
        return _ppropulsionControlResponseSources->SteeringOutput;
    }

    Source<HJTypes::PercentageBipolarShortish>& PropulsionOutputController::ControlResponseReverseOutput()
    {
        _TRACE_ASSERT_( _ppropulsionControlResponseSources != nullptr );
        return _ppropulsionControlResponseSources->ReverseOutput;
    }

    const Source<HJTypes::PercentageBipolarShortish>& PropulsionOutputController::ControlResponseReverseOutput() const
    {
        _TRACE_ASSERT_( _ppropulsionControlResponseSources != nullptr );
        return _ppropulsionControlResponseSources->ReverseOutput;
    }

    Source<PercentageShortFine>& PropulsionOutputController::ControlResponseLinearThrottleOutput()
    {
        _TRACE_ASSERT_( _ppropulsionControlResponseSources != nullptr );
        return _ppropulsionControlResponseSources->LinearThrottleOutput;
    }

    const Source<PercentageShortFine>& PropulsionOutputController::ControlResponseLinearThrottleOutput() const
    {
        _TRACE_ASSERT_( _ppropulsionControlResponseSources != nullptr );
        return _ppropulsionControlResponseSources->LinearThrottleOutput;
    }

    const Source<HJTypes::RPM>& PropulsionOutputController::ControlResponseRPMOutput() const
    {
        _TRACE_ASSERT_( _ppropulsionControlResponseSources != nullptr );
        return _ppropulsionControlResponseSources->JetShaftSpeedOutput;
    }

    const Source<HJTypes::ElectricMachineMode>& PropulsionOutputController::ElectricMachineModeOutput() const
    {
        _TRACE_ASSERT_( _pelectricMachineOutputSources != nullptr );
        return _pelectricMachineOutputSources->ModeOutput;
    }

    const Source<HJTypes::RPMBipolar>& PropulsionOutputController::ElectricMachineRPMOutput() const
    {
        _TRACE_ASSERT_( _pelectricMachineOutputSources != nullptr );
        return _pelectricMachineOutputSources->RPMOutput;
    }

    const Source<HJTypes::PowerUltraHighBipolar>& PropulsionOutputController::ElectricMachinePowerOutput() const
    {
        _TRACE_ASSERT_( _pelectricMachineOutputSources != nullptr );
        return _pelectricMachineOutputSources->PowerOutput;
    }

    const Source<HJTypes::TorqueBipolar>& PropulsionOutputController::ElectricMachineTorqueOutput() const
    {
        _TRACE_ASSERT_( _pelectricMachineOutputSources != nullptr );
        return _pelectricMachineOutputSources->TorqueOutput;
    }

    const Source<AVX3Types::VesselPowerMode>& PropulsionOutputController::ExternalHybridModeOutput() const
    {
        _TRACE_ASSERT_( _pexternalHybridOutputSources != nullptr );
        return _pexternalHybridOutputSources->ModeOutput;
    }

    const Source<uint8_t>& PropulsionOutputController::ExternalHybridModeSequenceOutput() const
    {
        _TRACE_ASSERT_( _pexternalHybridOutputSources != nullptr );
        return _pexternalHybridOutputSources->ModeSequenceOutput;
    }

    const Source<HJTypes::PercentageUnipolar>& PropulsionOutputController::ExternalHybridThrottleOutput() const
    {
        _TRACE_ASSERT_( _pexternalHybridOutputSources != nullptr );
        return _pexternalHybridOutputSources->ThrottleOutput;
    }

    const Source<HJTypes::Discrete>& PropulsionOutputController::DigitalOutputState( uint_fast8_t index ) const
    {
        _TRACE_ASSERT_( ( _pextendedOutputSources != nullptr ) && ( index < ExtendedOutputSources::NumOfDigitalIOs ) );
        return _pextendedOutputSources->DigitalOutputState[index];
    }

    const Source<HJTypes::RPM>& PropulsionOutputController::HybridMaximumElectricRPM() const
    {
        _TRACE_ASSERT_( _phybridModeLimitsSources != nullptr );
        return _phybridModeLimitsSources->MaximumElectricRPM;
    }

    const Source<HJTypes::RPM>& PropulsionOutputController::HybridMaximumDieselRPM() const
    {
        _TRACE_ASSERT_( _phybridModeLimitsSources != nullptr );
        return _phybridModeLimitsSources->MaximumDieselRPM;
    }

    const Source<HJTypes::RPM>& PropulsionOutputController::HybridMaximumGenerationRPM() const
    {
        _TRACE_ASSERT_( _phybridModeLimitsSources != nullptr );
        return _phybridModeLimitsSources->MaximumGenerationRPM;
    }

    const Source<HJTypes::RPM>& PropulsionOutputController::HybridMaximumBoostRPM() const
    {
        _TRACE_ASSERT_( _phybridModeLimitsSources != nullptr );
        return _phybridModeLimitsSources->MaximumBoostRPM;
    }

    const Source<HJTypes::RPMUnipolarCoarse>& PropulsionOutputController::MaximumGenerationPowerRPM() const
    {
        _TRACE_ASSERT_( _phybridModeLimitsSources != nullptr );
        return _phybridModeLimitsSources->MaximumGenerationPowerRPM;
    }

    const Source<HJTypes::RPM>& PropulsionOutputController::IdleRPM() const
    {
        _TRACE_ASSERT_( _ppowertrainLimitsSources != nullptr );
        return _ppowertrainLimitsSources->IdleRPM;
    }

    const Source<HJTypes::RPM>& PropulsionOutputController::MaximumRPM() const
    {
        _TRACE_ASSERT_( _ppowertrainLimitsSources != nullptr );
        return _ppowertrainLimitsSources->MaximumRPM;
    }

    const Source<bool>& PropulsionOutputController::Relay1OutputState() const
    {
        _TRACE_ASSERT_( _pextendedOutputSources != nullptr );
        return _pextendedOutputSources->Relay1OutputState;
    }

    const Source<bool>& PropulsionOutputController::Relay2OutputState() const
    {
        _TRACE_ASSERT_( _pextendedOutputSources != nullptr );
        return _pextendedOutputSources->Relay2OutputState;
    }

    const Source<HJTypes::PercentageShortishish>& PropulsionOutputController::AnalogOutput( uint_fast8_t index ) const
    {
        _TRACE_ASSERT_( ( _pextendedOutputSources != nullptr ) && ( index < ExtendedOutputSources::NumOfAnalogOutputs ) );
        return _pextendedOutputSources->AnalogOutput[index];
    }

    void PropulsionOutputController::AddPowertrainOutputSources( Heap& sourceHeap )
    {
        _ppowertrainOutputSources = new(sourceHeap) PowertrainOutputSources( _powertrainOutputGroupData );
    }

    void PropulsionOutputController::AddLinearWaterjetOutputSources( Heap& sourceHeap )
    {
        _plinearWaterjetOutputSources = new(sourceHeap) LinearWaterjetOutputSources( _propulsionLineOutputGroupData );
    }

    void PropulsionOutputController::AddHydraulicPowerIsPresentSource( Heap& sourceHeap )
    {
        _phydraulicPowerIsPresent = new( sourceHeap ) GroupedAutoSource<bool>( AVX3Types::DiagnosticCode::HydraulicPowerIsPresent, _propulsionLineOutputGroupData );
    }

    void PropulsionOutputController::AddEngineOutputSources( Heap& sourceHeap )
    {
        _pengineOutputSources = new(sourceHeap) EngineOutputSources( _propulsionLineOutputGroupData );
    }

    void PropulsionOutputController::AddControlResponseSources( Heap& sourceHeap )
    {
        _ppropulsionControlResponseSources = new( sourceHeap ) ControlResponseSources( _controlResponseGroupData );
    }

    void PropulsionOutputController::AddElectricMachineOutputSources( Heap& sourceHeap )
    {
        _pelectricMachineOutputSources = new(sourceHeap) ElectricMachineOutputSources( _electricMachineOutputGroupData );
    }

    void PropulsionOutputController::AddExternalHybridOutputSources( Heap& sourceHeap )
    {
        _pexternalHybridOutputSources = new(sourceHeap) ExternalHybridOutputSources( _externalHybridOutputGroupData );
    }

    void PropulsionOutputController::AddExtendedOutputSources( Heap& sourceHeap )
    {
        _pextendedOutputSources = new( sourceHeap ) ExtendedOutputSources( _extendedOutputGroupData );
    }

    void PropulsionOutputController::AddHybridModeLimitSources( Heap& sourceHeap )
    {
        _phybridModeLimitsSources = new( sourceHeap ) HybridModeLimitSources( _hybridModeLimitsGroupData );
    }

    void PropulsionOutputController::AddPowertrainLimitSources( Heap& sourceHeap )
    {
        _ppowertrainLimitsSources = new( sourceHeap ) PowertrainLimitSources( _powertrainLimitsGroupData );
    }

    void PropulsionOutputController::AddAllNonElectricOptionalSources( Heap& sourceHeap )
    {
        AddPowertrainOutputSources( sourceHeap );
        AddLinearWaterjetOutputSources( sourceHeap );
        AddControlResponseSources( sourceHeap );
        AddEngineOutputSources( sourceHeap );
        // NOTE: We do NOT include 'ExtendedOutputSources' here as it is such a niche use-case
    }

    void PropulsionOutputController::Tick()
    {
        // Tick PropulsionOutputController sources
        {
            if ( _ppowertrainOutputSources != nullptr )
            {
            SourceEvents eventFlags;

                _ppowertrainOutputSources->PhysicalGearboxOutput.Tick( eventFlags );
                _ppowertrainOutputSources->ShaftEngagementOutput.Tick( eventFlags );
                _ppowertrainOutputSources->AuxiliaryClutchOutput.Tick( eventFlags );
                _ppowertrainOutputSources->GearboxHighRatioOutput.Tick( eventFlags );
                _ppowertrainOutputSources->ForceOpenLoopSteeringInBackup.Tick( eventFlags );
                _ppowertrainOutputSources->ForceOpenLoopReverseInBackup.Tick( eventFlags );
                // Always Tick the PotentialSourceData LAST!
                _powertrainOutputGroupData.Tick();

                PullUpdatedTriggerIfRelevant<PropulsionOutputController>( PowertrainOutputUpdated, *this, eventFlags );
            }
        }
        {
            SourceEvents eventFlags;
            if ( _plinearWaterjetOutputSources != nullptr )
            {
                _plinearWaterjetOutputSources->SteeringOutput.Tick( eventFlags );
                _plinearWaterjetOutputSources->SteeringIncDecOutput.Tick( eventFlags );
                _plinearWaterjetOutputSources->ReverseOutput.Tick( eventFlags );
                _plinearWaterjetOutputSources->ReverseIncDecOutput.Tick( eventFlags );
                _plinearWaterjetOutputSources->SteeringOutputIsRamping.Tick( eventFlags );
                _plinearWaterjetOutputSources->ReverseOutputIsRamping.Tick( eventFlags );
            }
            if ( _phydraulicPowerIsPresent != nullptr )
            {
                _phydraulicPowerIsPresent->Tick( eventFlags );
            }
            if ( _pengineOutputSources != nullptr )
            {
                _pengineOutputSources->ThrottleOutput.Tick( eventFlags );
                _pengineOutputSources->ApplyThrottleRamp.Tick( eventFlags );
                _pengineOutputSources->ThrottleIncrementOutput.Tick( eventFlags );
                _pengineOutputSources->ThrottleDecrementOutput.Tick( eventFlags );
            }
            // NOTE: There was no 'Updated' call for these in the previous implementation...
            PullUpdatedTriggerIfRelevant<PropulsionOutputController>( PropulsionOutputUpdated, *this, eventFlags );
        }
        // Always Tick the PotentialSourceData LAST!
        _propulsionLineOutputGroupData.Tick();
        {
            SourceEvents eventFlags;

            if ( _ppropulsionControlResponseSources != nullptr )
            {
                _ppropulsionControlResponseSources->ThrustScalingFactor.Tick( eventFlags );
                _ppropulsionControlResponseSources->SteeringOutput.Tick( eventFlags );
                _ppropulsionControlResponseSources->ReverseOutput.Tick( eventFlags );
                _ppropulsionControlResponseSources->LinearThrottleOutput.Tick( eventFlags );
                _ppropulsionControlResponseSources->JetShaftSpeedOutput.Tick( eventFlags );

                // Always Tick the PotentialSourceData LAST!
                _controlResponseGroupData.Tick();
            }
            PullUpdatedTriggerIfRelevant<PropulsionOutputController>( PropulsionControlResponseUpdated, *this, eventFlags );
        }
        {
            SourceEvents eventFlags;

            if ( _pelectricMachineOutputSources != nullptr )
            {
                _pelectricMachineOutputSources->ModeOutput.Tick( eventFlags );
                _pelectricMachineOutputSources->RPMOutput.Tick( eventFlags );
                _pelectricMachineOutputSources->PowerOutput.Tick( eventFlags );
                _pelectricMachineOutputSources->TorqueOutput.Tick( eventFlags );

                // Always Tick the PotentialSourceData LAST!
                _electricMachineOutputGroupData.Tick();
            }
            PullUpdatedTriggerIfRelevant<PropulsionOutputController>( ElectricMachineOutputUpdated, *this, eventFlags );
        }
        {
            SourceEvents eventFlags;

            if ( _pexternalHybridOutputSources != nullptr )
            {
                _pexternalHybridOutputSources->ModeOutput.Tick( eventFlags );
                _pexternalHybridOutputSources->ModeSequenceOutput.Tick( eventFlags );
                _pexternalHybridOutputSources->ThrottleOutput.Tick( eventFlags );

                // Always Tick the PotentialSourceData LAST!
                _externalHybridOutputGroupData.Tick();
            }
            PullUpdatedTriggerIfRelevant<PropulsionOutputController>( ExternalHybridOutputUpdated, *this, eventFlags );
        }
        if ( _pextendedOutputSources != nullptr )
        {
            SourceEvents eventFlags;
            for ( auto& source : _pextendedOutputSources->DigitalOutputState )
            {
                source.Tick( eventFlags );
            }
            _pextendedOutputSources->Relay1OutputState.Tick( eventFlags );
            _pextendedOutputSources->Relay2OutputState.Tick( eventFlags );
            for ( auto& source : _pextendedOutputSources->AnalogOutput )
            {
                source.Tick( eventFlags );
            }
            // Always Tick the PotentialSourceData LAST!
            _extendedOutputGroupData.Tick();
            PullUpdatedTriggerIfRelevant<PropulsionOutputController>( ExtendedIOOutputUpdated, *this, eventFlags );
        }
        {
            SourceEvents eventFlags;

            if ( _phybridModeLimitsSources != nullptr )
            {
                _phybridModeLimitsSources->MaximumElectricRPM.Tick( eventFlags );
                _phybridModeLimitsSources->MaximumDieselRPM.Tick( eventFlags );
                _phybridModeLimitsSources->MaximumGenerationRPM.Tick( eventFlags );
                _phybridModeLimitsSources->MaximumBoostRPM.Tick( eventFlags );
                _phybridModeLimitsSources->MaximumGenerationPowerRPM.Tick( eventFlags );

                // Always Tick the PotentialSourceData LAST!
                _hybridModeLimitsGroupData.Tick();
            }
            PullUpdatedTriggerIfRelevant<PropulsionOutputController>( HybridModeLimitsUpdated, *this, eventFlags );
        }
        {
            SourceEvents eventFlags;

            if ( _ppowertrainLimitsSources != nullptr )
            {
                _ppowertrainLimitsSources->IdleRPM.Tick( eventFlags );
                _ppowertrainLimitsSources->MaximumRPM.Tick( eventFlags );

                // Always Tick the PotentialSourceData LAST!
                _powertrainLimitsGroupData.Tick();
            }
            PullUpdatedTriggerIfRelevant<PropulsionOutputController>( PowertrainLimitsUpdated, *this, eventFlags );
        }
    }

    bool PropulsionOutputController::Host( IVisitor<IModelItem&>& visitor )
    {
        // Visit PropulsionOutputController sources
        bool keepHosting =
            ( _ppowertrainOutputSources == nullptr ||
                ( visitor.Visit( _ppowertrainOutputSources->PhysicalGearboxOutput ) &&
                  visitor.Visit( _ppowertrainOutputSources->ShaftEngagementOutput ) &&
                  visitor.Visit( _ppowertrainOutputSources->AuxiliaryClutchOutput ) &&
                  visitor.Visit( _ppowertrainOutputSources->GearboxHighRatioOutput ) &&
                  visitor.Visit( _ppowertrainOutputSources->ForceOpenLoopSteeringInBackup ) &&
                  visitor.Visit( _ppowertrainOutputSources->ForceOpenLoopReverseInBackup ) )
            ) &&
            ( _plinearWaterjetOutputSources == nullptr ||
                ( visitor.Visit( _plinearWaterjetOutputSources->SteeringOutput ) &&
                  visitor.Visit( _plinearWaterjetOutputSources->SteeringIncDecOutput ) &&
                  visitor.Visit( _plinearWaterjetOutputSources->ReverseOutput ) &&
                  visitor.Visit( _plinearWaterjetOutputSources->ReverseIncDecOutput ) &&
                  visitor.Visit( _plinearWaterjetOutputSources->SteeringOutputIsRamping ) &&
                  visitor.Visit( _plinearWaterjetOutputSources->ReverseOutputIsRamping ) )
            ) &&
            ( _phydraulicPowerIsPresent == nullptr || visitor.Visit( *_phydraulicPowerIsPresent ) ) &&
            ( _pengineOutputSources == nullptr ||
                ( visitor.Visit( _pengineOutputSources->ThrottleOutput ) &&
                  visitor.Visit( _pengineOutputSources->ApplyThrottleRamp ) &&
                  visitor.Visit( _pengineOutputSources->ThrottleIncrementOutput ) &&
                  visitor.Visit( _pengineOutputSources->ThrottleDecrementOutput ) )
            ) &&
            ( _ppropulsionControlResponseSources == nullptr ||
                ( visitor.Visit( _ppropulsionControlResponseSources->ThrustScalingFactor ) &&
                  visitor.Visit( _ppropulsionControlResponseSources->SteeringOutput ) &&
                  visitor.Visit( _ppropulsionControlResponseSources->ReverseOutput ) &&
                  visitor.Visit( _ppropulsionControlResponseSources->LinearThrottleOutput ) &&
                  visitor.Visit( _ppropulsionControlResponseSources->JetShaftSpeedOutput ) )
            ) &&
            ( _pelectricMachineOutputSources == nullptr ||
                ( visitor.Visit( _pelectricMachineOutputSources->ModeOutput ) &&
                  visitor.Visit( _pelectricMachineOutputSources->RPMOutput ) &&
                  visitor.Visit( _pelectricMachineOutputSources->PowerOutput ) &&
                  visitor.Visit( _pelectricMachineOutputSources->TorqueOutput ) )
            ) &&
            ( _pexternalHybridOutputSources == nullptr ||
                ( visitor.Visit( _pexternalHybridOutputSources->ModeOutput ) &&
                  visitor.Visit( _pexternalHybridOutputSources->ModeSequenceOutput ) &&
                  visitor.Visit( _pexternalHybridOutputSources->ThrottleOutput ) )
            ) &&
            ( _phybridModeLimitsSources == nullptr ||
                ( visitor.Visit( _phybridModeLimitsSources->MaximumElectricRPM ) &&
                  visitor.Visit( _phybridModeLimitsSources->MaximumDieselRPM ) &&
                  visitor.Visit( _phybridModeLimitsSources->MaximumGenerationRPM ) &&
                  visitor.Visit( _phybridModeLimitsSources->MaximumBoostRPM ) &&
                  visitor.Visit( _phybridModeLimitsSources->MaximumGenerationPowerRPM ) )
            ) &&
            ( _ppowertrainLimitsSources == nullptr ||
                ( visitor.Visit( _ppowertrainLimitsSources->IdleRPM ) &&
                  visitor.Visit( _ppowertrainLimitsSources->MaximumRPM ) )
            );
        // This one requires an inner loop...
        if ( keepHosting && ( _pextendedOutputSources != nullptr ) )
        {
            for ( uint_fast8_t i = 0; ( i < ExtendedOutputSources::NumOfDigitalIOs ) && keepHosting; i++ )
            {
                keepHosting = visitor.Visit( _pextendedOutputSources->DigitalOutputState[i] );
    }
            keepHosting = keepHosting && visitor.Visit( _pextendedOutputSources->Relay1OutputState );
            keepHosting = keepHosting && visitor.Visit( _pextendedOutputSources->Relay2OutputState );
            for ( uint_fast8_t i = 0; ( i < ExtendedOutputSources::NumOfAnalogOutputs ) && keepHosting; i++ )
            {
                keepHosting = visitor.Visit( _pextendedOutputSources->AnalogOutput[i] );
            }
        }
        return keepHosting;
    }

    // Source Updaters - Update Sources by processing incoming messages

    void PropulsionOutputController::UpdatePropulsionOutput( const LinearPropulsionLineOutput& message,
                                                             AVX3::Node* psourceNode, uint8_t sourceNetwork, bool pullTrigger )
    {
        // NOTE that this may come from a PCU *OR* a CCU - so don't bother checking the Unit Type.
        // Just accept anything that has a `PropulsionLine` System Function.
        auto* ppline = ( psourceNode != nullptr ) ? psourceNode->BaseUnit().PropulsionLine()
                                                  : nullptr;
        if ( ppline != nullptr )
        {
            auto* psourceOwner = ppline->PropulsionOutputController();
            if ( psourceOwner != nullptr )
            {
                // Update Sources (using the message Network Reference as Source 'Identifier')
                {
                    SourceEvents eventFlags;

                    if ( psourceOwner->_plinearWaterjetOutputSources != nullptr )
                    {
                        psourceOwner->_plinearWaterjetOutputSources->SteeringOutput.Update( message.Steering, sourceNetwork, eventFlags );
                        psourceOwner->_plinearWaterjetOutputSources->SteeringIncDecOutput.Update( message.SteeringIncDec, sourceNetwork, eventFlags );
                        psourceOwner->_plinearWaterjetOutputSources->ReverseOutput.Update( message.Reverse, sourceNetwork, eventFlags );
                        psourceOwner->_plinearWaterjetOutputSources->ReverseIncDecOutput.Update( message.ReverseIncDec, sourceNetwork, eventFlags );
                        psourceOwner->_plinearWaterjetOutputSources->SteeringOutputIsRamping.Update( message.SteeringIsRamping, sourceNetwork, eventFlags );
                        psourceOwner->_plinearWaterjetOutputSources->ReverseOutputIsRamping.Update( message.ReverseIsRamping, sourceNetwork, eventFlags );
                    }
                    if ( psourceOwner->_phydraulicPowerIsPresent != nullptr )
                    {
                        psourceOwner->_phydraulicPowerIsPresent->Update( message.HydraulicPowerIsPresent, sourceNetwork, eventFlags );
                    }
                    if ( psourceOwner->_pengineOutputSources != nullptr )
                    {
                        psourceOwner->_pengineOutputSources->ThrottleOutput.Update( message.Throttle, sourceNetwork, eventFlags );
                        psourceOwner->_pengineOutputSources->ThrottleIncrementOutput.Update( message.ThrottleIncrement, sourceNetwork, eventFlags );
                        psourceOwner->_pengineOutputSources->ThrottleDecrementOutput.Update( message.ThrottleDecrement, sourceNetwork, eventFlags );
                    }

                    // Notify users of potential changes, ONLY if this Node is the Leader
                    PullUpdatedTriggerIfRelevant<PropulsionOutputController>( PropulsionOutputUpdated, *psourceOwner, eventFlags, pullTrigger );
                }
            }
        }
    }

    void PropulsionOutputController::Update( const PowertrainOutput& message,
                                             AVX3::Node* psourceNode, uint8_t sourceNetwork, bool pullTrigger )
                {
        // NOTE that this may come from a PCU *OR* a CCU - so don't bother checking the Unit Type.
        // Just accept anything that has a `PropulsionLine` System Function.
        auto* ppline = ( psourceNode != nullptr ) ? psourceNode->BaseUnit().PropulsionLine()
                                                  : nullptr;
        if ( ppline != nullptr )
        {
            if ( auto* psourceOwner = ppline->PropulsionOutputController();
                ( psourceOwner != nullptr ) && ( psourceOwner->_ppowertrainOutputSources != nullptr ) )
            {
                // Update Sources (using the message Network Reference as Source 'Identifier')
                // NOTE that much of this used to be in the LinearPropulsionLineOutput message; and back then we want the Transmission-related
                // Output to be updated after the PropulsionOutput so that propulsion demands (i.e throttles) were updated before the gearbox
                // and shaft were updated
                    SourceEvents eventFlags;

                psourceOwner->_ppowertrainOutputSources->PhysicalGearboxOutput.Update( message.PhysicalGearbox, sourceNetwork, eventFlags );
                psourceOwner->_ppowertrainOutputSources->ShaftEngagementOutput.Update( message.ShaftEngagement, sourceNetwork, eventFlags );
                psourceOwner->_ppowertrainOutputSources->AuxiliaryClutchOutput.Update( message.AuxiliaryClutch, sourceNetwork, eventFlags );
                psourceOwner->_ppowertrainOutputSources->GearboxHighRatioOutput.Update( message.GearboxHighRatio, sourceNetwork, eventFlags );
                psourceOwner->_ppowertrainOutputSources->ForceOpenLoopSteeringInBackup.Update( message.ForceOpenLoopSteeringInBackup,
                                                                                               sourceNetwork, eventFlags );
                psourceOwner->_ppowertrainOutputSources->ForceOpenLoopReverseInBackup.Update( message.ForceOpenLoopReverseInBackup,
                                                                                              sourceNetwork, eventFlags );
                    // Notify users of potential changes, ONLY if this Node is the Leader
                PullUpdatedTriggerIfRelevant<PropulsionOutputController>( PowertrainOutputUpdated, *psourceOwner, eventFlags, pullTrigger );
                }
            }
        }

    void PropulsionOutputController::UpdatePropulsionControlResponse( const PropulsionControlResponse& message,
                                                                      AVX3::Node* psourceNode, uint8_t sourceNetwork, bool pullTrigger )
    {
        // NOTE that this may come from a PCU *OR* a CCU - so don't bother checking the Unit Type.
        // Just accept anything that has a `PropulsionLine` System Function.
        auto* ppline = ( psourceNode != nullptr ) ? psourceNode->BaseUnit().PropulsionLine()
                                                  : nullptr;
        if ( ppline != nullptr )
        {
            auto* psourceOwner = ppline->PropulsionOutputController();
            if ( psourceOwner != nullptr )
            {
                // Update Sources (using the message Network Reference as Source 'Identifier')
                SourceEvents eventFlags;

                if ( psourceOwner->_ppropulsionControlResponseSources != nullptr )
                {
                    psourceOwner->_ppropulsionControlResponseSources->ThrustScalingFactor.Update( message.ThrustScalingFactor, sourceNetwork, eventFlags );
                    psourceOwner->_ppropulsionControlResponseSources->SteeringOutput.Update( message.SteeringOutput, sourceNetwork, eventFlags );
                    psourceOwner->_ppropulsionControlResponseSources->ReverseOutput.Update( message.ReverseOutput, sourceNetwork, eventFlags );
                    psourceOwner->_ppropulsionControlResponseSources->LinearThrottleOutput.Update( message.LinearThrottleOutput, sourceNetwork, eventFlags );
                    psourceOwner->_ppropulsionControlResponseSources->JetShaftSpeedOutput.Update( message.JetShaftSpeedOutput, sourceNetwork, eventFlags );
                }
                // Notify users of potential changes, ONLY if this Node is the Leader
                PullUpdatedTriggerIfRelevant<PropulsionOutputController>( PropulsionControlResponseUpdated, *psourceOwner, eventFlags, pullTrigger );
            }
        }
    }

    void PropulsionOutputController::UpdateElectricMachineOutput( const ElectricMachineOutput& message,
                                                                  AVX3::Node* psourceNode, uint8_t sourceNetwork, bool pullTrigger )
    {
        // NOTE that this may come from a PCU *OR* a CCU - so don't bother checking the Unit Type.
        // Just accept anything that has a `PropulsionLine` System Function.
        auto* ppline = ( psourceNode != nullptr ) ? psourceNode->BaseUnit().PropulsionLine()
                                                  : nullptr;
        if ( ppline != nullptr )
        {
            auto* psourceOwner = ppline->PropulsionOutputController();
            if ( psourceOwner != nullptr )
            {
                // Update Sources (using the message Network Reference as Source 'Identifier')
                SourceEvents eventFlags;

                if ( psourceOwner->_pelectricMachineOutputSources != nullptr )
                {
                    psourceOwner->_pelectricMachineOutputSources->ModeOutput.Update( message.Mode, sourceNetwork, eventFlags );
                    psourceOwner->_pelectricMachineOutputSources->PowerOutput.Update( message.Power, sourceNetwork, eventFlags );
                    psourceOwner->_pelectricMachineOutputSources->RPMOutput.Update( message.RPM, sourceNetwork, eventFlags );
                    psourceOwner->_pelectricMachineOutputSources->TorqueOutput.Update( message.Torque, sourceNetwork, eventFlags );
                }

                // Notify users of potential changes, ONLY if this Node is the Leader
                PullUpdatedTriggerIfRelevant<PropulsionOutputController>( ElectricMachineOutputUpdated, *psourceOwner, eventFlags, pullTrigger );
            }
        }
    }

    void PropulsionOutputController::UpdateExternalHybridOutput( const ExternalHybridOutput& message,
                                                                 AVX3::Node* psourceNode, uint8_t sourceNetwork, bool pullTrigger )
    {
        // NOTE that this may come from a PCU *OR* a CCU - so don't bother checking the Unit Type.
        // Just accept anything that has a `PropulsionLine` System Function.
        auto* ppline = ( psourceNode != nullptr ) ? psourceNode->BaseUnit().PropulsionLine()
                                                  : nullptr;
        if ( ppline != nullptr )
        {
            auto* psourceOwner = ppline->PropulsionOutputController();
            if ( psourceOwner != nullptr )
            {
                // Update Sources (using the message Network Reference as Source 'Identifier')
                SourceEvents eventFlags;

                if ( psourceOwner->_pexternalHybridOutputSources != nullptr )
                {
                    psourceOwner->_pexternalHybridOutputSources->ModeOutput.Update( message.PowerMode, sourceNetwork, eventFlags );
                    psourceOwner->_pexternalHybridOutputSources->ModeSequenceOutput.Update( message.PowerModeSequence, sourceNetwork, eventFlags );
                    psourceOwner->_pexternalHybridOutputSources->ThrottleOutput.Update( message.Throttle, sourceNetwork, eventFlags );
                }

                // Notify users of potential changes, ONLY if this Node is the Leader
                PullUpdatedTriggerIfRelevant<PropulsionOutputController>( ExternalHybridOutputUpdated, *psourceOwner, eventFlags, pullTrigger );
            }
        }
    }

    void PropulsionOutputController::Update( const PropulsionLineExtendedOutput& message,
                                             AVX3::Node* psourceNode, uint8_t sourceNetwork, bool pullTrigger )
    {
        // NOTE that this may come from a PCU *OR* a CCU - so don't bother checking the Unit Type.
        // Just accept anything that has a `PropulsionLine` System Function.
        auto* ppline = ( psourceNode != nullptr ) ? psourceNode->BaseUnit().PropulsionLine()
                                                  : nullptr;
        if ( ppline != nullptr )
        {
            auto* psourceOwner = ppline->PropulsionOutputController();
            if ( psourceOwner != nullptr )
            {
                // Update Sources (using the message Network Reference as Source 'Identifier')

                if ( psourceOwner->_pextendedOutputSources != nullptr )
                {
                    SourceEvents eventFlags;

                    {
                        uint_fast8_t i = 0;
                        static_assert( ExtendedOutputSources::NumOfDigitalIOs <= PropulsionLineExtendedOutput::DigitalOutputsCapacity, "Incorrect Assumption will lead to Assertion!" );
                        for ( auto& source : psourceOwner->_pextendedOutputSources->DigitalOutputState )
                        {
                            source.Update( message.DigitalOutputs[i], sourceNetwork, eventFlags );
                            i++;
                        }
                    }
                    psourceOwner->_pextendedOutputSources->Relay1OutputState.Update( message.RelayOutputs[0], sourceNetwork, eventFlags );
                    psourceOwner->_pextendedOutputSources->Relay2OutputState.Update( message.RelayOutputs[1], sourceNetwork, eventFlags );

                    {
                        uint_fast8_t i = 0;
                        static_assert( ExtendedOutputSources::NumOfAnalogOutputs <= PropulsionLineExtendedOutput::AnalogOutputsCapacity, "Incorrect Assumption will lead to Assertion!" );
                        for ( auto& source : psourceOwner->_pextendedOutputSources->AnalogOutput )
                        {
                            source.Update( message.AnalogOutputs[i], sourceNetwork, eventFlags );
                            i++;
                        }
                    }

                    // Notify users of changes, ONLY if this node is the leader
                    PullUpdatedTriggerIfRelevant<PropulsionOutputController>( ExtendedIOOutputUpdated, *psourceOwner, eventFlags, pullTrigger );
                }
            }
        }
    }

    void PropulsionOutputController::UpdateHybridModeLimits( const HybridModeLimits& message,
                                                             AVX3::Node* psourceNode, uint8_t sourceNetwork, bool pullTrigger )
    {
        // This may come from a PCU or a CCU.
        auto* ppline = ( psourceNode != nullptr ) ? psourceNode->BaseUnit().PropulsionLine()
                                                  : nullptr;
        if ( ppline != nullptr )
        {
            auto* psourceOwner = ppline->PropulsionOutputController();
            if ( psourceOwner != nullptr )
            {
                // Update Sources (using the message Network Reference as Source 'Identifier')
                SourceEvents eventFlags;

                if ( psourceOwner->_phybridModeLimitsSources != nullptr )
                {
                    psourceOwner->_phybridModeLimitsSources->MaximumElectricRPM.Update( message.MaximumElectricRPM, sourceNetwork, eventFlags );
                    psourceOwner->_phybridModeLimitsSources->MaximumDieselRPM.Update( message.MaximumDieselRPM, sourceNetwork, eventFlags );
                    psourceOwner->_phybridModeLimitsSources->MaximumGenerationRPM.Update( message.MaximumGenerationRPM, sourceNetwork, eventFlags );
                    psourceOwner->_phybridModeLimitsSources->MaximumBoostRPM.Update( message.MaximumBoostRPM, sourceNetwork, eventFlags );
                    psourceOwner->_phybridModeLimitsSources->MaximumGenerationPowerRPM.Update( message.MaximumGenerationPowerRPM, sourceNetwork, eventFlags );
                }

                // Notify users of potential changes, ONLY if this Node is the Leader
                PullUpdatedTriggerIfRelevant<PropulsionOutputController>( HybridModeLimitsUpdated, *psourceOwner, eventFlags, pullTrigger );
            }
        }
    }

    void PropulsionOutputController::UpdatePowertrainLimits( const PowertrainLimits& message,
                                                             AVX3::Node* psourceNode, uint8_t sourceNetwork, bool pullTrigger )
    {
        // This may come from a PCU or a CCU.
        auto* ppline = ( psourceNode != nullptr ) ? psourceNode->BaseUnit().PropulsionLine()
                                                  : nullptr;
        if ( ppline != nullptr )
        {
            auto* psourceOwner = ppline->PropulsionOutputController();
            if ( psourceOwner != nullptr )
            {
                // Update Sources (using the message Network Reference as Source 'Identifier')
                SourceEvents eventFlags;

                if ( psourceOwner->_ppowertrainLimitsSources != nullptr )
                {
                    psourceOwner->_ppowertrainLimitsSources->IdleRPM.Update( message.IdleRPM, sourceNetwork, eventFlags );
                    psourceOwner->_ppowertrainLimitsSources->MaximumRPM.Update( message.MaximumRPM, sourceNetwork, eventFlags );
                }

                // Notify users of potential changes, ONLY if this Node is the Leader
                PullUpdatedTriggerIfRelevant<PropulsionOutputController>( PowertrainLimitsUpdated, *psourceOwner, eventFlags, pullTrigger );
            }
        }
    }

}
// namespace HamJet::Models::SystemModels::AVX3
