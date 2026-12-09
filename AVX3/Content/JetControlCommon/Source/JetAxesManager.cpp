/// Manages the position of the Steering Nozzle and Reverse Duct Axes on a Jet.
///
///

// Includes
#include "JetAxesManager.h"

#include "JetShaftSpeedMonitor.h"
#include "JetControlParameters.h"
#include "JetControlAdjustments.h"
#include "JetControlMeasurements.h"

#include "Node.h"
#include "OperatingConditionManager.h"
#include "MuxManager.h"
#include "Context.h"
#include "JetSetupSlave.h"
#include "Utilities.h"


#include "HJHAL/HAL.h"

#include "HamRTime/Math/Math.h"
#include "HamRTime/Utilities/ChangeDetection.h"
#include "HamRTime/OSAL.h"
#include "HamRTime/Diagnostics/Trace.h"

using AVX3::Utilities::AdjustWithClamp;
using HamJet::RTE::Diagnostics::Trace;

using namespace HamJet::RTE;
using namespace HamJet::RTE::Utilities;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Protocols;
using namespace HamJet::Types;
using namespace HamJet::Drivers;
using namespace HamJet::Models;
using namespace HamJet::Comms::Network;


// Defines & Macros

namespace AVX3
{
    // Types

    // Local data
    bool JetAxesManager::_initializePending = false;
    ErrorNo JetAxesManager::_status = ErrorNo::ErrorNotInitialised;
    bool JetAxesManager::_haveMux = false;
    bool JetAxesManager::_jetMoved = false;
    ConstantCurrentDriver* JetAxesManager::_pcurrentController = nullptr;
    HWMap::OutputPin JetAxesManager::_steeringControlPower;
    HWMap::OutputPin JetAxesManager::_reverseControlPower;
    SimpleLeakyBucket JetAxesManager::_currentControllerRecovery( JetAxesManager::_CurrentControllerRecoveryIncrement,
                                                                  JetAxesManager::_CurrentControllerRecoveryDecrement );

    // Feedback message that gets populated and sent periodically
    AVX3Protocol::LinearJetFeedback JetAxesManager::_jetFeedback;
    // Default is for JetFeedback to be sent at the standard 'Every 1s or on change'...
    RateLimitedSender JetAxesManager::_jetFeedbackSender;
    // Default to NOT send feedback message
    NetworkPortReference JetAxesManager::_sendOn = NetworkService::NetworkNone;

    /// Last Inc/Dec states, for change detection
    HJTypes::IncDec JetAxesManager::_lastSteeringIncDec( HJTypes::IncDec::None );
    HJTypes::IncDec JetAxesManager::_lastReverseIncDec( HJTypes::IncDec::None );

    /// Expiry Timers for open loop pulse duration
    Timing::ExpiryTimer JetAxesManager::_steeringOpenLoopExpiry;
    Timing::ExpiryTimer JetAxesManager::_reverseOpenLoopExpiry;
    HJTypes::IncDec JetAxesManager::_steeringOpenLoopFeedback( HJTypes::IncDec::Invalid );
    HJTypes::IncDec JetAxesManager::_reverseOpenLoopFeedback( HJTypes::IncDec::Invalid );

    /// Expiry Timer for manually setting Solenoid currents
    Timing::ExpiryTimer JetAxesManager::_setupCurrentExpiry;

    /// START with NO Hydraulic Power
    /// This will then be purely what the PropulsionOutputController tells us...
    bool JetAxesManager::_hydraulicPowerIsPresent = false;

    // NOTE that _SteeringHAL and _ReverseHAL must be defined in the Application and are merely linked here...
    JetAxisSupervisorSTM JetAxesManager::Steering( _SteeringHAL, StepInterval );
    JetAxisSupervisorSTM JetAxesManager::Reverse( _ReverseHAL, StepInterval );

    bool JetAxesManager::CurrentControllerErrorFlag = false;

    HJTypes::PercentageShort JetAxesManager::_steeringOpenLoopCurrent( HJTypes::PercentageShort::NotFitted );
    HJTypes::TimeInterval JetAxesManager::_steeringOpenLoopPulseTime( HJTypes::TimeInterval::NotFitted );
    HJTypes::PercentageShort JetAxesManager::_reverseOpenLoopCurrent( HJTypes::PercentageShort::NotFitted );
    HJTypes::TimeInterval JetAxesManager::_reverseOpenLoopPulseTime( HJTypes::TimeInterval::NotFitted );


    // Local Functions

    // Class Implementation

    /// Initialise the JetAxesManager.
    /// This also initialises all of the Axis Supervisors and all of their Axis Controllers.
    ///
    void JetAxesManager::Init( ConstantCurrentDriver& currentController,
                               HWMap::OutputPin steeringControlPower,
                               HWMap::OutputPin reverseControlPower,
                               ErrorNo populationStatus,
                               const JetAxisSupervisorSTM::SensorInterface& steeringSensorConfig,
                               const JetAxisSupervisorSTM::SensorInterface& reverseSensorConfig )
    {
        static_assert( JetAxesManager::StepInterval * Interpolator::Factor == JetAxesManager::ExpectedUpdateInterval,
                        "Interpolator Factor does not match the expected number of steps!" );

        // Don't bother trying to set-up from Measurements yet - Measurements haven't been initialised yet, so all will be INVALID and
        // NOTHING will get APPLIED!!!

        _pcurrentController = &currentController;
        _steeringControlPower = steeringControlPower;
        _reverseControlPower = reverseControlPower;

        // If the Population Status is 'OK', then ALL of the values have been successfully read
        // from the Table and none are defaulted - and therefore MUST be OK for use.
        // If the Population Status is 'Truncated', then ALL of the values have either been
        // successfully read from the Table OR have been defaulted to the correct values for
        // this hardware - and therefore MUST be OK for use.
        if ( populationStatus == ErrorOK || populationStatus == ErrorTruncated )
        {
            Steering.Init( steeringSensorConfig );
            Reverse.Init( reverseSensorConfig );

            if ( _steeringControlPower != HWMap::ChannelNone )
            {
                HAL::WritePin( _steeringControlPower, true, true );
            }

            if ( _reverseControlPower != HWMap::ChannelNone )
            {
                HAL::WritePin( _reverseControlPower, true, true );
            }
        }
        // else... leave Sensor defaults - this will cause it to report Error values

        _jetFeedback.Steering = HJTypes::Signal::OutOfRange;
        _jetFeedback.Reverse = HJTypes::Signal::OutOfRange;
        _jetFeedback.ShaftSpeed = HJTypes::RPM::OutOfRange;
        _jetFeedback.InControl = false;

        // Don't set _haveMux here - wait to the first StepAxisSupervisors call so that we
        // do an Initialise of the ConstantCurrent driver (we have no idea whether or not we had
        // the Mux during hardware initialisation time, so have no idea if the chip
        // is correctly initialised).

        _sendOn = NetworkService::NetworkNone;
    }

