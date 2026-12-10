/// Class providing access to population data for the PCUmain device.
/// The data is read from the PCUmainEnvironmentHardwareTable
///
/// @file   PCUmainPopulation.cpp
/// @date   03/10/2016
///

// Includes
#include "AVX3Population/PCUmainPopulation.h"

#include "HJMemoryStructures/EnvironmentHardwareTable.h"
#include "HamRTime/Diagnostics/Debug.h"


using namespace HamJet::Characteristics::Population;
using namespace HamJet::Structures::AVX3MemoryStructures;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types::HJTypes;

// Local data
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainPopulation::MON5VRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainPopulation::MON5VRLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainPopulation::MON5VSRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainPopulation::MON5VSRLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainPopulation::MON5VIARHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainPopulation::MON5VIARLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainPopulation::MON5VIBRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainPopulation::MON5VIBRLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainPopulation::MON5VMRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainPopulation::MON5VMRLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainPopulation::MON3V3MRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainPopulation::MON3V3MRLow;
SmartType<ResistanceSuperLow::BaseT, ResistanceSuperLow::Error> PCUmainPopulation::JETBUSA48VRShunt;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainPopulation::JETBUSA24VRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainPopulation::JETBUSA24VRLow;
SmartType<ResistanceSuperLow::BaseT, ResistanceSuperLow::Error> PCUmainPopulation::JETBUSA24VRShunt;
// IMPORTANT: Value is targeted to 1st production units shipped without extended tables
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainPopulation::JETBUSA24VRInput;
SmartType<ResistanceSuperLow::BaseT, ResistanceSuperLow::Error> PCUmainPopulation::JETBUSB48VRShunt;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainPopulation::JETBUSB24VRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainPopulation::JETBUSB24VRLow;
SmartType<ResistanceSuperLow::BaseT, ResistanceSuperLow::Error> PCUmainPopulation::JETBUSB24VRShunt;
// IMPORTANT: Value is targeted to 1st production units shipped without extended tables
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainPopulation::JETBUSB24VRInput;
SmartType<ResistanceSuperLow::BaseT, ResistanceSuperLow::Error> PCUmainPopulation::VESSELBUS48VRShunt;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainPopulation::VESSELBUS24VRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainPopulation::VESSELBUS24VRLow;
SmartType<ResistanceSuperLow::BaseT, ResistanceSuperLow::Error> PCUmainPopulation::VESSELBUS24VRShunt;
// IMPORTANT: Value is targeted to 1st production units shipped without extended tables
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainPopulation::VESSELBUS24VRInput;
SmartType<ResistanceSuperLow::BaseT, ResistanceSuperLow::Error> PCUmainPopulation::PWRINA24VRShunt;
SmartType<ResistanceSuperLow::BaseT, ResistanceSuperLow::Error> PCUmainPopulation::PWRINB24VRShunt;
SmartType<ResistanceSuperLow::BaseT, ResistanceSuperLow::Error> PCUmainPopulation::GBDRIVERShunt;
SmartType<ResistanceSuperLow::BaseT, ResistanceSuperLow::Error> PCUmainPopulation::GBNEUTRALRShunt;
SmartType<ResistanceSuperLow::BaseT, ResistanceSuperLow::Error> PCUmainPopulation::GBBACKFLUSHRShunt;
SmartType<ResistanceSuperLow::BaseT, ResistanceSuperLow::Error> PCUmainPopulation::GBPOWER24VINTRShunt;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainPopulation::GBPOWER24VERHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainPopulation::GBPOWER24VERLow;
SmartType<ResistanceSuperLow::BaseT, ResistanceSuperLow::Error> PCUmainPopulation::GBPOWER24VERShunt;
// IMPORTANT: Value is targeted to 1st production units shipped without extended tables
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainPopulation::GBPOWER24VERInput;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainPopulation::TPMONREFRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainPopulation::TPMONREFRLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainPopulation::TPMONIOUTDRVRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainPopulation::TPMONIOUTDRVRLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainPopulation::TPMONVOUTDRVRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainPopulation::TPMONVOUTDRVRLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainPopulation::TPMON3V4RHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainPopulation::TPMON3V4RLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainPopulation::TPMON4V5RHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainPopulation::TPMON4V5RLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainPopulation::TPMON14V7RHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainPopulation::TPMON14V7RLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainPopulation::TPMONBIASRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainPopulation::TPMONBIASRLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainPopulation::TPMONBREFRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainPopulation::TPMONBREFRLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainPopulation::TPBIASDIGITALPOTR;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainPopulation::TSMONREFRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainPopulation::TSMONREFRLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainPopulation::TSMONIOUTDRVRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainPopulation::TSMONIOUTDRVRLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainPopulation::TSMONVOUTDRVRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainPopulation::TSMONVOUTDRVRLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainPopulation::TSMON3V4RHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainPopulation::TSMON3V4RLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainPopulation::TSMON4V5RHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainPopulation::TSMON4V5RLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainPopulation::TSMON14V7RHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainPopulation::TSMON14V7RLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainPopulation::TSMONBIASRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainPopulation::TSMONBIASRLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainPopulation::TSMONBREFRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainPopulation::TSMONBREFRLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainPopulation::TSBIASDIGITALPOTR;
SmartType<Discrete, Discrete::On> PCUmainPopulation::BiasPotInversion;
SmartType<Resistance::BaseT, 1055> PCUmainPopulation::BiasPotWiperR;
ErrorNo PCUmainPopulation::Status = ErrorNotInitialised;
const HamJet::Structures::AVX3MemoryStructures::PCUmainEnvironmentHardwareTable* PCUmainPopulation::_ppcumainEnvironmentHardwareTable = nullptr;

