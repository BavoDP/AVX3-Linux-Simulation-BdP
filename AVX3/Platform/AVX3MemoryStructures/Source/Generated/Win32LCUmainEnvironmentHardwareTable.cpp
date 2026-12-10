/// Environment Hardware Table Memory Structure for the LCUmain.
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
///     -t Templates/Win32MemoryStructure.cpp.tmpl -d ../../Platform/HJTypes/Definitions/Types.xml -o Source/Generated/Win32LCUmainEnvironmentHardwareTable.cpp Definitions/LCUmainEnvironmentHardwareTable.xml
///

// Includes
#include <stdint.h>

#include "AVX3MemoryStructures/LCUmainEnvironmentHardwareTable.h"
#include "HJDataUtilities/Convert.h"
#include "HJConsoleApp/Configuration.h"

using namespace HamJet::Structures::AVX3MemoryStructures;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types;

// Local data
// Create LCUmainEnvironmentHardwareTable at file scope, with internal linkage to prevent others
// accessing it directly before it is initialised
static LCUmainEnvironmentHardwareTable win32Structure;


// Local functions
static void Init();

/// Get a pointer to a LCUmainEnvironmentHardwareTable.
/// The first time this method is called the table is populated according to Configuration options.
const LCUmainEnvironmentHardwareTable* LCUmainEnvironmentHardwareTable::Get()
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
    win32Structure.Header.Format.Major = LCUmainEnvironmentHardwareTable::FormatMajor;
    win32Structure.Header.Format.Minor = LCUmainEnvironmentHardwareTable::FormatMinor;

    // Set the length. Not strictly necessary for Win32 as the length check always returns true
    win32Structure.Header.Length = sizeof( LCUmainEnvironmentHardwareTable );

    // Set the fields
    win32Structure.InternalADCVREF = Convert::ConstantTo<Voltage>( 3.3 );
    win32Structure.MON5VRHigh = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.MON5VRLow = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.MONBKLIGHTRHigh = Convert::ConstantTo<ResistanceHigh>( 169000 );
    win32Structure.MONBKLIGHTRLow = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.MON24VRHigh = Convert::ConstantTo<ResistanceHigh>( 169000 );
    win32Structure.MON24VRLow = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.BTNNotPressedThreshold = Convert::ConstantTo<Voltage>( 1.5 );
    win32Structure.BTNPressedThreshold = Convert::ConstantTo<Voltage>( 0.5 );
    win32Structure.LED1to3BalancedIlluminationMax = UINT16_MAX;
    win32Structure.LED1to3BalancedIlluminationMin = 0;
    win32Structure.LED4BalancedIlluminationMax = UINT16_MAX;
    win32Structure.LED4BalancedIlluminationMin = 0;
    win32Structure.LED5to7and19BalancedIlluminationMax = UINT16_MAX;
    win32Structure.LED5to7and19BalancedIlluminationMin = 0;
    win32Structure.LED8to10BalancedIlluminationMax = UINT16_MAX;
    win32Structure.LED8to10BalancedIlluminationMin = 0;
    win32Structure.LED11to13and20BalancedIlluminationMax = UINT16_MAX;
    win32Structure.LED11to13and20BalancedIlluminationMin = 0;
    win32Structure.LED14BalancedIlluminationMax = UINT16_MAX;
    win32Structure.LED14BalancedIlluminationMin = 0;
    win32Structure.LED15BalancedIlluminationMax = UINT16_MAX;
    win32Structure.LED15BalancedIlluminationMin = 0;
    win32Structure.LED16BalancedIlluminationMax = UINT16_MAX;
    win32Structure.LED16BalancedIlluminationMin = 0;
    win32Structure.LED17BalancedIlluminationMax = UINT16_MAX;
    win32Structure.LED17BalancedIlluminationMin = 0;
    win32Structure.LED18BalancedIlluminationMax = UINT16_MAX;
    win32Structure.LED18BalancedIlluminationMin = 0;
    win32Structure.LCDK1BalancedIlluminationMax = UINT16_MAX;
    win32Structure.LCDK1BalancedIlluminationMin = 0;
    win32Structure.LCDK2BalancedIlluminationMax = UINT16_MAX;
    win32Structure.LCDK2BalancedIlluminationMin = 0;

    // EXTENSION 1.1
    // QVGA Screen Configuration options. Required to support variants of the LCD.
    win32Structure.LCDWidth = 320;
    win32Structure.LCDHeight = 240;
    win32Structure.LCDHCycle = 408;
    win32Structure.LCDHOffset = 70;
    win32Structure.LCDHSync0 = 0;
    win32Structure.LCDHSync1 = 1;
    win32Structure.LCDVCycle = 263;
    win32Structure.LCDVOffset = 13;
    win32Structure.LCDVSync0 = 0;
    win32Structure.LCDVSync1 = 1;
    win32Structure.LCDRGBSwizzle = 0;
    win32Structure.LCDPixelClockDivider = 9;
    win32Structure.LCDPixelClockPolarity = 0;
    win32Structure.LCDBacklightOnDelay = 150;
}
