/// Autopilot Manager
///

// Includes
#include "AutopilotManager.h"
#include "APIModelManager.h"
#include "SDUAPIParameters.h"

#include "OperatingConditionManager.h"

#include "Generated/HWMap.h"

#include "HamRTime/Math/Math.h"

using namespace HamJet::Data::Utilities;
using namespace HamJet::Drivers;
using namespace HamJet::Protocols;
using namespace HamJet::RTE::Timing;
using namespace HamJet::RTE::Math;
using namespace HamJet::RTE::Utilities;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Models;


// Defines & Macros

// Types

namespace AVX3
{
    // Constant data

    // Local data
    ErrorNo AutopilotManager::Status = ErrorNotInitialised;
    bool AutopilotManager::_activated = false;
    bool AutopilotManager::_engaged = false;

    RateLimitedSender AutopilotManager::_autopilotInputSender;
    AVX3Protocol::AutopilotInput AutopilotManager::_autopilotInput = AVX3Protocol::AutopilotInput( Discrete::Off, 0 );

    // Feedback Fault Monitoring
    SimpleLeakyBucket AutopilotManager::_feedbackFaultBucket( _FeedbackFaultIncrement, _FeedbackFaultDecrement );

    AutopilotTransducerBuilder* AutopilotManager::_ptransducerBuilder = nullptr;

    // Timer for detecting Multiple Autopilots
    ExpiryTimer AutopilotManager::_multipleAutopilotsTimer;


    // Class Implementation

    void AutopilotManager::Init()
    {
        // Make these on the 'stack' here as the AutopilotTransducerBuilder makes its own copy
        AutopilotFeedbackOutputHardware outputHardware( HWMap::DACChannel::DACAPI_DAC1, HWMap::DACAPI_DAC2,
                                                        HWMap::AACChannel::AACAPI_OUT,
                                                        HWMap::PWMChannel::PWMAPI_DAC_SW, HWMap::PWMChannel::PWMAPI_OPEN_D );
        AutopilotInputSensorHardware inputHardware( HWMap::InputAP_STEER_PORT, HWMap::InputAP_STEER_STBD,
                                                    HWMap::ADCChannel::ADCRUDDER_IN );

        static AutopilotTransducerBuilder transducerBuilder( outputHardware, HWMap::ADCChannel::ADCRUDDER_OUT, inputHardware );
        _ptransducerBuilder = &transducerBuilder;

        _feedbackFaultBucket.Reset();

        Status = ErrorDefaulted;
    }


