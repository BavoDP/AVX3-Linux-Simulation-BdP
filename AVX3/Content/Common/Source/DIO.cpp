/// Reconfigurable local and remote Digital IO
///------------------------------------------------------------------------------------------------------------------------------------------
/// For Local IOs:
///
/// Routes each OutputFunction to a HAL::OutputPin (or several, or not)
/// Routes each InputFunction to a HAL::InputPin (or not)
///
///------------------------------------------------------------------------------------------------------------------------------------------
/// For Remote IOs:
///
/// Routes each OutputFunction to a RemotePinWriteMultipleFunction (or several, or not)
/// Routes each InputFunction to a RemotePinReadFunction (or not)
///
///------------------------------------------------------------------------------------------------------------------------------------------
///
/// Operations on Outputs (including Configuration) are guarded by a mutex. Similarly, operations on Inputs are guarded by an independent
/// mutex. This prevents both calls to Configure from invalidating the internal lookups while in progress. For local Inputs and Outputs, it also
/// ensures that regardless of the configuration, there will not be two threads writing to the same HAL Driver at the same time (assuming no other
/// code is using HAL directly). Reads and Writes will happen immediately, on the same thread as the caller.
///
/// PENDING: If there can be conflicting Reads and Writes (e.g., on the same I2C device) should we have a single mutex for all IO?
/// Or a third mutex for interacting with HAL? Or should HAL Drivers just be made thread-safe?
///
/// This means that any call may block waiting for the mutex, so if you do not want to block one task waiting for another, you should use
/// DIO exclusively on a single task only. This is just an extension of the existing constraint that comes from using non-thread-safe HAL
/// drivers, the added complexity being that you can no longer reliably determine which driver or device a Function is coming from to
/// work around thread-safety issues by hand.
///
/// In the worst case, this may mean calculating and storing the desired output from the Main task and coming back on a Command task Tick.
/// Or in the Read case, reading on a Command task Tick and storing the result for later.
/// The decision to do so, and the implementation is left up to the users.
///
/// Name is not final, I just wanted something short (as it is replacing function calls to HAL::).
/// DIO is also the name of an immortal vampire who, when his head was cut off, reattached it to the body of his nemesis to continue his reign of terror.
/// Which is not too dissimilar from changing the function of a pin!
///
/// Said vampire was also named after the band. Holy Driver, Heaven and HAL, take your pick.
///

#include "DIO.h"
#include <algorithm>
#include "MuxManager.h"
#include "HJTypes/Utilities.h"
#include "HamRTime/Threading/AutoLock.h"
#include "HJDataUtilities/Enum.h"
#include "HJDataUtilities/Convert.h"
#include "PerformanceMonitor.h"
#include "HamRTime/Diagnostics/Trace.h"

using HamJet::RTE::Threading::AutoLock;
using namespace AVX3;
using namespace HamJet::RTE::Collections;
using namespace HamJet::Drivers;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Data::Utilities;
using namespace HamJet::RTE::Diagnostics;

namespace
{
    bool IsActive( bool state, SwitchState activeState )
    {
        // Noting that when (void)HAL::WritePin( relayX, true, true ) --> This closes the relay. Therefore this is the
        // active state which is the state of the relay when the function condition is met. This also applies for the remote pins.
        // There is another configurable parameter which is the RelayXActiveState that sets the desired active state of relay.
        // By default the Active State is Closed. Hence if the active state chooses Open, invert the discrete value.
        // This also applies to remote pins. They are all written as sense aware.
        switch ( activeState )
        {
        case SwitchState::Closed:
            return state;
        case SwitchState::Open:
            return !state;
        default:
            // If the Active State is NotFitted or Invalid, leave it always off
            return false;
        }
    }

}

DIO::RemotePinSetAsInputFunction DIO::_setAsInput( nullptr );
DIO::RemotePinReadFunction DIO::_remoteRead( nullptr );
DIO::RemotePinWriteMultipleFunction DIO::_remoteWriteMultiple( nullptr );

