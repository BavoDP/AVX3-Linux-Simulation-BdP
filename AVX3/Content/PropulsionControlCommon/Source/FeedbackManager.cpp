/// Feedback Manager Class
///

// Includes
#include "FeedbackManager.h"

#include "EngineStateManager.h"
#include "GearboxManager.h"
#include "PowertrainOutput.h"
#include "JetModelManager.h"
#include "LeadershipManager.h"
#include "ShaftBrakeManager.h"
#include "OperatingConditionManager.h"
#include "PropulsionControlMeasurements.h"
#include "PropulsionControlParameters.h"
#include "PropulsionControlAdjustments.h"
#include "PropulsionOutputController.h"
#include "ThrottleManager.h"
#include "AVX3SystemModel/Layout/PropulsionLine/PropulsionOutputController.h"

#include "HJNetworkComms/NetworkService.h"
#include "HJDataUtilities/Convert.h"
#include "HJDataUtilities/Utilities.h"
#include "HamRTime/Math/Math.h"
#include "HamRTime/Utilities/DelayFilter.h"
#include "HJTypes/Utilities.h"

#include "SystemModelManager.h"
#include "Context.h"
#include "Node.h"
#include "Utilities.h"

using AVX3::FeedbackManager;
using AVX3::GearboxManager;

using namespace AVX3;
using HamJet::Data::Utilities::Convert::ScaleTo;
using namespace HamJet::Protocols;
using namespace HamJet::Types;
using namespace HamJet::Comms;
using namespace HamJet::RTE::Timing;
using namespace HamJet::RTE::Math;
using namespace HamJet::Models;
using namespace HamJet::Data::Utilities;

namespace AVX3
{
    // Local data
    AVX3Protocol::PropulsionControlFeedback FeedbackManager::_controlFeedbackMessage;
    AVX3Protocol::PropulsionVectorControlFeedback FeedbackManager::_vectorControlFeedbackMessage;
    AVX3Protocol::PropulsionIndicationFeedback FeedbackManager::_indicationFeedbackMessage;

    HJTypes::ControlMethod FeedbackManager::_controlMethod = HJTypes::ControlMethod::DirectSurface;
    float FeedbackManager::_vesselSpeed = NAN;

    /// HLDM #298: Determined what the tolerance should be to trigger an 'on-change' send.
    ///            "From memory the noise observed was definitely less than 1%"
    /// 1% for steering and reverse
    constexpr auto _SteeringChangeTolerance = Convert::ConstantTo<HJTypes::PercentageBipolarShortish>( 1 );
    constexpr auto _ReverseChangeTolerance = Convert::ConstantTo<HJTypes::PercentageBipolarShortish>( 1 );
    /// 10RPM
    constexpr auto _ShaftSpeedChangeTolerance = Convert::ConstantTo<HJTypes::RPM>( 10 );
    ///1% for electric throttle contribution
    constexpr auto _ElectricThrottleContributionChangeThreshold = Convert::ConstantTo<HJTypes::PercentageShort>( 1 );

    SteeringChangeDetector FeedbackManager::_steeringChangeDetector( HJTypes::PercentageBipolarShortish::Minimum, _SteeringChangeTolerance, IsInRange );
    ReverseChangeDetector FeedbackManager::_reverseChangeDetector( HJTypes::PercentageBipolarShortish::Minimum, _ReverseChangeTolerance, IsInRange );
    ShaftSpeedChangeDetector FeedbackManager::_jetShaftSpeedChangeDetector( HJTypes::RPM::Minimum, _ShaftSpeedChangeTolerance, IsInRange );
    ShaftSpeedChangeDetector FeedbackManager::_engineSpeedChangeDetector( HJTypes::RPM::Minimum, _ShaftSpeedChangeTolerance, IsInRange );
    IncDecChangeDetector FeedbackManager::_openLoopSteeringChangeDetector;
    IncDecChangeDetector FeedbackManager::_openLoopReverseChangeDetector;
    ElectricThrottleChangeDetector FeedbackManager::_electricThrottleContributionChangeDetector( HJTypes::PercentageShort::Minimum, _ElectricThrottleContributionChangeThreshold, IsInRange );
    HamJet::RTE::Utilities::DelayFilter FeedbackManager::_jetFreewheelingDetectionFilter( false );
    bool FeedbackManager::_steeringUpdated;
    bool FeedbackManager::_reverseUpdated;
    bool FeedbackManager::_electricMachineUpdated;

    RateLimitedSender FeedbackManager::_controlFeedbackSender;
    RateLimitedSender FeedbackManager::_indicationFeedbackSender;

    SystemModels::AVX3::JetSteering* FeedbackManager::_pjetSteering = nullptr;
    SystemModels::AVX3::JetReverse* FeedbackManager::_pjetReverse = nullptr;

    uint32_t FeedbackManager::_shiftInhibitCount = 0;
    uint32_t FeedbackManager::_auxiliaryShiftInhibitCount = 0;
    uint32_t FeedbackManager::_shiftInhibitCountout = 0;
    uint32_t FeedbackManager::_electricShiftInhibitCount = 0;

    // NOTE: "Jet Shaft Stopped" detection uses the "Engine Running" Parameters.
    // Later we may need separate Parameters (but we hope not)...
    ExpiryTimer FeedbackManager::_stoppedTimer;


    // Class Implementation

