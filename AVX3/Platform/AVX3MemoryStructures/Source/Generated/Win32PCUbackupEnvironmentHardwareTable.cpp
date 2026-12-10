/// Environment Hardware Table Memory Structure for the PCUbackup.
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
///     -t Templates/Win32MemoryStructure.cpp.tmpl -d ../../Platform/HJTypes/Definitions/Types.xml -o Source/Generated/Win32PCUbackupEnvironmentHardwareTable.cpp Definitions/PCUbackupEnvironmentHardwareTable.xml
///

// Includes
#include <stdint.h>

#include "AVX3MemoryStructures/PCUbackupEnvironmentHardwareTable.h"
#include "HJDataUtilities/Convert.h"
#include "HJConsoleApp/Configuration.h"

using namespace HamJet::Structures::AVX3MemoryStructures;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types;

// Local data
// Create PCUbackupEnvironmentHardwareTable at file scope, with internal linkage to prevent others
// accessing it directly before it is initialised
static PCUbackupEnvironmentHardwareTable win32Structure;


// Local functions
static void Init();

/// Get a pointer to a PCUbackupEnvironmentHardwareTable.
/// The first time this method is called the table is populated according to Configuration options.
const PCUbackupEnvironmentHardwareTable* PCUbackupEnvironmentHardwareTable::Get()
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
    win32Structure.Header.Format.Major = PCUbackupEnvironmentHardwareTable::FormatMajor;
    win32Structure.Header.Format.Minor = PCUbackupEnvironmentHardwareTable::FormatMinor;

    // Set the length. Not strictly necessary for Win32 as the length check always returns true
    win32Structure.Header.Length = sizeof( PCUbackupEnvironmentHardwareTable );

    // Set the fields
    win32Structure.InternalADCVREF = Convert::ConstantTo<Voltage>( 3.3 );
    win32Structure.MON5VBKRHigh = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.MON5VBKRLow = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.MON48VBKRHigh = Convert::ConstantTo<ResistanceHigh>( 47000 );
    win32Structure.MON48VBKRLow = Convert::ConstantTo<ResistanceHigh>( 2400 );
    win32Structure.BACKUPBUS48VRShunt = Convert::ConstantTo<ResistanceSuperLow>( 0.022 );
}
