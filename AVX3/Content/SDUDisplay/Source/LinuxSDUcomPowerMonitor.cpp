/// Linux specific implementation of SDUcom Power Monitoring.
///
/// @file LinuxSDUcomPowerMonitor.cpp
/// @date 29/04/2019
///

// Includes
#include "SDUcomPowerMonitor.h"
#include "HamRTime/Utilities/StringHelper.h"

#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

using namespace AVX3;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Types;
using HamJet::RTE::Utilities::StringHelper;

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

namespace
{
    // The ADC in the COM is 12 bit and referenced to 3.3V
    // All filenames and multipliers were ripped straight from the SDU com HWV readadc script.
    constexpr float ReferenceVoltage = 3.3f;
    constexpr uint32_t FSD = 0xFFF;

    // Local Functions

    /// Read a file that contains a voltage in ADC counts and return it as an HJTypes::Voltage.
    /// Returns HJTypes::Voltage::Error in the case of failure.
    /// Requires a multiplier to be specified to convert the ADC reading on the pin to the actual monitored Voltage.
    /// PENDING: Could be replaced by a LinuxADCDriver at some point in the future. This would remove the need for
    /// target specific implementations of SDUcomPowerMonitor at all.
    /// See http://hamctl/trac/ticket/6528
    ///
    HJTypes::Voltage ReadVoltageFromFile( const char* pfilename, uint32_t multiplier )
    {
        // Report Error if we can't read or parse the file
        HJTypes::Voltage result = HJTypes::Voltage::Error;

        int32_t fileHandle = open( pfilename, O_RDONLY );
        if ( fileHandle >= 0 )
        {
            // We expect a number from 0 to 4095 (plus a trailing \n)
            // Note that read does not null terminate so no need to allocate space for it.
            constexpr int32_t minimumVoltageLength = 1 + 1;
            constexpr int32_t maximumVoltageLength = 4 + 1;
            char voltageBuffer[maximumVoltageLength];

            int32_t charactersRead = read( fileHandle, voltageBuffer, maximumVoltageLength );
            // The file is valid if we have the expected number of characters (1 to 4 digits) plus a trailing newline.
            // Otherwise treat it as an Error.
            if ( ( charactersRead >= minimumVoltageLength ) &&
                 ( charactersRead <= maximumVoltageLength ) &&
                 ( voltageBuffer[charactersRead - 1] == '\n' ) )
            {
                // Null terminate one before the end to truncate the trailing newline.
                voltageBuffer[charactersRead - 1] = '\0';
                // PENDING: Could add ConvertToInt to be more efficient as this number is expected to be a whole number.
                float voltage = 0.0f;
                bool success = StringHelper::ConvertToFloat( voltageBuffer, voltage );
                if ( success )
                {
                    voltage = ( voltage * multiplier * ReferenceVoltage ) / FSD;
                    result = Convert::FloatTo<HJTypes::Voltage>( voltage );
                }
            }
            close( fileHandle );
        }

        return result;
    }

}

// Class Implementation
void SDUcomPowerMonitor::Read48VC()
{
    constexpr const char* pfilename = "/sys/bus/iio/devices/iio:device0/in_voltage6_raw";
    constexpr uint32_t multiplier = 22;
    _48VC.Update( ReadVoltageFromFile( pfilename, multiplier ) );
    _48VCDiagnostic.Update( _48VC.Value(), IsInRange );
}

void SDUcomPowerMonitor::Read24VC()
{
    constexpr const char* pfilename = "/sys/bus/iio/devices/iio:device0/in_voltage7_raw";
    constexpr uint32_t multiplier = 11;
    _24VC.Update( ReadVoltageFromFile( pfilename, multiplier ) );
    _24VCDiagnostic.Update( _24VC.Value(), IsInRange );
}

void SDUcomPowerMonitor::Read3V3C()
{
    constexpr const char* pfilename = "/sys/bus/iio/devices/iio:device0/in_voltage5_raw";
    constexpr uint32_t multiplier = 2;
    _3V3C.Update( ReadVoltageFromFile( pfilename, multiplier ) );
    _3V3CDiagnostic.Update( _3V3C.Value(), IsInRange );
}