    void FeedbackManager::HandleSystemModelUpdated()
    {
        // We assume that the ModelManager will only call this handler when Stopped or in FunctionalInitialisation.
        _DEBUG_ASSERT_( (OperatingConditionManager::OperatingConditionState() == OperatingConditionSTM::State::Stopped) ||
                        (OperatingConditionManager::OperatingConditionState() == OperatingConditionSTM::State::FunctionalInitialisation) ||
                        (OperatingConditionManager::OperatingConditionState() == OperatingConditionSTM::State::NonFunctionalWithCriticalFaults) );

        _pjetSteering = nullptr;
        _pjetReverse = nullptr;
        _steeringUpdated = false;
        _reverseUpdated = false;
        _electricMachineUpdated = false;

        SystemModels::AVX3::SystemModel& systemModel = SystemModelManager::Instance().SystemModel();

        if (Node::NodeRecordExists())
        {
            HJTypes::PropulsionLineLocation localLocation = Context::PropulsionLineLocation();

            for (const auto& iterator : systemModel.PropulsionLines())
            {
                SystemModels::AVX3::PropulsionLine& propulsionLine = iterator.Item();
                if (propulsionLine.BoundLocation() == localLocation)
                {
                    _pjetSteering = propulsionLine.JetSteering();
                    _pjetReverse = propulsionLine.JetReverse();
                    if (_pjetReverse == nullptr)
                    {
                        // Reverse is not fitted, which means OpenLoopReverse and Reverse will never be updated.
                        // We set the indication feedback values to appropriate 'disabled' values here
                        // to avoid SourceFunctionality faults on other nodes
                        _indicationFeedbackMessage.OpenLoopReverse = HJTypes::IncDec::None;
                        _indicationFeedbackMessage.Reverse = HJTypes::PercentageBipolarShortish::NotFitted;
                    }
                    // We do not need to check for _pjetSteering being null here, as it never _should_ be null (the JetSteering system
                    // function includes bearing and shaft speed sensors which are fitted to all jets (including the boost variants))
                    break;
                }
            }
        }
        else
        {
            // No Node Record yet
            // We'll re-initialise when we get one and the System Model is updated
        }
    }

    void FeedbackManager::HandleControlMethodUpdated( SystemModels::AVX3::RemoteController& remoteController,
                                                      const SystemModels::AVX3::SourceEvents& eventFlags )
    {
        // We default to sending Steering, Reverse and Throttle feedback
        _controlMethod = remoteController.ControlMethod().Value( HJTypes::ControlMethod::DirectSurface );
    }

    void FeedbackManager::HandleJetControlSteeringFeedbackUpdated( SystemModels::AVX3::JetSteering& owner,
                                                                   const SystemModels::AVX3::SourceEvents& eventFlags )
    {
        // Ignore anything not for THIS Propulsion-Line...
        if ( ( Context::PropulsionLineCount() > 1 ) &&
             ( owner.Parent()->BoundLocation() != Context::PropulsionLineLocation() ) )
        {
            return;
        }

        // Only interested in Updates (ignore Expiries)
        if ( eventFlags.LatchedSourceUpdated )
        {
            // We assume that SourceManager checks the OperatingCondition is Operational before updating
            // sources and calling this trigger.
            _DEBUG_ASSERT_( OperatingConditionManager::IsOperational() );

            _steeringUpdated = true;
            _pjetSteering = &owner;
            // Only 'Send Immediately' if we have ALL the required Feedback sources.
            // If we don't get them all, then we fall back to relying on the 100 ms Tick...
            SendControlFeedback( AllFeedbackSourcesUpdated() );
        }
    }

    void FeedbackManager::HandleJetControlReverseFeedbackUpdated( SystemModels::AVX3::JetReverse& owner,
                                                                  const SystemModels::AVX3::SourceEvents& eventFlags )
    {
        // Ignore anything not for THIS Propulsion-Line...
        if ( ( Context::PropulsionLineCount() > 1 ) &&
             ( owner.Parent()->BoundLocation() != Context::PropulsionLineLocation() ) )
        {
            return;
        }

        // Only interested in Updates (ignore Expiries)
        if ( eventFlags.LatchedSourceUpdated )
        {
            // We assume that SourceManager checks the OperatingCondition is Operational before updating
            // sources and calling this trigger.
            _DEBUG_ASSERT_( OperatingConditionManager::IsOperational() );

            _reverseUpdated = true;
            _pjetReverse = &owner;
            // Only 'Send Immediately' if we have ALL the required Feedback sources.
            // If we don't get them all, then we fall back to relying on the 100 ms Tick...
            SendControlFeedback( AllFeedbackSourcesUpdated() );
        }
    }

    void FeedbackManager::HandleJetIndicationSteeringFeedbackUpdated( SystemModels::AVX3::JetSteering& owner,
                                                                      const SystemModels::AVX3::SourceEvents& eventFlags )
    {
        // Ignore anything not for THIS Propulsion-Line...
        if ( ( Context::PropulsionLineCount() > 1 ) &&
             ( owner.Parent()->BoundLocation() != Context::PropulsionLineLocation() ) )
        {
            return;
        }

        // This gets called for BOTH Updates AND Expiries (of the Deputy) - and Expiries can happen when we go into Setup - so DON'T
        // do a _DEBUG_ASSERT_() on being 'Operational'...

        // If the Deputy sources are expired, the Latched Feedback values will be used instead
        // Shaft Speed
        _indicationFeedbackMessage.JetShaftSpeed = owner.IndicationShaftSpeed();
        // Steering (NOTE: deliberately preserve "Not Fitted" values)
        _indicationFeedbackMessage.Steering = Convert::TypeToWithSpecialValues<HJTypes::PercentageBipolarShortish>
                                                    ( ConvertLinearToPolarised( owner.LinearIndicationSteeringFeedback(), true ) );
        // Open loop
        // Note: Always take this Indication from the Control Feedback.
        // This is because the Indication JCU Node may still be in Open Loop mode, but the one doing the actual control may not.
        // This feedback is for Indication but the content should be what the Control JCU Node is actually doing.
        _indicationFeedbackMessage.OpenLoopSteering = owner.ControlOpenLoopSteeringFeedback();

        SendIndicationFeedback();
    }

