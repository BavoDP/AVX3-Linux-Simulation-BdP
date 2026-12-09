/// ThrottleManager
///

// Includes
#include "ThrottleManager.h"
#include "PropulsionControlParameters.h"
#include "PropulsionControlAdjustments.h"
#include "PropulsionOutputController.h"
#include "FeedbackManager.h"
#include "GearboxManager.h"
#include "Utilities.h"
#include "DIO.h"

#include "HJHAL/HAL.h"
#include "OperatingConditionManager.h"
#include "MuxManager.h"
#include "Context.h"
#include "EngineStateManager.h"

#include "HamRTime/Diagnostics/Trace.h"
#include "HamRTime/Math/Math.h"
#include "HJDataUtilities/Convert.h"

#include "AVX3SystemModel/Layout/PropulsionLine/PropulsionLine.h"

using namespace HamJet::Protocols;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::RTE::Math;
using namespace HamJet::RTE::Utilities;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Drivers;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Models;

namespace
{
    bool SuccessfulOrNotConfigured( Discrete value )
    {
        return ( value == Discrete::On ) || ( value == Discrete::NotFitted );
    }
}

// Defines & Macros

namespace AVX3
{
    // Types

    // External Functions & Data

    // Global data

    // Local data
    bool ThrottleManager::_throttleSelectIsWiredToIncrementDecrement = false;
    bool ThrottleManager::_useInternalThrottleSwitching = false;

    static_assert( ThrottleManager::ThrottleManagerMonitorThrottlesPollIntervalInMs == 100, "Leaky bucket here assumes 100 ms poll time." );
    // The selected throttle is NOT IncDec and condition is present for more than 300 ms, heal immediately.
    // The motivation for this leaky bucket is to mask off transient faults after switching the Mux #8541.
    // This is moved from PropulsionLineErrorControllerData for #10131.
    // There are internal classes relying on this. Apply leaky bucket on this instead.
    InstantlyHealingLeakyBucket ThrottleManager::_throttleControl( 31, 10 );

    ThrottleActuatorBuilder* ThrottleManager::_pprimaryThrottleBuilder = nullptr;
    ThrottleActuator* ThrottleManager::_pprimaryThrottle = nullptr;
    HWMap::OutputPin ThrottleManager::_primaryEnableOutput = ( HWMap::OutputPin )HWMap::ChannelNone;
    HWMap::OutputPin ThrottleManager::_primaryEnableAlternate = ( HWMap::OutputPin )HWMap::ChannelNone;

    ThrottleActuatorBuilder* ThrottleManager::_psecondaryThrottleBuilder = nullptr;
    ThrottleActuator* ThrottleManager::_psecondaryThrottle = nullptr;
    HWMap::OutputPin ThrottleManager::_secondaryEnableOutput = ( HWMap::OutputPin )HWMap::ChannelNone;
    HWMap::OutputPin ThrottleManager::_secondaryEnableAlternate = ( HWMap::OutputPin )HWMap::ChannelNone;

    ThrottleActuator* ThrottleManager::_pselectedThrottle = nullptr;

    HJTypes::ThrottleSurface ThrottleManager::_selectedThrottleSurface = HJTypes::ThrottleSurface::Invalid;

    PercentageUnipolar ThrottleManager::_lastThrottleOutput = PercentageUnipolar::Error;
    HamJet::RTE::Timing::ExpiryTimer ThrottleManager::_outputControllerExpiry;

    ErrorNo ThrottleManager::Status = ErrorNotInitialised;

    ResistanceVeryLow ThrottleManager::_shuntResistance = ResistanceVeryLow::NotFitted;


    // Constant data

    // Local Functions

    // Class Implementation

    void ThrottleManager::Init( HWMap::OutputPin primaryEnablePower,
                                HWMap::OutputPin secondaryEnablePower,
                                HWMap::OutputPin primaryEnableOutput,
                                HWMap::OutputPin secondaryEnableOutput,
                                HWMap::OutputPin primaryEnableAlternate,
                                HWMap::OutputPin secondaryEnableAlternate,
                                ThrottleActuatorBuilder& primaryThrottleBuilder,
                                ThrottleActuatorBuilder& secondaryThrottleBuilder,
                                HamJet::Types::HJTypes::ResistanceVeryLow shuntResistance )
    {
        // RELEASE2: NCF: Not implementing:
        //   * Engine disengage switch/input
        _DEBUG_ASSERT_( primaryEnablePower != ( HWMap::OutputPin )HWMap::ChannelNone );
        _DEBUG_ASSERT_( secondaryEnablePower != ( HWMap::OutputPin )HWMap::ChannelNone );
        _DEBUG_ASSERT_( primaryEnableOutput != ( HWMap::OutputPin )HWMap::ChannelNone );
        _DEBUG_ASSERT_( secondaryEnableOutput != ( HWMap::OutputPin )HWMap::ChannelNone );

        // NOTE: It is legitimate for 'primaryEnableAlternate' and 'secondaryEnableAlternate'
        // to be (HWMap::OutputPin)HWMap::ChannelNone - they're only on the PCU v2.

        (void)HAL::WritePin( primaryEnablePower, true, true );
        (void)HAL::WritePin( secondaryEnablePower, true, true );

        // Turn these off and leave these off until configured and needed
        if ( primaryEnableAlternate != ( HWMap::OutputPin )HWMap::ChannelNone )
        {
            (void)HAL::WritePin( primaryEnableAlternate, false, true );
        }
        if ( secondaryEnableAlternate != ( HWMap::OutputPin )HWMap::ChannelNone )
        {
            (void)HAL::WritePin( secondaryEnableAlternate, false, true );
        }

        _primaryEnableOutput = primaryEnableOutput;
        _secondaryEnableOutput = secondaryEnableOutput;
        _primaryEnableAlternate = primaryEnableAlternate;
        _secondaryEnableAlternate = secondaryEnableAlternate;

        _pprimaryThrottleBuilder = &primaryThrottleBuilder;
        _psecondaryThrottleBuilder = &secondaryThrottleBuilder;

        _shuntResistance = shuntResistance;

        // Await the Parameters before Initialising the Throttle Actuators
        Status = ErrorDefaulted;
    }

