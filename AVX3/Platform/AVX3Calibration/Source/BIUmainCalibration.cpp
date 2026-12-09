/// Class providing access to calibration data for the BIUmain device.
/// The data is read from the BIUmainEnvironmentHardwareTable
///
/// @file   BIUmainCalibration.cpp
/// @date   18/10/2016
///

// Includes
#include "AVX3Calibration/BIUmainCalibration.h"

#include "HJMemoryStructures/EnvironmentHardwareTable.h"
#include "HamRTime/Diagnostics/Debug.h"


using namespace HamJet::Characteristics::Calibration;
using namespace HamJet::Structures::AVX3MemoryStructures;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types::HJTypes;

// Local data

SmartType<Voltage::BaseT, Voltage::Error> BIUmainCalibration::InternalADCVREF;

SmartType<Voltage::BaseT, Voltage::Error> BIUmainCalibration::BTNNotPressedThreshold;
SmartType<Voltage::BaseT, Voltage::Error> BIUmainCalibration::BTNPressedThreshold;


SmartType<uint16_t, 26214> BIUmainCalibration::LAMP2BalancedIlluminationMax;
SmartType<uint16_t, 131> BIUmainCalibration::LAMP2BalancedIlluminationMin;
SmartType<uint16_t, 3604> BIUmainCalibration::LAMP5BalancedIlluminationMax;
SmartType<uint16_t, 196> BIUmainCalibration::LAMP5BalancedIlluminationMin;
SmartType<uint16_t, 3604> BIUmainCalibration::LAMP6BalancedIlluminationMax;
SmartType<uint16_t, 196> BIUmainCalibration::LAMP6BalancedIlluminationMin;
SmartType<uint16_t, 13107> BIUmainCalibration::LAMP7BalancedIlluminationMax;
SmartType<uint16_t, 196> BIUmainCalibration::LAMP7BalancedIlluminationMin;

SmartType<uint16_t, 3604> BIUmainCalibration::TRACKBAR1BalancedIlluminationMax;
SmartType<uint16_t, 131> BIUmainCalibration::TRACKBAR1BalancedIlluminationMin;
SmartType<uint16_t, 3604> BIUmainCalibration::TRACKBAR2BalancedIlluminationMax;
SmartType<uint16_t, 131> BIUmainCalibration::TRACKBAR2BalancedIlluminationMin;
SmartType<uint16_t, 3604> BIUmainCalibration::TRACKBAR3BalancedIlluminationMax;
SmartType<uint16_t, 131> BIUmainCalibration::TRACKBAR3BalancedIlluminationMin;
SmartType<uint16_t, 3604> BIUmainCalibration::TRACKBAR4BalancedIlluminationMax;
SmartType<uint16_t, 131> BIUmainCalibration::TRACKBAR4BalancedIlluminationMin;

