/// AdvancedControlProcessor
///
/// Given an AdvancedController system model item, can fill in the X and Y thrust demands in a set of RemotePropulsionVectorDemand messages
/// (one per propulsion line), and can also update a VesselVectorControlCapability message with the thrust-scaling factor applied during the
/// previous demand allocation.
/// Given a list of PropulsionLine system model items can fill in the Surge, Sway and Yaw fields of a VesselVectorFeedback message.
/// Also responsible for (re-)initialising the VesselModel whenever parameters are updated.
///

// Includes
#include "AdvancedControlProcessor.h"
#include "ThreeAxisControlSetProcessor.h"
#include "ControlModeManager.h"
#include "VesselControlParameters.h"
#include "VesselControlMeasurements.h"

#include "Context.h"

#include "HJDataUtilities/Convert.h"
#include "AVX3SystemModel/SystemConstraints.h"
#include "SystemModelBase/PropulsionLineMap.h"
#include "HamRTime/Math/Math.h"
#include "HJThrustModels/VesselModel.h"

using namespace HamJet::Data::Utilities;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::RTE::Collections;
using namespace HamJet::RTE::Math;
using namespace HamJet::Models::Control;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::Models::System;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;

ControlAllocationMethod AVX3::AdvancedControlProcessor::_currentAllocationMethod = ControlAllocationMethod::Invalid;
UnityScalar AVX3::AdvancedControlProcessor::_lastThrustScalingFactor = UnityScalar::NotFitted;

void AVX3::AdvancedControlProcessor::HandleNewParametersLoaded()
{
    UpdateVesselModel();
}

void AVX3::AdvancedControlProcessor::HandleMeasurementsUpdated()
{
    UpdateVesselModel();
}

void AVX3::AdvancedControlProcessor::UpdateVesselModel()
{
    static HamJet::Models::Control::JetThruster jetThrusters[VesselModel::MaxJetCount];

    uint_fast8_t boundPropulsionLineCount = Context::PropulsionLineCount();

    // Do an early check that the Vessel Model needs to and can be used
    if ( !DEPRECATEDVesselControlParameters::ThrustVectorControlMethodIsEnabled() ||
         !VesselModel::JetCountIsSupported( boundPropulsionLineCount ) )
    {
        // Re-initialised with invalid configuration.
        // Reset the VesselModel to an uninitialised state. Any attempts to use it will return an Error code
        VesselModel::Reset();
        return;
    }

    bool allFieldsValid = true;

    for ( uint_fast8_t i = 0; ( i < boundPropulsionLineCount ) && allFieldsValid; i++ )
    {
        auto location = DEPRECATEDVesselControlParameters::JetOffsetLocation( i );
        float jetOffsetInX = Convert::ToFloat( DEPRECATEDVesselControlParameters::JetOffset( location ).InX );
        float jetOffsetInY = Convert::ToFloat( DEPRECATEDVesselControlParameters::JetOffset( location ).InY );

        uint32_t allocatedThrustIndex = VesselModel::AllocatedThrustIndex( location, boundPropulsionLineCount );
        float aheadMax = Convert::ToFloat( VesselControlMeasurements::JetThrustEnvelopeAheadMax( location ) );
        float asternMax = Convert::ToFloat( VesselControlMeasurements::JetThrustEnvelopeAsternMax( location ) );
        float swayMax = Convert::ToFloat( VesselControlMeasurements::JetThrustEnvelopeSwayMax( location ) );

        if ( IsFinite( jetOffsetInX ) && IsFinite( jetOffsetInY ) &&
             ( allocatedThrustIndex < VesselModel::MaxJetCount ) &&
             IsFinite( aheadMax ) &&
             IsFinite( asternMax ) &&
             IsFinite( swayMax ) )
        {
            // The VesselModel expects the jet offsets as negative floats in metres
            jetThrusters[allocatedThrustIndex].Init( -jetOffsetInX, -jetOffsetInY, { aheadMax, asternMax, swayMax } );
        }
        else
        {
            allFieldsValid = false;
        }
    }

    if ( allFieldsValid )
    {
        VesselModel::Init( jetThrusters, boundPropulsionLineCount, DEPRECATEDVesselControlParameters::AdvancedControlsOnlyUseOuterPropulsionLines() );
    }
    else
    {
        // Re-initialised with invalid parameters.
        // Reset the VesselModel to an uninitialised state. Any attempts to use it will return an Error code
        VesselModel::Reset();
    }
}

