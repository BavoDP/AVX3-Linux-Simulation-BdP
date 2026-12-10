/// Class providing access to population data for the ACUmain device.
/// The data is read from the ACUmainEnvironmentHardwareTable
///
/// @file   ACUmainPopulation.cpp
/// @date   08/01/2018
///

// Includes
#include "AVX3Population/ACUmainPopulation.h"

#include "HJMemoryStructures/EnvironmentHardwareTable.h"
#include "HamRTime/Diagnostics/Debug.h"


using namespace HamJet::Characteristics::Population;
using namespace HamJet::Structures::AVX3MemoryStructures;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types::HJTypes;

// Local data
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> ACUmainPopulation::MON48VRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> ACUmainPopulation::MON48VRLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> ACUmainPopulation::MON5VRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> ACUmainPopulation::MON5VRLow;

ErrorNo ACUmainPopulation::Status = ErrorNotInitialised;

const HamJet::Structures::AVX3MemoryStructures::ACUmainEnvironmentHardwareTable* ACUmainPopulation::_pacumainEnvironmentHardwareTable = nullptr;

// Local functions
void ACUmainPopulation::Init()
{
    _pacumainEnvironmentHardwareTable = ACUmainEnvironmentHardwareTable::Get();

    // This check is here because of build configuration in Unit Tests.
    // Unit Tests have -Werror=type-limits which causes an error if you
    // have a conditional that a value is less than of a static const
    // which has been set to 0;
    // i.e. if (precord->Header.Format.Minor < ACUmainEnvironmentHardwareTable::FormatMinor)
    // Once ACUmainEnvironmentHardwareTable::FormatMinor is no longer 0, this is a reminder
    // that the format check needs to be updated.
    static_assert(ACUmainEnvironmentHardwareTable::FormatMinor == 0, "ACUmainEnvironmentHardwareTable validation requires updating");

    if (_pacumainEnvironmentHardwareTable == nullptr || !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidData(&_pacumainEnvironmentHardwareTable->Header))
    {
        _DEBUG_ASSERT_(false);
        // Invalid hardware table.
        Status = ErrorInvalid;
    }
    else if (!HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidFormat(&_pacumainEnvironmentHardwareTable->Header, ACUmainEnvironmentHardwareTable::FormatMajor))
    {
        _DEBUG_ASSERT_(false);
        // Invalid format.
        Status = ErrorVersion;
    }
    else
    {
        /// Everything is OK
        Status = ErrorOK;
    }

    // Update the population fields as necessary
    if ((Status == ErrorOK) || (Status == ErrorTruncated))
    {
        if (_pacumainEnvironmentHardwareTable->Header.Format.Major == 1)
        {
            UpdateFrom1v0();
        }
    }

    // Lock down the entire interface, defaulted or updated.
    LockInterface();
}

void ACUmainPopulation::UpdateFrom1v0()
{
    MON48VRHigh = _pacumainEnvironmentHardwareTable->MON48VRHigh;
    MON48VRLow = _pacumainEnvironmentHardwareTable->MON48VRLow;
    MON5VRHigh = _pacumainEnvironmentHardwareTable->MON5VRHigh;
    MON5VRLow = _pacumainEnvironmentHardwareTable->MON5VRLow;
}

void ACUmainPopulation::LockInterface()
{
    MON48VRHigh.Lock();
    MON48VRLow.Lock();
    MON5VRHigh.Lock();
    MON5VRLow.Lock();
}