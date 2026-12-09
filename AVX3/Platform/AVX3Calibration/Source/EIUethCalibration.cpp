/// Class providing access to calibration data for the EIUeth device.
/// The data is read from the EIUethEnvironmentHardwareTable
///

// Includes
#include "AVX3Calibration/EIUethCalibration.h"

#include "HJMemoryStructures/EnvironmentHardwareTable.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HJDataUtilities/Convert.h"


using namespace HamJet::Characteristics::Calibration;
using namespace HamJet::Structures::AVX3MemoryStructures;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Data::Utilities;

// Local data
SmartType<Voltage::BaseT, Voltage::Error> EIUethCalibration::InternalADCVREF;
SmartType<uint16_t, 0> EIUethCalibration::MACAddressHigh;
SmartType<uint32_t, 0> EIUethCalibration::MACAddressLow;

ErrorNo EIUethCalibration::Status = ErrorNotInitialised;
const HamJet::Structures::AVX3MemoryStructures::EIUethEnvironmentHardwareTable *EIUethCalibration::_peiuethEnvironmentHardwareTable = nullptr;

// Local functions
void EIUethCalibration::Init()
{
    _peiuethEnvironmentHardwareTable = EIUethEnvironmentHardwareTable::Get();

    if (_peiuethEnvironmentHardwareTable == nullptr || !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidData(&_peiuethEnvironmentHardwareTable->Header))
    {
        _DEBUG_ASSERT_(false);
        // Invalid hardware table. Keep defaults
        Status = ErrorInvalid;
    }
    else if (!HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidFormat(&_peiuethEnvironmentHardwareTable->Header, EIUethEnvironmentHardwareTable::FormatMajor))
    {
        _DEBUG_ASSERT_(false);
        // Invalid format. Keep defaults
        Status = ErrorVersion;
    }
    else if ( _peiuethEnvironmentHardwareTable->Header.Format.Minor < EIUethEnvironmentHardwareTable::FormatMinor )
    {
        // Some fields are OK. Keep defaults for all others
        Status = ErrorTruncated;
    }
    else
    {
        // Everything is OK!
        Status = ErrorOK;
    }

    // Update the calibration fields as necessary
    if ((Status == ErrorOK) || (Status == ErrorTruncated))
    {
        if (_peiuethEnvironmentHardwareTable->Header.Format.Major == 1)
        {
            UpdateFrom1v0();
        }
    }

    // Lock down the entire interface, defaulted or updated.
    LockInterface();
}

void EIUethCalibration::UpdateFrom1v0()
{
    InternalADCVREF = _peiuethEnvironmentHardwareTable->InternalADCVREF;
    MACAddressHigh = _peiuethEnvironmentHardwareTable->MACAddressHigh;
    MACAddressLow = _peiuethEnvironmentHardwareTable->MACAddressLow;
}

void EIUethCalibration::LockInterface()
{
    InternalADCVREF.Lock();
    MACAddressHigh.Lock();
    MACAddressLow.Lock();
}
