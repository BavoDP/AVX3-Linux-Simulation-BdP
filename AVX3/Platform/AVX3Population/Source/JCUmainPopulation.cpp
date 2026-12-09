/// Class providing access to population data for the JCUmain device.
/// The data is read from the JCUmainEnvironmentHardwareTable
///
/// @file   JCUmainPopulation.cpp
/// @date   01/12/2016
///

// Includes
#include "AVX3Population/JCUmainPopulation.h"

#include "HJMemoryStructures/EnvironmentHardwareTable.h"
#include "HamRTime/Diagnostics/Debug.h"

using namespace HamJet::Characteristics::Population;
using namespace HamJet::Structures::AVX3MemoryStructures;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types::HJTypes;


// Local data
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> JCUmainPopulation::MON48VRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> JCUmainPopulation::MON48VRLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> JCUmainPopulation::MON5VRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> JCUmainPopulation::MON5VRLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> JCUmainPopulation::MON13V6RHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> JCUmainPopulation::MON13V6RLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> JCUmainPopulation::MON12VRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> JCUmainPopulation::MON12VRLow;

SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> JCUmainPopulation::MONPOS5VRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> JCUmainPopulation::MONPOS5VRLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> JCUmainPopulation::STRRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> JCUmainPopulation::STRRLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> JCUmainPopulation::REVRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> JCUmainPopulation::REVRLow;

SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> JCUmainPopulation::MONSNS5VRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> JCUmainPopulation::MONSNS5VRLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> JCUmainPopulation::MONJHPU5VRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> JCUmainPopulation::MONJHPU5VRLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> JCUmainPopulation::MONFLEX12VRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> JCUmainPopulation::MONFLEX12VRLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> JCUmainPopulation::MONRPM12VRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> JCUmainPopulation::MONRPM12VRLow;

SmartType<ResistanceVeryLow::BaseT, ResistanceVeryLow::Error> JCUmainPopulation::FLEX4TO20MARSense;
SmartType<Gain::BaseT, Gain::Error> JCUmainPopulation::FLEX4TO20MAGain;

SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> JCUmainPopulation::JHPUTEMPRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> JCUmainPopulation::JHPUTEMPRLow;
SmartType<Gain::BaseT, Gain::Error> JCUmainPopulation::JHPUTEMPGain;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> JCUmainPopulation::JHPULVLRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> JCUmainPopulation::JHPULVLRLow;
SmartType<Gain::BaseT, Gain::Error> JCUmainPopulation::JHPULVLGain;

SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> JCUmainPopulation::BRNGLVLRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> JCUmainPopulation::BRNGLVLRLow;
SmartType<Gain::BaseT, Gain::Error> JCUmainPopulation::BRNGLVLGain;

SmartType<ResistanceSuperLow::BaseT, ResistanceSuperLow::Error> JCUmainPopulation::SNSSTRPORTRShunt;
SmartType<ResistanceSuperLow::BaseT, ResistanceSuperLow::Error> JCUmainPopulation::SNSSTRSTBDRShunt;
SmartType<ResistanceSuperLow::BaseT, ResistanceSuperLow::Error> JCUmainPopulation::SNSREVUPRShunt;
SmartType<ResistanceSuperLow::BaseT, ResistanceSuperLow::Error> JCUmainPopulation::SNSREVDNRShunt;

// IMPORTANT: Default values are targeted to 1st production units shipped without extended tables
SmartType<ResistanceHigh::BaseT, 0> JCUmainPopulation::FLEX4TO20MARHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Maximum> JCUmainPopulation::FLEX4TO20MARLow;

ErrorNo JCUmainPopulation::Status = ErrorNotInitialised;
const HamJet::Structures::AVX3MemoryStructures::JCUmainEnvironmentHardwareTable* JCUmainPopulation::_pjcumainEnvironmentHardwareTable = nullptr;


// Local functions
void JCUmainPopulation::Init()
{
    _pjcumainEnvironmentHardwareTable = JCUmainEnvironmentHardwareTable::Get();

    if ( _pjcumainEnvironmentHardwareTable == nullptr || !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidData( &_pjcumainEnvironmentHardwareTable->Header ) )
    {
        _DEBUG_ASSERT_( false );
        // Invalid hardware table.
        Status = ErrorInvalid;
    }
    else if ( !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidFormat( &_pjcumainEnvironmentHardwareTable->Header, JCUmainEnvironmentHardwareTable::FormatMajor ) )
    {
        _DEBUG_ASSERT_( false );
        // Invalid format.
        Status = ErrorVersion;
    }
    else if (_pjcumainEnvironmentHardwareTable->Header.Format.Minor < JCUmainEnvironmentHardwareTable::FormatMinor)
    {
        // Some fields are OK. Keep defaults for all others
        Status = ErrorTruncated;
    }
    else
    {
        /// Everything is OK
        Status = ErrorOK;
    }

    // Update the calibration fields as necessary
    if ( (Status == ErrorOK) || (Status == ErrorTruncated) )
    {
        if ( _pjcumainEnvironmentHardwareTable->Header.Format.Major == 1 )
        {
            UpdateFrom1v0();

            if ( _pjcumainEnvironmentHardwareTable->Header.Format.Minor >= 1 )
            {
                UpdateExtendedFrom1v1();
            }
        }
    }

    // Lock down the entire interface, defaulted or updated.
    LockInterface();
}

