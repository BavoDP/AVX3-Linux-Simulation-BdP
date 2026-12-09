/// Class providing access to population data for the PCUmain-v2 device.
/// The data is read from the PCUmainV2EnvironmentHardwareTable
///
///

// Includes
#include "AVX3Population/PCUmainV2Population.h"

#include "HJMemoryStructures/EnvironmentHardwareTable.h"
#include "HamRTime/Diagnostics/Debug.h"


using namespace HamJet::Characteristics::Population;
using namespace HamJet::Structures::AVX3MemoryStructures;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types::HJTypes;

// Local data
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainV2Population::MON5VRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainV2Population::MON5VRLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainV2Population::MON3V3TCRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainV2Population::MON3V3TCRLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainV2Population::MON5VIARHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainV2Population::MON5VIARLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainV2Population::MON5VIBRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainV2Population::MON5VIBRLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainV2Population::MON5VMRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainV2Population::MON5VMRLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainV2Population::MON3V3MRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainV2Population::MON3V3MRLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainV2Population::MON5VGRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainV2Population::MON5VGRLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainV2Population::MON3V3GRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainV2Population::MON3V3GRLow;
SmartType<ResistanceSuperLow::BaseT, ResistanceSuperLow::Error> PCUmainV2Population::JETBUSA48VRShunt;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainV2Population::JETBUSA24VRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainV2Population::JETBUSA24VRLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainV2Population::JETBUSA5VRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainV2Population::JETBUSA5VRLow;
SmartType<ResistanceSuperLow::BaseT, ResistanceSuperLow::Error> PCUmainV2Population::JETBUSB48VRShunt;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainV2Population::JETBUSB24VRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainV2Population::JETBUSB24VRLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainV2Population::JETBUSB5VRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainV2Population::JETBUSB5VRLow;
SmartType<ResistanceSuperLow::BaseT, ResistanceSuperLow::Error> PCUmainV2Population::VESSELBUS48VRShunt;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainV2Population::VESSELBUS24VRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainV2Population::VESSELBUS24VRLow;
SmartType<ResistanceSuperLow::BaseT, ResistanceSuperLow::Error> PCUmainV2Population::PWRINA24VRShunt;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainV2Population::PWRINA24VS4RHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainV2Population::PWRINA24VS4RLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainV2Population::PWRINA3V8PWRRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainV2Population::PWRINA3V8PWRRLow;
SmartType<ResistanceSuperLow::BaseT, ResistanceSuperLow::Error> PCUmainV2Population::PWRINB24VRShunt;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainV2Population::PWRINB24VS4RHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainV2Population::PWRINB24VS4RLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainV2Population::PWRINB3V8PWRRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainV2Population::PWRINB3V8PWRRLow;
SmartType<ResistanceSuperLow::BaseT, ResistanceSuperLow::Error> PCUmainV2Population::GBDRIVERShunt;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainV2Population::GBDRIVE3V8GIRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainV2Population::GBDRIVE3V8GIRLow;
SmartType<ResistanceSuperLow::BaseT, ResistanceSuperLow::Error> PCUmainV2Population::GBNEUTRALRShunt;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainV2Population::GBNEUTRAL3V8GIRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainV2Population::GBNEUTRAL3V8GIRLow;
SmartType<ResistanceSuperLow::BaseT, ResistanceSuperLow::Error> PCUmainV2Population::GBBACKFLUSHRShunt;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainV2Population::GBBACKFLUSH3V8GIRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainV2Population::GBBACKFLUSH3V8GIRLow;
SmartType<ResistanceSuperLow::BaseT, ResistanceSuperLow::Error> PCUmainV2Population::GBPOWER24VINTRShunt;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainV2Population::GBPOWER24VERHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainV2Population::GBPOWER24VERLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainV2Population::TPMON14V7RHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainV2Population::TPMON14V7RLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainV2Population::TPMONBREFRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainV2Population::TPMONBREFRLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainV2Population::TSMON14V7RHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainV2Population::TSMON14V7RLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainV2Population::TSMONBREFRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUmainV2Population::TSMONBREFRLow;
SmartType<Discrete, Discrete::Error> PCUmainV2Population::BiasPotInversion;
SmartType<Resistance::BaseT, Resistance::Error> PCUmainV2Population::BiasPotWiperR;
SmartType<ResistanceVeryLow::BaseT, 10000> PCUmainV2Population::ThrottleMonitorRShunt;
ErrorNo PCUmainV2Population::Status = ErrorNotInitialised;
const HamJet::Structures::AVX3MemoryStructures::PCUmainV2EnvironmentHardwareTable* PCUmainV2Population::_ppcumainEnvironmentHardwareTable = nullptr;