    void JetAxesManager::Configure( NetworkPortReference portToSendOn )
    {
        _sendOn = portToSendOn;
    }

    void JetAxesManager::HandleNewParametersLoaded()
    {
        // We assume that the ModelManager will only call this handler when Stopped or NonFunctional.
        _DEBUG_ASSERT_( ( OperatingConditionManager::OperatingConditionState() == OperatingConditionSTM::State::Stopped ) ||
                        ( OperatingConditionManager::OperatingConditionState() == OperatingConditionSTM::State::FunctionalInitialisation ) ||
                        ( OperatingConditionManager::OperatingConditionState() == OperatingConditionSTM::State::NonFunctionalWithCriticalFaults ) );

        // Recalculate adjustments to ALL of the Open Loop Parameters
        UpdateOpenLoopSettings( AVX3Types::AdjustmentItemID::None );

        // Apply Steering Axis parameters
        if ( JetControlParameters::SteeringNozzleIsFitted() )
        {
            Steering.SetSensorPower12V( JetControlParameters::JetPositionSensingPowerIs12V() );

            Steering.Controller.Kp = JetControlParameters::SteeringPositionKp();
            Steering.Controller.Kd = JetControlParameters::SteeringPositionKd();
            Steering.Controller.N = JetControlParameters::SteeringPositionN();
            Steering.Controller.Imax = JetControlParameters::SteeringPositionIMax();
            Steering.Controller.Ithreshold = JetControlParameters::SteeringPositionIThreshold();
            // NOTE: Slew Limit may validly be 'Not Fitted' (which effectively means "not limited")
            Steering.Controller.IslewLimit = JetControlParameters::SteeringPositionISlewLimit();

            Steering.ErrorThreshold = JetControlParameters::SteeringPositionErrorThreshold();
            Steering.GiveUpOnUnachievedPositionTime = JetControlParameters::SteeringGiveUpOnUnachievedPositionTime();
            Steering.StuckTimeout =  Convert::ToInteger<uint16_t>( JetControlParameters::SteeringStuckTimeout(), 1000 );

            // Handle update to Steering ErrorThreshold
            Steering.ConfigurationUpdated();
        }
        else
        {
            Trace::WriteLineIf( _Trace, "------- STEERING NOT FITTED!!! -------" );
        }
        Steering.SetSolenoidPolarityInversion( JetControlParameters::SteeringSolenoidPolarityInversion() );
        Steering.SetPositionSensorValueInversion( JetControlParameters::SteeringPositionSensorPolarityInversion() );

        {
            // Copy the Parameter to a Lookup Table
            static_assert( JetAxisSupervisorSTM::SensorLinearityLookup::TableCapacity >=
                           JetControlParameters::MaximumAxisResponseCount,
                           "Insufficient storage allocated for Table" );

            // Note that this shortcut works as the SteeringAxisResponse is made up of Pairs
            // that are structurally equivalent to the Lookup::Points.
            Steering.SetSensorLookup( { JetControlParameters::SteeringAxisResponse() } );
        }

        // Apply Reverse Axis parameters
        if ( JetControlParameters::ReverseDuctIsFitted() )
        {
            Reverse.SetSensorPower12V( JetControlParameters::JetPositionSensingPowerIs12V() );

            Reverse.Controller.Kp = JetControlParameters::ReversePositionKp();
            Reverse.Controller.Kd = JetControlParameters::ReversePositionKd();
            Reverse.Controller.N = JetControlParameters::ReversePositionN();
            Reverse.Controller.Imax = JetControlParameters::ReversePositionIMax();
            Reverse.Controller.Ithreshold = JetControlParameters::ReversePositionIThreshold();
            // NOTE: Slew Limit may validly be 'Not Fitted' (which effectively means "not limited")
            Reverse.Controller.IslewLimit = JetControlParameters::ReversePositionISlewLimit();

            Reverse.ErrorThreshold = JetControlParameters::ReversePositionErrorThreshold();
            Reverse.GiveUpOnUnachievedPositionTime = JetControlParameters::ReverseGiveUpOnUnachievedPositionTime();
            Reverse.StuckTimeout = Convert::ToInteger<uint16_t>( JetControlParameters::ReverseStuckTimeout(), 1000 );

            // Handle update to Reverse ErrorThreshold
            Reverse.ConfigurationUpdated();
        }
        else
        {
            Trace::WriteLineIf( _Trace, "------- REVERSE NOT FITTED!!! -------" );
        }
        Reverse.SetSolenoidPolarityInversion( JetControlParameters::ReverseSolenoidPolarityInversion() );
        Reverse.SetPositionSensorValueInversion( JetControlParameters::ReversePositionSensorPolarityInversion() );
        {
            // Copy the Parameter to a Lookup Table
            static_assert( JetAxisSupervisorSTM::SensorLinearityLookup::TableCapacity >=
                           JetControlParameters::MaximumAxisResponseCount,
                           "Insufficient storage allocated for Table" );

            // Note that this shortcut works as the ReverseAxisResponse is made up of Pairs
            // that are structurally equivalent to the Lookup::Points.
            Reverse.SetSensorLookup( { JetControlParameters::ReverseAxisResponse() } );
        }

        // START with NO Hydraulic Power - this will then be purely what the PropulsionOutputController tells us...
        _hydraulicPowerIsPresent = false;
        Steering.UpdateHydraulicPowerState( _hydraulicPowerIsPresent );
        Reverse.UpdateHydraulicPowerState( _hydraulicPowerIsPresent );

        // NOTE that you can call _pcurrentController->ConfigureChannel( HWMap::ConstantCurrentXXXX, nullptr );
        // to revert to the default...
        if ( _pcurrentController != nullptr )
        {
            ConstantCurrentDriver::ChannelConfig config;

            // Configure ConstantCurrent driver for Steering solenoids
            if ( JetControlParameters::SteeringNozzleIsFitted() )
            {
                config.Kp = JetControlParameters::SteeringCurrentKp();
                config.Ki = JetControlParameters::SteeringCurrentKi();
                config.PWMFrequency = JetControlParameters::SteeringCurrentPWMFrequency();
                config.DitherFrequency = JetControlParameters::SteeringCurrentDitherFrequency();
                _pcurrentController->ConfigureChannel( _SteeringHAL.CurrentMinusChannel, &config );
                _pcurrentController->ConfigureChannel( _SteeringHAL.CurrentPlusChannel, &config );
            }

            // Configure ConstantCurrent driver for Reverse solenoids
            if ( JetControlParameters::ReverseDuctIsFitted() )
            {
                config.Kp = JetControlParameters::ReverseCurrentKp();
                config.Ki = JetControlParameters::ReverseCurrentKi();
                config.PWMFrequency = JetControlParameters::ReverseCurrentPWMFrequency();
                config.DitherFrequency = JetControlParameters::ReverseCurrentDitherFrequency();
                _pcurrentController->ConfigureChannel( _ReverseHAL.CurrentMinusChannel, &config );
                _pcurrentController->ConfigureChannel( _ReverseHAL.CurrentPlusChannel, &config );
            }
            _initializePending = true;
            _status = ErrorOK;
        }
    }