    void FeedbackManager::HandleJetIndicationReverseFeedbackUpdated( SystemModels::AVX3::JetReverse& owner,
                                                                     const SystemModels::AVX3::SourceEvents& eventFlags )
    {
        // Ignore anything not for THIS Propulsion-Line...
        if ( ( Context::PropulsionLineCount() > 1 ) &&
             ( owner.Parent()->BoundLocation() != Context::PropulsionLineLocation() ) )
        {
            return;
        }

        // This gets called for BOTH Updates AND Expiries (of the Deputy) - and Expiries can happen when we go into Setup - so DON'T
        // do a _DEBUG_ASSERT_() on being 'Operational'...

        // If the Deputy sources are expired, the Latched Feedback values will be used instead
        // Reverse (NOTE: deliberately preserve "Not Fitted" values)
        _indicationFeedbackMessage.Reverse = Convert::TypeToWithSpecialValues<HJTypes::PercentageBipolarShortish>
            ( ConvertLinearToPolarised( owner.LinearIndicationReverseFeedback(), false ) );

        // Open loop
        // Note: Always take this Indication from the Control Feedback.
        // This is because the Indication JCU Node may still be in Open Loop mode, but the one doing the actual control may not.
        // This feedback is for Indication but the content should be what the Control JCU Node is actually doing.
        _indicationFeedbackMessage.OpenLoopReverse = owner.ControlOpenLoopReverseFeedback();

        SendIndicationFeedback();
    }

    void FeedbackManager::HandleElectricMachineFeedbackUpdated( SystemModels::AVX3::ElectricMachineInterface& owner,
                                                                const SystemModels::AVX3::SourceEvents& eventFlags )
    {
        // For Parallel hybrids, Electric Machine Feedback is used to populate
        // the Throttle Feedback in the Control Feedback message (when in Electric mode)
        // and the Electric Throttle Contribution in the Indication Feedback message.

        // Send indication feedback whether it was an update or expiry
        SendIndicationFeedback();

        // For control Feedback, only interested in Updates (ignore Expiries)
        if ( eventFlags.LatchedSourceUpdated )
        {
            _electricMachineUpdated = true;
            // Only 'Send Immediately' if we have ALL the required Feedback sources.
            // If we don't get them all, then we fall back to relying on the 100 ms Tick...
            SendControlFeedback( AllFeedbackSourcesUpdated() );
        }
    }

    void FeedbackManager::SendControlFeedback( bool sendImmediately /*=false*/ )
    {
        // Don't send or update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }

        UpdateControlFeedback();

        // Only send if we are the Leader
        if ( LeadershipManager::IsLeading( AVX3Types::Group::PropulsionLine ) )
        {
            // This method will be called upon each jet feedback message arrival (with sendImmediately=true). As there may be
            // some variation in arrival timing (jitter) of these messages, it is necessary to allow some extra grace - otherwise
            // the RateLimitedSender will expire too early and the output will be sent from a tick event ... and then the jet feedback
            // will trigger an additional message shortly thereafter, when it arrives. The RecommendedAdditionalGrace time of 29 ms
            // (with OnChangeUpdateTime = 91) gives an expected timeout period of 120ms. For JetFeedback messages that are expected
            // to arrive at 100ms intervals, this allows +/-10ms jitter. See also additional comments in RateLimitedSender.h
            //
            // Also loop-back the message to update the System Model in our Node
            // When we are Leading and our Peer is Standby this prevents the Source from going Non-Functional and raising a Fault.
            if ( HJTypes::ControlMethod::DirectSurface == _controlMethod )
            {
                if ( _controlFeedbackSender.SendAsRequired( &_controlFeedbackMessage, sendImmediately, true,
                                                            Network::NetworkService::AllNetworks, ISO11783Protocol::AddressGlobal,
                                                            sendImmediately ? RateLimitedSender::RecommendedAdditionalGrace : 0 ) )
                {
                    static_assert( Network::NetworkService::LoopbackIsSupported( AVX3Protocol::PGNPropulsionControlFeedback,
                                                                                 AVX3Protocol::PropulsionControlFeedback::MaxEncodedSize ),
                                   "Loopback not supported for PropulsionControlFeedback!" );
                    (void)Network::NetworkService::Loopback( _controlFeedbackMessage );
                    _steeringUpdated = _reverseUpdated = _electricMachineUpdated = false;
                }
            }
            else
            {
                if ( _controlFeedbackSender.SendAsRequired( &_vectorControlFeedbackMessage, sendImmediately, true,
                                                            Network::NetworkService::AllNetworks, ISO11783Protocol::AddressGlobal,
                                                            sendImmediately ? RateLimitedSender::RecommendedAdditionalGrace : 0 ) )
                {
                    static_assert( Network::NetworkService::LoopbackIsSupported( AVX3Protocol::PGNPropulsionVectorControlFeedback,
                                                                                 AVX3Protocol::PropulsionVectorControlFeedback::MaxEncodedSize ),
                                   "Loopback not supported for PropulsionVectorControlFeedback!" );
                    (void)Network::NetworkService::Loopback( _vectorControlFeedbackMessage );
                    _steeringUpdated = _reverseUpdated = _electricMachineUpdated = false;
                }
            }
        }
    }