    PhysicalThrottle ThrottleManager::ThrottleOutput()
    {
        return PhysicalThrottle{ _lastThrottleOutput };
    }

    Signal ThrottleManager::ThrottleFeedback()
    {
        return ( _pselectedThrottle != nullptr ) ? _pselectedThrottle->Feedback()
                                                 : Signal::NotFitted;
    }

    void ThrottleManager::HandleNewParametersLoaded()
    {
        // We assume that the ModelManager will only call this handler when Stopped or NonFunctional.
        _DEBUG_ASSERT_( ( OperatingConditionManager::OperatingConditionState() == OperatingConditionSTM::State::Stopped ) ||
                        ( OperatingConditionManager::OperatingConditionState() == OperatingConditionSTM::State::FunctionalInitialisation ) ||
                        ( OperatingConditionManager::OperatingConditionState() == OperatingConditionSTM::State::NonFunctionalWithCriticalFaults ) );

        if ( ( ( OperatingConditionManager::OperatingConditionState() == OperatingConditionSTM::State::Stopped ) ||
               ( OperatingConditionManager::OperatingConditionState() == OperatingConditionSTM::State::FunctionalInitialisation ) ||
               ( OperatingConditionManager::OperatingConditionState() == OperatingConditionSTM::State::NonFunctionalWithCriticalFaults ) ) &&
             ( Status != ErrorNo::ErrorNotInitialised ) )
        {
            Status = InitialiseThrottleActuators() ? ErrorOK : ErrorInvalid;

            Debug::WriteLineIf( _Debug, "ThrottleManager::HandleNewParametersLoaded - Status = %d", Status );
        }
    }

    bool ThrottleManager::InitialiseThrottleActuators()
    {
        bool success = true;

        // This should not be called before Init!
        _TRACE_ASSERT_( ( _pprimaryThrottleBuilder != nullptr ) &&
                        ( _psecondaryThrottleBuilder != nullptr ) );

        if ( InternalThrottleSwitchingIsSupported(
                 PropulsionControlParameters::SecondaryThrottleOutputIsFitted(),
                 PropulsionControlParameters::PrimaryAndSecondaryThrottlesAreSimultaneous(),
                 PropulsionControlParameters::ThrottleSelectIsWiredToIncrementDecrement() ) )
        {
            _useInternalThrottleSwitching = PropulsionControlParameters::UseInternalThrottleSwitching();
        }
        else
        {
            _useInternalThrottleSwitching = false;
        }

        _pprimaryThrottle = _pprimaryThrottleBuilder->Make(
            PropulsionControlParameters::PrimaryThrottleOutputType(),
            PropulsionControlParameters::PrimaryThrottleMinimumVoltage(),
            PropulsionControlParameters::PrimaryThrottleMaximumVoltage(),
            PropulsionControlParameters::PrimaryThrottleMinimumCurrent(),
            PropulsionControlParameters::PrimaryThrottleMaximumCurrent(),
            PropulsionControlParameters::PrimaryThrottleMinimumDutyCycle(),
            PropulsionControlParameters::PrimaryThrottleMaximumDutyCycle(),
            PropulsionControlParameters::PrimaryThrottleMinimumFrequency(),
            PropulsionControlParameters::PrimaryThrottleMaximumFrequency(),
            _shuntResistance );

        if ( _useInternalThrottleSwitching )
        {
            // Create a replica of the Primary Throttle
            _psecondaryThrottle = _psecondaryThrottleBuilder->Make(
                PropulsionControlParameters::PrimaryThrottleOutputType(),
                PropulsionControlParameters::PrimaryThrottleMinimumVoltage(),
                PropulsionControlParameters::PrimaryThrottleMaximumVoltage(),
                PropulsionControlParameters::PrimaryThrottleMinimumCurrent(),
                PropulsionControlParameters::PrimaryThrottleMaximumCurrent(),
                PropulsionControlParameters::PrimaryThrottleMinimumDutyCycle(),
                PropulsionControlParameters::PrimaryThrottleMaximumDutyCycle(),
                PropulsionControlParameters::PrimaryThrottleMinimumFrequency(),
                PropulsionControlParameters::PrimaryThrottleMaximumFrequency(),
                _shuntResistance );
        }
        else
        {
            _psecondaryThrottle = _psecondaryThrottleBuilder->Make(
                PropulsionControlParameters::SecondaryThrottleOutputType(),
                PropulsionControlParameters::SecondaryThrottleMinimumVoltage(),
                PropulsionControlParameters::SecondaryThrottleMaximumVoltage(),
                PropulsionControlParameters::SecondaryThrottleMinimumCurrent(),
                PropulsionControlParameters::SecondaryThrottleMaximumCurrent(),
                PropulsionControlParameters::SecondaryThrottleMinimumDutyCycle(),
                PropulsionControlParameters::SecondaryThrottleMaximumDutyCycle(),
                PropulsionControlParameters::SecondaryThrottleMinimumFrequency(),
                PropulsionControlParameters::SecondaryThrottleMaximumFrequency(),
                _shuntResistance );
        }

        // Disable the output if there are no actuators (considers the rebinding case where
        // a throttle was fitted but now isn't)
        // and clear any latched faults from the now present actuators.
        // If the fault is still present it will just work itself out again.
        if ( _pprimaryThrottle == nullptr )
        {
            success = false;
            HAL::WritePin( _primaryEnableOutput, false, true );
        }
        else
        {
            _pprimaryThrottle->ResetFault();
        }

        if ( _psecondaryThrottle == nullptr )
        {
            success &= ( ( PropulsionControlParameters::SecondaryThrottleOutputType() == ThrottleType::NotFitted ) &&
                         ( !_useInternalThrottleSwitching ) );
            HAL::WritePin( _secondaryEnableOutput, false, true );
        }
        else
        {
            _psecondaryThrottle->ResetFault();
        }

        _throttleSelectIsWiredToIncrementDecrement = PropulsionControlParameters::ThrottleSelectIsWiredToIncrementDecrement();

        SetThrottleActuators( PercentageUnipolar::Minimum,
                              false, false );
        success &= SetSelectedThrottle( ThrottleSurface::Primary );

        return success;
    }

