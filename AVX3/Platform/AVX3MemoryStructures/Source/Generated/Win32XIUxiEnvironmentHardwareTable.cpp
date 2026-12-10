/// Environment Hardware Table Memory Structure for the XIUxi.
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
///     -t Templates/Win32MemoryStructure.cpp.tmpl -d ../../Platform/HJTypes/Definitions/Types.xml -o Source/Generated/Win32XIUxiEnvironmentHardwareTable.cpp Definitions/XIUxiEnvironmentHardwareTable.xml
///

// Includes
#include <stdint.h>

#include "AVX3MemoryStructures/XIUxiEnvironmentHardwareTable.h"
#include "HJDataUtilities/Convert.h"
#include "HJConsoleApp/Configuration.h"

using namespace HamJet::Structures::AVX3MemoryStructures;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types;

// Local data
// Create XIUxiEnvironmentHardwareTable at file scope, with internal linkage to prevent others
// accessing it directly before it is initialised
static XIUxiEnvironmentHardwareTable win32Structure;


// Local functions
static void Init();

/// Get a pointer to a XIUxiEnvironmentHardwareTable.
/// The first time this method is called the table is populated according to Configuration options.
const XIUxiEnvironmentHardwareTable* XIUxiEnvironmentHardwareTable::Get()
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
    win32Structure.Header.Format.Major = XIUxiEnvironmentHardwareTable::FormatMajor;
    win32Structure.Header.Format.Minor = XIUxiEnvironmentHardwareTable::FormatMinor;

    // Set the length. Not strictly necessary for Win32 as the length check always returns true
    win32Structure.Header.Length = sizeof( XIUxiEnvironmentHardwareTable );

    // Set the fields
    win32Structure.MON5VABRHigh = Convert::ConstantTo<ResistanceHigh>( 10000 );
    win32Structure.MON5VABRLow = Convert::ConstantTo<ResistanceHigh>( 10000 );
    win32Structure.MON5VXRHigh = Convert::ConstantTo<ResistanceHigh>( 10000 );
    win32Structure.MON5VXRLow = Convert::ConstantTo<ResistanceHigh>( 10000 );
    win32Structure.ILLUMINATIONREFRShunt = Convert::ConstantTo<ResistanceSuperLow>( 1 );
    win32Structure.ILLUMINATIONAINRShunt = Convert::ConstantTo<ResistanceSuperLow>( 0 );
    win32Structure.ILLUMINATIONAINRHigh = Convert::ConstantTo<ResistanceHigh>( 10000 );
    win32Structure.ILLUMINATIONAINRLow = Convert::ConstantTo<ResistanceHigh>( 10000 );
    win32Structure.InternalADCVREF = Convert::ConstantTo<Voltage>( 3.3 );
}
