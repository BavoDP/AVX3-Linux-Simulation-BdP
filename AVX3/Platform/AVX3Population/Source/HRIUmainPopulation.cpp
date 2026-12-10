/// Class providing access to population data for the HRIU main device.
/// The data is read from the HRIUmainEnvironmentHardwareTable
///

// Includes
#include "AVX3Population/HRIUmainPopulation.h"

#include "HJMemoryStructures/EnvironmentHardwareTable.h"
#include "HamRTime/Diagnostics/Debug.h"

using namespace HamJet::Characteristics::Population;
using namespace HamJet::Structures::AVX3MemoryStructures;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types::HJTypes;

// Local data
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> HRIUmainPopulation::MON48VRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> HRIUmainPopulation::MON48VRLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> HRIUmainPopulation::MON5VRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> HRIUmainPopulation::MON5VRLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> HRIUmainPopulation::MONVOUTRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> HRIUmainPopulation::MONVOUTRLow;

ErrorNo HRIUmainPopulation::Status = ErrorNotInitialised;

const HamJet::Structures::AVX3MemoryStructures::HRIUmainEnvironmentHardwareTable *HRIUmainPopulation::_phriumainEnvironmentHardwareTable = nullptr;

// Local functions
void HRIUmainPopulation::Init()
{
    _phriumainEnvironmentHardwareTable = HRIUmainEnvironmentHardwareTable::Get();

    // This check is here because of build configuration in Unit Tests.
    // Unit Tests have -Werror=type-limits which causes an error if you
    // have a conditional that a value is less than of a static const
    // which has been set to 0;
    // i.e. if (precord->Header.Format.Minor < HRIUmainEnvironmentHardwareTable::FormatMinor)
    // Once HRIUmainEnvironmentHardwareTable::FormatMinor is no longer 0, this is a reminder
    // that the format check needs to be updated.
    static_assert(HRIUmainEnvironmentHardwareTable::FormatMinor == 0, "HRIUmainEnvironmentHardwareTable validation requires updating");

    if (_phriumainEnvironmentHardwareTable == nullptr || !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidData(&_phriumainEnvironmentHardwareTable->Header))
    {
        _DEBUG_ASSERT_(false);
        // Invalid hardware table.
        Status = ErrorInvalid;
    }
    else if (!HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidFormat(&_phriumainEnvironmentHardwareTable->Header, HRIUmainEnvironmentHardwareTable::FormatMajor))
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
        if (_phriumainEnvironmentHardwareTable->Header.Format.Major == 1)
        {
            UpdateFrom1v0();
        }
    }

    // Lock down the entire interface, defaulted or updated.
    LockInterface();
}

void HRIUmainPopulation::UpdateFrom1v0()
{
    MON48VRHigh = _phriumainEnvironmentHardwareTable->MON48VRHigh;
    MON48VRLow = _phriumainEnvironmentHardwareTable->MON48VRLow;
    MON5VRHigh = _phriumainEnvironmentHardwareTable->MON5VRHigh;
    MON5VRLow = _phriumainEnvironmentHardwareTable->MON5VRLow;
    MONVOUTRHigh = _phriumainEnvironmentHardwareTable->MONVOUTRHigh;
    MONVOUTRLow = _phriumainEnvironmentHardwareTable->MONVOUTRLow;
}

void HRIUmainPopulation::LockInterface()
{
    MON48VRHigh.Lock();
    MON48VRLow.Lock();
    MON5VRHigh.Lock();
    MON5VRLow.Lock();
    MONVOUTRHigh.Lock();
    MONVOUTRLow.Lock();
}