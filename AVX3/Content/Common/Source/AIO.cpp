/// Reconfigurable local and remote Analog IO.
///
/// Routes each Local AnalogOutputFunction to a HAL::SetDAC() *OR* HAL::SetPWMDutyCycle() (or several, or not)
/// Routes each Local AnalogInputFunction to a HAL::ReadADC() *OR* HAL::ReadPWMDutyCycle() (or not)
///
/// Routes each Remote AnalogOutputFunction to a RemoteSetAOUTFunction (or several, or not)
/// Routes each Remote AnalogInputFunction to a RemoteReadAINFunction (or not)
///
/// PENDING: Local AIO IS NOT FULLY IMPLEMENTED YET!!! I've done some spit-balling, but you want it, you make it work...
///------------------------------------------------------------------------------------------------------------------------------------------
///
/// Operations on Outputs (including Configuration) are guarded by a mutex. Similarly, operations on Inputs are guarded by an independent
/// mutex. This prevents both calls to Configure from invalidating the internal lookups while in progress. For local Inputs and Outputs, it also
/// ensures that regardless of the configuration, there will not be two threads writing to the same HAL Driver at the same time (assuming no other
/// code is using HAL directly). Reads and Writes will happen immediately, on the same thread as the caller.
///
/// Name is a logical extension of the existing "DIO".
///

#include "AIO.h"
#include "MuxManager.h"

#include "HJTypes/Utilities.h"
#include "HJDataUtilities/Enum.h"
#include "HJDataUtilities/Convert.h"
#include "HamRTime/Threading/AutoLock.h"

using namespace AVX3;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Drivers;
using namespace HamJet::Data::Utilities;
using namespace HamJet::RTE::Collections;
using HamJet::RTE::Threading::AutoLock;


AIO::RemoteReadAINFunction AIO::_remoteRead( nullptr );
AIO::RemoteSetAOUTFunction AIO::_remoteSet( nullptr );


void AIO::SetRemotePinFunctions( const RemoteReadAINFunction& read,
                                 const RemoteSetAOUTFunction& set )
{
    _remoteRead = read;
    _remoteSet = set;
}