// Local functions
void PCUmainPopulation::Init()
{
    _ppcumainEnvironmentHardwareTable = PCUmainEnvironmentHardwareTable::Get();

    // This check is here because of build configuration in Unit Tests.
    // Unit Tests have -Werror=type-limits which causes an error if you
    // have a conditional that a value is less than of a static const
    // which has been set to 0;
    // i.e. if (precord->Header.Format.Minor < PCUmainEnvironmentHardwareTable::FormatMinor)
    // Once PCUmainEnvironmentHardwareTable::FormatMinor is no longer 0, this is a reminder
    // that the format check needs to be updated.
    static_assert(PCUmainEnvironmentHardwareTable::FormatMinor == 0, "PCUmainEnvironmentHardwareTable validation requires updating");

    if ( _ppcumainEnvironmentHardwareTable == nullptr || !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidData( &_ppcumainEnvironmentHardwareTable->Header ) )
    {
        _DEBUG_ASSERT_( false );
        // Invalid hardware table.
        Status = ErrorInvalid;
    }
    else if ( !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidFormat( &_ppcumainEnvironmentHardwareTable->Header, PCUmainEnvironmentHardwareTable::FormatMajor ) )
    {
        _DEBUG_ASSERT_( false );
        // Invalid format.
        Status = ErrorVersion;
    }
    // NOTE:- Uncomment once PCUmainEnvironmentHardwareTable::FormatMinor is no longer 0 (and remove the static_assert above as well)
    //else if ( _ppcumainEnvironmentHardwareTable->Header.Format.Minor < PCUmainEnvironmentHardwareTable::FormatMinor )
    //{
    //    // Some fields are OK. Keep defaults for all others
    //    Status = ErrorTruncated;
    //}
    else
    {
        /// Everything is OK
        Status = ErrorOK;
    }

    // Update the population fields as necessary
    if ( ( Status == ErrorOK ) || ( Status == ErrorTruncated ) )
    {
        if ( _ppcumainEnvironmentHardwareTable->Header.Format.Major == 1 )
        {
            UpdateFrom1v0();
        }
    }

    // Lock down the entire interface
    LockInterface();
}