void DIO::SetRemotePinFunctions( const RemotePinSetAsInputFunction& setAsInput,
                                 const RemotePinReadFunction& read,
                                 const RemotePinWriteMultipleFunction& multipleWrite )
{
    _setAsInput = setAsInput;
    _remoteRead = read;
    _remoteWriteMultiple = multipleWrite;
}

void DIO::Configure( Span<const DIO::InputConfiguration*> inputConfiguration,
                     Span<const DIO::OutputConfiguration*> outputConfiguration,
                     Span<const RemoteIOConfiguration*> remoteIOConfiguration )
{
    // Use scopes to avoid locking the mutex any longer than we need to
    // Local Inputs:
    {
        AutoLock lock( _localInputMutex );

        _localInputs.Clear();

        for ( const auto& configuration : inputConfiguration )
        {
            if ( Enum::Value( configuration.Pin ) == HWMap::ChannelNone )
            {
                // This is probably a programming error. In any case we don't need this in the map.
                _DEBUG_ASSERT_( false );
            }
            else if ( configuration.Function == InputFunction::NotFitted )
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
                        LocalInput{ configuration.Pin, configuration.RequiresMux, configuration.ActiveState }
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
        for ( const auto& configuration : outputConfiguration )
        {
            if ( Enum::Value( configuration.Pin ) == HWMap::ChannelNone )
            {
                // This is probably a programming error. In any case we can't let this get into the map, as HAL::WriteMultiplePins doesn't
                // handle it well.
                _DEBUG_ASSERT_( false );
            }
            else if ( configuration.Function == OutputFunction::NotFitted )
            {
                // Function is NotFitted
                // As nothing else will be controlling this pin, set it to false (sense aware) now.
                HAL::WritePin( configuration.Pin, false, true );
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
                    LocalOutput{ configuration.Pin, configuration.RequiresMux, configuration.ActiveState, configuration.PulseTime }
                } );
                // Span given was too large or too full if this fails
                _DEBUG_ASSERT_( inserted );
            }
        }
        // The Output Mutex is released here
    }

    // Remote DIOs
    {
        AutoLock outputLock( _remoteOutputMutex );
        AutoLock inputLock( _remoteInputMutex );

        _remoteOutputs.Clear();
        _remoteInputs.Clear();

        FixedSizeVector<HamJet::RTE::Collections::Pair<uint_fast8_t, bool>, MaximumRemoteInputOutputCount> unusedRemotePins;

        for ( const auto& configuration : remoteIOConfiguration )
        {
            if ( configuration.OutputFunction != OutputFunction::NotFitted )
            {
                // Build the output!
                const bool inserted = _remoteOutputs.Insert(
                    {
                        configuration.OutputFunction,
                        RemoteOutput{ configuration.Pin, configuration.ActiveState, configuration.PulseTime }
                    } );
                // Span given was too large or too full if this fails
                _DEBUG_ASSERT_( inserted );
            }
            else if ( configuration.InputFunction != InputFunction::NotFitted )
            {
                // Build the input!
                bool inserted = false;
                // Check if we already have this input function set for local DIO pins
                if ( !_localInputs.Contains( configuration.InputFunction ) )
                {
                    inserted = _remoteInputs.Insert(
                        {
                            configuration.InputFunction,
                            RemoteInput{ configuration.Pin, configuration.ActiveState }
                        } );

                    if ( _setAsInput.IsValid() )
                    {
                        (void)( _setAsInput )( configuration.Pin );
                    }
                }

                // Span given was too large, too full, or contains duplicates if this fails
                _DEBUG_ASSERT_( inserted );
            }
            else
            {
                // Not using this IO. Set to Output Inactive.
                unusedRemotePins.Add( { configuration.Pin, false } );
            }
        }

        if ( _remoteWriteMultiple.IsValid() )
        {
            (void)( _remoteWriteMultiple )( unusedRemotePins.cbegin(), unusedRemotePins.Count() );
        }
    }

    // All done, inform any dependents
    DIOConfigurationUpdated();
}

