/// Class providing access to population data for the CIU main device.
/// The data is read from the CIUmainEnvironmentHardwareTable
///
/// @file   CIUmainPopulation.cpp
/// @date   23/06/2016
///

// Includes
#include "AVX3Population/CIUmainPopulation.h"

#include "HJMemoryStructures/EnvironmentHardwareTable.h"
#include "HamRTime/Diagnostics/Debug.h"


using namespace HamJet::Characteristics::Population;
using namespace HamJet::Structures::AVX3MemoryStructures;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types::HJTypes;

// Local data

SmartType<bool, false> CIUmainPopulation::MLX1Fitted;
SmartType<bool, false> CIUmainPopulation::MLX2Fitted;
SmartType<bool, false> CIUmainPopulation::BTN1Fitted;
SmartType<bool, false> CIUmainPopulation::BTN2Fitted;
SmartType<bool, false> CIUmainPopulation::BTN3Fitted;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> CIUmainPopulation::MON48VRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> CIUmainPopulation::MON48VRLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> CIUmainPopulation::MON5VRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> CIUmainPopulation::MON5VRLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> CIUmainPopulation::MON5VSRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> CIUmainPopulation::MON5VSRLow;
SmartType<bool, false> CIUmainPopulation::LEDDriverFitted;
SmartType<bool, false> CIUmainPopulation::MuxFitted;

ErrorNo CIUmainPopulation::Status = ErrorNotInitialised;

const HamJet::Structures::AVX3MemoryStructures::CIUmainEnvironmentHardwareTable *CIUmainPopulation::_pciumainEnvironmentHardwareTable = nullptr;

// Local functions
void CIUmainPopulation::Init()
{
    _pciumainEnvironmentHardwareTable = CIUmainEnvironmentHardwareTable::Get();

    if (_pciumainEnvironmentHardwareTable == nullptr || !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidData(&_pciumainEnvironmentHardwareTable->Header))
    {
        _DEBUG_ASSERT_(false);
        // Invalid hardware table.
        Status = ErrorInvalid;
    }
    else if (!HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidFormat(&_pciumainEnvironmentHardwareTable->Header, CIUmainEnvironmentHardwareTable::FormatMajor))
    {
        _DEBUG_ASSERT_(false);
        // Invalid format.
        Status = ErrorVersion;
    }
    else if (_pciumainEnvironmentHardwareTable->Header.Format.Minor < CIUmainEnvironmentHardwareTable::FormatMinor)
    {
        // Some fields are OK. Keep defaults for all others
        Status = ErrorTruncated;
    }
    else
    {
        /// Everything is OK
        Status = ErrorOK;
    }

    // Update the population fields as necessary
    if ((Status == ErrorOK) || (Status == ErrorTruncated))
    {
        if (_pciumainEnvironmentHardwareTable->Header.Format.Major == 1)
        {
            UpdateFrom1v0();

            if (_pciumainEnvironmentHardwareTable->Header.Format.Minor >= 1)
            {
                UpdateExtendedFrom1v1();
            }
        }
    }

    // Lock down the entire interface, defaulted or updated.
    LockInterface();
}

void CIUmainPopulation::UpdateFrom1v0()
{
    MLX1Fitted = _pciumainEnvironmentHardwareTable->MLX1Fitted;
    MLX2Fitted = _pciumainEnvironmentHardwareTable->MLX2Fitted;

    BTN1Fitted = _pciumainEnvironmentHardwareTable->BTN1Fitted;
    BTN2Fitted = _pciumainEnvironmentHardwareTable->BTN2Fitted;
    BTN3Fitted = _pciumainEnvironmentHardwareTable->BTN3Fitted;

    MON48VRHigh = _pciumainEnvironmentHardwareTable->MON48VRHigh;
    MON48VRLow = _pciumainEnvironmentHardwareTable->MON48VRLow;
    MON5VRHigh = _pciumainEnvironmentHardwareTable->MON5VRHigh;
    MON5VRLow = _pciumainEnvironmentHardwareTable->MON5VRLow;
    MON5VSRHigh = _pciumainEnvironmentHardwareTable->MON5VSRHigh;
    MON5VSRLow = _pciumainEnvironmentHardwareTable->MON5VSRLow;

    LEDDriverFitted = _pciumainEnvironmentHardwareTable->LEDDriverFitted;
    // PENDING - The v1.0 hardware table doesn't include a population option for Mux fitted.
    // Currently the Mux is only used for access to the LEDDriver, so units with an LEDDriver
    // always have a Mux, and those without one don't. We may wish to add MuxFitted to the
    // hardware table in the future.
    MuxFitted = _pciumainEnvironmentHardwareTable->LEDDriverFitted;
}

void CIUmainPopulation::UpdateExtendedFrom1v1()
{
    // No additional population fields in 1.1
}

void CIUmainPopulation::LockInterface()
{
    MLX1Fitted.Lock();
    MLX2Fitted.Lock();

    BTN1Fitted.Lock();
    BTN2Fitted.Lock();
    BTN3Fitted.Lock();

    MON48VRHigh.Lock();
    MON48VRLow.Lock();
    MON5VRHigh.Lock();
    MON5VRLow.Lock();
    MON5VSRHigh.Lock();
    MON5VSRLow.Lock();

    LEDDriverFitted.Lock();
    MuxFitted.Lock();
}