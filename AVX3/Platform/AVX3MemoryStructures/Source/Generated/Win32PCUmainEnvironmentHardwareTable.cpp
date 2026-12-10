/// Environment Hardware Table Memory Structure for the PCUmain.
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
///     -t Templates/Win32MemoryStructure.cpp.tmpl -d ../../Platform/HJTypes/Definitions/Types.xml -o Source/Generated/Win32PCUmainEnvironmentHardwareTable.cpp Definitions/PCUmainEnvironmentHardwareTable.xml
///

// Includes
#include <stdint.h>

#include "AVX3MemoryStructures/PCUmainEnvironmentHardwareTable.h"
#include "HJDataUtilities/Convert.h"
#include "HJConsoleApp/Configuration.h"

using namespace HamJet::Structures::AVX3MemoryStructures;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types;

// Local data
// Create PCUmainEnvironmentHardwareTable at file scope, with internal linkage to prevent others
// accessing it directly before it is initialised
static PCUmainEnvironmentHardwareTable win32Structure;


// Local functions
static void Init();

/// Get a pointer to a PCUmainEnvironmentHardwareTable.
/// The first time this method is called the table is populated according to Configuration options.
const PCUmainEnvironmentHardwareTable* PCUmainEnvironmentHardwareTable::Get()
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
    win32Structure.Header.Format.Major = PCUmainEnvironmentHardwareTable::FormatMajor;
    win32Structure.Header.Format.Minor = PCUmainEnvironmentHardwareTable::FormatMinor;

    // Set the length. Not strictly necessary for Win32 as the length check always returns true
    win32Structure.Header.Length = sizeof( PCUmainEnvironmentHardwareTable );

    // Set the fields
    win32Structure.InternalADCVREF = Convert::ConstantTo<Voltage>( 3.3 );
    win32Structure.MON5VRHigh = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.MON5VRLow = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.MON5VSRHigh = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.MON5VSRLow = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.MON5VIARHigh = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.MON5VIARLow = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.MON5VIBRHigh = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.MON5VIBRLow = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.MON5VMRHigh = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.MON5VMRLow = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.MON3V3MRHigh = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.MON3V3MRLow = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.JETBUSA48VRShunt = Convert::ConstantTo<ResistanceSuperLow>( 0.022 );
    win32Structure.JETBUSA24VRHigh = Convert::ConstantTo<ResistanceHigh>( 200000 );
    win32Structure.JETBUSA24VRLow = Convert::ConstantTo<ResistanceHigh>( 10000 );
    win32Structure.JETBUSA24VRShunt = Convert::ConstantTo<ResistanceSuperLow>( 0 );
    win32Structure.JETBUSB48VRShunt = Convert::ConstantTo<ResistanceSuperLow>( 0.022 );
    win32Structure.JETBUSB24VRHigh = Convert::ConstantTo<ResistanceHigh>( 200000 );
    win32Structure.JETBUSB24VRLow = Convert::ConstantTo<ResistanceHigh>( 10000 );
    win32Structure.JETBUSB24VRShunt = Convert::ConstantTo<ResistanceSuperLow>( 0 );
    win32Structure.VESSELBUS48VRShunt = Convert::ConstantTo<ResistanceSuperLow>( 0.022 );
    win32Structure.VESSELBUS24VRHigh = Convert::ConstantTo<ResistanceHigh>( 200000 );
    win32Structure.VESSELBUS24VRLow = Convert::ConstantTo<ResistanceHigh>( 10000 );
    win32Structure.VESSELBUS24VRShunt = Convert::ConstantTo<ResistanceSuperLow>( 0 );
    win32Structure.PWRINA24VRShunt = Convert::ConstantTo<ResistanceSuperLow>( 0.003 );
    win32Structure.PWRINB24VRShunt = Convert::ConstantTo<ResistanceSuperLow>( 0.003 );
    win32Structure.GBDRIVERShunt = Convert::ConstantTo<ResistanceSuperLow>( 0.022 );
    win32Structure.GBNEUTRALRShunt = Convert::ConstantTo<ResistanceSuperLow>( 0.022 );
    win32Structure.GBBACKFLUSHRShunt = Convert::ConstantTo<ResistanceSuperLow>( 0.022 );
    win32Structure.GBPOWER24VINTRShunt = Convert::ConstantTo<ResistanceSuperLow>( 0.022 );
    win32Structure.GBPOWER24VERHigh = Convert::ConstantTo<ResistanceHigh>( 100000 );
    win32Structure.GBPOWER24VERLow = Convert::ConstantTo<ResistanceHigh>( 5100 );
    win32Structure.GBPOWER24VERShunt = Convert::ConstantTo<ResistanceSuperLow>( 0 );
    win32Structure.ThrottleMonitorPADCVREF = Convert::ConstantTo<Voltage>( 2.5 );
    win32Structure.TPMONREFRHigh = Convert::ConstantTo<ResistanceHigh>( 0 );
    win32Structure.TPMONREFRLow = ResistanceHigh::Maximum;
    win32Structure.TPMONREFGain = Convert::ConstantTo<Gain>( 1 );
    win32Structure.TPMONIOUTDRVRHigh = Convert::ConstantTo<ResistanceHigh>( 10000 );
    win32Structure.TPMONIOUTDRVRLow = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.TPMONIOUTDRVGain = Convert::ConstantTo<Gain>( 1 );
    win32Structure.TPMONVOUTDRVRHigh = Convert::ConstantTo<ResistanceHigh>( 10000 );
    win32Structure.TPMONVOUTDRVRLow = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.TPMONVOUTDRVGain = Convert::ConstantTo<Gain>( 1 );
    win32Structure.TPMON3V4RHigh = Convert::ConstantTo<ResistanceHigh>( 0 );
    win32Structure.TPMON3V4RLow = ResistanceHigh::Maximum;
    win32Structure.TPMON3V4Gain = Convert::ConstantTo<Gain>( 1 );
    win32Structure.TPMON4V5RHigh = Convert::ConstantTo<ResistanceHigh>( 0 );
    win32Structure.TPMON4V5RLow = ResistanceHigh::Maximum;
    win32Structure.TPMON4V5Gain = Convert::ConstantTo<Gain>( 1 );
    win32Structure.TPMON14V7RHigh = Convert::ConstantTo<ResistanceHigh>( 10000 );
    win32Structure.TPMON14V7RLow = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.TPMON14V7Gain = Convert::ConstantTo<Gain>( 1 );
    win32Structure.TPMONBIASRHigh = Convert::ConstantTo<ResistanceHigh>( 0 );
    win32Structure.TPMONBIASRLow = ResistanceHigh::Maximum;
    win32Structure.TPMONBIASGain = Convert::ConstantTo<Gain>( 1 );
    win32Structure.TPMONBREFRHigh = Convert::ConstantTo<ResistanceHigh>( 47000 );
    win32Structure.TPMONBREFRLow = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.TPMONBREFGain = Convert::ConstantTo<Gain>( 1 );
    win32Structure.TPBIASDIGITALPOTR = Convert::ConstantTo<ResistanceHigh>( 10000 );
    win32Structure.ThrottleMonitorSADCVREF = Convert::ConstantTo<Voltage>( 2.5 );
    win32Structure.TSMONREFRHigh = Convert::ConstantTo<ResistanceHigh>( 0 );
    win32Structure.TSMONREFRLow = ResistanceHigh::Maximum;
    win32Structure.TSMONREFGain = Convert::ConstantTo<Gain>( 1 );
    win32Structure.TSMONIOUTDRVRHigh = Convert::ConstantTo<ResistanceHigh>( 10000 );
    win32Structure.TSMONIOUTDRVRLow = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.TSMONIOUTDRVGain = Convert::ConstantTo<Gain>( 1 );
    win32Structure.TSMONVOUTDRVRHigh = Convert::ConstantTo<ResistanceHigh>( 10000 );
    win32Structure.TSMONVOUTDRVRLow = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.TSMONVOUTDRVGain = Convert::ConstantTo<Gain>( 1 );
    win32Structure.TSMON3V4RHigh = Convert::ConstantTo<ResistanceHigh>( 0 );
    win32Structure.TSMON3V4RLow = ResistanceHigh::Maximum;
    win32Structure.TSMON3V4Gain = Convert::ConstantTo<Gain>( 1 );
    win32Structure.TSMON4V5RHigh = Convert::ConstantTo<ResistanceHigh>( 0 );
    win32Structure.TSMON4V5RLow = ResistanceHigh::Maximum;
    win32Structure.TSMON4V5Gain = Convert::ConstantTo<Gain>( 1 );
    win32Structure.TSMON14V7RHigh = Convert::ConstantTo<ResistanceHigh>( 10000 );
    win32Structure.TSMON14V7RLow = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.TSMON14V7Gain = Convert::ConstantTo<Gain>( 1 );
    win32Structure.TSMONBIASRHigh = Convert::ConstantTo<ResistanceHigh>( 0 );
    win32Structure.TSMONBIASRLow = ResistanceHigh::Maximum;
    win32Structure.TSMONBIASGain = Convert::ConstantTo<Gain>( 1 );
    win32Structure.TSMONBREFRHigh = Convert::ConstantTo<ResistanceHigh>( 47000 );
    win32Structure.TSMONBREFRLow = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.TSMONBREFGain = Convert::ConstantTo<Gain>( 1 );
    win32Structure.TSBIASDIGITALPOTR = Convert::ConstantTo<ResistanceHigh>( 10000 );
}