    void FeedbackManager::SendIndicationFeedback()
    {
        // Don't send or update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }

        // Propulsion-Line RPM
        _indicationFeedbackMessage.PropulsionLineRPM = PowertrainOutput::Controller().PropulsionRPMFeedback();

        //--- Update IndicationFeedback ---
        // The Default value of ElectricThrottleContribution is `Error`. It should send `NotFitted` when the vessel has no
        //  ElectricMachineOutput (EHX).
        _indicationFeedbackMessage.ElectricThrottleContribution = PowertrainOutput::Controller().ElectricThrottleContribution();

        // Only send if we are the Leader
        if ( LeadershipManager::IsLeading( AVX3Types::Group::PropulsionLine ) )
        {
            // Detect changes in Indication Feedback and send at appropriate rate
            bool changed = false;

            _steeringChangeDetector.DetectChange( changed, _indicationFeedbackMessage.Steering );
            _reverseChangeDetector.DetectChange( changed, _indicationFeedbackMessage.Reverse );
            _jetShaftSpeedChangeDetector.DetectChange( changed, _indicationFeedbackMessage.JetShaftSpeed );
            _engineSpeedChangeDetector.DetectChange( changed, _indicationFeedbackMessage.PropulsionLineRPM );
            _openLoopSteeringChangeDetector.DetectChange( changed, _indicationFeedbackMessage.OpenLoopSteering );
            _openLoopReverseChangeDetector.DetectChange( changed, _indicationFeedbackMessage.OpenLoopReverse );

            if ( _indicationFeedbackSender.Send( &_indicationFeedbackMessage, changed ) )
            {
                static_assert( Network::NetworkService::LoopbackIsSupported( AVX3Protocol::PGNPropulsionIndicationFeedback,
                                                                             AVX3Protocol::PropulsionIndicationFeedback::MaxEncodedSize ),
                               "Loopback not supported for PropulsionIndicationFeedback!" );
                (void)Network::NetworkService::Loopback( _indicationFeedbackMessage );
            }
        }
    }

    bool FeedbackManager::JetShaftIsUnexpectedlyStopped()
    {
        // Note that this relies on the ExpiryTimer behaviour of staying Expired until the timer is Stopped.
        // It is only Stopped if the Shaft RPM is above the Threshold or the Gearbox is disengaged.
        // If the Shaft RPM stays below the threshold with an engaged gearbox, it will stay Expired indefinitely.
        return _stoppedTimer.IsExpired();
    }

    LinearThrottle FeedbackManager::MaximumSafeThrottle( bool withCavitationPrevention, LinearThrottle idleThrottle )
    {
        constexpr auto maximumThrottle = LinearThrottle{ HJTypes::PercentageUnipolar::Maximum };
        // The maximums below are intentionally LinearThrottle not plain PercentageUnipolar
        // to ensure that we're comparing apples with apples

        // Reverse Duct Throttle Inhibit
        // Turn off reverse duct throttle inhibit when active in fire fighting #9817
        bool fifiIsActive = FFSController::IsActive();
        const LinearThrottle reverseDuctThrottleInhibitMaximum = ( !fifiIsActive && ReverseDuctThrottleInhibitIsActive() )
                                                                 ? idleThrottle
                                                                 : maximumThrottle;

        // Reverse Duct Protection
        // Turn off reverse duct protection throttle limit when active in fire fighting #9817
        const LinearThrottle reverseDuctProtectionThrottleMaximum = fifiIsActive ? maximumThrottle : ReverseDuctProtectionThrottleLimit();

        // Static Cavitation Protection
        const LinearThrottle cavitationProtectionThrottleMaximum = withCavitationPrevention
                                                                   ? JetMechanics::CavitationThrottleOutputLimit( _vesselSpeed )
                                                                   : maximumThrottle;

        const auto ffsPumpClutchThrottleLimit = FFSController::PumpClutchThrottleLimit();
        const LinearThrottle pumpClutchEngagedThrottleMaximum = ffsPumpClutchThrottleLimit.has_value()
                                                                ? LinearThrottle{ ffsPumpClutchThrottleLimit.value() }
                                                                : maximumThrottle;

        // And all together (all are guaranteed to be InRange, so no need to check before putting into Min here)
        return LinearThrottle{ Min( reverseDuctThrottleInhibitMaximum.Value,
                                    reverseDuctProtectionThrottleMaximum.Value,
                                    cavitationProtectionThrottleMaximum.Value,
                                    pumpClutchEngagedThrottleMaximum.Value ) };
    }

    JetShaftRPM FeedbackManager::MaximumSafeRPM( bool withCavitationPrevention, JetShaftRPM idleRPM )
    {
        // These are not guaranteed to be InRange, so apply each limit one by one
        JetShaftRPM maximumSafeRPM{ HJTypes::RPM::Maximum };

        // Reverse Duct Throttle Inhibit: we need to be told the Idle RPM here as a MinimumThrottle (as above) could be a Diesel or Electric Idle.
        // This does mean that if the Electric Idle is lower than the Diesel we will drop even lower than "normal", but that's OK
        // as the intent is that the thrust is held as low as possible. This keeps the behaviour consistent with MaximumSafeThrottle.
        if ( ReverseDuctThrottleInhibitIsActive() )
        {
            maximumSafeRPM.ApplyLimit( idleRPM );
        }

        // Reverse Duct Protection
        {
            // Treat the % as a % of the Diesel Range, which is how it will be eventually treated in the ParallelHybridOutputController.
            // Note that this means that Reverse Duct Protection may not apply at all in Electric, if the RPM is low enough
            // (which is exactly what we want, rather than scaling down to the lower Electric RPM for no reason).
            maximumSafeRPM.ApplyLimit( JetMechanics::ThrottleOutputToShaftRPMLinear( ReverseDuctProtectionThrottleLimit() ) );
        }

        // Static Cavitation Protection
        if ( withCavitationPrevention )
        {
            maximumSafeRPM.ApplyLimit( JetMechanics::CavitationJetShaftRPMLimit( _vesselSpeed ) );
        }

        return maximumSafeRPM;
    }

    void FeedbackManager::HandleHeadingAndVelocityFeedbackUpdated( SystemModels::AVX3::AdvancedController& advancedController,
                                                                   const SystemModels::AVX3::SourceEvents& eventFlags )
    {
        const auto surgeVesselVelocity = advancedController.SurgeVesselVelocityFeedback().Latched();
        const auto swayVesselVelocity = advancedController.SwayVesselVelocityFeedback().Latched();

        // PENDING: NCF: MECS only considered the Surge velocity, not the net horizontal velocity...
        _vesselSpeed = ( surgeVesselVelocity.has_value() && swayVesselVelocity.has_value() )
            ? Sign( Convert::ToFloat( surgeVesselVelocity.value() ) ) * Magnitude( Convert::ToFloat( surgeVesselVelocity.value() ),
                                                                                   Convert::ToFloat( swayVesselVelocity.value() ) )
            : NAN;
    }

