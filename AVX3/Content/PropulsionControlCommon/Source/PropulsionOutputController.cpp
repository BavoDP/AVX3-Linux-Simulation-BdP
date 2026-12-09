/// PropulsionOutputController
///

// Includes

#include "PropulsionOutputController.h"

#include "Context.h"
#include "EmergencyDisengageMonitor.h"
#include "FeedbackManager.h"
#include "GearboxManager.h"
#include "ShaftBrakeManager.h"
#include "HydraulicPowerManager.h"
#include "Indicator.h"
#include "InterlockOverrideMonitor.h"
#include "JetModelManager.h"
#include "JetSetupMaster.h"
#include "LeadershipManager.h"
#include "MembershipManager.h"
#include "MuxManager.h"
#include "OperatingConditionManager.h"
#include "PropulsionControlParameters.h"
#include "PropulsionControlMeasurements.h"
#include "PropulsionLineSourceTracker.h"
#include "Synchronisation.h"
#include "SystemModelManager.h"
#include "ThrottleManager.h"
#include "FFSController.h"
#include "DPInterface.h"
#include "Utilities.h"

#include "AVX3SystemModel/Layout/PropulsionLine/PropulsionOutputController.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "HamRTime/Math/Math.h"
#include "HamRTime/Utilities/ChangeDetection.h"
#include "HJHAL/HAL.h"
#include "HJTypes/Utilities.h"
#include "HJNetworkComms/NetworkService.h"
#include "SystemModelBase/PropulsionLineMap.h"


using AVX3::LeadershipManager;
using AVX3::PropulsionOutputController;
using AVX3::Synchronisation;

using namespace HamJet::Comms::Network;
using namespace HamJet::Comms;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Drivers;
using namespace HamJet::Models;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::Protocols;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::RTE::Math;
using namespace HamJet::RTE::Utilities;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::HJTypes::Utilities;
using namespace HamJet::Types;


namespace AVX3
{
    // Local data
    PropulsionLineModeSTM PropulsionOutputController::_propulsionLineModeSTM = PropulsionLineModeSTM();

    RateLimitedSender PropulsionOutputController::_propulsionOutputSender;
    RateLimitedSender PropulsionOutputController::_statusSender;
    RateLimitedSender PropulsionOutputController::_propulsionControlResponseSender;
    // NOTE that this sender is shared between ElectricMachineOutput and ExternalHybridOutput sending as we either have one OR the other - never both...
    RateLimitedSender PropulsionOutputController::_electricMachineOutputSender;
    GearboxState PropulsionOutputController::_lastShaftEngagementDemand = GearboxState::Unknown;
    // == System Model Entities ==
    SystemModels::AVX3::RemoteDemandController* PropulsionOutputController::_premoteDemandController;
    SystemModels::AVX3::BackupDemandController* PropulsionOutputController::_pbackupDemandController;
    SystemModels::AVX3::LocalDemandController* PropulsionOutputController::_plocalDemandController;
    SystemModels::AVX3::DirectPropulsionController* PropulsionOutputController::_pdp1Controller;
    SystemModels::AVX3::DirectPropulsionController* PropulsionOutputController::_pdp2Controller;
    SystemModels::AVX3::DirectPropulsionController* PropulsionOutputController::_pdp3Controller;

    // == Outputs ==
    IncDecBuffer PropulsionOutputController::_steeringOpenLoopIncDecOutput;
    IncDecBuffer PropulsionOutputController::_reverseOpenLoopIncDecOutput;

    // == Parameters & Measurements Cache ==
    PercentageUnipolar PropulsionOutputController::_reverseCutPosition = PercentageUnipolar::Error;
    bool PropulsionOutputController::_reverseClearingIsEnabled;
    PropulsionOutputController::JetAxisOutputLookup PropulsionOutputController::_steeringTable;
    PropulsionOutputController::JetAxisOutputLookup PropulsionOutputController::_reverseTable;
    PropulsionOutputController::JetAxisOutputLookup PropulsionOutputController::_reverseCutTable;

    // == Control Surface Ramping ==
    PropulsionOutputController::JetAxisRamp PropulsionOutputController::_reverseRamp;
    PropulsionOutputController::JetAxisRamp PropulsionOutputController::_steeringRamp;
    PropulsionOutputController::ThrottleRamp PropulsionOutputController::_throttleRamp;
    PropulsionOutputController::ThrottleRamp PropulsionOutputController::_forceToIdleThrottleRamp;


    HamJet::RTE::Timing::ExpiryTimer PropulsionOutputController::_forceNeutralDelayTimer;
    HamJet::RTE::Timing::ExpiryTimer PropulsionOutputController::_lostJetControlTimer;

    // Initialises to "Don't have control"
    bool PropulsionOutputController::_haveJetControl;

    ChangeDetector<bool> PropulsionOutputController::_remoteBackupControlIsActive( false );

    bool PropulsionOutputController::_powertrainControllerGearboxInterlockForcedNeutral = false;
    constexpr auto _SteeringChangeTolerance = Convert::ConstantTo<HJTypes::PercentageBipolarShortish>( 1 );
    constexpr auto _ReverseChangeTolerance = Convert::ConstantTo<HJTypes::PercentageBipolarShortish>( 1 );

    PropulsionOutputController::ShortishChangeDetector PropulsionOutputController::_steeringChangeDetector( HJTypes::PercentageBipolarShortish::Minimum, _SteeringChangeTolerance, IsInRange );
    PropulsionOutputController::ShortishChangeDetector PropulsionOutputController::_reverseChangeDetector( HJTypes::PercentageBipolarShortish::Minimum, _ReverseChangeTolerance, IsInRange );
    PropulsionOutputController::RPMChangeDetector PropulsionOutputController::_rpmChangeDetector( HJTypes::RPM::Minimum, HJTypes::RPM::FromConstant( 1 ) );

    ChangeDetector<Discrete> PropulsionOutputController::_gearboxAutoEngagement( Discrete::NotFitted );


    // Local Functions

    /// Apply the Unknown Grace Period if applicable.
    /// If the value is valid, it will set the values of lastValidOutput, lastValidTime and lastOutputWasValid, and leave the output alone.
    /// If the value is invalid but not Unknown, it will set the value of lastOutputWasValid, and leave the rest alone.
    /// If the value is Unknown, it will set it to the last valid Output if the last Output was valid and the grace period hasn't expired,
    /// otherwise it will leave it alone.
    ///
    void ApplyGracePeriod( uint32_t currentTime, uint32_t gracePeriod, PercentageUnipolar& output,
                           PercentageUnipolar& lastValidOutput, uint32_t& lastValidTime, bool& lastOutputWasValid )
    {
        if ( IsValid( output ) )
        {
            lastValidOutput = output;
            lastValidTime = currentTime;
            lastOutputWasValid = true;
        }
        else if ( output == PercentageUnipolar::Unknown )
        {
            if ( ( lastOutputWasValid ) &&
                 ( ( currentTime - lastValidTime ) <= gracePeriod ) )
            {
                output = lastValidOutput;
            }
            else
            {
                // Let it stay Unknown
            }
        }
        else
        {
            // Let it stay Invalid, and make sure we don't set it to the last Valid Output if
            // it goes Unknown in future
            lastOutputWasValid = false;
        }
    }

    /// Apply the Unknown Grace Period if applicable, for cases where there are two outputs of which only one is expected to be valid at a time.
    ///   - If either value is valid, it will set the values of lastValidOutput{A/A}, lastValidTime{A/B} and lastOutput{A/B}WasValid, and leave the output alone.
    ///   - If either value is invalid but not Unknown (or NotFitted for B), it will set the value of lastOutput{A/B}WasValid, and leave the rest alone.
    ///   - If both values are Unknown (or A is Unknown and B is NotFitted), it will set either outputA or outputB
    ///     to the last valid Output if the last Output was valid and the grace period hasn't expired,
    ///     otherwise it will leave it alone. If both A and B's last output were valid and unexpired, it will pick A.
    ///
    void ApplyGracePeriod( uint32_t currentTime, uint32_t gracePeriod, PercentageUnipolar& outputA, RPM& outputB,
                           PercentageUnipolar& lastValidOutputA, RPM& lastValidOutputB,
                           uint32_t& lastValidTimeA, uint32_t& lastValidTimeB,
                           bool& lastOutputAWasValid, bool& lastOutputBWasValid )
    {
        if ( IsValid( outputA ) )
        {
            lastValidOutputA = outputA;
            lastValidTimeA = currentTime;
            lastOutputAWasValid = true;
        }
        else if ( outputA != PercentageUnipolar::Unknown )
        {
            // Make sure we don't set it to the last Valid Output if it goes Unknown in future
            lastOutputAWasValid = false;
        }

        if ( IsValid( outputB ) )
        {
            lastValidOutputB = outputB;
            lastValidTimeB = currentTime;
            lastOutputBWasValid = true;
        }
        else if ( outputB != RPM::Unknown && outputB != RPM::NotFitted )
        {
            // Make sure we don't set it to the last Valid Output if it goes Unknown in future
            lastOutputBWasValid = false;
        }

        if ( outputA == PercentageUnipolar::Unknown && ( outputB == RPM::Unknown || outputB == RPM::NotFitted ) )
        {
            // Both Unknown
            if ( ( lastOutputAWasValid ) &&
                 ( ( currentTime - lastValidTimeA ) <= gracePeriod ) )
            {
                outputA = lastValidOutputA;
            }
            else if ( ( lastOutputBWasValid ) &&
                 ( ( currentTime - lastValidTimeB ) <= gracePeriod ) )
            {
                outputB = lastValidOutputB;
            }
            else
            {
                // Let both stay Unknown
            }
        }
    }

    // Class Implementation

    void PropulsionOutputController::Init()
    {
        // Amount the PV has to change to count as 'moved' = 1% of the Span
        static constexpr auto MovedThreshold = PercentageBipolar::Span * 1uL / 100uL;

        // These never change...
        _reverseRamp.SetPVFollowUpChangeThreshold( MovedThreshold );
        _steeringRamp.SetPVFollowUpChangeThreshold( MovedThreshold );
        // Throttle Ramp doesn't need to "Hold"
    }

    bool PropulsionOutputController::IsSynchronised()
    {
        bool isSynchronised = true;
        SystemModelManager& modelManager = SystemModelManager::Instance();
        PropulsionLineLocation location = Context::PropulsionLineLocation();

        if ( modelManager.SystemModel().PropulsionLines().Count() != 0 )
        {
            auto* ppropulsionLine = modelManager.SystemModel().FindPropulsionLine( location );
            if ( ppropulsionLine == nullptr )
            {
                // Bad System Model
                _DEBUG_ASSERT_( false );
            }
            else
            {
                // Shaft Engagement, Gearbox and Auxiliary Clutch
                isSynchronised &= Synchronisation::SourceLatchedAndDeputyValuesAreEqual( ppropulsionLine->PropulsionOutputController()->PhysicalGearboxOutput() );
                isSynchronised &= Synchronisation::SourceLatchedAndDeputyValuesAreEqual( ppropulsionLine->PropulsionOutputController()->ShaftEngagementOutput() );
                isSynchronised &= Synchronisation::SourceLatchedAndDeputyValuesAreEqual( ppropulsionLine->PropulsionOutputController()->AuxiliaryClutchOutput() );
                isSynchronised &= Synchronisation::SourceLatchedAndDeputyValuesAreEqual( ppropulsionLine->ControlForcedNeutral() );
                // Mode
                isSynchronised &= Synchronisation::SourceLatchedAndDeputyValuesAreEqual( ppropulsionLine->Mode() );
                // Propulsion-Line Power Mode: This Source is only populated for Parallel or External Hybrids so we need to check, on penalty of asserting!
                if ( Utilities::PropulsionPowerModeControlIsFitted( PropulsionControlParameters::PropulsionType() ) )
                {
                    isSynchronised &= Synchronisation::SourceLatchedAndDeputyValuesAreEqual( ppropulsionLine->PowerMode() );
                }
            }
        }
        else
        {
            // We can't compare for Synchronisation
            // PENDING: What to do?
        }
        return isSynchronised;
    }

    AVX3Types::PropulsionLineMode PropulsionOutputController::Mode()
    {
        return PropulsionLineModeSTM::Mode();
    }

    DirectPropulsionControlPriority PropulsionOutputController::DPPriority()
    {
        switch ( _propulsionLineModeSTM.GetState() )
        {
        case PropulsionLineModeSTM::State::Direct1:
            return DirectPropulsionControlPriority::One;
        case PropulsionLineModeSTM::State::Direct2:
            return DirectPropulsionControlPriority::Two;
        case PropulsionLineModeSTM::State::Direct3:
            return DirectPropulsionControlPriority::Three;
        default:
            break;
        }
        return DirectPropulsionControlPriority::None;
    }

    bool PropulsionOutputController::BackupIsPrecludedByLocal()
    {
        return ( ( Mode() == AVX3Types::PropulsionLineMode::Local ) &&
                 ( _pbackupDemandController != nullptr ) &&
                 ( _pbackupDemandController->RequestingBackup().Equals( true ) ) );
    }


    bool PropulsionOutputController::ForcedNeutral()
    {
        return _forceNeutral;
    }

    bool PropulsionOutputController::GearboxIsInNeutral()
    {
        // To be "In Neutral" we must have BOTH Feedback (from the GearboxManager) AND Demand (Output from the
        // Powertrain Output Controller) as Neutral.
        // NOTE that 'Neutral' also includes 'Auto-Neutral'.
        return GearIsNeutral( GearboxManager::Gear() ) &&
               GearIsNeutral( PowertrainOutput::Controller().PhysicalGearboxOutput() );
    }

    bool PropulsionOutputController::EngineThrottleIsIdle()
    {
        PercentageUnipolar minThrottle = PercentageUnipolar::Minimum;
        if ( _premoteDemandController != nullptr )
        {
            minThrottle = _premoteDemandController->RemoteMinimumThrottle().Value( minThrottle );
        }

        // Use the Throttle Output rather than the Feedback.
        // If we're in a failure mode where the throttle appears to be out of our control and stuck high,
        // we will still allow the operator to exit throttle shutdown and control whatever they can.
        // It may be that we're getting bad readings for Feedback, or the operator may still be able to control
        // the vessel even with the throttle stuck high by using the reverse ducts.
        // Have checked with Systems and this is fine.
        auto engineThrottleOutputLinear = JetMechanics::ToLinearThrottle( ThrottleManager::ThrottleOutput() );
        return ThrottleIsIdle( engineThrottleOutputLinear, minThrottle );
    }

    PercentageUnipolar PropulsionOutputController::ReverseCutPosition()
    {
        // Calculate the reverse cut stroke (as an absolute position).
        // This is calculated once when required, and then stored to speed up future calls.
        // Note that this used to be calculated in the JetModelManager but we can't just look it up from the table like we used to.
        if ( !IsInRange( _reverseCutPosition ) &&
            // We need to re-calculate - see if we've got everything we need...
            // NOTE that Min/Max Bucket Cylinder Extension have Soft End-stops applied - whereas Cut Extension is absolute.
            // SO we need to account for this reduced span...
             IsInRange( PropulsionControlParameters::CutBucketCylinderExtension() ) &&
             IsInRange( PropulsionControlParameters::MinimumBucketCylinderExtension() ) &&
             IsInRange( PropulsionControlParameters::MaximumBucketCylinderExtension() ) &&
             IsInRange( PropulsionControlParameters::FullAheadStroke() ) &&
             IsInRange( PropulsionControlParameters::FullReverseStroke() ) &&
             ( PropulsionControlParameters::CutBucketCylinderExtension() <= PropulsionControlParameters::MaximumBucketCylinderExtension() ) &&
             ( PropulsionControlParameters::CutBucketCylinderExtension() >= PropulsionControlParameters::MinimumBucketCylinderExtension() ) )
        {
            const float cut = Convert::ToFloat( PropulsionControlParameters::CutBucketCylinderExtension() );
            const float total = Convert::ToFloat( PropulsionControlParameters::MaximumBucketCylinderExtension() ) -
                                Convert::ToFloat( PropulsionControlParameters::MinimumBucketCylinderExtension() );
            const float span = Convert::ToFloat( Max( PropulsionControlParameters::FullReverseStroke(), PropulsionControlParameters::FullAheadStroke() ) -
                                                 Min( PropulsionControlParameters::FullReverseStroke(), PropulsionControlParameters::FullAheadStroke() ) );
            auto value = Convert::FloatTo<PercentageUnipolar>( span * cut / total );
            if ( IsInRange( value ) )
            {
                // Translate into position (where "Ahead Physical End Stop" = PercentageUnipolar::NominalMaximum)
                _reverseCutPosition = PercentageUnipolar( PercentageUnipolar::NominalMaximum - value );
            }
        }
        return _reverseCutPosition;
    }

    bool PropulsionOutputController::ReverseClearingIsEnabled()
    {
        return _reverseClearingIsEnabled;
    }

    GearboxState PropulsionOutputController::ShaftEngagementOutput()
    {
        return _shaftEngagementOutput;
    }

    GearboxState PropulsionOutputController::ShaftEngagementDemand()
    {
        return _lastShaftEngagementDemand;
    }

    void PropulsionOutputController::HandleNewParametersLoaded()
    {
        // Setting the max ramp time will cancel a current ramp...but we shouldn't be ramping now anyway.
        _reverseRamp.SetMaxRampTime( PropulsionControlParameters::ReverseRampTime() );
        _steeringRamp.SetMaxRampTime( PropulsionControlParameters::SteeringRampTime() );
        _throttleRamp.SetMaxRampTime( PropulsionControlParameters::ThrottleRampTime() );
        _forceToIdleThrottleRamp.SetMaxRampTime( PropulsionControlParameters::ThrottleRampTime() );
        // Trigger a re-calculation at the next call to `ReverseCutPosition()` (which we might do immediately)
        _reverseCutPosition = PercentageUnipolar::Error;
        // Either (or both) Parameters set to an In Range value will enable the feature, as long as the ReverseCutPosition is known.
        // The implementation therefore cannot rely on the Limit/Timeout Parameters being in range even if the feature is enabled.
        _reverseClearingIsEnabled = IsInRange( ReverseCutPosition() ) &&
                                    ( IsInRange( PropulsionControlParameters::ReverseDuctClearThrottleLimit() ) ||
                                      IsInRange( PropulsionControlParameters::ReverseDuctClearTimeout() ) );
        UpdateLookups();
        // Initialise to "Don't have control"
        _haveJetControl = false;
    }

    void PropulsionOutputController::HandleMeasurementsUpdated()
    {
        UpdateLookups();
    }

    void PropulsionOutputController::UpdateLookups()
    {
        {
            const JetAxisOutputLookup::Point table[]
            {
                {
                    PercentageBipolar::FromConstant( -100.0 ),
                    PropulsionControlParameters::FullPortSteeringStroke()
                },
                {
                    PercentageBipolar::FromConstant( 0.0 ),
                    PropulsionControlMeasurements::SteeringMidPosition()
                },
                {
                    PercentageBipolar::FromConstant( 100.0 ),
                    PropulsionControlParameters::FullStarboardSteeringStroke()
                }
            };
            _steeringTable = JetAxisOutputLookup{ table };
        }
        {
            const JetAxisOutputLookup::Point table[]
            {
                {
                    PercentageBipolar::FromConstant( -100.0 ),
                    PropulsionControlParameters::FullReverseStroke()
                },
                {
                    PercentageBipolar::FromConstant( 0.0 ),
                    PropulsionControlMeasurements::ReverseMidPosition()
                },
                {
                    PercentageBipolar::FromConstant( 100.0 ),
                    PropulsionControlParameters::FullAheadStroke()
                }
            };
            _reverseTable = JetAxisOutputLookup{ table };
        }
        {
            const JetAxisOutputLookup::Point table[]
            {
                {
                    PercentageBipolar::FromConstant( -100.0 ),
                    PropulsionControlParameters::FullReverseStroke()
                },
                {
                    PercentageBipolar::FromConstant( 0.0 ),
                    PropulsionControlMeasurements::ReverseMidPosition()
                },
                {
                    PercentageBipolar::FromConstant( 100.0 ),
                    ReverseCutPosition()
                }
            };
            _reverseCutTable = JetAxisOutputLookup{ table };
        }
    }

