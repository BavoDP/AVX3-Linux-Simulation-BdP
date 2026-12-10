/// Manages a single status lamp owned by a node.
///

// Includes
#include "StatusLamp.h"
#include "OperatingConditionManager.h"
#include "HJTypes/Types.h"
#include "HJDataUtilities/Convert.h"

using namespace HamJet::Drivers::HWMap;
using namespace HamJet::RTE::Timing;
using namespace HamJet::Protocols;
using namespace HamJet::Types;
using HamJet::Types::AVX3Types::OperatingCondition;
using HamJet::Types::NMEA2000Types::ErrorCodesAcknowledgement;


namespace AVX3
{
    GPIOIndicator StatusLamp::_greenIndicator;
    GPIOIndicator StatusLamp::_redIndicator;
    // All Flashable Indicators are created with State = false. This will get written to the Pin at the first Tick.
    FlashableIndicator StatusLamp::_flashableGreenIndicator;
    FlashableIndicator StatusLamp::_flashableRedIndicator;
    ExpiryTimer StatusLamp::_lampTestTimer;


    // Class Implementation

    void StatusLamp::Init( OutputPin green, OutputPin red )
    {
        // Set up the Indicators
        _greenIndicator.SetPin( green );
        _redIndicator.SetPin( red );

        _flashableGreenIndicator.SetIndicator( _greenIndicator );
        _flashableRedIndicator.SetIndicator( _redIndicator );

        // Turn this one ON at Init...
        _flashableRedIndicator.Set( FlashableIndicator::On );
    }

    void StatusLamp::Tick()
    {
        if ( _lampTestTimer.IsExpired() )
        {
            // Lamp Test has finished - return to normal operation (will happen at next Tick)
            _lampTestTimer.Stop();
            UpdatePattern( OperatingConditionManager::OperatingCondition() );
        }
        else if ( _lampTestTimer.IsRunning() )
        {
            // In Lamp Test - both indicators ON
            _flashableGreenIndicator.Set( FlashableIndicator::On );
            _flashableRedIndicator.Set( FlashableIndicator::On );
        }
        else
        {
            // No change
        }
    }

    void StatusLamp::HandleOperatingConditionSTMStateChanged( const OperatingConditionSTM* psignallingSTM,
                                                              OperatingConditionSTM::State previous, OperatingConditionSTM::State current )
    {
        if ( _lampTestTimer.IsRunning() )
        {
            // In Lamp Test - ignore Operating Condition changes
            return;
        }
        if ( OperatingConditionSTM::State::FullyOperational == current )
        {
            UpdatePattern( OperatingCondition::FullyOperational );
        }
        else if ( OperatingConditionSTM::State::OperationalWithNonCriticalFaults == current )
        {
            UpdatePattern( OperatingCondition::OperationalWithNonCriticalFaults );
        }
        else if ( psignallingSTM->SubstateOfNonParticipating( current ) )
        {
            UpdatePattern( OperatingCondition::NonParticipating );
        }
        else
        {
            UpdatePattern( OperatingCondition::NonFunctional );
        }
    }

    bool StatusLamp::HandleLampTestCommand( const AVX3Protocol::LampTestParameterPairs& fields,
                                            NMEA2000Protocol::AcknowledgeGroupFunction& ack )
    {
        if ( !fields.Duration.IsRelevant() )
        {
            // Haven't got everything we need...
            ack.PGNErrorCode = ErrorCodesAcknowledgement::HJErrorIncompleteParameters;
        }
        else if ( !IsInRange( fields.Duration.GetValue() ) )
        {
            // Not a valid duration...
            ack.PGNErrorCode = ErrorCodesAcknowledgement::HJErrorInvalidParameter;
        }
        else
        {
            // All good! Do that thang...
            if ( fields.Duration.GetValue() == 0 )
            {
                // Anything less than a second is counted as '0' (stop test)
                // If it's not running do nothing so we don't interfere with the Indicators
                if ( _lampTestTimer.IsRunning() )
                {
                    _lampTestTimer.Start( 0 );
                }
            }
            else
            {
                _lampTestTimer.Start( HamJet::Data::Utilities::Convert::ToInteger<uint32_t>( fields.Duration.GetValue(), 1000 ) );
            }
            ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::NoErrorAckOK;
        }
        // This is a Command - we ALWAYS send an Ack
        return true;
    }

    void StatusLamp::UpdatePattern( OperatingCondition operatingCondition )
    {
        // PENDING: NCF: This is NOT completely following the Systems design!
        //               This should be connected to a specific comms port to display comms errors from a single port.
        //               Has only not been completed due to priorities and timing.
        switch ( operatingCondition )
        {
            case OperatingCondition::NonFunctional:
                _flashableGreenIndicator.Set( FlashableIndicator::Off );
                _flashableRedIndicator.Set( FlashableIndicator::On );
                break;
            case OperatingCondition::NonParticipating:
                _flashableGreenIndicator.Set( FlashableIndicator::OffOn );
                _flashableRedIndicator.Set( FlashableIndicator::OnOff );
                break;
            case OperatingCondition::OperationalWithNonCriticalFaults:
                _flashableGreenIndicator.Set( FlashableIndicator::OffOn );
                _flashableRedIndicator.Set( FlashableIndicator::Off );
                break;
            case OperatingCondition::FullyOperational:
                _flashableGreenIndicator.Set( FlashableIndicator::On );
                _flashableRedIndicator.Set( FlashableIndicator::Off );
                break;
            // No default - we want the compiler to warn us if we miss any cases.
            // BUT if we did need something - we should do something different to anything else....
            // _flashableGreenIndicator.Set( FlashableIndicator::OffOn );
            // _flashableRedIndicator.Set( FlashableIndicator::OffOn );
        }
    }

}
// namespace AVX3