    void ThrottleManager::HandlePropulsionOutputUpdated( SystemModels::AVX3::PropulsionOutputController& propulsionOutputController,
                                                         const SystemModels::AVX3::SourceEvents& eventFlags )
    {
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
        // We assume that SourceManager checks the OperatingCondition is Operational before updating
        // Sources and triggering this Trigger.
        _DEBUG_ASSERT_( OperatingConditionManager::IsOperational() );

        _outputControllerExpiry.Start( _OutputExpiryTime );

        SetThrottleActuators( propulsionOutputController.ThrottleOutput().Value( PercentageUnipolar::Error ),
                              propulsionOutputController.ThrottleIncrementOutput().Value( false ),
                              propulsionOutputController.ThrottleDecrementOutput().Value( false ) );
    }

    void ThrottleManager::MonitorExpiries()
    {
        if ( _outputControllerExpiry.IsExpired() )
        {
            Debug::WriteLineIf( _Debug, "ThrottleManager::MonitorExpiries - Output Controller Expiry Is Expired" );

            // Don't check the OperatingCondition here as we want to set
            // the Throttle to Error so the fault flags are set
            SetThrottleActuators( PercentageUnipolar::Error,
                                  false, false );
        }
    }

    void ThrottleManager::MonitorThrottles()
    {
        // An Invalid selection would leave the Throttles in the same state as they were before,
        // however it may interfere with monitoring, especially when not Operational or when losing the Mux.
        // http://hamctl/trac/ticket/7509
        ThrottleSurface selectedThrottle = _selectedThrottleSurface;

        if ( !MuxManager::HaveMux() || EngineStateManager::EngineInLocal() )
        {
            // Clear any latched faults when we don't have the Mux, or when the Engine is in Local.
            // If we don't have the Mux we have no idea what's going on, so should re-evaluate when we get control.
            // If the Engine is in Local anything goes! We may have even been unplugged!
            if ( _pprimaryThrottle != nullptr )
            {
                _pprimaryThrottle->ResetFault();
                _pprimaryThrottle->ClearDiagnostics();
            }
            if ( _psecondaryThrottle != nullptr )
            {
                _psecondaryThrottle->ResetFault();
                _psecondaryThrottle->ClearDiagnostics();
            }
        }
        else
        {
            // Only switch the throttles when we're operational, but Update them either way.
            // If we're Stopped and handling a PropulsionLineSetupThrottleOutputCommand,
            // we can't second guess the commanded throttle surface. But we still want to monitor for faults.
            // PENDING: This will need to take into account manual throttle selection in future,
            // which will also clear any Latched Faults on activation.
            bool throttleSelectionIsAutomatic = OperatingConditionManager::IsOperational();

            // Only latch the selected throttle fault if we're automatically switching between Primary and Secondary
            // The switch to Increment Decrement is manually triggered off the Propulsion Line Mode, and so
            // the ping-ponging the latching is designed to prevent cannot occur.
            bool latchSelectedThrottleFault = ( throttleSelectionIsAutomatic &&
                                                !_throttleSelectIsWiredToIncrementDecrement );

            bool primaryThrottleIsOK = UpdateAndCheckThrottleActuator( _pprimaryThrottle, latchSelectedThrottleFault );
            bool secondaryThrottleIsOK = UpdateAndCheckThrottleActuator( _psecondaryThrottle, latchSelectedThrottleFault );

            if ( throttleSelectionIsAutomatic )
            {
                selectedThrottle = PreferredThrottleSurface( primaryThrottleIsOK, secondaryThrottleIsOK );
            }

            (void)SetSelectedThrottle( selectedThrottle );
        }

        // Only check whether the selected throttle has control when we're acting on Primary or Secondary throttle.
        // Even though in the case of no throttle control we might technically be able to regain it using
        // Increment/Decrement (if configured), we want the No Throttle Control Alarm to stay active for the duration of the trip.
        if ( selectedThrottle != ThrottleSurface::IncrementDecrement )
        {
            // Check this only after switching throttles to avoid throwing and immediately healing a fault
            _throttleControl.Update( !SelectedThrottleCanProvideControl() );
        }

        /// Unlatch and clear both throttle actuators when the fault on Primary clears when Primary is the selected throttle.
        /// This will avoid ping-ponging in a fault scenario but allows healing of the fault when it clears.
        /// This is especially required for Current Throttles where the ECU will open-circuit the Throttle when the engine is turned off.
        /// This is still recognised as a Fault, but it must heal (and restore redundancy) once the engine is re-started.
        if ( selectedThrottle == ThrottleSurface::Primary )
        {
            // Just clear the latched fault (side-effect free if no latched fault).
            // Do not Reset the Fault as that would also clear the internal leaky bucket, making fault detection impossible!
            if ( ( _pprimaryThrottle != nullptr ) &&
                 ( !_pprimaryThrottle->HasFaultNow() ) )
            {
                _pprimaryThrottle->ClearLatchedFault();

                // For the selected throttle to be Primary, with a Latched Fault on Secondary, requires having been forced to Secondary
                // with a latched fault on Primary, then encountering a Fault on Secondary and switching back to Primary.
                // So at this point, "re-load" the redundant secondary throttle now, to avoid a persistent Loss of Redundancy.
                // Note that this DOES reset the fault, as the throttle actuator will not be monitored while not selected in the case of
                // Current, Frequency and PWM Throttles. So just clearing the latch may not actually clear the fault.
                // PENDING: Manual Throttle selection may throw a spanner in this logic, take care.
                if ( _psecondaryThrottle != nullptr )
                {
                    _psecondaryThrottle->ResetFault();
                }
            }
        }

    }