    void AutopilotManager::HandleNewParametersLoaded()
    {
        // This should not be called before Init!
        _TRACE_ASSERT_( _ptransducerBuilder != nullptr );

        // We assume that this handler will only be called when Stopped or Non-Functional.
        _DEBUG_ASSERT_( ( OperatingConditionManager::OperatingConditionState() == OperatingConditionSTM::State::Stopped ) ||
                        ( OperatingConditionManager::OperatingConditionState() == OperatingConditionSTM::State::FunctionalInitialisation ) ||
                        ( OperatingConditionManager::OperatingConditionState() == OperatingConditionSTM::State::NonFunctionalWithCriticalFaults ) );

        if ( ( OperatingConditionManager::OperatingConditionState() == OperatingConditionSTM::State::Stopped ) ||
             ( OperatingConditionManager::OperatingConditionState() == OperatingConditionSTM::State::FunctionalInitialisation ) ||
             ( OperatingConditionManager::OperatingConditionState() == OperatingConditionSTM::State::NonFunctionalWithCriticalFaults ) )
        {
            // Clear out any old transducers
            _ptransducerBuilder->Clear();

            // Always attempt to create the Feedback Actuator. Even if Autopilot is not fitted to this SDU,
            // the hardware may be used as an analog output
            ( void )_ptransducerBuilder->Make( SDUAPIParameters::FeedbackType(),
                                               AutopilotFeedbackActuator::VoltageRange
                                               {
                                                   SDUAPIParameters::FeedbackVoltagePort(),
                                                   SDUAPIParameters::FeedbackVoltageMid(),
                                                   SDUAPIParameters::FeedbackVoltageStarboard(),
                                               },
                                               AutopilotFeedbackActuator::FrequencyRange
                                               {
                                                   SDUAPIParameters::FeedbackFrequencyPort(),
                                                   SDUAPIParameters::FeedbackFrequencyMid(),
                                                   SDUAPIParameters::FeedbackFrequencyStarboard(),
                                               },
                                               AutopilotFeedbackActuator::PWMRange
                                               {
                                                   SDUAPIParameters::FeedbackDutyCyclePort(),
                                                   SDUAPIParameters::FeedbackDutyCycleMid(),
                                                   SDUAPIParameters::FeedbackDutyCycleStarboard()
                                               },
                                               AutopilotFeedbackActuator::CurrentRange
                                               {
                                                   SDUAPIParameters::FeedbackCurrentPort(),
                                                   SDUAPIParameters::FeedbackCurrentMid(),
                                                   SDUAPIParameters::FeedbackCurrentStarboard()
                                               } );

            if ( SDUAPIParameters::FeedbackType() == AutopilotFeedbackType::NotFitted )
            {
                // Sure. No worries.
                Status = _ptransducerBuilder->ActiveActuator() == nullptr ? ErrorOK : ErrorUnknown;
            }
            else
            {
                Status = _ptransducerBuilder->ActiveActuator() != nullptr ? ErrorOK : ErrorNotInitialised;
            }
            // Set initial steering feedback to 0 - only has effect if we have an Actuator
            SetFeedback( Convert::ConstantTo<PercentageBipolar>( 0 ) );
            _feedbackFaultBucket.Reset();

            if ( SDUAPIParameters::AutopilotIsFitted() )
            {
                // Don't create the Input Sensor unless we have a valid Feedback Actuator
                if ( Status == ErrorOK )
                {
                    ( void )_ptransducerBuilder->Make( SDUAPIParameters::InputType(),
                                                       SDUAPIParameters::BangBangInputSlewRate(),
                                                       _InputUpdateTime,
                                                       SDUAPIParameters::AnalogInputPort(),
                                                       SDUAPIParameters::AnalogInputMid(),
                                                       SDUAPIParameters::AnalogInputStarboard() );
                    if ( SDUAPIParameters::InputType() == AutopilotInputType::NotFitted )
                    {
                        // Sure. No worries.
                        Status = _ptransducerBuilder->ActiveSensor() == nullptr ? ErrorOK : ErrorUnknown;
                    }
                    else
                    {
                        // AutopilotManager cannot be initialised. Do nothing now.
                        Status = _ptransducerBuilder->ActiveSensor() != nullptr ? ErrorOK : ErrorNotInitialised;
                    }
                }
            }
        }
    }

    const char* AutopilotManager::AutopilotParametersAreSupported( SDUAPINodeRecord::ParametersSection& parameters,
                                                                   SDUAPINodeRecord::ConfigurationSection& configuration )
    {
        bool feedbackIsSupported = ( _ptransducerBuilder->ParametersAreSupported( parameters.AutopilotFeedback.Type,
                                                                                  AutopilotFeedbackActuator::VoltageRange
                                                                                  {
                                                                                      parameters.AutopilotFeedback.VoltagePort,
                                                                                      parameters.AutopilotFeedback.VoltageMid,
                                                                                      parameters.AutopilotFeedback.VoltageStarboard
                                                                                  },
                                                                                  AutopilotFeedbackActuator::FrequencyRange
                                                                                  {
                                                                                      parameters.AutopilotFeedback.FrequencyPort,
                                                                                      parameters.AutopilotFeedback.FrequencyMid,
                                                                                      parameters.AutopilotFeedback.FrequencyStarboard
                                                                                  },
                                                                                  AutopilotFeedbackActuator::PWMRange
                                                                                  {
                                                                                      parameters.AutopilotFeedback.DutyCyclePort,
                                                                                      parameters.AutopilotFeedback.DutyCycleMid,
                                                                                      parameters.AutopilotFeedback.DutyCycleStarboard
                                                                                  },
                                                                                  AutopilotFeedbackActuator::CurrentRange
                                                                                  {
                                                                                      parameters.AutopilotFeedback.CurrentPort,
                                                                                      parameters.AutopilotFeedback.CurrentMid,
                                                                                      parameters.AutopilotFeedback.CurrentStarboard
                                                                                  } ) );
        if ( !feedbackIsSupported )
        {
            return "Autopilot: Unsupported Feedback Parameters.";
        }

        if ( configuration.Local.AutopilotIsFitted )
        {

            bool inputIsSupported = ( _ptransducerBuilder->ParametersAreSupported( parameters.AutopilotInput.Type,
                                                                                   parameters.AutopilotInput.BangBangInputSlewRate,
                                                                                   parameters.AutopilotInput.AnalogInputPort,
                                                                                   parameters.AutopilotInput.AnalogInputMid,
                                                                                   parameters.AutopilotInput.AnalogInputStarboard ) );

            if ( !inputIsSupported )
            {
                return "Autopilot: Unsupported Input Parameters.";
            }
        }

        // Ran the gauntlet successfully
        return nullptr;
    }

