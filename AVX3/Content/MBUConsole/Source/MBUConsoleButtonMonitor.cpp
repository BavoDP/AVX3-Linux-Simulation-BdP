/// Sends MBUConsole button inputs as Remote Button Inputs
///

#include "AVX3Population/MBUmainPopulation.h"
#include "MBUConsoleButtonMonitor.h"
#include "MBUConsole.h"
#include "MBUConsoleParameters.h"
#include "HJDataUtilities/Enum.h"

using namespace HamJet::Characteristics::Population;
using namespace HamJet::Types;
using namespace HamJet::Protocols;
using namespace HamJet::Data::Utilities;


namespace AVX3
{
    ButtonVector* MBUConsoleButtonMonitor::_pbuttons = nullptr;
    RateLimitedSender MBUConsoleButtonMonitor::_remoteButtonSender;

    void MBUConsoleButtonMonitor::Init( ButtonVector& buttons )
    {
        _pbuttons = &buttons;
    }

    void MBUConsoleButtonMonitor::Tick()
    {
        if ( _pbuttons != nullptr )
        {
            for ( const auto& iterator : *_pbuttons )
            {
                iterator.Item().Tick();
            }
            // SendState will determine what to send for itself
            SendRemoteButtons();
        }


    }

    void MBUConsoleButtonMonitor::SendRemoteButtons()
    {
        uint8_t boundFieldCount = 0;
        AVX3Protocol::RemoteButtonInput toSend;

        // Populate the Area and ControlStation with the Local Context
        if ( MBUConsole::NodeRecordExists() )
        {
            toSend.Area = MBUConsole::Context().Local.AreaIndex;
            toSend.ControlStation = MBUConsole::Context().Local.ControlStationIndex;
        }
        else
        {
            toSend.Area = HJTypes::AreaIndex::None;
            toSend.ControlStation = HJTypes::ControlStationIndex::None;
        }

        // Set ALL message defaults to "NotFitted" / "NoFunction"
        for ( auto& button : toSend.BoundButton )
        {
            button = HJTypes::ButtonState::IsNotFitted;
        }
        for ( auto& function : toSend.BoundFunction )
        {
            function = AVX3Types::BoundButtonFunction::NoFunction;
        }
        for ( auto& button : toSend.FixedButton )
        {
            button = HJTypes::ButtonState::IsNotFitted;
        }

        bool remoteButtonInputChanged = false;

        if ( _pbuttons != nullptr )
        {
            // Cycle through the buttons in this unit and assign their states to the RemoteButtonInput message depending on their function
            for ( const auto& iterator : *_pbuttons )
            {
                Button& button = iterator.Item();
                // As getting the button state more than once affects the ButtonStateChanged, do this up front first to avoid mistakes
                HJTypes::ButtonState buttonState = button.GetButtonState();
                remoteButtonInputChanged |= button.ButtonStateChanged();

                bool isBoundButton = true;
                // Check at the start of every loop that there is still room in the message
                if ( boundFieldCount >= toSend.BoundButtonCapacity )
                {
                    break;
                }

                switch ( button.GetFunction() )
                {
                    // Bound Buttons
                case Button::Function::VirtualAnchorToggle:
                    toSend.BoundFunction[boundFieldCount] = AVX3Types::BoundButtonFunction::VirtualAnchor;

                    if ( !MBUConsoleParameters::VirtualAnchorInputIsFitted() || !MBUmainPopulation::BTNVAFitted )
                    {
                        // Always report Not Fitted if button is disabled.
                        buttonState = HJTypes::ButtonState::IsNotFitted;
                    }
                    break;
                case Button::Function::StationKeepingToggle:
                    toSend.BoundFunction[boundFieldCount] = AVX3Types::BoundButtonFunction::StationKeeping;

                    if ( !MBUConsoleParameters::StationKeepingInputIsFitted() || !MBUmainPopulation::BTNSKFitted )
                    {
                        // Always report Not Fitted if button is disabled.
                        buttonState = HJTypes::ButtonState::IsNotFitted;
                    }
                    break;

                    // Fixed Buttons
                case Button::Function::MouseboatHoldToggle:
                    toSend.FixedButton[Enum::Value( AVX3Types::MBUConsoleButtonIndex::Hold )] = buttonState;
                    isBoundButton = false;
                    break;
                case Button::Function::MouseboatGainDecrement:
                    toSend.FixedButton[Enum::Value( AVX3Types::MBUConsoleButtonIndex::GainDecrement )] = buttonState;
                    isBoundButton = false;
                    break;
                case Button::Function::MouseboatGainIncrement:
                    toSend.FixedButton[Enum::Value( AVX3Types::MBUConsoleButtonIndex::GainIncrement )] = buttonState;
                    isBoundButton = false;
                    break;
                case Button::Function::NoFunction:
                    // Button isn't fitted
                    isBoundButton = false;
                    break;
                default:
                    // Check initialisation as no other button types should be passed in here
                    _DEBUG_ASSERT_( false );
                    break;
                }
                if ( isBoundButton == true )
                {
                    toSend.BoundButton[boundFieldCount++] = buttonState;
                }
            }
        }

        // Send the RemoteButtonInput message
        _remoteButtonSender.Send( &toSend, remoteButtonInputChanged );
    }

}