    bool ThrottleManager::HandlePropulsionLineSetupThrottleOutputCommand(
        const AVX3Protocol::PropulsionLineSetupThrottleOutputParameterPairs& fields,
        NMEA2000Protocol::AcknowledgeGroupFunction & ack )
    {
        if ( !fields.Throttle.IsRelevant() || !fields.Time.IsRelevant() || !fields.ThrottleSurface.IsRelevant() )
        {
            // Incomplete Command - Throttle, Time and Surface MUST be specified
            ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorIncompleteParameters;
        }
        else if ( OperatingConditionManager::OperatingConditionState() != OperatingConditionSTM::State::Stopped )
        {
            // We are not 'Stopped' - don't let anyone fiddle with the Throttle!
            ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::AccessDenied;
        }
        else if ( !MuxManager::HaveMux() )
        {
            // Don't have the Mux. Gonna fail so don't even try
            ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::CurrentlyUnavailable;
        }
        else if ( !IsValid( fields.ThrottleSurface.GetValue() ) )
        {
            // Not a valid Throttle Surface
            ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorInvalidParameter;
        }
        else if ( ( fields.ThrottleSurface.GetValue() == ThrottleSurface::IncrementDecrement ) )
        {
            // While a possibility in future, controlling the Increment Decrement Throttle Actuator is not currently supported.
            // Note that earlier versions of the software will interpret "IncrementDecrement" as "NotFitted",
            // and will return HJErrorInvalidParameter instead.
            ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::RequestOrCommandNotSupported;
        }
        else if ( ( ( fields.ThrottleSurface.GetValue() == ThrottleSurface::Primary ) && ( _pprimaryThrottle == nullptr ) ) ||
                  ( ( fields.ThrottleSurface.GetValue() == ThrottleSurface::Secondary ) && ( _psecondaryThrottle == nullptr ) ) )
        {
            // Haven't set-up the Throttle! Nothing to play with!
            ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::RequestOrCommandNotSupported;
        }
        else if ( !IsInRange( fields.Throttle.GetValue() ) ||
                  !IsInRange( fields.Time.GetValue() ) ||
                  ( fields.Time.GetValue() > _ThrottleCommandMaxExpiryTime ) )
        {
            // Not a valid Throttle Demand or Time or Time too big to be taken seriously
            ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorInvalidParameter;
            // Fall back to 'Idle' on invalid value
            SetThrottleActuators( PercentageUnipolar::Minimum,
                                  false, false );
        }
        else
        {
            // Everything is awesome. Hooray!
            (void)SetSelectedThrottle( fields.ThrottleSurface.GetValue() );
            // Still adhere to the Safe Throttle limiting, there is no special treatment for commands.
            // PENDING: FP Merge: This syntactically merged from standard AVX fine, but is semantically not quite right.
            // The MaximumSafeThrottle from the Gearbox and Feedback Managers is relative to the Jet Shaft RPM span.
            // The Throttle Actuator output being commanded here is relative to the Throttle Interface span.
            // These are identical if the throttle response is linear, but will be different when it is not.
            // The entire role of this command is to determine what the throttle response is, so at this point
            // the system does not necessarily know what the engine response is so cannot actually set the correct limit.
            // This only works prior to EHX if the Parameters are chosen assuming a certain engine response, or treating the difference as tolerable.
            // In EHX the engine response is no longer assumed, so the Parameters will (hopefully) be chosen with respect to actual shaft RPM.
            // But this does mean that the MaximumSafeThrottle that it is possible to command WILL be different from the MaximumSafeThrottle
            // that is achievable during operation.
            // A solution for EHX could be to get Field Support to use the lower of the Reverse Duct Throttle Protection Limit as a % of RPM,
            // and the Static Cavitation Protection Coefficient C (which is RPM), in the exact same way that the Upper Jet Shaft Speed Limit is.
            // All that being said, it's probably in the ballpark and we're expecting Aria to be the only H&S EHX vessel for a little while yet.
            // So this is being left in but deserves a revisit, especially when merged to trunk.
            SetThrottleActuators( Min( LinearThrottle{ fields.Throttle.GetValue() },
                                       GearboxManager::MaximumSafeThrottle(),
                                       FeedbackManager::MaximumSafeThrottle( true, LinearThrottle{ PercentageUnipolar::Minimum } ) ).Value,
                                  false, false );

            static_assert( TimeInterval::Scale == 1000, "Invalid assumption that 'Time, Interval' is effectively in ms" );
            _outputControllerExpiry.Start( fields.Time.GetValue() );

            ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::NoErrorAckOK;
        }

        Debug::WriteLineIf( _Debug, "%s - PGNErrorCode = %s", __FUNCTION__, NMEA2000Types::ToString( ack.PGNErrorCode ) );

        // This is a Command - we ALWAYS send an Ack
        return true;
    }

