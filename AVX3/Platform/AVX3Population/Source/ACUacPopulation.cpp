/// Class providing access to population data for the ACUac device.
/// The data is read from the ACUacEnvironmentHardwareTable
///
/// @file   ACUacPopulation.cpp
/// @date   08/01/2018
///

// Includes
#include "AVX3Population/ACUacPopulation.h"

#include "HJMemoryStructures/EnvironmentHardwareTable.h"
#include "HamRTime/Diagnostics/Debug.h"


using namespace HamJet::Characteristics::Population;
using namespace HamJet::Structures::AVX3MemoryStructures;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types::HJTypes;

// Local data
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> ACUacPopulation::MON48VCRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> ACUacPopulation::MON48VCRLow;

SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> ACUacPopulation::MON5VCRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> ACUacPopulation::MON5VCRLow;

SmartType<ResistanceHigh::BaseT, ResistanceHigh::NotFitted> ACUacPopulation::MON5VMRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::NotFitted> ACUacPopulation::MON5VMRLow;

SmartType<ResistanceSuperLow::BaseT, ResistanceSuperLow::Error> ACUacPopulation::MONNMEA2K12VN2RShunt;

SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> ACUacPopulation::MONNMEA2K12VNRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> ACUacPopulation::MONNMEA2K12VNRLow;

SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> ACUacPopulation::MONNMEA2K5VNRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> ACUacPopulation::MONNMEA2K5VNRLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> ACUacPopulation::MONNMEA2K5VNRInput;

SmartType<ResistanceSuperLow::BaseT, ResistanceSuperLow::Error> ACUacPopulation::MONSER12VS2RShunt;

SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> ACUacPopulation::MONSER12VSRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> ACUacPopulation::MONSER12VSRLow;

SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> ACUacPopulation::MONSER5VSRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> ACUacPopulation::MONSER5VSRLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> ACUacPopulation::MONSER5VSRInput;

SmartType<bool, false> ACUacPopulation::CHIMUFitted;
SmartType<bool, false> ACUacPopulation::XSENSFitted;
SmartType<bool, false> ACUacPopulation::INVENSENSE1Version1Fitted;
SmartType<bool, false> ACUacPopulation::INVENSENSE2Version1Fitted;
SmartType<bool, false> ACUacPopulation::INVENSENSE1Version2Fitted;
SmartType<bool, false> ACUacPopulation::INVENSENSE2Version2Fitted;

ErrorNo ACUacPopulation::Status = ErrorNotInitialised;

const HamJet::Structures::AVX3MemoryStructures::ACUacEnvironmentHardwareTable* ACUacPopulation::_pacuacEnvironmentHardwareTable = nullptr;

// Local functions
void ACUacPopulation::Init()
{
    _pacuacEnvironmentHardwareTable = ACUacEnvironmentHardwareTable::Get();

    if (_pacuacEnvironmentHardwareTable == nullptr || !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidData(&_pacuacEnvironmentHardwareTable->Header))
    {
        _DEBUG_ASSERT_(false);
        // Invalid hardware table.
        Status = ErrorInvalid;
    }
    else if (!HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidFormat(&_pacuacEnvironmentHardwareTable->Header, ACUacEnvironmentHardwareTable::FormatMajor))
    {
        _DEBUG_ASSERT_(false);
        // Invalid format.
        Status = ErrorVersion;
    }
    else if ( _pacuacEnvironmentHardwareTable->Header.Format.Minor < ACUacEnvironmentHardwareTable::FormatMinor )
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
        if (_pacuacEnvironmentHardwareTable->Header.Format.Major == 1)
        {
            UpdateFrom1v0();

            if (_pacuacEnvironmentHardwareTable->Header.Format.Minor >= 1)
            {
                UpdateExtendedFrom1v1();
            }
            if ( _pacuacEnvironmentHardwareTable->Header.Format.Minor >= 2 )
            {
                UpdateExtendedFrom1v2();
            }
            if ( _pacuacEnvironmentHardwareTable->Header.Format.Minor >= 3 )
            {
                UpdateExtendedFrom1v3();
            }
        }
    }

    // Lock down the entire interface, defaulted or updated.
    LockInterface();
}

