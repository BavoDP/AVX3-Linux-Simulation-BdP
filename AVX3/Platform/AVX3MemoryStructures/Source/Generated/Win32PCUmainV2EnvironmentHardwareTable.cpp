/// Environment Hardware Table Memory Structure for the PCUmain-V2.
/// This structure contains calibration and population data.
/// Win32 specific implementation.
///
/// Get() returns a pointer to a static structure with the fields filled according to Configuration options or simdefault defaults.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureGen.py
/// XML Model:
///     BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureModel.py
/// Generator Command Line:
///     -t Templates/Win32MemoryStructure.cpp.tmpl -d ../../Platform/HJTypes/Definitions/Types.xml -o Source/Generated/Win32PCUmainV2EnvironmentHardwareTable.cpp Definitions/PCUmainV2EnvironmentHardwareTable.xml
///

// Includes
#include <stdint.h>

#include "AVX3MemoryStructures/PCUmainV2EnvironmentHardwareTable.h"
#include "HJDataUtilities/Convert.h"
#include "HJConsoleApp/Configuration.h"

using namespace HamJet::Structures::AVX3MemoryStructures;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types;

// Local data
// Create PCUmainV2EnvironmentHardwareTable at file scope, with internal linkage to prevent others
// accessing it directly before it is initialised
static PCUmainV2EnvironmentHardwareTable win32Structure;


// Local functions
static void Init();

/// Get a pointer to a PCUmainV2EnvironmentHardwareTable.
/// The first time this method is called the table is populated according to Configuration options.
const PCUmainV2EnvironmentHardwareTable* PCUmainV2EnvironmentHardwareTable::Get()
{
    static bool initialised = false;
    if (!initialised)
    {
        // Initialise the first time this is called
        Init();
        initialised = true;
    }

    return &win32Structure;
}

