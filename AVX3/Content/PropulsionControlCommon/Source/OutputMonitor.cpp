/// Output Monitor is used to monitor currents on output channels.
/// Will raise faults a current is seen when the output is disabled,
/// or if insufficient current is sent when the output is enabled.
/// Also provides diagnostic access to the measured current values.
///

// Includes
#include "OutputMonitor.h"
#include "Utilities.h"
#include "DIO.h"
#include "HJDataUtilities/Convert.h"

using namespace AVX3;
using namespace HamJet::Drivers;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Data::Utilities;
using namespace HamJet::RTE::Patterns;

// Defines & Macros

// Class Implementation

OutputMonitor::OutputMonitor() :
    _reading( 0 ),
    _callback( this, &OutputMonitor::UpdateMonitoredOutput ),
    _channel( static_cast<HWMap::ADCChannel>( HWMap::ChannelNone ) ),
    _shunt( ResistanceSuperLow::Error ),
    _threshold( Current::Error ),
    _status( ErrorNo::ErrorNotInitialised ),
    _hasFault( false ),
    _lastReadOK( false ),
    _isPaused( true ),
    _adcErrorLeakyBucket( _ADCErrorIncrement, _ADCErrorDecrement ),
    _stateNotExpectedLeakyBucket( _StateIncrement, _StateDecrement )
{
}

void OutputMonitor::SetHardware( HWMap::ADCChannel channel,
                                 ResistanceSuperLow shunt,
                                 HWMap::OutputPin enablingPin )
{
    _channel = channel;
    _shunt = shunt;
    _enablingPin = enablingPin;
    // Diagnostics and Faults prior to this are now stale.
    Reset();
    CheckInitialisation();
}

void OutputMonitor::SetThreshold( Current threshold )
{
    _threshold = threshold;
    // Faults prior to this are now stale.
    Reset();
    CheckInitialisation();
}

void OutputMonitor::Reset()
{
    _hasFault = false;
    _adcErrorLeakyBucket.Reset();
    _stateNotExpectedLeakyBucket.Reset();
    _currentDiagnostic.Update<CurrentBipolar>( CurrentBipolar::NotFitted, IsInRange );
}

void OutputMonitor::CheckOutput()
{
    if ( !_isPaused )
    {
        Discrete outputState = OutputState();
        bool engaged = DIO::LastWrite( _enablingPin ) == Discrete::On;
        bool isOk = ( outputState == ( engaged ? Discrete::On : Discrete::Off ) ||
                      outputState == Discrete::NotFitted );
        bool isError = ( outputState == Discrete::Error );

        _hasFault = isError || _stateNotExpectedLeakyBucket.Update( !isOk );
    }
}

bool OutputMonitor::HasFault() const
{
    return ( ( _status != ErrorNo::ErrorOK ) || _hasFault );
}

HamJet::RTE::Diagnostics::LevelDiagnostic& OutputMonitor::CurrentDiagnostic()
{
    return _currentDiagnostic;
}

void OutputMonitor::CheckInitialisation()
{
    // The threshold may be NotFitted
    bool thresholdIsValid = ( ( IsInRange( _threshold ) ) ||
                              ( _threshold == Current::NotFitted ) );

    if ( ( _channel != HWMap::ChannelNone ) &&
         ( thresholdIsValid ) &&
         ( IsInRange( _shunt ) ) &&
         _enablingPin != HWMap::ChannelNone )
    {
        _status = ErrorNo::ErrorOK;
    }
    else
    {
        _status = ErrorNo::ErrorNotInitialised;
    }
}

Discrete OutputMonitor::OutputState()
{
    Discrete outputState = Discrete::Error;
    if ( _channel == HWMap::ChannelNone )
    {
        // Can't measure
        outputState = Discrete::Error;
    }
    else
    {
        Current absoluteCurrent = Current::Error;

        // We now read asynchronously. In most cases, we are dealing with
        // the reading one cycle behind but that's fine, as we have a leaky bucket on it.
        // NOTE: if bus is busy, callback will not be called!
        HAL::ReadADCAsync( _channel, _callback );

        if ( !_lastReadOK )
        {
            // Failed to read from the device, wait for the bucket to fill before reporting Error.
            // This stops transient comms issues from flagging faults
            // The VoltageDevice Faults will still be raised and the Diagnostic will go to Error,
            // but there won't be any Alarms triggered off these events.
            _adcErrorLeakyBucket.Increment();
            outputState = _adcErrorLeakyBucket.IsFaulty() ? Discrete::Error
                                                          : Discrete::NotFitted;
        }
        else
        {
            _adcErrorLeakyBucket.Decrement();
            // WE know the reading is directly in uV, but we shouldn't have to - the ISL28023 should know for us.
            // See Ticket #6686
            static_assert( VoltageBipolarLong::Scale == 1'000'000, "ERROR: Cannot translate directly from uV ADC reading to VoltageBipolarLong!" );
            VoltageBipolarLong reading = VoltageBipolarLong{ _reading };
            // Ticket #7706 - Need to interpret this ADC reading absolutely - the monitor current can be legitimately negative or positive
            absoluteCurrent = Utilities::VoltageTo<Current>( reading, _shunt );

            if ( _threshold == Current::NotFitted )
            {
                outputState = Discrete::NotFitted;
            }
            else if ( !IsInRange( _threshold ) )
            {
                // Can't compare
                outputState = Discrete::Error;
            }
            else
            {
                if ( !IsInRange( absoluteCurrent ) )
                {
                    // Bad current reading
                    outputState = Discrete::Error;
                }
                else
                {
                    if ( absoluteCurrent >= _threshold )
                    {
                        outputState = Discrete::On;
                    }
                    else
                    {
                        outputState = Discrete::Off;
                    }
                }
            }
        }

        // Note this diagnostic is a Current Bipolar, we just always give it an absolute value from this specific class
        _currentDiagnostic.Update( Convert::TypeTo<CurrentBipolar>( absoluteCurrent ), IsInRange );
    }
    return outputState;
}

void OutputMonitor::UpdateMonitoredOutput( bool success, int32_t reading )
{
    // WARNING: This is called from an ISR
    // It could even be called after the check for _lastReadOK in OutputState(), but before the use of _reading.
    // So only set reading on a valid read. That way if a read fails after the check,
    // it does not update the _reading and OutputState() continues for that call as if it didn't fail.
    // This still assumes the assignment to _reading is atomic and not re-ordered relative to the check.
    // _reading should really be a std::atomic<int32_t> to guarantee this.
    _lastReadOK = success;
    if ( success )
    {
        _reading = reading;
    }
}