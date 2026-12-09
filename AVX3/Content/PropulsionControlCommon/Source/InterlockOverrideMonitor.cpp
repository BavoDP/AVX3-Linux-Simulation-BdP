/// InterlockOverrideMonitor - Monitors the Interlocks Override state
///

#include "InterlockOverrideMonitor.h"
#include "HamRTime/Diagnostics/Debug.h"

using namespace AVX3;
using namespace HamJet::Drivers;
using namespace HamJet::Types::HJTypes;


HWMap::InputPin InterlockOverrideMonitor::_interlockOverridePin( (HWMap::InputPin)HWMap::ChannelNone );

namespace AVX3
{
    void InterlockOverrideMonitor::Init( HamJet::Drivers::HWMap::InputPin interlockOverridePin )
    {
        _interlockOverridePin = interlockOverridePin;
    }

    bool InterlockOverrideMonitor::IsInterlockOverrideActive()
    {
        Discrete inputState = ReadInputState();

        // Will Leave override inactive if Off, Error, or NotFitted
        return ( inputState == Discrete::On );
    }

    HamJet::Types::HJTypes::Discrete InterlockOverrideMonitor::ReadInputState()
    {
        HamJet::Types::HJTypes::Discrete inputState = Discrete::NotFitted;

        if ( _interlockOverridePin != HWMap::ChannelNone )
        {
            bool active = false;
            if ( HAL::ReadPin( _interlockOverridePin, active, true ) )
            {
                inputState = active ? Discrete::On : Discrete::Off;
            }
            else
            {
                inputState = Discrete::Error;
            }
        }
        else
        {
            // Leave NotFitted
        }

        return inputState;
    }
}
