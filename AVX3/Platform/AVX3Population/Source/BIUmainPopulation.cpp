/// Class providing access to population data for the BIUmain device.
/// The data is read from the BIUmainEnvironmentHardwareTable
///
/// @file   BIUmainPopulation.cpp
/// @date   05/08/2016
///

// Includes
#include "AVX3Population/BIUmainPopulation.h"

#include "HJMemoryStructures/EnvironmentHardwareTable.h"
#include "HamRTime/Diagnostics/Debug.h"


using namespace HamJet::Characteristics::Population;
using namespace HamJet::Structures::AVX3MemoryStructures;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types::HJTypes;

// Local data

SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> BIUmainPopulation::MON48VRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> BIUmainPopulation::MON48VRLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> BIUmainPopulation::MON5VRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> BIUmainPopulation::MON5VRLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> BIUmainPopulation::MON5VEXTRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> BIUmainPopulation::MON5VEXTRLow;

ErrorNo BIUmainPopulation::Status = ErrorNotInitialised;
const HamJet::Structures::AVX3MemoryStructures::BIUmainEnvironmentHardwareTable *BIUmainPopulation::_pbiumainEnvironmentHardwareTable = nullptr;

// Local functions
void BIUmainPopulation::Init()
{
    _pbiumainEnvironmentHardwareTable = BIUmainEnvironmentHardwareTable::Get();

    if (_pbiumainEnvironmentHardwareTable == nullptr || !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidData(&_pbiumainEnvironmentHardwareTable->Header))
    {
        _DEBUG_ASSERT_(false);
        // Invalid hardware table.
        Status = ErrorInvalid;
    }
    else if (!HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidFormat(&_pbiumainEnvironmentHardwareTable->Header, BIUmainEnvironmentHardwareTable::FormatMajor))
    {
        _DEBUG_ASSERT_(false);
        // Invalid format.
        Status = ErrorVersion;
    }
    else if (_pbiumainEnvironmentHardwareTable->Header.Format.Minor < BIUmainEnvironmentHardwareTable::FormatMinor)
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

void BIUmainPopulation::UpdateFrom1v0()
{
    MON48VRHigh = _pbiumainEnvironmentHardwareTable->MON48VRHigh;
    MON48VRLow = _pbiumainEnvironmentHardwareTable->MON48VRLow;
    MON5VRHigh = _pbiumainEnvironmentHardwareTable->MON5VRHigh;
    MON5VRLow = _pbiumainEnvironmentHardwareTable->MON5VRLow;
    MON5VEXTRHigh = _pbiumainEnvironmentHardwareTable->MON5VEXTRHigh;
    MON5VEXTRLow = _pbiumainEnvironmentHardwareTable->MON5VEXTRLow;
}

void BIUmainPopulation::UpdateExtendedFrom1v1()
{
    // No additional population fields in 1.1
}

void BIUmainPopulation::UpdateExtendedFrom1v2()
{
    // No additional population fields in 1.2
}


void BIUmainPopulation::LockInterface()
{
    MON48VRHigh.Lock();
    MON48VRLow.Lock();
    MON5VRHigh.Lock();
    MON5VRLow.Lock();
    MON5VEXTRHigh.Lock();
    MON5VEXTRLow.Lock();
}