void DIO::Flush()
{
    // Local Outputs
    {
        AutoLock lock( _localOutputMutex );

        // PENDING: There is a trade-off between functionality, scope, and memory usage here.
        // Given that there can be multiple Pins corresponding to a Function, or none at all, the N here is not the same as
        // the fixed HAL::WriteMultiplePins Capacity. It is non negotiable that all pins get written to, and ideally
        // they will be perfectly batched (as that is a significant optimisation for external IO). However if they cannot be
        // batched, it's not the end of the world. If batching cannot be guaranteed, it would be nice to allow some mechanism
        // (even if it's a little subtle) for the user to have some control over it.
        //
        // Option 1) With more work in HAL we could batch all the writes (possible with a WritePinDeferred + Flush)
        // Option 2) If we could define a worst-case M (number of pins with the same function) and use an
        //           N*M FixedSizeVector. This could be hard to manage, as M would flow all the way to Support applications.
        // Option 3) We could define a batch size and call WriteMultiplePins consecutively as we consume the range.
        //           This is what is done below, with a batch size of the maximum needed.
        //           In 99.999% of cases, this will be sufficient to always batch, but has follow through in case it doesn't.
        // Option 4) In 99% of cases, there will only be one Pin per Function. In the case that there are multiple pins per function,
        //           batch only the first one, and write the rest out separately. The pins for any given function are going to be
        //           sorted in the same order as Configure (no matter which Map is used).
        //           Therefore, if it's important that pins are written batched, the user can have a small amount of control by
        //           putting those pins first.
        //
        // Made static, which costs a Clear() each call, but moves a significant amount of storage off the stack.
        // This is thread-safe as the output mutex stops multiple calls to this function from getting here at the same time.
        static FixedSizeVector<HAL::Output, WriteMultipleLocalOutputsBatchSize> halOutputs;
        halOutputs.Clear();

        for ( const auto& [function, output] : _localOutputs )
        {
            // There should be no ChannelNone in our Map, so we don't need to check here
            if ( const auto pinState = output.PinState();
                 !output.SkipWrite() && pinState.has_value() )
            {
                halOutputs.Add( { output.Pin, pinState.value() } );
            }
            if ( halOutputs.FreeSpace() == 0 )
            {
                // We're full, send what we've got now and then start from scratch
                (void)( HAL::WriteMultiplePins<WriteMultipleLocalOutputsBatchSize>( halOutputs.cbegin(), halOutputs.Count(), true ) );
                halOutputs.Clear();
            }
        }

        // Either the dregs left behind from the above Writes, or all the pins (more likely the latter)
        (void)( HAL::WriteMultiplePins<WriteMultipleLocalOutputsBatchSize>( halOutputs.cbegin(), halOutputs.Count(), true ) );

        // Now that all Outputs have been written, Tick them
        for ( auto& [discard, output] : _localOutputs )
        {
            output.Tick();
        }
    }

    // Now take care of the Remote Outputs if any
    if ( AutoLock lock( _remoteOutputMutex );
         !_remoteOutputs.IsEmpty() && _remoteWriteMultiple.IsValid() )
    {
        static FixedSizeVector<HamJet::RTE::Collections::Pair<uint_fast8_t, bool>, MaximumRemoteInputOutputCount> remoteOutputs;
        remoteOutputs.Clear();

        for ( const auto& [function, output] : _remoteOutputs )
        {
            // There should be no ChannelNone in our Map, so we don't need to check here
            if ( const auto pinState = output.PinState();
                 pinState.has_value() )
            {
                remoteOutputs.Add( { output.Pin, pinState.value() } );
            }
        }

        // nullptr has been checked
        (void)( _remoteWriteMultiple )( remoteOutputs.cbegin(), remoteOutputs.Count() );

        // Now that all Outputs have been written, Tick them
        for ( auto& [discard, output] : _remoteOutputs )
        {
            output.Tick();
        }
    }
}

