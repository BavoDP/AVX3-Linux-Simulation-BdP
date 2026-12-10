/// Environment Hardware Table Memory Structure for the SDUapi.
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
///     -t Templates/Win32MemoryStructure.cpp.tmpl -d ../../Platform/HJTypes/Definitions/Types.xml -o Source/Generated/Win32SDUapiEnvironmentHardwareTable.cpp Definitions/SDUapiEnvironmentHardwareTable.xml
///

// Includes
#include <stdint.h>

#include "AVX3MemoryStructures/SDUapiEnvironmentHardwareTable.h"
#include "HJDataUtilities/Convert.h"
#include "HJConsoleApp/Configuration.h"

using namespace HamJet::Structures::AVX3MemoryStructures;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types;

// Local data
// Create SDUapiEnvironmentHardwareTable at file scope, with internal linkage to prevent others
// accessing it directly before it is initialised
static SDUapiEnvironmentHardwareTable win32Structure;


// Local functions
static void Init();

/// Get a pointer to a SDUapiEnvironmentHardwareTable.
/// The first time this method is called the table is populated according to Configuration options.
const SDUapiEnvironmentHardwareTable* SDUapiEnvironmentHardwareTable::Get()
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
    win32Structure.Header.Format.Major = SDUapiEnvironmentHardwareTable::FormatMajor;
    win32Structure.Header.Format.Minor = SDUapiEnvironmentHardwareTable::FormatMinor;

    // Set the length. Not strictly necessary for Win32 as the length check always returns true
    win32Structure.Header.Length = sizeof( SDUapiEnvironmentHardwareTable );

    // Set the fields
    win32Structure.MON48VCRHigh = Convert::ConstantTo<ResistanceHigh>( 47000 );
    win32Structure.MON48VCRLow = Convert::ConstantTo<ResistanceHigh>( 2400 );
    win32Structure.MON5VCRHigh = Convert::ConstantTo<ResistanceHigh>( 10000 );
    win32Structure.MON5VCRLow = Convert::ConstantTo<ResistanceHigh>( 10000 );
    win32Structure.InternalADCVREF = Convert::ConstantTo<Voltage>( 3.3 );
    win32Structure.APIADCVREF = Convert::ConstantTo<Voltage>( 2.5 );
    win32Structure.MONp15VIRHigh = Convert::ConstantTo<ResistanceHigh>( 10000 );
    win32Structure.MONp15VIRLow = Convert::ConstantTo<ResistanceHigh>( 10000 );
    win32Structure.MONp15VIGain = Convert::ConstantTo<Gain>( 1 );
    win32Structure.MONm15VIRHigh = Convert::ConstantTo<ResistanceHigh>( 10000 );
    win32Structure.MONm15VIRLow = Convert::ConstantTo<ResistanceHigh>( 10000 );
    win32Structure.MONm15VIGain = Convert::ConstantTo<Gain>( 1 );
    win32Structure.VINARHigh = Convert::ConstantTo<ResistanceHigh>( 0 );
    win32Structure.VINARLow = ResistanceHigh::Maximum;
    win32Structure.VINAGain = Convert::ConstantTo<Gain>( 1 );
    win32Structure.VINBRHigh = Convert::ConstantTo<ResistanceHigh>( 0 );
    win32Structure.VINBRLow = ResistanceHigh::Maximum;
    win32Structure.VINBGain = Convert::ConstantTo<Gain>( 1 );
    win32Structure.MON3V3IRHigh = Convert::ConstantTo<ResistanceHigh>( 0 );
    win32Structure.MON3V3IRLow = ResistanceHigh::Maximum;
    win32Structure.MON3V3IGain = Convert::ConstantTo<Gain>( 1 );
}
