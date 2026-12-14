/// Linux implementation of the AD7327 ADC Driver.
/// Required so that we can change Channel ranges and report Voltages correctly.
///

// Includes
#include "HJHAL/Extensions/LinuxAD7327ADCDriver.h"
#include "HJDataUtilities/Convert.h"

#include "HamRTime/Diagnostics/Debug.h"


using namespace HamJet::Drivers;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Data::Utilities;


// Constant Data
namespace
{
    constexpr uint_fast8_t NumRanges = 3;
    // Used to match a requested range to one the device supports - MUST be organized in ascending order
    const Voltage StandardRangeFSVs[] = { Voltage::FromConstant( 2.5f ), Voltage::FromConstant( 5 ), Voltage::FromConstant( 10 ) };
    const Voltage ExtendedRangeFSVs[] = { Voltage::FromConstant( 3 ), Voltage::FromConstant( 6 ), Voltage::FromConstant( 12 ) };
}


// Class Implementation

LinuxAD7327ADCDriver::LinuxAD7327ADCDriver( uint16_t port, ILinuxADCDataHandler& dataHandler,
                                            Voltage fullScaleVoltage /*= Voltage::FromConstant( 10 )*/ ) :
    LinuxADCDriver( port, dataHandler, fullScaleVoltage ),
    _UsingExtendedRanges( fullScaleVoltage == Voltage::FromConstant( 12 ) )
{
    // This will default all to the max range - which is wot the hardware does...
    for ( auto& range : _channelRanges )
    {
        range = Convert::TypeTo<VoltageBipolarLong>( fullScaleVoltage );
    }
}


bool LinuxAD7327ADCDriver::ConfigureInput( uint16_t channel, Voltage maxVoltage, bool isBipolar )
{
    if ( channel < _ChannelCapacity )
    {
        const auto& rangeMap = _UsingExtendedRanges ? ExtendedRangeFSVs : StandardRangeFSVs;
        for ( uint_fast8_t i = 0; i < NumRanges; i++ )
        {
            if ( maxVoltage <= rangeMap[i] )
            {
                _channelRanges[channel] = Convert::TypeTo<VoltageBipolarLong>( rangeMap[i] );
                return true;
            }
        }
    }
    return false;
}

VoltageBipolarLong LinuxAD7327ADCDriver::FullScaleVoltage( uint_fast16_t channel ) const
{
    if ( channel >= _ChannelCapacity )
    {
        return VoltageBipolarLong::Error;
    }
    return _channelRanges[channel];
}