void AIO::ConfigureLocal( const Span<const LocalInputConfiguration*>& localInputs,
                          const Span<const LocalOutputConfiguration*>& localOutputs )
{
    // Use scopes to avoid locking the mutex any longer than we need to
    // Local Inputs:
    {
        AutoLock lock( _localInputMutex );

        _localInputs.Clear();
        for ( const auto& configuration : localInputs )
        {
            if ( ( ( Enum::Value( configuration.Pin ) == HWMap::ChannelNone ) && ( Enum::Value( configuration.PWMPin ) == HWMap::ChannelNone ) ) ||
                 ( ( Enum::Value( configuration.Pin ) != HWMap::ChannelNone ) && ( Enum::Value( configuration.PWMPin ) != HWMap::ChannelNone ) ) )
            {
                // This is probably a programming error. In any case we don't need this in the map...
                _DEBUG_ASSERT_( false );
            }
            else if ( configuration.Function == AnalogInputFunction::NotFitted )
            {
                // Function is NotFitted: We don't have to do anything here except not copy it in
            }
            else
            {
                // The Map will catch and refuse to Insert any Functions that are already present (this is not a MultiMap).
                // Note that even unsupported Functions (either by time, app type, or configuration) will still happily go into the map.
                // They will just never end up being used.
                // It is up to the Node App/Field Support Parameter validation to protect against this, if desired.
                const bool inserted = _localInputs.Insert(
                    {
                        configuration.Function,
                        LocalInput{ configuration.Pin, configuration.PWMPin, configuration.RequiresMux }
                    } );
                // Span given was too large, too full, or contains duplicates if this fails
                _DEBUG_ASSERT_( inserted );
            }
        }
        // The Input Mutex is released here
    }
    // Local Outputs:
    {
        AutoLock lock( _localOutputMutex );

        // We assume that the actual Pins in the OutputMap given will not change across configurations.
        // The Output Function and Active State of course can change.
        // Because of this, we don't need to reset the old pins: we assume that they will be updated
        // to reflect their new function very, very soon, with the exception of Pins that have been assigned no function.
        // So first up, wipe the slate clean.
        _localOutputs.Clear();
        // Then fill it back up again
        for ( const auto& configuration : localOutputs )
        {
            if ( ( ( Enum::Value( configuration.Pin ) == HWMap::ChannelNone ) && ( Enum::Value( configuration.PWMPin ) == HWMap::ChannelNone ) ) ||
                 ( ( Enum::Value( configuration.Pin ) != HWMap::ChannelNone ) && ( Enum::Value( configuration.PWMPin ) != HWMap::ChannelNone ) ) )
            {
                // This is probably a programming error. In any case we don't need this in the map...
                _DEBUG_ASSERT_( false );
            }
            else if ( configuration.Function == AnalogOutputFunction::NotFitted )
            {
                // Function is NotFitted
                // As nothing else will be controlling this pin, set it to '0' now.
                if ( configuration.Pin != HWMap::ChannelNone )
                {
                    HAL::SetDAC( configuration.Pin, 0 );
                }
                if ( configuration.PWMPin != HWMap::ChannelNone )
                {
                    HAL::SetPWMDutyCycle( configuration.PWMPin, 0 );
                }
            }
            else
            {
                // Note that even unsupported Functions (either by time, app type, or configuration) will still happily go into the map.
                // They will just never be used and the pin state will be left wherever it was (which will return to the HW default on power cycle).
                // It is up to the Node App/Field Support Parameter validation to protect against this (if they default the Parameter to NotFitted,
                // the pin will be set inactive just above).
                const bool inserted = _localOutputs.Insert(
                    {
                        configuration.Function,
                        LocalOutput{ configuration.Pin, configuration.PWMPin, configuration.RequiresMux }
                    } );
                // Span given was too large or too full if this fails
                _DEBUG_ASSERT_( inserted );
            }
        }
        // The Output Mutex is released here
    }
    // All done, inform any dependents
    AIOConfigurationUpdated();
}

void AIO::ConfigureRemote( const Span<const RemoteInputConfiguration*>& remoteInputs,
                           const Span<const RemoteOutputConfiguration*>& remoteOutputs )
{
    // Use scopes to avoid locking the mutex any longer than we need to
    // Remote Inputs:
    {
        AutoLock lock( _remoteInputMutex );

        _remoteInputs.Clear();
        for ( const auto& configuration : remoteInputs )
        {
            if ( configuration.Pin == 0xFF )
            {
                // This is probably a programming error - the equivalent of `ChannelNone`. In any case we don't need this in the map...
                _DEBUG_ASSERT_( false );
            }
            else if ( configuration.Function != AnalogInputFunction::NotFitted )
            {
                // Build the input!
                bool inserted = false;
                // Check if we already have this input function set for local AIO pins
                if ( !_localInputs.Contains( configuration.Function ) )
                {
                    inserted = _remoteInputs.Insert(
                        {
                            configuration.Function,
                            RemoteInput{ configuration.Pin }
                        } );
                }
                // Span given was too large, too full, or contains duplicates if this fails
                _DEBUG_ASSERT_( inserted );
            }
            else
            {
                // Not using this Analog In - DO NOTHING!
            }
        }
    }
    // Remote Outputs:
    {
        AutoLock lock( _remoteOutputMutex );

        _remoteOutputs.Clear();
        for ( const auto& configuration : remoteOutputs )
        {
            if ( configuration.Pin == 0xFF )
            {
                // This is probably a programming error - the equivalent of `ChannelNone`. In any case we don't need this in the map...
                _DEBUG_ASSERT_( false );
            }
            else if ( configuration.Function != AnalogOutputFunction::NotFitted )
            {
                // Build the output!
                const bool inserted = _remoteOutputs.Insert(
                    {
                        configuration.Function,
                        RemoteOutput{ configuration.Pin }
                    } );
                // Span given was too large, too full, or contains duplicates if this fails
                _DEBUG_ASSERT_( inserted );
            }
            else
            {
                // Not using this Analog Out - Set to 'Not Fitted'.
                if ( _remoteSet.IsValid() )
                {
                    (void)( _remoteSet )( configuration.Pin, PercentageUnipolar::NotFitted );
                }
            }
        }
    }
    // All done, inform any dependents
    AIOConfigurationUpdated();
}