// Local functions
void PCUmainV2Population::Init()
{
    _ppcumainEnvironmentHardwareTable = PCUmainV2EnvironmentHardwareTable::Get();

    if ( _ppcumainEnvironmentHardwareTable == nullptr || !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidData( &_ppcumainEnvironmentHardwareTable->Header ) )
    {
        _DEBUG_ASSERT_( false );
        // Invalid hardware table.
        Status = ErrorInvalid;
    }
    else if ( !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidFormat( &_ppcumainEnvironmentHardwareTable->Header, PCUmainV2EnvironmentHardwareTable::FormatMajor ) )
    {
        _DEBUG_ASSERT_( false );
        // Invalid format.
        Status = ErrorVersion;
    }
    else if ( _ppcumainEnvironmentHardwareTable->Header.Format.Minor < PCUmainV2EnvironmentHardwareTable::FormatMinor )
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
    if ( ( Status == ErrorOK ) || ( Status == ErrorTruncated ) )
    {
        if ( _ppcumainEnvironmentHardwareTable->Header.Format.Major == 1 )
        {
            UpdateFrom1v0();
            if ( _ppcumainEnvironmentHardwareTable->Header.Format.Minor >= 1 )
            {
                UpdateExtendedFrom1v1();
            }
        }
    }

    // Lock down the entire interface
    LockInterface();
}

