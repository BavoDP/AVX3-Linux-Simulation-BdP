/// Class providing access to population data for the VCUmain device.
/// The data is read from the VCUmainEnvironmentHardwareTable
///
/// @file   VCUmainPopulation.cpp
/// @date   03/10/2016
///

// Includes
#include "AVX3Population/VCUmainPopulation.h"

#include "HJMemoryStructures/EnvironmentHardwareTable.h"
#include "HamRTime/Diagnostics/Debug.h"

using namespace HamJet::Characteristics::Population;
using namespace HamJet::Structures::AVX3MemoryStructures;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types::HJTypes;


// Local data
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> VCUmainPopulation::MON48VRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> VCUmainPopulation::MON48VRLow;

SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> VCUmainPopulation::MON5VRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> VCUmainPopulation::MON5VRLow;

SmartType<ResistanceSuperLow::BaseT, ResistanceSuperLow::Error> VCUmainPopulation::MONSTN48VRShunt;

SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> VCUmainPopulation::MONSTN5VRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> VCUmainPopulation::MONSTN5VRLow;
SmartType<ResistanceSuperLow::BaseT, ResistanceSuperLow::Error> VCUmainPopulation::MONSTN5VRShunt;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> VCUmainPopulation::MONSTN5VRInput;

SmartType<ResistanceSuperLow::BaseT, ResistanceSuperLow::Error> VCUmainPopulation::MONEXT48VRShunt;

SmartType<bool, false> VCUmainPopulation::INVENSENSEVersion1Fitted;
SmartType<bool, false> VCUmainPopulation::INVENSENSEVersion2Fitted;

ErrorNo VCUmainPopulation::Status = ErrorNotInitialised;
const HamJet::Structures::AVX3MemoryStructures::VCUmainEnvironmentHardwareTable* VCUmainPopulation::_pvcumainEnvironmentHardwareTable = nullptr;


// Local functions
void VCUmainPopulation::Init()
{
    _pvcumainEnvironmentHardwareTable = VCUmainEnvironmentHardwareTable::Get();

    if (_pvcumainEnvironmentHardwareTable == nullptr || !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidData(&_pvcumainEnvironmentHardwareTable->Header))
    {
        _DEBUG_ASSERT_(false);
        // Invalid hardware table.
        Status = ErrorInvalid;
    }
    else if (!HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidFormat(&_pvcumainEnvironmentHardwareTable->Header, VCUmainEnvironmentHardwareTable::FormatMajor))
    {
        _DEBUG_ASSERT_(false);
        // Invalid format.
        Status = ErrorVersion;
    }
    else if ( _pvcumainEnvironmentHardwareTable->Header.Format.Minor < VCUmainEnvironmentHardwareTable::FormatMinor )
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
    if ( (Status == ErrorOK) || (Status == ErrorTruncated) )
    {
        if ( _pvcumainEnvironmentHardwareTable->Header.Format.Major == 1 )
        {
            UpdateFrom1v0();

            if ( _pvcumainEnvironmentHardwareTable->Header.Format.Minor >= 1 )
            {
                UpdateExtendedFrom1v1();
            }
            else
            {
                Default1v1Extensions();
            }
        }
    }

    // Lock down the entire interface, defaulted or updated.
    LockInterface();
}

void VCUmainPopulation::UpdateFrom1v0()
{
    MON48VRHigh = _pvcumainEnvironmentHardwareTable->MON48VRHigh;
    MON48VRLow = _pvcumainEnvironmentHardwareTable->MON48VRLow;

    MON5VRHigh = _pvcumainEnvironmentHardwareTable->MON5VRHigh;
    MON5VRLow = _pvcumainEnvironmentHardwareTable->MON5VRLow;

    MONSTN48VRShunt = _pvcumainEnvironmentHardwareTable->MONSTN48VRShunt;

    MONSTN5VRHigh = _pvcumainEnvironmentHardwareTable->MONSTN5VRHigh;
    MONSTN5VRLow = _pvcumainEnvironmentHardwareTable->MONSTN5VRLow;
    MONSTN5VRShunt = _pvcumainEnvironmentHardwareTable->MONSTN5VRShunt;

    // IMPORTANT: Default value is the only value currently supported.
    // 200000 Ohm
    MONSTN5VRInput = 20000;

    MONEXT48VRShunt = _pvcumainEnvironmentHardwareTable->MONEXT48VRShunt;
}

void VCUmainPopulation::UpdateExtendedFrom1v1()
{
    // Sanity check: Cannot have Version1 and Version2 Fitted
    if ( _pvcumainEnvironmentHardwareTable->INVENSENSEVersion1Fitted &&
         _pvcumainEnvironmentHardwareTable->INVENSENSEVersion2Fitted )
    {
        // Leave the 1.1 Extensions as their defaults.
        // ErrorInvalid will be picked up by the FaultMonitor and it will run as if using a 1.0 HWTable.
        Status = ErrorNo::ErrorInvalid;
    }
    else
    {
        INVENSENSEVersion1Fitted = _pvcumainEnvironmentHardwareTable->INVENSENSEVersion1Fitted;
        INVENSENSEVersion2Fitted = _pvcumainEnvironmentHardwareTable->INVENSENSEVersion2Fitted;
    }
}

void VCUmainPopulation::Default1v1Extensions()
{
    // All VCUs before 1.1 do have Version1 Invensense VRUs fitted, they just didn't know it yet.
    INVENSENSEVersion1Fitted = true;
    INVENSENSEVersion2Fitted.Default();
}

void VCUmainPopulation::LockInterface()
{
    MON48VRHigh.Lock();
    MON48VRLow.Lock();

    MON5VRHigh.Lock();
    MON5VRLow.Lock();

    MONSTN48VRShunt.Lock();

    MONSTN5VRHigh.Lock();
    MONSTN5VRLow.Lock();
    MONSTN5VRShunt.Lock();
    MONSTN5VRInput.Lock();

    MONEXT48VRShunt.Lock();

    INVENSENSEVersion1Fitted.Lock();
    INVENSENSEVersion2Fitted.Lock();
}
