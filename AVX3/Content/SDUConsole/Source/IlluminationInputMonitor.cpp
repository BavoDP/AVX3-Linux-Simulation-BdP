/// A static class to control the generation of Illumination Inc/Dec Inputs.
///
/// @file   IlluminationInputMonitor.cpp
/// @date   06/01/2017
///

// Includes
#include "IlluminationInputMonitor.h"

#include "OperatingConditionManager.h"
#include "AVX3Protocol/Protocol.h"
#include "HJNetworkComms/NetworkService.h"

using namespace AVX3;
using HamJet::Comms::Network::NetworkService;

// Defines

// Types

// External data

// Local data
RateLimitedSender IlluminationInputMonitor::_illuminationInputSender;

void IlluminationInputMonitor::HandleUpButtonEvent( HamJet::Types::HJTypes::ButtonEvent buttonEvent )
{
    // Should only get Up button events when Operational
    _DEBUG_ASSERT_( OperatingConditionManager::IsOperational() );

    switch ( buttonEvent )
    {
        case HamJet::Types::HJTypes::ButtonEvent::ShortPress:
        case HamJet::Types::HJTypes::ButtonEvent::LongPress:
            // Accept either a short or long press as a press
            SendIlluminationInput( HamJet::Types::HJTypes::IncDec::Increment, true );
            break;
        case HamJet::Types::HJTypes::ButtonEvent::None:
        case HamJet::Types::HJTypes::ButtonEvent::Pressed:
        case HamJet::Types::HJTypes::ButtonEvent::Held:
        case HamJet::Types::HJTypes::ButtonEvent::Stuck:
        case HamJet::Types::HJTypes::ButtonEvent::Unstuck:
        case HamJet::Types::HJTypes::ButtonEvent::Invalid:
        default:
            // Do nothing
            break;
    }
}

void IlluminationInputMonitor::HandleDownButtonEvent( HamJet::Types::HJTypes::ButtonEvent buttonEvent )
{
    // Should only get Down button events when Operational
    _DEBUG_ASSERT_( OperatingConditionManager::IsOperational() );

    switch ( buttonEvent )
    {
        case HamJet::Types::HJTypes::ButtonEvent::ShortPress:
        case HamJet::Types::HJTypes::ButtonEvent::LongPress:
            // Accept either a short or long press as a press
            SendIlluminationInput( HamJet::Types::HJTypes::IncDec::Decrement, true );
            break;
        case HamJet::Types::HJTypes::ButtonEvent::None:
        case HamJet::Types::HJTypes::ButtonEvent::Pressed:
        case HamJet::Types::HJTypes::ButtonEvent::Held:
        case HamJet::Types::HJTypes::ButtonEvent::Stuck:
        case HamJet::Types::HJTypes::ButtonEvent::Unstuck:
        case HamJet::Types::HJTypes::ButtonEvent::Invalid:
        default:
            // Do nothing
            break;
    }
}

void IlluminationInputMonitor::Tick()
{
    // Keep things ticking along
    SendIlluminationInput( HamJet::Types::HJTypes::IncDec::None, false );
}

void IlluminationInputMonitor::SendIlluminationInput( HamJet::Types::HJTypes::IncDec demand, bool immediate )
{
    // Only send if Operational
    if ( OperatingConditionManager::IsOperational() )
    {
        HamJet::Protocols::AVX3Protocol::IlluminationInput message;
        message.IlluminationIncDec = demand;
        _illuminationInputSender.SendAsRequired( &message, immediate, false );
    }
}