Discrete DIO::ReadInput( HamJet::Types::HJTypes::InputFunction function )
{
    // Local Inputs
    {
        AutoLock lock( _localInputMutex );

        if ( auto* pinput = _localInputs.At( function );
             pinput != nullptr )
        {
            if ( pinput->RequiresMux && !MuxManager::HaveMux() )
            {
                pinput->IsActive = Discrete::Error;
            }
            else if ( bool state = false; HAL::ReadPin( pinput->Pin, state, true ) )
            {
                // Read succeeded, apply the ActiveState inversion
                pinput->IsActive = IsActive( state, pinput->ActiveState ) ? Discrete::On : Discrete::Off;
            }
            else
            {
                // Read failed, Error
                pinput->IsActive = Discrete::Error;
            }
            return pinput->IsActive;
        }
    }

    // Now take care of the Remote Inputs if any
    if ( AutoLock lock( _remoteInputMutex );
         !_remoteInputs.IsEmpty() )
    {
        if ( auto* pinput = _remoteInputs.At( function );
             pinput != nullptr )
        {
            if ( bool state = false;
                 _remoteRead.IsValid() && ( _remoteRead )( pinput->Pin, state ) )
            {
                // Read succeeded, apply the ActiveState inversion
                pinput->IsActive = IsActive( state, pinput->ActiveState ) ? Discrete::On : Discrete::Off;
            }
            else
            {
                // Read failed, Error
                pinput->IsActive = Discrete::Error;
            }
            return pinput->IsActive;
        }
    }

    // No Pin configured with this function
    return Discrete::NotFitted;
}

bool DIO::OutputIsFitted( HamJet::Types::HJTypes::OutputFunction function )
{
    bool isFitted = false;
    // Local Outputs
    {
        AutoLock lock( _localOutputMutex );
        isFitted = _localOutputs.Contains( function );
    }

    if ( !isFitted )
    {
        // Not found yet. Look for the remote list if any.
        if ( AutoLock lock( _remoteOutputMutex );
             !_remoteOutputs.IsEmpty() )
        {
            isFitted = _remoteOutputs.Contains( function );
        }
    }

    return isFitted;
}

bool DIO::OutputIsPulsed( HamJet::Types::HJTypes::OutputFunction function )
{
    AutoLock lock( _localOutputMutex );
    const auto matchingOutputs = _localOutputs.EqualRange( function );
    return std::any_of( std::cbegin( matchingOutputs ), std::cend( matchingOutputs ),
                        []( const auto& item )
                        {
                            return item.Item2.IsPulsed();
                        } );
}

Discrete DIO::WriteOutputImmediately( OutputFunction function, bool active, bool forceIndefinite /* = false */ )
{
    AutoLock lock( _localOutputMutex );

    // Assume no pins configured to this function, expecting a counterexample
    Utilities::OverallResult result = {};
    for ( auto& [key, output] : _localOutputs.EqualRange( function ) )
    {
        const bool pinState = output.SetActive( active, forceIndefinite );
        const bool success = ( output.SkipWrite() || HAL::WritePin( output.Pin, pinState, true ) );
        result.AddResult( success );
        // Does not Tick the Output: An Output that is Written Immediately will get a slightly longer Pulse
        // due to the head-start on Flush. We cannot predict the Tick rate of these calls, and do not want to
        // double-tick, but we also don't want the memory overhead of multiple ExpiryTimers.
    }

    // Ignore function assigned to remote output
    _DEBUG_ASSERT_INFO_( !_remoteOutputs.Contains( function ), "WriteOutputImmediately is not supported for remote DIO pins!");

    return result.Value;
}

bool DIO::WriteOutputDeferred( OutputFunction function, bool active, bool forceIndefinite /* = false */ )
{
    // Assume no pins configured to this function, expecting a counterexample
    bool result = false;

    // Local Outputs
    {
        AutoLock lock( _localOutputMutex );
        for ( auto& [key, output] : _localOutputs.EqualRange( function ) )
        {
            (void)output.SetActive( active, forceIndefinite );
            result = true;
        }
    }

    // Remote Outputs
    if ( AutoLock lock( _remoteOutputMutex );
         !_remoteOutputs.IsEmpty() )
    {
        for ( auto& [key, output] : _remoteOutputs.EqualRange( function ) )
        {
            (void) output.SetActive( active, forceIndefinite );
            result = true;
        }
    }

    return result;
}