    bool JetAxesManager::ParametersAreSupported( JetAxisPositionParameterData& steeringParameters,
                                                 JetAxisPositionParameterData& reverseParameters )
    {
        // PENDING: Need to decide if 100 is a valid upper range for N
        // Note that NotFitted ramp times are handled by the Axis Supervisor.
        // PENDING: Need to decide if 3000ms is a valid upper range for Open Loop Pulse Time
        //          It was suggested by Adam as a value around the full-range transition time for most jets
        bool parametersAreSupported = true;

        // Everything has already been checked for Validity - here we check for valid RANGE...

        // Steering Position
        if ( steeringParameters.IsFitted )
        {
            parametersAreSupported &= IsInRange( steeringParameters.Kp );
            parametersAreSupported &= IsInRange( steeringParameters.Kd );
            parametersAreSupported &= ( steeringParameters.N <= 100 );
            parametersAreSupported &= IsInRange( steeringParameters.IMax );
            parametersAreSupported &= IsInRange( steeringParameters.IThreshold );
            // NOTE: Slew Limit may validly be 'Not Fitted' (which effectively means "not limited") - but it CANNOT be '0' (as that would never move)
            parametersAreSupported &= IsValid( steeringParameters.ISlewLimit );
            parametersAreSupported &= ( steeringParameters.ISlewLimit != 0 );
            parametersAreSupported &= IsInRange( steeringParameters.ErrorThreshold );
            parametersAreSupported &= IsInRange( steeringParameters.OpenLoopCurrent );
            parametersAreSupported &= ( steeringParameters.OpenLoopPulseTime <= 3000 );
            parametersAreSupported &= IsInRange( steeringParameters.GiveUpOnUnachievedPositionTime );

            parametersAreSupported &= steeringParameters.SolenoidPolarityInversion != HJTypes::Discrete::NotFitted;
            parametersAreSupported &= steeringParameters.PositionSensorPolarityInversion != HJTypes::Discrete::NotFitted;
            parametersAreSupported &= IsInRange( steeringParameters.StuckTimeout );
        }
        // Reverse Position
        if ( reverseParameters.IsFitted )
        {
            parametersAreSupported &= IsInRange( reverseParameters.Kp );
            parametersAreSupported &= IsInRange( reverseParameters.Kd );
            parametersAreSupported &= ( reverseParameters.N <= 100 );
            parametersAreSupported &= IsInRange( reverseParameters.IMax );
            parametersAreSupported &= IsInRange( reverseParameters.IThreshold );
            // NOTE: Slew Limit may validly be 'Not Fitted' (which effectively means "not limited") - but it CANNOT be '0' (as that would never move)
            parametersAreSupported &= IsValid( reverseParameters.ISlewLimit );
            parametersAreSupported &= ( reverseParameters.ISlewLimit != 0 );
            parametersAreSupported &= IsInRange( reverseParameters.ErrorThreshold );
            parametersAreSupported &= IsInRange( reverseParameters.OpenLoopCurrent );
            parametersAreSupported &= ( reverseParameters.OpenLoopPulseTime <= 3000 );
            parametersAreSupported &= IsInRange( reverseParameters.GiveUpOnUnachievedPositionTime );

            parametersAreSupported &= reverseParameters.SolenoidPolarityInversion != HJTypes::Discrete::NotFitted;
            parametersAreSupported &= reverseParameters.PositionSensorPolarityInversion != HJTypes::Discrete::NotFitted;
            parametersAreSupported &= IsInRange( reverseParameters.StuckTimeout );
        }
        return parametersAreSupported;
    }


    void JetAxesManager::HandleMeasurementsUpdated()
    {
        // NOTE: Parameters MUST be loaded before Measurements
        // I.e. <NodeApp>Parameters::Init() MUST be called before Measurements::Load() in <NodeApp>::HandleNewNodeRecord()
        if ( Node::NodeRecordExists() )
        {
            if ( JetControlParameters::SteeringNozzleIsFitted() )
            {
                ApplyAxisSupervisorVariables( Steering, JetControlMeasurements::SteeringPlusIdeadband(),
                                                        JetControlMeasurements::SteeringMinusIdeadband(),
                                                        JetControlMeasurements::SteeringLowPoint(),
                                                        JetControlMeasurements::SteeringHighPoint() );
            }
            else
            {
                // Set the configuration as no longer faulty on the axis supervisor
                Steering.SetConfigurationIsOk( true );
            }

            if ( JetControlParameters::ReverseDuctIsFitted() )
            {
                ApplyAxisSupervisorVariables( Reverse, JetControlMeasurements::ReversePlusIdeadband(),
                                                       JetControlMeasurements::ReverseMinusIdeadband(),
                                                       JetControlMeasurements::ReverseLowPoint(),
                                                       JetControlMeasurements::ReverseHighPoint() );
            }
            else
            {
                // Set the configuration as no longer faulty on the axis supervisor
                Reverse.SetConfigurationIsOk( true );
            }
        }
    }