    void FeedbackManager::PopulateCommonFeedback( HJTypes::GearboxState& shaftEngagement,
                                                  HJTypes::GearboxState& physicalGearbox,
                                                  bool& forcedNeutral, bool& gearShiftInhibited, bool& uncommandedGearChange,
                                                  HJTypes::Signal& throttle,
                                                  HJTypes::Discrete& auxiliaryClutch, bool& gearboxHighRatioIsEngaged )
    {
        physicalGearbox = GearboxManager::Gear();
        // A Hybrid must get the Feedback from the specific-HOC, otherwise for a non-hybrid shaft engagement is the same as the physical gear
        shaftEngagement = PowertrainOutput::Controller().ShaftEngagementFeedback();

        forcedNeutral = PropulsionOutputController::ForcedNeutral();

        // PENDING: When we implement an Internal-Combustion Output Controller, make that return `ThrottleManager::ThrottleFeedback()` so
        // we won't need to make the Hybrid distinction here!
        throttle = PowertrainOutput::Controller().ThrottleFeedback();

        auxiliaryClutch = GearboxManager::AuxiliaryClutchFeedback();

        if ( GearboxManager::ShiftInhibitCount() != _shiftInhibitCount )
        {
            _shiftInhibitCount = GearboxManager::ShiftInhibitCount();
            _shiftInhibitCountout = _GearboxFlagSendCount;
        }
        if ( GearboxManager::AuxiliaryShiftInhibitCount() != _auxiliaryShiftInhibitCount )
        {
            _auxiliaryShiftInhibitCount = GearboxManager::AuxiliaryShiftInhibitCount();
            _shiftInhibitCountout = _GearboxFlagSendCount;
        }
        if ( PowertrainOutput::Controller().ElectricEmulatedGearboxShiftInhibitCount() != _electricShiftInhibitCount )
        {
            _electricShiftInhibitCount = PowertrainOutput::Controller().ElectricEmulatedGearboxShiftInhibitCount();
            _shiftInhibitCountout = _GearboxFlagSendCount;
        }
        gearShiftInhibited = ( _shiftInhibitCountout > 0 ) ? true : false;
        if ( _shiftInhibitCountout > 0 )
        {
            _shiftInhibitCountout--;
        }
        uncommandedGearChange = GearboxManager::UncommandedGearChangeFaultIsPresent();

        gearboxHighRatioIsEngaged = GearboxManager::HighRatioFeedback() == HJTypes::Discrete::On;
    }