SmartType<uint16_t, 65535> BIUmainCalibration::BTN1ABalancedIlluminationMax;
SmartType<uint16_t,   327> BIUmainCalibration::BTN1ABalancedIlluminationMin;
SmartType<uint16_t, 65535> BIUmainCalibration::BTN1BBalancedIlluminationMax;
SmartType<uint16_t,   327> BIUmainCalibration::BTN1BBalancedIlluminationMin;
SmartType<uint16_t, 65535> BIUmainCalibration::BTN2ABalancedIlluminationMax;
SmartType<uint16_t,   327> BIUmainCalibration::BTN2ABalancedIlluminationMin;
SmartType<uint16_t, 65535> BIUmainCalibration::BTN2BBalancedIlluminationMax;
SmartType<uint16_t,   327> BIUmainCalibration::BTN2BBalancedIlluminationMin;
SmartType<uint16_t, 65535> BIUmainCalibration::BTN3ABalancedIlluminationMax;
SmartType<uint16_t,   327> BIUmainCalibration::BTN3ABalancedIlluminationMin;
SmartType<uint16_t, 65535> BIUmainCalibration::BTN3BBalancedIlluminationMax;
SmartType<uint16_t,   327> BIUmainCalibration::BTN3BBalancedIlluminationMin;
SmartType<uint16_t, 65535> BIUmainCalibration::BTN4ABalancedIlluminationMax;
SmartType<uint16_t,   327> BIUmainCalibration::BTN4ABalancedIlluminationMin;
SmartType<uint16_t, 65535> BIUmainCalibration::BTN4BBalancedIlluminationMax;
SmartType<uint16_t,   327> BIUmainCalibration::BTN4BBalancedIlluminationMin;
SmartType<uint16_t, 65535> BIUmainCalibration::BTN5ABalancedIlluminationMax;
SmartType<uint16_t,   327> BIUmainCalibration::BTN5ABalancedIlluminationMin;
SmartType<uint16_t, 65535> BIUmainCalibration::BTN5BBalancedIlluminationMax;
SmartType<uint16_t,   327> BIUmainCalibration::BTN5BBalancedIlluminationMin;
SmartType<uint16_t, 65535> BIUmainCalibration::BTN6ABalancedIlluminationMax;
SmartType<uint16_t,   327> BIUmainCalibration::BTN6ABalancedIlluminationMin;
SmartType<uint16_t, 65535> BIUmainCalibration::BTN6BBalancedIlluminationMax;
SmartType<uint16_t,   327> BIUmainCalibration::BTN6BBalancedIlluminationMin;
SmartType<uint16_t, 65535> BIUmainCalibration::BTN7ABalancedIlluminationMax;
SmartType<uint16_t,   327> BIUmainCalibration::BTN7ABalancedIlluminationMin;
SmartType<uint16_t, 65535> BIUmainCalibration::BTN7BBalancedIlluminationMax;
SmartType<uint16_t,   327> BIUmainCalibration::BTN7BBalancedIlluminationMin;
SmartType<uint16_t, 65535> BIUmainCalibration::BTN8ABalancedIlluminationMax;
SmartType<uint16_t,   393> BIUmainCalibration::BTN8ABalancedIlluminationMin;
SmartType<uint16_t, 65535> BIUmainCalibration::BTN8BBalancedIlluminationMax;
SmartType<uint16_t,   393> BIUmainCalibration::BTN8BBalancedIlluminationMin;

SmartType<uint16_t,  3604> BIUmainCalibration::LAMP1ABalancedIlluminationMax;
SmartType<uint16_t,   131> BIUmainCalibration::LAMP1ABalancedIlluminationMin;
SmartType<uint16_t,  3604> BIUmainCalibration::LAMP1BBalancedIlluminationMax;
SmartType<uint16_t,   131> BIUmainCalibration::LAMP1BBalancedIlluminationMin;
SmartType<uint16_t, 26214> BIUmainCalibration::LAMP3ABalancedIlluminationMax;
SmartType<uint16_t,    65> BIUmainCalibration::LAMP3ABalancedIlluminationMin;
SmartType<uint16_t, 26214> BIUmainCalibration::LAMP3BBalancedIlluminationMax;
SmartType<uint16_t,    65> BIUmainCalibration::LAMP3BBalancedIlluminationMin;
SmartType<uint16_t, 26214> BIUmainCalibration::LAMP4ABalancedIlluminationMax;
SmartType<uint16_t,    65> BIUmainCalibration::LAMP4ABalancedIlluminationMin;
SmartType<uint16_t, 26214> BIUmainCalibration::LAMP4BBalancedIlluminationMax;
SmartType<uint16_t,    65> BIUmainCalibration::LAMP4BBalancedIlluminationMin;

ErrorNo BIUmainCalibration::Status = ErrorNotInitialised;
const HamJet::Structures::AVX3MemoryStructures::BIUmainEnvironmentHardwareTable *BIUmainCalibration::_pbiumainEnvironmentHardwareTable = nullptr;


// Local functions
void BIUmainCalibration::Init()
{
    _pbiumainEnvironmentHardwareTable = BIUmainEnvironmentHardwareTable::Get();

    if ((_pbiumainEnvironmentHardwareTable == nullptr) || !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidData(&_pbiumainEnvironmentHardwareTable->Header))
    {
        _DEBUG_ASSERT_(false);
        // Invalid hardware table. Keep defaults
        Status = ErrorInvalid;
    }
    else if (!HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidFormat(&_pbiumainEnvironmentHardwareTable->Header, BIUmainEnvironmentHardwareTable::FormatMajor))
    {
        _DEBUG_ASSERT_(false);
        // Invalid format. Keep defaults
        Status = ErrorVersion;
    }
    else if (_pbiumainEnvironmentHardwareTable->Header.Format.Minor < BIUmainEnvironmentHardwareTable::FormatMinor)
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
        if (_pbiumainEnvironmentHardwareTable->Header.Format.Major == 1)
        {
            UpdateFrom1v0();

            if (_pbiumainEnvironmentHardwareTable->Header.Format.Minor >= 1)
            {
                UpdateExtendedFrom1v1();

                if ( _pbiumainEnvironmentHardwareTable->Header.Format.Minor >= 2 )
                {
                    UpdateExtendedFrom1v2();
                }
            }
        }
    }

    // Lock down the entire interface, defaulted or updated.
        LockInterface();
}

