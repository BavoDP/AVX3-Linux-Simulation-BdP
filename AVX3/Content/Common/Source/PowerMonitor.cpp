/// Monitors power supplies.
///

// Includes
#include "PowerMonitor.h"
#include "MonitoredReading.h"
#include "Utilities.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Patterns/Functor.h"
#include "HJDataUtilities/Convert.h"

#include "HJTypes/Types.h"

using namespace AVX3;
using namespace HamJet::Drivers;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Data::Utilities;

// "If a constexpr static data member (since C++11) is odr-used,
//  a definition at namespace scope is still required, but it cannot have an initializer.
//  This definition is deprecated for constexpr data members (since C++17)."
constexpr Voltage PowerMonitor::VoltageFaultHysteresis;

HWMap::ADCChannel PowerMonitor::_vtsChannel( static_cast<HWMap::ADCChannel>( HWMap::ChannelNone ) );
TemperatureReading PowerMonitor::_uPTemperature( PowerMonitor::MaxPermittedReadErrors );
HamJet::RTE::Diagnostics::LevelDiagnostic PowerMonitor::_uPTemperatureDiagnostic;


void PowerMonitor::Init( HWMap::ADCChannel vtsChannel )
{
    _vtsChannel = vtsChannel;
}

void PowerMonitor::Tick()
{
    if ( _vtsChannel == HWMap::ChannelNone )
    {
        _uPTemperature.Update( TemperatureBipolarShortish::NotFitted );
    }
    else
    {
        if ( int32_t reading;
             HAL::ReadADC( _vtsChannel, reading ) )
        {
            // Must denormalise first as that's what the uPDriver is expecting
            auto denormalised = HAL::DenormaliseADCReading( _vtsChannel, reading );
            TemperatureBipolar temperature = uPDriver::Instance().CalibrateTemperature( denormalised );
            _uPTemperature.Update( Convert::TypeTo<TemperatureBipolarShortish>( temperature ) );
        }
    }
    _uPTemperatureDiagnostic.Update( _uPTemperature.Value(), IsInRange );
}


Voltage PowerMonitor::ReadVoltage( HWMap::ADCChannel channel, ResistanceHigh high /*=ResistanceHigh::Minimum*/,
                                                              ResistanceHigh low /*=ResistanceHigh::Maximum*/,
                                                              ResistanceHigh inputImpedance /*=ResistanceHigh::NotFitted*/ )
{
    // Preserve existing behaviour - `ScaleToVoltage()` will treat this as NO resistor divider if BOTH high and low are NotFitted
    if ( ( high == ResistanceHigh::NotFitted ) || ( low == ResistanceHigh::NotFitted ) )
    {
        return Voltage::NotFitted;
    }
    // `ScaleToVoltage`()` also checks these things but here we do them BEFORE we do the expensive ADC Read operation...
    if ( !IsInRange( high ) || !IsInRange( low ) || ( low == ResistanceHigh::FromConstant( 0 ) ) ||
         !IsValid( inputImpedance ) )
    {
        // Something is wrong :(
        return Voltage::Error;
    }
    if ( VoltageBipolarLong reading{};
         HAL::ReadADC( channel, reading ) )
    {
        return Utilities::ScaleToVoltage( reading, high, low, inputImpedance );
    }
    return Voltage::Error;
}

CurrentBipolar PowerMonitor::ReadCurrent( HWMap::ADCChannel channel, ResistanceSuperLow shunt )
{
    if ( shunt == ResistanceSuperLow::NotFitted )
    {
        return CurrentBipolar::NotFitted;
    }
    if ( VoltageBipolarLong reading{};
         HAL::ReadADC( channel, reading ) )
    {
        return Utilities::VoltageTo<CurrentBipolar>( reading, shunt );
    }
    return CurrentBipolar::Error;
}

Voltage PowerMonitor::CalculateVoltage( VoltageBipolarLong reading, ResistanceHigh high,
                                                                    ResistanceHigh low,
                                                                    ResistanceHigh inputImpedance /*=ResistanceHigh::NotFitted*/ )
{
    // Preserve existing behaviour - `ScaleToVoltage()` will treat this as NO resistor divider if BOTH high and low are NotFitted
    if ( ( high == ResistanceHigh::NotFitted ) || ( low == ResistanceHigh::NotFitted ) )
    {
        return Voltage::NotFitted;
    }
    return Utilities::ScaleToVoltage( reading, high, low, inputImpedance );
}


Discrete PowerMonitor::VoltageOK( Voltage voltage, Voltage voltageLowLimit, Voltage voltageHighLimit /*=Maximum */ )
{
    if ( voltage == Voltage::NotFitted )
    {
        return Discrete::NotFitted;
    }
    else if ( !IsInRange( voltage ) )
    {
        return Discrete::Error;
    }
    else
    {
        return ( ( voltage >= voltageLowLimit ) && ( voltage <= voltageHighLimit ) ) ? Discrete::On
                                                                                     : Discrete::Off;
    }
}