void ACUacPopulation::UpdateFrom1v0()
{
    MON48VCRHigh = _pacuacEnvironmentHardwareTable->MON48VCRHigh;
    MON48VCRLow = _pacuacEnvironmentHardwareTable->MON48VCRLow;

    MON5VCRHigh = _pacuacEnvironmentHardwareTable->MON5VCRHigh;
    MON5VCRLow = _pacuacEnvironmentHardwareTable->MON5VCRLow;

    MONNMEA2K12VN2RShunt = _pacuacEnvironmentHardwareTable->MONNMEA2K12VN2RShunt;

    MONNMEA2K12VNRHigh = _pacuacEnvironmentHardwareTable->MONNMEA2K12VNRHigh;
    MONNMEA2K12VNRLow = _pacuacEnvironmentHardwareTable->MONNMEA2K12VNRLow;

    MONNMEA2K5VNRHigh = _pacuacEnvironmentHardwareTable->MONNMEA2K5VNRHigh;
    MONNMEA2K5VNRLow = _pacuacEnvironmentHardwareTable->MONNMEA2K5VNRLow;
    MONNMEA2K5VNRInput = _pacuacEnvironmentHardwareTable->MONNMEA2K5VNRInput;

    MONSER12VS2RShunt = _pacuacEnvironmentHardwareTable->MONSER12VS2RShunt;

    MONSER12VSRHigh = _pacuacEnvironmentHardwareTable->MONSER12VSRHigh;
    MONSER12VSRLow = _pacuacEnvironmentHardwareTable->MONSER12VSRLow;

    MONSER5VSRHigh = _pacuacEnvironmentHardwareTable->MONSER5VSRHigh;
    MONSER5VSRLow = _pacuacEnvironmentHardwareTable->MONSER5VSRLow;
    MONSER5VSRInput = _pacuacEnvironmentHardwareTable->MONSER5VSRInput;

    CHIMUFitted = _pacuacEnvironmentHardwareTable->CHIMUFitted;

    XSENSFitted = _pacuacEnvironmentHardwareTable->XSENSFitted;

    INVENSENSE1Version1Fitted = _pacuacEnvironmentHardwareTable->INVENSENSE1Fitted;

    INVENSENSE2Version1Fitted = _pacuacEnvironmentHardwareTable->INVENSENSE2Fitted;
}

void ACUacPopulation::UpdateExtendedFrom1v1()
{
    // No additional population fields in 1.1
}

void ACUacPopulation::UpdateExtendedFrom1v2()
{
    MON5VMRHigh = _pacuacEnvironmentHardwareTable->MON5VMRHigh;
    MON5VMRLow = _pacuacEnvironmentHardwareTable->MON5VMRLow;
}

void ACUacPopulation::UpdateExtendedFrom1v3()
{
    // Sanity check: Cannot have Version1 and Version2 Fitted
    if ( ( _pacuacEnvironmentHardwareTable->INVENSENSE1Fitted &&
           _pacuacEnvironmentHardwareTable->INVENSENSE1Version2Fitted ) ||
         ( _pacuacEnvironmentHardwareTable->INVENSENSE2Fitted &&
           _pacuacEnvironmentHardwareTable->INVENSENSE2Version2Fitted ) )
    {
        // Leave the 1.3 Extensions as their defaults.
        // ErrorInvalid will be picked up by the FaultMonitor and it will run as if using a 1.2 HWTable.
        Status = ErrorNo::ErrorInvalid;
    }
    else
    {
        INVENSENSE1Version2Fitted = _pacuacEnvironmentHardwareTable->INVENSENSE1Version2Fitted;
        INVENSENSE2Version2Fitted = _pacuacEnvironmentHardwareTable->INVENSENSE2Version2Fitted;
    }
}

void ACUacPopulation::LockInterface()
{
    MON48VCRHigh.Lock();
    MON48VCRLow.Lock();

    MON5VCRHigh.Lock();
    MON5VCRLow.Lock();

    MON5VMRHigh.Lock();
    MON5VMRLow.Lock();

    MONNMEA2K12VN2RShunt.Lock();

    MONNMEA2K12VNRHigh.Lock();
    MONNMEA2K12VNRLow.Lock();

    MONNMEA2K5VNRHigh.Lock();
    MONNMEA2K5VNRLow.Lock();
    MONNMEA2K5VNRInput.Lock();

    MONSER12VS2RShunt.Lock();

    MONSER12VSRHigh.Lock();
    MONSER12VSRLow.Lock();

    MONSER5VSRHigh.Lock();
    MONSER5VSRLow.Lock();
    MONSER5VSRInput.Lock();

    CHIMUFitted.Lock();

    XSENSFitted.Lock();

    INVENSENSE1Version1Fitted.Lock();
    INVENSENSE2Version1Fitted.Lock();

    INVENSENSE1Version2Fitted.Lock();
    INVENSENSE2Version2Fitted.Lock();
}
