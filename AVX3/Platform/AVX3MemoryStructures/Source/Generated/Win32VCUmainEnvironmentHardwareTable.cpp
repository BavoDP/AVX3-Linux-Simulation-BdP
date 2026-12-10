/// Environment Hardware Table Memory Structure for the VCUmain.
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
///     -t Templates/Win32MemoryStructure.cpp.tmpl -d ../../Platform/HJTypes/Definitions/Types.xml -o Source/Generated/Win32VCUmainEnvironmentHardwareTable.cpp Definitions/VCUmainEnvironmentHardwareTable.xml
///

// Includes
#include <stdint.h>

#include "AVX3MemoryStructures/VCUmainEnvironmentHardwareTable.h"
#include "HJDataUtilities/Convert.h"
#include "HJConsoleApp/Configuration.h"

using namespace HamJet::Structures::AVX3MemoryStructures;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types;

// Local data
// Create VCUmainEnvironmentHardwareTable at file scope, with internal linkage to prevent others
// accessing it directly before it is initialised
static VCUmainEnvironmentHardwareTable win32Structure;


// Local functions
static void Init();

/// Get a pointer to a VCUmainEnvironmentHardwareTable.
/// The first time this method is called the table is populated according to Configuration options.
const VCUmainEnvironmentHardwareTable* VCUmainEnvironmentHardwareTable::Get()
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
    win32Structure.Header.Format.Major = VCUmainEnvironmentHardwareTable::FormatMajor;
    win32Structure.Header.Format.Minor = VCUmainEnvironmentHardwareTable::FormatMinor;

    // Set the length. Not strictly necessary for Win32 as the length check always returns true
    win32Structure.Header.Length = sizeof( VCUmainEnvironmentHardwareTable );

    // Set the fields
    win32Structure.MON48VRHigh = Convert::ConstantTo<ResistanceHigh>( 47000 );
    win32Structure.MON48VRLow = Convert::ConstantTo<ResistanceHigh>( 2400 );
    win32Structure.MON5VRHigh = Convert::ConstantTo<ResistanceHigh>( 10000 );
    win32Structure.MON5VRLow = Convert::ConstantTo<ResistanceHigh>( 10000 );
    win32Structure.MONSTN48VRShunt = Convert::ConstantTo<ResistanceSuperLow>( 0.050 );
    win32Structure.MONSTN5VRShunt = Convert::ConstantTo<ResistanceSuperLow>( 0 );
    // NOTE: 117017C prototypes made at ASL were fitted with a 50 mR shunt here.
    // BUT this will be changed back to 22 mR for C1.
    // 117017B0 (Prototype - ASL) was 50 mR; then 117017B (Pilot - GPC) was 22 mR; so 117017Cx will carry on with 22 mR.
    // Existing prototype 117017C boards will be changed to have 22 mR fitted.
    win32Structure.MONEXT48VRShunt = Convert::ConstantTo<ResistanceSuperLow>( 0.022 );
    win32Structure.InternalADCVREF = Convert::ConstantTo<Voltage>( 3.3 );
    // Value changed for 117017C
    win32Structure.MONSTN5VRHigh = ResistanceHigh::NotFitted;
    // Value changed for 117017C
    win32Structure.MONSTN5VRLow = ResistanceHigh::NotFitted;

    // EXTENSION 1.1
    // INVENSENSE fitment options and Quaternion orientation with respect to the unit.
    win32Structure.INVENSENSEVersion1Fitted = false;
    win32Structure.INVENSENSEVersion2Fitted = false;
    win32Structure.INVENSENSEQw = UnityScalarBipolarLong::NotFitted;
    win32Structure.INVENSENSEQx = UnityScalarBipolarLong::NotFitted;
    win32Structure.INVENSENSEQy = UnityScalarBipolarLong::NotFitted;
    win32Structure.INVENSENSEQz = UnityScalarBipolarLong::NotFitted;
}