    void JetAxesManager::ApplyAxisSupervisorVariables( JetAxisSupervisorSTM& axis,
                                                       HJTypes::Current plusIdeadband,
                                                       HJTypes::Current minusIdeadband,
                                                       HJTypes::Ratio lowPoint,
                                                       HJTypes::Ratio highPoint )
    {
        if ( IDeadbandValuesOK( plusIdeadband, minusIdeadband, axis.Controller.Imax ) &&
             LimitsOK( lowPoint, highPoint ) )
        {
            axis.Controller.PlusIdeadband = plusIdeadband;
            axis.Controller.MinusIdeadband = minusIdeadband;
            axis.Low = lowPoint;
            axis.High = highPoint;

            Trace::WriteLine( "Apply AxisSupervisor Measurements: Set ConfigOK TRUE" );
            // Set the configuration as no longer faulty on the axis supervisor
            axis.SetConfigurationIsOk( true );

            // Signal to the axis supervisor that its configuration has changed
            axis.ConfigurationUpdated();
        }
        else
        {
            Trace::WriteLine( "Apply AxisSupervisor Measurements: Set ConfigOK FALSE" );
            // Flag the configuration as faulty on the axis supervisor
            axis.SetConfigurationIsOk( false );
        }
    }

    bool JetAxesManager::IDeadbandValuesOK( HJTypes::Current plusIdeadband,
                                            HJTypes::Current minusIdeadband,
                                            HJTypes::Current iMax )
    {
        bool iDeadbandValuesOK = true;

        // Each value must be in range
        iDeadbandValuesOK &= IsInRange( minusIdeadband );
        iDeadbandValuesOK &= IsInRange( plusIdeadband );
        Trace::WriteLineIf( _Trace, "%s: Deadbands %sIn-Range", __FUNCTION__, iDeadbandValuesOK ? "" : "NOT " );
        // IDeadband values must be less than iMax
        iDeadbandValuesOK &= (minusIdeadband < iMax);
        iDeadbandValuesOK &= (plusIdeadband < iMax);
        Trace::WriteLineIf( _Trace, "%s: Deadbands %s< iMax", __FUNCTION__, iDeadbandValuesOK ? "" : "NOT " );

        return iDeadbandValuesOK;
    }

    bool JetAxesManager::LimitsOK( HJTypes::Ratio lowPoint,
        HJTypes::Ratio highPoint )
    {
        bool limitsOK = true;

        // Each value must be in range
        limitsOK &= IsInRange( lowPoint );
        limitsOK &= IsInRange( highPoint );
        Trace::WriteLineIf( _Trace, "%s: Limits %sIn-Range", __FUNCTION__, limitsOK ? "" : "NOT " );

        if ( limitsOK )
        {
            CheckedFixed32 span( highPoint - lowPoint, HJTypes::Ratio::Scale );

            // Low cannot be less than 0.5% as we reserve this very bottom bit for detecting "Not-Fitted"
            // So anything below 25 mV will ALWAYS be reported as Out-Of-Range Low...
            limitsOK &= ( lowPoint >= HJTypes::Ratio::FromConstant( 0.005 ) );
            Trace::WriteLineIf( _Trace, "%s: Low-Point %sOK", __FUNCTION__, limitsOK ? "" : "NOT " );

            // High cannot be more than 99.5% as we reserve this very top bit for detecting "Not-Fitted"
            // So anything above 4.975 V will ALWAYS be reported as Out-Of-Range High...
            limitsOK &= ( highPoint <= HJTypes::Ratio::FromConstant( 0.995 ) );
            Trace::WriteLineIf( _Trace, "%s: High-Point %sOK", __FUNCTION__, limitsOK ? "" : "NOT " );

            // The span between high and low must be more than 20%
            // PENDING: the 20% value is arbitrary and should be justified, should also not be a magic number here
            limitsOK &= ( span > CheckedFixed32( 0.2 ) );
            Trace::WriteLineIf( _Trace, "%s: Span %sOK", __FUNCTION__, limitsOK ? "" : "NOT " );
        }
        return limitsOK;
    }


    void JetAxesManager::HandleAdjustmentItemUpdated( AVX3Types::AdjustmentsRecordID recordID, AVX3Types::AdjustmentItemID itemID, uint8_t newValue )
    {
        // Recalculate adjustment to the Open Loop Parameter that just got changed
        UpdateOpenLoopSettings( itemID );
    }

    void JetAxesManager::HandleAdjustmentsInitialised()
    {
        // Recalculate adjustments to ALL of the Open Loop Parameters
        UpdateOpenLoopSettings( AVX3Types::AdjustmentItemID::None );
    }

