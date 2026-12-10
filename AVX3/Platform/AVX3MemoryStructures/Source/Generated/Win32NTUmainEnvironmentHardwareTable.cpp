/// Environment Hardware Table Memory Structure for the NTUmain.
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
///     -t Templates/Win32MemoryStructure.cpp.tmpl -d ../../Platform/HJTypes/Definitions/Types.xml -o Source/Generated/Win32NTUmainEnvironmentHardwareTable.cpp Definitions/NTUmainEnvironmentHardwareTable.xml
///

// Includes
#include <stdint.h>

#include "AVX3MemoryStructures/NTUmainEnvironmentHardwareTable.h"
#include "HJDataUtilities/Convert.h"
#include "HJConsoleApp/Configuration.h"

using namespace HamJet::Structures::AVX3MemoryStructures;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types;

// Local data
// Create NTUmainEnvironmentHardwareTable at file scope, with internal linkage to prevent others
// accessing it directly before it is initialised
static NTUmainEnvironmentHardwareTable win32Structure;


// Local functions
static void Init();

/// Get a pointer to a NTUmainEnvironmentHardwareTable.
/// The first time this method is called the table is populated according to Configuration options.
const NTUmainEnvironmentHardwareTable* NTUmainEnvironmentHardwareTable::Get()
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
    win32Structure.Header.Format.Major = NTUmainEnvironmentHardwareTable::FormatMajor;
    win32Structure.Header.Format.Minor = NTUmainEnvironmentHardwareTable::FormatMinor;

    // Set the length. Not strictly necessary for Win32 as the length check always returns true
    win32Structure.Header.Length = sizeof( NTUmainEnvironmentHardwareTable );

    // Set the fields
    win32Structure.MON48VRHigh = Convert::ConstantTo<ResistanceHigh>( 47000 );
    win32Structure.MON48VRLow = Convert::ConstantTo<ResistanceHigh>( 2400 );
    win32Structure.MON5VRHigh = Convert::ConstantTo<ResistanceHigh>( 10000 );
    win32Structure.MON5VRLow = Convert::ConstantTo<ResistanceHigh>( 10000 );
    win32Structure.InternalADCVREF = Convert::ConstantTo<Voltage>( 3.3 );
    win32Structure.MONSTNIN48VRShunt = Convert::ConstantTo<ResistanceSuperLow>( 0.050 );
    win32Structure.MONSTNOUT48VRShunt = Convert::ConstantTo<ResistanceSuperLow>( 0.050 );
    win32Structure.MONSTNOUT5VRHigh = Convert::ConstantTo<ResistanceHigh>( 10000 );
    win32Structure.MONSTNOUT5VRLow = Convert::ConstantTo<ResistanceHigh>( 10000 );
    win32Structure.MONSTNOUT5VRShunt = Convert::ConstantTo<ResistanceSuperLow>( 0 );
}