    bool ThrottleManager::PrimaryThrottleActuatorHasFault()
    {
        // Not having a primary throttle is a fault, unless we have Electric-Only Propulsion (no Engine)
        if ( Utilities::PropulsionIsElectricOnly( PropulsionControlParameters::PropulsionType() ) )
        {
            return false;
        }
        return ( _pprimaryThrottle == nullptr ) || _pprimaryThrottle->HasFault();
    }

    bool ThrottleManager::SecondaryThrottleActuatorHasFault()
    {
        // Secondary throttles are optional
        return ( _psecondaryThrottle != nullptr ) && _psecondaryThrottle->HasFault();
    }

    bool ThrottleManager::ThrottleControlFaultIsPresent()
    {
        return !Utilities::PropulsionIsElectricOnly( PropulsionControlParameters::PropulsionType() ) && _throttleControl.IsFaulty();
    }

    const char* ThrottleManager::ThrottleParametersAreSupported( const ThrottleManagerParameterData& parameters,
                                                                 const ThrottleManagerConfigurationData& configuration )
    {
        // This should not be called before Init!
        _TRACE_ASSERT_( ( _pprimaryThrottleBuilder != nullptr ) &&
                        ( _psecondaryThrottleBuilder != nullptr ) );

        // Run a gauntlet of checks and early return with the diagnostic if they fail.
        // This function should never change the state of the ThrottleManager, so it should be safe to return anywhere.
        if ( ( configuration.UseInternalThrottleSwitching ) &&
             ( !InternalThrottleSwitchingIsSupported(
                configuration.SecondaryThrottleOutputIsFitted,
                configuration.PrimaryAndSecondaryThrottlesAreSimultaneous,
                configuration.ThrottleSelectIsWiredToIncrementDecrement ) ) )
        {
            return "Throttle: "
                "Internal Switching not supported with a Secondary Throttle specified, Simultaneous Output, "
                "or with a Select Switch wired to Inc-Dec";
        }

        // Must have a primary throttle, and must have a secondary if the outputs are Simultaneous
        if ( configuration.PrimaryThrottleOutputType == ThrottleType::NotFitted )
        {
            return "Throttle: Must specify a Primary Throttle";
        }

        if ( ( configuration.PrimaryAndSecondaryThrottlesAreSimultaneous ) &&
             ( !configuration.SecondaryThrottleOutputIsFitted ) )
        {
            return "Throttle: Must specify a Secondary Throttle for Simultaneous Output";
        }

        if ( !_pprimaryThrottleBuilder->ParametersAreSupported( configuration.PrimaryThrottleOutputType,
                                                                parameters.PrimaryThrottle.VoltageMinimum,
                                                                parameters.PrimaryThrottle.VoltageMaximum,
                                                                parameters.PrimaryThrottle.CurrentMinimum,
                                                                parameters.PrimaryThrottle.CurrentMaximum,
                                                                parameters.PrimaryThrottle.PWMMinimum,
                                                                parameters.PrimaryThrottle.PWMMaximum,
                                                                parameters.PrimaryThrottle.PWMVoltage,
                                                                parameters.PrimaryThrottle.PWMFrequency,
                                                                parameters.PrimaryThrottle.FrequencyMinimum,
                                                                parameters.PrimaryThrottle.FrequencyMaximum,
                                                                parameters.PrimaryThrottle.FrequencyVoltage ) )
        {
            return "Throttle: Unsupported Primary Throttle Parameters";
        }

        if ( configuration.SecondaryThrottleOutputIsFitted )
        {
            // If we have a Secondary Throttle and the switch is wired to Inc-Dec, it must be Simultaneous,
            // otherwise there will be no way to actually enable the secondary throttle!
            if ( ( configuration.ThrottleSelectIsWiredToIncrementDecrement ) &&
                 ( !configuration.PrimaryAndSecondaryThrottlesAreSimultaneous ) )
            {
                return "Throttle: Inc-Dec Throttle Select with a Secondary Throttle Fitted must also specify Simultaneous Output";
            }

            if ( !_psecondaryThrottleBuilder->ParametersAreSupported( configuration.SecondaryThrottleOutputType,
                                                                      parameters.SecondaryThrottle.VoltageMinimum,
                                                                      parameters.SecondaryThrottle.VoltageMaximum,
                                                                      parameters.SecondaryThrottle.CurrentMinimum,
                                                                      parameters.SecondaryThrottle.CurrentMaximum,
                                                                      parameters.SecondaryThrottle.PWMMinimum,
                                                                      parameters.SecondaryThrottle.PWMMaximum,
                                                                      parameters.SecondaryThrottle.PWMVoltage,
                                                                      parameters.SecondaryThrottle.PWMFrequency,
                                                                      parameters.SecondaryThrottle.FrequencyMinimum,
                                                                      parameters.SecondaryThrottle.FrequencyMaximum,
                                                                      parameters.SecondaryThrottle.FrequencyVoltage ) )
            {
                return "Throttle: Unsupported Secondary Throttle Parameters";
            }
        }

        {
            bool outputInRange = ( parameters.ThrottleOutputMinimum >= PercentageUnipolar::Minimum );
            outputInRange &= ( parameters.ThrottleOutputMinimum < parameters.ThrottleOutputMaximum );
            outputInRange &= ( parameters.ThrottleOutputMaximum <= PercentageUnipolar::Maximum );
            if ( !outputInRange )
            {
                return "Throttle: Unsupported Throttle Output specification";
            }
        }

        // Made it through the gauntlet, nullptr means no worries.
        return nullptr;
    }

