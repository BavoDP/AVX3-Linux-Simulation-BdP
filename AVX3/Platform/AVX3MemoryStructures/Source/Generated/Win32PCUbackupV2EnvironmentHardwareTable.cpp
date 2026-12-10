/// Environment Hardware Table Memory Structure for the PCUbackup-V2.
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
///     -t Templates/Win32MemoryStructure.cpp.tmpl -d ../../Platform/HJTypes/Definitions/Types.xml -o Source/Generated/Win32PCUbackupV2EnvironmentHardwareTable.cpp Definitions/PCUbackupV2EnvironmentHardwareTable.xml
///

// Includes
#include <stdint.h>

#include "AVX3MemoryStructures/PCUbackupV2EnvironmentHardwareTable.h"
#include "HJDataUtilities/Convert.h"
#include "HJConsoleApp/Configuration.h"

using namespace HamJet::Structures::AVX3MemoryStructures;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types;

// Local data
// Create PCUbackupV2EnvironmentHardwareTable at file scope, with internal linkage to prevent others
// accessing it directly before it is initialised
static PCUbackupV2EnvironmentHardwareTable win32Structure;


// Local functions
static void Init();

/// Get a pointer to a PCUbackupV2EnvironmentHardwareTable.
/// The first time this method is called the table is populated according to Configuration options.
const PCUbackupV2EnvironmentHardwareTable* PCUbackupV2EnvironmentHardwareTable::Get()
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
    win32Structure.Header.Format.Major = PCUbackupV2EnvironmentHardwareTable::FormatMajor;
    win32Structure.Header.Format.Minor = PCUbackupV2EnvironmentHardwareTable::FormatMinor;

    // Set the length. Not strictly necessary for Win32 as the length check always returns true
    win32Structure.Header.Length = sizeof( PCUbackupV2EnvironmentHardwareTable );

    // Set the fields
    win32Structure.InternalADCVREF = Convert::ConstantTo<Voltage>( 3.3 );
    win32Structure.MON5VBKRHigh = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.MON5VBKRLow = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.MON5VIARHigh = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.MON5VIARLow = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.MON5VIBRHigh = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.MON5VIBRLow = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.BACKUPBUS48VRShunt = Convert::ConstantTo<ResistanceSuperLow>( 0.022 );
    win32Structure.BACKUPBUS5VBKIRHigh = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.BACKUPBUS5VBKIRLow = Convert::ConstantTo<ResistanceHigh>( 15000 );
}