    void AutopilotManager::HandleFeedbackSync( SystemModels::AVX3::RemoteController& remoteController )
    {
        if ( OperatingConditionManager::IsOperational() )
        {
            HAL::WritePin( HWMap::OutputAP_STEER_ACTIVE, _engaged );

            if ( SDUAPIParameters::AutopilotIsFitted() )
            {
                // If we are engaged, send AutopilotInput messages every time we receive a FeedbackSync
                // Otherwise they are sent every second or on change elsewhere
                if ( _engaged )
                {
                    _autopilotInputSender.SendImmediately( &_autopilotInput );
                }
            }
        }
    }

    void AutopilotManager::HandleAutopilotFeedbackUpdated( SystemModels::AVX3::AutopilotController& autopilotController,
                                                           const SystemModels::AVX3::SourceEvents& eventFlags )
    {
        // Only interested in Updates (ignore Expiries)
        if ( eventFlags.LatchedSourceUpdated && OperatingConditionManager::IsOperational() )
        {
            _engaged = ( ( SDUAPIParameters::AutopilotIsFitted() ) &&
                         ( autopilotController.AutopilotState().Equals( AutopilotState::Engaged ) ) );

            // Always update the Feedback, if we don't have an Actuator fitted it will safely do nothing
            auto feedback = [&autopilotController]() -> PercentageBipolar
            {
                switch ( SDUAPIParameters::AutopilotFeedbackSource() )
                {
                case AnalogOutputSource::SteeringFeedback:
                    return SignalToPercentage( autopilotController.AutopilotSteeringFeedback() );
                case AnalogOutputSource::RemoteSteeringInput:
                    return SignalToPercentage( autopilotController.RemoteSteeringInput() );
                case AnalogOutputSource::NotFitted:
                    return PercentageBipolar::NotFitted;
                case AnalogOutputSource::Invalid:
                default:
                    return PercentageBipolar::Error;
                }
            };
            SetFeedback( feedback() );
        }
    }


    void AutopilotManager::SendAutopilotInput()
    {
        if ( OperatingConditionManager::IsOperational() )
        {
            if ( SDUAPIParameters::AutopilotIsFitted() )
            {
                // Send AutopilotInput message to VCUControl to control the vessel
                _autopilotInputSender.Send( &_autopilotInput );
            }
        }
    }