    void PropulsionOutputController::HandleSystemModelUpdated()
    {
        // We assume that the ModelManager will only call this handler when Stopped or in FunctionalInitialisation.
        _DEBUG_ASSERT_( (OperatingConditionManager::OperatingConditionState() == OperatingConditionSTM::State::Stopped) ||
                        (OperatingConditionManager::OperatingConditionState() == OperatingConditionSTM::State::FunctionalInitialisation) ||
                        (OperatingConditionManager::OperatingConditionState() == OperatingConditionSTM::State::NonFunctionalWithCriticalFaults) );

        // Reset all stored system model pointers, these are now invalid
        _premoteDemandController = nullptr;
        _pbackupDemandController = nullptr;
        _plocalDemandController = nullptr;
        _pdp1Controller = nullptr;
        _pdp2Controller = nullptr;
        _pdp3Controller = nullptr;
    }

    void PropulsionOutputController::HandleOperatingConditionSTMStateChanged( const OperatingConditionSTM* psignallingSTM,
                                                                              OperatingConditionSTM::State previous,
                                                                              OperatingConditionSTM::State current )
    {
        if ( psignallingSTM->SubstateOfOperational( current ) && !psignallingSTM->SubstateOfOperational( previous ) )
        {
            // Became Operational
            _propulsionLineModeSTM.Start();
        }
        else if ( psignallingSTM->SubstateOfOperational( previous ) && !psignallingSTM->SubstateOfOperational( current ) &&
                  // Ignore going to 'Stopped' - this is already handled by `HandleStoppedActive()`
                  // NOTE that this CANNOT HAPPEN unless we are in Remote or ThrottleShutdown (PCUs and CCUs are not overrideable
                  // in Local, Backup (or the CCU equivalent), or Direct)
                  ( current != OperatingConditionSTM::State::Stopped ) )
        {
            // Dropped out of Operational. Signal to the STM to put the Propulsion-Line into ThrottleShutdown...
            // There are 4 ways out of 'Operational':
            //  - Stopped - P-Line Leader will not allow this unless it is in Remote or Throttle Shutdown (i.e. it is blocked
            //              for Local, Backup, and Direct) - and this is already handled by `HandleStoppedActive()`;
            //  - CriticalFault - which actually triggers a full-on Reset;
            //  - AllMembersLostTrust - which can't happen here as PCU Propulsion-Line Leaders don't need any trusting members
            //                          to have a mandate (see Leadership::UpdateAndCheckMandate()`);
            //  - LostComms - Node has no usable comms channels
            //
            // So this last one is really the only one that should be putting the Propulsion-Line into Throttle Shutdown even
            // if it is in Local, Backup, or Direct??? In which case, should we be triggering off that so it's obvious what's happening???
            // Let's at least use a specific Call Event so it doesn't get confused with actually "Stopping" the Node...
            _propulsionLineModeSTM.LostOperationality();
        }
        else
        {
            // No relevant change to Operating Condition
        }
    }

    void PropulsionOutputController::MonitorExpiries()
    {
        // Run this no matter what the Operating Condition.
        // The PropulsionLineModeSTM will be in ThrottleShutdown anyway if we're not Operational,
        // so the BackupExpired / RemoteExpired / Local Expired triggers won't do anything, but we still want to
        // stop the EmergencyDisengageNeutralTimer and force gearbox to Neutral if appropriate.

        // Use the Throttle Demand as the canary in the mine as this is what we are most worried about
        // If the throttle inputs expire in the VCU it will send an Invalid demand, so
        // check for AgeSinceValid rather than just Age to catch this failure mode here as well
        // In ControlMethod==ThrustVector, we use X Demand as our canary

        // PENDING - The comment in the header says
        // "SID-3-23260: Shut the throttle down if the throttle driver circuit does not receive a valid throttle demand for greater than 1 second
        // on both sides."
        // But the way this is implemented, the _ThrottleDemandExpiryPeriod will be applied from the time the sources expire,
        // so in the case of the VCU stopping sending, it will take *1.45 seconds* before we expire here.
        const uint32_t currentTime = HamJet::RTE::Timing::SystemTick::GetTickCount();

        // Local:
        {
            if ( _plocalDemandController != nullptr )
            {
                static uint32_t lastValidUpdateLocalThrottleDemand = 0;

                if ( _plocalDemandController->LocalThrottleIncDecDemand().Latched().has_value() )
                {
                    lastValidUpdateLocalThrottleDemand = currentTime;
                }
                if ( ( currentTime - lastValidUpdateLocalThrottleDemand ) > _ThrottleDemandExpiryPeriod )
                {
                    Trace::WriteLineIf( _Trace && _propulsionLineModeSTM.Mode() == AVX3Types::PropulsionLineMode::Local,
                                        "%s: Local Expired!", __FUNCTION__ );
                    _propulsionLineModeSTM.LocalExpired();
                }
            }
            else
            {
                // We've never seen any local demands
                // We therefore cannot be in local, so Expiring Local doesn't need to be done
            }
        }

        // Backup:
        {
            if ( _pbackupDemandController != nullptr )
            {
                static uint32_t lastValidUpdateBackupThrottleDemand = 0;

                if ( _pbackupDemandController->BackupThrottleIncDecDemand().Latched().has_value() )
                {
                    lastValidUpdateBackupThrottleDemand = currentTime;
                }
                if ( ( currentTime - lastValidUpdateBackupThrottleDemand ) > _ThrottleDemandExpiryPeriod )
                {
                    Trace::WriteLineIf( _Trace && _propulsionLineModeSTM.Mode() == AVX3Types::PropulsionLineMode::Backup,
                                        "%s: Backup Expired!", __FUNCTION__ );
                    _propulsionLineModeSTM.BackupExpired();
                }
            }
            else
            {
                // We've never seen any backup demands
                // We therefore cannot be in backup, so Expiring Backup doesn't need to be done
            }
        }

        // Remote:
        {
            PropulsionLineLocation location = Context::PropulsionLineLocation();
            if ( ( _premoteDemandController != nullptr ) && ( IsValid( location ) ) )
            {
                static uint32_t lastValidUpdateRemoteDemand = 0;

                if ( const auto method = _premoteDemandController->Parent()->ControlMethod().Latched();
                     method.has_value() )
                {
                    if ( method.value() == ControlMethod::ThrustVector )
                    {
                        if ( _premoteDemandController->RemoteXDemand( location ).Latched().has_value() )
                        {
                            lastValidUpdateRemoteDemand = currentTime;
                        }
                    }
                    else
                    {
                        if ( _premoteDemandController->RemoteThrottleDemand( location ).Latched().has_value() )
                        {
                            lastValidUpdateRemoteDemand = currentTime;
                        }
                    }
                }
                if ( ( currentTime - lastValidUpdateRemoteDemand ) > _ThrottleDemandExpiryPeriod )
                {
                    Trace::WriteLineIf( _Trace && _propulsionLineModeSTM.Mode() == AVX3Types::PropulsionLineMode::Remote,
                                        "%s: Remote Expired!", __FUNCTION__ );
                    _propulsionLineModeSTM.RemoteExpired();
                }
            }
            else
            {
                // We've never seen any remote demands (or haven't been bound yet)
                // We therefore cannot be in remote, so Expiring Remote doesn't need to be done
            }
        }
        // Direct:
        {
            // NOTE: 'Direct Propulsion Control' Demand Expiry is not tracked here.
            // It is done purely in the 'Source Updated' Handler (`HandleDirectPropulsionDemandUpdated()`) - because of reasons...
            // It is not really similar enough to Backup, or Local, or even Remote. It is *like* them in many respects, but
            // when it comes to monitoring Demands we want to bang out of the 'Direct' Mode as soon as they go bung (expired or
            // invalid) so that we never end up sending bung values down to the Jet or the Throttle Manager.
            // There is no grace period here (beyond what we normally get for Sources); and also ALL of the Sources we need travel
            // in one message and trigger one 'Source Updated' Handler - so we can easily do it there.
                }

        // Force Neutral - Shift to N:
        if ( _forceNeutralDelayTimer.IsExpired() )
        {
            // Time to action force neutral
            _shaftEngagementOutput = GearboxState::Neutral;

            _forceNeutral = true;
            _forceNeutralDelayTimer.Stop();
        }

        static bool shaftBrakeWasForcingNeutral = false;
        if( ShaftBrakeManager::IsForcingNeutral() && ! shaftBrakeWasForcingNeutral )
        {
            // If the Shaft Brake is manually engaged we need to shift to Neutral
            // and force the throttle to idle
            _shaftEngagementOutput = GearboxState::Neutral;
            // PENDING: Forcing to idle will happen by means of the MaximumSafeThrottle
            _forceNeutral = true;
        }
        shaftBrakeWasForcingNeutral = ShaftBrakeManager::IsForcingNeutral();

        static bool shaftBrakeWasRequestingThrottleShutdown = false;
        bool shaftBrakeIsRequestingThrottleShutdown = ShaftBrakeManager::IsRequestingThrottleShutdown();
        if( shaftBrakeIsRequestingThrottleShutdown && ! shaftBrakeWasRequestingThrottleShutdown &&
            ( _propulsionLineModeSTM.Mode() != AVX3Types::PropulsionLineMode::ThrottleShutdown ) )
        {
            // NOTE: When in Throttle Shutdown due to Shaft Brake request, there is no ramping of Throttle.
            // This is managed by the `PropulsionLineModeSTM`.
            _propulsionLineModeSTM.ShaftBrakeRequestingThrottleShutdown();
        }
        shaftBrakeWasRequestingThrottleShutdown = shaftBrakeIsRequestingThrottleShutdown;

        // Gearbox Interlock:
        {
        static bool gearboxInterlockWasSet = false;
        bool gearboxInterlockIsSetNow = PowertrainOutput::Controller().GearboxEngageInterlock();
        // Need to explicitly check ( Drive || Backflush ) and not just (!Neutral) here because if we're the
        // Standby Propulsion Controller the output may transiently be Unknown while we synchronise,
        // and if we just checked (!Neutral) this would cause us to latch a forceIdle here if we're in Electric and the
        // external system has set the interlock.
        // See http://hamctl/trac/ticket/8541
        if ( gearboxInterlockIsSetNow && !gearboxInterlockWasSet &&
             ( ( PowertrainOutput::Controller().PhysicalGearboxOutput() == GearboxState::Backflush ) ||
               ( PowertrainOutput::Controller().PhysicalGearboxOutput() == GearboxState::Drive ) ) )
        {
            // The Powertrain Output's Controller is requesting immediate gearbox disengagement, shift to Neutral
            // and force the throttle to idle
            _shaftEngagementOutput = GearboxState::Neutral;
            _forceNeutral = true;
            _powertrainControllerGearboxInterlockForcedNeutral = true;
            _propulsionLineModeSTM.GearDisengagedAtSpeed();
        }
        else if ( !gearboxInterlockIsSetNow )
        {
            // Reset the flag when the interlock clears
            _powertrainControllerGearboxInterlockForcedNeutral = false;
        }
        gearboxInterlockWasSet = gearboxInterlockIsSetNow;
        }

        // Loss of Jet Control:
        {
            // Loss of Jet Control leading to throttle shutdown in this context is related to the definition of the DNV
            // rules for "Load Reduction", but not a complete implementation:
            // https://rules.dnvgl.com/docs/pdf/DNVGL/RU-SHIP/2019-07/DNVGL-RU-SHIP-Pt4Ch5.pdf
            // Page 28 - LR = Load reduction
            // 1.0 Steering: Loss of steering and reversing signal
            // 2.0 Hydraulic Oil: Low Pressure
            //     Implied by Controller Faults (Stuck).
            //     This can be handled by an Alarm/Warning as a "Request for slow down" (DNV terminology)
            // 3.0 Lubricating Oil: Low Pressure (if forced lubrication)
            //     Not implemented as we do not distinguish between High and Low Pressure.
            //     This can be handled by an Alarm/Warning as a "Request for slow down" (DNV terminology)
            // 4.0 Operational Limitations: The ratio of impeller RPM vs vessel speed
            //     We do not have this information available so do not implement 4.0.
            //     And it's only required for jets with >1m inlet diameter.
            auto muxOwnerHasControlOfJet = [] () -> bool
            {
                // NOTE: AX: It would be nice if we could check for subsequent errors instead of faults.
                //           Errors are not node specific. However, some errors will be raised even the non-Mux owning
                //           node is faulty.

                // PENDING: DP: Should we include the state of the other Node? And fail faster if there is no Node to switch to???
                // We could do this with an InstantlyHealingLeakyBucket instead of a Timer (and increment it twice if there IS only ONE Node)
                //  - State of other Node:
                //      ( otherNode.FirstPresentNetworkInfo() == nullptr ) || !otherNode.IsOperational() || otherNode.FaultIsPresent()

                auto& systemModel = SystemModelManager::Instance().SystemModel();
                if ( const auto* pthisPropulsionLine = systemModel.FindPropulsionLine( Context::PropulsionLineLocation() );
                     pthisPropulsionLine != nullptr )
                {
                    // NOTE that we can still control the Jet without Measurements! It may be a bit clunky, but it does work...
                    // So we don't check for 'Measurement' Faults.
                    constexpr HamJet::RTE::Collections::Flags JCUFaults( { AVX3Types::JCUControlFaultFlagID::SteeringPositionController,
                                                                           AVX3Types::JCUControlFaultFlagID::ReversePositionController,
                                                                           AVX3Types::JCUControlFaultFlagID::CurrentController } );
                    constexpr HamJet::RTE::Collections::Flags CCUFaults( { AVX3Types::CCUControlFaultFlagID::SteeringPositionController,
                                                                           AVX3Types::CCUControlFaultFlagID::ReversePositionController,
                                                                           AVX3Types::CCUControlFaultFlagID::CurrentController } );

                    // NOTE that we ALWAYS have a JetSteering as it also provides Bearing + RPM Sources - and we ALWAYS have a Bearing and RPM.
                    // But the Reverse + Hydraulic Sources are optional and are not created for pure boost jets.

                    // Check for Steering-related faults at the Mux owning Steering Control Provider node
                    // Reverse faults will simply not be present if the Node doesn't handle Reverse
                    if ( const auto* pjetSteering = pthisPropulsionLine->JetSteering();
                         pjetSteering != nullptr )
                    {
                        // This will only return `nullptr` if we have NEVER been told if either Node has the Mux.
                        // That's pretty much impossible at this point...
                        const auto* pmuxOwningNode = SystemModel::MuxOwningNode( *pjetSteering );
                        // We don't even check for "presence" here - that's unreliable under Network Storm conditions - and the
                        // truth is that we just don't care. We know that *SOMEONE* must have the Mux, and if it hasn't told us
                        // about any Faults - then we'll believe it until we get told otherwise...
                        if ( ( pmuxOwningNode == nullptr ) ||
                             pmuxOwningNode->FaultIsPresent( JCUFaults ) || pmuxOwningNode->FaultIsPresent( CCUFaults ) )
                        {
                            // Either we legitimately don't know who has the Mux (unlikely) *OR*
                            // that Node has a Fault that prevents Jet Control
                            return false;
                        }
                    }
                    // Else... well... theoretically we ALWAYS have a JetSteering - but interpret that as "No Fault" in case that changes in the future.
                    // The way the code is structured we should never end up with `pjetSteering == nullptr` as we would have banged out
                    // early with 'pthisPropulsionLine' being `nullptr`.

                    // Check for Reverse-related faults at the Mux owning Reverse Control Provider node
                    // Steering faults will simply not be present if the Node doesn't handle Steering
                    if ( const auto* pjetReverse = pthisPropulsionLine->JetReverse();
                         pjetReverse != nullptr )
                    {
                        // This will only return `nullptr` if we have NEVER been told if either Node has the Mux.
                        // That's pretty much impossible at this point...
                        const auto* pmuxOwningNode = SystemModel::MuxOwningNode( *pjetReverse );
                        // We don't even check for "presence" here - that's unreliable under Network Storm conditions - and the
                        // truth is that we just don't care. We know that *SOMEONE* must have the Mux, and if it hasn't told us
                        // about any Faults - then we'll believe it until we get told otherwise...
                        if ( ( pmuxOwningNode == nullptr ) ||
                             pmuxOwningNode->FaultIsPresent( JCUFaults ) || pmuxOwningNode->FaultIsPresent( CCUFaults ) )
                        {
                            // Either we legitimately don't know who has the Mux (unlikely) *OR*
                            // that Node has a Fault that prevents Jet Control
                            return false;
                        }
                    }
                    // Else - we have no JetReverse - and that is just fine!

                    // All A-OK - we have control
                    return true;
                }
                // No P-Line = No Control!
                return false;
            };

            // 1.0: It's likely in most cases that the JCU/CCU will raise a fault alongside the Sources going Dysfunctional.
            // However this also covers off the case where the JCU/CCU goes missing.
            if ( PropulsionLineSourceTracker::IsJetReverseFeedbackDysfunctional() ||
                 PropulsionLineSourceTracker::IsJetSteeringFeedbackDysfunctional() ||
                 !muxOwnerHasControlOfJet() )
            {
                if ( _haveJetControl )
                {
                    if ( _lostJetControlTimer.IsExpired() )
                    {
                        // Current behaviour is that we only call this ONCE on the transition from No-Fault => Fault. I.e. a "one-shot".
                        // If we're configured to Idle the Throttle on loss of Jet Control:
                        //  - If we're in Remote it will send us to ThrottleShutdown (and we'll go back to Remote when Levers are at 'Idle').
                        //  - If we're in Backup or Local it will trigger a 'Force To Idle' but will then leave the Throttle
                        //    under Backup/Local button control (so the operator can raise it again if they so desire).
                        Trace::WriteLine( "%s: Lost Jet Control!", __FUNCTION__ );
                        _propulsionLineModeSTM.LostJetControl();
                        _haveJetControl = false;
                }
                    else
                    {
                        _lostJetControlTimer.StartIfNotAlreadyRunning( _LostJetControlGracePeriod );
            }
                }
            }
            else
            {
                _lostJetControlTimer.Stop();
                Trace::WriteLineIf( _Trace && !_haveJetControl, "%s: Regained Jet Control", __FUNCTION__ );
                _haveJetControl = true;
            }
        }

        if ( ThrottleManager::ThrottleControlFaultIsPresent() )
        {
            _propulsionLineModeSTM.LostThrottleControl();
        }
        if ( GearboxManager::DriveOutputHasFault() || GearboxManager::NeutralOutputHasFault() ||
             ( GearboxManager::BackflushOutputHasFault() && ( _shaftEngagementOutput == GearboxState::Backflush ) ) ||
             GearboxManager::GearboxFeedbackHasFault() )
        {
            _propulsionLineModeSTM.LostGearboxControl();
        }

        if ( PowertrainOutput::Controller().IsRequestingThrottleShutdown() )
        {
            // Note: This block only applies to hybrid or electric modes, as currently only the
            // ParallelHybrid, ExternalHybrid and ElectricOnly OutputControllers implement
            // IsRequestingThrottleShutdown. DieselOnly OutputController uses the default implementation which returns false.

            // Note that unlike LostJetControl, we DO want to stay shut down while the condition is met, rather than a "one-shot".
            // The user MUST bring the throttles to Idle (as per usual) AND the Output Controller must stop requesting Throttle Shutdown
            // (which may require other criteria) to regain normal control.
            _propulsionLineModeSTM.OutputControllerRequestingThrottleShutdown();
        }

    }