void AIO::Flush()
{
    // Local Outputs:
    {
        AutoLock lock( _localOutputMutex );

        // PENDING: There is a trade-off between functionality, scope, and memory usage here.

        for ( const auto& [function, output] : _localOutputs )
        {
            // We only have valid Pin configurations in our Map, so we don't need to check here
            (void)SetLocalAnalogOut( output );
        }
    }
    // Remote Outputs:
    if ( _remoteSet.IsValid() )
    {
        AutoLock lock( _remoteOutputMutex );

        for ( const auto& [function, output] : _remoteOutputs )
        {
            // There should be no `ChannelNone` equivalent in our Map, so we don't need to check here
            // We also don't check for 'IsInRange' - the external function is assumed to handle that...
            (void)( _remoteSet )( output.ID, output.Value );
        }
    }
}


// Read an Input with the given Function, immediately (this is not cached from an earlier read).
Signal AIO::ReadInput( HamJet::Types::HJTypes::AnalogInputFunction function )
{
    // Local Inputs:
    {
        AutoLock lock( _localInputMutex );

        if ( auto* pinput = _localInputs.At( function );
             pinput != nullptr )
        {
            // Found it!!!
            if ( pinput->RequiresMux && !MuxManager::HaveMux() )
            {
                pinput->Value = Signal::Error;
            }
            else
            {
                if ( int32_t rawADCValue = 0L;
                     ( pinput->AnalogPin != HWMap::ChannelNone ) && HAL::ReadADC( pinput->AnalogPin, rawADCValue ) )
                {
                    // I find it weird that we don't have ANY Convert functions that will go direct from an Integer Type to a %-age based HJ Type.
                    // Yes, there is 'IntegerTo' but that requires the integer to be at the scale of the HJ Type (i.e. '50' for '50%'); and it
                    // cannot allow for 50.123%.
                    // I just want to go ScaleTo<Signal>( adcValue, 0, ADCDriver::BaseFSD ) but without resorting to floats...
                    static_assert( ( FieldValue::Minimum == 0 ) && ( FieldValue::Maximum == ADCDriver::BaseFSD ),
                                    "ERROR: Cannot use FieldValue as a direct equivalent for ADC value!" );
                    FieldValue value = Convert::IntegerTo<FieldValue>( rawADCValue );
                    pinput->Value = Convert::ScaleTo<Signal, FieldValue>( value, FieldValue::Minimum, FieldValue::Maximum );
                }
                else if ( uint16_t rawPWMValue = 0;
                          ( pinput->PWMPin != HWMap::ChannelNone ) && HAL::ReadPWMDutyCycle( pinput->PWMPin, rawPWMValue ) )
                {
                    static_assert( ( FieldValue::Minimum == 0 ) && ( FieldValue::Maximum == PWMDriver::BaseFSD ),
                                    "ERROR: Cannot use FieldValue as a direct equivalent for PWM Duty Cycle value!" );
                    FieldValue value = Convert::IntegerTo<FieldValue>( rawADCValue );
                    pinput->Value = Convert::ScaleTo<Signal, FieldValue>( value, FieldValue::Minimum, FieldValue::Maximum );
                }
                else
                {
                    // Read failed, Error
                    pinput->Value = Signal::Error;
                }
            }
            return pinput->Value;
        }
    }
    // Remote Inputs:
    if ( _remoteRead.IsValid() )
    {
        AutoLock lock( _remoteInputMutex );

        if ( auto* pinput = _remoteInputs.At( function );
             pinput != nullptr )
        {
            // Found it!!!
            if ( HamJet::Types::HJTypes::Signal rawValue;
                 ( _remoteRead )( pinput->ID, rawValue ) )
            {
                // Read succeeded
                pinput->Value = rawValue;
            }
            else
            {
                // Read failed, Error
                pinput->Value = Signal::Error;
            }
            return pinput->Value;
        }
    }
    // No Pin configured with this function
    return Signal::NotFitted;
}