    void JetAxesManager::UpdateOpenLoopSettings( AVX3Types::AdjustmentItemID itemID )
    {
        // Assuming the Adjustments Cache is initialised, calculate the Open Loop parameter adjustments
        if ( JetControlAdjustments::Status() != ErrorNotInitialised )
        {
            if ( (itemID == AVX3Types::AdjustmentItemID::None) || (itemID == AVX3Types::AdjustmentItemID::SteeringOpenLoopCurrent) )
            {
                _steeringOpenLoopCurrent = AdjustWithClamp<HJTypes::PercentageShort>( JetControlParameters::SteeringOpenLoopCurrent(),
                                                                                    JetControlAdjustments::SteeringOpenLoopCurrentAdjustment() );
            }
            if ( (itemID == AVX3Types::AdjustmentItemID::None) || (itemID == AVX3Types::AdjustmentItemID::SteeringOpenLoopPulseTime) )
            {
                _steeringOpenLoopPulseTime = AdjustWithClamp<HJTypes::TimeInterval>( JetControlParameters::SteeringOpenLoopPulseTime(),
                                                                                    JetControlAdjustments::SteeringOpenLoopPulseTimeAdjustment() );
            }
            if ( (itemID == AVX3Types::AdjustmentItemID::None) || (itemID == AVX3Types::AdjustmentItemID::ReverseOpenLoopCurrent) )
            {
                _reverseOpenLoopCurrent = AdjustWithClamp<HJTypes::PercentageShort>( JetControlParameters::ReverseOpenLoopCurrent(),
                                                                                    JetControlAdjustments::ReverseOpenLoopCurrentAdjustment() );
            }
            if ( (itemID == AVX3Types::AdjustmentItemID::None) || (itemID == AVX3Types::AdjustmentItemID::ReverseOpenLoopPulseTime) )
            {
                _reverseOpenLoopPulseTime = AdjustWithClamp<HJTypes::TimeInterval>( JetControlParameters::ReverseOpenLoopPulseTime(),
                                                                                    JetControlAdjustments::ReverseOpenLoopPulseTimeAdjustment() );
            }
        }
        else if ( itemID == AVX3Types::AdjustmentItemID::None )
        {
            // Use the Parameter values without adjustments
            _steeringOpenLoopCurrent = JetControlParameters::SteeringOpenLoopCurrent();
            _steeringOpenLoopPulseTime = JetControlParameters::SteeringOpenLoopPulseTime();
            _reverseOpenLoopCurrent = JetControlParameters::ReverseOpenLoopCurrent();
            _reverseOpenLoopPulseTime = JetControlParameters::ReverseOpenLoopPulseTime();
        }
        else
        {
            // Do NOTHING - NOTHING at all...
        }
    }


    /// Periodic - Called on MainTick
    ///
    void JetAxesManager::StepAxisSupervisors()
    {
        // We ALWAYS do the Step, even if we are not Operational, in order to keep all the sensor values up to date.
        // If we are not Operational then the JetAxisController will set the solenoid currents to zero
        // (unless we are doing JetSetup which uses an override mechanism.)

        // Determine the Mux state and if it has changed
        bool previouslyHadMux = _haveMux;
        _haveMux = MuxManager::HaveMux();
        bool justGotMux = _haveMux && !previouslyHadMux;

        if ( justGotMux || (_haveMux && _initializePending) )
        {
            // We just got the Mux, or a new node record has triggered a re-initialisation
            // Re-initialise the Solenoid Driver, before setting the current this Tick...
            ReinitialiseConstantCurrentDriver();
            _initializePending = false;
        }

        // Check that we still have the Mux. If we lost the Mux part way through
        // initialising the Constant Current Driver, the initialisation could have failed and the
        // driver Status might be an error, but we don't want to report this - it isn't a fault as the
        // other side is now driving the Constant Current device.
        _haveMux = MuxManager::HaveMux();
        if ( _haveMux )
        {
            // Update the CurrentControllerErrorFlag. We only expect the current control chip to report
            // Status == ErrorOK when we have the Mux, as it is held in Reset when the Mux is with the other node.
            // So we only update this flag when we have the Mux, otherwise it stays at whatever value it was when we last
            // had the Mux. If we never had the Mux we assume everything is OK.
            _DEBUG_ASSERT_( _pcurrentController != nullptr );
            CurrentControllerErrorFlag = ( _pcurrentController == nullptr ) || ( _pcurrentController->Status() != ErrorOK );

            // If we still have the mux after a while of having this fault,
            // then it's possible that the presence of another fault has prevented
            // the other node from taking over and re-initialising the device as intended.
            // Even though this requires multiple faults to occur, in this case we should
            // still try to re-initialise just in case we can restore control of the jet.
            // http://hamctl/trac/ticket/6404
            if ( CurrentControllerErrorFlag )
            {
                _currentControllerRecovery.Increment();
                if ( _currentControllerRecovery.IsFaulty() )
                {
                    ReinitialiseConstantCurrentDriver();
                    _currentControllerRecovery.Reset();
                }
            }
            else
            {
                _currentControllerRecovery.Decrement();
            }
        }
        else
        {
            // The other node took control away from us. Best of luck to it.
            _currentControllerRecovery.Reset();
        }

        // Step the Axis Supervisors.
        // They will update their Feedback values, step the Position Controllers,
        // Set the Solenoid Currents (if we haven't just got the Mux), and update their Fault Flags.
        // We also record here if the Jet has moved at all (for triggering 'on-change' sends in SendJetFeedback)
        _jetMoved |= Steering.Step( justGotMux );
        _jetMoved |= Reverse.Step( justGotMux );

        // The FaultMonitor is responsible for checking the error flags that we have set.
        // If a fault is detected the node will go into state OperationalWithNonCriticalFaults
        // or CriticialFaults, in which case it will relinquish the Mux
    }

    void JetAxesManager::TickAxisOverrrides()
    {
        // We ALWAYS do the Step, even if we are not Operational, in order to revert override / open-loop Currents to '0' if required

        if ( _steeringOpenLoopExpiry.IsExpired() || _setupCurrentExpiry.IsExpired() )
        {
            // We are going to turn OFF current drive for Steering axis
            // NOTE this doesn't Stop the Timer(s), they will stay Expired (and therefore keep all current drive overridden and off) until:
            //   - we exit 'open loop' (for the open loop timer), or
            //   - we exit Stopped (for the Jet setup timer)
            // Also NOTE that only the Open-Loop Current change has Slew-Limit applied...
            Steering.Controller.Override( 0, _steeringOpenLoopExpiry.IsExpired() );
            _steeringOpenLoopFeedback = HJTypes::IncDec::None;
        }

        if ( _reverseOpenLoopExpiry.IsExpired() || _setupCurrentExpiry.IsExpired() )
        {
            // We are going to turn OFF current drive for Reverse axis
            // Note this doesn't Stop the Timer(s), they will stay Expired (and therefore keep all current drive overridden and off) until:
            //   - we exit 'open loop' (for the open loop timer), or
            //   - we exit Stopped (for the Jet setup timer)
            // Also NOTE that only the Open-Loop Current change has Slew-Limit applied...
            Reverse.Controller.Override( 0, _reverseOpenLoopExpiry.IsExpired() );
            _reverseOpenLoopFeedback = HJTypes::IncDec::None;
        }

        if ( JetSetupSlave::JetSetupInProgress() )
        {
            JetSetupSlave::TickJetSetup( _setupCurrentExpiry.IsExpired() );
        }
    }