    // ======= System Model Update Handlers =======

    void PropulsionOutputController::HandlePowertrainOutputUpdated( const SystemModels::AVX3::PropulsionOutputController& propulsionOutputController,
            const SystemModels::AVX3::SourceEvents& eventFlags )
    {
        // Synchronise the Gearbox Output with the Node that's Leading OR that actually has the Mux! (Mux should follow P-Line Leadership)
        // This way if we're in an unresolvable Active-Standdown situation the PCU/CCU without the Mux (and therefore without actual Gearbox control)
        // will synchronise itself.
        // Ignore anything not for THIS Propulsion-Line...
        if ( ( Context::PropulsionLineCount() > 1 ) &&
             ( propulsionOutputController.Parent()->BoundLocation() != Context::PropulsionLineLocation() ) )
        {
            return;
        }
        // Only interested in Updates (ignore Expiries)
        if ( eventFlags.LatchedSourceUpdated &&
             ( !LeadershipManager::IsLeading( AVX3Types::Group::PropulsionLine ) || !MuxManager::HaveMux() ) )
        {
            // Sync shaft engagement to the peer's Shaft Engagement output.
            // For non-hybrids this is always the same as Physical Gearbox
            // For hybrids, we want to sync to the peer's Shaft Engagement not Physical Gearbox
            _shaftEngagementOutput = propulsionOutputController.ShaftEngagementOutput().Value( GearboxState::Unknown );
        }
    }

    void PropulsionOutputController::HandleControlShaftEngagementFeedbackUpdated( SystemModels::AVX3::PropulsionLine& propulsionLine,
            const SystemModels::AVX3::SourceEvents& eventFlags )
    {
        // Synchronise the GearboxSTM with the Node that's Leading OR that actually has the Mux! (Mux should follow P-Line Leadership)
        // This way if we're in an unresolvable Active-Standdown situation the PCU/CCU without the Mux (and therefore without actual Gearbox control)
        // will synchronise itself.
        // Ignore anything not for THIS Propulsion-Line...
        if ( ( Context::PropulsionLineCount() > 1 ) &&
             ( propulsionLine.BoundLocation() != Context::PropulsionLineLocation() ) )
        {
            return;
        }
        // Only interested in Updates (ignore Expiries)
        if ( eventFlags.LatchedSourceUpdated && PropulsionControlParameters::GearboxInterfaceIsFitted() &&
             ( !LeadershipManager::IsLeading( AVX3Types::Group::PropulsionLine ) || !MuxManager::HaveMux() ) )
        {
            _forceNeutral = propulsionLine.ControlForcedNeutral().Value( false );
        }
    }

    void PropulsionOutputController::HandlePropulsionLineModeUpdated( SystemModels::AVX3::PropulsionLine& propulsionLine,
            const SystemModels::AVX3::SourceEvents& eventFlags )
    {
        // Synchronise the Mode with the Node that's Leading OR that actually has the Mux! (Mux should follow P-Line Leadership)
        // This way if we're in an unresolvable Active-Standdown situation the PCU/CCU without the mux (and therefore without actual P-Line control)
        // will Synchronise itself.
        // Ignore anything not for THIS Propulsion-Line...
        if ( ( Context::PropulsionLineCount() > 1 ) &&
             ( propulsionLine.BoundLocation() != Context::PropulsionLineLocation() ) )
        {
            return;
        }
        // Only interested in Updates (ignore Expiries)
        if ( eventFlags.LatchedSourceUpdated )
        {
            // Synchronise to Peer:
            if ( const auto peerMode = propulsionLine.Mode().Latched();
                 peerMode.has_value() &&
                 ( !LeadershipManager::IsLeading( AVX3Types::Group::PropulsionLine ) || !MuxManager::HaveMux() ) )
            {
                if ( Mode() != peerMode.value() )
                {
                    switch ( peerMode.value() )
                    {
                    case AVX3Types::PropulsionLineMode::Remote:
                        // Delay entering Remote until we have a Remote Demand Controller.
                        // We need to use the demands from it immediately.
                        if ( _premoteDemandController != nullptr )
                        {
                        _propulsionLineModeSTM.PeerInRemote();
                        }
                        break;
                    case AVX3Types::PropulsionLineMode::Backup:
                        _propulsionLineModeSTM.PeerInBackup();
                        break;
                    case AVX3Types::PropulsionLineMode::ThrottleShutdown:
                        _propulsionLineModeSTM.PeerInThrottleShutdown();
                        break;
                    case AVX3Types::PropulsionLineMode::Local:
                        _propulsionLineModeSTM.PeerInLocal();
                        break;
                    case AVX3Types::PropulsionLineMode::Direct:
                        switch ( propulsionLine.DirectPropulsionInControlPriority().Value( DirectPropulsionControlPriority::None ) )
                        {
                        case DirectPropulsionControlPriority::One:
                            _propulsionLineModeSTM.PeerInDirect1();
                            break;
                        case DirectPropulsionControlPriority::Two:
                            _propulsionLineModeSTM.PeerInDirect2();
                            break;
                        case DirectPropulsionControlPriority::Three:
                            _propulsionLineModeSTM.PeerInDirect3();
                            break;
                        default:
                            // Garbage - ignore...
                            break;
                        }
                        break;
                    case AVX3Types::PropulsionLineMode::Initial:
                    case AVX3Types::PropulsionLineMode::Unknown:
                        // Do nothing
                        break;
                    default:
                        // Unhandled state
                        _DEBUG_ASSERT_( false );
                        break;
                    }
                }
            }

            // Handle Electric Machine In Local changed: currently defined as being equivalent to Engine Local.
            {
                static ChangeDetector<bool> electricMachineInLocal( false );
                bool changed = false;
                electricMachineInLocal.DetectChange( changed, propulsionLine.ElectricMachineInLocal().Value( false ) );
                if ( changed )
                {
                    // PENDING: Could rename or duplicate the trigger here to make it Electric Machine specific,
                    // or generic across either type of Prime Mover.
                    // For now left as is to avoid unnecessary STM divergence on devbranches.
                    if ( !electricMachineInLocal )
                    {
                        // Just came out of electric machine in local...
                    _propulsionLineModeSTM.ExitEngineLocal();
                }
                    else
    {
                        // Just went into it...
                        _propulsionLineModeSTM.EnterEngineLocal();
        }
        }
        }
        }
    }

    void PropulsionOutputController::HandleRemotePropulsionDemandUpdated( SystemModels::AVX3::RemoteDemandController& remoteDemandController,
            const SystemModels::AVX3::SourceEvents& eventFlags )
    {
        // Only interested in Updates (ignore Expiries)
        if ( !eventFlags.LatchedSourceUpdated )
        {
            return;
        }
        // We assume that SourceManager checks the OperatingCondition is Operational before updating
        // Sources and triggering this Trigger.
        _DEBUG_ASSERT_( OperatingConditionManager::IsOperational() );

        // NOTE that for PCU this will always point at our Remote Leader (thanks to the "Pull Trigger" conditioning in PropulsionLineSourceManager).
        // CCU is a bit murkier...
        _premoteDemandController = &remoteDemandController;

        // #7932 - Ideally, the update of _remoteBackupControlIsActive is by Handler to a RemoteBackupControlUpdated Trigger. In this case the
        // _remoteBackupControlIsActive is updated here to guarantee that when it transition state ( propulsion line mode STM ), there is a valid
        // remote demands from the Control Set in-control.
        if ( auto location = Context::PropulsionLineLocation();
             IsValid( location ) )
        {
            auto changed = false;
            _remoteBackupControlIsActive.DetectChange( changed, remoteDemandController.RemoteBackupControllerIsActive( location ).Value( false ) );
            if ( changed && !_remoteBackupControlIsActive )
            {
                _propulsionLineModeSTM.RemoteBackupControlDeactivated();
            }
        }

        // NOTE: Exit of Throttle Shutdown used to live here (if 'RequestingRemote' was 'true')
        // It is now in UpdateOutputsFromThrottleShutdown() as that is where we know the effective
        // Throttle Demand in Vectored Demand mode...
        // Also the NotRequestingRemote trigger has been removed. Now the same/similar behaviour is
        // relying on RemoteExpired trigger.

        if ( Mode() == AVX3Types::PropulsionLineMode::Remote )
        {
            UpdateAndSendPropulsionLineOutput( true );
        }
    }

    void PropulsionOutputController::HandleBackupPropulsionDemandUpdated( SystemModels::AVX3::BackupDemandController& backupDemandController,
            const SystemModels::AVX3::SourceEvents& eventFlags )
    {
        // Only interested in Updates (ignore Expiries)
        if ( !eventFlags.LatchedSourceUpdated )
        {
            return;
        }
        // We assume that SourceManager checks the OperatingCondition is Operational before updating
        // Sources and triggering this Trigger.
        _DEBUG_ASSERT_( OperatingConditionManager::IsOperational() );

        _pbackupDemandController = &backupDemandController;

        if ( backupDemandController.RequestingBackup().Equals( true ) )
        {
            _propulsionLineModeSTM.RequestingBackup();
        }
        else
        {
            _propulsionLineModeSTM.NotRequestingBackup();
        }

        // Only attempt to UpdateOutputs and Send if we're in Backup
        if ( Mode() == AVX3Types::PropulsionLineMode::Backup )
        {
            UpdateAndSendPropulsionLineOutput( true );
        }
    }

    void PropulsionOutputController::HandleLocalPropulsionDemandUpdated( SystemModels::AVX3::LocalDemandController& localDemandController,
            const SystemModels::AVX3::SourceEvents& eventFlags )
    {
        // Only interested in Updates (ignore Expiries)
        if ( !eventFlags.LatchedSourceUpdated )
        {
            return;
        }

        // Note: We process LocalPropulsionDemand when NOT operational.
        // See PropulsionLineSourceManager::HandleLocalPropulsionDemandMessage for more detail.
        _plocalDemandController = &localDemandController;

        if ( localDemandController.RequestingLocal().Equals( true ) )
        {
            _propulsionLineModeSTM.RequestingLocal();
        }
        else
        {
            _propulsionLineModeSTM.NotRequestingLocal();
        }

        // Only attempt to UpdateOutputs and Send if we're in Local
        if ( Mode() == AVX3Types::PropulsionLineMode::Local )
        {
            UpdateAndSendPropulsionLineOutput( true );
        }
    }

    void PropulsionOutputController::HandleDirectPropulsionDemandUpdated( SystemModels::AVX3::DirectPropulsionController& owner,
            const SystemModels::AVX3::SourceEvents& eventFlags )
    {
        // NOTE: 'Direct Propulsion Control' Demand Expiry is tracked HERE instead of in `MonitorExpiries()` - because of reasons...
        // It is not really similar enough to Backup, or Local, or even Remote. It is *like* them in many respects, but
        // when it comes to monitoring Demands we want to bang out of the 'Direct' Mode as soon as they go bung (expired *OR*
        // invalid) so that we never end up sending bung values down to the Jet or the Throttle Manager.
        // There is no grace period here (beyond what we normally get for Sources); and also ALL of the Sources we need travel
        // in one message and trigger one 'Source Updated' Handler - so we can easily do it here.
        //

        // Don't use Change Detectors as we are looking STRICTLY for a transition from Discrete::Off => Discrete::On
        static Discrete lastDirect1Enable = Discrete::Error;
        static Discrete lastDirect2Enable = Discrete::Error;
        static Discrete lastDirect3Enable = Discrete::Error;

        switch ( owner.ControlPriority )
        {
        case DirectPropulsionControlPriority::One:
            {
                _pdp1Controller = &owner;
                const auto valueNow = owner.Enable().Value( Discrete::Error );
                if ( eventFlags.LatchedSourceExpired || eventFlags.LatchedSourceInvalidated )
                {
                    _propulsionLineModeSTM.Direct1ExpiredOrInvalid();
                }
                else if ( valueNow == Discrete::On )
                {
                    // Only try to Enable if we are going from Off => On
                    if ( lastDirect1Enable == Discrete::Off )
                    // PENDING: DP: *OR* Automatic Recovery is On!
                    {
                        _propulsionLineModeSTM.RequestingDirect1();
                    }
                }
                else
                {
                    _propulsionLineModeSTM.NotRequestingDirect1();
                }
                lastDirect1Enable = valueNow;
            }
            break;
        case DirectPropulsionControlPriority::Two:
            {
                _pdp2Controller = &owner;
                const auto valueNow = owner.Enable().Value( Discrete::Error );
                if ( eventFlags.LatchedSourceExpired || eventFlags.LatchedSourceInvalidated )
                {
                    _propulsionLineModeSTM.Direct2ExpiredOrInvalid();
                }
                else if ( valueNow == Discrete::On )
                {
                    // Only try to Enable if we are going from Off => On
                    if ( lastDirect2Enable == Discrete::Off )
                    // PENDING: DP: *OR* Automatic Recovery is On!
                    {
                        _propulsionLineModeSTM.RequestingDirect2();
                    }
                }
                else
                {
                    _propulsionLineModeSTM.NotRequestingDirect2();
                }
                lastDirect2Enable = valueNow;
            }
            break;
        case DirectPropulsionControlPriority::Three:
            {
                _pdp3Controller = &owner;
                const auto valueNow = owner.Enable().Value( Discrete::Error );
                if ( eventFlags.LatchedSourceExpired || eventFlags.LatchedSourceInvalidated )
                {
                    _propulsionLineModeSTM.Direct3ExpiredOrInvalid();
                }
                else if ( valueNow == Discrete::On )
                {
                    // Only try to Enable if we are going from Off => On
                    if ( lastDirect3Enable == Discrete::Off )
                    // PENDING: DP: *OR* Automatic Recovery is On!
                    {
                        _propulsionLineModeSTM.RequestingDirect3();
                    }
                }
                else
                {
                    _propulsionLineModeSTM.NotRequestingDirect3();
                }
                lastDirect3Enable = valueNow;
            }
            break;
        default:
            // Ignore it...
            break;
        }
        // Only attempt to UpdateOutputs and Send if we're using THIS Direct Propulsion Control Interface
        if ( ( Mode() == AVX3Types::PropulsionLineMode::Direct ) && ( ActiveDPInterface()->ControlPriority == owner.ControlPriority ) )
        {
            UpdateAndSendPropulsionLineOutput( true );
        }
    }

    void PropulsionOutputController::HandlePropulsionOutputUpdated( SystemModels::AVX3::PropulsionOutputController& propulsionOutputController,
            const SystemModels::AVX3::SourceEvents& eventFlags )
    {
        // Synchronise the Str & Rev Inc-Dec Outputs with Node that's Leading OR that actually has the Mux! (Mux should follow P-Line Leadership)
        // This way if we're in an unresolvable Active-Standdown situation the PCU/CCU without the Mux (and therefore without actual P-Line control)
        // will Synchronise itself. Ref: #6975
        // Ignore anything not for THIS Propulsion-Line...
        if ( ( Context::PropulsionLineCount() > 1 ) &&
             ( propulsionOutputController.Parent()->BoundLocation() != Context::PropulsionLineLocation() ) )
        {
            return;
        }
        // Only interested in Updates (ignore Expiries)
        if ( !eventFlags.LatchedSourceUpdated )
        {
            return;
        }
        if ( !LeadershipManager::IsLeading( AVX3Types::Group::PropulsionLine ) || !MuxManager::HaveMux() )
        {
            if ( propulsionOutputController.SteeringIncDecOutput().Equals( _steeringOpenLoopIncDecOutput.Value() ) )
            {
                _steeringOpenLoopIncDecOutput.RegisterSent();
            }

            if ( propulsionOutputController.ReverseIncDecOutput().Equals( _reverseOpenLoopIncDecOutput.Value() ) )
            {
                _reverseOpenLoopIncDecOutput.RegisterSent();
            }
        }
    }

    void PropulsionOutputController::HandleEngineStatusUpdated( SystemModels::AVX3::Engine& engine,
            const SystemModels::AVX3::SourceEvents& eventFlags )
    {
        // Ignore anything not for THIS Propulsion-Line...
        if ( ( Context::PropulsionLineCount() > 1 ) &&
             ( engine.Parent()->BoundLocation() != Context::PropulsionLineLocation() ) )
        {
            return;
        }
        static ChangeDetector<bool> engineInLocal( false );
        bool changed = false;
        engineInLocal.DetectChange( changed, engine.InLocal().Value( false ) );
        if ( changed )
        {
            if ( !engineInLocal )
            {
                // Just came out of engine in local...
            _propulsionLineModeSTM.ExitEngineLocal();
        }
            else
            {
                // Just went into it...
                _propulsionLineModeSTM.EnterEngineLocal();
    }
        }
    }

    void PropulsionOutputController::HandleAutomaticShaftEngagementEnabledUpdated( SystemModels::AVX3::RemoteController& remoteController,
                                                                                   const SystemModels::AVX3::SourceEvents& eventFlags )
    {
        bool changed = false;
        if ( !HJTypes::Utilities::IsBoostRole( Context::JetRole() ) )
        {
            _gearboxAutoEngagement.DetectChange( changed, Discrete::NotFitted );
        }
        else
        {
            // When this Source goes Non-Functional due to a loss of Remote Demand Controller this will also disable auto engagement...
            _gearboxAutoEngagement.DetectChange( changed, remoteController.AutomaticShaftEngagementEnabled().Equals( true )
                                                              ? Discrete::On
                                                              : Discrete::Off );
        }

        if ( changed )
        {
            SendNextStatusMessage( true );
        }
    }

    void PropulsionOutputController::HandleDPxIsAllowedFlagsUpdated( SystemModels::AVX3::RemoteController& remoteController,
            const SystemModels::AVX3::SourceEvents& eventFlags )
    {
        // Only bother with Updates (ignore Expiries) - if this expires we will just stay where we are and do NOTHING...
        // NOTE that for PCU Updates this will always come from our Remote Leader (thanks to the "Pull Trigger" conditioning in PropulsionLineSourceManager).
        // CCU is a bit murkier...
        // Also Filter the calls by Mode just to reduce the unnecessary churn of ineffective Call Events to the STM...
        if ( eventFlags.LatchedSourceUpdated &&
             ( _propulsionLineModeSTM.Mode() == AVX3Types::PropulsionLineMode::Direct ) )
        {
            // If the Source is bung - allow ALL Fitted DPs...
            const auto allowedDPs = DPPriorityFlags{ remoteController.DPxIsAllowedFlags().Value( DPInterface::FittedDPs().Value() ) };
            if ( !allowedDPs.Contains( DirectPropulsionControlPriority::One ) )
            {
                _propulsionLineModeSTM.RemoteIsOverridingDirect1();
            }
            if ( !allowedDPs.Contains( DirectPropulsionControlPriority::Two ) )
            {
                _propulsionLineModeSTM.RemoteIsOverridingDirect2();
        }
            if ( !allowedDPs.Contains( DirectPropulsionControlPriority::Three ) )
        {
                _propulsionLineModeSTM.RemoteIsOverridingDirect3();
        }
    }
    }

    // ======= END OF System Model Update Handlers =======


