/// Environment Hardware Table Memory Structure for the BIUmain.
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
///     -t Templates/Win32MemoryStructure.cpp.tmpl -d ../../Platform/HJTypes/Definitions/Types.xml -o Source/Generated/Win32BIUmainEnvironmentHardwareTable.cpp Definitions/BIUmainEnvironmentHardwareTable.xml
///

// Includes
#include <stdint.h>

#include "AVX3MemoryStructures/BIUmainEnvironmentHardwareTable.h"
#include "HJDataUtilities/Convert.h"
#include "HJConsoleApp/Configuration.h"

using namespace HamJet::Structures::AVX3MemoryStructures;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types;

// Local data
// Create BIUmainEnvironmentHardwareTable at file scope, with internal linkage to prevent others
// accessing it directly before it is initialised
static BIUmainEnvironmentHardwareTable win32Structure;


// Local functions
static void Init();

/// Get a pointer to a BIUmainEnvironmentHardwareTable.
/// The first time this method is called the table is populated according to Configuration options.
const BIUmainEnvironmentHardwareTable* BIUmainEnvironmentHardwareTable::Get()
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
    win32Structure.Header.Format.Major = BIUmainEnvironmentHardwareTable::FormatMajor;
    win32Structure.Header.Format.Minor = BIUmainEnvironmentHardwareTable::FormatMinor;

    // Set the length. Not strictly necessary for Win32 as the length check always returns true
    win32Structure.Header.Length = sizeof( BIUmainEnvironmentHardwareTable );

    // Set the fields
    win32Structure.MON48VRHigh = Convert::ConstantTo<ResistanceHigh>( 47000 );
    win32Structure.MON48VRLow = Convert::ConstantTo<ResistanceHigh>( 2400 );
    win32Structure.MON5VRHigh = Convert::ConstantTo<ResistanceHigh>( 10000 );
    win32Structure.MON5VRLow = Convert::ConstantTo<ResistanceHigh>( 10000 );
    win32Structure.MON5VEXTRHigh = Convert::ConstantTo<ResistanceHigh>( 10000 );
    win32Structure.MON5VEXTRLow = Convert::ConstantTo<ResistanceHigh>( 10000 );
    win32Structure.InternalADCVREF = Convert::ConstantTo<Voltage>( 3.3 );
    win32Structure.BTNNotPressedThreshold = Convert::ConstantTo<Voltage>( 1.5 );
    win32Structure.BTNPressedThreshold = Convert::ConstantTo<Voltage>( 0.5 );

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
    win32Structure.LAMP1BalancedIlluminationMax = UINT16_MAX;
    win32Structure.LAMP1BalancedIlluminationMin = 0;
    win32Structure.LAMP2BalancedIlluminationMax = UINT16_MAX;
    win32Structure.LAMP2BalancedIlluminationMin = 0;
    win32Structure.LAMP3BalancedIlluminationMax = UINT16_MAX;
    win32Structure.LAMP3BalancedIlluminationMin = 0;
    win32Structure.LAMP4BalancedIlluminationMax = UINT16_MAX;
    win32Structure.LAMP4BalancedIlluminationMin = 0;
    win32Structure.LAMP5BalancedIlluminationMax = UINT16_MAX;
    win32Structure.LAMP5BalancedIlluminationMin = 0;
    win32Structure.LAMP6BalancedIlluminationMax = UINT16_MAX;
    win32Structure.LAMP6BalancedIlluminationMin = 0;
    win32Structure.LAMP7BalancedIlluminationMax = UINT16_MAX;
    win32Structure.LAMP7BalancedIlluminationMin = 0;
    win32Structure.TRACKBAR1BalancedIlluminationMax = UINT16_MAX;
    win32Structure.TRACKBAR1BalancedIlluminationMin = 0;
    win32Structure.TRACKBAR2BalancedIlluminationMax = UINT16_MAX;
    win32Structure.TRACKBAR2BalancedIlluminationMin = 0;
    win32Structure.TRACKBAR3BalancedIlluminationMax = UINT16_MAX;
    win32Structure.TRACKBAR3BalancedIlluminationMin = 0;
    win32Structure.TRACKBAR4BalancedIlluminationMax = UINT16_MAX;
    win32Structure.TRACKBAR4BalancedIlluminationMin = 0;

    // EXTENSION 1.2
    // Extended Illumination balancing values (Separate A/B Control)
    win32Structure.BTN1ABalancedIlluminationMax = UINT16_MAX;
    win32Structure.BTN1ABalancedIlluminationMin = 0;
    win32Structure.BTN1BBalancedIlluminationMax = UINT16_MAX;
    win32Structure.BTN1BBalancedIlluminationMin = 0;
    win32Structure.BTN2ABalancedIlluminationMax = UINT16_MAX;
    win32Structure.BTN2ABalancedIlluminationMin = 0;
    win32Structure.BTN2BBalancedIlluminationMax = UINT16_MAX;
    win32Structure.BTN2BBalancedIlluminationMin = 0;
    win32Structure.BTN3ABalancedIlluminationMax = UINT16_MAX;
    win32Structure.BTN3ABalancedIlluminationMin = 0;
    win32Structure.BTN3BBalancedIlluminationMax = UINT16_MAX;
    win32Structure.BTN3BBalancedIlluminationMin = 0;
    win32Structure.BTN4ABalancedIlluminationMax = UINT16_MAX;
    win32Structure.BTN4ABalancedIlluminationMin = 0;
    win32Structure.BTN4BBalancedIlluminationMax = UINT16_MAX;
    win32Structure.BTN4BBalancedIlluminationMin = 0;
    win32Structure.BTN5ABalancedIlluminationMax = UINT16_MAX;
    win32Structure.BTN5ABalancedIlluminationMin = 0;
    win32Structure.BTN5BBalancedIlluminationMax = UINT16_MAX;
    win32Structure.BTN5BBalancedIlluminationMin = 0;
    win32Structure.BTN6ABalancedIlluminationMax = UINT16_MAX;
    win32Structure.BTN6ABalancedIlluminationMin = 0;
    win32Structure.BTN6BBalancedIlluminationMax = UINT16_MAX;
    win32Structure.BTN6BBalancedIlluminationMin = 0;
    win32Structure.BTN7ABalancedIlluminationMax = UINT16_MAX;
    win32Structure.BTN7ABalancedIlluminationMin = 0;
    win32Structure.BTN7BBalancedIlluminationMax = UINT16_MAX;
    win32Structure.BTN7BBalancedIlluminationMin = 0;
    win32Structure.BTN8ABalancedIlluminationMax = UINT16_MAX;
    win32Structure.BTN8ABalancedIlluminationMin = 0;
    win32Structure.BTN8BBalancedIlluminationMax = UINT16_MAX;
    win32Structure.BTN8BBalancedIlluminationMin = 0;
    win32Structure.LAMP1ABalancedIlluminationMax = UINT16_MAX;
    win32Structure.LAMP1ABalancedIlluminationMin = 0;
    win32Structure.LAMP1BBalancedIlluminationMax = UINT16_MAX;
    win32Structure.LAMP1BBalancedIlluminationMin = 0;
    win32Structure.LAMP3ABalancedIlluminationMax = UINT16_MAX;
    win32Structure.LAMP3ABalancedIlluminationMin = 0;
    win32Structure.LAMP3BBalancedIlluminationMax = UINT16_MAX;
    win32Structure.LAMP3BBalancedIlluminationMin = 0;
    win32Structure.LAMP4ABalancedIlluminationMax = UINT16_MAX;
    win32Structure.LAMP4ABalancedIlluminationMin = 0;
    win32Structure.LAMP4BBalancedIlluminationMax = UINT16_MAX;
    win32Structure.LAMP4BBalancedIlluminationMin = 0;
}
