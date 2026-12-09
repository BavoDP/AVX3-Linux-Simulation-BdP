/// SDUcom device specific power monitoring.
///
/// @file SDUcomPowerMonitor.cpp
/// @date 29/04/2019
///

// Includes
#include "SDUcomPowerMonitor.h"

#include "AVX3Types/Types.h"
#include "HJTypes/Types.h"
#include "AVX3Protocol/Protocol.h"
#include "HJDataUtilities/Convert.h"
#include "HJNetworkComms/NetworkService.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "Generated/HWMap.h"

using namespace AVX3;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Drivers;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Protocols;
using namespace HamJet::RTE::Diagnostics;

ErrorNo SDUcomPowerMonitor::Status = ErrorNotInitialised;

VoltageReading SDUcomPowerMonitor::_48VC( PowerMonitor::MaxPermittedReadErrors,
                                          _48VCLowLimit, _48VCHighLimit,
                                          PowerMonitor::VoltageFaultHysteresis );
VoltageReading SDUcomPowerMonitor::_24VC( PowerMonitor::MaxPermittedReadErrors,
                                          _24VCLowLimit, _24VCHighLimit,
                                          PowerMonitor::VoltageFaultHysteresis );
VoltageReading SDUcomPowerMonitor::_3V3C( PowerMonitor::MaxPermittedReadErrors,
                                          _3V3CLowLimit, _3V3CHighLimit,
                                          PowerMonitor::VoltageFaultHysteresis );

LevelDiagnostic SDUcomPowerMonitor::_48VCDiagnostic;
LevelDiagnostic SDUcomPowerMonitor::_24VCDiagnostic;
LevelDiagnostic SDUcomPowerMonitor::_3V3CDiagnostic;

void SDUcomPowerMonitor::Init()
{
    // No Temperature Sensor implementation (yet)
    PowerMonitor::Init( HWMap::ADCChannel::ADCNone );

    // No Population or Calibration for SDUcom. The V1 and V2 are identical in this respect.
    // PENDING: As this is vendor supplied hardware with discrete revision changes,
    // if required we could use the Environment Descriptor rather than requiring a full blown Hardware Table.
    Status = ErrorOK;

    // The monitoring variables are set to NotFitted by default,
    // which WON'T cause the fault monitor to fault (the idea being to prevent
    // faulting before we have polled).
    _48VC.Update( Voltage::NotFitted );
    _24VC.Update( Voltage::NotFitted );
    _3V3C.Update( Voltage::NotFitted );
}

void SDUcomPowerMonitor::Poll()
{
    if ( Status == ErrorNo::ErrorOK )
    {
        Read48VC();
        Read24VC();
        Read3V3C();
    }
}

Discrete SDUcomPowerMonitor::Power48VCOK()
{
    return _48VC.IsOk();
}

Discrete SDUcomPowerMonitor::Power24VCOK()
{
    return _24VC.IsOk();
}

Discrete SDUcomPowerMonitor::Power3V3COK()
{
    return _3V3C.IsOk();
}