static void Init()
{
    // Set the format
    win32Structure.Header.Format.Major = PCUmainV2EnvironmentHardwareTable::FormatMajor;
    win32Structure.Header.Format.Minor = PCUmainV2EnvironmentHardwareTable::FormatMinor;

    // Set the length. Not strictly necessary for Win32 as the length check always returns true
    win32Structure.Header.Length = sizeof( PCUmainV2EnvironmentHardwareTable );

    // Set the fields
    win32Structure.InternalADCVREF = Convert::ConstantTo<Voltage>( 3.3 );
    win32Structure.MON5VRHigh = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.MON5VRLow = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.MON3V3TCRHigh = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.MON3V3TCRLow = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.MON5VIARHigh = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.MON5VIARLow = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.MON5VIBRHigh = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.MON5VIBRLow = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.MON5VMRHigh = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.MON5VMRLow = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.MON3V3MRHigh = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.MON3V3MRLow = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.MON5VGRHigh = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.MON5VGRLow = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.MON3V3GRHigh = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.MON3V3GRLow = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.JETBUSA48VRShunt = Convert::ConstantTo<ResistanceSuperLow>( 0.022 );
    win32Structure.JETBUSA24VRHigh = Convert::ConstantTo<ResistanceHigh>( 20000 );
    win32Structure.JETBUSA24VRLow = Convert::ConstantTo<ResistanceHigh>( 1000 );
    win32Structure.JETBUSA5VRHigh = Convert::ConstantTo<ResistanceHigh>( 100000 );
    win32Structure.JETBUSA5VRLow = Convert::ConstantTo<ResistanceHigh>( 1000 );
    win32Structure.JETBUSB48VRShunt = Convert::ConstantTo<ResistanceSuperLow>( 0.022 );
    win32Structure.JETBUSB24VRHigh = Convert::ConstantTo<ResistanceHigh>( 20000 );
    win32Structure.JETBUSB24VRLow = Convert::ConstantTo<ResistanceHigh>( 1000 );
    win32Structure.JETBUSB5VRHigh = Convert::ConstantTo<ResistanceHigh>( 100000 );
    win32Structure.JETBUSB5VRLow = Convert::ConstantTo<ResistanceHigh>( 1000 );
    win32Structure.VESSELBUS48VRShunt = Convert::ConstantTo<ResistanceSuperLow>( 0.022 );
    win32Structure.VESSELBUS24VRHigh = Convert::ConstantTo<ResistanceHigh>( 20000 );
    win32Structure.VESSELBUS24VRLow = Convert::ConstantTo<ResistanceHigh>( 1000 );
    win32Structure.PWRINA24VRShunt = Convert::ConstantTo<ResistanceSuperLow>( 0.003 );
    win32Structure.PWRINA24VS4RHigh = Convert::ConstantTo<ResistanceHigh>( 100000 );
    win32Structure.PWRINA24VS4RLow = Convert::ConstantTo<ResistanceHigh>( 2400 );
    win32Structure.PWRINA3V8PWRRHigh = Convert::ConstantTo<ResistanceHigh>( 100000 );
    win32Structure.PWRINA3V8PWRRLow = Convert::ConstantTo<ResistanceHigh>( 1000 );
    win32Structure.PWRINB24VRShunt = Convert::ConstantTo<ResistanceSuperLow>( 0.003 );
    win32Structure.PWRINB24VS4RHigh = Convert::ConstantTo<ResistanceHigh>( 100000 );
    win32Structure.PWRINB24VS4RLow = Convert::ConstantTo<ResistanceHigh>( 2400 );
    win32Structure.PWRINB3V8PWRRHigh = Convert::ConstantTo<ResistanceHigh>( 100000 );
    win32Structure.PWRINB3V8PWRRLow = Convert::ConstantTo<ResistanceHigh>( 1000 );
    win32Structure.GBDRIVERShunt = Convert::ConstantTo<ResistanceSuperLow>( 0.022 );
    win32Structure.GBDRIVE3V8GIRHigh = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.GBDRIVE3V8GIRLow = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.GBNEUTRALRShunt = Convert::ConstantTo<ResistanceSuperLow>( 0.022 );
    win32Structure.GBNEUTRAL3V8GIRHigh = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.GBNEUTRAL3V8GIRLow = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.GBBACKFLUSHRShunt = Convert::ConstantTo<ResistanceSuperLow>( 0.022 );
    win32Structure.GBBACKFLUSH3V8GIRHigh = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.GBBACKFLUSH3V8GIRLow = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.GBPOWER24VINTRShunt = Convert::ConstantTo<ResistanceSuperLow>( 0.022 );
    win32Structure.GBPOWER24VERHigh = Convert::ConstantTo<ResistanceHigh>( 100000 );
    win32Structure.GBPOWER24VERLow = Convert::ConstantTo<ResistanceHigh>( 5100 );
    win32Structure.ThrottleMonitorPADCVREF = Convert::ConstantTo<Voltage>( 2.5 );
    win32Structure.TPMON14V7RHigh = Convert::ConstantTo<ResistanceHigh>( 10000 );
    win32Structure.TPMON14V7RLow = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.TPMONBREFRHigh = Convert::ConstantTo<ResistanceHigh>( 47000 );
    win32Structure.TPMONBREFRLow = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.ThrottleMonitorSADCVREF = Convert::ConstantTo<Voltage>( 2.5 );
    win32Structure.TSMON14V7RHigh = Convert::ConstantTo<ResistanceHigh>( 10000 );
    win32Structure.TSMON14V7RLow = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.TSMONBREFRHigh = Convert::ConstantTo<ResistanceHigh>( 47000 );
    win32Structure.TSMONBREFRLow = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.MicroPowerMonitorADCVREF = Convert::ConstantTo<Voltage>( 4.096 );
    win32Structure.GBMonitorControlADCVREF = Convert::ConstantTo<Voltage>( 4.096 );
    win32Structure.BiasVREF = Convert::ConstantTo<Voltage>( 3.4 );
    win32Structure.BiasDiodeV = Convert::ConstantTo<Voltage>( 0.3 );
    win32Structure.BiasPotInversion = Discrete::On;
    win32Structure.BiasPotWiperR = Convert::ConstantTo<Resistance>( 1055 );

    // EXTENSION 1.1
    win32Structure.ThrottleMonitorRShunt = Convert::ConstantTo<ResistanceVeryLow>( 100 );
}