void JCUmainPopulation::UpdateFrom1v0()
{
    MON48VRHigh = _pjcumainEnvironmentHardwareTable->MON48VRHigh;
    MON48VRLow = _pjcumainEnvironmentHardwareTable->MON48VRLow;
    MON5VRHigh = _pjcumainEnvironmentHardwareTable->MON5VRHigh;
    MON5VRLow = _pjcumainEnvironmentHardwareTable->MON5VRLow;
    MON13V6RHigh = _pjcumainEnvironmentHardwareTable->MON13V6RHigh;
    MON13V6RLow = _pjcumainEnvironmentHardwareTable->MON13V6RLow;
    MON12VRHigh = _pjcumainEnvironmentHardwareTable->MON12VRHigh;
    MON12VRLow = _pjcumainEnvironmentHardwareTable->MON12VRLow;

    MONPOS5VRHigh = _pjcumainEnvironmentHardwareTable->MONPOS5VRHigh;
    MONPOS5VRLow = _pjcumainEnvironmentHardwareTable->MONPOS5VRLow;
    STRRHigh = _pjcumainEnvironmentHardwareTable->STRRHigh;
    STRRLow = _pjcumainEnvironmentHardwareTable->STRRLow;
    REVRHigh = _pjcumainEnvironmentHardwareTable->REVRHigh;
    REVRLow = _pjcumainEnvironmentHardwareTable->REVRLow;

    MONSNS5VRHigh = _pjcumainEnvironmentHardwareTable->MONSNS5VRHigh;
    MONSNS5VRLow = _pjcumainEnvironmentHardwareTable->MONSNS5VRLow;
    MONJHPU5VRHigh = _pjcumainEnvironmentHardwareTable->MONJHPU5VRHigh;
    MONJHPU5VRLow = _pjcumainEnvironmentHardwareTable->MONJHPU5VRLow;
    MONFLEX12VRHigh = _pjcumainEnvironmentHardwareTable->MONFLEX12VRHigh;
    MONFLEX12VRLow = _pjcumainEnvironmentHardwareTable->MONFLEX12VRLow;
    MONRPM12VRHigh = _pjcumainEnvironmentHardwareTable->MONRPM12VRHigh;
    MONRPM12VRLow = _pjcumainEnvironmentHardwareTable->MONRPM12VRLow;

    FLEX4TO20MARSense = _pjcumainEnvironmentHardwareTable->FLEX4TO20MARSense;
    FLEX4TO20MAGain = _pjcumainEnvironmentHardwareTable->FLEX4TO20MAGain;

    JHPUTEMPRHigh = _pjcumainEnvironmentHardwareTable->JHPUTEMPRHigh;
    JHPUTEMPRLow = _pjcumainEnvironmentHardwareTable->JHPUTEMPRLow;
    JHPUTEMPGain = _pjcumainEnvironmentHardwareTable->JHPUTEMPGain;
    JHPULVLRHigh = _pjcumainEnvironmentHardwareTable->JHPULVLRHigh;
    JHPULVLRLow = _pjcumainEnvironmentHardwareTable->JHPULVLRLow;
    JHPULVLGain = _pjcumainEnvironmentHardwareTable->JHPULVLGain;

    BRNGLVLRHigh = _pjcumainEnvironmentHardwareTable->BRNGLVLRHigh;
    BRNGLVLRLow = _pjcumainEnvironmentHardwareTable->BRNGLVLRLow;
    BRNGLVLGain = _pjcumainEnvironmentHardwareTable->BRNGLVLGain;

    SNSSTRPORTRShunt = _pjcumainEnvironmentHardwareTable->SNSSTRPORTRShunt;
    SNSSTRSTBDRShunt = _pjcumainEnvironmentHardwareTable->SNSSTRSTBDRShunt;
    SNSREVUPRShunt = _pjcumainEnvironmentHardwareTable->SNSREVUPRShunt;
    SNSREVDNRShunt = _pjcumainEnvironmentHardwareTable->SNSREVDNRShunt;
}

void JCUmainPopulation::UpdateExtendedFrom1v1()
{
    FLEX4TO20MARHigh = _pjcumainEnvironmentHardwareTable->FLEX4TO20MARHigh;
    FLEX4TO20MARLow = _pjcumainEnvironmentHardwareTable->BRNGLVLRLow;
}

void JCUmainPopulation::LockInterface()
{
    MON48VRHigh.Lock();
    MON48VRLow.Lock();
    MON5VRHigh.Lock();
    MON5VRLow.Lock();
    MON13V6RHigh.Lock();
    MON13V6RLow.Lock();
    MON12VRHigh.Lock();
    MON12VRLow.Lock();

    MONPOS5VRHigh.Lock();
    MONPOS5VRLow.Lock();
    STRRHigh.Lock();
    STRRLow.Lock();
    REVRHigh.Lock();
    REVRLow.Lock();

    MONSNS5VRHigh.Lock();
    MONSNS5VRLow.Lock();
    MONJHPU5VRHigh.Lock();
    MONJHPU5VRLow.Lock();
    MONFLEX12VRHigh.Lock();
    MONFLEX12VRLow.Lock();
    MONRPM12VRHigh.Lock();
    MONRPM12VRLow.Lock();

    FLEX4TO20MARSense.Lock();
    FLEX4TO20MAGain.Lock();

    JHPUTEMPRHigh.Lock();
    JHPUTEMPRLow.Lock();
    JHPUTEMPGain.Lock();
    JHPULVLRHigh.Lock();
    JHPULVLRLow.Lock();
    JHPULVLGain.Lock();

    BRNGLVLRHigh.Lock();
    BRNGLVLRLow.Lock();
    BRNGLVLGain.Lock();

    SNSSTRPORTRShunt.Lock();
    SNSSTRSTBDRShunt.Lock();
    SNSREVUPRShunt.Lock();
    SNSREVDNRShunt.Lock();

    FLEX4TO20MARHigh.Lock();
    FLEX4TO20MARLow.Lock();
}