    void JetAxesManager::HandlePropulsionOutputUpdated( SystemModels::AVX3::PropulsionOutputController& propulsionOutputController,
                                                        const SystemModels::AVX3::SourceEvents& eventFlags )
    {
        // Ignore anything not for THIS Propulsion-Line...
        if ( ( Context::PropulsionLineCount() > 1 ) &&
             ( propulsionOutputController.Parent()->BoundLocation() != Context::PropulsionLineLocation() ) )
        {
            return;
        }
        // Only interested in Updates (ignore Expiries)
        // This means that everything here will fail set if the PropulsionOutputController goes away (or non-Operational), including the
        // '_hydraulicPowerIsPresent' flag.
        // So everything that relies on these values needs to be careful, as it may cause subtle bugs in certain configurations and corner cases...
        // Such as http://hamctl/trac/ticket/7027
        if ( !eventFlags.LatchedSourceUpdated )
        {
            return;
        }
        // We assume that SourceManager checks the OperatingCondition is Operational before updating
        // Sources and triggering this Trigger.
        _DEBUG_ASSERT_( OperatingConditionManager::IsOperational() );

        _hydraulicPowerIsPresent = propulsionOutputController.HydraulicPowerIsPresent().Value( false );

        if ( JetControlParameters::SteeringNozzleIsFitted() )
        {
            HandleAxisUpdate( Steering,
                              propulsionOutputController.LinearSteeringOutput().Value( HJTypes::PercentageUnipolar::Error ),
                              propulsionOutputController.SteeringOutputIsRamping().Value( false ),
                              propulsionOutputController.SteeringIncDecOutput().Value( HJTypes::IncDec::Invalid ),
                              _lastSteeringIncDec,
                              _steeringOpenLoopCurrent, _steeringOpenLoopPulseTime,
                              _steeringOpenLoopExpiry, _steeringOpenLoopFeedback );
        }
        else
        {
            // Steering Not Fitted - Update with specific "no action" values to keep Feedback updated and everything ticking along...
            HandleAxisUpdate( Steering,
                              HJTypes::PercentageUnipolar::NotFitted, false,
                              HJTypes::IncDec::Invalid,
                              _lastSteeringIncDec,
                              HJTypes::PercentageShort::NotFitted, HJTypes::TimeInterval::NotFitted,
                              _steeringOpenLoopExpiry, _steeringOpenLoopFeedback );
        }

        if ( JetControlParameters::ReverseDuctIsFitted() )
        {
            HandleAxisUpdate( Reverse,
                              propulsionOutputController.LinearReverseOutput().Value( HJTypes::PercentageUnipolar::Error ),
                              propulsionOutputController.ReverseOutputIsRamping().Value( false ),
                              propulsionOutputController.ReverseIncDecOutput().Value( HJTypes::IncDec::Invalid ),
                              _lastReverseIncDec,
                              _reverseOpenLoopCurrent, _reverseOpenLoopPulseTime,
                              _reverseOpenLoopExpiry, _reverseOpenLoopFeedback );
        }
        else
        {
            // Reverse Not Fitted - Update with specific "no action" values to keep Feedback updated and everything ticking along...
            HandleAxisUpdate( Reverse,
                              HJTypes::PercentageUnipolar::NotFitted, false,
                              HJTypes::IncDec::Invalid,
                              _lastReverseIncDec,
                              HJTypes::PercentageShort::NotFitted, HJTypes::TimeInterval::NotFitted,
                              _reverseOpenLoopExpiry, _reverseOpenLoopFeedback );
        }
    }

    void JetAxesManager::HandleFeedbackSync()
    {
        // Only sends at High-rate when we're Operational. Otherwise we fall back to the 1 s or on-change rate.
        // That is required to allow Field Support to detect the difference between Steering/Reverse/Both JCUs...
        SendJetFeedback( OperatingConditionManager::IsOperational() );
    }

