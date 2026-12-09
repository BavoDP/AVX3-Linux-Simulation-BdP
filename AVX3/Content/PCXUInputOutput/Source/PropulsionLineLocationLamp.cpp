/// Manages the Propulsion Line Location Lamp.
///

// Includes
#include "PropulsionLineLocationLamp.h"

#include "Context.h"

using namespace HamJet::Types::HJTypes;
using namespace HamJet::Drivers::HWMap;


namespace AVX3
{
    GPIOIndicator PropulsionLineLocationLamp::_redOuter;
    GPIOIndicator PropulsionLineLocationLamp::_greenOuter;
    GPIOIndicator PropulsionLineLocationLamp::_redInner;
    GPIOIndicator PropulsionLineLocationLamp::_greenInner;
    // All Flashable Indicators are created with State = false. This will get written to the Pin at the first Tick.
    FlashableIndicator PropulsionLineLocationLamp::_redOuterIndicator;
    FlashableIndicator PropulsionLineLocationLamp::_greenOuterIndicator;
    FlashableIndicator PropulsionLineLocationLamp::_redInnerIndicator;
    FlashableIndicator PropulsionLineLocationLamp::_greenInnerIndicator;


    // Class Implementation

    void PropulsionLineLocationLamp::Init( OutputPin redOuter, OutputPin greenOuter,
                                           OutputPin redInner, OutputPin greenInner )
    {
        // Set up the Indicators
        _redOuter.SetPin( redOuter );
        _greenOuter.SetPin( greenOuter );
        _redInner.SetPin( redInner );
        _greenInner.SetPin( greenInner );

        _redOuterIndicator.SetIndicator( _redOuter );
        _greenOuterIndicator.SetIndicator( _greenOuter );
        _redInnerIndicator.SetIndicator( _redInner );
        _greenInnerIndicator.SetIndicator( _greenInner );

        // Not a console lamp. Do NOT add them to the Lamp Test.
    }

    void PropulsionLineLocationLamp::HandleNewNodeRecordLoaded()
    {
        switch ( Context::PropulsionLineLocation() )
        {
            case PropulsionLineLocation::PortOuter:
                _redOuterIndicator.Set( FlashableIndicator::On );
                _greenOuterIndicator.Set( FlashableIndicator::Off );
                _redInnerIndicator.Set( FlashableIndicator::Off );
                _greenInnerIndicator.Set( FlashableIndicator::Off );
                break;
            case PropulsionLineLocation::StarboardOuter:
                _redOuterIndicator.Set( FlashableIndicator::Off );
                _greenOuterIndicator.Set( FlashableIndicator::On );
                _redInnerIndicator.Set( FlashableIndicator::Off );
                _greenInnerIndicator.Set( FlashableIndicator::Off );
                break;
            case PropulsionLineLocation::PortInner:
                _redOuterIndicator.Set( FlashableIndicator::Off );
                _greenOuterIndicator.Set( FlashableIndicator::Off );
                _redInnerIndicator.Set( FlashableIndicator::On );
                _greenInnerIndicator.Set( FlashableIndicator::Off );
                break;
            case PropulsionLineLocation::StarboardInner:
                _redOuterIndicator.Set( FlashableIndicator::Off );
                _greenOuterIndicator.Set( FlashableIndicator::Off );
                _redInnerIndicator.Set( FlashableIndicator::Off );
                _greenInnerIndicator.Set( FlashableIndicator::On );
                break;
            case PropulsionLineLocation::CentrePort:
                _redOuterIndicator.Set( FlashableIndicator::OnOff );
                _greenOuterIndicator.Set( FlashableIndicator::Off );
                _redInnerIndicator.Set( FlashableIndicator::OnOff );
                _greenInnerIndicator.Set( FlashableIndicator::Off );
                break;
            case PropulsionLineLocation::CentreStarboard:
                _redOuterIndicator.Set( FlashableIndicator::Off );
                _greenOuterIndicator.Set( FlashableIndicator::OnOff );
                _redInnerIndicator.Set( FlashableIndicator::Off );
                _greenInnerIndicator.Set( FlashableIndicator::OnOff );
                break;
            case PropulsionLineLocation::Centre:
                _redOuterIndicator.Set( FlashableIndicator::OnOff );
                _greenOuterIndicator.Set( FlashableIndicator::OffOn );
                _redInnerIndicator.Set( FlashableIndicator::OnOff );
                _greenInnerIndicator.Set( FlashableIndicator::OffOn );
                break;
            case PropulsionLineLocation::Unknown:
            default:
                // Turn all Indicators off
                _redOuterIndicator.Set( FlashableIndicator::Off );
                _greenOuterIndicator.Set( FlashableIndicator::Off );
                _redInnerIndicator.Set( FlashableIndicator::Off );
                _greenInnerIndicator.Set( FlashableIndicator::Off );
                break;
        }
    }

}
// namespace AVX3
