/// Class providing access to population data for the NTU main device.
/// The data is read from the SDUmainEnvironmentHardwareTable
///
/// @file   SDUmainPopulation.cpp
/// @date   25/11/2016
///

// Includes
#include "AVX3Population/SDUmainPopulation.h"

#include "HJMemoryStructures/EnvironmentHardwareTable.h"
#include "HamRTime/Diagnostics/Debug.h"


using namespace HamJet::Characteristics::Population;
using namespace HamJet::Structures::AVX3MemoryStructures;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types::HJTypes;

// Local data

SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> SDUmainPopulation::MON48VRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> SDUmainPopulation::MON48VRLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> SDUmainPopulation::MON5VRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> SDUmainPopulation::MON5VRLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> SDUmainPopulation::MON5VSRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> SDUmainPopulation::MON5VSRLow;
SmartType<ResistanceVeryLow::BaseT, ResistanceVeryLow::Error> SDUmainPopulation::BEEPIRShunt;

ErrorNo SDUmainPopulation::Status = ErrorNotInitialised;

const HamJet::Structures::AVX3MemoryStructures::SDUmainEnvironmentHardwareTable *SDUmainPopulation::_psdumainEnvironmentHardwareTable = nullptr;

// Local functions
void SDUmainPopulation::Init()
{
    _psdumainEnvironmentHardwareTable = SDUmainEnvironmentHardwareTable::Get();

    if (_psdumainEnvironmentHardwareTable == nullptr || !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidData(&_psdumainEnvironmentHardwareTable->Header))
    {
        _DEBUG_ASSERT_(false);
        // Invalid hardware table.
        Status = ErrorInvalid;
    }
    else if (!HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidFormat(&_psdumainEnvironmentHardwareTable->Header, SDUmainEnvironmentHardwareTable::FormatMajor))
    {
        _DEBUG_ASSERT_(false);
        // Invalid format.
        Status = ErrorVersion;
    }
    else if (_psdumainEnvironmentHardwareTable->Header.Format.Minor < SDUmainEnvironmentHardwareTable::FormatMinor)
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
        if (_psdumainEnvironmentHardwareTable->Header.Format.Major == 1)
        {
            UpdateFrom1v0();

            if (_psdumainEnvironmentHardwareTable->Header.Format.Minor >= 1)
            {
                UpdateExtendedFrom1v1();
            }
        }
    }

    // Lock down the entire interface, defaulted or updated.
    LockInterface();
}

void SDUmainPopulation::UpdateFrom1v0()
{
    MON48VRHigh = _psdumainEnvironmentHardwareTable->MON48VRHigh;
    MON48VRLow = _psdumainEnvironmentHardwareTable->MON48VRLow;
    MON5VRHigh = _psdumainEnvironmentHardwareTable->MON5VRHigh;
    MON5VRLow = _psdumainEnvironmentHardwareTable->MON5VRLow;
    MON5VSRHigh = _psdumainEnvironmentHardwareTable->MON5VSRHigh;
    MON5VSRLow = _psdumainEnvironmentHardwareTable->MON5VSRLow;
    BEEPIRShunt = _psdumainEnvironmentHardwareTable->BEEPIRShunt;
}

void SDUmainPopulation::UpdateExtendedFrom1v1()
{
    // No additional population fields in 1.1
}

void SDUmainPopulation::LockInterface()
{
    MON48VRHigh.Lock();
    MON48VRLow.Lock();
    MON5VRHigh.Lock();
    MON5VRLow.Lock();
    MON5VSRHigh.Lock();
    MON5VSRLow.Lock();
    BEEPIRShunt.Lock();
}