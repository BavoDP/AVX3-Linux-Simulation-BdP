/// Environment Hardware Table Memory Structure for the GPIUmain.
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
///     -t Templates/Win32MemoryStructure.cpp.tmpl -d ../../Platform/HJTypes/Definitions/Types.xml -o Source/Generated/Win32GPIUmainEnvironmentHardwareTable.cpp Definitions/GPIUmainEnvironmentHardwareTable.xml
///

// Includes
#include <stdint.h>

#include "AVX3MemoryStructures/GPIUmainEnvironmentHardwareTable.h"
#include "HJDataUtilities/Convert.h"
#include "HJConsoleApp/Configuration.h"

using namespace HamJet::Structures::AVX3MemoryStructures;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types;

// Local data
// Create GPIUmainEnvironmentHardwareTable at file scope, with internal linkage to prevent others
// accessing it directly before it is initialised
static GPIUmainEnvironmentHardwareTable win32Structure;


// Local functions
static void Init();

/// Get a pointer to a GPIUmainEnvironmentHardwareTable.
/// The first time this method is called the table is populated according to Configuration options.
const GPIUmainEnvironmentHardwareTable* GPIUmainEnvironmentHardwareTable::Get()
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
    win32Structure.Header.Format.Major = GPIUmainEnvironmentHardwareTable::FormatMajor;
    win32Structure.Header.Format.Minor = GPIUmainEnvironmentHardwareTable::FormatMinor;

    // Set the length. Not strictly necessary for Win32 as the length check always returns true
    win32Structure.Header.Length = sizeof( GPIUmainEnvironmentHardwareTable );

    // Set the fields
    win32Structure.InternalADCVREF = Convert::ConstantTo<Voltage>( 3.3 );
    win32Structure.MON48VRHigh = Convert::ConstantTo<ResistanceHigh>( 47000 );
    win32Structure.MON48VRLow = Convert::ConstantTo<ResistanceHigh>( 2400 );
    win32Structure.MON5VRHigh = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.MON5VRLow = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.MON3V3MRHigh = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.MON3V3MRLow = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.AIOMonitorADCVREF = Convert::ConstantTo<Voltage>( 2.5 );
    win32Structure.AIOMON14V7RHigh = Convert::ConstantTo<ResistanceHigh>( 10000 );
    win32Structure.AIOMON14V7RLow = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.AIN1RShunt = Convert::ConstantTo<ResistanceVeryLow>( 100 );
    win32Structure.AIN2RShunt = Convert::ConstantTo<ResistanceVeryLow>( 100 );
    win32Structure.AIOMonitorRShunt = Convert::ConstantTo<ResistanceVeryLow>( 100 );
}