bool AVX3::AdvancedControlProcessor::UpdatePropulsionVectorDemandMessages( RemotePropulsionVectorDemand* pdemandMessages,
                                                                           GearboxState* pgearboxesDemands,
                                                                           uint32_t demandMessagesCount,
                                                                           AdvancedController& advancedController,
                                                                           SystemModel::PropulsionLineVector& propulsionLines )
{
    // Check that the number of propulsion lines we have been given is supported
    // by the VesselModel, and that the demandMessages array is big enough
    if ( !VesselModel::JetCountIsSupported( propulsionLines.Count() ) )
    {
        _DEBUG_ASSERT_( false );
        return false;
    }
    if ( ( pdemandMessages == nullptr ) ||
         ( pgearboxesDemands == nullptr ) ||
         ( demandMessagesCount < propulsionLines.Count() ) )
    {
        return false;
    }

    bool thrustsAllocatedOK = false;
    JetThrustPercent allocatedThrusts[VesselModel::MaxJetCount];
    bool utilizedJets[VesselModel::MaxJetCount];
    float jetThrustScalingFactors[VesselModel::MaxJetCount];
    bool jetThrustScalingFactorsOK = true;
    float thrustScalingFactor = 0.0f;

    HJTypes::PercentageBipolar surgeInput = advancedController.SurgeInput().Value( HJTypes::PercentageBipolar::Error );
    HJTypes::PercentageBipolar swayInput = advancedController.SwayInput().Value( HJTypes::PercentageBipolar::Error );
    HJTypes::PercentageBipolar yawInput = advancedController.YawInput().Value( HJTypes::PercentageBipolar::Error );
    HJTypes::ControlAllocationMethod controlInputAllocationMethod = advancedController.ControlInputAllocationMethod().Value( HJTypes::ControlAllocationMethod::Invalid );

    // Loop over propulsion lines and fill the thrust scaling factors
    for ( const auto& iterator : propulsionLines )
    {
        uint32_t index = iterator.Index();
        PropulsionLineLocation location = iterator.Item().BoundLocation();

        // The VesselModel indexes propulsion lines from port-outermost to starboard-outermost
        // Can't assume that the SystemModel of the PropulsionLineMap does the same, so set the index
        // explicitly here.
        uint32_t allocatedThrustIndex = VesselModel::AllocatedThrustIndex( location, propulsionLines.Count() );

        if ( allocatedThrustIndex < VesselModel::MaxJetCount )
        {
            auto controller = iterator.Item().PropulsionOutputController();
            auto latched = controller->ControlResponseThrustScalingFactor().Latched();
            // unlatch values are mapped to NotFitted ... and then this and NotFitted values from
            // the PLine (which occurs during DirectSurface control) are mapped to 1.0
            jetThrustScalingFactors[ allocatedThrustIndex ] = Convert::ToFloat( latched.value_or( HJTypes::UnityScalar::NotFitted ), 1.0f );
            jetThrustScalingFactorsOK &= IsFinite( jetThrustScalingFactors[ allocatedThrustIndex ] );
        }
    }

    if ( ( IsInRange(surgeInput) ) && ( IsInRange(swayInput) ) &&  ( IsInRange(yawInput) ) )
    {
        // Required inputs are functional and in-range. Convert to floats.
        VesselThrustPercent thrust =
        {
            Convert::ToFloat( surgeInput ),
            Convert::ToFloat( swayInput ),
            Convert::ToFloat( yawInput )
        };
        _currentAllocationMethod = controlInputAllocationMethod;

        // If the VesselModel has not been initialised correctly (due to missing or invalid parameters in the node record) then
        // `allocationStatus` will NOT be ErrorOK.
        // PENDING BstJ:(WLF:) There is no need for special Boost Jet handling AFAICT - they should always be marked
        // as "Non-Utilized" for Vectored Control...
        ErrorNo allocationStatus = VesselModel::AllocateJetThrusts( _currentAllocationMethod, thrust, jetThrustScalingFactors, allocatedThrusts,
                                                                    utilizedJets, propulsionLines.Count(), thrustScalingFactor );
        thrustsAllocatedOK = ( allocationStatus == ErrorOK );
    }
    else
    {
        // One or more inputs is out of range/not functional, so we can't do thrust allocation
        // leave thrustsAllocatedOK false which will cause the messages not to be updated
        _currentAllocationMethod = ControlAllocationMethod::Invalid;
    }

    if ( thrustsAllocatedOK )
    {
        // Store the thrust-scaling factor to send out later
        _lastThrustScalingFactor = IsFinite( thrustScalingFactor ) ? Convert::FloatTo<UnityScalar>( thrustScalingFactor, true )
                                                                   : UnityScalar::NotFitted;

        // Loop over propulsion lines and fill the demand messages
        for ( const auto& iterator : propulsionLines )
        {
            uint32_t index = iterator.Index();
            PropulsionLineLocation location = iterator.Item().BoundLocation();
            pdemandMessages[index].Location = location;

            // The VesselModel indexes propulsion lines from port-outermost to starboard-outermost
            // Can't assume that the SystemModel of the PropulsionLineMap does the same, so set the index
            // explicitly here.
            uint32_t allocatedThrustIndex = VesselModel::AllocatedThrustIndex( location, propulsionLines.Count() );

            if ( allocatedThrustIndex < VesselModel::MaxJetCount )
            {
                // PENDING BstJ:(WLF:) There is no need for special Boost Jet handling AFAICT - they should always be marked
                // as "Non-Utilized" for Vectored Control...

                // Clamp to +/- 100 here to avoid sending Error for values like 100.00...08,
                // which are possible due to floating point precision errors.
                // http://hamctl/trac/ticket/6113
                // Be aware that this will hide problems if the underlying mathematics result in
                // really invalid (like 1000%) values. NaN will still result in Error.
                pdemandMessages[index].X = Convert::FloatTo<PercentageBipolar>( allocatedThrusts[allocatedThrustIndex].XThrust, true ),
                pdemandMessages[index].Y = Convert::FloatTo<PercentageBipolar>( allocatedThrusts[allocatedThrustIndex].YThrust, true ),
                // Not supported
                pdemandMessages[index].RemoteBackupControllerIsActive = false;

                // Calculate the effective 3-Axis "Idle" Throttle
                auto advancedControlsIdleJack = ( utilizedJets[index] && IsInRange( VesselControlMeasurements::AdvancedControlsIdleThrottleJack() ) ) ?
                                                                                                    VesselControlMeasurements::AdvancedControlsIdleThrottleJack() :
                                                                                                    PercentageShort::NominalMinimum;

                auto threeAxisMinimumThrottle = ThreeAxisControlSetProcessor::MinimumThrottle( ( utilizedJets[index] && iterator.Item().IsAvailable() ),
                                                                                               advancedControlsIdleJack );

                PercentageShort idleThrottle = Convert::CheckedFixed32To<PercentageShort>( threeAxisMinimumThrottle );
                // If the Idle Throttle is set higher than the Advanced Control Idle Throttle Limit, we stick to the limit.
                auto safestMinimumThrottle = IsInRange( DEPRECATEDVesselControlParameters::AdvancedControlIdleThrottleLimit() ) ?
                                                        Min( DEPRECATEDVesselControlParameters::AdvancedControlIdleThrottleLimit(), idleThrottle ) :
                                                        idleThrottle;

                pdemandMessages[index].MinimumThrottle = Convert::TypeTo<PercentageShortishisher>( safestMinimumThrottle );

                pdemandMessages[index].Gearbox = pgearboxesDemands[index];
            }
            else
            {
                thrustsAllocatedOK = false;
            }
        }
    }
    else
    {
        _lastThrustScalingFactor = UnityScalar::NotFitted;
    }

    return thrustsAllocatedOK;
}

