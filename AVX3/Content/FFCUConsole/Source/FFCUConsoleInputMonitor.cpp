/// Sends ALL FFCUConsole inputs - both Throttle-Dial (as rate-of-change) and Buttons - in a 'Secondary Control Input' message.
///

#include "FFCUConsole.h"
#include "FFCUConsoleInputMonitor.h"

using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Models::SystemModels::AVX3;


namespace AVX3
{
    void FFCUConsoleInputMonitor::Init( ButtonVector& buttons, AngularOrthogonalADCAxis& throttleDial )
    {
        _pbuttons = &buttons;
        _pthrottleDial = &throttleDial;

        _DEBUG_ASSERT_INFO_( nullptr == _pdialRateOfChange, "Multiple calls to FFCUConsoleInputMonitor::Init() - Rate-Of-Change will be incorrect!" );
        static RateOfChangeAxis dialRateOfChange( throttleDial );
        _pdialRateOfChange = &dialRateOfChange;
    }

    void FFCUConsoleInputMonitor::HandleFFSStatusUpdated( FFSController& ffsController, const SourceEvents& eventFlags )
    {
        // Send message in fast rate when JETfighter is Active.
        // This will provide finer throttle adjustments because normally a small rate of change is sent on slow rate.
        _forceFastRate = ( FFCUConsole::ThisStationIsInControl() &&
                           ( ffsController.State().Value( JETfighterState::Unknown ) == JETfighterState::Active ) );
    }

    void FFCUConsoleInputMonitor::Tick()
    {
        SecondaryControlInput message;
        bool changed = _forceFastRate;

        if ( _pbuttons != nullptr )
        {
            for ( const auto& iterator : *_pbuttons )
            {
                auto& button = iterator.Item();
                button.Tick();
                changed = Update( message, button ) || changed;
            }
        }

        if ( _pthrottleDial != nullptr )
        {
            // This pointer CAN'T be nullptr here...
            _pdialRateOfChange->Read();
            _pdialRateOfChange->Update();
            // Each Axis will set the Value to 'Error' if there is a Fault
            message.Position[0] = _pdialRateOfChange->Value;
            changed = changed || _pdialRateOfChange->Changed;
        }

        if ( _sender.Send( &message, changed ) )
        {
            if ( _pthrottleDial != nullptr )
            {
                _pdialRateOfChange->AcknowledgeChanged();
            }
        }
    }

    bool FFCUConsoleInputMonitor::AxisIsOK()
    {
        return ( ( _pdialRateOfChange != nullptr ) &&
                 !_pdialRateOfChange->Fault &&
                 !_pdialRateOfChange->OOR &&
                 !_pdialRateOfChange->OverLimit );
    }

    bool FFCUConsoleInputMonitor::Update( SecondaryControlInput& message, Button& button )
    {
        bool changed = false;
        switch ( button.GetFunction() )
        {
            case Button::Function::JETfighterActivate:
                message.Button[0] = button.GetButtonState();
                // NOTE: This checks if the last call to `GetButtonState()` *caused* a change - NOT
                // if the state has changed *since* the last call to `GetButtonState()`...
                changed = button.ButtonStateChanged();
                if ( changed )
                {
                    JETfighterActivateButtonStateChanged( message.Button[0] );
                }
                break;
            case Button::Function::JETfighterIdleThrottle:
                message.Button[1] = button.GetButtonState();
                // NOTE: This checks if the last call to `GetButtonState()` *caused* a change - NOT
                // if the state has changed *since* the last call to `GetButtonState()`...
                changed = button.ButtonStateChanged();
                if ( changed )
                {
                    JETfighterIdleThrottleButtonStateChanged( message.Button[1] );
                }
                break;
            default:
                break;
        }
        return changed;
    }

}
// namespace AVX3
