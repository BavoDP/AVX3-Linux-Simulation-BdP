/// Class providing access to population data for the SDUapi device.
/// The data is read from the SDUapiEnvironmentHardwareTable
///
/// @file   SDUapiPopulation.cpp
/// @date   25/11/2016
///

// Includes
#include "AVX3Population/SDUapiPopulation.h"

#include "HJMemoryStructures/EnvironmentHardwareTable.h"
#include "HamRTime/Diagnostics/Debug.h"


using namespace HamJet::Characteristics::Population;
using namespace HamJet::Structures::AVX3MemoryStructures;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types::HJTypes;

// Local data
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> SDUapiPopulation::MON48VCRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> SDUapiPopulation::MON48VCRLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> SDUapiPopulation::MON5VCRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> SDUapiPopulation::MON5VCRLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> SDUapiPopulation::MONp15VIRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> SDUapiPopulation::MONp15VIRLow;
SmartType<Gain::BaseT, Gain::Error> SDUapiPopulation::MONp15VIGain;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> SDUapiPopulation::MONm15VIRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> SDUapiPopulation::MONm15VIRLow;
SmartType<Gain::BaseT, Gain::Error> SDUapiPopulation::MONm15VIGain;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> SDUapiPopulation::VINARHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> SDUapiPopulation::VINARLow;
SmartType<Gain::BaseT, Gain::Error> SDUapiPopulation::VINAGain;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> SDUapiPopulation::VINBRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> SDUapiPopulation::VINBRLow;
SmartType<Gain::BaseT, Gain::Error> SDUapiPopulation::VINBGain;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> SDUapiPopulation::MON3V3IRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> SDUapiPopulation::MON3V3IRLow;
SmartType<Gain::BaseT, Gain::Error> SDUapiPopulation::MON3V3IGain;
ErrorNo SDUapiPopulation::Status = ErrorNotInitialised;
const HamJet::Structures::AVX3MemoryStructures::SDUapiEnvironmentHardwareTable *SDUapiPopulation::_psduapiEnvironmentHardwareTable = nullptr;

// Local functions
void SDUapiPopulation::Init()
{
    _psduapiEnvironmentHardwareTable = SDUapiEnvironmentHardwareTable::Get();

    // This check is here because of build configuration in Unit Tests.
    // Unit Tests have -Werror=type-limits which causes an error if you
    // have a conditional that a value is less than of a static const
    // which has been set to 0;
    // i.e. if (precord->Header.Format.Minor < SDUapiEnvironmentHardwareTable::FormatMinor)
    // Once SDUapiEnvironmentHardwareTable::FormatMinor is no longer 0, this is a reminder
    // that the format check needs to be updated.
    static_assert( SDUapiEnvironmentHardwareTable::FormatMinor == 0, "SDUapiEnvironmentHardwareTable validation requires updating" );

    if ( _psduapiEnvironmentHardwareTable == nullptr || !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidData( &_psduapiEnvironmentHardwareTable->Header ) )
    {
        _DEBUG_ASSERT_( false );
        // Invalid hardware table.
        Status = ErrorInvalid;
    }
    else if ( !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidFormat( &_psduapiEnvironmentHardwareTable->Header, SDUapiEnvironmentHardwareTable::FormatMajor ) )
    {
        _DEBUG_ASSERT_( false );
        // Invalid format.
        Status = ErrorVersion;
    }
    else
    {
        /// Everything is OK
        Status = ErrorOK;
    }

    // Update the population fields as necessary
    if ( Status == ErrorOK )
    {
        if ( _psduapiEnvironmentHardwareTable->Header.Format.Major == 1 )
        {
            UpdateFrom1v0();
        }
    }

    // Lock down the entire interface
    LockInterface();
}

void SDUapiPopulation::UpdateFrom1v0()
{
    MON48VCRHigh = _psduapiEnvironmentHardwareTable->MON48VCRHigh;
    MON48VCRLow = _psduapiEnvironmentHardwareTable->MON48VCRLow;
    MON5VCRHigh = _psduapiEnvironmentHardwareTable->MON5VCRHigh;
    MON5VCRLow = _psduapiEnvironmentHardwareTable->MON5VCRLow;
    MONp15VIRHigh = _psduapiEnvironmentHardwareTable->MONp15VIRHigh;
    MONp15VIRLow = _psduapiEnvironmentHardwareTable->MONp15VIRLow;
    MONp15VIGain = _psduapiEnvironmentHardwareTable->MONp15VIGain;
    MONm15VIRHigh = _psduapiEnvironmentHardwareTable->MONm15VIRHigh;
    MONm15VIRLow = _psduapiEnvironmentHardwareTable->MONm15VIRLow;
    MONm15VIGain = _psduapiEnvironmentHardwareTable->MONm15VIGain;
    VINARHigh = _psduapiEnvironmentHardwareTable->VINARHigh;
    VINARLow = _psduapiEnvironmentHardwareTable->VINARLow;
    VINAGain = _psduapiEnvironmentHardwareTable->VINAGain;
    VINBRHigh = _psduapiEnvironmentHardwareTable->VINBRHigh;
    VINBRLow = _psduapiEnvironmentHardwareTable->VINBRLow;
    VINBGain = _psduapiEnvironmentHardwareTable->VINBGain;
    MON3V3IRHigh = _psduapiEnvironmentHardwareTable->MON3V3IRHigh;
    MON3V3IRLow = _psduapiEnvironmentHardwareTable->MON3V3IRLow;
    MON3V3IGain = _psduapiEnvironmentHardwareTable->MON3V3IGain;
}

void SDUapiPopulation::LockInterface()
{
    MON48VCRHigh.Lock();
    MON48VCRLow.Lock();
    MON5VCRHigh.Lock();
    MON5VCRLow.Lock();
    MONp15VIRHigh.Lock();
    MONp15VIRLow.Lock();
    MONp15VIGain.Lock();
    MONm15VIRHigh.Lock();
    MONm15VIRLow.Lock();
    MONm15VIGain.Lock();
    VINARHigh.Lock();
    VINARLow.Lock();
    VINAGain.Lock();
    VINBRHigh.Lock();
    VINBRLow.Lock();
    VINBGain.Lock();
    MON3V3IRHigh.Lock();
    MON3V3IRLow.Lock();
    MON3V3IGain.Lock();
}