void AVX3::AdvancedControlProcessor::UpdateVesselVectorCapabilityMessage( VesselVectorControlCapability& capabilityMessage )
{
    capabilityMessage.ThrustScalingFactor = _lastThrustScalingFactor;
}

bool AVX3::AdvancedControlProcessor::UpdateVectorFeedbackMessage( VesselVectorFeedback& vesselVectorFeedback,
                                                                  SystemModel::PropulsionLineVector& propulsionLines )
{
    // Check that the number of propulsion lines we have been passed is supported
    // by the VesselModel
    if ( ! VesselModel::JetCountIsSupported( propulsionLines.Count() ) )
    {
        _DEBUG_ASSERT_( false );
        return false;
    }

    JetThrustPercent jetThrusts[VesselModel::MaxJetCount];
    bool allThrustsValid = true;
    // Loop over propulsion lines and attempt to get the X & Y Feedback for each, and use it to populate the JetThrustPercent structs.
    for ( uint_fast8_t i = 0; i < propulsionLines.Count() && allThrustsValid; i++ )
    {
        PropulsionLine& propulsionLine = propulsionLines.Item( i );
        PropulsionLineLocation location = propulsionLine.BoundLocation();

        // The VesselModel indexes propulsion lines from port-outermost to starboard-outermost
        // Can't assume that the SystemModel of the PropulsionLineMap does the same, so set the index
        // explicitly here.
        uint32_t jetThrustIndex = VesselModel::AllocatedThrustIndex( location, propulsionLines.Count() );
        if ( jetThrustIndex < VesselModel::MaxJetCount )
        {
            {
                const auto controlXFeedback = propulsionLine.ControlXFeedback().Value( SignalBipolar::Error );
                if ( IsInRange( controlXFeedback ) )
                {
                    jetThrusts[jetThrustIndex].XThrust = Convert::ToFloat( controlXFeedback );

                }
                else
                {
                    allThrustsValid = false;
                }
            }
            {
                const auto controlYFeedback = propulsionLine.ControlYFeedback().Value( SignalBipolar::Error );
                if ( IsInRange( controlYFeedback ) )
                {
                    jetThrusts[jetThrustIndex].YThrust = Convert::ToFloat( controlYFeedback );
                }
                else
                {
                    allThrustsValid = false;
                }
            }
        }
    }

    ErrorNo status = ErrorInvalid;
    VesselThrustPercent vesselThrust;
    if ( allThrustsValid && IsValid( _currentAllocationMethod ) )
    {
        // All required jet thrusts are valid. Use the VesselModel to calculate the vessel thrust.
        // PENDING - Using the CurrentAllocationMethod here may cause odd results just after a mode change if the
        // most recent Feedback corresponds to the old mode.
        status = VesselModel::CalculateVesselThrust( _currentAllocationMethod, jetThrusts, propulsionLines.Count(), vesselThrust );
    }

    if ( status == ErrorOK )
    {
        vesselVectorFeedback.Surge = Convert::FloatTo<SignalBipolarLongish>( vesselThrust.Surge );
        vesselVectorFeedback.Sway = Convert::FloatTo<SignalBipolarLongish>( vesselThrust.Sway );
        vesselVectorFeedback.Yaw = Convert::FloatTo<SignalBipolarLongish>( vesselThrust.Yaw );
    }
    else
    {
        // Either the jet thrusts were not valid, or the call to the VesselModel returned an error.
        // Leave the message as it is
    }

    return ( status == ErrorOK );
}
