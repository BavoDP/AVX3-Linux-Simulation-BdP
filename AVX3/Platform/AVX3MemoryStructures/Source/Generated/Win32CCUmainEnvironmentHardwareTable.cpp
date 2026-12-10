/// Environment Hardware Table Memory Structure for the CCUmain.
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
///     -t Templates/Win32MemoryStructure.cpp.tmpl -d ../../Platform/HJTypes/Definitions/Types.xml -o Source/Generated/Win32CCUmainEnvironmentHardwareTable.cpp Definitions/CCUmainEnvironmentHardwareTable.xml
///

// Includes
#include <stdint.h>

#include "AVX3MemoryStructures/CCUmainEnvironmentHardwareTable.h"
#include "HJDataUtilities/Convert.h"
#include "HJConsoleApp/Configuration.h"

using namespace HamJet::Structures::AVX3MemoryStructures;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types;

// Local data
// Create CCUmainEnvironmentHardwareTable at file scope, with internal linkage to prevent others
// accessing it directly before it is initialised
static CCUmainEnvironmentHardwareTable win32Structure;


// Local functions
static void Init();

/// Get a pointer to a CCUmainEnvironmentHardwareTable.
/// The first time this method is called the table is populated according to Configuration options.
const CCUmainEnvironmentHardwareTable* CCUmainEnvironmentHardwareTable::Get()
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
    win32Structure.Header.Format.Major = CCUmainEnvironmentHardwareTable::FormatMajor;
    win32Structure.Header.Format.Minor = CCUmainEnvironmentHardwareTable::FormatMinor;

    // Set the length. Not strictly necessary for Win32 as the length check always returns true
    win32Structure.Header.Length = sizeof( CCUmainEnvironmentHardwareTable );

    // Set the fields
    win32Structure.InternalADCVREF = Convert::ConstantTo<Voltage>( 3.3 );
    win32Structure.MON24VRHigh = Convert::ConstantTo<ResistanceHigh>( 47000 );
    win32Structure.MON24VRLow = Convert::ConstantTo<ResistanceHigh>( 2400 );
    win32Structure.MON13V2JRHigh = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.MON13V2JRLow = Convert::ConstantTo<ResistanceHigh>( 2400 );
    win32Structure.MON5VRHigh = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.MON5VRLow = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.MON5VJRHigh = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.MON5VJRLow = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.MON3V3EGRHigh = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.MON3V3EGRLow = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.MON3V3JRHigh = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.MON3V3JRLow = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.MONPOSPWRRHigh = Convert::ConstantTo<ResistanceHigh>( 12000 );
    win32Structure.MONPOSPWRRLow = Convert::ConstantTo<ResistanceHigh>( 2400 );
    win32Structure.MON9VSTRRHigh = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.MON9VSTRRLow = Convert::ConstantTo<ResistanceHigh>( 2400 );
    win32Structure.MON9VREVRHigh = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.MON9VREVRLow = Convert::ConstantTo<ResistanceHigh>( 2400 );
    win32Structure.STRRHigh = Convert::ConstantTo<ResistanceHigh>( 12000 );
    win32Structure.STRRLow = Convert::ConstantTo<ResistanceHigh>( 12000 );
    win32Structure.REVRHigh = Convert::ConstantTo<ResistanceHigh>( 12000 );
    win32Structure.REVRLow = Convert::ConstantTo<ResistanceHigh>( 12000 );
    win32Structure.SNSPWRMONRHigh = Convert::ConstantTo<ResistanceHigh>( 12000 );
    win32Structure.SNSPWRMONRLow = Convert::ConstantTo<ResistanceHigh>( 2400 );
    win32Structure.SNSRHigh = Convert::ConstantTo<ResistanceHigh>( 12000 );
    win32Structure.SNSRLow = Convert::ConstantTo<ResistanceHigh>( 12000 );
    win32Structure.SNS4TO20MARHigh = Convert::ConstantTo<ResistanceHigh>( 0 );
    win32Structure.SNS4TO20MARLow = Convert::ConstantTo<ResistanceHigh>( 655000 );
    win32Structure.SNS4TO20MARSense = Convert::ConstantTo<ResistanceVeryLow>( 100 );
    win32Structure.SNSPT100RHigh = Convert::ConstantTo<ResistanceHigh>( 0 );
    win32Structure.SNSPT100RLow = Convert::ConstantTo<ResistanceHigh>( 655000 );
    win32Structure.TTLSwitchOnThreshold = Convert::ConstantTo<Voltage>( 2.8 );
    win32Structure.TTLSwitchOffThreshold = Convert::ConstantTo<Voltage>( 1.975 );
    // Off / unplugged voltage is 24 mV, so set threshold at 100 mV
    win32Structure.SimpleSwitchOffThreshold = Convert::ConstantTo<Voltage>( 0.100 );
    win32Structure.SNSVoltageToResistanceCoefficientM = Convert::ConstantTo<Gain>( 6.4903 );
    win32Structure.SNSVoltageToResistanceCoefficientC = Convert::ConstantTo<ResistanceVeryLow>( 3.7592 );
    win32Structure.SNSVoltageToResistanceCoefficientCIsPositive = Discrete::Off;
    win32Structure.SNSUnpluggedThresholdLow = Convert::ConstantTo<Voltage>( 0.3 );
    win32Structure.SNSUnpluggedThresholdHigh = Voltage::NotFitted;
    win32Structure.PT100UnpluggedThresholdLow = Voltage::NotFitted;
    win32Structure.PT100UnpluggedThresholdHigh = Convert::ConstantTo<Voltage>( 3.22 );
    win32Structure.GBDRIVERShunt = Convert::ConstantTo<ResistanceSuperLow>( 0.022 );
    win32Structure.GBDRIVE3V8GIRHigh = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.GBDRIVE3V8GIRLow = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.GBNEUTRALRShunt = Convert::ConstantTo<ResistanceSuperLow>( 0.022 );
    win32Structure.GBNEUTRAL3V8GIRHigh = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.GBNEUTRAL3V8GIRLow = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.GBBACKFLUSHRShunt = Convert::ConstantTo<ResistanceSuperLow>( 0.022 );
    win32Structure.GBBACKFLUSH3V8GIRHigh = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.GBBACKFLUSH3V8GIRLow = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.BiasVREF = Convert::ConstantTo<Voltage>( 4.56 );
    win32Structure.BiasPotInversion = Discrete::On;
    win32Structure.BiasRefRHigh = Convert::ConstantTo<Resistance>( 12000 );
    win32Structure.BiasPotR = Convert::ConstantTo<Resistance>( 10000 );
    win32Structure.ThrottleMonitorRShunt = Convert::ConstantTo<ResistanceVeryLow>( 100 );

    // EXTENSION 1.1
    // Values for the hardware-controlled Throttle Output Mode.
    win32Structure.ThrottleActuatorVoltageModePotValue = 0;
    win32Structure.ThrottleActuatorCurrentModePotValue = 65535;
    win32Structure.ThrottleVoltageModeMax = Convert::ConstantTo<Voltage>( 10.0 );
    win32Structure.ThrottleCurrentModeMin = Convert::ConstantTo<CurrentUltraLow>( 0.0 );
    win32Structure.ThrottleCurrentModeMax = Convert::ConstantTo<CurrentUltraLow>( 0.024 );
    win32Structure.ThrottleActuatorVREF = Convert::ConstantTo<Voltage>( 4.096 );
}