// Returns whether any pin is configured for this function.
bool AIO::OutputIsFitted( AnalogOutputFunction function )
{
    bool isFitted = false;
    // Local Outputs:
    {
        AutoLock lock( _localOutputMutex );
        isFitted = _localOutputs.Contains( function );
    }
    // Only ONE collection needs to have it for the answer to be "Yes"...
    if ( !isFitted )
    {
        // Remote Outputs:
        AutoLock lock( _remoteOutputMutex );
        isFitted = _remoteOutputs.Contains( function );
    }
    return isFitted;
}

// Set the Output(s) with the given Function to the given value, immediately.
// NOTE: This is for local output pins ONLY! Remote pin bound this to function will be skipped/ignored.
Discrete AIO::SetOutputImmediately( AnalogOutputFunction function, PercentageUnipolar value )
{
    AutoLock lock( _localOutputMutex );

    // Assume no pins configured to this function, expecting a counterexample
    Utilities::OverallResult result = {};

    for ( auto& [key, output] : _localOutputs.EqualRange( function ) )
    {
        output.Value = value;
        result.AddResult( SetLocalAnalogOut( output ) );
    }

    // Ignore function assigned to remote output
    _DEBUG_ASSERT_INFO_( !_remoteOutputs.Contains( function ), "SetOutputImmediately is not supported for remote AIO pins!" );

    return result.Value;
}

// Set the Output(s) with the given Function to the given value, on the next call to Flush.
// Returns false if this function does not have a pin configured OR the value is invalid.
// Otherwise returns true (setting is deferred).
bool AIO::SetOutputDeferred( AnalogOutputFunction function, PercentageUnipolar value )
{
    if ( !IsValid( value ) )
    {
        return false;
    }

    // Assume no pins configured to this function, expecting a counterexample
    bool result = false;

    // Local Outputs:
    {
        AutoLock lock( _localOutputMutex );
        for ( auto& [key, output] : _localOutputs.EqualRange( function ) )
        {
            output.Value = value;
            result = true;
        }
    }
    // Remote Outputs:
    {
        AutoLock lock( _remoteOutputMutex );
        for ( auto& [key, output] : _remoteOutputs.EqualRange( function ) )
        {
            output.Value = value;
            result = true;
        }
    }
    return result;
}


bool AIO::SetLocalAnalogOut( const LocalOutput& output )
{
    // We only have valid Pin configurations in our Map, so we don't need to check at the start...
    if ( output.RequiresMux && !MuxManager::HaveMux() )
    {
        return false;
    }
    if ( IsInRange( output.Value ) )
    {
        if ( output.AnalogPin != HWMap::ChannelNone )
        {
            const auto valueToSet = Convert::ScaleToInteger<uint16_t>( output.Value,
                                                                       { PercentageUnipolar::NominalMinimum }, { PercentageUnipolar::NominalMaximum },
                                                                       0u, DACDriver::BaseFSD );
            // Apparently this never fails!!! Or at least it won't tell us if it does...
            HAL::SetDAC( output.AnalogPin, valueToSet );
            return true;
        }
        if ( output.PWMPin != HWMap::ChannelNone )
        {
            const auto valueToSet = Convert::ScaleToInteger<uint16_t>( output.Value,
                                                                       { PercentageUnipolar::NominalMinimum }, { PercentageUnipolar::NominalMaximum },
                                                                       0u, PWMDriver::BaseFSD );
            return HAL::SetPWMDutyCycle( output.PWMPin, valueToSet );
        }
    }
    // The only OOR value that counts as "Success"!
    return output.Value == PercentageUnipolar::NotFitted;
}