void BIUmainCalibration::UpdateFrom1v0()
{
    InternalADCVREF = _pbiumainEnvironmentHardwareTable->InternalADCVREF;

    BTNNotPressedThreshold = _pbiumainEnvironmentHardwareTable->BTNNotPressedThreshold;
    BTNPressedThreshold = _pbiumainEnvironmentHardwareTable->BTNPressedThreshold;
}

void BIUmainCalibration::UpdateExtendedFrom1v1()
{
    LAMP2BalancedIlluminationMax = _pbiumainEnvironmentHardwareTable->LAMP2BalancedIlluminationMax;
    LAMP2BalancedIlluminationMin = _pbiumainEnvironmentHardwareTable->LAMP2BalancedIlluminationMin;
    LAMP5BalancedIlluminationMax = _pbiumainEnvironmentHardwareTable->LAMP5BalancedIlluminationMax;
    LAMP5BalancedIlluminationMin = _pbiumainEnvironmentHardwareTable->LAMP5BalancedIlluminationMin;
    LAMP6BalancedIlluminationMax = _pbiumainEnvironmentHardwareTable->LAMP6BalancedIlluminationMax;
    LAMP6BalancedIlluminationMin = _pbiumainEnvironmentHardwareTable->LAMP6BalancedIlluminationMin;
    LAMP7BalancedIlluminationMax = _pbiumainEnvironmentHardwareTable->LAMP7BalancedIlluminationMax;
    LAMP7BalancedIlluminationMin = _pbiumainEnvironmentHardwareTable->LAMP7BalancedIlluminationMin;

    TRACKBAR1BalancedIlluminationMax = _pbiumainEnvironmentHardwareTable->TRACKBAR1BalancedIlluminationMax;
    TRACKBAR1BalancedIlluminationMin = _pbiumainEnvironmentHardwareTable->TRACKBAR1BalancedIlluminationMin;
    TRACKBAR2BalancedIlluminationMax = _pbiumainEnvironmentHardwareTable->TRACKBAR2BalancedIlluminationMax;
    TRACKBAR2BalancedIlluminationMin = _pbiumainEnvironmentHardwareTable->TRACKBAR2BalancedIlluminationMin;
    TRACKBAR3BalancedIlluminationMax = _pbiumainEnvironmentHardwareTable->TRACKBAR3BalancedIlluminationMax;
    TRACKBAR3BalancedIlluminationMin = _pbiumainEnvironmentHardwareTable->TRACKBAR3BalancedIlluminationMin;
    TRACKBAR4BalancedIlluminationMax = _pbiumainEnvironmentHardwareTable->TRACKBAR4BalancedIlluminationMax;
    TRACKBAR4BalancedIlluminationMin = _pbiumainEnvironmentHardwareTable->TRACKBAR4BalancedIlluminationMin;

    BTN1ABalancedIlluminationMax = BTN1BBalancedIlluminationMax = _pbiumainEnvironmentHardwareTable->BTN1BalancedIlluminationMax;
    BTN1ABalancedIlluminationMin = BTN1BBalancedIlluminationMin = _pbiumainEnvironmentHardwareTable->BTN1BalancedIlluminationMin;
    BTN2ABalancedIlluminationMax = BTN2BBalancedIlluminationMax = _pbiumainEnvironmentHardwareTable->BTN2BalancedIlluminationMax;
    BTN2ABalancedIlluminationMin = BTN2BBalancedIlluminationMin = _pbiumainEnvironmentHardwareTable->BTN2BalancedIlluminationMin;
    BTN3ABalancedIlluminationMax = BTN3BBalancedIlluminationMax = _pbiumainEnvironmentHardwareTable->BTN3BalancedIlluminationMax;
    BTN3ABalancedIlluminationMin = BTN3BBalancedIlluminationMin = _pbiumainEnvironmentHardwareTable->BTN3BalancedIlluminationMin;
    BTN4ABalancedIlluminationMax = BTN4BBalancedIlluminationMax = _pbiumainEnvironmentHardwareTable->BTN4BalancedIlluminationMax;
    BTN4ABalancedIlluminationMin = BTN4BBalancedIlluminationMin = _pbiumainEnvironmentHardwareTable->BTN4BalancedIlluminationMin;
    BTN5ABalancedIlluminationMax = BTN5BBalancedIlluminationMax = _pbiumainEnvironmentHardwareTable->BTN5BalancedIlluminationMax;
    BTN5ABalancedIlluminationMin = BTN5BBalancedIlluminationMin = _pbiumainEnvironmentHardwareTable->BTN5BalancedIlluminationMin;
    BTN6ABalancedIlluminationMax = BTN6BBalancedIlluminationMax = _pbiumainEnvironmentHardwareTable->BTN6BalancedIlluminationMax;
    BTN6ABalancedIlluminationMin = BTN6BBalancedIlluminationMin = _pbiumainEnvironmentHardwareTable->BTN6BalancedIlluminationMin;
    BTN7ABalancedIlluminationMax = BTN7BBalancedIlluminationMax = _pbiumainEnvironmentHardwareTable->BTN7BalancedIlluminationMax;
    BTN7ABalancedIlluminationMin = BTN7BBalancedIlluminationMin = _pbiumainEnvironmentHardwareTable->BTN7BalancedIlluminationMin;
    BTN8ABalancedIlluminationMax = BTN8BBalancedIlluminationMax = _pbiumainEnvironmentHardwareTable->BTN8BalancedIlluminationMax;
    BTN8ABalancedIlluminationMin = BTN8BBalancedIlluminationMin = _pbiumainEnvironmentHardwareTable->BTN8BalancedIlluminationMin;

    LAMP1ABalancedIlluminationMax = LAMP1BBalancedIlluminationMax = _pbiumainEnvironmentHardwareTable->LAMP1BalancedIlluminationMax;
    LAMP1ABalancedIlluminationMin = LAMP1BBalancedIlluminationMin = _pbiumainEnvironmentHardwareTable->LAMP1BalancedIlluminationMin;
    LAMP3ABalancedIlluminationMax = LAMP3BBalancedIlluminationMax = _pbiumainEnvironmentHardwareTable->LAMP3BalancedIlluminationMax;
    LAMP3ABalancedIlluminationMin = LAMP3BBalancedIlluminationMin = _pbiumainEnvironmentHardwareTable->LAMP3BalancedIlluminationMin;
    LAMP4ABalancedIlluminationMax = LAMP4BBalancedIlluminationMax = _pbiumainEnvironmentHardwareTable->LAMP4BalancedIlluminationMax;
    LAMP4ABalancedIlluminationMin = LAMP4BBalancedIlluminationMin = _pbiumainEnvironmentHardwareTable->LAMP4BalancedIlluminationMin;
}

