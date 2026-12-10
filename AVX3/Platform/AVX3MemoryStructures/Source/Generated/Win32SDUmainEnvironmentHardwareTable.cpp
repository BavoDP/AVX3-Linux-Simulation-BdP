/// Environment Hardware Table Memory Structure for the SDUmain.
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
///     -t Templates/Win32MemoryStructure.cpp.tmpl -d ../../Platform/HJTypes/Definitions/Types.xml -o Source/Generated/Win32SDUmainEnvironmentHardwareTable.cpp Definitions/SDUmainEnvironmentHardwareTable.xml
///

// Includes
#include <stdint.h>

#include "AVX3MemoryStructures/SDUmainEnvironmentHardwareTable.h"
#include "HJDataUtilities/Convert.h"
#include "HJConsoleApp/Configuration.h"

using namespace HamJet::Structures::AVX3MemoryStructures;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types;

// Local data
// Create SDUmainEnvironmentHardwareTable at file scope, with internal linkage to prevent others
// accessing it directly before it is initialised
static SDUmainEnvironmentHardwareTable win32Structure;


// Local functions
static void Init();

/// Get a pointer to a SDUmainEnvironmentHardwareTable.
/// The first time this method is called the table is populated according to Configuration options.
const SDUmainEnvironmentHardwareTable* SDUmainEnvironmentHardwareTable::Get()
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
    win32Structure.Header.Format.Major = SDUmainEnvironmentHardwareTable::FormatMajor;
    win32Structure.Header.Format.Minor = SDUmainEnvironmentHardwareTable::FormatMinor;

    // Set the length. Not strictly necessary for Win32 as the length check always returns true
    win32Structure.Header.Length = sizeof( SDUmainEnvironmentHardwareTable );

    // Set the fields
    win32Structure.MON48VRHigh = Convert::ConstantTo<ResistanceHigh>( 47000 );
    win32Structure.MON48VRLow = Convert::ConstantTo<ResistanceHigh>( 2400 );
    win32Structure.MON5VRHigh = Convert::ConstantTo<ResistanceHigh>( 10000 );
    win32Structure.MON5VRLow = Convert::ConstantTo<ResistanceHigh>( 10000 );
    win32Structure.MON5VSRHigh = Convert::ConstantTo<ResistanceHigh>( 10000 );
    win32Structure.MON5VSRLow = Convert::ConstantTo<ResistanceHigh>( 10000 );
    win32Structure.InternalADCVREF = Convert::ConstantTo<Voltage>( 3.3 );
    win32Structure.BTNNotPressedThreshold = Convert::ConstantTo<Voltage>( 1.5 );
    win32Structure.BTNPressedThreshold = Convert::ConstantTo<Voltage>( 0.5 );
    win32Structure.BEEPIRShunt = Convert::ConstantTo<ResistanceVeryLow>( 10 );

    // EXTENSION 1.1
    // Illumination balancing values
    win32Structure.BTN1BalancedIlluminationMax = UINT16_MAX;
    win32Structure.BTN1BalancedIlluminationMin = 0;
    win32Structure.BTN2BalancedIlluminationMax = UINT16_MAX;
    win32Structure.BTN2BalancedIlluminationMin = 0;
    win32Structure.BTN3BalancedIlluminationMax = UINT16_MAX;
    win32Structure.BTN3BalancedIlluminationMin = 0;
    win32Structure.BTN4BalancedIlluminationMax = UINT16_MAX;
    win32Structure.BTN4BalancedIlluminationMin = 0;
    win32Structure.BTN5BalancedIlluminationMax = UINT16_MAX;
    win32Structure.BTN5BalancedIlluminationMin = 0;
    win32Structure.BTN6BalancedIlluminationMax = UINT16_MAX;
    win32Structure.BTN6BalancedIlluminationMin = 0;
    win32Structure.BTN7BalancedIlluminationMax = UINT16_MAX;
    win32Structure.BTN7BalancedIlluminationMin = 0;
    win32Structure.BTN8BalancedIlluminationMax = UINT16_MAX;
    win32Structure.BTN8BalancedIlluminationMin = 0;
    win32Structure.BTN9BalancedIlluminationMax = UINT16_MAX;
    win32Structure.BTN9BalancedIlluminationMin = 0;
    win32Structure.BTN10BalancedIlluminationMax = UINT16_MAX;
    win32Structure.BTN10BalancedIlluminationMin = 0;
}