void PCUmainV2Population::UpdateFrom1v0()
{
    MON5VRHigh = _ppcumainEnvironmentHardwareTable->MON5VRHigh;
    MON5VRLow = _ppcumainEnvironmentHardwareTable->MON5VRLow;
    MON3V3TCRHigh = _ppcumainEnvironmentHardwareTable->MON3V3TCRHigh;
    MON3V3TCRLow = _ppcumainEnvironmentHardwareTable->MON3V3TCRLow;
    MON5VIARHigh = _ppcumainEnvironmentHardwareTable->MON5VIARHigh;
    MON5VIARLow = _ppcumainEnvironmentHardwareTable->MON5VIARLow;
    MON5VIBRHigh = _ppcumainEnvironmentHardwareTable->MON5VIBRHigh;
    MON5VIBRLow = _ppcumainEnvironmentHardwareTable->MON5VIBRLow;
    MON5VMRHigh = _ppcumainEnvironmentHardwareTable->MON5VMRHigh;
    MON5VMRLow = _ppcumainEnvironmentHardwareTable->MON5VMRLow;
    MON3V3MRHigh = _ppcumainEnvironmentHardwareTable->MON3V3MRHigh;
    MON3V3MRLow = _ppcumainEnvironmentHardwareTable->MON3V3MRLow;
    MON5VGRHigh = _ppcumainEnvironmentHardwareTable->MON5VGRHigh;
    MON5VGRLow = _ppcumainEnvironmentHardwareTable->MON5VGRLow;
    MON3V3GRHigh = _ppcumainEnvironmentHardwareTable->MON3V3GRHigh;
    MON3V3GRLow = _ppcumainEnvironmentHardwareTable->MON3V3GRLow;
    JETBUSA48VRShunt = _ppcumainEnvironmentHardwareTable->JETBUSA48VRShunt;
    JETBUSA24VRHigh = _ppcumainEnvironmentHardwareTable->JETBUSA24VRHigh;
    JETBUSA24VRLow = _ppcumainEnvironmentHardwareTable->JETBUSA24VRLow;
    JETBUSA5VRHigh = _ppcumainEnvironmentHardwareTable->JETBUSA5VRHigh;
    JETBUSA5VRLow = _ppcumainEnvironmentHardwareTable->JETBUSA5VRLow;
    JETBUSB48VRShunt = _ppcumainEnvironmentHardwareTable->JETBUSB48VRShunt;
    JETBUSB24VRHigh = _ppcumainEnvironmentHardwareTable->JETBUSB24VRHigh;
    JETBUSB24VRLow = _ppcumainEnvironmentHardwareTable->JETBUSB24VRLow;
    JETBUSB5VRHigh = _ppcumainEnvironmentHardwareTable->JETBUSB5VRHigh;
    JETBUSB5VRLow = _ppcumainEnvironmentHardwareTable->JETBUSB5VRLow;
    VESSELBUS48VRShunt = _ppcumainEnvironmentHardwareTable->VESSELBUS48VRShunt;
    VESSELBUS24VRHigh = _ppcumainEnvironmentHardwareTable->VESSELBUS24VRHigh;
    VESSELBUS24VRLow = _ppcumainEnvironmentHardwareTable->VESSELBUS24VRLow;
    PWRINA24VRShunt = _ppcumainEnvironmentHardwareTable->PWRINA24VRShunt;
    PWRINA24VS4RHigh = _ppcumainEnvironmentHardwareTable->PWRINA24VS4RHigh;
    PWRINA24VS4RLow = _ppcumainEnvironmentHardwareTable->PWRINA24VS4RLow;
    PWRINA3V8PWRRHigh = _ppcumainEnvironmentHardwareTable->PWRINA3V8PWRRHigh;
    PWRINA3V8PWRRLow = _ppcumainEnvironmentHardwareTable->PWRINA3V8PWRRLow;
    PWRINB24VRShunt = _ppcumainEnvironmentHardwareTable->PWRINB24VRShunt;
    PWRINB24VS4RHigh = _ppcumainEnvironmentHardwareTable->PWRINB24VS4RHigh;
    PWRINB24VS4RLow = _ppcumainEnvironmentHardwareTable->PWRINB24VS4RLow;
    PWRINB3V8PWRRHigh = _ppcumainEnvironmentHardwareTable->PWRINB3V8PWRRHigh;
    PWRINB3V8PWRRLow = _ppcumainEnvironmentHardwareTable->PWRINB3V8PWRRLow;
    GBDRIVERShunt = _ppcumainEnvironmentHardwareTable->GBDRIVERShunt;
    GBDRIVE3V8GIRHigh = _ppcumainEnvironmentHardwareTable->GBDRIVE3V8GIRHigh;
    GBDRIVE3V8GIRLow = _ppcumainEnvironmentHardwareTable->GBDRIVE3V8GIRLow;
    GBNEUTRALRShunt = _ppcumainEnvironmentHardwareTable->GBNEUTRALRShunt;
    GBNEUTRAL3V8GIRHigh = _ppcumainEnvironmentHardwareTable->GBNEUTRAL3V8GIRHigh;
    GBNEUTRAL3V8GIRLow = _ppcumainEnvironmentHardwareTable->GBNEUTRAL3V8GIRLow;
    GBBACKFLUSHRShunt = _ppcumainEnvironmentHardwareTable->GBBACKFLUSHRShunt;
    GBBACKFLUSH3V8GIRHigh = _ppcumainEnvironmentHardwareTable->GBBACKFLUSH3V8GIRHigh;
    GBBACKFLUSH3V8GIRLow = _ppcumainEnvironmentHardwareTable->GBBACKFLUSH3V8GIRLow;
    GBPOWER24VINTRShunt = _ppcumainEnvironmentHardwareTable->GBPOWER24VINTRShunt;
    GBPOWER24VERHigh = _ppcumainEnvironmentHardwareTable->GBPOWER24VERHigh;
    GBPOWER24VERLow = _ppcumainEnvironmentHardwareTable->GBPOWER24VERLow;
    TPMON14V7RHigh = _ppcumainEnvironmentHardwareTable->TPMON14V7RHigh;
    TPMON14V7RLow = _ppcumainEnvironmentHardwareTable->TPMON14V7RLow;
    TPMONBREFRHigh = _ppcumainEnvironmentHardwareTable->TPMONBREFRHigh;
    TPMONBREFRLow = _ppcumainEnvironmentHardwareTable->TPMONBREFRLow;
    TSMON14V7RHigh = _ppcumainEnvironmentHardwareTable->TSMON14V7RHigh;
    TSMON14V7RLow = _ppcumainEnvironmentHardwareTable->TSMON14V7RLow;
    TSMONBREFRHigh = _ppcumainEnvironmentHardwareTable->TSMONBREFRHigh;
    TSMONBREFRLow = _ppcumainEnvironmentHardwareTable->TSMONBREFRLow;
    BiasPotInversion = _ppcumainEnvironmentHardwareTable->BiasPotInversion;
    BiasPotWiperR = _ppcumainEnvironmentHardwareTable->BiasPotWiperR;
}