    HJTypes::ThrottleSurface ThrottleManager::SelectedThrottleSurface()
    {
        return _selectedThrottleSurface;
    }

    const ThrottleActuatorDiagnostics& ThrottleManager::PrimaryThrottleActuatorDiagnostics()
    {
        if ( _pprimaryThrottle == nullptr )
        {
            return DefaultThrottleActuatorDiagnostics;
        }
        else
        {
            return _pprimaryThrottle->Diagnostics();
        }
    }

    const ThrottleActuatorDiagnostics& ThrottleManager::SecondaryThrottleActuatorDiagnostics()
    {
        if ( _psecondaryThrottle == nullptr )
        {
            return DefaultThrottleActuatorDiagnostics;
        }
        else
        {
            return _psecondaryThrottle->Diagnostics();
        }
    }

    PercentageUnipolar ThrottleManager::AdjustThrottleOutput( PercentageUnipolar throttleOutput )
    {
        PercentageUnipolar minimumOutput = Utilities::AddWithClamp( PropulsionControlParameters::ThrottleOutputMinimum().Value,
                                                                    PropulsionControlAdjustments::ThrottleOutputMinimumAdjustment() );

        PercentageUnipolar maximumOutput = Utilities::AddWithClamp( PropulsionControlParameters::ThrottleOutputMaximum().Value,
                                                                    PropulsionControlAdjustments::ThrottleOutputMaximumAdjustment() );
        if ( IsValid( minimumOutput ) &&
             IsValid( maximumOutput ) &&
             IsValid( throttleOutput ) &&
             ( minimumOutput < maximumOutput ) )
        {
            return Convert::ScaleToReducedRange( throttleOutput, minimumOutput, maximumOutput );
        }
        else
        {
            // Do nothing
        }
        return PercentageUnipolar::Error;
    }

