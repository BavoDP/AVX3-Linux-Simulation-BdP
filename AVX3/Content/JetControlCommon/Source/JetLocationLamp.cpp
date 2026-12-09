/// Manages the Jet Location lamps.
///

// Includes
#include "JetLocationLamp.h"

#include "Node.h"
#include "Context.h"

#include "HJHAL/HAL.h"

using namespace HamJet::Types::HJTypes;
using namespace HamJet::Drivers::HWMap;


namespace AVX3
{
    GPIOIndicator JetLocationLamp::_blueOuterIndicator;
    GPIOIndicator JetLocationLamp::_whiteOuterIndicator;
    GPIOIndicator JetLocationLamp::_blueInnerIndicator;
    GPIOIndicator JetLocationLamp::_whiteInnerIndicator;

    // Class Implementation
    void JetLocationLamp::Init( OutputPin blueOuter, OutputPin whiteOuter,
                                OutputPin blueInner, OutputPin whiteInner )
    {
        // Set up the Indicators
        _blueOuterIndicator.SetPin( blueOuter );
        _whiteOuterIndicator.SetPin( whiteOuter );
        _blueInnerIndicator.SetPin( blueInner );
        _whiteInnerIndicator.SetPin( whiteInner );

        // Not a console lamp. Do NOT add them to the Lamp Test.
    }

    void JetLocationLamp::Tick()
    {
            PropulsionLineLocation location = PropulsionLineLocation::Unknown;
            if ( Node::NodeRecordExists() )
            {
                location = Context::PropulsionLineLocation();
            }
            else
            {
                // Leave location as unknown
            }
            UpdateLampBasedOnLocation( location );

            // Don't bother Tick()'ing the Indicators - JetLocationLamp does not flash!
        }

    void JetLocationLamp::UpdateLampBasedOnLocation( PropulsionLineLocation location )
    {
        switch ( location )
        {
        case PropulsionLineLocation::PortOuter:
            _blueOuterIndicator.SetState( true );
            _whiteOuterIndicator.SetState( false );
            _blueInnerIndicator.SetState( false );
            _whiteInnerIndicator.SetState( false );
            break;
        case PropulsionLineLocation::StarboardOuter:
            _blueOuterIndicator.SetState( false );
            _whiteOuterIndicator.SetState( true );
            _blueInnerIndicator.SetState( false );
            _whiteInnerIndicator.SetState( false );
            break;
        case PropulsionLineLocation::PortInner:
            _blueOuterIndicator.SetState( false );
            _whiteOuterIndicator.SetState( false );
            _blueInnerIndicator.SetState( true );
            _whiteInnerIndicator.SetState( false );
            break;
        case PropulsionLineLocation::StarboardInner:
            _blueOuterIndicator.SetState( false );
            _whiteOuterIndicator.SetState( false );
            _blueInnerIndicator.SetState( false );
            _whiteInnerIndicator.SetState( true );
            break;
        case PropulsionLineLocation::CentrePort:
            _blueOuterIndicator.SetState( true );
            _whiteOuterIndicator.SetState( false );
            _blueInnerIndicator.SetState( true );
            _whiteInnerIndicator.SetState( false );
            break;
        case PropulsionLineLocation::CentreStarboard:
            _blueOuterIndicator.SetState( false );
            _whiteOuterIndicator.SetState( true );
            _blueInnerIndicator.SetState( false );
            _whiteInnerIndicator.SetState( true );
            break;
        case PropulsionLineLocation::Centre:
            _blueOuterIndicator.SetState( false );
            _whiteOuterIndicator.SetState( true );
            _blueInnerIndicator.SetState( true );
            _whiteInnerIndicator.SetState( false );
            break;
        case PropulsionLineLocation::Unknown:
        default:
            // Turn all Indicators off
            _blueOuterIndicator.SetState( false );
            _whiteOuterIndicator.SetState( false );
            _blueInnerIndicator.SetState( false );
            _whiteInnerIndicator.SetState( false );
            break;
        }
    }

}
// namespace AVX3
