/// Manages the External Interface lamp for the VDRIUExternalInterface Node.
///

// Includes
#include "ExternalInterfaceLamp.h"

#include "FaultMonitor.h"
#include "AVX3Types/Types.h"

#include "Generated/HWMap.h"

using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Drivers;


namespace AVX3
{
    GPIOIndicator ExternalInterfaceLamp::_greenIndicator;
    GPIOIndicator ExternalInterfaceLamp::_redIndicator;
    // All Flashable Indicators are created with State = false. This will get written to the Pin at the first Tick.
    FlashableIndicator ExternalInterfaceLamp::_flashableGreenIndicator;
    FlashableIndicator ExternalInterfaceLamp::_flashableRedIndicator;


    // Class Implementation

    void ExternalInterfaceLamp::Init( HWMap::OutputPin green, HWMap::OutputPin red )
    {
        // Set up the Indicators
        _greenIndicator.SetPin( green );
        _redIndicator.SetPin( red );
        _flashableGreenIndicator.SetIndicator( _greenIndicator );
        _flashableRedIndicator.SetIndicator( _redIndicator );

        // Turn this one ON at Init...
        _flashableRedIndicator.Set( FlashableIndicator::On );
    }

    void ExternalInterfaceLamp::Update()
    {
        auto* pSER1Driver = HAL::USARTPort(HWMap::USARTPort::SER_1);
        auto* pSER2Driver = HAL::USARTPort(HWMap::USARTPort::SER_2);

        const auto faults = FaultMonitor::Faults().Cast<VDRIUExternalInterfaceFaultFlagID>();

        if ( faults.Contains( VDRIUExternalInterfaceFaultFlagID::PowerOutputSerial ) ||
             ( pSER1Driver == nullptr || pSER2Driver == nullptr ) )
        {
            // Power fault on the serial interface, or the Serial drivers are missing
            _flashableRedIndicator.Set( FlashableIndicator::On );
            _flashableGreenIndicator.Set( FlashableIndicator::Off );
        }
        else if ( pSER1Driver->HasFault() || pSER2Driver->HasFault() )
        {
            // Comms error
            _flashableRedIndicator.Set( FlashableIndicator::Off );
            _flashableGreenIndicator.Set( FlashableIndicator::OnOff );
        }
        else
        {
            // All good
            _flashableRedIndicator.Set( FlashableIndicator::Off );
            _flashableGreenIndicator.Set( FlashableIndicator::On );
        }
    }

}