    void ThrottleManager::SetThrottleActuators( PercentageUnipolar output,
                                                bool increment, bool decrement )
    {
        PercentageUnipolar throttle = PercentageUnipolar::Error;
        if ( IsInRange( output ) )
        {
            // Record the output BEFORE we adjust it for the hardware.
            // This is so that anyone who asks gets told the full range value instead of the adjusted clipped value going to the hardware.
            // This is so that things listening to this value don't have to know the throttle Parameters and Adjustment to figure out what the
            // minimum, maximum and idle values are.
            // See Changeset:6506 (http://hamctl/trac/changeset/6506/Software) / Review:368 (http://hamctl/reviews/r/368/)
            _lastThrottleOutput = output;
            // Now translate the requested Output to what that means for our specific Engine Interface...
            throttle = AdjustThrottleOutput( output );
        }
        // Set all Throttle Actuators (if they exist)
        // The Actuators will handle Error cases themselves.
        if ( _pprimaryThrottle != nullptr )
        {
            _pprimaryThrottle->SetThrottle( throttle );
        }
        if ( _psecondaryThrottle != nullptr )
        {
            _psecondaryThrottle->SetThrottle( throttle );
        }

        // The Increment Decrement Throttle is always attempted to be driven even if not configured,
        // to support the possibility of (with an external manual switch) triple redundant throttles.
        (void)DIO::WriteMultipleOutputsDeferred(
            {
                { OutputFunction::IncrementThrottle, increment },
                { OutputFunction::DecrementThrottle, decrement }
            } );
    }

    ThrottleSurface ThrottleManager::PreferredThrottleSurface( bool primaryIsOK, bool secondaryIsOK )
    {
        // Prefer the Primary Throttle unless it's bad and we have a good secondary throttle to change to
        // Note: Automatic Throttle Surface Selection only chooses between Primary and Secondary.
        // If the Throttle Select Switch is wired to Increment Decrement surface rather than Secondary,
        // it will always be switched to when in Local or Backup (whether there is a Fault on Primary or not)..
        ThrottleSurface selection = ThrottleSurface::Primary;

        if ( _throttleSelectIsWiredToIncrementDecrement )
        {
            if ( ( PropulsionOutputController::Mode() == PropulsionLineMode::Local ||
                   PropulsionOutputController::Mode() == PropulsionLineMode::Backup ) )
            {
                selection = ThrottleSurface::IncrementDecrement;
            }
            else
            {
                // Leave in Primary, even if it's faulty as the Increment Decrement Surface is only usable when in Local or Backup.
            }
        }
        else if ( !primaryIsOK && secondaryIsOK )
        {
            selection = ThrottleSurface::Secondary;
        }
        else
        {
            // Leave in Primary as Secondary isn't a better choice, even if Primary is faulty
        }

        return selection;
    }

    bool ThrottleManager::SetSelectedThrottle( ThrottleSurface selected )
    {
        // Primary and Secondary throttles are always set so just need to change the throttle select pin and maybe the output enables
        bool throttleSelected = false;

        switch ( selected )
        {
            case ThrottleSurface::Primary:
                throttleSelected = ( _pprimaryThrottle != nullptr ) &&
                                   // PENDING:(WLF:) This may need to be conditioned by whether or not the Throttle
                                   // is an 'Open-Drain' type (applies to Frequency or PWM). Need to check with the
                                   // Hardware Team...
                                   HAL::WritePin( _primaryEnableOutput, true, true ) &&
                                   SetThrottleSelectSwitch( true ) &&
                                   HAL::WritePin( _secondaryEnableOutput,
                                                  PropulsionControlParameters::PrimaryAndSecondaryThrottlesAreSimultaneous(),
                                                  true );

                _pselectedThrottle = throttleSelected ? _pprimaryThrottle : nullptr;
                break;

            case ThrottleSurface::Secondary:
                // This should only be called if the Throttle Select switch is wired such that it switches
                // between Primary and Secondary.
                _DEBUG_ASSERT_( _throttleSelectIsWiredToIncrementDecrement == false );
                throttleSelected = ( _psecondaryThrottle != nullptr ) &&
                                   // PENDING:(WLF:) This may need to be conditioned by whether or not the Throttle
                                   // is an 'Open-Drain' type (applies to Frequency or PWM). Need to check with the
                                   // Hardware Team...
                                   HAL::WritePin( _secondaryEnableOutput, true, true ) &&
                                   SetThrottleSelectSwitch( false ) &&
                                   HAL::WritePin( _primaryEnableOutput,
                                                  PropulsionControlParameters::PrimaryAndSecondaryThrottlesAreSimultaneous(),
                                                  true );

                _pselectedThrottle = throttleSelected ? _psecondaryThrottle : nullptr;
                break;

            case ThrottleSurface::IncrementDecrement:
                // This should only be called if the Throttle Select switch is wired such that it switches
                // between Primary and Increment/Decrement.
                _DEBUG_ASSERT_( _throttleSelectIsWiredToIncrementDecrement == true );
                throttleSelected = SetThrottleSelectSwitch( false );
                // The Increment Decrement Throttle Actuator is always driven unconditionally.
                // Neither Primary nor Secondary are selected, therefore this pointer is null.
                _pselectedThrottle = nullptr;
                // Note that Primary and Secondary Throttles enableOutput pins will maintain their existing configuration
                // and the ThrottleActuators will still be Set to follow the demand, even in this state.
                break;

            case ThrottleSurface::Invalid:
            default:
                // Leave the currently selected throttle where it is.
                break;
        }

        if ( throttleSelected )
        {
            _selectedThrottleSurface = selected;
        }
        else
        {
            _selectedThrottleSurface = HJTypes::ThrottleSurface::Invalid;
        }
        return throttleSelected;
    }

