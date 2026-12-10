/// Environment Hardware Table Memory Structure for the ACUac.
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
///     -t Templates/Win32MemoryStructure.cpp.tmpl -d ../../Platform/HJTypes/Definitions/Types.xml -o Source/Generated/Win32ACUacEnvironmentHardwareTable.cpp Definitions/ACUacEnvironmentHardwareTable.xml
///

// Includes
#include <stdint.h>

#include "AVX3MemoryStructures/ACUacEnvironmentHardwareTable.h"
#include "HJDataUtilities/Convert.h"
#include "HJConsoleApp/Configuration.h"

using namespace HamJet::Structures::AVX3MemoryStructures;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types;

// Local data
// Create ACUacEnvironmentHardwareTable at file scope, with internal linkage to prevent others
// accessing it directly before it is initialised
static ACUacEnvironmentHardwareTable win32Structure;


// Local functions
static void Init();

/// Get a pointer to a ACUacEnvironmentHardwareTable.
/// The first time this method is called the table is populated according to Configuration options.
const ACUacEnvironmentHardwareTable* ACUacEnvironmentHardwareTable::Get()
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
    win32Structure.Header.Format.Major = ACUacEnvironmentHardwareTable::FormatMajor;
    win32Structure.Header.Format.Minor = ACUacEnvironmentHardwareTable::FormatMinor;

    // Set the length. Not strictly necessary for Win32 as the length check always returns true
    win32Structure.Header.Length = sizeof( ACUacEnvironmentHardwareTable );

    // Set the fields
    win32Structure.MON48VCRHigh = Convert::ConstantTo<ResistanceHigh>( 47000 );
    win32Structure.MON48VCRLow = Convert::ConstantTo<ResistanceHigh>( 2400 );
    win32Structure.MON5VCRHigh = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.MON5VCRLow = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.InternalADCVREF = Convert::ConstantTo<Voltage>( 3.3 );
    win32Structure.MONNMEA2K12VN2RShunt = Convert::ConstantTo<ResistanceSuperLow>( 0.05 );
    win32Structure.MONNMEA2K12VNRHigh = Convert::ConstantTo<ResistanceHigh>( 47000 );
    win32Structure.MONNMEA2K12VNRLow = Convert::ConstantTo<ResistanceHigh>( 2400 );
    win32Structure.MONNMEA2K5VNRHigh = Convert::ConstantTo<ResistanceHigh>( 100000 );
    win32Structure.MONNMEA2K5VNRLow = Convert::ConstantTo<ResistanceHigh>( 1000 );
    win32Structure.MONNMEA2K5VNRInput = Convert::ConstantTo<ResistanceHigh>( 200000 );
    win32Structure.MONSER12VS2RShunt = Convert::ConstantTo<ResistanceSuperLow>( 0.05 );
    win32Structure.MONSER12VSRHigh = Convert::ConstantTo<ResistanceHigh>( 47000 );
    win32Structure.MONSER12VSRLow = Convert::ConstantTo<ResistanceHigh>( 2400 );
    win32Structure.MONSER5VSRHigh = Convert::ConstantTo<ResistanceHigh>( 100000 );
    win32Structure.MONSER5VSRLow = Convert::ConstantTo<ResistanceHigh>( 1000 );
    win32Structure.MONSER5VSRInput = Convert::ConstantTo<ResistanceHigh>( 200000 );
    win32Structure.CHIMUFitted = false;
    win32Structure.CHIMUQw = Convert::ConstantTo<UnityScalarBipolarLong>( 1 );
    win32Structure.CHIMUQx = Convert::ConstantTo<UnityScalarBipolarLong>( 0 );
    win32Structure.CHIMUQy = Convert::ConstantTo<UnityScalarBipolarLong>( 0 );
    win32Structure.CHIMUQz = Convert::ConstantTo<UnityScalarBipolarLong>( 0 );
    win32Structure.XSENSFitted = true;
    win32Structure.INVENSENSE1Fitted = true;
    win32Structure.INVENSENSE2Fitted = true;

    // EXTENSION 1.1
    // XSENS Quaternion orientation with respect to the unit.
    // According to 'Advanced Controls.vsd' - AVX3_R2_MISC_113:
    // Quaternions are for Xsens mounted: "Bottom Side : X Rearward"
    win32Structure.XSENSQw = Convert::ConstantTo<UnityScalarBipolarLong>( 0 );
    win32Structure.XSENSQx = Convert::ConstantTo<UnityScalarBipolarLong>( 0 );
    win32Structure.XSENSQy = Convert::ConstantTo<UnityScalarBipolarLong>( 0 );
    win32Structure.XSENSQz = Convert::ConstantTo<UnityScalarBipolarLong>( 1 );

    // EXTENSION 1.2
    win32Structure.MON5VMRHigh = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.MON5VMRLow = Convert::ConstantTo<ResistanceHigh>( 15000 );

    // EXTENSION 1.3
    // INVENSENSE fitment options and Quaternion orientation with respect to the unit.
    win32Structure.INVENSENSE1Qw = UnityScalarBipolarLong::NotFitted;
    win32Structure.INVENSENSE1Qx = UnityScalarBipolarLong::NotFitted;
    win32Structure.INVENSENSE1Qy = UnityScalarBipolarLong::NotFitted;
    win32Structure.INVENSENSE1Qz = UnityScalarBipolarLong::NotFitted;
    win32Structure.INVENSENSE2Qw = UnityScalarBipolarLong::NotFitted;
    win32Structure.INVENSENSE2Qx = UnityScalarBipolarLong::NotFitted;
    win32Structure.INVENSENSE2Qy = UnityScalarBipolarLong::NotFitted;
    win32Structure.INVENSENSE2Qz = UnityScalarBipolarLong::NotFitted;
    win32Structure.INVENSENSE1Version2Fitted = false;
    win32Structure.INVENSENSE2Version2Fitted = false;
}