void PCUmainPopulation::UpdateFrom1v0()
{
    MON5VRHigh = _ppcumainEnvironmentHardwareTable->MON5VRHigh;
    MON5VRLow = _ppcumainEnvironmentHardwareTable->MON5VRLow;
    MON5VSRHigh = _ppcumainEnvironmentHardwareTable->MON5VSRHigh;
    MON5VSRLow = _ppcumainEnvironmentHardwareTable->MON5VSRLow;
    MON5VIARHigh = _ppcumainEnvironmentHardwareTable->MON5VIARHigh;
    MON5VIARLow = _ppcumainEnvironmentHardwareTable->MON5VIARLow;
    MON5VIBRHigh = _ppcumainEnvironmentHardwareTable->MON5VIBRHigh;
    MON5VIBRLow = _ppcumainEnvironmentHardwareTable->MON5VIBRLow;
    MON5VMRHigh = _ppcumainEnvironmentHardwareTable->MON5VMRHigh;
    MON5VMRLow = _ppcumainEnvironmentHardwareTable->MON5VMRLow;
    MON3V3MRHigh = _ppcumainEnvironmentHardwareTable->MON3V3MRHigh;
    MON3V3MRLow = _ppcumainEnvironmentHardwareTable->MON3V3MRLow;
    JETBUSA48VRShunt = _ppcumainEnvironmentHardwareTable->JETBUSA48VRShunt;
    JETBUSA24VRHigh = _ppcumainEnvironmentHardwareTable->JETBUSA24VRHigh;
    JETBUSA24VRLow = _ppcumainEnvironmentHardwareTable->JETBUSA24VRLow;
    JETBUSA24VRShunt = _ppcumainEnvironmentHardwareTable->JETBUSA24VRShunt;
    // IMPORTANT: Value is targeted to 1st production units shipped without extended tables
    // 200000 Ohm
    JETBUSA24VRInput = 20000;
    JETBUSB48VRShunt = _ppcumainEnvironmentHardwareTable->JETBUSB48VRShunt;
    JETBUSB24VRHigh = _ppcumainEnvironmentHardwareTable->JETBUSB24VRHigh;
    JETBUSB24VRLow = _ppcumainEnvironmentHardwareTable->JETBUSB24VRLow;
    JETBUSB24VRShunt = _ppcumainEnvironmentHardwareTable->JETBUSB24VRShunt;
    // IMPORTANT: Value is targeted to 1st production units shipped without extended tables
    // 200000 Ohm
    JETBUSB24VRInput = 20000;
    VESSELBUS48VRShunt = _ppcumainEnvironmentHardwareTable->VESSELBUS48VRShunt;
    VESSELBUS24VRHigh = _ppcumainEnvironmentHardwareTable->VESSELBUS24VRHigh;
    VESSELBUS24VRLow = _ppcumainEnvironmentHardwareTable->VESSELBUS24VRLow;
    VESSELBUS24VRShunt = _ppcumainEnvironmentHardwareTable->VESSELBUS24VRShunt;
    // IMPORTANT: Value is targeted to 1st production units shipped without extended tables
    // 200000 Ohm
    VESSELBUS24VRInput = 20000;
    PWRINA24VRShunt = _ppcumainEnvironmentHardwareTable->PWRINA24VRShunt;
    PWRINB24VRShunt = _ppcumainEnvironmentHardwareTable->PWRINB24VRShunt;
    GBDRIVERShunt = _ppcumainEnvironmentHardwareTable->GBDRIVERShunt;
    GBNEUTRALRShunt = _ppcumainEnvironmentHardwareTable->GBNEUTRALRShunt;
    GBBACKFLUSHRShunt = _ppcumainEnvironmentHardwareTable->GBBACKFLUSHRShunt;
    GBPOWER24VINTRShunt = _ppcumainEnvironmentHardwareTable->GBPOWER24VINTRShunt;
    GBPOWER24VERHigh = _ppcumainEnvironmentHardwareTable->GBPOWER24VERHigh;
    GBPOWER24VERLow = _ppcumainEnvironmentHardwareTable->GBPOWER24VERLow;
    GBPOWER24VERShunt = _ppcumainEnvironmentHardwareTable->GBPOWER24VERShunt;
    // IMPORTANT: Value is targeted to 1st production units shipped without extended tables
    // 200000 Ohm
    GBPOWER24VERInput = 20000;
    TPMONREFRHigh = _ppcumainEnvironmentHardwareTable->TPMONREFRHigh;
    TPMONREFRLow = _ppcumainEnvironmentHardwareTable->TPMONREFRLow;
    TPMONIOUTDRVRHigh = _ppcumainEnvironmentHardwareTable->TPMONIOUTDRVRHigh;
    TPMONIOUTDRVRLow = _ppcumainEnvironmentHardwareTable->TPMONIOUTDRVRLow;
    TPMONVOUTDRVRHigh = _ppcumainEnvironmentHardwareTable->TPMONVOUTDRVRHigh;
    TPMONVOUTDRVRLow = _ppcumainEnvironmentHardwareTable->TPMONVOUTDRVRLow;
    TPMON3V4RHigh = _ppcumainEnvironmentHardwareTable->TPMON3V4RHigh;
    TPMON3V4RLow = _ppcumainEnvironmentHardwareTable->TPMON3V4RLow;
    TPMON4V5RHigh = _ppcumainEnvironmentHardwareTable->TPMON4V5RHigh;
    TPMON4V5RLow = _ppcumainEnvironmentHardwareTable->TPMON4V5RLow;
    TPMON14V7RHigh = _ppcumainEnvironmentHardwareTable->TPMON14V7RHigh;
    TPMON14V7RLow = _ppcumainEnvironmentHardwareTable->TPMON14V7RLow;
    TPMONBIASRHigh = _ppcumainEnvironmentHardwareTable->TPMONBIASRHigh;
    TPMONBIASRLow = _ppcumainEnvironmentHardwareTable->TPMONBIASRLow;
    TPMONBREFRHigh = _ppcumainEnvironmentHardwareTable->TPMONBREFRHigh;
    TPMONBREFRLow = _ppcumainEnvironmentHardwareTable->TPMONBREFRLow;
    TPBIASDIGITALPOTR = _ppcumainEnvironmentHardwareTable->TPBIASDIGITALPOTR;
    TSMONREFRHigh = _ppcumainEnvironmentHardwareTable->TSMONREFRHigh;
    TSMONREFRLow = _ppcumainEnvironmentHardwareTable->TSMONREFRLow;
    TSMONIOUTDRVRHigh = _ppcumainEnvironmentHardwareTable->TSMONIOUTDRVRHigh;
    TSMONIOUTDRVRLow = _ppcumainEnvironmentHardwareTable->TSMONIOUTDRVRLow;
    TSMONVOUTDRVRHigh = _ppcumainEnvironmentHardwareTable->TSMONVOUTDRVRHigh;
    TSMONVOUTDRVRLow = _ppcumainEnvironmentHardwareTable->TSMONVOUTDRVRLow;
    TSMON3V4RHigh = _ppcumainEnvironmentHardwareTable->TSMON3V4RHigh;
    TSMON3V4RLow = _ppcumainEnvironmentHardwareTable->TSMON3V4RLow;
    TSMON4V5RHigh = _ppcumainEnvironmentHardwareTable->TSMON4V5RHigh;
    TSMON4V5RLow = _ppcumainEnvironmentHardwareTable->TSMON4V5RLow;
    TSMON14V7RHigh = _ppcumainEnvironmentHardwareTable->TSMON14V7RHigh;
    TSMON14V7RLow = _ppcumainEnvironmentHardwareTable->TSMON14V7RLow;
    TSMONBIASRHigh = _ppcumainEnvironmentHardwareTable->TSMONBIASRHigh;
    TSMONBIASRLow = _ppcumainEnvironmentHardwareTable->TSMONBIASRLow;
    TSMONBREFRHigh = _ppcumainEnvironmentHardwareTable->TSMONBREFRHigh;
    TSMONBREFRLow = _ppcumainEnvironmentHardwareTable->TSMONBREFRLow;
    TSBIASDIGITALPOTR = _ppcumainEnvironmentHardwareTable->TSBIASDIGITALPOTR;
}

