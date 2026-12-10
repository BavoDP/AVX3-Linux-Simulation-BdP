/// Environment Hardware Table Memory Structure for the JCUmain.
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
///     -t Templates/Win32MemoryStructure.cpp.tmpl -d ../../Platform/HJTypes/Definitions/Types.xml -o Source/Generated/Win32JCUmainEnvironmentHardwareTable.cpp Definitions/JCUmainEnvironmentHardwareTable.xml
///

// Includes
#include <stdint.h>

#include "AVX3MemoryStructures/JCUmainEnvironmentHardwareTable.h"
#include "HJDataUtilities/Convert.h"
#include "HJConsoleApp/Configuration.h"

using namespace HamJet::Structures::AVX3MemoryStructures;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types;

// Local data
// Create JCUmainEnvironmentHardwareTable at file scope, with internal linkage to prevent others
// accessing it directly before it is initialised
static JCUmainEnvironmentHardwareTable win32Structure;


// Local functions
static void Init();

/// Get a pointer to a JCUmainEnvironmentHardwareTable.
/// The first time this method is called the table is populated according to Configuration options.
const JCUmainEnvironmentHardwareTable* JCUmainEnvironmentHardwareTable::Get()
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
    win32Structure.Header.Format.Major = JCUmainEnvironmentHardwareTable::FormatMajor;
    win32Structure.Header.Format.Minor = JCUmainEnvironmentHardwareTable::FormatMinor;

    // Set the length. Not strictly necessary for Win32 as the length check always returns true
    win32Structure.Header.Length = sizeof( JCUmainEnvironmentHardwareTable );

    // Set the fields
    win32Structure.MON48VRHigh = Convert::ConstantTo<ResistanceHigh>( 94000 );
    win32Structure.MON48VRLow = Convert::ConstantTo<ResistanceHigh>( 5100 );
    win32Structure.MON5VRHigh = Convert::ConstantTo<ResistanceHigh>( 10000 );
    win32Structure.MON5VRLow = Convert::ConstantTo<ResistanceHigh>( 10000 );
    win32Structure.MON13V6RHigh = Convert::ConstantTo<ResistanceHigh>( 47000 );
    win32Structure.MON13V6RLow = Convert::ConstantTo<ResistanceHigh>( 10000 );
    // Value changed for 117022C
    win32Structure.MON12VRHigh =  ResistanceHigh::NotFitted;
    // Value changed for 117022C
    win32Structure.MON12VRLow =  ResistanceHigh::NotFitted;
    win32Structure.MONPOS5VRHigh = Convert::ConstantTo<ResistanceHigh>( 10000 );
    win32Structure.MONPOS5VRLow = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.STRRHigh = Convert::ConstantTo<ResistanceHigh>( 10000 );
    win32Structure.STRRLow = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.REVRHigh = Convert::ConstantTo<ResistanceHigh>( 10000 );
    win32Structure.REVRLow = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.MONSNS5VRHigh = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.MONSNS5VRLow = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.MONJHPU5VRHigh = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.MONJHPU5VRLow = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.MONFLEX12VRHigh = Convert::ConstantTo<ResistanceHigh>( 47000 );
    win32Structure.MONFLEX12VRLow = Convert::ConstantTo<ResistanceHigh>( 10000 );
    win32Structure.MONRPM12VRHigh = Convert::ConstantTo<ResistanceHigh>( 47000 );
    win32Structure.MONRPM12VRLow = Convert::ConstantTo<ResistanceHigh>( 10000 );
    win32Structure.FLEX4TO20MARSense = Convert::ConstantTo<ResistanceVeryLow>( 100 );
    win32Structure.FLEX4TO20MAGain = Convert::ConstantTo<Gain>( 1.24 );
    // Value changed for 117022C
    win32Structure.JHPUTEMPRHigh = Convert::ConstantTo<ResistanceHigh>( 5100 );
    // Value changed for 117022C
    win32Structure.JHPUTEMPRLow = Convert::ConstantTo<ResistanceHigh>( 100000 );
    win32Structure.JHPUTEMPGain = Convert::ConstantTo<Gain>( 2.5 );
    // Value changed for 117022C
    win32Structure.JHPULVLRHigh = Convert::ConstantTo<ResistanceHigh>( 5100 );
    // Value changed for 117022C
    win32Structure.JHPULVLRLow = Convert::ConstantTo<ResistanceHigh>( 100000 );
    win32Structure.JHPULVLGain = Convert::ConstantTo<Gain>( 1 );
    // Value changed for 117022C
    win32Structure.BRNGLVLRHigh = Convert::ConstantTo<ResistanceHigh>( 5100 );
    // Value changed for 117022C
    win32Structure.BRNGLVLRLow = Convert::ConstantTo<ResistanceHigh>( 100000 );
    win32Structure.BRNGLVLGain = Convert::ConstantTo<Gain>( 1 );
    win32Structure.DeprecatedFLEXRESCoefficienta2 = Gain::NotFitted;
    win32Structure.DeprecatedFLEXRESCoefficientb1 = Gain::NotFitted;
    win32Structure.DeprecatedFLEXRESCoefficientc0 = Gain::NotFitted;
    win32Structure.InternalADCVREF = Convert::ConstantTo<Voltage>( 3.3 );
    win32Structure.SNSSTRPORTRShunt = Convert::ConstantTo<ResistanceSuperLow>( 0.100 );
    win32Structure.SNSSTRSTBDRShunt = Convert::ConstantTo<ResistanceSuperLow>( 0.100 );
    win32Structure.SNSREVUPRShunt = Convert::ConstantTo<ResistanceSuperLow>( 0.100 );
    win32Structure.SNSREVDNRShunt = Convert::ConstantTo<ResistanceSuperLow>( 0.100 );

    // EXTENSION 1.1
    // Single-Board JCU (117022) Rev B/C
    win32Structure.FLEX4TO20MARHigh = Convert::ConstantTo<ResistanceHigh>( 5100 );
    win32Structure.FLEX4TO20MARLow = Convert::ConstantTo<ResistanceHigh>( 100000 );

    // EXTENSION 1.2
    // Single-Board JCU (117022) Rev B/C
    // For JCU 117022A Schematic "117022A_AVX3_JCU_SensorsJHPU.SchDoc"
    // - Off (OPEN - Oil OK) = 1.96V
    // - On (CLOSED - Oil Low Warning) = 2.77V
    // - Unplugged/Fault = 3.3V
    // These values also apply to ALL versions of 117019 Schematic (I believe).
    // 
    // For JCU 117022B0/C0 Schematic "117022B/C0_AVX3_JCU_ChannelIsolation.SchDoc"
    // - Off (OPEN - Oil OK) = 1.70V
    // - Unplugged/Fault = 2.25V
    // - On (CLOSED - Oil Low Warning) = 3.3V
    // 
    // Due to the closeness of the 117019/117022A 'Off' Level (1.96V) and the 117022B/C 'Fault' Level (2.25V), we cannot
    // use Thresholds that will safely distinguish these states for ALL versions of PCBA. Therefore these must now come
    // from Environment Hardware Tables.
    win32Structure.TTLSwitchOnThreshold = Convert::ConstantTo<Voltage>( 2.8 );
    win32Structure.TTLSwitchOffThreshold = Convert::ConstantTo<Voltage>( 1.975 );

    // EXTENSION 1.3
    // Previously the table included transfer function values to convert the FLEXRES ADC reading to a temperature.
    // This is dependent on the sensor plugged in which could change, so this does not belong in the Hardware Table.
    // The following entries have been marked as deprecated:
    // - DeprecatedFLEXRESCoefficientc0
    // - DeprecatedFLEXRESCoefficientb1
    // - DeprecatedFLEXRESCoefficienta2
    // 
    // In place of these the Hardware Table now includes parameters needed to convert the voltage at the ADC pin into a
    // resistance. Coefficients for conversion of Resistance to Temperature are provided by other means (e.g. in the Node Record).
    // See "\\HAMCTL\Information Libraries\Activities Library\Asset Activities\Control Systems\AVX3\Development\Design\
    // 2016-04 Schematic Reviews\Work\JCU-117022-C0-20180116\HW Tables And Sensor Transfer Functions.xlsx"
    win32Structure.FLEXRESVoltageToResistanceCoefficientC = Convert::ConstantTo<ResistanceVeryLow>( 90.42 );
    win32Structure.FLEXRESVoltageToResistanceCoefficientM = Convert::ConstantTo<Gain>( 1.544 );
    // Off / unplugged voltage is 24 mV, so set threshold at 100 mV
    win32Structure.SimpleSwitchOffThreshold = Convert::ConstantTo<Voltage>( 0.100 );
    win32Structure.FLEX4TO20MAUnpluggedThresholdLow = Convert::ConstantTo<Voltage>( 0.3 );
    win32Structure.FLEX4TO20MAUnpluggedThresholdHigh = Voltage::NotFitted;
    win32Structure.FLEXRESUnpluggedThresholdLow = Voltage::NotFitted;
    win32Structure.FLEXRESUnpluggedThresholdHigh = Convert::ConstantTo<Voltage>( 3.22 );
}