    void PropulsionOutputController::HandlePropulsionLineModeSignal( AVX3::PropulsionLineModeSTM::Signal signal )
    {
        bool statusChanged = true;
        switch ( signal )
        {
        case PropulsionLineModeSTM::Signal::ForceIdleThrottle:
        {
            ForceThrottleIdle();
            // No status change for this one - no need to trigger a re-send...
            statusChanged = false;
            break;
            PowertrainOutput::Controller().HandleStoppedActive();
        }
        case PropulsionLineModeSTM::Signal::EnteredThrottleShutdown:
        {
            // Entered Throttle Shutdown. Now clear the ramp we may need to use to remove any residuals.
            (void)_forceToIdleThrottleRamp.Update( _finalThrottleOutput.Value, PercentageUnipolar::Minimum, false );
            UpdateAndSendPropulsionLineOutput( true );
            break;
        }
        case PropulsionLineModeSTM::Signal::EnteredLocal:
        case PropulsionLineModeSTM::Signal::EnteredBackup:
        {
            if ( FFSController::IsActive() ||
                 PropulsionControlParameters::ForceEngineIdleOnEntryToBackupOrLocal() )
            {
                ForceThrottleIdle();
            }
            break;
        }
        case PropulsionLineModeSTM::Signal::EnteredRemote:
        {
            // Entered Remote. Now clear the ramps we may need to use to remove any residuals.
            (void)_forceToIdleThrottleRamp.Update( _finalThrottleOutput.Value, PercentageUnipolar::Minimum, false );
            (void)_throttleRamp.Update( _finalThrottleOutput.Value, PercentageUnipolar::Minimum, false );

            // Record the demands!
            if ( _premoteDemandController != nullptr )
            {
                _gearboxDemandWhenEnteredRemote = _premoteDemandController->RemoteGearboxDemand( Context::PropulsionLineLocation() ).Value( GearboxState::Unknown );
                _throttleDemandWhenEnteredRemote = _premoteDemandController->RemoteThrottleDemand( Context::PropulsionLineLocation() ).Value( PercentageUnipolar::Error );
                _steeringDemandWhenEnteredRemote = _premoteDemandController->RemoteSteeringDemand( Context::PropulsionLineLocation() ).Value( PercentageBipolar::Error );
                _reverseDemandWhenEnteredRemote = _premoteDemandController->RemoteReverseDemand( Context::PropulsionLineLocation() ).Value( PercentageBipolar::Error );
            }
            else
            {
                _DEBUG_ASSERT_INFO_( false, "No Remote Demand Controller when we want to record the demands - This *SHOULD* not happen!" );
                // This *SHOULD* not happen! BUT if we did see this, set to default.
                // If we don't block calling PeerInRemote() until we have a Remote Demand Controller, we could be in here. The standby Propulsion Line Controller
                // could enter Remote by following the Propulsion Line Leader before finding out the Remote Demand Controller by receiving the first set of demands.
                _gearboxDemandWhenEnteredRemote = GearboxState::Unknown;
                _throttleDemandWhenEnteredRemote = PercentageUnipolar::Error;
                _steeringDemandWhenEnteredRemote = PercentageBipolar::Error;
                _reverseDemandWhenEnteredRemote = PercentageBipolar::Error;
            }
            break;
        }

        case PropulsionLineModeSTM::Signal::EnteredDirect:
            // Nothing specific to do... yet...
            break;

        case PropulsionLineModeSTM::Signal::StartEDisengageNeutralTimer:
        case PropulsionLineModeSTM::Signal::StartDPNeutralTimer:
            // Start a timer on forcing neutral.
            // No status change for this one - no need to trigger a re-send...
            statusChanged = false;

            // If Zero Thrust Electric Stop was active when the Emergency Disengage occurred,
            // force Neutral now rather than spinning back up only to shut down again after the timeout
            if ( PowertrainOutput::Controller().ZeroThrustElectricStopIsActive() )
            {
                _shaftEngagementOutput = GearboxState::Neutral;
                _forceNeutral = true;
            }

            if ( !PowertrainOutput::Controller().HasShaftEngagementControl() )
            {
                // No point starting the timer to force Neutral if shaft engagement control isn't fitted.
            }
            else if ( ( _shaftEngagementOutput == GearboxState::Neutral ) &&
                      ( GearboxManager::Gear() == GearboxState::Neutral ) )
            {
                // No point starting the timer to force Neutral if already in neutral and asking for neutral
            }
            else
            {
                if ( signal == PropulsionLineModeSTM::Signal::StartEDisengageNeutralTimer )
                {
                    // Note that the IsInRange check will result in NotFitted values not starting the timer
                    if ( IsInRange( PropulsionControlParameters::EmergencyDisengageNeutralDelay() ) )
                    {
                        _forceNeutralDelayTimer.StartIfNotAlreadyRunningOrShortenRemaining(
                            Convert::ToInteger( PropulsionControlParameters::EmergencyDisengageNeutralDelay(), 1'000 ) );
                    }
                    else if ( PropulsionControlParameters::ForceEngineDisengageOnEntryToBackupOrLocal() )
                    {
                        // start the timer with 5-seconds timeout
                        static constexpr auto timeout = TimeInterval::FromConstant( 5 );
                        _forceNeutralDelayTimer.StartIfNotAlreadyRunningOrShortenRemaining( Convert::ToInteger( timeout, 1'000 ) );
                    }
                    else
                    {
                        // no need to start timer.
                    }
                }
                else if ( signal == PropulsionLineModeSTM::Signal::StartDPNeutralTimer )
                {
                    // Note that the IsInRange check will result in NotFitted values not starting the timer
                    // PENDING: DP: Bind to E Disengage delay parameter for now!
                    if ( IsInRange( PropulsionControlParameters::EmergencyDisengageNeutralDelay() ) )
                    {
                        _forceNeutralDelayTimer.StartIfNotAlreadyRunningOrShortenRemaining(
                            Convert::ToInteger( PropulsionControlParameters::EmergencyDisengageNeutralDelay(), 1'000 ) );
                    }
                }
                else
                {
                    // no need to start timer.
                }
            }
            break;

        // NOTE: NO `default` case ON PURPOSE!
        // This is 'cos we've turned on warnings about not having all possible options covered and I want this to raise a flag
        // if we ever add new Signals. Just to make sure we handle them correctly...
        // So if you add a new Signal and encounter the warning please resist the temptation to just add a `default` case!
        // It's done this way for a reason...
        }
        if ( statusChanged )
        {
            // We trigger a new Status message for *ALL* "Entered..." Signals...
            // NOTE (AX): This includes the signal emitted from state re-entry! That means the message is sent on fast rate
            //            even when nothing is changed. Is this intentional?
            SendNextStatusMessage( true );
        }
    }

    void PropulsionOutputController::HandleStoppedActive()
    {
        _propulsionLineModeSTM.Stopped();
    }

    void PropulsionOutputController::HandleEmergencyDisengageActive( bool signalChanged )
    {
        // NOTE: When in Throttle Shutdown due to an Emergency Disengage event, there is no ramping of Throttle.
        // This is managed by the `PropulsionLineModeSTM`.
        _propulsionLineModeSTM.EmergencyDisengage();

        if ( signalChanged )
        {
            // PENDING - This causes a double send if we entered Throttle Shutdown as a result of the call to
            // _propulsionLineModeSTM.EmergencyDisengage() above because the HandlePropulsionModeSignal handler
            // also forces an immediate status message to be sent.
            SendNextStatusMessage( true );
        }
    }

    void PropulsionOutputController::HandleEmergencyDisengageInactive( bool signalChanged )
    {
        if ( signalChanged )
        {
            SendNextStatusMessage( true );
        }
    }

    void PropulsionOutputController::HandleJetSetupStarted()
    {
        Trace::WriteLine( "%s: %s", __FUNCTION__, JetSetupMaster::JetSetupInProgress() ? "true" : "false" );
        SendNextStatusMessage( true );
    }

    void PropulsionOutputController::HandleEngineInLocalChanged()
    {
        SendNextStatusMessage( true );
    }

    void PropulsionOutputController::HandleElectricMachineIsInLocalChanged()
    {
        SendNextStatusMessage( true );
    }

    void PropulsionOutputController::HandleAdjustmentItemUpdated( AVX3Types::AdjustmentsRecordID recordID, AVX3Types::AdjustmentItemID itemID, uint8_t newValue )
    {
        if ( itemID == AVX3Types::AdjustmentItemID::DPOverride )
        {
            if ( newValue != 0 )
            {
                // This overrides ALL DPs on this P-Line
                _propulsionLineModeSTM.RemoteIsOverridingDirect1();
                _propulsionLineModeSTM.RemoteIsOverridingDirect2();
                _propulsionLineModeSTM.RemoteIsOverridingDirect3();
            }
            else
            {
                // Perform any Manual Fault Recovery that's required
                if ( ( _pdp1Controller != nullptr ) && _pdp1Controller->Enable().Equals( Discrete::On ) )
                {
                    _propulsionLineModeSTM.RequestingDirect1();
                }
                if ( ( _pdp2Controller != nullptr ) && _pdp2Controller->Enable().Equals( Discrete::On ) )
                {
                    _propulsionLineModeSTM.RequestingDirect2();
                }
                if ( ( _pdp3Controller != nullptr ) && _pdp3Controller->Enable().Equals( Discrete::On ) )
                {
                    _propulsionLineModeSTM.RequestingDirect3();
                }
            }
        }
    }

    void PropulsionOutputController::HandleSignal( FFSInterfaceSTM::Signal signal )
    {
        switch ( signal )
        {
            case FFSInterfaceSTM::Signal::EnteredSharedEngineMode:
            case FFSInterfaceSTM::Signal::EnteredNonSharedEngineMode:
                _throttleRamp.SetLimits( PercentageUnipolar::Minimum, IsInRange( PropulsionControlParameters::FFSFixedThrottle() )
                                                                      ? PropulsionControlParameters::FFSFixedThrottle()
                                                                      : PropulsionControlParameters::FiFiControlSetThrottleMaximum() );
                _throttleRamp.SetMaxRampTime( PropulsionControlParameters::FiFiThrottleRampTime() );
                break;
            case FFSInterfaceSTM::Signal::EnteredPumpStationMode:
                _throttleRamp.SetLimits( PercentageUnipolar::Minimum, PropulsionControlParameters::FFSPumpStationThrottleMaximum() );
                _throttleRamp.SetMaxRampTime( PropulsionControlParameters::FiFiThrottleRampTime() );
                break;
            case FFSInterfaceSTM::Signal::ExitedActive:
                // Set remote throttle ramp time
                // This will cancel the ramp if in progress. This is OK because signal is handled before the state
                // changes, and there is no ramp across two different states.
                _throttleRamp.SetLimits( PercentageUnipolar::Minimum, PercentageUnipolar::Maximum );
                _throttleRamp.SetMaxRampTime( PropulsionControlParameters::ThrottleRampTime() );
                break;
            case FFSInterfaceSTM::Signal::EnteredThrottleShutdown:
                // See HLDM[962] - this behaves exactly like 4 other transition triggers, but we like seeing the explicit
                // text in the MagicDraw diagram instead of having to search code.
                _propulsionLineModeSTM.JETfighterDeactivated();
                break;
            default:
                // Ignore
                break;
        }
    }


    HJTypes::UnityScalar PropulsionOutputController::CalculateThrustScalingFactor()
    {
        HJTypes::UnityScalar thrustScalingFactor = HJTypes::UnityScalar::NotFitted;
        const PropulsionLineLocation location = Context::PropulsionLineLocation();

        if ( ( System::PropulsionLineMap::Index( location ) >= 0 ) &&
             ( _premoteDemandController != nullptr ) &&
             _premoteDemandController->Parent()->ControlMethod().Equals( ControlMethod::ThrustVector ) )
        {
            const auto xDemand = _premoteDemandController->RemoteXDemand( location ).Value( PercentageBipolar::Unknown );
            const auto yDemand = _premoteDemandController->RemoteYDemand( location ).Value( PercentageBipolar::Unknown );

            if ( IsInRange( xDemand ) && IsInRange( yDemand ) )
            {
                const float demandMagnitude = Magnitude( Convert::ToFloat( xDemand ), Convert::ToFloat( yDemand ) );

                // Expect a demand of zero to be realisable, which also prevents a divide by zero.
                if ( demandMagnitude == 0.0f )
                {
                    thrustScalingFactor = UnityScalar::FromConstant( 1.0f );
                }
                else
                {
                SignalBipolar xOutput = SignalBipolar::Error;
                SignalBipolar yOutput = SignalBipolar::Error;
                // The JetModel uses the passed reverse output to lookup the reverse stroke.
                // If reverse duct clearing is enabled, it treats +100% as the cut point.
                // If reverse duct clearing is not enabled, it treats +100% as fully up.
                // We need to map the linear reverse output to a percentage bipolar accordingly.
                const auto reverseOutputBipolar = ( PropulsionOutputController::ReverseClearingIsEnabled() ) ? _reverseCutTable.GetInverse( _reverseOutput )
                                                                                                             : _reverseTable.GetInverse( _reverseOutput );
                // Currently in EHX, the Throttle Output is only used when in Standard Control.
                // So we can rely on the shaft speed output being the one we want here.
                JetModelManager::SRTToCartesian( _steeringTable.GetInverse( _steeringOutput ),
                                                reverseOutputBipolar,
                                                _shaftSpeedOutput.Limited().Value,
                                                xOutput,
                                                yOutput );

                    if ( IsInRange( xOutput ) && IsInRange( yOutput ) )
                    {
                        float scaleFactor = Magnitude( Convert::ToFloat( xOutput ), Convert::ToFloat( yOutput ) ) / demandMagnitude;

                        thrustScalingFactor = IsFinite( scaleFactor ) ? Convert::FloatTo<HJTypes::UnityScalar>( scaleFactor, true )
                                                                      : HJTypes::UnityScalar::NotFitted;
                    }
                }
            }
        }
        return thrustScalingFactor;
    }

    void PropulsionOutputController::UpdateAndSendPropulsionLineOutput( bool sendImmediately /*=false*/ )
    {
        const PropulsionLineLocation location = Context::PropulsionLineLocation();

        UpdateOutputs( !sendImmediately );

        if ( OperatingConditionManager::IsOperational() &&
             LeadershipManager::IsLeading( AVX3Types::Group::PropulsionLine ) &&
             IsValid( location ) )
        {
            {
                // Override the Powertrain Outputs for the Hybrid alternatives at the point this message is sent.
                // Doing this in Update and setting the internal state to match the hybrid diesel engine output may cause
                // unexpected inconsistencies with set-point tracking in Local or Backup.
                // Instead, keep the internal PropulsionOutputController state "naive" about how the Powertrain Outputs
                // are actually achieved by handlers of this message - but we do update the linear _throttleOutput with any limit applied
                // by the Powertrain Output's OutputController (but NOT _lastValidThrottleOutput, but that's the same as with the MaximumSafeThrottle limit)
                auto engineThrottleOutput = PowertrainOutput::Controller().EngineThrottleOutput();

                // This used to be all in one fast-rate message. Now it's been split into two - a fast-rate and a slow-rate-and-on-change message...
                AVX3Protocol::LinearPropulsionLineOutput msg( _steeringOutput, _steeringRamp.IsRamping(),
                                                              _reverseOutput, _reverseRamp.IsRamping(),
                                                              engineThrottleOutput.Value,
                                                              _throttleIncrementOutput, _throttleDecrementOutput,
                                                              _steeringOpenLoopIncDecOutput.Value(), _reverseOpenLoopIncDecOutput.Value(),
                                                              HydraulicPowerManager::HydraulicPowerIsPresent() );

                /// For the currently relevant propulsion line mode, this method will be called upon each demand message arrival (with
                /// sendImmediately=true). As there may be some variation in arrival timing (jitter) of these messages, it is necessary
                /// to allow some extra grace - otherwise the RateLimitedSender will expire too early and the output will be sent from a
                /// tick event ... and then the demand will trigger an additional message shortly thereafter, when it arrives. The
                /// RecommendedAdditionalGrace time of 29 ms (with OnChangeUpdateTime = 91) gives an expected timeout period of 120ms.
                /// For RemoteDemand messages that are expected to arrive at 100ms intervals, this allows +/-10ms jitter.
                /// See also additional commands in RateLimitedSender.h
                if ( _propulsionOutputSender.SendAsRequired( &msg, sendImmediately, true,
                                                             Network::NetworkService::AllNetworks,
                                                             ISO11783Protocol::AddressGlobal,
                                                             sendImmediately ? RateLimitedSender::RecommendedAdditionalGrace : 0 ) )
                {
                    // Update ourselves in the System Model and Node Tracker (we only do local updates if we actually sent the message)
                    static_assert( Network::NetworkService::LoopbackIsSupported( AVX3Protocol::PGNLinearPropulsionLineOutput,
                                                                                 AVX3Protocol::LinearPropulsionLineOutput::MaxEncodedSize ),
                                   "Loopback not supported for LinearPropulsionLineOutput!" );
                    (void)Network::NetworkService::Loopback( msg );

                    // PENDING: Count success
                    _steeringOpenLoopIncDecOutput.RegisterSent();
                    _reverseOpenLoopIncDecOutput.RegisterSent();
                }
                else
                {
                    // PENDING: Count failure
                }
            }
            {
                static AVX3Protocol::PowertrainOutput msg;
                static RateLimitedSender sender;

                // Override the Powertrain Outputs for the Hybrid alternatives at the point this message is sent.
                auto shaftEngagementOutput = _shaftEngagementOutput;
                auto gearboxOutput = PowertrainOutput::Controller().PhysicalGearboxOutput();

                bool changed = false;
                DetectChange( changed, msg.ShaftEngagement, shaftEngagementOutput );
                DetectChange( changed, msg.PhysicalGearbox, gearboxOutput );
                DetectChange( changed, msg.AuxiliaryClutch, _auxiliaryClutchOutput );
                DetectChange( changed, msg.GearboxHighRatio, GearboxManager::HighRatioOutput() );
                DetectChange( changed, msg.ForceOpenLoopSteeringInBackup, FeedbackManager::ForceSteeringOpenLoopControlInBackup() );
                DetectChange( changed, msg.ForceOpenLoopReverseInBackup, FeedbackManager::ForceReverseOpenLoopControlInBackup() );

                if ( sender.Send( &msg, changed ) )
                {
                    // Update ourselves in the System Model and Node Tracker (we only do local updates if we actually sent the message)
                    static_assert( Network::NetworkService::LoopbackIsSupported( AVX3Protocol::PGNPowertrainOutput,
                                                                                 AVX3Protocol::PowertrainOutput::MaxEncodedSize ),
                                   "Loopback not supported for PowertrainOutput!" );
                    (void)Network::NetworkService::Loopback( msg );
                    // PENDING: Count success
                }
                else
                {
                    // PENDING: Count failure
                }
            }

            if ( Utilities::ElectricMachineOutputIsFitted( PropulsionControlParameters::PropulsionType() ) )
            {
                AVX3Protocol::ElectricMachineOutput msg( PowertrainOutput::Controller().ElectricMachinePower(),
                                                         PowertrainOutput::Controller().ElectricMachineTorque(),
                                                         PowertrainOutput::Controller().ElectricMachineRPM(),
                                                         location,
                                                         PowertrainOutput::Controller().ElectricMachineMode() );

                // NOTE that this sender is shared with ExternalHybridOutput sending as we either have one OR the other - never both...
                _electricMachineOutputSender.SendAsRequired( &msg, sendImmediately, true,
                                                             NetworkService::AllNetworks, ISO11783Protocol::AddressGlobal,
                                                             sendImmediately ? RateLimitedSender::RecommendedAdditionalGrace : 0 );
                // PENDING - loopback?
            }

            if ( PropulsionControlParameters::PropulsionType() == HJTypes::VesselPropulsionType::ExternalHybrid )
            {
                AVX3Protocol::ExternalHybridOutput msg( location,
                                                        // Translate from P-Line Power Mode to Vessel
                                                        []()
                                                        {
                                                            switch ( PowertrainOutput::Controller().PowerMode() )
                                                            {
                                                            case AVX3Types::PropulsionLinePowerMode::Diesel:
                                                            case AVX3Types::PropulsionLinePowerMode::EngagingDiesel:
                                                                return AVX3Types::VesselPowerMode::Diesel;
                                                            case AVX3Types::PropulsionLinePowerMode::Electric:
                                                            case AVX3Types::PropulsionLinePowerMode::EngagingElectric:
                                                                return AVX3Types::VesselPowerMode::Electric;
                                                            case AVX3Types::PropulsionLinePowerMode::Boost:
                                                            case AVX3Types::PropulsionLinePowerMode::EngagingBoost:
                                                                return AVX3Types::VesselPowerMode::Boost;
                                                            case AVX3Types::PropulsionLinePowerMode::Generation:
                                                            case AVX3Types::PropulsionLinePowerMode::EngagingGeneration:
                                                                return AVX3Types::VesselPowerMode::Generation;
                                                            case AVX3Types::PropulsionLinePowerMode::Failsafe:
                                                            case AVX3Types::PropulsionLinePowerMode::EngagingFailsafe:
                                                                return AVX3Types::VesselPowerMode::Failsafe;
                                                            default:
                                                                break;
                                                            }
                                                            return AVX3Types::VesselPowerMode::Invalid;
                                                        }( ),
                                                        PowertrainOutput::Controller().PowerModeSequence(),
                                                        JetMechanics::ToPhysicalThrottleWithoutCalibration( _finalThrottleOutput ).Value );

                // NOTE that this sender is shared with ElectricMachineOutput sending as we either have one OR the other - never both...
                _electricMachineOutputSender.SendAsRequired( &msg, sendImmediately, true,
                                                             NetworkService::AllNetworks, ISO11783Protocol::AddressGlobal,
                                                             sendImmediately ? RateLimitedSender::RecommendedAdditionalGrace : 0 );
                // PENDING - loopback?
            }

            {
                auto thrustScalingFactor = CalculateThrustScalingFactor();

                // The reverse output here should be scaled to "+100% = cut point" when reverse duct clearing
                // is enabled, and "+100% = fully up" when it is not, in line with the RemotePropulsionDemand
                // and IndicationFeedback messaged.
                // This ensures that the VDRIU XDR demand sentence, which is populated based on PropulsionControlResponse,
                // uses the same scale as the XDR Demand and PRC messages.
                const auto reverseOutputBipolar = ( PropulsionOutputController::ReverseClearingIsEnabled() ) ?
                                                  _reverseCutTable.GetInverse( _reverseOutput ) :
                                                  _reverseTable.GetInverse( _reverseOutput );
                // The conversion process promotes out-of-range values to Error. We need to
                // preserve NotFitted as that is a valid value which is set when in open-loop control,
                // and escalating it to Error causes source functionality results (see #8324)
                auto steeringShortish = ( _steeringOutput == PercentageUnipolar::NotFitted ) ? PercentageBipolarShortish::NotFitted :
                    Convert::TypeTo<PercentageBipolarShortish>( _steeringTable.GetInverse( _steeringOutput ) );
                auto reverseShortish = ( _reverseOutput == PercentageUnipolar::NotFitted ) ? PercentageBipolarShortish::NotFitted :
                    Convert::TypeTo<PercentageBipolarShortish>( reverseOutputBipolar );
                auto jetShaftRPMOutput = PowertrainOutput::Controller().JetShaftSpeedOutput();

                auto throttleFine = Convert::TypeTo<PercentageShortFine>( _finalThrottleOutput.Value );

                AVX3Protocol::PropulsionControlResponse msg( location, thrustScalingFactor, steeringShortish, reverseShortish, throttleFine, jetShaftRPMOutput.Value );

                // Detect changes in Control Indication and send at appropriate rate:
                // When ControlMethod is ThrustVector, we send Control Indication at high rate, and
                // when ControlMethod is DirectSurface, we send Control Indication as slow rate or on-changed.
                // We therefore only run changeDetectors for the Steering and Reverse Outputs, as thrustScalingFactor
                // is not relevant for DirectSurface modes.
                bool changed = false;

                _steeringChangeDetector.DetectChange( changed, msg.SteeringOutput );
                _reverseChangeDetector.DetectChange( changed, msg.ReverseOutput );
                _rpmChangeDetector.DetectChange( changed, msg.JetShaftSpeedOutput );

                bool sendControlResponseImmediately = sendImmediately && ( ControlMethodIsThrustVector() == Discrete::On );
                /// For the currently relevant propulsion line mode, this method will be called upon each demand message arrival (with
                /// sendImmediately=true). As there may be some variation in arrival timing (jitter) of these messages, it is necessary
                /// to allow some extra grace - otherwise the RateLimitedSender will expire too early and the output will be sent from a
                /// tick event ... and then the demand will trigger an additional message shortly thereafter, when it arrives. The
                /// RecommendedAdditionalGrace time of 29 ms (with OnChangeUpdateTime = 91) gives an expected timeout period of 120ms.
                /// For RemoteDemand messages that are expected to arrive at 100ms intervals, this allows +/-10ms jitter.
                /// See also additional commands in RateLimitedSender.h
                if ( _propulsionControlResponseSender.SendAsRequired( &msg, sendControlResponseImmediately, changed,
                                                                      Network::NetworkService::AllNetworks,
                                                                      ISO11783Protocol::AddressGlobal,
                                                                      sendControlResponseImmediately ? RateLimitedSender::RecommendedAdditionalGrace : 0 ) )
                {
                    // Update ourselves in the System Model and Node Tracker (we only do local updates if we actually sent the message)
                    static_assert( Network::NetworkService::LoopbackIsSupported( AVX3Protocol::PGNPropulsionControlResponse,
                                                                                 AVX3Protocol::PropulsionControlResponse::MaxEncodedSize ),
                                   "Loopback not supported for PGNPropulsionControlResponse!" );
                    (void)Network::NetworkService::Loopback( msg );

                    // PENDING: Count success
                }
                else
                {
                    // PENDING: Count failure
                }
            }
        }
    }


    void PropulsionOutputController::SendNextStatusMessage( bool changed )
    {
        // Only send the message if we are the active or stand-down leader
        if ( LeadershipManager::IsLeading( AVX3Types::Group::PropulsionLine ) )
        {
        const bool engineInLocal = EngineStateManager::EngineInLocal();
        const bool engineStartAllowed = !EngineStateManager::EngineStartInhibitedFaultIsPresent();

        const bool shiftInhibitPin = !GearboxManager::CheckExternalShiftInhibitsOk();
        // PENDING: Check the AuxiliaryShiftInhibit too here?
        // AFAICT the ShiftIsInhibited field of PropulsionLineStatus isn't actually used anywhere!
        const bool shiftIsInhibited = GearboxManager::ShiftInhibited( GearboxState::Unknown );

        const auto mode = Mode();
        const auto& outputController = PowertrainOutput::Controller();
        const bool manualShaftBrakeIsEngaged = ( ( PropulsionControlParameters::ShaftBrakeConfiguration() == HamJet::Types::HJTypes::ShaftBrakeConfiguration::Manual ) &&
                                                ShaftBrakeManager::IsShaftBrakeActive() );
        const auto remoteGearboxControlStatus = [&]() -> AVX3Types::GearboxControlStatus
        {
            if ( manualShaftBrakeIsEngaged )
            {
                return AVX3Types::GearboxControlStatus::ShaftBrakeEngaged;
            }
                else if ( mode != AVX3Types::PropulsionLineMode::Remote )
            {
                return AVX3Types::GearboxControlStatus::NotInRemote;
            }
            else if ( !PropulsionControlParameters::RemoteGearboxControlAvailableWhileEngineInLocal() &&
                      engineInLocal )
            {
                return AVX3Types::GearboxControlStatus::EngineInLocal;
            }
            else if ( !PropulsionControlParameters::AllowShaftEngagementControlInGeneration() &&
                      ( ( outputController.PowerMode() == AVX3Types::PropulsionLinePowerMode::Generation ) ||
                        ( outputController.PowerMode() == AVX3Types::PropulsionLinePowerMode::EngagingGeneration ) ) )
            {
                return AVX3Types::GearboxControlStatus::NotInDieselMode;
            }
                // #9786: FiFi has higher priority than Boost Jet / Auto Engagement. Check FiFi first.
                else if ( FFSController::GearboxControlIsProhibited() )
                {
                    // NOTE that we lock the Gearbox in N when FFS is Active (and not in Shared Engine Mode) or in Pump Station Mode
                    return AVX3Types::GearboxControlStatus::ProhibitedByFiFi;
                }
                else if ( ( _gearboxAutoEngagement != Discrete::NotFitted ) &&
                          ( _gearboxAutoEngagement != Discrete::On ) )
                {
                    return AVX3Types::GearboxControlStatus::AutoEngageDisabled;
                }
            else
            {
                return outputController.ShaftEngagementControlStatus( AVX3Types::PropulsionLineMode::Remote );
            }
        }();

        const bool backupGearboxControlAllowedByEngine = ( !engineInLocal ||
                                                           PropulsionControlParameters::BackupGearboxControlAvailableWhileEngineInLocal() );

        const bool backupGearboxControlAvailableByOutputController =
            ( outputController.ShaftEngagementControlStatus( AVX3Types::PropulsionLineMode::Backup ) == AVX3Types::GearboxControlStatus::Available );

        const bool backupGearboxControlAvailable = ( mode == AVX3Types::PropulsionLineMode::Backup &&
                                                     // Disable gearbox control when emergency disengage is continuous #9600
                                                     !EmergencyDisengageMonitor::IsDisengageContinuous() &&
                                                     backupGearboxControlAllowedByEngine &&
                                                     backupGearboxControlAvailableByOutputController &&
                                                     !manualShaftBrakeIsEngaged );

        const bool localGearboxControlAllowedByEngine = ( !engineInLocal ||
                                                      PropulsionControlParameters::LocalGearboxControlAvailableWhileEngineInLocal() );

        const bool localGearboxControlAvailableByOutputController =
            ( outputController.ShaftEngagementControlStatus( AVX3Types::PropulsionLineMode::Local ) == AVX3Types::GearboxControlStatus::Available );

        const bool localGearboxControlAvailable = ( mode == AVX3Types::PropulsionLineMode::Local &&
                                                    // Disable gearbox control when emergency disengage is continuous #9600
                                                    !EmergencyDisengageMonitor::IsDisengageContinuous() &&
                                                    localGearboxControlAllowedByEngine &&
                                                    localGearboxControlAvailableByOutputController &&
                                                    !manualShaftBrakeIsEngaged );

        // PENDING: FP Merge: FPH currently requires that we use ECU-based Engine State here.
        // JETlink uses this for both Engine State AND Shift Inhibit determination. It interprets 'Not Fitted' as 'Running' for the sake of
        // Shift Inhibit determination.
        const auto engineState = []()
        {
            switch ( EngineStateManager::ECUBasedEngineState() )
            {
            case EngineStateManager::EngineState::IsRunning:
                return Discrete::On;
            case EngineStateManager::EngineState::IsStopped:
                return Discrete::Off;
            case EngineStateManager::EngineState::NotFitted:
                return Discrete::NotFitted;
            case EngineStateManager::EngineState::Error:
            default:
                return Discrete::Error;
            }
        }();

            auto [nextMode, nextDPPriority] = PropulsionLineModeSTM::NextMode( IsRemoteThrottleAtIdle() );

            // We need to detect changes here so we can send within 100ms of when an event starts, or when we switch from one DP mode to another.
            // The TimeIntervalCoarse internal to the Event only has a resolution of 1s so we can rely on the subsequent slow rate sends to keep
            // the countdown correct.
            static ChangeDetector2<AVX3Types::PropulsionLineEvent, DirectPropulsionControlPriority> changeDetector;
            const auto upcomingEvent = outputController.UpcomingEvent();
            const auto directControlPriority = DPPriority();
            changeDetector.DetectChange( changed, upcomingEvent.Event, directControlPriority );

            AVX3Protocol::PropulsionLineStatus statusMessage( mode,
                                                              EmergencyDisengageMonitor::IsEmergencyDisengageActive(),
                                                              InterlockOverrideMonitor::IsInterlockOverrideActive(),
                                                              JetSetupMaster::JetSetupInProgress(),
                                                              engineInLocal,
                                                              ( remoteGearboxControlStatus == AVX3Types::GearboxControlStatus::Available ),
                                                              backupGearboxControlAvailable,
                                                              localGearboxControlAvailable,
                                                              // As it is dictated by our Leader, so shall it be for all our followers...
                                                              Indicator::IndicationIsEnabled(),
                                                              remoteGearboxControlStatus,
                                                              engineStartAllowed, shiftInhibitPin, shiftIsInhibited,
                                                              Context::PropulsionLineLocation(),
                                                              outputController.PowerMode(),
                                                              outputController.DieselIsAvailable(),
                                                              outputController.ElectricIsAvailable(),
                                                              outputController.GenerationIsAvailable(),
                                                              outputController.BoostIsAvailable(),
                                                              outputController.PowerModeIsLocked(),
                                                              engineState,
                                                              outputController.ZeroThrustElectricStopIsActive(),
                                                              upcomingEvent.Event,
                                                              upcomingEvent.Countdown,
                                                              _powertrainControllerGearboxInterlockForcedNeutral,
                                                              outputController.ElectricMachineIsInLocal(),
                                                              ShaftBrakeManager::ShaftBrakeStatus(),
                                                              directControlPriority,
                                                              EmergencyDisengageMonitor::EmergencyDisengageIsInProgress(),
                                                              nextMode,
                                                              nextDPPriority,
                                                              outputController.PowerLimitIsActive() );

            if ( bool sent = _statusSender.Send( &statusMessage, changed );
                 sent || changed )
            {
                // Update from our Local Source so that when we're Active we don't treat this Source as Non-Functional...
                // ... but only on send OR on change
                static_assert( Network::NetworkService::LoopbackIsSupported( AVX3Protocol::PGNPropulsionLineStatus,
                                                                             AVX3Protocol::PropulsionLineStatus::MaxEncodedSize ),
                               "Loopback not supported for PropulsionLineStatus!" );
                ( void )Network::NetworkService::Loopback( statusMessage );
            }
        }
        else
        {
            // We're not an Active or StandDown leader
            // Don't send PropulsionLineStatus
        }
    }

    void PropulsionOutputController::SendHybridModeLimits()
    {
        if ( LeadershipManager::IsLeading( AVX3Types::Group::PropulsionLine ) &&
             Utilities::ElectricMachineOutputIsFitted( PropulsionControlParameters::PropulsionType() ) )
        {
            // This message is required by the EHDU interface to display transition limits on the gauge. Currently
            // the EHDU is only available for vessels with an electric machine fitted (series, parallel, electric-only).
            AVX3Protocol::HybridModeLimits message;
            message.MaximumElectricRPM = HJTypes::RPM::NotFitted;
            message.MaximumDieselRPM = HJTypes::RPM::NotFitted;
            message.MaximumGenerationRPM = HJTypes::RPM::NotFitted;
            message.MaximumBoostRPM = HJTypes::RPM::NotFitted;
            message.MaximumGenerationPowerRPM = HJTypes::RPMUnipolarCoarse::NotFitted;

            PowertrainOutput::Controller().UpdateHybridPowerModeLimits( message.MaximumElectricRPM,
                                                                        message.MaximumDieselRPM,
                                                                        message.MaximumGenerationRPM,
                                                                        message.MaximumBoostRPM,
                                                                        message.MaximumGenerationPowerRPM );
            NetworkService::Send( &message );
        }
    }

    void PropulsionOutputController::SendPowertrainLimits()
    {
        if ( LeadershipManager::IsLeading( AVX3Types::Group::PropulsionLine ) &&
             Utilities::ElectricMachineOutputIsFitted( PropulsionControlParameters::PropulsionType() ) )
        {
            AVX3Protocol::PowertrainLimits message;
            message.IdleRPM = PowertrainOutput::Controller().IdleRPM( _idleThrottleOutput ).Value;
            message.MaximumRPM = PropulsionControlParameters::MaximumRPM().Value;

            NetworkService::Send( &message );
        }
    }

    void PropulsionOutputController::UpdateOutputs( bool isOnPeriodic )
    {
        // Only update the Outputs if we are Operational
        // We only want to actually send the PropulsionLineOutput if we are leader, but we still need to keep track of everything
        // even if we're in Standby - some of the other methods use member variables that are set in this method
        if ( OperatingConditionManager::IsOperational() )
        {
            const bool wasInBackflush = ( _shaftEngagementOutput == GearboxState::Backflush );

            AVX3Types::PropulsionLineMode mode = Mode();
            switch ( mode )
            {
            case AVX3Types::PropulsionLineMode::ThrottleShutdown:
                UpdateOutputsFromThrottleShutdown();
                break;
            case AVX3Types::PropulsionLineMode::Local:
                UpdateOutputsFromLocal();
                break;
            case AVX3Types::PropulsionLineMode::Backup:
                UpdateOutputsFromBackup();
                break;
            case AVX3Types::PropulsionLineMode::Remote:
                UpdateOutputsFromRemote();
                break;
            case AVX3Types::PropulsionLineMode::Direct:
                UpdateOutputsFromDirect();
                break;
            case AVX3Types::PropulsionLineMode::Initial:
            case AVX3Types::PropulsionLineMode::Unknown:
            default:
                // Keep the last control source's Outputs
                break;
            }

            uint32_t currentTime = HamJet::RTE::Timing::SystemTick::GetTickCount();
            // Note that we capture _lastValidThrottleOutput BEFORE applying the maximum safe throttle limits
            // and any limit from the Powertrain Output's OutputController, so it's more like a "last valid allocated throttle demand".
            ApplyGracePeriod( currentTime, _UnknownOutputGracePeriod,
                              _throttleOutput.Ideal.Value, _shaftSpeedOutput.Ideal.Value,
                              _lastValidThrottleOutput.Value, _lastValidShaftSpeedOutput.Value,
                              _lastValidThrottleTime, _lastValidShaftSpeedTime,
                              _lastThrottleOutputWasValid, _lastShaftSpeedOutputWasValid );

            ApplyGracePeriod( currentTime, _UnknownOutputGracePeriod, _reverseOutput,
                              _lastValidReverseOutput, _lastValidReverseTime, _lastReverseOutputWasValid );

            ApplyGracePeriod( currentTime, _UnknownOutputGracePeriod, _steeringOutput,
                              _lastValidSteeringOutput, _lastValidSteeringTime, _lastSteeringOutputWasValid );

            if ( mode != AVX3Types::PropulsionLineMode::ThrottleShutdown )
            {
                if ( _forceNeutral )
                {
                    if ( _shaftEngagementOutput == GearboxState::Neutral )
                    {
                        // Stop forcing Neutral, either it was already being demanded or the relevant
                        // Controller has responded to our ForcedNeutral.
                        _forceNeutral = false;
                    }
                    else
                    {
                        // Keep forcing Neutral until the above happens.
                        // We don't want to send a non-Neutral Output, as if we're listening to a
                        // Demand system that doesn't yet know the latest Propulsion-Line Mode,
                        // it will align itself with the Output and lead to a race condition on the bus
                        // which can potentially cancel the Forced Neutral!
                        // http://hamctl/trac/ticket/5902
                        _shaftEngagementOutput = GearboxState::Neutral;
                    }
                }
            }
            if ( ShaftBrakeManager::DelayShaftEngagement() )
            {
                _shaftEngagementOutput = GearboxState::Neutral;
            }

            // Now reduce to what is safe - This must be done after DetermineReverseOutput (called in turn from
            // UpdateOutputsFrom[Remote, Backup, Local, Throttle Shutdown]) as Reverse Duct Clearing can affect the MaximumSafeThrottle.
            // NOTE that this needs to apply continuously when in Open-Loop Reverse control as in that case the MaximumSafeThrottle is determined
            // by the Reverse FEEDBACK only (there is no Output) - and that changes slowly when the Reverse Duct is being pulsed up/down.
            const bool applyCavitationProtection = ( ControlMethodIsThrustVector() == Discrete::On );
            // Throttle
            {
                // No limits are applied before here, so we can Clear here.
                _throttleOutput.ClearLimits();
                _incDecThrottleSetPoint.ClearLimits();

                {
                    const auto feedbackLimit = FeedbackManager::MaximumSafeThrottle( applyCavitationProtection, _idleThrottleOutput );
                    _throttleOutput.AddLimit( feedbackLimit );
                    _incDecThrottleSetPoint.AddLimit( JetMechanics::ToThrottleOutputDieselOnly( feedbackLimit ) );
                }
                {
                    const auto gearboxLimit = GearboxManager::MaximumSafeThrottle();
                    _throttleOutput.AddLimit( gearboxLimit );
                    _incDecThrottleSetPoint.AddLimit( JetMechanics::ToThrottleOutputDieselOnly( gearboxLimit ) );
                }
                {
                    const auto shaftBrakeLimit = ShaftBrakeManager::MaximumSafeThrottle();
                    _throttleOutput.AddLimit( shaftBrakeLimit );
                    _incDecThrottleSetPoint.AddLimit( JetMechanics::ToThrottleOutputDieselOnly( shaftBrakeLimit ) );
                }
                if ( EngineStateManager::EngineInLocal() )
                {
                    const auto unadjustedIdle = LinearThrottle{ PercentageUnipolar::Minimum };
                    _throttleOutput.AddLimit( unadjustedIdle );
                    _incDecThrottleSetPoint.AddLimit( JetMechanics::ToThrottleOutputDieselOnly( unadjustedIdle ) );
            }
            }
            // Shaft Speed
            {
                auto idleRPM = PropulsionControlParameters::IdleRPM();
                if ( const auto electricIdle = PropulsionControlParameters::IdleElectricRPM();
                     IsInRange( electricIdle ) && PowertrainOutput::Controller().IsInElectric() )
                {
                    idleRPM = electricIdle;
                }

                // No limits are applied before here, so we can Clear here.
                _shaftSpeedOutput.ClearLimits();
                _shaftSpeedOutput.AddLimit( FeedbackManager::MaximumSafeRPM( applyCavitationProtection, JetShaftRPM{ idleRPM } ) );
                _shaftSpeedOutput.AddLimit( GearboxManager::MaximumSafeRPM() );
                _shaftSpeedOutput.AddLimit( ShaftBrakeManager::MaximumSafeRPM() );

                // We don't do Inc/Dec Shaft Speed control, so we don't need to update the incDecThrottleSetPoint limits here
            }

            // This method is called twice per 100ms - once on a periodic tick
            // and once when a RemotePropulsionDemand message arrives.
            // The OutputController can deal with this for us as long as we let it know.
            PowertrainOutput::Update( _throttleOutput, _shaftSpeedOutput, Mode(), _shaftEngagementOutput, IsAtZeroThrust(), isOnPeriodic );

            if ( isOnPeriodic &&
                 LeadershipManager::IsLeading( AVX3Types::Group::PropulsionLine ) &&
                 MembershipManager::IsOverridden() )
            {
                auto details = PowertrainOutput::Controller().ThrottleControllerDetails();
                // We don't need a rate limited sender, this should be on a fixed rate at 100ms (and only when overridden)
                if ( details.has_value() )
                {
                    NetworkService::Send( &(details.value()) );
                }
            }

            // Update the throttle output to whatever the Powertrain Output's OutputController actually used. This is
            // the linear throttle output, not the diesel-engine physical throttle, but may have been limited
            // due to a transition or the limitations of the current power mode.
            // Any limits passed in will have also already been honoured.
            // Note that any limits internal to the Powertrain Output's OutputController are not being applied to the Inc/Dec Setpoint:
            // the Inc/Dec Setpoint is already limited to the Diesel-Only scale, and we only use it in Diesel Only.
            // There should be no Transitions occurring in Backup that require a throttle limit, but if there are the limit
            // will still be applied, it will just be temporary and not "sticky" like the Limits applied in the PropulsionOutputController.
            _finalThrottleOutput = PowertrainOutput::Controller().ThrottleOutput();

            if ( PowertrainOutput::Controller().IsForcingNeutral() )
            {
                // This must be done here rather than in MonitorExpiries like the other Force Neutral triggers,
                // so that even if this is transient it is still registered by this class.
                _shaftEngagementOutput = GearboxState::Neutral;
                _forceNeutral = true;
            }

            // PENDING: All the other reasons we might want a PTO/PTI clutch (not for the Electric Machine) will fit somewhere here
            // Note that "Not Fitted" means "Fail-Set" to the Gearbox Manager. To not write anything at all to the Outputs, the Output
            // Function itself can simply be Not Fitted.
            _auxiliaryClutchOutput = PowertrainOutput::Controller().AuxiliaryClutchOutput().value_or( Discrete::NotFitted );

            // If we're disengaging backflush, need to tell the state-machine about this
            // so that the throttle is forced low to allow the shift. We only need to do this ONCE as we don't want to constantly
            // request throttle shutdown / force throttle idle.
            if ( wasInBackflush &&
                 _shaftEngagementOutput != GearboxState::Backflush &&
                  GearboxManager::Gear() == GearboxState::Backflush )
            {
                _propulsionLineModeSTM.GearDisengagedAtSpeed();
            }
        }
        else
        {
            // Do nothing, we're not Operational
        }
    }

    void PropulsionOutputController::UpdateOutputsFromRemote()
    {
        if ( _premoteDemandController != nullptr )
        {
            if ( PropulsionLineLocation location = Context::PropulsionLineLocation();
                 System::PropulsionLineMap::Index( location ) >= 0 )
            {
                const auto controlMethodIsThrustVector = ControlMethodIsThrustVector();

                // Determine what Ramps to apply (if any) - assume NONE...
                bool applySteeringRamp = false;
                bool applyReverseRamp = false;
                bool applyThrottleRamp = false;
                if ( controlMethodIsThrustVector == Discrete::Off )
                {
                    // Known to be good and is 'Direct Surface'
                    applySteeringRamp = _premoteDemandController->RemoteApplySteeringRamp( location ).Value( false );
                    applyReverseRamp = _premoteDemandController->RemoteApplyReverseRamp( location ).Value( false );
                    applyThrottleRamp = _premoteDemandController->RemoteApplyThrottleRamp( location ).Value( false );
                }
                else if ( controlMethodIsThrustVector == Discrete::On )
                {
                    // Full vector ramp is not yet available, pending BT merge.
                    // For FiFi, vector ramp is used to do throttle ramp under vector control.
                    // This can be removed with BT merge.
                    applyThrottleRamp = _premoteDemandController->RemoteApplyVectorThrottleRamp( location ).Value( false );
                }
                else
                {
                    // What to do?
                }

                // Gearbox and Minimum Throttle are common to BOTH Vectored and SRT...
                // NOTE that if we lose the Demand from the Remote Controller (e.g. a Network Storm is going on; OR we have lost the VCUs altogether)
                // we just stay at whatever output state we were already at. The physical output also doesn't change (and never has).
                GearboxState remoteGearboxDemand = _premoteDemandController->RemoteGearboxDemand( location ).Value( _shaftEngagementOutput );

                if ( _propulsionLineModeSTM.GetState() == PropulsionLineModeSTM::State::RemoteWaitForDemandsChange )
                {
                    if ( _forceNeutral )
                    {
                        // If forcing neutral, the Propulsion Controller is demanding neutral and Remote will catch up.
                        // This should not be treated as a change from Remote. In this case, we move the recorded state to Neutral.
                        //
                        // We will check for a gearbox demand change again when Remote has caught up.
                        _gearboxDemandWhenEnteredRemote = GearboxState::Neutral;
                    }
                    else if ( remoteGearboxDemand != _gearboxDemandWhenEnteredRemote )
                    {
                        _propulsionLineModeSTM.RemoteDemandChanged();
                    }
                    else
                    {
                        // Do nothing
                    }

                    // Check if SRT demands have changed since entered Remote
                    static const auto throttleChangeThreshold = PercentageUnipolar::FromConstant( 5 );
                    static const auto steeringReverseChangeThreshold = PercentageBipolar::FromConstant( 5 );
                    // NOTE: Changing from/to OOR is considered a valid change.
                    if ( !IsWithinToleranceOrEqualOutOfRange( _premoteDemandController->RemoteThrottleDemand( location ).Value( PercentageUnipolar::Error ),
                                                              _throttleDemandWhenEnteredRemote,
                                                              throttleChangeThreshold ) ||
                         !IsWithinToleranceOrEqualOutOfRange( _premoteDemandController->RemoteSteeringDemand( location ).Value( PercentageBipolar::Error ),
                                                              _steeringDemandWhenEnteredRemote,
                                                              steeringReverseChangeThreshold ) ||
                         !IsWithinToleranceOrEqualOutOfRange( _premoteDemandController->RemoteReverseDemand( location ).Value( PercentageBipolar::Error ),
                                                              _reverseDemandWhenEnteredRemote,
                                                              steeringReverseChangeThreshold ) )
                    {
                        _propulsionLineModeSTM.RemoteDemandChanged();
                    }
                }

                // Determine actual Outputs and the Minimum Throttle...
                PercentageUnipolar steering = PercentageUnipolar::Unknown;
                PercentageUnipolar reverse = PercentageUnipolar::Unknown;
                Unlimited<LinearThrottle> throttle{ LinearThrottle{ PercentageUnipolar::Unknown } };
                Unlimited<JetShaftRPM> shaftSpeed{ JetShaftRPM{ RPM::Unknown } };
                bool throttleIsInternallyOverridden = false;
                PercentageUnipolar minThrottle = DetermineRemoteOutputs( steering, reverse, throttle, shaftSpeed,
                                                                         throttleIsInternallyOverridden,
                                                                           applySteeringRamp, applyReverseRamp, applyThrottleRamp,
                                                                         _finalThrottleOutput,
                                                                         remoteGearboxDemand, controlMethodIsThrustVector );

                if ( _propulsionLineModeSTM.GetState() == PropulsionLineModeSTM::State::RemoteFollowingDemands )
                {
                // Store for sending at the next Control Sync...
                _steeringOutput = steering;
                _reverseOutput = reverse;
                _throttleOutput.Ideal = throttle;
                    _idleThrottleOutput.Value = minThrottle;
                _shaftSpeedOutput.Ideal = shaftSpeed;
                    _shaftEngagementOutput = remoteGearboxDemand;
                    _lastShaftEngagementDemand = remoteGearboxDemand;

                // Steering Open-Loop Inc/Dec
                if ( _remoteBackupControlIsActive && ( PercentageUnipolar::NotFitted == steering ) )
                {
                    // Open-Loop Steering Inc/Dec while in Vessel Backup
                    _steeringOpenLoopIncDecOutput.SetValue( _premoteDemandController->BackupSteeringDemand( location ).Value( IncDec::None ) );
                }
                else
                {
                    _steeringOpenLoopIncDecOutput.SetValue( IncDec::None );
                }
                // Reverse Open-Loop Inc/Dec
                if ( _remoteBackupControlIsActive && ( PercentageUnipolar::NotFitted == reverse ) )
                {
                    // Open-Loop Reverse Inc/Dec while in Vessel Backup
                    _reverseOpenLoopIncDecOutput.SetValue( _premoteDemandController->BackupReverseDemand( location ).Value( IncDec::None ) );
                }
                else
                {
                    _reverseOpenLoopIncDecOutput.SetValue( IncDec::None );
                }
                // Throttle Inc/Dec
                if ( _remoteBackupControlIsActive )
                {
                    _throttleIncrementOutput = _premoteDemandController->BackupThrottleIncrementDemand( location ).Equals( Discrete::On );
                    _throttleDecrementOutput = _premoteDemandController->BackupThrottleDecrementDemand( location ).Equals( Discrete::On );
                }
                else
                {
                    _throttleIncrementOutput = false;
                    _throttleDecrementOutput = false;
                }

                // Retain the same Output on entry to Backup/Local so we don't have any change in RPM.
                // If we need to Force Engine Idle On Entry To Backup Or Local, we'll handle that when the Mode changes.
                _incDecThrottleSetPoint.Ideal = JetMechanics::ToThrottleOutputDieselOnly( throttle );

                if ( IsInRange( throttle ) && !ThrottleIsIdle( throttle, minThrottle ) )
                {
                    // It looks like somebody has regained control of the boat (in Remote and Throttle not at Idle)
                    // NOTE that this must be the inverse of the check for exiting Throttle Shutdown.
                    // That check (in UpdateOutputsFromThrottleShutdown()) is "<=", so this must be ">".
                        _forceNeutralDelayTimer.Stop();
                }
            }
                else
                {
                    // In Remote Wait For Demands Change state.
                    // Force throttle to the adjusted idle except when it is being overridden internally in the Propulsion Controller.
                    _throttleOutput.Ideal = throttleIsInternallyOverridden
                                            ? throttle
                                            : LinearThrottle( _forceToIdleThrottleRamp.Update( _finalThrottleOutput.Value, minThrottle, applyThrottleRamp ) );
                    _idleThrottleOutput.Value = minThrottle;

                    // We don't want force neutral to be treated as a change from Remote. The gear demand change is actually from the Propulsion Controller.
                    // However, we want the gear change to stick. Update shaft engagement output here.
                    _shaftEngagementOutput = remoteGearboxDemand;
                    _lastShaftEngagementDemand = remoteGearboxDemand;
        }
            }
        }
        else
        {
            // Do nothing
        }
    }

    void PropulsionOutputController::UpdateOutputsFromDirect()
    {
        const auto* pdpController = ActiveDPInterface();

        if ( pdpController != nullptr )
        {
            if ( System::PropulsionLineMap::Index( Context::PropulsionLineLocation() ) >= 0 )
            {
                // Our location is valid
                PercentageUnipolar steering = PercentageUnipolar::Unknown;
                PercentageUnipolar reverse = PercentageUnipolar::Unknown;
                Unlimited<LinearThrottle> throttle{ LinearThrottle{ PercentageUnipolar::Unknown } };
                Unlimited<JetShaftRPM> shaftSpeed{ JetShaftRPM{ RPM::Unknown } };

                // Determine actual Outputs and the Minimum Throttle...
                PercentageLowShorter minThrottle = DetermineDirectOutputs( *pdpController,
                                                                           steering, reverse, throttle, shaftSpeed,
                                                                           _finalThrottleOutput,
                                                                           _shaftEngagementOutput );
                // Store for sending at the next Control Sync...
                // NOTE that if we have bad Demand Inputs from the DPI we should have already bunged out from 'Direct' Mode.
                // So `steering` and `reverse` should never be 'Unknown' - and that causes Jet Control Fault Alarms - which adds a LOT of noise.
                _steeringOutput = steering;
                _reverseOutput = reverse;
                _throttleOutput.Ideal = throttle;
                _idleThrottleOutput.Value = Convert::TypeTo<PercentageUnipolar>( minThrottle );
                _shaftSpeedOutput.Ideal = shaftSpeed;

                // Retain the same Output on entry to Backup/Local so we don't have any change in RPM.
                // If we need to Force Engine Idle On Entry To Backup Or Local, we'll handle that when the Mode changes.
                _incDecThrottleSetPoint.Ideal = JetMechanics::ToThrottleOutputDieselOnly( throttle );

            }
        }
        else
        {
            // Do nothing
        }
    }

    void PropulsionOutputController::UpdateOutputsFromBackup()
    {
        _shaftSpeedOutput.Ideal = JetShaftRPM{ RPM::NotFitted };

        if ( _pbackupDemandController != nullptr )
        {
            auto steeringIncDec = _pbackupDemandController->BackupSteeringIncDecDemand().Value( IncDec::None );
            auto reverseIncDec = _pbackupDemandController->BackupReverseIncDecDemand().Value( IncDec::None );
            auto throttleIncDec = _pbackupDemandController->BackupThrottleIncDecDemand().Value( IncDec::Invalid );
            auto gearbox = _pbackupDemandController->BackupGearboxDemand().Value( GearboxState::Unknown );
            auto incDecThrottleIncrement = _pbackupDemandController->BackupThrottleIncrementDemand().Value( Discrete::Error );
            auto incDecThrottleDecrement = _pbackupDemandController->BackupThrottleDecrementDemand().Value( Discrete::Error );

            SetOutputsFromIncDec( steeringIncDec, reverseIncDec, throttleIncDec,
                                  incDecThrottleIncrement, incDecThrottleDecrement,
                                  FeedbackManager::ForceSteeringOpenLoopControlInBackup(), FeedbackManager::ForceReverseOpenLoopControlInBackup(),
                                  PowertrainOutput::Controller().ShouldForceIncDecIdle() );
            _shaftEngagementOutput = gearbox;
            _lastShaftEngagementDemand = gearbox;
        }
        else
        {
            // Do nothing
        }
    }

    void PropulsionOutputController::UpdateOutputsFromLocal()
    {
        _shaftSpeedOutput.Ideal = JetShaftRPM{ RPM::NotFitted };

        if ( _plocalDemandController != nullptr )
        {
            auto steeringIncDec = _plocalDemandController->LocalSteeringIncDecDemand().Value( IncDec::None );
            auto reverseIncDec = _plocalDemandController->LocalReverseIncDecDemand().Value( IncDec::None );
            auto throttleIncDec = _plocalDemandController->LocalThrottleIncDecDemand().Value( IncDec::Invalid );
            auto gearbox = _plocalDemandController->LocalGearboxDemand().Value( GearboxState::Unknown );
            auto incDecThrottleIncrement = _plocalDemandController->LocalThrottleIncrementDemand().Value( Discrete::Error );
            auto incDecThrottleDecrement = _plocalDemandController->LocalThrottleDecrementDemand().Value( Discrete::Error );

            SetOutputsFromIncDec( steeringIncDec, reverseIncDec, throttleIncDec,
                                  incDecThrottleIncrement, incDecThrottleDecrement,
                                  // ALWAYS Force Open-Loop for Local...
                                  true, true,
                                  PowertrainOutput::Controller().ShouldForceIncDecIdle() );
            _shaftEngagementOutput = gearbox;
            _lastShaftEngagementDemand = gearbox;
        }
        else
        {
            // Do nothing
        }
    }

    void PropulsionOutputController::UpdateOutputsFromThrottleShutdown()
    {
        _shaftSpeedOutput.Ideal = JetShaftRPM{ RPM::NotFitted };
        // We ramp throttle to minimum only if there's no emergency disengage active OR this wasn't caused by a Gear disengage at speed.
        // Don't worry about clearing the ramp, it will be re-set by the new control source once throttle shutdown is exited.
        // Whether this ramp is maintained after exiting ThrottleShutdown is up to the new Mode.
        // The "Ramp to Idle on Throttle Shutdown" state is managed by the `PropulsionLineModeSTM` itself and automagically clears when
        // we leave Throttle Shutdown.
        bool applyThrottleRamp = _propulsionLineModeSTM.ThrottleShutdownRampsToIdle();
        auto lastThrottleOutput = _finalThrottleOutput;
        // If instructed to, ramp the Throttle from what we are currently outputting...
        _throttleOutput.Ideal = LinearThrottle{ _forceToIdleThrottleRamp.Update( lastThrottleOutput.Value, PercentageUnipolar::Minimum, applyThrottleRamp ) };
        // Keep the Inc/Dec throttle in lock step so that if Backup/Local is entered during the ramp, it will stop at the latest point the ramp
        _incDecThrottleSetPoint.Ideal = JetMechanics::ToThrottleOutputDieselOnly( _throttleOutput.Ideal );
        _idleThrottleOutput.Value = PercentageUnipolar::Minimum;

        // Turn off Increment and toggle the Decrement Output so that we do our best to put the engine into idle.
        // Note this will have no effect if the Increment/Decrement Throttle is set as Secondary,
        // as the Throttle Manager will have switched back to Primary.
        // It will only have an effect in the case of an external operator controlled switch.
        // The rate isn't super important so just toggle every call (expected around 100ms)
        //
        _throttleIncrementOutput = false;
        _throttleDecrementOutput = !_throttleDecrementOutput;

        // Turn off any Open-Loop control
        _steeringOpenLoopIncDecOutput.SetValue( IncDec::None );
        _reverseOpenLoopIncDecOutput.SetValue( IncDec::None );

        // In Throttle shutdown we are not following the gearbox demand,
        // hence we set the last shaft engagement demand to the Output.
        //      : #9905 (http://hamctl/trac/ticket/9905)
        _lastShaftEngagementDemand = _shaftEngagementOutput;

        // Gearbox Output remains exactly where it is!

        // Check if we can EXIT from Throttle Shutdown INTO Remote...
        // This bit is just to read the current Throttle Demand coming from the Remote System & work out what the current 'minimum' Demand is...
        Unlimited<LinearThrottle> throttle{ LinearThrottle{ PercentageUnipolar::Unknown } };
        PercentageUnipolar steering = PercentageUnipolar::Unknown;
        PercentageUnipolar reverse = PercentageUnipolar::Unknown;
        Unlimited<JetShaftRPM> shaftSpeed{ JetShaftRPM{ RPM::Unknown } };
        bool throttleIsInternallyOverridden = false;
        PercentageUnipolar minThrottle = DetermineRemoteOutputs( steering, reverse, throttle, shaftSpeed,
                                                                 throttleIsInternallyOverridden, false, false, false,
                                                                   lastThrottleOutput,
                                                                   GearboxState::Unknown, ControlMethodIsThrustVector() );

        if ( const auto state = _propulsionLineModeSTM.GetState();
             state == PropulsionLineModeSTM::State::ThrottleShutdownForceIdle )
        {
            if ( PropulsionControlParameters::AllowRemoteJetControlDuringThrottleShutdown() )
            {
                _steeringOutput = steering;
                _reverseOutput = reverse;
            }
            // else, leave Steering & Reverse outputs exactly where they are!
        }
        // Note that AllowRemoteJetControlDuringThrottleShutdown does NOT apply to Force Zero Thrust state!
        else if ( state == PropulsionLineModeSTM::State::ThrottleShutdownForceZeroThrust )
        {
            _steeringOutput = _steeringTable.Get( Zero<PercentageBipolar> );
            _reverseOutput = ( PropulsionOutputController::ReverseClearingIsEnabled() ) ? _reverseCutTable.Get( Zero<PercentageBipolar> )
                                                                                        : _reverseTable.Get( Zero<PercentageBipolar> );
        }
        else
        {
            _DEBUG_ASSERT_INFO_( false, "UpdateOutputsFromThrottleShutdown: unhandled state!");
            // Leave Steering & Reverse outputs exactly where they are!
        }

        // Now compare the Remote Demand (`throttle`) to the minimum Demand possible...
        if ( IsInRange( throttle ) && IsInRange( minThrottle ) && ThrottleIsIdle( throttle, minThrottle ) )
        {
            // Throttle is considered to be "At Idle", and we can exit Throttle Shutdown
            _propulsionLineModeSTM.RemoteThrottleAtIdle();
        }
    }

    PercentageUnipolar PropulsionOutputController::DetermineRemoteOutputs( PercentageUnipolar& steering,
                                                                             PercentageUnipolar& reverse,
                                                                             Unlimited<LinearThrottle>& throttle,
                                                                             Unlimited<JetShaftRPM>& shaftSpeed,
                                                                           bool& throttleIsInternallyOverridden,
                                                                             bool applySteeringRamp, bool applyReverseRamp,
                                                                             bool applyThrottleRamp,
                                                                             Unlimited<LinearThrottle> lastThrottleOutput,
                                                                             GearboxState requestedGearboxState,
                                                                             const Discrete controlMethodIsThrustVector )
    {
        // NOTE: This function must have NO SIDE EFFECTS!!! DO NOT set any of the static Output values in here!!!
        // This is called by both `UpdateOutputsFromRemote()` and `UpdateOutputsFromThrottleShutdown()` and should only do as the function name
        // suggests - it should only DETERMINE the Remote Outputs and not actually set them...
        // with the exception of what's needed to filter the edges of Inc Dec demands.

        // Default to 'Unknown' for Minimum Throttle
        LinearThrottle minThrottle{ PercentageUnipolar::Unknown };
        PropulsionLineLocation location = Context::PropulsionLineLocation();

        // Start with these 'Unknown' - NOTE that we can legitimately receive 'Not Fitted' values so DO NOT default to that...
        PercentageBipolar steeringDemand = PercentageBipolar::Unknown;
        PercentageBipolar reverseDemand = PercentageBipolar::Unknown;

        if ( (_premoteDemandController != nullptr) && (System::PropulsionLineMap::Index( location ) >= 0) )
        {
            bool clearReverseImmediately = false;

            // Only add the drive idle jack when the Gearbox is in Drive
            LinearThrottle driveIdleJack = ( ( GearboxManager::Gear() == GearboxState::Drive) &&
                                                          ( requestedGearboxState == GearboxState::Drive ) &&
                                                          ( IsInRange( PropulsionControlParameters::RemoteDriveIdleThrottleJack() ) ) )
                                                                ? PropulsionControlParameters::RemoteDriveIdleThrottleJack()
                                                                : LinearThrottle{ PercentageUnipolar::NominalMinimum };
            // We are following a Remote Demand Controller, and our location is valid...
            minThrottle = LinearThrottle{ _premoteDemandController->RemoteMinimumThrottle().Value( minThrottle.Value ) };

            if ( controlMethodIsThrustVector == Discrete::On )
            {
                auto fifiThrottleOverride = FFSController::ThrottleDemandOverride( applyThrottleRamp, lastThrottleOutput.Value, minThrottle.Value );
                if ( fifiThrottleOverride.has_value() )
                {
                    // Note that this doesn't overrides the throttle. It only sets the minimum throttle.
                    minThrottle.Value = fifiThrottleOverride.value();
                }

                if ( HJTypes::Utilities::IsBoostRole( Context::JetRole() ) )
                {
                    // Boost Jets are not supported in ThrustVector modes
                    // Treat it as if it is in direct method and only set the SRT values.
                    //
                    // Note that in the case of a steerable boost jet, we still send NotFitted as a steering output.
                    // This has the effect of maintaining the steering position.
                    steering = PercentageUnipolar::NotFitted;
                    reverse = PercentageUnipolar::NotFitted;
                    // We use minThrottle here, as that carries any alterations from the VesselController or the FFSController,
                    // but we don't apply any ThrottleJacks.
                    throttle = minThrottle;
                }
                else
                {
                // NOTE: This path is impossible if we're in Vessel Backup - the Control Method will be 'Direct Surface'
                auto xDemand = _premoteDemandController->RemoteXDemand( location ).Value( PercentageBipolar::Unknown );
                auto yDemand = _premoteDemandController->RemoteYDemand( location ).Value( PercentageBipolar::Unknown );
                JetShaftRPM minimumShaftSpeed{ RPM::Error };
                // If we don't set this value, we will ignore it:
                JetShaftRPM maximumShaftSpeed{ RPM::NotFitted };

                    // PENDING: WARNING! BUG! driveIdleJack is always applied in direct method for electric, but not always for vectored.
                    //                        Plus, applying the driveIdleJack in electric is conditional on the idle and maximum RPM parameters
                    //                        being set to NotFitted?!
                if ( PowertrainOutput::Controller().IsInElectric() &&
                     IsInRange( PropulsionControlParameters::IdleElectricRPM() ) &&
                     IsInRange( PropulsionControlParameters::MaximumElectricOnlyRPM() ) )
                {
                    maximumShaftSpeed = PropulsionControlParameters::MaximumElectricOnlyRPM();
                }
                else
                {
                    minThrottle = minThrottle + driveIdleJack;
                }

                    minimumShaftSpeed = PowertrainOutput::Controller().ThrottleOutputToShaftRPM( minThrottle );

                    JetModelManager::CartesianToSRT( xDemand, yDemand, minimumShaftSpeed.Value, steeringDemand, reverseDemand, shaftSpeed.Value );
                // The JetModelManager will return a shaftSpeed demand between the minimum given, and the UpperJetShaftSpeedLimit passed on Init.
                // In Electric, we may need to also limit it to the Maximum Electric Only RPM.
                //
                // It may very well be possible for the Electric Machine to run at a speed higher than the Parameter, so if we don't limit
                // it here it might be OK for the Electric Machine but could cause issues like hitting a total battery power limit, putting
                // more heat energy than designed into the cooling system, or increasing energy usage and causing the vessel to not meet its
                // electric-only performance requirements.
                //
                // Modifying the Jet Model to take the maximum RPM here rather than on Init would change the Thrust Envelopes, and we don't support
                // dynamically passing that back up the chain to the ACU. The best we can do is limit it after the fact, and make sure the
                // shape stays correct and the anti-windup can do its job using the Thrust Scaling Factor.
                //
                // This is why this must be done here and not later on in the Hybrid Output Controller, as the Thrust Scaling Factor is calculated
                // from this shaft speed.
                //
                // Not that this Limit is applied directly to the "Unlimited" value. The Limits we want to defer via Protected are the "post-demand"
                // safety limits, that occur based on potentially transient and loosely related system state (e.g. reverse duct, gearbox),
                // and not the standard operating limits that we use to create the demand in the first place.
                shaftSpeed.ApplyLimit( maximumShaftSpeed );
            }
            }
            // Default to 'Direct Surface' if we're valid but not 'Thrust Vector'
            else if ( controlMethodIsThrustVector == Discrete::Off )
            {
                // -- Throttle --
                // Consider Fi-Fi Throttle (Fixed or Pump Station) FIRST!!! Then go with our Remote demand...
                auto throttleDemand = FFSController::ThrottleDemandOverride( applyThrottleRamp, lastThrottleOutput.Value, minThrottle.Value );
                if ( !throttleDemand.has_value() )
                {
                    throttleDemand = _premoteDemandController->RemoteThrottleDemand( location ).Latched();
                }
                else
                {
                    // Throttle is being overridden internally in the Propulsion Controller
                    throttleIsInternallyOverridden = true;
                }

                if ( throttleDemand.has_value() && IsInRange( throttleDemand.value() ) && IsInRange( minThrottle ) )
                {
                    // The Throttle was originally calculated as the Input % of Minimum Throttle to 100 % (Nominal Max).
                    // We need to recalculate the Throttle Demand for our new "Minimum Throttle" with the Idle Jack added.
                    // This is so we don't get a dead-band at either end of the lever travel.
                    // First, recover the original Input %...
                    PercentageUnipolar originalInput = Convert::ScaleTo<PercentageUnipolar, PercentageUnipolar>
                                                                    ( throttleDemand.value(),
                                                                      minThrottle.Value, PercentageUnipolar::NominalMaximum,
                                                                      // Create an actual instance as '0u' can be misinterpreted as a 'bool' by
                                                                      // VisualStudio IntelliSense...
                                                                      PercentageUnipolar( PercentageUnipolar::NominalMinimum ),
                                                                      PercentageUnipolar( PercentageUnipolar::NominalMaximum ) );
                    // Now add our Idle Jack...
                    minThrottle = minThrottle + driveIdleJack;
                    // Now re-calculate the actual Demand...
                    throttle = LinearThrottle
                    {
                        Convert::ScaleToReducedRange<PercentageUnipolar>( originalInput, minThrottle.Value, PercentageUnipolar::NominalMaximum )
                    };
                }
                else if ( const auto throttleIncDec = _premoteDemandController->BackupThrottleDemand( location ).Latched();
                          throttleIncDec.has_value() )
                {
                    // PENDING - VesselBackup isn't supported in EHX yet.
                    // Assume for now that all power modes are available in Remote Backup
                    // However, for now the IncDec throttle is a Diesel-Only Throttle, so the maximum throttle
                    // in Remote Backup is the Maximum Diesel Only Throttle.
                    // Feed the Limit back into the Ideal value here, so that we stick to the Limit even after it is relaxed.
                    // PENDING: The Hybrid Output Controller Limits are not fed back into the Inc/Dec Throttle Set point, so transitions
                    // while in VesselBackup that require a limit will result in the throttle being limited, but only temporarily.
                    _incDecThrottleSetPoint.Ideal = StepIncDecThrottleDemand( _incDecThrottleSetPoint.Limited(),
                                                                              _throttleIncDec.Update( throttleIncDec.value() ) );
                    throttle = JetMechanics::ToThrottleOutputDiesel( _incDecThrottleSetPoint.Ideal );
                }
                else
                {
                    // Do nothing.
                }

                // -- Steering --
                // If we have received a Valid value, get that - otherwise leave `steeringDemand` unchanged...
                if ( steeringDemand = _premoteDemandController->RemoteSteeringDemand( location ).Value( steeringDemand );
                     IsInRange( steeringDemand ) )
                {
                    // Done...
                }
                // Remote backup could override the demand to NotFitted and do Inc-Dec control.
                // Check if we have valid remote backup demand for closed loop control.
                else if ( const auto steeringIncDec = _premoteDemandController->BackupSteeringDemand( location ).Latched();
                          steeringIncDec.has_value() && !_premoteDemandController->RemoteBackupSteeringInOpenLoop().Value( false ) )
                {
                        steering = _lastValidSteeringOutput;

                        // The Inc/Dec is based on the _current_ position
                        // If IncDec is None (None or no edge), demand will be NotFitted (OOR) and setting the steeringDemand will be skipped.
                        if ( auto demand = StepClosedLoopDemand( FeedbackManager::ControlSteeringFeedback(),
                                                                 _steeringIncDec.Update( steeringIncDec.value() ) );
                             IsInRange( demand ) )
                        {
                            steeringDemand = demand;
                        }
                        else
                        {
                        // Do nothing
                        }
                    }
                // No Value exists OR we received something that is out-of-range...
                else if ( PercentageBipolar::NotFitted == steeringDemand )
                {
                    // Either we have NO Steering Nozzle, OR We're in Steering Open Loop! In which case we cancel steering output and use Inc/Dec Output...
                    // NOTE: It is crucial that we use the Remote Demand Controller to decide Open/Closed Loop here and NOT ourselves (or the Jet) as
                    // we may be forced into Open-Loop by a problem with another Jet...
                    steering = PercentageUnipolar::NotFitted;
                    // Leave `steeringDemand` as Out-Of-Range to short-circuit call to DetermineSteeringOutput() below...
                }
                else
                {
                    // No valid demand OR Backup demand - 'steering' will stay exactly where it was...
                }


                // -- Reverse --
                // If we have received a Valid value, get that - otherwise leave `reverseDemand` unchanged...
                if ( reverseDemand = _premoteDemandController->RemoteReverseDemand( location ).Value( reverseDemand );
                     IsInRange( reverseDemand ) )
                {
                    // Done...
                }
                // Remote backup could override the demand to NotFitted and do Inc-Dec control.
                // Check if we have valid remote backup demand for closed loop control.
                else if ( const auto reverseIncDec = _premoteDemandController->BackupReverseDemand( location ).Latched();
                          reverseIncDec.has_value() && !_premoteDemandController->RemoteBackupReverseInOpenLoop().Value( false ) )
                {
                        reverse = _lastValidReverseOutput;

                        // The Inc/Dec is based on the _current_ position
                        // If IncDec is None (None or no edge), demand will be NotFitted (OOR) and setting the reverseDemand will be skipped.
                        if ( auto demand = StepClosedLoopDemand( FeedbackManager::ControlReverseFeedback(),
                                                                 _reverseIncDec.Update( reverseIncDec.value() ) );
                            IsInRange( demand ) )
                        {
                            reverseDemand = demand;
                            clearReverseImmediately = true;
                        }
                        else
                        {
                        // Do nothing
                        }
                    }
                // No Value exists OR we received something that is out-of-range...
                else if ( PercentageBipolar::NotFitted == reverseDemand )
                {
                    // Either we have NO Reverse Duct, OR We're in Reverse Open Loop! In which case we cancel reverse output and use Inc/Dec Output...
                    // NOTE: It is crucial that we use the Remote Demand Controller to decide Open/Closed Loop here and NOT ourselves (or the Jet) as
                    // we may be forced into Open-Loop by a problem with another Jet...
                    reverse = PercentageUnipolar::NotFitted;
                    // Leave `reverseDemand` as Out-Of-Range to short-circuit call to DetermineReverseOutput() below...
                }
                else
                {
                    // No valid demand OR Backup demand - 'reverse' will stay exactly where it was...
                }
            }
            else
            {
                // We just don't know the Control Method - do NOTHING!
                // SHOULD never happen...
            }

            if ( IsInRange( throttle ) )
            {
                // If instructed to, ramp the Throttle from what we are currently outputting...
                throttle.Value = _throttleRamp.Update( lastThrottleOutput.Value, throttle.Value, applyThrottleRamp );
            }
            // If required, Steering and Reverse Ramps are applied here (as well as other magic)...
            if ( IsInRange( steeringDemand ) )
            {
                steering = DetermineSteeringOutput( steeringDemand, applySteeringRamp );
            }
            if ( IsInRange ( reverseDemand ) )
            {
                reverse = DetermineReverseOutput( reverseDemand, applyReverseRamp,
                                                  IsInRange( throttle ) ? throttle
                                                                        : PowertrainOutput::Controller().ShaftRPMToThrottleOutput( shaftSpeed ),
                                                  clearReverseImmediately );
            }
        }
        return minThrottle.Value;
    }

    bool PropulsionOutputController::IsRemoteThrottleAtIdle()
    {
        PropulsionLineLocation location = Context::PropulsionLineLocation();

        if ( (_premoteDemandController != nullptr) && (System::PropulsionLineMap::Index( location ) >= 0) )
        {
            if ( auto throttleDemand = _premoteDemandController->RemoteThrottleDemand( location ).Value( PercentageUnipolar::Error );
                 IsInRange( throttleDemand ) )
            {
                LinearThrottle throttle = LinearThrottle { throttleDemand };
                PercentageUnipolar minThrottle = _premoteDemandController->RemoteMinimumThrottle().Value( PercentageUnipolar::Unknown );

                // Now compare the Remote Demand (`throttle`) to the minimum Demand possible...
                return (IsInRange( minThrottle ) && ThrottleIsIdle( throttle, minThrottle ));
            }
        }
        return false;
    }

    PercentageLowShorter PropulsionOutputController::DetermineDirectOutputs( const DirectPropulsionController& dpController,
                                                                             PercentageUnipolar& steering,
                                                                             PercentageUnipolar& reverse,
                                                                             Unlimited<LinearThrottle>& throttle,
                                                                             Unlimited<JetShaftRPM>& shaftSpeed,
                                                                             Unlimited<LinearThrottle> lastThrottleOutput,
                                                                             GearboxState requestedGearboxState )
    {
        // NOTE: This function must have NO SIDE EFFECTS!!! DO NOT set any of the static Output values in here!!!
        // This should only do as the function name suggests - it should only DETERMINE the Direct Propulsion Interface Outputs and not actually set them.

        // Default to '0' for Minimum Throttle - use LinearThrottle aka 'Percentage, Unipolar' instead of its usual type to simplify the Idle-Jack Maths...
        LinearThrottle minThrottle{ PercentageUnipolar::Minimum };
        PropulsionLineLocation location = Context::PropulsionLineLocation();

        // Start with these 'Unknown' - NOTE that we can legitimately receive 'Not Fitted' values so DO NOT default to that...
        PercentageBipolar steeringDemand = PercentageBipolar::Unknown;
        PercentageBipolar reverseDemand = PercentageBipolar::Unknown;

        if ( HJTypes::Utilities::IsBoostRole( Context::JetRole() ) ||
             ( PropulsionControlParameters::PropulsionType() != VesselPropulsionType::InternalCombustion ) )
        {
            // Neither Boost Jets nor Electric Powertrains are supported with Direct Interface
            // Treat it as if it is in direct method and only set the SRT values.

            // Note that in the case of a steerable boost jet, we still send NotFitted as a steering output.
            // This has the effect of maintaining the steering position.
            steering = PercentageUnipolar::NotFitted;
            reverse = PercentageUnipolar::NotFitted;
            throttle = minThrottle;
        }
        else
        {
            auto azimuthDemand = dpController.AzimuthDemand().Value( AngleDegreesBipolar::Error );
            auto magnitudeDemand = dpController.MagnitudeDemand().Value( PercentageUnipolar::Error );

            LinearThrottle idleJack = IsInRange( PropulsionControlParameters::DPIIdleThrottleJack() ) ? PropulsionControlParameters::DPIIdleThrottleJack()
                                                                                              : LinearThrottle{ PercentageUnipolar::NominalMinimum };
            minThrottle = minThrottle + idleJack;
            JetShaftRPM minimumShaftSpeed = PowertrainOutput::Controller().ThrottleOutputToShaftRPM( minThrottle );

            JetModelManager::PolarToSRT( azimuthDemand, magnitudeDemand, PropulsionControlParameters::DPIMagnitudeLimit(), minimumShaftSpeed.Value, steeringDemand, reverseDemand, shaftSpeed.Value );
        }

        if ( IsInRange( throttle ) )
        {
            throttle.Value = _throttleRamp.Update( lastThrottleOutput.Value, throttle.Value, false );
        }
        if ( IsInRange( steeringDemand ) )
        {
            steering = DetermineSteeringOutput( steeringDemand, false );
        }
        if ( IsInRange( reverseDemand ) )
        {
            reverse = DetermineReverseOutput( reverseDemand, false,
                                              IsInRange( throttle ) ? throttle
                                                                    : PowertrainOutput::Controller().ShaftRPMToThrottleOutput( shaftSpeed ),
                                              false );
        }

        return Convert::TypeTo<PercentageLowShorter>( minThrottle.Value, true );
    }

    void PropulsionOutputController::SetOutputsFromIncDec( const IncDec steeringIncDec, const IncDec reverseIncDec,
                                                           const IncDec throttleIncDec,
                                                           const Discrete incDecThrottleIncrement,
                                                           const Discrete incDecThrottleDecrement,
                                                           const bool forceOpenLoopSteering, const bool forceOpenLoopReverse,
                                                           bool forceThrottleToIdle )
    {
        // == Steering ==
        if ( forceOpenLoopSteering )
        {
            // Open-Loop
            _steeringOpenLoopIncDecOutput.SetValue( steeringIncDec );
            _steeringOutput = PercentageUnipolar::NotFitted;
        }
        else
        {
            // Closed-Loop
            _steeringOpenLoopIncDecOutput.SetValue( IncDec::None );
            // The Inc/Dec is based on the _current_ position
            // If IncDec is None (None or no edge), steeringDemand will be NotFitted (OOR) and setting the output will be skipped.
            if ( auto steeringDemand = StepClosedLoopDemand( FeedbackManager::ControlSteeringFeedback(),
                                                             _steeringIncDec.Update( steeringIncDec ) );
                 IsInRange( steeringDemand ) )
            {
                if ( IsInRange( _steeringOutput ) )
                {
                    // set the output on the next step.
                    _steeringOutput = DetermineSteeringOutput( steeringDemand, false );
                }
                else
                {
                    // this is the first valid demand from fault, set the next output based on last feedback.
                    _steeringOutput = DetermineSteeringOutput( FeedbackManager::ControlSteeringFeedback(), false );
                }
            }
        }

        // == Reverse ==
        if ( forceOpenLoopReverse )
        {
            // Open-Loop
            _reverseOpenLoopIncDecOutput.SetValue( reverseIncDec );
            _reverseOutput = PercentageUnipolar::NotFitted;
        }
        else
        {
            // Closed-Loop
            _reverseOpenLoopIncDecOutput.SetValue( IncDec::None );
            // The Inc/Dec is based on the _current_ position
            // If IncDec is None (None or no edge), reverseDemand will be NotFitted (OOR) and setting the output will be skipped.
            if ( auto reverseDemand = StepClosedLoopDemand( FeedbackManager::ControlReverseFeedback(),
                                                            _reverseIncDec.Update( reverseIncDec ) );
                 IsInRange( reverseDemand ) )
            {
                if ( IsInRange( _reverseOutput ) )
                {
                    // set the output on the next step.
                    _reverseOutput = DetermineReverseOutput( reverseDemand, false, _throttleOutput.Ideal, true );
                }
                else
                {
                    // this is the first valid demand from fault, set the next output based on last feedback.
                    _reverseOutput = DetermineReverseOutput( FeedbackManager::ControlReverseFeedback(), false, _throttleOutput.Ideal, true );
                }
            }
        }

        // == Throttle ==
        _throttleIncrementOutput = ( incDecThrottleIncrement == Discrete::On );
        _throttleDecrementOutput = ( incDecThrottleDecrement == Discrete::On );

        if ( forceThrottleToIdle )
        {
            _incDecThrottleSetPoint.Ideal = LinearDieselOnlyThrottle{ PercentageUnipolar( PercentageUnipolar::Minimum ) };
        }
        else
        {
            // Feed the Limit back into the Ideal value here, so that we stick to the Limit even after it is relaxed.
            // If IncDec is None (None or no edge), the Ideal throttle will simply be Limited here.
            _incDecThrottleSetPoint.Ideal = StepIncDecThrottleDemand( _incDecThrottleSetPoint.Limited(),
                                                                      _throttleIncDec.Update( throttleIncDec ) );
        }

        // The SetPoint is a DieselOnlyThrottle, so must be the Stepped output, which is then converted to the full-range LinearThrottle.
        const auto throttleOutput = JetMechanics::ToThrottleOutputDiesel( _incDecThrottleSetPoint.Ideal );

        // This specifically cleans up any running Ramp from Remote control.
        _throttleOutput.Ideal = LinearThrottle{ _throttleRamp.Update( throttleOutput.Value, throttleOutput.Value, false ) };
        _idleThrottleOutput.Value = PercentageUnipolar::Minimum;
    }


    PercentageUnipolar PropulsionOutputController::DetermineSteeringOutput( PercentageBipolar demand,
                                                                                     bool applyRamp )
    {
        // Apply Ramp if required...
        auto steeringTarget = _steeringRamp.Update( FeedbackManager::ControlSteeringFeedback(), demand, applyRamp );

        auto steeringStroke = _steeringTable.Get( steeringTarget );

        return steeringStroke;
    }

    PercentageUnipolar PropulsionOutputController::DetermineReverseOutput( PercentageBipolar demand,
                                                                           bool applyRamp,
                                                                           Unlimited<LinearThrottle> throttleOutput,
                                                                           bool clearReverseImmediately )
    {
        // Reverse Duct Clearing:
        // There can be a substantial amount of reverse duct travel above the stream of water which does not contribute any change of thrust.
        // To remove this dead spot on control inputs (levers, joysticks...) Reverse Duct Clearing maps +100% Demand to the 'Cut', and only with
        // some additional conditions will the reverse duct be fully lifted and cleared.
        // The state of this timer is used to clear the reverse duct, even if Reverse Duct Clearing is not configured to operate on a Timeout.
        static HamJet::RTE::Timing::ExpiryTimer _reverseDuctClearTimeout;

        // The ThrottleLimit parameter is set assuming Diesel only mode. If the Electric Machine is in control the RPM
        // scale may be different so need to convert to an equivalent Diesel throttle first.
        // Note that we haven't updated the Powertrain Output's OutputController yet this tick, so this will be based on the mode from *last*
        // tick - this may add a slight delay on clearing / un-clearing following a mode change.
        if ( PowertrainOutput::Controller().ThrottleIsUnderElectricControl() )
        {
            throttleOutput = JetMechanics::ToThrottleOutputDiesel( throttleOutput );
        }

        const bool reverseClearEnabled = ReverseClearingIsEnabled();
        // IMPORTANT: This Throttle Output is *before* Reverse Duct Throttle Protection or any other protections are applied.
        // When the Reverse Duct is not clear, Reverse Duct Throttle Protection may be applied, and the
        // throttle may be held below this limit (which, if we used that value instead, would accidentally disable this feature).
        // The current behaviour is that the Reverse Duct will attempt to clear as intended here, and the throttle will increase
        // only after the Feedback shows the Reverse Duct is clear of the stream.
        const bool throttleIsAboveLimit = ( IsInRange( PropulsionControlParameters::ReverseDuctClearThrottleLimit() ) &&
                                            IsInRange( throttleOutput ) &&
                                          ( throttleOutput > PropulsionControlParameters::ReverseDuctClearThrottleLimit() ) );

        if ( reverseClearEnabled &&
            ( demand == PercentageBipolar::NominalMaximum ) &&
            !applyRamp )
        {
            if ( clearReverseImmediately ||
                 throttleIsAboveLimit )
            {
                // Throttles up so just clear the reverse duct straight away
                _reverseDuctClearTimeout.Start( 0 );
            }
            else if ( IsWithinTolerance( PercentageBipolar( PercentageBipolar::NominalMaximum ),
                                         FeedbackManager::ControlReverseFeedback(),
                                         Convert::ConstantTo<PercentageBipolar>( 5 ) ) )
            {
                // First entry, start the timer (converting whatever the Parameter is into ms) if Fitted (Timeout InRange)
                if ( const auto timeout = PropulsionControlParameters::ReverseDuctClearTimeout();
                     IsInRange( timeout ) )
                {
                    _reverseDuctClearTimeout.StartIfNotAlreadyRunning( Convert::ToInteger( timeout, 1'000 ) );
                }
                // else don't start the timer, the Throttle Output is the only way to clear the Reverse
            }
            else
            {
                // Just wait, do nothing
            }
        }
        else
        {
            _reverseDuctClearTimeout.Stop();
        }

        // ALL paths below MUST set `reverseStroke` - CppCheck will tell us if we miss one...
        PercentageUnipolar reverseStroke;
        if ( _reverseDuctClearTimeout.IsExpired() )
        {
            // Reverse Duct Clear
            // DO NOT update the Ramp - it should already be at 100% Demand anyway.
            // And if we have to 'ramp' back down we want the initial movement into the stream to be done in one go, and THEN have the ramp
            // kick in (instead of slowly ramping through the part of the travel that has no effect on the boat).
            reverseStroke = _reverseTable.Get( PercentageBipolar::NominalMaximum );
        }
        else
        {
            // Apply Ramp if required...
            auto reverseTarget = _reverseRamp.Update( FeedbackManager::ControlReverseFeedback(), demand, applyRamp );

            if ( reverseClearEnabled )
            {
                // Remap reverseTarget so 100% -> Cut, 0% -> Zero Speed, -100% -> Fully Down
                // Only do this when Reverse Clear is enabled - otherwise there is no way to fully lift the Reverse
                reverseStroke = _reverseCutTable.Get( reverseTarget );
            }
            else
            {
                reverseStroke = _reverseTable.Get( reverseTarget );
            }
        }
        return reverseStroke;
    }


    bool PropulsionOutputController::ThrottleIsIdle( LinearThrottle throttle, PercentageUnipolar minimumThrottle )
    {
        // Determine the Threshold as minimum + _IdleThreshold %age of Span
        PercentageUnipolar threshold = Convert::ScaleToReducedRange( _IdleThreshold, minimumThrottle, {PercentageUnipolar::Maximum} );

        return ( throttle.Value <= threshold );
    }

    ZeroThrustElectricStop::AtZeroThrust PropulsionOutputController::IsAtZeroThrust()
    {
        // Only detect ZeroThrust when using the Direct Surface Method in Remote, and when demanding Drive, and actually in Drive.
        // In Backup/Local or Advanced Controls just always run at Idle even in Electric.
        // Neutral doesn't run any RPM anyway, but we don't want to count that as ZTES.
        // Backflush on the other hand is explicitly not a zero-RPM demand, even at Zero Thrust!
        // We also need to check the feedback is Drive as if ZTES becomes active before a N->D shift completes
        // we will incorrectly feedback Drive.
        ZeroThrustElectricStop::AtZeroThrust atZeroThrust = ZeroThrustElectricStop::AtZeroThrust::NotApplicable;
        const bool demandingDrive = ( ( _shaftEngagementOutput == GearboxState::Drive ) ||
                                      ( _shaftEngagementOutput == GearboxState::NotFitted ) );
        const auto shaftEngagementFeedback = PowertrainOutput::Controller().ShaftEngagementFeedback();
        const bool feedbackIsDrive = ( ( shaftEngagementFeedback == GearboxState::Drive ) ||
                                       ( shaftEngagementFeedback == GearboxState::NotFitted ) );
        if ( ( Mode() == AVX3Types::PropulsionLineMode::Remote ) &&
             demandingDrive && feedbackIsDrive &&
             PowertrainOutput::Controller().IsInElectric() &&
             ( _premoteDemandController != nullptr ) &&
             _premoteDemandController->Parent()->ControlMethod().Equals( ControlMethod::DirectSurface ) )
        {
            static constexpr auto outputTolerance = PercentageBipolar::FromConstant( 5 );
            static constexpr auto throttleTolerance = LinearThrottle{ PercentageUnipolar::FromConstant( 2 ) };

            // Note that this conversion will promote NotFitted to Error (i.e. when in open-loop)
            // but that's OK because we can't do ZTES when in open-loop anyway.
            const auto reverseOutputBipolar = ( PropulsionOutputController::ReverseClearingIsEnabled() ) ?
                _reverseCutTable.GetInverse( _reverseOutput ) :
                _reverseTable.GetInverse( _reverseOutput );
            bool outputIsAtZeroThrust = ( IsWithinTolerance( reverseOutputBipolar, Zero<PercentageBipolar>, outputTolerance ) &&
                                          IsWithinTolerance( _steeringTable.GetInverse( _steeringOutput ), Zero<PercentageBipolar>, outputTolerance ) &&
                                          IsWithinTolerance( _throttleOutput.Ideal.Value, Zero<PercentageUnipolar>, throttleTolerance.Value ) );

            static constexpr auto feedbackTolerance = PercentageBipolar::FromConstant( 10 );

            bool feedbackIsAtZeroThrust = ( FeedbackManager::IsAtZeroSpeed( feedbackTolerance ) &&
                                            FeedbackManager::IsAtDeadAhead( feedbackTolerance ) );

            if ( outputIsAtZeroThrust == feedbackIsAtZeroThrust )
            {
                atZeroThrust = ( outputIsAtZeroThrust ) ? ZeroThrustElectricStop::AtZeroThrust::Yes :
                                                          ZeroThrustElectricStop::AtZeroThrust::No;
            }
            else
            {
                atZeroThrust = ( outputIsAtZeroThrust ) ? ZeroThrustElectricStop::AtZeroThrust::OutputOnly :
                                                          ZeroThrustElectricStop::AtZeroThrust::FeedbackOnly;
            }
        }
        return atZeroThrust;
    }

    void PropulsionOutputController::ForceThrottleIdle()
    {
        // Whatever the current demands are, override the throttle to Idle
        // Note that this is only emitted when in Backup/Local, so this doesn't need to do a full Throttle Disengage.
        // Just setting it once is enough to make it stick.
        // Also set the last valid throttle and Inc/Dec Setpoint to Idle, so that the Backup/Local Inc/Dec demands track properly
        static constexpr auto unadjustedIdle = LinearThrottle{ PercentageUnipolar::Minimum };
        _throttleOutput.Ideal = unadjustedIdle;
        _idleThrottleOutput = unadjustedIdle;
        _incDecThrottleSetPoint.Ideal = JetMechanics::ToThrottleOutputDieselOnly( unadjustedIdle );
        _lastValidThrottleOutput = unadjustedIdle;
        _lastValidThrottleTime = HamJet::RTE::Timing::SystemTick::GetTickCount();
        UpdateAndSendPropulsionLineOutput( true );
    }

    // Determine the current Control Method - will be 'Thrust Vector' or 'Direct Surface' or 'Unknown' (Error)
    // NOTE that the Control Method will always be 'Direct Surface' when in Vessel Backup (it kicks us out of any Advanced Controls control mode)
    Discrete PropulsionOutputController::ControlMethodIsThrustVector()
    {
        if ( _premoteDemandController != nullptr )
        {
            if ( const auto controlMethod = _premoteDemandController->Parent()->ControlMethod().Latched();
                controlMethod.has_value() )
            {
                // Assume `DirectSurface` if we're not `ThrustVector`
                if ( controlMethod.value() == ControlMethod::ThrustVector )
                {
                    return Discrete::On;
                }
                return Discrete::Off;
            }
        }
        return Discrete::Error;
    }

    PercentageBipolar PropulsionOutputController::StepClosedLoopDemand( PercentageBipolar setPoint, IncDec incDec )
    {
        // This is as per System Design - 14 steps from lock to lock.
        static const int NumberOfIncDecSteps = 14;
        static const int16_t IncDecStepSize = (PercentageBipolar::Span / NumberOfIncDecSteps);

        int16_t stepRequired = 0;
        if ( incDec == IncDec::Increment )
        {
            stepRequired = IncDecStepSize;
        }
        else if ( incDec == IncDec::Decrement )
        {
            stepRequired = -IncDecStepSize;
        }
        else
        {
            // Do nothing
        }

        if ( stepRequired != 0 )
        {
            // The Inc/Dec is based on the _current_ position
            // But we must limit it to the output (PercentageBipolar) range before applying our step (or we will get stuck at the full-extent)
            PercentageBipolar demand = setPoint;

            demand = Limit( PercentageBipolar( demand + stepRequired ),
                            PercentageBipolar( PercentageBipolar::Minimum ),
                            PercentageBipolar( PercentageBipolar::Maximum ) );

            if ( ( -( IncDecStepSize / 2 ) < demand ) && ( demand < ( IncDecStepSize / 2 ) ) )
            {
                // our new Output is within half a step size of 0, so make it 0!
                // This makes it possible for the user to select a dead-ahead or a zero-speed setting
                demand = 0;
            }
            else if ( demand > ( PercentageBipolar::NominalMaximum - ( IncDecStepSize / 2 ) ) )
            {
                // The new Output is within half a step size of Maximum, so make it so!
                // This makes it possible for the user to select full range neatly
                demand = PercentageBipolar::NominalMaximum;
            }
            else if ( demand < ( PercentageBipolar::NominalMinimum + ( IncDecStepSize / 2 ) ) )
            {
                // The new Output is within half a step size of Minimum, so make it so!
                // This makes it possible for the user to select full range neatly
                demand = PercentageBipolar::NominalMinimum;
            }
            else
            {
                // Leave as is
            }
            return demand;
        }

        // There is code relying on this function returning OOR for 'No Inc/Dec'
        return PercentageBipolar::Values::NotFitted;
    }

    LinearDieselOnlyThrottle PropulsionOutputController::StepIncDecThrottleDemand( LinearDieselOnlyThrottle setPoint, IncDec incDec )
    {
        IncDecThrottleDemand demand( setPoint.Value );

        if ( incDec == IncDec::Increment )
        {
            demand.Increment();

            // It looks like somebody has regained control of the boat
            _forceNeutralDelayTimer.Stop();
        }
        else if ( incDec == IncDec::Decrement )
        {
            demand.Decrement();
        }
        else
        {
            // Do nothing
        }

        return LinearDieselOnlyThrottle{ static_cast<PercentageUnipolar>( demand.Value() ) };
    }


}
// namespace AVX3