void PCUmainPopulation::LockInterface()
{
    MON5VRHigh.Lock();
    MON5VRLow.Lock();
    MON5VSRHigh.Lock();
    MON5VSRLow.Lock();
    MON5VIARHigh.Lock();
    MON5VIARLow.Lock();
    MON5VIBRHigh.Lock();
    MON5VIBRLow.Lock();
    MON5VMRHigh.Lock();
    MON5VMRLow.Lock();
    MON3V3MRHigh.Lock();
    MON3V3MRLow.Lock();
    JETBUSA48VRShunt.Lock();
    JETBUSA24VRHigh.Lock();
    JETBUSA24VRLow.Lock();
    JETBUSA24VRShunt.Lock();
    JETBUSA24VRInput.Lock();
    JETBUSB48VRShunt.Lock();
    JETBUSB24VRHigh.Lock();
    JETBUSB24VRLow.Lock();
    JETBUSB24VRShunt.Lock();
    JETBUSB24VRInput.Lock();
    VESSELBUS48VRShunt.Lock();
    VESSELBUS24VRHigh.Lock();
    VESSELBUS24VRLow.Lock();
    VESSELBUS24VRShunt.Lock();
    VESSELBUS24VRInput.Lock();
    PWRINA24VRShunt.Lock();
    PWRINB24VRShunt.Lock();
    GBDRIVERShunt.Lock();
    GBNEUTRALRShunt.Lock();
    GBBACKFLUSHRShunt.Lock();
    GBPOWER24VINTRShunt.Lock();
    GBPOWER24VERHigh.Lock();
    GBPOWER24VERLow.Lock();
    GBPOWER24VERShunt.Lock();
    GBPOWER24VERInput.Lock();
    TPMONREFRHigh.Lock();
    TPMONREFRLow.Lock();
    TPMONIOUTDRVRHigh.Lock();
    TPMONIOUTDRVRLow.Lock();
    TPMONVOUTDRVRHigh.Lock();
    TPMONVOUTDRVRLow.Lock();
    TPMON3V4RHigh.Lock();
    TPMON3V4RLow.Lock();
    TPMON4V5RHigh.Lock();
    TPMON4V5RLow.Lock();
    TPMON14V7RHigh.Lock();
    TPMON14V7RLow.Lock();
    TPMONBIASRHigh.Lock();
    TPMONBIASRLow.Lock();
    TPMONBREFRHigh.Lock();
    TPMONBREFRLow.Lock();
    TPBIASDIGITALPOTR.Lock();
    TSMONREFRHigh.Lock();
    TSMONREFRLow.Lock();
    TSMONIOUTDRVRHigh.Lock();
    TSMONIOUTDRVRLow.Lock();
    TSMONVOUTDRVRHigh.Lock();
    TSMONVOUTDRVRLow.Lock();
    TSMON3V4RHigh.Lock();
    TSMON3V4RLow.Lock();
    TSMON4V5RHigh.Lock();
    TSMON4V5RLow.Lock();
    TSMON14V7RHigh.Lock();
    TSMON14V7RLow.Lock();
    TSMONBIASRHigh.Lock();
    TSMONBIASRLow.Lock();
    TSMONBREFRHigh.Lock();
    TSMONBREFRLow.Lock();
    TSBIASDIGITALPOTR.Lock();
    // These stay at their defaults until we extend the EnvironmentHardwareTable to include them...
    BiasPotInversion.Lock();
    BiasPotWiperR.Lock();
}
