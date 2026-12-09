/// Win32 specific implementation of SDUcom Power Monitoring.
/// Only provides nominal values.
///
/// @file Win32SDUcomPowerMonitor.cpp
/// @date 29/04/2019
///

// Includes
#include "SDUcomPowerMonitor.h"

using namespace AVX3;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Types;

// Constant data
// "If a constexpr static data member (since C++11) is odr-used,
//  a definition at namespace scope is still required, but it cannot have an initializer.
//  This definition is deprecated for constexpr data members (since C++17)."
constexpr HamJet::Types::HJTypes::Voltage SDUcomPowerMonitor::_48VCLowLimit;
constexpr HamJet::Types::HJTypes::Voltage SDUcomPowerMonitor::_48VCHighLimit;
constexpr HamJet::Types::HJTypes::Voltage SDUcomPowerMonitor::_24VCLowLimit;
constexpr HamJet::Types::HJTypes::Voltage SDUcomPowerMonitor::_24VCHighLimit;
constexpr HamJet::Types::HJTypes::Voltage SDUcomPowerMonitor::_3V3CLowLimit;
constexpr HamJet::Types::HJTypes::Voltage SDUcomPowerMonitor::_3V3CHighLimit;

// Class Implementation
void SDUcomPowerMonitor::Read48VC()
{
    constexpr auto nominal48VC = Convert::ConstantTo<HJTypes::Voltage>( 48 );
    _48VC.Update( nominal48VC );
    _48VCDiagnostic.Update( _48VC.Value(), IsInRange );
}

void SDUcomPowerMonitor::Read24VC()
{
    constexpr auto nominal24VC = Convert::ConstantTo<HJTypes::Voltage>( 24 );
    _24VC.Update( nominal24VC );
    _24VCDiagnostic.Update( _24VC.Value(), IsInRange );
}

void SDUcomPowerMonitor::Read3V3C()
{
    constexpr auto nominal3V3C = Convert::ConstantTo<HJTypes::Voltage>( 3.3 );
    _3V3C.Update( nominal3V3C );
    _3V3CDiagnostic.Update( _3V3C.Value(), IsInRange );
}