void PCUmainV2Population::UpdateExtendedFrom1v1()
{
    ThrottleMonitorRShunt = _ppcumainEnvironmentHardwareTable->ThrottleMonitorRShunt;
}

void PCUmainV2Population::LockInterface()
{
    MON5VRHigh.Lock();
    MON5VRLow.Lock();
    MON3V3TCRHigh.Lock();
    MON3V3TCRLow.Lock();
    MON5VIARHigh.Lock();
    MON5VIARLow.Lock();
    MON5VIBRHigh.Lock();
    MON5VIBRLow.Lock();
    MON5VMRHigh.Lock();
    MON5VMRLow.Lock();
    MON3V3MRHigh.Lock();
    MON3V3MRLow.Lock();
    MON5VGRHigh.Lock();
    MON5VGRLow.Lock();
    MON3V3GRHigh.Lock();
    MON3V3GRLow.Lock();
    JETBUSA48VRShunt.Lock();
    JETBUSA24VRHigh.Lock();
    JETBUSA24VRLow.Lock();
    JETBUSA5VRHigh.Lock();
    JETBUSA5VRLow.Lock();
    JETBUSB48VRShunt.Lock();
    JETBUSB24VRHigh.Lock();
    JETBUSB24VRLow.Lock();
    JETBUSB5VRHigh.Lock();
    JETBUSB5VRLow.Lock();
    VESSELBUS48VRShunt.Lock();
    VESSELBUS24VRHigh.Lock();
    VESSELBUS24VRLow.Lock();
    PWRINA24VRShunt.Lock();
    PWRINA24VS4RHigh.Lock();
    PWRINA24VS4RLow.Lock();
    PWRINA3V8PWRRHigh.Lock();
    PWRINA3V8PWRRLow.Lock();
    PWRINB24VRShunt.Lock();
    PWRINB24VS4RHigh.Lock();
    PWRINB24VS4RLow.Lock();
    PWRINB3V8PWRRHigh.Lock();
    PWRINB3V8PWRRLow.Lock();
    GBDRIVERShunt.Lock();
    GBDRIVE3V8GIRHigh.Lock();
    GBDRIVE3V8GIRLow.Lock();
    GBNEUTRALRShunt.Lock();
    GBNEUTRAL3V8GIRHigh.Lock();
    GBNEUTRAL3V8GIRLow.Lock();
    GBBACKFLUSHRShunt.Lock();
    GBBACKFLUSH3V8GIRHigh.Lock();
    GBBACKFLUSH3V8GIRLow.Lock();
    GBPOWER24VINTRShunt.Lock();
    GBPOWER24VERHigh.Lock();
    GBPOWER24VERLow.Lock();
    TPMON14V7RHigh.Lock();
    TPMON14V7RLow.Lock();
    TPMONBREFRHigh.Lock();
    TPMONBREFRLow.Lock();
    TSMON14V7RHigh.Lock();
    TSMON14V7RLow.Lock();
    TSMONBREFRHigh.Lock();
    TSMONBREFRLow.Lock();
    BiasPotInversion.Lock();
    BiasPotWiperR.Lock();
    ThrottleMonitorRShunt.Lock();
}