Discrete DIO::LastWrite( HWMap::OutputPin pin )
{
    // This is for Local Outputs diagnostics only.
    AutoLock lock( _localOutputMutex );

    const auto* pitem = std::find_if( std::cbegin( _localOutputs ), std::cend( _localOutputs ),
                                      [pin]( const LocalOutputMapItemType& item )
                                      {
                                          return item.Item2.Pin == pin;
                                      } );
    if ( pitem != std::cend( _localOutputs ) )
    {
        return pitem->Item2.FunctionIsActive();
    }
    // This pin is not in the map: It could be because it was never passed in by Configure, or
    // it skipped being inserted into the map by the Function being NotFitted.
    // The former should be avoided by correct usage (not calling this function with a HWMap::OutputPin that has not been passed to Configure),
    // so assuming the latter means the Diagnostic that uses this will correctly report "Not Fitted" when the Pin is assigned no Function.
    return Discrete::NotFitted;
}

Discrete DIO::LastRead( HWMap::InputPin pin )
{
    // This is for Local Inputs diagnostics only.
    AutoLock lock( _localInputMutex );

    const auto* pitem = std::find_if( std::cbegin( _localInputs ), std::cend( _localInputs ),
                                      [pin]( const LocalInputMapItemType& item )
                                      {
                                          return item.Item2.Pin == pin;
                                      } );
    if ( pitem != std::cend( _localInputs ) )
    {
        return pitem->Item2.IsActive;
    }
    // This pin is not in the map; must be because it was never passed in by Configure,
    // or the insert in Configure was skipped due to the InputFunction being NotFitted,
    // or the Function assigned to the pin was a duplicate.
    return Discrete::NotFitted;
}

bool DIO::WriteMultipleOutputsDeferred( Span<const OutputState*> outputs )
{
    // Assume no pins configured to this function, expecting a counterexample
    bool result = false;
    // Local Outputs
    {
        AutoLock lock( _localOutputMutex );
        for ( const auto& [function, active, forceIndefinite] : outputs )
        {
            for ( auto& [key, output] : _localOutputs.EqualRange( function ) )
            {
                (void)output.SetActive( active, forceIndefinite );
                result = true;
            }
        }
    }

    // Remote Outputs
    {
        AutoLock lock( _remoteOutputMutex );
        for ( const auto& [function, active, forceIndefinite] : outputs )
        {
            for ( auto& [key, output] : _remoteOutputs.EqualRange( function ) )
            {
                (void) output.SetActive( active, forceIndefinite );
                result = true;
            }
        }
    }

    return result;
}

std::optional<bool> DIO::OutputData::PinState() const
{
    switch ( _functionIsActive.Value() )
    {
    case Discrete::Off:
        return IsActive( false, _activeState );
    case Discrete::On:
        return IsActive( true, _activeState );
    case Discrete::Error:
    case Discrete::NotFitted:
    default:
        return {};
    }
}

bool DIO::OutputData::SetActive( bool active, bool forceIndefinite /* = false */ )
{
    // Store it for later: PinState (on Flush) and FunctionIsActive (Diagnostics)
    if ( HamJet::Types::IsInRange( _pulseTime ) && !forceIndefinite )
    {
        // Use TicksPerSecond as the scale rather than multiplying after the conversion, to minimise truncation error.
        const auto pulseTimeInTicks = HamJet::Data::Utilities::Convert::ToInteger<PulseTickCount>( _pulseTime, TicksPerSecond );
        _functionIsActive.SetPulse( active, pulseTimeInTicks );
    }
    else
    {
        _functionIsActive.SetIndefinitely( active );
    }

    // Return the Pin State for a possible Immediate Write
    return IsActive( active, _activeState );
}

void DIO::OutputData::Tick()
{
    _functionIsActive.Tick();
}

bool DIO::LocalOutput::SkipWrite() const
{
    return _requiresMux && !MuxManager::HaveMux();
}