    void FeedbackManager::UpdateControlFeedback()
    {
        if ( Node::NodeRecordExists() )
        {
            if ( HJTypes::ControlMethod::DirectSurface == _controlMethod )
            {
                //--- Update ControlFeedback ---
                PopulateCommonFeedback( _controlFeedbackMessage.ShaftEngagement,
                                        _controlFeedbackMessage.PhysicalGearbox,
                                        _controlFeedbackMessage.ForcedNeutral,
                                        _controlFeedbackMessage.GearShiftInhibited,
                                        _controlFeedbackMessage.UncommandedGearChange,
                                        _controlFeedbackMessage.Throttle,
                                        _controlFeedbackMessage.AuxiliaryClutch,
                                        _controlFeedbackMessage.GearboxHighRatioIsEngaged );

                // Steering
                _controlFeedbackMessage.Steering = ControlSteeringFeedback();
                // Reverse
                _controlFeedbackMessage.Reverse = ControlReverseFeedback();
            }
            else
            {
                //--- Update VectorControlFeedback ---
                PopulateCommonFeedback( _vectorControlFeedbackMessage.ShaftEngagement,
                                        _vectorControlFeedbackMessage.PhysicalGearbox,
                                        _vectorControlFeedbackMessage.ForcedNeutral,
                                        _vectorControlFeedbackMessage.GearShiftInhibited,
                                        _vectorControlFeedbackMessage.UncommandedGearChange,
                                        _vectorControlFeedbackMessage.Throttle,
                                        _vectorControlFeedbackMessage.AuxiliaryClutch,
                                        _vectorControlFeedbackMessage.GearboxHighRatioIsEngaged );

                if ( HJTypes::Utilities::IsBoostRole( Context::JetRole() ) )
                {
                    // Boost Jets do not participate in VectoredControl and we are unable to calculate Vector
                    // Feedback (the JetModel and Throttle calibration has not been established),
                    // So we zero out the vector feedback here
                    _vectorControlFeedbackMessage.X = HJTypes::SignalBipolar::FromConstant( 0 );
                    _vectorControlFeedbackMessage.Y = HJTypes::SignalBipolar::FromConstant( 0 );
                }
                else
                {
                    JetModelManager::SRTToCartesian( ControlSteeringFeedback(), ControlReverseFeedback(),
                                                    ControlJetShaftSpeedFeedback(),
                                                    _vectorControlFeedbackMessage.X, _vectorControlFeedbackMessage.Y );
                }
            }

            const auto& outputController = PowertrainOutput::Controller();

            if ( !outputController.ExpectJetShaftRotation() || outputController.ElectricMachineIsInLocal() ||
                 // Mask jetshaft not rotating alarm whenever the "InputBrakeEngaged" is ACTIVE in all Shaft Brake Modes
                 ShaftBrakeManager::IsShaftBrakeEngaged() )
            {
                // Don't run the timer when we don't expect to see the shaft rotating, OR when the Electric
                // Machine (if fitted) is in Local: we give the operator who is using the ECS Local panel
                // the benefit of the doubt that whatever they are doing, they are doing on purpose.
                _stoppedTimer.Stop();
            }
            else
            {
                // Update the Stopped Timer based on the Shaft Speed.
                // Note: Using the Control Feedback Shaft Speed for this, not the Indication.
                HJTypes::RPM shaftRPM = ControlJetShaftSpeedFeedback();

                // We expect shaft rotation (within a certain time)
                // First determine whether the shaft is Stopped or Running if it's a numeric value
                if ( IsInRange( shaftRPM ) )
                {
                    if ( IsInRange( PropulsionControlParameters::JetShaftSpeedThreshold() ) &&
                        ( shaftRPM < PropulsionControlParameters::JetShaftSpeedThreshold().Value ) )
                    {
                        shaftRPM = HJTypes::RPM::Stopped;
                    }
                    else
                    {
                        // If we don't have a valid Threshold - default to "Running" (effectively disables the Alarm)
                        shaftRPM = HJTypes::RPM::Running;
                    }
                }
                // The shaft RPM should now be one of the special values
                switch ( shaftRPM )
                {
                    case HJTypes::RPM::Stopped:
                        if ( IsInRange( PropulsionControlParameters::CheckEngineStateDelay() ) )
                        {
                            _stoppedTimer.StartIfNotAlreadyRunning(
                                Convert::ToInteger( PropulsionControlParameters::CheckEngineStateDelay(), 1'000 ) );
                        }
                        break;
                    case HJTypes::RPM::Running:
                        _stoppedTimer.Stop();
                        break;
                    case HJTypes::RPM::NotFitted:
                    case HJTypes::RPM::Error:
                    case HJTypes::RPM::OutOfRange:
                    case HJTypes::RPM::OutOfRangeHigh:
                    case HJTypes::RPM::OutOfRangeLow:
                    case HJTypes::RPM::InvalidCalibration:
                    default:
                        // If the Shaft Speed is Invalid, cancel the timer. We don't know what
                        // the RPM is now. As far as raising an Alarm based off the stopped shaft,
                        // the operator will get an Alarm about invalid shaft speed anyway, they won't need another.
                        _stoppedTimer.Stop();
                        break;
                }
            }
        }
    }

    bool FeedbackManager::AllFeedbackSourcesUpdated()
    {
        return  _steeringUpdated && _reverseUpdated &&
            ( !Utilities::ElectricMachineOutputIsFitted( PropulsionControlParameters::PropulsionType() ) || _electricMachineUpdated );
    }

    HJTypes::PercentageBipolar FeedbackManager::ControlSteeringFeedback()
    {
        if ( !HJTypes::Utilities::RoleHasSteering( Context::JetRole() ) )
        {
            // For non-steerable Boost Jets - Steering Feedback is always dead-ahead
            return HJTypes::PercentageBipolar::FromConstant(0);
        }

        // 'Normal' Jet - convert to Polarised
        return _pjetSteering == nullptr ? HJTypes::PercentageBipolar::NotFitted
            : ConvertLinearToPolarised( _pjetSteering->LinearControlSteeringFeedback(), true );
    }

    HJTypes::PercentageBipolar FeedbackManager::ControlReverseFeedback()
    {
        if ( !HJTypes::Utilities::RoleHasReverse( Context::JetRole() ) )
        {
            // For Boost Jets - Reverse Feedback is determined by Shaft Engagement
            // Neutral = 0% (Zero-Speed) / Drive = 100% (Full Ahead)
            const auto shaftEngagementState = GearboxManager::Gear();
            if ( ( shaftEngagementState == HJTypes::GearboxState::AutoDrive ) ||
                 ( shaftEngagementState == HJTypes::GearboxState::Drive ) )
            {
                return HJTypes::PercentageBipolar::Maximum;
            }
            return HJTypes::PercentageBipolar( 0 );
        }

        // 'Normal' Jet - convert to Polarised
        return (nullptr == _pjetReverse) ? HJTypes::PercentageBipolar::NotFitted
                                         : ConvertLinearToPolarised( _pjetReverse->LinearControlReverseFeedback(), false );
    }

    HJTypes::RPM FeedbackManager::ControlJetShaftSpeedFeedback()
    {
        return _pjetSteering == nullptr ? HJTypes::RPM::NotFitted : _pjetSteering->ControlShaftSpeed();
    }

    bool FeedbackManager::ForceSteeringOpenLoopControlInBackup()
    {
        return ( PropulsionControlAdjustments::PropulsionLineForceOpenLoopBackup() == HJTypes::Discrete::On ) ||
            ( ( _pjetSteering != nullptr ) && !_pjetSteering->ControlClosedLoopControlIsOK() );
    }

    bool FeedbackManager::ForceReverseOpenLoopControlInBackup()
    {
        return ( PropulsionControlAdjustments::PropulsionLineForceOpenLoopBackup() == HJTypes::Discrete::On ) ||
            ( ( _pjetReverse != nullptr ) && !_pjetReverse->ControlClosedLoopControlIsOK() );
    }


    HJTypes::PercentageBipolar FeedbackManager::ConvertLinearToPolarised( HJTypes::Signal linearValue, bool isSteering )
    {
        if ( isSteering )
        {
            return ConvertLinearToPolarised( linearValue,
                                             PropulsionControlParameters::FullPortSteeringStroke(),
                                             PropulsionControlMeasurements::SteeringMidPosition(),
                                             PropulsionControlParameters::FullStarboardSteeringStroke() );
        }
        else
        {
            // ...Is Reverse
            // If this returns 'Error', then ConvertLinearToPolarised() will also return 'Error'
            auto highPoint = PropulsionOutputController::ReverseClearingIsEnabled() ? PropulsionOutputController::ReverseCutPosition()
                : PropulsionControlParameters::FullAheadStroke();

            return ConvertLinearToPolarised( linearValue,
                                             PropulsionControlParameters::FullReverseStroke(),
                                             PropulsionControlMeasurements::ReverseMidPosition(),
                                             highPoint );
        }
    }

    HJTypes::PercentageBipolar FeedbackManager::ConvertLinearToPolarised( HJTypes::Signal linearValue,
                                                                          HJTypes::PercentageUnipolar lowEnd,
                                                                          HJTypes::PercentageUnipolar mid,
                                                                          HJTypes::PercentageUnipolar highEnd )

    {
        // NOTE that we lose the specific out-of-range values if the `linearValue` is 'Out-Of-Range' or 'Out-Of-Range-Low' etc.
        // We preserve "Not Fitted", but if anything at all is wrong, this just returns 'Error'.
        // If you're interested in the specific error from the Sensor, look specifically at the Jet Feedback...
        HJTypes::PercentageBipolar feedback = ( HJTypes::Signal::NotFitted == linearValue ) ? HJTypes::PercentageBipolar::NotFitted
                                                                                            : HJTypes::PercentageBipolar::Error;

        if ( IsInRange( linearValue ) &&
             IsInRange( lowEnd ) && IsInRange( mid ) && IsInRange( highEnd ) &&
             ( lowEnd < mid ) && ( mid < highEnd ) )
        {
            if ( linearValue < lowEnd )
            {
                // Clamp to Min
                feedback = HJTypes::PercentageBipolar::NominalMinimum;
            }
            else if ( linearValue > highEnd )
            {
                // Clamp to Max
                feedback = HJTypes::PercentageBipolar::NominalMaximum;
            }
            else if ( linearValue > mid )
            {
                // Between mid and high Points
                feedback = ScaleTo<HJTypes::PercentageBipolar>( linearValue,
                                                                Convert::TypeTo<HJTypes::Signal>( mid ), Convert::TypeTo<HJTypes::Signal>( highEnd ),
                                                                Convert::ConstantTo<HJTypes::PercentageBipolar>( 0 ),
                                                                HJTypes::PercentageBipolar::NominalMaximum );
            }
            else
            {
                // Between low and mid Points
                feedback = ScaleTo<HJTypes::PercentageBipolar>( linearValue,
                                                                Convert::TypeTo<HJTypes::Signal>( lowEnd ), Convert::TypeTo<HJTypes::Signal>( mid ),
                                                                HJTypes::PercentageBipolar::NominalMinimum,
                                                                Convert::ConstantTo<HJTypes::PercentageBipolar>( 0 ) );
            }
        }
        return feedback;
    }


    bool FeedbackManager::ReverseIsInStream( bool defaultValue )
    {
        if ( _pjetReverse != nullptr )
        {
            // Do not apply a threshold to the cut position, it won't work on HJ364s.
            // However, we should still be fine for Trim Tabs without it.
            // http://hamctl/trac/ticket/7480
            auto reverseCut = Convert::TypeTo<HJTypes::Signal>( PropulsionOutputController::ReverseCutPosition(), false );
            auto reverseFeedback = _pjetReverse->LinearControlReverseFeedback();

            if ( IsInRange( reverseFeedback ) && IsInRange( reverseCut ) )
            {
                return ( reverseFeedback <= reverseCut );
            }
        }
        return defaultValue;
    }

    bool FeedbackManager::IsAtZeroSpeed( HJTypes::PercentageBipolar tolerance )
    {
        return IsWithinTolerance( ControlSteeringFeedback(), Zero<HJTypes::PercentageBipolar>, tolerance );
    }

    bool FeedbackManager::IsAtDeadAhead( HJTypes::PercentageBipolar tolerance )
    {
        return IsWithinTolerance( ControlReverseFeedback(), Zero<HJTypes::PercentageBipolar>, tolerance );
    }

    bool FeedbackManager::IsJetFreewheeling()
    {
        return _jetFreewheelingDetectionFilter.Value();
    }

    void FeedbackManager::CheckForFreewheeling()
    {
        const auto detectionTime = PropulsionControlParameters::JetShaftFreewheelingDetectionTime();
        if ( !IsInRange( PropulsionControlParameters::JetShaftFreewheelingDetectionShaftSpeed() ) ||
             !IsInRange( PropulsionControlParameters::JetShaftFreewheelingDetectionTime() ) ||
             ShaftBrakeManager::DisableFreewheelingDetection () )
        {
            _jetFreewheelingDetectionFilter.Update( false, 0 );
            return;
        }
        if (  ( _controlFeedbackMessage.ShaftEngagement == HJTypes::GearboxState::Neutral ) &&
             ( IsInRange( _indicationFeedbackMessage.JetShaftSpeed ) &&
             ( PropulsionControlParameters::JetShaftFreewheelingDetectionShaftSpeed() < _indicationFeedbackMessage.JetShaftSpeed ) ) )
        {
            _jetFreewheelingDetectionFilter.Update( true, detectionTime );
        }
        else
        {
            _jetFreewheelingDetectionFilter.Update( false, detectionTime );
        }

    }

    JetShaftRPM FeedbackManager::ExpectedDieselJetShaftRPM()
    {
        PhysicalThrottle throttleFeedback{ Convert::TypeTo<HJTypes::PercentageUnipolar>( ThrottleManager::ThrottleFeedback(), true ) };
        return JetShaftRPM{ JetModelManager::EngineThrottleToShaftRPM( throttleFeedback ) };
    }

    bool FeedbackManager::ReverseDuctThrottleInhibitIsActive()
    {
        // These values (and the algorithm) are pulled straight from MECS Shared/Demand.c
        // REV_IDLE_MIN/REV_IDLE_MAX were 40% and 60% on a 0-100 scale, so on a -100 to +100 scale
        // this is a difference of 20% from Zero-Speed:
        constexpr auto outputPositiveThreshold = Convert::ConstantTo<HJTypes::PercentageBipolar>( 20 );
        constexpr auto outputNegativeThreshold = Convert::ConstantTo<HJTypes::PercentageBipolar>( -20 );
        // From magic numbers: 0x88 and 0x78 which on a 0x00-0xFF scale equate to 53% and 47%,
        // so again on a -100 to +100 scale this is a difference of 6% from Zero-Speed:
        constexpr auto feedbackPositiveThreshold = Convert::ConstantTo<HJTypes::PercentageBipolar>( 6 );
        constexpr auto feedbackNegativeThreshold = Convert::ConstantTo<HJTypes::PercentageBipolar>( -6 );

        // If we have Reverse Duct Throttle Inhibit Enabled, and we're in Drive or don't have a gearbox,
        // and the In-Range Feedback shows that the Output and Feedback are on different
        // sides of the zero-speed point, hold the throttle low until the Reverse Duct
        // has a chance to get past the zero-speed point.
        if ( ( PropulsionControlParameters::ReverseDuctThrottleInhibitIsEnabled() ) &&
             ( ( _controlFeedbackMessage.ShaftEngagement == HJTypes::GearboxState::Drive ) ||
               ( _controlFeedbackMessage.ShaftEngagement == HJTypes::GearboxState::NotFitted ) ) )
        {
            auto reverseOutput = ConvertLinearToPolarised( Convert::TypeTo<HJTypes::Signal>( PropulsionOutputController::ReverseOutput() ),
                                                           false );
            auto reverseFeedback = ControlReverseFeedback();

            if ( ( IsInRange( reverseOutput ) ) && ( IsInRange( reverseFeedback ) ) )
            {
                bool outputIsPositive = ( reverseOutput > outputPositiveThreshold );
                bool outputIsNegative = ( reverseOutput < outputNegativeThreshold );

                bool feedbackIsPositive = ( reverseFeedback > feedbackPositiveThreshold );
                bool feedbackIsNegative = ( reverseFeedback < feedbackNegativeThreshold );

                if ( ( outputIsPositive && feedbackIsNegative ) ||
                     ( outputIsNegative && feedbackIsPositive ) )
                {
                    // Inhibit is active
                    return true;
                }
            }
        }

        // Not inhibited
        return false;
    }

    LinearThrottle FeedbackManager::ReverseDuctProtectionThrottleLimit()
    {
        // Note that on HJ364's the cutThreshold will be greater than 100%, so
        // this feature will silently fail to do anything.
        // http://hamctl/trac/ticket/7480
        // This was conceded as the best of our bad options for now...
        HJTypes::PercentageUnipolar reverseDuctProtectionThrottleMaximum = HJTypes::PercentageUnipolar::Maximum;
        {
            if ( auto reverseDuctProtectionThrottleLimit = PropulsionControlParameters::ReverseDuctProtectionThrottleLimit().Value;
                 IsInRange( reverseDuctProtectionThrottleLimit ) )
            {
                // This enforcement of the limit is defensive behaviour to ensure protection.
                if ( OperatingConditionManager::OperatingConditionState() == OperatingConditionSTM::State::Stopped )
                {
                    // PENDING: NCF:
                    // Considering the system behaviour, in order to enter Stopped then the reverse demand must have
                    // been zero speed, which would have enforced the Reverse Duct Protection Throttle Limit.
                    // However, this check is required because the behaviour of entering Stopped is indeterministic,
                    // which can result in the limit not being imposed.
                    reverseDuctProtectionThrottleMaximum = reverseDuctProtectionThrottleLimit;
                }
                else if ( auto reverseCut = Convert::TypeTo<HJTypes::Signal>( PropulsionOutputController::ReverseCutPosition(), false );
                          ( ( _controlFeedbackMessage.ShaftEngagement == HJTypes::GearboxState::Drive ) ||
                            ( _controlFeedbackMessage.ShaftEngagement == HJTypes::GearboxState::NotFitted ) ) &&
                          IsInRange( reverseCut ) )
                {
                    HJTypes::Signal reverseOutput = Convert::TypeTo<HJTypes::Signal>( PropulsionOutputController::ReverseOutput() );
                    HJTypes::Signal reverseFeedback = _pjetReverse == nullptr ? HJTypes::Signal::NotFitted
                        : _pjetReverse->LinearControlReverseFeedback();
                    // Protection is based on output AND feedback:
                    // If both output and feedback are in range take the worst case (lower) of the two,
                    // otherwise use what is good and if that is nothing then don't do anything at all.
                    HJTypes::Signal reverse;
                    if ( IsInRange( reverseOutput ) )
                    {
                        reverse = IsInRange( reverseFeedback ) ? Min( reverseOutput, reverseFeedback )
                            : reverseOutput;
                    }
                    else
                    {
                        reverse = IsInRange( reverseFeedback ) ? reverseFeedback
                            : HJTypes::Signal::Error;
                    }

                    HJTypes::Signal cutThreshold = reverseCut + _ReverseCutTolerance;
                    if ( IsInRange( reverse ) && IsInRange( cutThreshold ) )
                    {
                        if ( reverse <= cutThreshold )
                        {
                            // Reverse is below the cut (i.e. in the stream), apply the protection
                            reverseDuctProtectionThrottleMaximum = reverseDuctProtectionThrottleLimit;
                        }
                        else if ( reverse >= ( HJTypes::Signal::NominalMaximum - _ReverseCutTolerance ) )
                        {
                            // Top-end dead-band so a reverse duct that is not quite at 100% doesn't restrict the throttle
                            reverseDuctProtectionThrottleMaximum = HJTypes::PercentageUnipolar::NominalMaximum;
                        }
                        else
                        {
                            // Transition between out of the stream and fully up
                            reverseDuctProtectionThrottleMaximum = static_cast<HJTypes::PercentageUnipolar>
                                ( reverseDuctProtectionThrottleLimit +
                                  ( ( reverse - cutThreshold ) * ( HJTypes::PercentageUnipolar::NominalMaximum - reverseDuctProtectionThrottleLimit ) /
                                    ( HJTypes::Signal::NominalMaximum - _ReverseCutTolerance - cutThreshold ) ) );
                        }
                    }
                }
            }
        }

        return LinearThrottle{ reverseDuctProtectionThrottleMaximum };
    }
}
// namespace AVX3
