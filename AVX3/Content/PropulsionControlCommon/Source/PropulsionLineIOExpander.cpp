/// A static class that reads and writes extended inputs and outputs via messaging.
///

// Includes
#include "PropulsionLineIOExpander.h"

#include "OperatingConditionManager.h"
#include "LeadershipManager.h"
#include "SystemModelManager.h"
#include "RateLimitedSender.h"

#include "HJDataUtilities/Utilities.h"

using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::RTE;
using namespace HamJet::Models;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Data::Utilities;
using HamJet::RTE::Utilities::ChangeDetectorWithTolerance;


namespace AVX3
{
    // Local data
    bool PropulsionLineIOExpander::_enabled = false;
    bool PropulsionLineIOExpander::_hasPendingChange( false );
    PropulsionLineExtendedOutput PropulsionLineIOExpander::_extendedIO;
    ChangeDetectorWithTolerance<PercentageShortishish> PropulsionLineIOExpander::_lastSentAOUTs[PropulsionLineIOExpander::AOUTCount] =
    {
        { PercentageShortishish::NotFitted, _AnalogOutChangedTolerance, IsInRange },
        { PercentageShortishish::NotFitted, _AnalogOutChangedTolerance, IsInRange }
    };


    // Class Implementation

    void PropulsionLineIOExpander::Enable( bool enable )
    {
        _enabled = enable;
    }

    void PropulsionLineIOExpander::SetAsInput( uint_fast8_t pin )
    {
        if ( pin < PropulsionLineExtendedOutput::DigitalOutputsCapacity )
        {
            _extendedIO.DigitalOutputs[pin] = Discrete::NotFitted;
        }
        else
        {
            _DEBUG_ASSERT_INFO_( false, "Pin index out of range!");
        }
    }

    bool PropulsionLineIOExpander::WriteMultiple( const Collections::Pair<uint_fast8_t, bool>* ppinStatePairs, uint_fast8_t count )
    {
        for ( uint_fast8_t i = 0; i < count; i++ )
        {
            const uint_fast8_t pin = ppinStatePairs[i].Item1;
            if ( pin < PropulsionLineExtendedOutput::DigitalOutputsCapacity )
            {
                const Discrete newOutput = ppinStatePairs[i].Item2 ? Discrete::On : Discrete::Off;
                if ( auto& output = _extendedIO.DigitalOutputs[pin];
                     output != newOutput )
                {
                    output = newOutput;
                    _hasPendingChange = true;
                }
            }
            else if ( pin < ( PropulsionLineExtendedOutput::DigitalOutputsCapacity +
                              PropulsionLineExtendedOutput::RelayOutputsCapacity ) )
            {
                const bool newOutput = ppinStatePairs[i].Item2;
                if ( auto& output = _extendedIO.RelayOutputs[pin - PropulsionLineExtendedOutput::DigitalOutputsCapacity];
                     output != newOutput )
                {
                     output = newOutput;
                     _hasPendingChange = true;
                }
            }
            else
            {
                _DEBUG_ASSERT_INFO_( false, "Pin index out of range!" );
            }
        }

        return true;
    }

    bool PropulsionLineIOExpander::Read( uint_fast8_t pin, bool& reading )
    {
        SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
        if ( const auto* pthisPropulsionLine = systemModel.FindPropulsionLine( 0 );
             pthisPropulsionLine != nullptr )
        {
            if ( const auto* pIOExpander = pthisPropulsionLine->IOExpander();
                 pIOExpander != nullptr )
            {
                if ( const auto& source = pIOExpander->DigitalInputIsActive( pin ).Latched();
                     source.has_value() )
                {
                    if ( const auto input = source.value();
                         IsValid( input ) && ( input != Discrete::NotFitted ) )
                    {
                        // Read OK
                        reading = ( source.value() == Discrete::On );
                        return true;
                    }
                    // else, Error/NotFitted = read failed and leave reading untouched
                }
            }
        }
        // PENDING: FiFi: Relay Output Monitoring??? Or do we do that in the PCXU itself??? (WLF:- My vote is for the PCXU)
        return false;
    }


    /// This interface uses a generic 'PercentageUnipolar' - the actual physical implementation may have a lower resolution.
    bool PropulsionLineIOExpander::Set( uint_fast8_t pin, PercentageUnipolar value )
    {
        _DEBUG_ASSERT_INFO_( pin < PropulsionLineExtendedOutput::AnalogOutputsCapacity, "Pin index out of range!" );
        if ( pin < PropulsionLineExtendedOutput::AnalogOutputsCapacity )
        {
            const auto valueToSend = Convert::TypeToWithSpecialValues<PercentageShortishish>( value );
            _lastSentAOUTs[pin].DetectChange( _hasPendingChange, valueToSend );
            // We will ALWAYS send the latest value - even if it hasn't triggered a change.
            _extendedIO.AnalogOutputs[pin] = valueToSend;
            return true;
        }
        return false;
    }

    /// This interface uses a generic 'Signal' - the actual physical implementation may have a lower resolution.
    bool PropulsionLineIOExpander::Read( uint_fast8_t pin, Signal& reading )
    {
        SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
        if ( const auto* pthisPropulsionLine = systemModel.FindPropulsionLine( 0 );
            pthisPropulsionLine != nullptr )
        {
            if ( const auto* pIOExpander = pthisPropulsionLine->IOExpander();
                pIOExpander != nullptr )
            {
                if ( const auto source = pIOExpander->AnalogInput( pin ).LatchedEvenIfInvalid();
                     source.has_value() )
                {
                    // Read OK - although it may be an out-of-range value! But it's whatever we legitimately got over the wire...
                    reading = source.value();
                    return true;
                }
            }
        }
        return false;
    }


    void PropulsionLineIOExpander::SendPropulsionLineExtendedOutput()
    {
        if ( !_enabled ||
             !OperatingConditionManager::IsOperational() ||
             !LeadershipManager::IsLeading( Group::PropulsionLine ) )
        {
            return;
        }

        static RateLimitedSender sender;
        // Slow rate or on change
        if ( sender.Send( &_extendedIO, _hasPendingChange ) )
        {
            _hasPendingChange = false;
            // Make sure we're updated to what we last sent - they can get out-of-sync as the Change Detector only
            // updates its internal value on a *change*, whereas we ALWAYS send the latest value
            for ( uint_fast8_t i = 0; i < AOUTCount; i++ )
            {
                _lastSentAOUTs[i].ForceUpdate( _extendedIO.AnalogOutputs[i] );
            }
        }
    }
}