void BIUmainCalibration::UpdateExtendedFrom1v2()
{
    BTN1ABalancedIlluminationMax = _pbiumainEnvironmentHardwareTable->BTN1ABalancedIlluminationMax;
    BTN1ABalancedIlluminationMin = _pbiumainEnvironmentHardwareTable->BTN1ABalancedIlluminationMin;
    BTN1BBalancedIlluminationMax = _pbiumainEnvironmentHardwareTable->BTN1BBalancedIlluminationMax;
    BTN1BBalancedIlluminationMin = _pbiumainEnvironmentHardwareTable->BTN1BBalancedIlluminationMin;
    BTN2ABalancedIlluminationMax = _pbiumainEnvironmentHardwareTable->BTN2ABalancedIlluminationMax;
    BTN2ABalancedIlluminationMin = _pbiumainEnvironmentHardwareTable->BTN2ABalancedIlluminationMin;
    BTN2BBalancedIlluminationMax = _pbiumainEnvironmentHardwareTable->BTN2BBalancedIlluminationMax;
    BTN2BBalancedIlluminationMin = _pbiumainEnvironmentHardwareTable->BTN2BBalancedIlluminationMin;
    BTN3ABalancedIlluminationMax = _pbiumainEnvironmentHardwareTable->BTN3ABalancedIlluminationMax;
    BTN3ABalancedIlluminationMin = _pbiumainEnvironmentHardwareTable->BTN3ABalancedIlluminationMin;
    BTN3BBalancedIlluminationMax = _pbiumainEnvironmentHardwareTable->BTN3BBalancedIlluminationMax;
    BTN3BBalancedIlluminationMin = _pbiumainEnvironmentHardwareTable->BTN3BBalancedIlluminationMin;
    BTN4ABalancedIlluminationMax = _pbiumainEnvironmentHardwareTable->BTN4ABalancedIlluminationMax;
    BTN4ABalancedIlluminationMin = _pbiumainEnvironmentHardwareTable->BTN4ABalancedIlluminationMin;
    BTN4BBalancedIlluminationMax = _pbiumainEnvironmentHardwareTable->BTN4BBalancedIlluminationMax;
    BTN4BBalancedIlluminationMin = _pbiumainEnvironmentHardwareTable->BTN4BBalancedIlluminationMin;
    BTN5ABalancedIlluminationMax = _pbiumainEnvironmentHardwareTable->BTN5ABalancedIlluminationMax;
    BTN5ABalancedIlluminationMin = _pbiumainEnvironmentHardwareTable->BTN5ABalancedIlluminationMin;
    BTN5BBalancedIlluminationMax = _pbiumainEnvironmentHardwareTable->BTN5BBalancedIlluminationMax;
    BTN5BBalancedIlluminationMin = _pbiumainEnvironmentHardwareTable->BTN5BBalancedIlluminationMin;
    BTN6ABalancedIlluminationMax = _pbiumainEnvironmentHardwareTable->BTN6ABalancedIlluminationMax;
    BTN6ABalancedIlluminationMin = _pbiumainEnvironmentHardwareTable->BTN6ABalancedIlluminationMin;
    BTN6BBalancedIlluminationMax = _pbiumainEnvironmentHardwareTable->BTN6BBalancedIlluminationMax;
    BTN6BBalancedIlluminationMin = _pbiumainEnvironmentHardwareTable->BTN6BBalancedIlluminationMin;
    BTN7ABalancedIlluminationMax = _pbiumainEnvironmentHardwareTable->BTN7ABalancedIlluminationMax;
    BTN7ABalancedIlluminationMin = _pbiumainEnvironmentHardwareTable->BTN7ABalancedIlluminationMin;
    BTN7BBalancedIlluminationMax = _pbiumainEnvironmentHardwareTable->BTN7BBalancedIlluminationMax;
    BTN7BBalancedIlluminationMin = _pbiumainEnvironmentHardwareTable->BTN7BBalancedIlluminationMin;
    BTN8ABalancedIlluminationMax = _pbiumainEnvironmentHardwareTable->BTN8ABalancedIlluminationMax;
    BTN8ABalancedIlluminationMin = _pbiumainEnvironmentHardwareTable->BTN8ABalancedIlluminationMin;
    BTN8BBalancedIlluminationMax = _pbiumainEnvironmentHardwareTable->BTN8BBalancedIlluminationMax;
    BTN8BBalancedIlluminationMin = _pbiumainEnvironmentHardwareTable->BTN8BBalancedIlluminationMin;

    LAMP1ABalancedIlluminationMax = _pbiumainEnvironmentHardwareTable->LAMP1ABalancedIlluminationMax;
    LAMP1ABalancedIlluminationMin = _pbiumainEnvironmentHardwareTable->LAMP1ABalancedIlluminationMin;
    LAMP1BBalancedIlluminationMax = _pbiumainEnvironmentHardwareTable->LAMP1BBalancedIlluminationMax;
    LAMP1BBalancedIlluminationMin = _pbiumainEnvironmentHardwareTable->LAMP1BBalancedIlluminationMin;
    LAMP3ABalancedIlluminationMax = _pbiumainEnvironmentHardwareTable->LAMP3ABalancedIlluminationMax;
    LAMP3ABalancedIlluminationMin = _pbiumainEnvironmentHardwareTable->LAMP3ABalancedIlluminationMin;
    LAMP3BBalancedIlluminationMax = _pbiumainEnvironmentHardwareTable->LAMP3BBalancedIlluminationMax;
    LAMP3BBalancedIlluminationMin = _pbiumainEnvironmentHardwareTable->LAMP3BBalancedIlluminationMin;
    LAMP4ABalancedIlluminationMax = _pbiumainEnvironmentHardwareTable->LAMP4ABalancedIlluminationMax;
    LAMP4ABalancedIlluminationMin = _pbiumainEnvironmentHardwareTable->LAMP4ABalancedIlluminationMin;
    LAMP4BBalancedIlluminationMax = _pbiumainEnvironmentHardwareTable->LAMP4BBalancedIlluminationMax;
    LAMP4BBalancedIlluminationMin = _pbiumainEnvironmentHardwareTable->LAMP4BBalancedIlluminationMin;
}