    void AutopilotManager::Poll()
    {
        // ALWAYS poll the Input IF we have a Sensor - but it may have no effect if we're not Activated...
        // This way it's always available for Diagnostics, etc...
        if ( _ptransducerBuilder->ActiveSensor() != nullptr )
        {
            _ptransducerBuilder->ActiveSensor()->UpdateInput( _activated );
        }

        if ( OperatingConditionManager::IsOperational() )
        {
            if ( SDUAPIParameters::AutopilotIsFitted() )
            {
                // Store previous state to determine if the autopilot has transitioned
                // from off to on.
                bool previousState = _activated;
                // If this call to ReadPin() fails, we will remain in our current state - this should be the
                // best course of action in this situation...
                ( void )HAL::ReadPin( HWMap::InputAP_ON, _activated, true );

                // Update the message
                if ( _activated )
                {
                    _autopilotInput.State = Discrete::On;
                    if ( _ptransducerBuilder->ActiveSensor() != nullptr )
                    {
                        _autopilotInput.Position = _ptransducerBuilder->ActiveSensor()->Input();
                    }
                    else
                    {
                        // Input is Unsupported
                        _autopilotInput.Position = 0;
                    }
                }
                else
                {
                    _autopilotInput.State = Discrete::Off;
                    _autopilotInput.Position = 0;
                }

                if ( _activated != previousState )
                {
                    // Send autopilot input immediately to trigger autopilot engage/disengage request
                    _autopilotInputSender.SendImmediately( &_autopilotInput );
                }
            }
        }

        // ALWAYS poll the Output Monitor IF we have an Actuator - but at a slower rate...
        // This way it's always available for Diagnostics, etc...
        {
            if ( _ptransducerBuilder->ActiveActuator() != nullptr )
            {
                static uint32_t monitorPoll = 0;

                if ( ++monitorPoll >= ( _OutputMonitorUpdateTime / _InputUpdateTime ) )
                {
                    monitorPoll = 0;

                    _ptransducerBuilder->ActiveActuator()->UpdateOutputMonitor();

                    // The output may not be set correctly. This is not a fault with the Actuator, so
                    // only compare monitored output that is in-range to desired feedback that is in-range...
                    // ALSO, Our Outputs are BIPOLAR and therefore have a span of 200% (+/-100%), BUT the
                    // Tolerance is UNIPOLAR - i.e. over a 100% span. So to line these up we need to either
                    // double the Tolerance, or halve the Output and MonitoredOutput.
                    // Since doubling the Tolerance could result in an overflow - we halve the values being
                    // compared...
                    bool isOk = ( !IsInRange( _ptransducerBuilder->ActiveActuator()->Output() ) ||
                                  !IsInRange( _ptransducerBuilder->ActiveActuator()->MonitoredOutput() ) ||
                                  IsWithinTolerance( ( SignalBipolar )( _ptransducerBuilder->ActiveActuator()->MonitoredOutput() / 2 ),
                                                     ( SignalBipolar )( Convert::TypeTo<SignalBipolar>( _ptransducerBuilder->ActiveActuator()->Output() ) / 2 ),
                                                     Convert::TypeTo<SignalBipolar>( SDUAPIParameters::FeedbackOutputMonitorTolerance() ) ) );
                    if ( isOk )
                    {
                        _feedbackFaultBucket.Decrement();
                    }
                    else
                    {
                        _feedbackFaultBucket.Increment();
                    }
                }
            }
        }
    }

    void AutopilotManager::SetFeedback( PercentageBipolar output )
    {
        if ( _ptransducerBuilder->ActiveActuator() != nullptr )
        {
            // Set the Feedback output value, if it's Out of Range let the Actuator handle it.
            _ptransducerBuilder->ActiveActuator()->SetOutput( output );
        }
        else
        {
            // Do nothing - leave Status untouched. The Autopilot Feedback may be 'Not Fitted'
        }
    }

    void AutopilotManager::HandleAutopilotInputMessage( const HamJet::Protocols::AVX3Protocol::AutopilotInput& message,
                                                        HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                        HamJet::Protocols::ISO11783Protocol::Address sourceAddress )
    {
        if ( SDUAPIParameters::AutopilotIsFitted() )
        {
            // If AutopilotIsFitted at this SDUAPI then it shouldn't receive any AutopilotInputs
            _multipleAutopilotsTimer.Start( _ExpiryTimeout );
        }
        else
        {
            // PENDING: Detect multiple Autopilots from SDUAPI not configured with autopilot
            // Don't need this for RNLI as this is needed for 3 or more SDUs
        }
    }

    bool AutopilotManager::MultipleAutopilotsDetected()
    {

        if ( !_multipleAutopilotsTimer.IsRunning() || _multipleAutopilotsTimer.IsExpired() )
        {
            return false;
        }
        else
        {
            // Timer is running and not expired which means there are multiple Autopilots detected
            return true;
        }
    }


    VoltageBipolar AutopilotManager::RudderOutput()
    {
        if ( ( _ptransducerBuilder == nullptr ) || ( _ptransducerBuilder->ActiveActuator() == nullptr ) )
        {
            return VoltageBipolar::NotFitted;
        }
        return _ptransducerBuilder->ActiveActuator()->MonitoredOutputVoltage();
    }

    VoltageBipolar AutopilotManager::RudderInput()
    {
        if ( ( _ptransducerBuilder == nullptr ) || ( _ptransducerBuilder->ActiveSensor() == nullptr ) )
        {
            return VoltageBipolar::NotFitted;
        }
        return _ptransducerBuilder->ActiveSensor()->InputVoltage();
    }

    PercentageBipolar AutopilotManager::SignalToPercentage( SystemModels::AVX3::Source<SignalBipolar>& source )
    {
        const auto value = source.Value( SignalBipolar::Error );
        switch ( value )
        {
        case SignalBipolar::NotFitted:
            return PercentageBipolar::NotFitted;
        case SignalBipolar::Error:
            return PercentageBipolar::Error;
        default:
            return Convert::TypeTo<PercentageBipolar>( value );
        }
    }
}
// namespace AVX3