    bool ThrottleManager::SetThrottleSelectSwitch( bool primary )
    {
        if ( !MuxManager::HaveMux() )
        {
            // Pretend we've done it.
            return true;
        }

        bool success = false;
        if ( _useInternalThrottleSwitching )
        {
            // Switch internally using the EnableAlternate functions.
            // XEnableAlternate means "Put X onto both Throttle Outputs "
            // EnableAlternate will only take affect when the other Throttle Output is Disabled.
            // So this will put the Secondary Output on both of the Primary and Secondary channels (including Monitoring!).
            success = HAL::WritePin( _secondaryEnableAlternate, !primary, true ) &&
                // But never put the Primary output on the Secondary channel. It's just an extra way for the Primary Throttle to go wrong.
                // This should always be off anyway but there's no harm in ensuring it...
                HAL::WritePin( _primaryEnableAlternate, false, true ) &&
                // Set the Throttle Select Switch to Open while we're using Internal Throttle Switching.
                // If it's not configured, no harm no foul. If it is configured, we need to see it working to maintain existing functionality.
                SuccessfulOrNotConfigured( DIO::WriteOutputImmediately( OutputFunction::ThrottleSelect, false ) );
        }
        else
        {
            // Throttle Select controls an external switch where open indicates either one throttle and closed indicates the other.
            // A parameter specifies which state indicates Primary as this is engine/vessel specific, this is now handled by DIO internally.
            // If it's not configured, nothing we can do about it here. If it is configured, we need to see it working to maintain existing functionality.
            success = SuccessfulOrNotConfigured( DIO::WriteOutputImmediately( OutputFunction::ThrottleSelect, primary ) );
        }
        return success;
    }

    bool ThrottleManager::UpdateAndCheckThrottleActuator( ThrottleActuator* pactuator, bool latchSelectedThrottleFault )
    {
        // For the case of automatic selection a non-existent throttle is "not OK",
        bool isOK = false;
        // Latch the fault if present on the currently selected throttle, if we're using automatic throttle selection.
        // This is to stop the automatic throttle selection from flip-flopping.
        bool latchFault = ( ( latchSelectedThrottleFault ) &&
                            ( _pselectedThrottle == pactuator ) );

        if ( pactuator != nullptr )
        {
            // In the case of NotFitted or Error, this will return not Running.
            // This means if we can't read our Engine State for whatever reason, a persistent Throttle Fault
            // that is present on startup will not be detected by the system until the Engine State can be read.
            // However this is better than not ignoring startup faults due to another transient fault on startup...
            // Even in this dual-failure case the skipper should still realise pretty quickly that the Throttle isn't working,
            // so this may only delay trouble-shooting.
            if ( EngineStateManager::EngineIsRunning() )
            {
                pactuator->StopIgnoringStartupFaults();
            }

            pactuator->UpdateFeedback( latchFault, _pselectedThrottle == pactuator );
            isOK = ( pactuator->HasFault() == false );
        }
        return isOK;
    }

    bool ThrottleManager::SelectedThrottleCanProvideControl()
    {
        // The selected throttle can provide control if it exists and doesn't have a fault.
        return ( ( _pselectedThrottle != nullptr ) && ( _pselectedThrottle->HasFault() == false ) );
    }

    bool ThrottleManager::InternalThrottleSwitchingIsSupported( bool secondaryThrottleIsFitted, bool simultaneousThrottles, bool wiredToIncDec )
    {
        // Must have the Hardware to support it:
        return ( _primaryEnableAlternate != ( HWMap::OutputPin )HWMap::ChannelNone ) &&
               // Must be no Secondary Throttle configured (so we can replicate the Primary)
               !secondaryThrottleIsFitted &&
               // Cannot have Simultaneous Throttles
               !simultaneousThrottles &&
               // And we can't have Throttle Select wired to Inc-Dec (would we set it to Open or Closed?).
               // If we didn't re-use the Throttle Select Primary Switch State NotFitted to enable Internal Throttle Switching,
               // we could in theory support the Inc-Dec Select Switch behaviour. However this was conceded by Adam,
               // as a valid alternative is to use Simultaneous Throttles rather than Internal Throttle Switching.
               // PENDING: this has since changed and we now have the ability to specify both, however to support this properly the logic
               // in this class would need to be refatored to support independent internal throttle switching based on Faults and Inc/Dec
               // Throttle Selection based on Local/Backup. Right now you can have only one or the other. Removing Throttle Select Is Wired
               // To Inc Dec entirely and replacing with an OutputFunction::PropulsionLineInLocalOrBackup could be a reasonable approach.
               !wiredToIncDec;
    }

}
// namespace AVX3