    /// Update feedback message with position calculated at last 'Step' and RPM calculated at last 'Update',
    /// and attempt to send it if required.
    ///
    void JetAxesManager::SendJetFeedback( bool immediate /*= false*/ )
    {
        // NOTE: Only ever called from COMMAND Thread

        static ChangeDetectorWithTolerance<HJTypes::RPM> rpm( HJTypes::RPM::NotFitted, _RPMFeedbackChangedThreshold, IsInRange );

        _jetFeedback.Location = Context::PropulsionLineLocation();

        // If the Steering/Reverse is Not Fitted - these will be 'Invalid' - which is not "Valid" - but nothing will try to use them, so that's OK...
        _jetFeedback.OpenLoopSteering = _steeringOpenLoopFeedback;
        _jetFeedback.OpenLoopReverse = _reverseOpenLoopFeedback;
        // Only send sensed Feedback if we're not Operational (to allow Field Support to determine Steering/Reverse/Both JCUs), OR if we are
        // bound to have a Steering Nozzle - otherwise send 'Not Fitted'
        _jetFeedback.Steering = ( !OperatingConditionManager::IsOperational() || JetControlParameters::SteeringNozzleIsFitted() )
                                    ? Steering.AxisFeedback
                                    : HJTypes::Signal::NotFitted;
        // Only send sensed Feedback if we're not Operational (to allow Field Support to determine Steering/Reverse/Both JCUs), OR if we are
        // bound to have a Reverse Duct - otherwise send 'Not Fitted'
        _jetFeedback.Reverse = ( !OperatingConditionManager::IsOperational() || JetControlParameters::ReverseDuctIsFitted() )
                                    ? Reverse.AxisFeedback
                                    : HJTypes::Signal::NotFitted;
        _jetFeedback.InControl = MuxManager::HaveMux();

        bool disabled = OSAL::DisableInterrupts();
        // ALWAYS send at Fast-Rate if we are Operational. Usually we will be triggered by the ControlSync anyway. But just in case
        // we miss it (e.g. under a Network Storm) we still need to send at 100 ms.
        // If we are NOT Operational we want to send at Slow-Rate-or-on-change to allow Field Support to determine Steering/Reverse/Both JCUs.
        // THIS IS A TEMPORARY FIX until we merge in the full 'Propulsion Control-Sync' fix from Boost-Jet devbranch.
        bool changed = _jetMoved || OperatingConditionManager::IsOperational();
        // Clear the "Jet Moved" flag IMMEDIATELY - it is set in StepAxisSupervisors(), which is called on a Main Tick...
        _jetMoved = false;
        OSAL::RestoreInterrupts( disabled );

        // Note that we must send the latest shaft speed even if it doesn't count as a significant change...
        // We could be on an edge condition for something like the Jet Shaft Speed Threshold.
        _jetFeedback.ShaftSpeed = JetShaftSpeedMonitor::RPMDiagnostic().CurrentValue();
        rpm.DetectChange( changed, _jetFeedback.ShaftSpeed );

        _jetFeedback.SteeringClosedLoopControlIsOK = JetControlParameters::SteeringNozzleIsFitted() &&
                                                     IsInRange( _jetFeedback.Steering ) && !Steering.IsStuck();
        _jetFeedback.SteeringOpenLoopControlIsOK = JetControlParameters::SteeringNozzleIsFitted() &&
                                                   IsInRange( _steeringOpenLoopCurrent ) && IsInRange( _steeringOpenLoopPulseTime );
        _jetFeedback.ReverseClosedLoopControlIsOK = JetControlParameters::ReverseDuctIsFitted() &&
                                                    IsInRange( _jetFeedback.Reverse ) && !Reverse.IsStuck();
        _jetFeedback.ReverseOpenLoopControlIsOK = JetControlParameters::ReverseDuctIsFitted() &&
                                                  IsInRange( _reverseOpenLoopCurrent ) && IsInRange( _reverseOpenLoopPulseTime );

        if ( _sendOn != NetworkService::NetworkNone )
        {
            // ALWAYS send Jet Feedback - regardless of whether we're Operational or not...
            // This allows Field Support to detect the difference between Steering/Reverse/Both JCUs...

            // This method will be called upon each Feedback Sync message arrival (with immediate=true).
            // As there may be some variation in arrival timing (jitter) of these messages, it is necessary
            // to allow some extra grace - otherwise the RateLimitedSender will expire too early and the output will be sent from a
            // tick event ... and then the Control Sync will trigger an additional message shortly thereafter, when it arrives. The
            // RecommendedAdditionalGrace time of 29 ms (with OnChangeUpdateTime = 91) gives an expected timeout period of 120ms.
            // For FeedbackSync messages that are expected to arrive at 100ms intervals, this allows +/-10ms jitter.
            // See also additional commands in RateLimitedSender.h
            bool sent = _jetFeedbackSender.SendAsRequired( &_jetFeedback, immediate, changed, _sendOn,
                                                           ISO11783Protocol::AddressGlobal,
                                                           immediate ? RateLimitedSender::RecommendedAdditionalGrace : 0 );

            if ( ( NetworkService::AllNetworks != _sendOn ) && sent )
            {
                // Loop-back to update the System Model in our Node - this is required for CCUControl Nodes to update themselves about themselves...
                static_assert( NetworkService::LoopbackIsSupported( AVX3Protocol::PGNLinearJetFeedback, AVX3Protocol::LinearJetFeedback::MaxEncodedSize ),
                               "Loop-back not supported for JetFeedback!" );
                NetworkService::Loopback( _jetFeedback );
            }
        }
    }


    void JetAxesManager::HandleOperatingConditionSTMStateChanged( const OperatingConditionSTM* psignallingSTM,
                                                                  OperatingConditionSTM::State previous,
                                                                  OperatingConditionSTM::State current )
    {
        if ( psignallingSTM->SubstateOfOperational( current ) && !psignallingSTM->SubstateOfOperational( previous ) )
        {
            // Just became Operational - Start the controllers...
            Trace::WriteLineIf( _Trace, "Jet Axes Manager: Going to operational" );
            // BUT only IF they're fitted - otherwise leaving them OFF will stop them moving AND mask Faults
            Steering.SetOperational( JetControlParameters::SteeringNozzleIsFitted() );
            Reverse.SetOperational( JetControlParameters::ReverseDuctIsFitted() );
        }
        else if ( !psignallingSTM->SubstateOfOperational( current ) && psignallingSTM->SubstateOfOperational( previous ) )
        {
            // No longer operational. Stop the controllers
            Trace::WriteLineIf( _Trace, "Jet Axes Manager: No longer operational" );
            Steering.SetOperational( false );
            Reverse.SetOperational( false );
        }
        else
        {
            // State change was not into our out of the Operational super-state
        }

        if ( previous == OperatingConditionSTM::State::Stopped && current != OperatingConditionSTM::State::Stopped )
        {
            // Just left Stopped. Stop the setup expiry timer, no matter which state we're in now.
            // If we don't stop this timer, all current drive will stay disabled.
            _setupCurrentExpiry.Stop();
            Steering.Controller.Override( HJTypes::CurrentBipolar::NotFitted, false );
            Reverse.Controller.Override( HJTypes::CurrentBipolar::NotFitted, false );
            Trace::WriteLineIf( _Trace, "Jet Axes Manager: UnStopped" );
        }
    }

