/// Class providing access to population data for the PCUbackup-v2 device.
/// The data is read from the PCUbackupV2EnvironmentHardwareTable
///
/// @file   PCUbackupPopulation.cpp
/// @date   11/12/2018
///

// Includes
#include "AVX3Population/PCUbackupV2Population.h"

#include "HJMemoryStructures/EnvironmentHardwareTable.h"
#include "HamRTime/Diagnostics/Debug.h"


using namespace HamJet::Characteristics::Population;
using namespace HamJet::Structures::AVX3MemoryStructures;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types::HJTypes;


// Local data
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUbackupV2Population::MON5VBKRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUbackupV2Population::MON5VBKRLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUbackupV2Population::MON5VIARHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUbackupV2Population::MON5VIARLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUbackupV2Population::MON5VIBRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUbackupV2Population::MON5VIBRLow;
SmartType<ResistanceSuperLow::BaseT, ResistanceSuperLow::Error> PCUbackupV2Population::BACKUPBUS48VRShunt;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUbackupV2Population::BACKUPBUS5VBKIRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUbackupV2Population::BACKUPBUS5VBKIRLow;
ErrorNo PCUbackupV2Population::Status = ErrorNotInitialised;
const HamJet::Structures::AVX3MemoryStructures::PCUbackupV2EnvironmentHardwareTable* PCUbackupV2Population::_ppcubackupEnvironmentHardwareTable = nullptr;

// Local functions
void PCUbackupV2Population::Init()
{
    _ppcubackupEnvironmentHardwareTable = PCUbackupV2EnvironmentHardwareTable::Get();

    // This check is here because of build configuration in Unit Tests.
    // Unit Tests have -Werror=type-limits which causes an error if you
    // have a conditional that a value is less than of a static const
    // which has been set to 0;
    // i.e. if (precord->Header.Format.Minor < PCUbackupV2EnvironmentHardwareTable::FormatMinor)
    // Once PCUbackupV2EnvironmentHardwareTable::FormatMinor is no longer 0, this is a reminder
    // that the format check needs to be updated.
    static_assert( PCUbackupV2EnvironmentHardwareTable::FormatMinor == 0, "PCUbackupV2EnvironmentHardwareTable validation requires updating" );

    if ( _ppcubackupEnvironmentHardwareTable == nullptr || !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidData( &_ppcubackupEnvironmentHardwareTable->Header ) )
    {
        _DEBUG_ASSERT_( false );
        // Invalid hardware table.
        Status = ErrorInvalid;
    }
    else if ( !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidFormat( &_ppcubackupEnvironmentHardwareTable->Header, PCUbackupV2EnvironmentHardwareTable::FormatMajor ) )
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
        if ( _ppcubackupEnvironmentHardwareTable->Header.Format.Major == 1 )
        {
            UpdateFrom1v0();
        }
    }

    // Lock down the entire interface
    LockInterface();
}

void PCUbackupV2Population::UpdateFrom1v0()
{
    MON5VBKRHigh = _ppcubackupEnvironmentHardwareTable->MON5VBKRHigh;
    MON5VBKRLow = _ppcubackupEnvironmentHardwareTable->MON5VBKRLow;
    MON5VIARHigh = _ppcubackupEnvironmentHardwareTable->MON5VIARHigh;
    MON5VIARLow = _ppcubackupEnvironmentHardwareTable->MON5VIARLow;
    MON5VIBRHigh = _ppcubackupEnvironmentHardwareTable->MON5VIBRHigh;
    MON5VIBRLow = _ppcubackupEnvironmentHardwareTable->MON5VIBRLow;
    BACKUPBUS48VRShunt = _ppcubackupEnvironmentHardwareTable->BACKUPBUS48VRShunt;
    BACKUPBUS5VBKIRHigh = _ppcubackupEnvironmentHardwareTable->BACKUPBUS5VBKIRHigh;
    BACKUPBUS5VBKIRLow = _ppcubackupEnvironmentHardwareTable->BACKUPBUS5VBKIRLow;
}

void PCUbackupV2Population::LockInterface()
{
    MON5VBKRHigh.Lock();
    MON5VBKRLow.Lock();
    MON5VIARHigh.Lock();
    MON5VIARLow.Lock();
    MON5VIBRHigh.Lock();
    MON5VIBRLow.Lock();
    BACKUPBUS48VRShunt.Lock();
    BACKUPBUS5VBKIRHigh.Lock(); 
    BACKUPBUS5VBKIRLow.Lock();
}
