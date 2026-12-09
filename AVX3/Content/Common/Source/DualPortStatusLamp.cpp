/// Manages dual port status lamps.
///

// Includes
#include "DualPortStatusLamp.h"

using namespace HamJet::Drivers::HWMap;


namespace AVX3
{
    GPIOIndicator DualPortStatusLamp::_greenPort1Indicator;
    GPIOIndicator DualPortStatusLamp::_redPort1Indicator;
    GPIOIndicator DualPortStatusLamp::_greenPort2Indicator;
    GPIOIndicator DualPortStatusLamp::_redPort2Indicator;

    // All Flashable Indicators are created with State = false. This will get written to the Pin at the first Tick.
    FlashableIndicator DualPortStatusLamp::_flashableGreenPort1Indicator;
    FlashableIndicator DualPortStatusLamp::_flashableRedPort1Indicator;
    FlashableIndicator DualPortStatusLamp::_flashableGreenPort2Indicator;
    FlashableIndicator DualPortStatusLamp::_flashableRedPort2Indicator;


    // Class Implementation

    void DualPortStatusLamp::Init( OutputPin greenPort1, OutputPin redPort1,
                                   OutputPin greenPort2, OutputPin redPort2 )
    {
        // Set up the Indicators
        _greenPort1Indicator.SetPin( greenPort1 );
        _redPort1Indicator.SetPin( redPort1 );
        _greenPort2Indicator.SetPin( greenPort2 );
        _redPort2Indicator.SetPin( redPort2 );

        _flashableGreenPort1Indicator.SetIndicator( _greenPort1Indicator );
        _flashableRedPort1Indicator.SetIndicator( _redPort1Indicator );
        _flashableGreenPort2Indicator.SetIndicator( _greenPort2Indicator );
        _flashableRedPort2Indicator.SetIndicator( _redPort2Indicator );

        // Turn these ones ON at Init...
        _flashableRedPort1Indicator.Set( FlashableIndicator::On );
        _flashableRedPort2Indicator.Set( FlashableIndicator::On );
    }

    void DualPortStatusLamp::HandleOperatingConditionSTMStateChanged( const OperatingConditionSTM* psignallingSTM,
                                                                      OperatingConditionSTM::State previous, OperatingConditionSTM::State current )
    {
        // PENDING: NCF: This is NOT completely following the Systems design!
        //               This should be connected to a specific comms port to display comms errors from a single port.
        //               Has only not been completed due to priorities and timing.

        if ( psignallingSTM->SubstateOfNonFunctional( current ) )
        {
            _flashableGreenPort1Indicator.Set( FlashableIndicator::Off );
            _flashableGreenPort2Indicator.Set( FlashableIndicator::Off );
            _flashableRedPort1Indicator.Set( FlashableIndicator::On );
            _flashableRedPort2Indicator.Set( FlashableIndicator::On );
        }
        else if ( psignallingSTM->SubstateOfNonParticipating( current ) )
        {
            _flashableGreenPort1Indicator.Set( FlashableIndicator::OffOn );
            _flashableGreenPort2Indicator.Set( FlashableIndicator::OffOn );
            _flashableRedPort1Indicator.Set( FlashableIndicator::OnOff );
            _flashableRedPort2Indicator.Set( FlashableIndicator::OnOff );
        }
        else if ( current == OperatingConditionSTM::State::FullyOperational )
        {
            _flashableGreenPort1Indicator.Set( FlashableIndicator::On );
            _flashableGreenPort2Indicator.Set( FlashableIndicator::On );
            _flashableRedPort1Indicator.Set( FlashableIndicator::Off );
            _flashableRedPort2Indicator.Set( FlashableIndicator::Off );
        }
        else if ( current == OperatingConditionSTM::State::OperationalWithNonCriticalFaults )
        {
            _flashableGreenPort1Indicator.Set( FlashableIndicator::OffOn );
            _flashableGreenPort2Indicator.Set( FlashableIndicator::OffOn );
            _flashableRedPort1Indicator.Set( FlashableIndicator::Off );
            _flashableRedPort2Indicator.Set( FlashableIndicator::Off );
        }
        else if ( ( current == OperatingConditionSTM::State::Init ) ||
                  ( current == OperatingConditionSTM::State::Reset ) )
        {
            // No action needed
        }
        else
        {
            // PENDING: NCF: Not defined what to do here, doing something different to anything else.
            _flashableGreenPort1Indicator.Set( FlashableIndicator::OffOn );
            _flashableGreenPort2Indicator.Set( FlashableIndicator::OffOn );
            _flashableRedPort1Indicator.Set( FlashableIndicator::OffOn );
            _flashableRedPort2Indicator.Set( FlashableIndicator::OffOn );
        }
    }

}
// namespace AVX3