    /// Manually control the Solenoid currents. Node must be 'Non-Participating'
    /// ('Stopped' or have no Leader).
    /// Outputs expire after 'Time' if no new command is received.
    ///
    bool JetAxesManager::HandleJetSetupCurrentOutputCommand( const AVX3Protocol::JetSetupCurrentOutputParameterPairs& fields,
                                                             NMEA2000Protocol::AcknowledgeGroupFunction& ack )
    {
        if ( OperatingConditionManager::OperatingCondition() != AVX3Types::OperatingCondition::NonParticipating )
        {
            ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::AccessDenied;
        }
        else if ( fields.Number() < fields.MaxNumber() )
        {
            // Incomplete command - not all fields specified
            ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorIncompleteParameters;
        }
        else if ( !MuxManager::HaveMux() )
        {
            // Don't have the Mux. Gonna fail so don't even try
            ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::CurrentlyUnavailable;
        }
        else if ( ( (fields.Axis.GetValue() != HJTypes::JetAxis::Steering) &&
                    (fields.Axis.GetValue() != HJTypes::JetAxis::Reverse) ) ||
                  !IsInRange( fields.Time.GetValue() ) ||
                  ( fields.Time.GetValue() > _MaxSetupCurrentExpiryTime ) )
        {
            // Not a valid Control Surface or Time or Time too big to be taken seriously
            ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorInvalidParameter;
            // Revert ALL currents back to '0' on invalid value
            Steering.Controller.Override( 0, false );
            Reverse.Controller.Override( 0, false );
        }
        else
        {
            // Everything is awesome! Do that thang...
            ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::NoErrorAckOK;

            static_assert( HJTypes::Current::Scale == HJTypes::CurrentBipolar::Scale, "FALSE ASSUMPTION! Current::Scale != CurrentBipolar::Scale" );
            HJTypes::CurrentBipolar current = fields.Output.GetValue();
            JetAxisController& controller = ( fields.Axis.GetValue() == HJTypes::JetAxis::Steering ) ?
                                            Steering.Controller : Reverse.Controller;
            // NOTE: Inversion (if required) is handled at the point the Constant Current Drivers themselves are set...
            controller.Override( current, false );

            static_assert( HJTypes::TimeInterval::Scale == 1000, "Invalid assumption that 'Time, Interval' is effectively in ms" );
            _setupCurrentExpiry.Start( ( uint32_t )fields.Time.GetValue() );

        }
        // This is a Command - we ALWAYS send an Ack
        return true;
    }

    void JetAxesManager::ApplyCurrentPulse( HJTypes::JetAxis axis,
                                            HJTypes::CurrentBipolar current,
                                            HJTypes::TimeInterval time )
    {
        JetAxisSupervisorSTM& supervisor = (axis == HJTypes::JetAxis::Steering) ? Steering : Reverse;
        JetAxisController& controller = supervisor.Controller;
        // Disable any open loop behaviour that may have been occurring on the axis
        if ( axis == HJTypes::JetAxis::Steering )
        {
            _steeringOpenLoopExpiry.Stop();
        }
        else
        {
            _reverseOpenLoopExpiry.Stop();
        }

        // NOTE: Inversion (if required) is handled at the point the Constant Current Drivers themselves are set...
        controller.Override( current, false );

        _setupCurrentExpiry.Start( time );
    }


    /// Re-initialise the Constant Current Driver device. This is required to be done
    /// when the Mux switches over.
    /// Any errors will be caught by the AxisSupervisor as it polls the device 'Status'.
    ///
    void JetAxesManager::ReinitialiseConstantCurrentDriver()
    {
        // PENDING - This is a bit of an abuse of the HAL abstraction, and could be tidied up if a more
        // general method for re-initialised drivers was implemented.
        _DEBUG_ASSERT_( _pcurrentController != nullptr );
        if ( _pcurrentController != nullptr )
        {
            _pcurrentController->Reinitialise();
        }

    }

    void JetAxesManager::StartOpenLoopCurrentPulseAsRequired( JetAxisController& controller,
                                                              HJTypes::PercentageShort currentPercentage,
                                                              HJTypes::TimeInterval pulseTime,
                                                              HJTypes::IncDec incDec,
                                                              Timing::ExpiryTimer& timer,
                                                              HJTypes::IncDec& openLoopFeedback )
    {
        if ( IsInRange( currentPercentage ) && IsInRange( pulseTime ) )
        {
            if ( incDec == HJTypes::IncDec::Increment )
            {
                // +ve current - Whether this drives the Solenoid actually labelled as the 'Plus' one depends on Solenoid Polarity Inversion...
                controller.Override( Convert::TypeTo<HJTypes::PercentageShortBipolar>( currentPercentage ) );
                timer.Start( pulseTime );
                openLoopFeedback = HJTypes::IncDec::Increment;
            }
            else if ( incDec == HJTypes::IncDec::Decrement )
            {
                // -ve current - Whether this drives the Solenoid actually labelled as the 'Minus' one depends on Solenoid Polarity Inversion...
                controller.Override( 0 - Convert::TypeTo<HJTypes::PercentageShortBipolar>( currentPercentage ) );
                timer.Start( pulseTime );
                openLoopFeedback = HJTypes::IncDec::Decrement;
            }
            else
            {
                // Do nothing. OpenLoopFeedback will be set back to IncDec::None once the Open Loop Current Pulse ends,
                // or when Open Loop control is no longer active.
            }
        }
    }


    void JetAxesManager::HandleAxisUpdate( JetAxisSupervisorSTM& axis,
                                           HJTypes::PercentageUnipolar output, bool outputIsRamping,
                                           HJTypes::IncDec incDec, HJTypes::IncDec& lastIncDec,
                                           HJTypes::PercentageShort currentPercentage, HJTypes::TimeInterval pulseTime,
                                           Timing::ExpiryTimer& timer,
                                           HJTypes::IncDec& openLoopFeedback )
    {
        axis.UpdateHydraulicPowerState( _hydraulicPowerIsPresent );

        if ( (output == HJTypes::PercentageBipolar::NotFitted) && (incDec != HJTypes::IncDec::Invalid) )
        {
            // Open loop Inc/Dec mode
            axis.EnterOpenLoop();

            if ( lastIncDec != incDec )
            {
                StartOpenLoopCurrentPulseAsRequired( axis.Controller, currentPercentage, pulseTime, incDec, timer, openLoopFeedback );
            }

            // Make sure our open-loop timer is in run mode (in order to signal an override to the AxisSupervisor)
            // Start(0) will give IsRunning() and IsExpired() both true
            timer.StartIfNotAlreadyRunning( 0 );
        }
        else
        {
            // Closed loop position mode
            openLoopFeedback = HJTypes::IncDec::None;
            if ( timer.IsRunning() || ( axis.GetState() == JetAxisSupervisorSTM::State::OpenLoop ) )
            {
                // Disable any OpenLoop behaviour
                timer.Stop();
                axis.Controller.Override( HJTypes::PercentageShortBipolar::NotFitted );
                axis.ExitOpenLoop();

                // If both SP and PV are good, this kicks the state machine into Ready state.
                axis.CheckGood();
            }

            // Set the Position Output
            axis.UpdateOutput( output, outputIsRamping );
        }

        // Save Inc/Dec state for next time.
        lastIncDec = incDec;
    }

}
// namespace AVX3