void BIUmainCalibration::LockInterface()
{
    InternalADCVREF.Lock();
    BTNNotPressedThreshold.Lock();
    BTNPressedThreshold.Lock();

    LAMP2BalancedIlluminationMax.Lock();
    LAMP2BalancedIlluminationMin.Lock();
    LAMP5BalancedIlluminationMax.Lock();
    LAMP5BalancedIlluminationMin.Lock();
    LAMP6BalancedIlluminationMax.Lock();
    LAMP6BalancedIlluminationMin.Lock();
    LAMP7BalancedIlluminationMax.Lock();
    LAMP7BalancedIlluminationMin.Lock();

    TRACKBAR1BalancedIlluminationMax.Lock();
    TRACKBAR1BalancedIlluminationMin.Lock();
    TRACKBAR2BalancedIlluminationMax.Lock();
    TRACKBAR2BalancedIlluminationMin.Lock();
    TRACKBAR3BalancedIlluminationMax.Lock();
    TRACKBAR3BalancedIlluminationMin.Lock();
    TRACKBAR4BalancedIlluminationMax.Lock();
    TRACKBAR4BalancedIlluminationMin.Lock();

    BTN1ABalancedIlluminationMax.Lock();
    BTN1ABalancedIlluminationMin.Lock();
    BTN1BBalancedIlluminationMax.Lock();
    BTN1BBalancedIlluminationMin.Lock();
    BTN2ABalancedIlluminationMax.Lock();
    BTN2ABalancedIlluminationMin.Lock();
    BTN2BBalancedIlluminationMax.Lock();
    BTN2BBalancedIlluminationMin.Lock();
    BTN3ABalancedIlluminationMax.Lock();
    BTN3ABalancedIlluminationMin.Lock();
    BTN3BBalancedIlluminationMax.Lock();
    BTN3BBalancedIlluminationMin.Lock();
    BTN4ABalancedIlluminationMax.Lock();
    BTN4ABalancedIlluminationMin.Lock();
    BTN4BBalancedIlluminationMax.Lock();
    BTN4BBalancedIlluminationMin.Lock();
    BTN5ABalancedIlluminationMax.Lock();
    BTN5ABalancedIlluminationMin.Lock();
    BTN5BBalancedIlluminationMax.Lock();
    BTN5BBalancedIlluminationMin.Lock();
    BTN6ABalancedIlluminationMax.Lock();
    BTN6ABalancedIlluminationMin.Lock();
    BTN6BBalancedIlluminationMax.Lock();
    BTN6BBalancedIlluminationMin.Lock();
    BTN7ABalancedIlluminationMax.Lock();
    BTN7ABalancedIlluminationMin.Lock();
    BTN7BBalancedIlluminationMax.Lock();
    BTN7BBalancedIlluminationMin.Lock();
    BTN8ABalancedIlluminationMax.Lock();
    BTN8ABalancedIlluminationMin.Lock();
    BTN8BBalancedIlluminationMax.Lock();
    BTN8BBalancedIlluminationMin.Lock();

    LAMP1ABalancedIlluminationMax.Lock();
    LAMP1ABalancedIlluminationMin.Lock();
    LAMP1BBalancedIlluminationMax.Lock();
    LAMP1BBalancedIlluminationMin.Lock();
    LAMP3ABalancedIlluminationMax.Lock();
    LAMP3ABalancedIlluminationMin.Lock();
    LAMP3BBalancedIlluminationMax.Lock();
    LAMP3BBalancedIlluminationMin.Lock();
    LAMP4ABalancedIlluminationMax.Lock();
    LAMP4ABalancedIlluminationMin.Lock();
    LAMP4BBalancedIlluminationMax.Lock();
    LAMP4BBalancedIlluminationMin.Lock();
}
