/// Sends xJUConsole button inputs as Remote Button Inputs
///

#include "xJUCommon/xJUConsoleButtonMonitor.h"
#include "xJUCommon/xJUCommon.h"

using namespace HamJet::Types;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::RTE::Diagnostics;


namespace AVX3
{
    ButtonVector* xJUConsoleButtonMonitor::_pbuttons = nullptr;
    RateLimitedSender xJUConsoleButtonMonitor::_remoteButtonSender;
    bool xJUConsoleButtonMonitor::_stationKeepingInputIsFitted = false;
    bool xJUConsoleButtonMonitor::_virtualAnchorInputIsFitted = false;
    const HamJet::Models::SystemModels::AVX3::ControlSetContext* xJUConsoleButtonMonitor::_plocalContext = nullptr;


    void xJUConsoleButtonMonitor::Init( ButtonVector& buttons  )
    {
        _pbuttons = &buttons;
    }

    void xJUConsoleButtonMonitor::Tick()
    {
        if ( _pbuttons != nullptr )
        {
            for ( const auto& iterator : *_pbuttons )
            {
                iterator.Item().Tick();
            }
            // 'Send' will determine what to send for itself
            SendRemoteButtons();
        }
    }

    void xJUConsoleButtonMonitor::HandleParametersUpdated( bool stationKeepingInputIsFitted, bool virtualAnchorInputIsFitted )
    {
        _stationKeepingInputIsFitted = stationKeepingInputIsFitted;
        _virtualAnchorInputIsFitted = virtualAnchorInputIsFitted;
    }

    void xJUConsoleButtonMonitor::ConfigureForBoundNode( const ControlSetContext* plocalContext )
    {
        _plocalContext = plocalContext;
        _remoteButtonSender.UseFastRates( false );
    }

    void xJUConsoleButtonMonitor::ConfigureForUnboundNode( )
    {
        _plocalContext = nullptr;
        _remoteButtonSender.UseFastRates( true );
    }


    void xJUConsoleButtonMonitor::SendRemoteButtons()
    {
        RemoteButtonInput message;

        // Populate the Area and ControlStation with the Local Context (if there is one)
        if ( _plocalContext != nullptr )
        {
            message.Area = _plocalContext->AreaIndex();
            message.ControlStation = _plocalContext->ControlStationIndex();
        }
        else
        {
            message.Area = HJTypes::AreaIndex::None;
            message.ControlStation = HJTypes::ControlStationIndex::None;
        }

        // Set ALL message defaults to "NotFitted" / "NoFunction"
        for ( auto& button : message.BoundButton )
        {
            button = HJTypes::ButtonState::IsNotFitted;
        }
        for ( auto& function : message.BoundFunction )
        {
            function = AVX3Types::BoundButtonFunction::NoFunction;
        }
        for ( auto& button : message.FixedButton )
        {
            button = HJTypes::ButtonState::IsNotFitted;
        }

        bool buttonChanged = false;

        if ( _pbuttons != nullptr )
        {
            uint_fast8_t boundFieldCount = 0;
            // Cycle through the buttons in this unit and assign their states to the RemoteButtonInput message depending on their function
            for ( const auto& iterator : *_pbuttons )
            {
                Button& button = iterator.Item();
                // As getting the button state more than once affects the ButtonStateChanged, do this up front first to avoid mistakes
                HJTypes::ButtonState buttonState = button.GetButtonState();
                buttonChanged |= button.ButtonStateChanged();
                // Check at the start of every loop that there is still room in the message
                if ( boundFieldCount >= message.BoundFunctionCapacity )
                {
                    break;
                }

                bool isBoundButton = true;
                switch ( button.GetFunction() )
                {
                // Bound Buttons
                case Button::Function::VirtualAnchorToggle:
                    message.BoundFunction[boundFieldCount] = AVX3Types::BoundButtonFunction::VirtualAnchor;
                    if ( !_virtualAnchorInputIsFitted )
                    {
                        // Always report Not Fitted if button is disabled.
                        buttonState = HJTypes::ButtonState::IsNotFitted;
                    }
                    break;
                case Button::Function::StationKeepingToggle:
                    message.BoundFunction[boundFieldCount] = AVX3Types::BoundButtonFunction::StationKeeping;
                    if (!_stationKeepingInputIsFitted)
                    {
                        // Always report Not Fitted if button is disabled.
                        buttonState = HJTypes::ButtonState::IsNotFitted;
                    }
                    break;
                // No Fixed Buttons
                case Button::Function::NoFunction:
                    // Button isn't fitted
                    isBoundButton = false;
                    break;
                default:
                    // Check initialisation as no other button types should be passed in here
                    _DEBUG_ASSERT_( false );
                    break;
                }
                if ( isBoundButton )
                {
                    message.BoundButton[boundFieldCount++] = buttonState;
                }
            }
        }

        // Send the RemoteButtonInput message at the configured Rate-Limited Sender rate
        _remoteButtonSender.Send( &message, buttonChanged );
    }

}
