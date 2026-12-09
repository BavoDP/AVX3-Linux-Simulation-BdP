/// Class providing access to population data for the LCUmain device.
/// The data is read from the LCUmainEnvironmentHardwareTable.
///

// Includes
#include "AVX3Population/LCUmainPopulation.h"
#include "HJMemoryStructures/EnvironmentHardwareTable.h"
#include "HamRTime/Diagnostics/Debug.h"

using namespace HamJet::Characteristics::Population;
using namespace HamJet::Structures::AVX3MemoryStructures;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types::HJTypes;


// Local data
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> LCUmainPopulation::MON24VRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> LCUmainPopulation::MON24VRLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> LCUmainPopulation::MONBKLIGHTRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> LCUmainPopulation::MONBKLIGHTRLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> LCUmainPopulation::MON5VRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> LCUmainPopulation::MON5VRLow;

SmartType<uint16_t, 320> LCUmainPopulation::LCDWidth;
SmartType<uint16_t, 240> LCUmainPopulation::LCDHeight;
SmartType<uint16_t, 408> LCUmainPopulation::LCDHCycle;
SmartType<uint16_t,  70> LCUmainPopulation::LCDHOffset;
SmartType<uint16_t,   0> LCUmainPopulation::LCDHSync0;
SmartType<uint16_t,   1> LCUmainPopulation::LCDHSync1;
SmartType<uint16_t, 263> LCUmainPopulation::LCDVCycle;
SmartType<uint16_t,  13> LCUmainPopulation::LCDVOffset;
SmartType<uint16_t,   0> LCUmainPopulation::LCDVSync0;
SmartType<uint16_t,   1> LCUmainPopulation::LCDVSync1;
SmartType<uint8_t ,   0> LCUmainPopulation::LCDRGBSwizzle;
SmartType<uint8_t ,   9> LCUmainPopulation::LCDPixelClockDivider;
SmartType<uint8_t ,   0> LCUmainPopulation::LCDPixelClockPolarity;
SmartType<uint16_t, 150> LCUmainPopulation::LCDBacklightOnDelay;

ErrorNo LCUmainPopulation::Status = ErrorNotInitialised;
const HamJet::Structures::AVX3MemoryStructures::LCUmainEnvironmentHardwareTable* LCUmainPopulation::_plcumainEnvironmentHardwareTable = nullptr;


// Local functions
void LCUmainPopulation::Init()
{
    _plcumainEnvironmentHardwareTable = LCUmainEnvironmentHardwareTable::Get();

    if ( _plcumainEnvironmentHardwareTable == nullptr || !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidData( &_plcumainEnvironmentHardwareTable->Header ) )
    {
        _DEBUG_ASSERT_( false );
        // Invalid hardware table.
        Status = ErrorInvalid;
    }
    else if ( !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidFormat( &_plcumainEnvironmentHardwareTable->Header, LCUmainEnvironmentHardwareTable::FormatMajor ) )
    {
        _DEBUG_ASSERT_( false );
        // Invalid format.
        Status = ErrorVersion;
    }
    else if ( _plcumainEnvironmentHardwareTable->Header.Format.Minor < LCUmainEnvironmentHardwareTable::FormatMinor )
    {
        // Some fields are OK. Keep defaults for all others.
        Status = ErrorTruncated;
    }
    else
    {
        // Everything is OK
        Status = ErrorOK;
    }

    // Update the population fields as necessary
    if ( (Status == ErrorOK) || (Status == ErrorTruncated) )
    {
        if ( _plcumainEnvironmentHardwareTable->Header.Format.Major == 1 )
        {
            UpdateFrom1v0();

            if (_plcumainEnvironmentHardwareTable->Header.Format.Minor >= 1)
            {
                UpdateExtendedFrom1v1();
            }
        }
    }

    // Lock down the entire interface
    LockInterface();
}

void LCUmainPopulation::UpdateFrom1v0()
{
    MON24VRHigh = _plcumainEnvironmentHardwareTable->MON24VRHigh;
    MON24VRLow = _plcumainEnvironmentHardwareTable->MON24VRLow;
    MONBKLIGHTRHigh = _plcumainEnvironmentHardwareTable->MONBKLIGHTRHigh;
    MONBKLIGHTRLow = _plcumainEnvironmentHardwareTable->MONBKLIGHTRLow;
    MON5VRHigh = _plcumainEnvironmentHardwareTable->MON5VRHigh;
    MON5VRLow = _plcumainEnvironmentHardwareTable->MON5VRLow;
}

void LCUmainPopulation::UpdateExtendedFrom1v1()
{
    LCDWidth = _plcumainEnvironmentHardwareTable->LCDWidth;
    LCDHeight = _plcumainEnvironmentHardwareTable->LCDHeight;
    LCDHCycle = _plcumainEnvironmentHardwareTable->LCDHCycle;
    LCDHOffset = _plcumainEnvironmentHardwareTable->LCDHOffset;
    LCDHSync0 = _plcumainEnvironmentHardwareTable->LCDHSync0;
    LCDHSync1 = _plcumainEnvironmentHardwareTable->LCDHSync1;
    LCDVCycle = _plcumainEnvironmentHardwareTable->LCDVCycle;
    LCDVOffset = _plcumainEnvironmentHardwareTable->LCDVOffset;
    LCDVSync0 = _plcumainEnvironmentHardwareTable->LCDVSync0;
    LCDVSync1 = _plcumainEnvironmentHardwareTable->LCDVSync1;
    LCDRGBSwizzle = _plcumainEnvironmentHardwareTable->LCDRGBSwizzle;
    LCDPixelClockDivider = _plcumainEnvironmentHardwareTable->LCDPixelClockDivider;
    LCDPixelClockPolarity = _plcumainEnvironmentHardwareTable->LCDPixelClockPolarity;
    LCDBacklightOnDelay = _plcumainEnvironmentHardwareTable->LCDBacklightOnDelay;
}


void LCUmainPopulation::LockInterface()
{
    MON24VRHigh.Lock();
    MON24VRLow.Lock();
    MONBKLIGHTRHigh.Lock();
    MONBKLIGHTRLow.Lock();
    MON5VRHigh.Lock();
    MON5VRLow.Lock();

    LCDWidth.Lock();
    LCDHeight.Lock();
    LCDHCycle.Lock();
    LCDHOffset.Lock();
    LCDHSync0.Lock();
    LCDHSync1.Lock();
    LCDVCycle.Lock();
    LCDVOffset.Lock();
    LCDVSync0.Lock();
    LCDVSync1.Lock();
    LCDRGBSwizzle.Lock();
    LCDPixelClockDivider.Lock();
    LCDPixelClockPolarity.Lock();
    LCDBacklightOnDelay.Lock();
}
