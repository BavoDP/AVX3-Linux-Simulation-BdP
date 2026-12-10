/// Manages the GPS lamp for the ACUControl Node.
///

// Includes
#include "GPSLamp.h"
#include "FaultMonitor.h"
#include "AVX3Types/Types.h"
#include "HamRTime/Collections/Flags.h"

using namespace HamJet::Types;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Drivers::HWMap;


namespace AVX3
{
    GPIOIndicator GPSLamp::_greenIndicator;
    GPIOIndicator GPSLamp::_redIndicator;
    // All Flashable Indicators are created with State = false. This will get written to the Pin at the first Tick.
    FlashableIndicator GPSLamp::_flashableGreenIndicator;
    FlashableIndicator GPSLamp::_flashableRedIndicator;


    // Class Implementation

    void GPSLamp::Init( OutputPin green, OutputPin red )
    {
        // Set up the Indicators
        _greenIndicator.SetPin( green );
        _redIndicator.SetPin( red );

        _flashableGreenIndicator.SetIndicator( _greenIndicator );
        _flashableRedIndicator.SetIndicator( _redIndicator );

        // Turn this one ON at Init...
        _flashableRedIndicator.Set( FlashableIndicator::On );
    }

    void GPSLamp::UpdateGPSLampState( HJTypes::PositionFixStatus positionFixStatus )
    {
        // This design is documented in:
        // AVX/03 System Design/01 System Requirements/02 Systems Models (SYSML)/Advanced Controls.vsd
        // misc ACU Indication (Document# AVX3_R2_MISC_100)
        // Document updated 05/11/2018 to include "GPS Fault" for flashing red.
        //

        const auto acuFaults = FaultMonitor::Faults().Cast<AVX3Types::ACUControlFaultFlagID>();
        constexpr HamJet::RTE::Collections::Flags relevantGPSFaultFlag( { AVX3Types::ACUControlFaultFlagID::NoGPS,
                                                                          AVX3Types::ACUControlFaultFlagID::DegradedGPS
                                                                        } );

        if ( acuFaults.ContainsAny( relevantGPSFaultFlag ) )
        {
            // Flashing red light
            _flashableRedIndicator.Set( FlashableIndicator::OnOff );
            _flashableGreenIndicator.Set( FlashableIndicator::Off );
        }
        else
        {
            switch ( positionFixStatus )
            {
            case HJTypes::PositionFixStatus::NoFix:
                // Flashing red light
                _flashableRedIndicator.Set( FlashableIndicator::OnOff );
                _flashableGreenIndicator.Set( FlashableIndicator::Off );
                break;
            case HJTypes::PositionFixStatus::Fix2D:
            case HJTypes::PositionFixStatus::Fix2DDifferential:
                // Flashing green light
                _flashableRedIndicator.Set( FlashableIndicator::Off );
                _flashableGreenIndicator.Set( FlashableIndicator::OnOff );
                break;
            case HJTypes::PositionFixStatus::Fix3D:
            case HJTypes::PositionFixStatus::Fix3DDifferential:
                // Solid green light
                _flashableRedIndicator.Set( FlashableIndicator::Off );
                _flashableGreenIndicator.Set( FlashableIndicator::On );
                break;
            case HJTypes::PositionFixStatus::Error:
            case HJTypes::PositionFixStatus::NotFitted:
            case HJTypes::PositionFixStatus::Unknown:
            default:
                // Solid red light
                _flashableRedIndicator.Set( FlashableIndicator::On );
                _flashableGreenIndicator.Set( FlashableIndicator::Off );
                break;
            }
        }
    }

}
// namespace AVX3
