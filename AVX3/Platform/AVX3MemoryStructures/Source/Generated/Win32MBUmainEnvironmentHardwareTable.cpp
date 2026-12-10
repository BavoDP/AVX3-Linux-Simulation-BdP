/// Environment Hardware Table Memory Structure for the MBUmain.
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
///     -t Templates/Win32MemoryStructure.cpp.tmpl -d ../../Platform/HJTypes/Definitions/Types.xml -o Source/Generated/Win32MBUmainEnvironmentHardwareTable.cpp Definitions/MBUmainEnvironmentHardwareTable.xml
///

// Includes
#include <stdint.h>

#include "AVX3MemoryStructures/MBUmainEnvironmentHardwareTable.h"
#include "HJDataUtilities/Convert.h"
#include "HJConsoleApp/Configuration.h"

using namespace HamJet::Structures::AVX3MemoryStructures;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types;

// Local data
// Create MBUmainEnvironmentHardwareTable at file scope, with internal linkage to prevent others
// accessing it directly before it is initialised
static MBUmainEnvironmentHardwareTable win32Structure;


// Local functions
static void Init();

/// Get a pointer to a MBUmainEnvironmentHardwareTable.
/// The first time this method is called the table is populated according to Configuration options.
const MBUmainEnvironmentHardwareTable* MBUmainEnvironmentHardwareTable::Get()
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
    win32Structure.Header.Format.Major = MBUmainEnvironmentHardwareTable::FormatMajor;
    win32Structure.Header.Format.Minor = MBUmainEnvironmentHardwareTable::FormatMinor;

    // Set the length. Not strictly necessary for Win32 as the length check always returns true
    win32Structure.Header.Length = sizeof( MBUmainEnvironmentHardwareTable );

    // Set the fields
    win32Structure.AxisRRangeLow = Convert::ConstantTo<AngleDegrees>( 24 );
    win32Structure.AxisRRangeHigh = Convert::ConstantTo<AngleDegrees>( 24 );
    win32Structure.FieldRLow = (FieldValue::Maximum / 2) - ((FieldValue::Maximum * 24) / 360);
    win32Structure.FieldRLow = Configuration::GetUInt( "HW", "MLX1Low", nullptr, win32Structure.FieldRLow );

    win32Structure.AxisRLow = Convert::ConstantTo<SignalBipolar>( -102 );
    win32Structure.AxisRLow = Configuration::GetInt( "HW", "AxisRLow", nullptr, win32Structure.AxisRLow );

    win32Structure.FieldRMid = (FieldValue::Maximum / 2);
    win32Structure.FieldRMid = Configuration::GetUInt( "HW", "MLX1Mid", nullptr, win32Structure.FieldRMid );

    win32Structure.AxisRMid = Convert::ConstantTo<SignalBipolar>( 0 );
    win32Structure.AxisRMid = Configuration::GetInt( "HW", "AxisRMid", nullptr, win32Structure.AxisRMid );

    win32Structure.FieldRHigh = (FieldValue::Maximum / 2) + ((FieldValue::Maximum * 24) / 360);
    win32Structure.FieldRHigh = Configuration::GetUInt( "HW", "MLX1High", nullptr, win32Structure.FieldRHigh );

    win32Structure.AxisRHigh = Convert::ConstantTo<SignalBipolar>( 102 );
    win32Structure.AxisRHigh = Configuration::GetInt( "HW", "AxisRHigh", nullptr, win32Structure.AxisRHigh );

    win32Structure.AxisXRangeLow = Convert::ConstantTo<AngleDegrees>( 12 );
    win32Structure.AxisXRangeHigh = Convert::ConstantTo<AngleDegrees>( 12 );
    win32Structure.FieldXLow = (FieldValue::Maximum / 2) - ((FieldValue::Maximum * 12) / 360);
    win32Structure.FieldXLow = Configuration::GetUInt( "HW", "MLX2Low", nullptr, win32Structure.FieldXLow );

    win32Structure.AxisXLow = Convert::ConstantTo<SignalBipolar>( -102 );
    win32Structure.AxisXLow = Configuration::GetInt( "HW", "AxisXLow", nullptr, win32Structure.AxisXLow );

    win32Structure.FieldXMid = (FieldValue::Maximum / 2);
    win32Structure.FieldXMid = Configuration::GetUInt( "HW", "MLX2Mid", nullptr, win32Structure.FieldXMid );

    win32Structure.AxisXMid = Convert::ConstantTo<SignalBipolar>( 0 );
    win32Structure.AxisXMid = Configuration::GetInt( "HW", "AxisXMid", nullptr, win32Structure.AxisXMid );

    win32Structure.FieldXHigh = (FieldValue::Maximum / 2) + ((FieldValue::Maximum * 12) / 360);
    win32Structure.FieldXHigh = Configuration::GetUInt( "HW", "MLX2High", nullptr, win32Structure.FieldXHigh );

    win32Structure.AxisXHigh = Convert::ConstantTo<SignalBipolar>( 102 );
    win32Structure.AxisXHigh = Configuration::GetInt( "HW", "AxisXHigh", nullptr, win32Structure.AxisXHigh );

    win32Structure.AxisYRangeLow = Convert::ConstantTo<AngleDegrees>( 12 );
    win32Structure.AxisYRangeHigh = Convert::ConstantTo<AngleDegrees>( 12 );
    win32Structure.FieldYLow = (FieldValue::Maximum / 2) - ((FieldValue::Maximum * 12) / 360);
    win32Structure.FieldYLow = Configuration::GetUInt( "HW", "MLX3Low", nullptr, win32Structure.FieldYLow );

    win32Structure.AxisYLow = Convert::ConstantTo<SignalBipolar>( -102 );
    win32Structure.AxisYLow = Configuration::GetInt( "HW", "AxisYLow", nullptr, win32Structure.AxisYLow );

    win32Structure.FieldYMid = (FieldValue::Maximum / 2);
    win32Structure.FieldYMid = Configuration::GetUInt( "HW", "MLX3Mid", nullptr, win32Structure.FieldYMid );

    win32Structure.AxisYMid = Convert::ConstantTo<SignalBipolar>( 0 );
    win32Structure.AxisYMid = Configuration::GetInt( "HW", "AxisYMid", nullptr, win32Structure.AxisYMid );

    win32Structure.FieldYHigh = (FieldValue::Maximum / 2) + ((FieldValue::Maximum * 12) / 360);
    win32Structure.FieldYHigh = Configuration::GetUInt( "HW", "MLX3High", nullptr, win32Structure.FieldYHigh );

    win32Structure.AxisYHigh = Convert::ConstantTo<SignalBipolar>( 102 );
    win32Structure.AxisYHigh = Configuration::GetInt( "HW", "AxisYHigh", nullptr, win32Structure.AxisYHigh );

    win32Structure.BTNVAFitted = true;
    win32Structure.BTNSKFitted = true;
    win32Structure.BTNTCFitted = true;
    win32Structure.InternalADCVREF = Convert::ConstantTo<Voltage>( 3.3 );
    win32Structure.BTNVANotPressedThreshold = Convert::ConstantTo<Voltage>( 1.1 );
    win32Structure.BTNVAPressedThreshold = Convert::ConstantTo<Voltage>( 0.5 );
    win32Structure.BTNSKNotPressedThreshold = Convert::ConstantTo<Voltage>( 1.1 );
    win32Structure.BTNSKPressedThreshold = Convert::ConstantTo<Voltage>( 0.5 );
    win32Structure.BTNTCNotPressedThreshold = Convert::ConstantTo<Voltage>( 1.1 );
    win32Structure.BTNTCPressedThreshold = Convert::ConstantTo<Voltage>( 0.5 );
    win32Structure.MON48VRHigh = Convert::ConstantTo<ResistanceHigh>( 47000 );
    win32Structure.MON48VRLow = Convert::ConstantTo<ResistanceHigh>( 2400 );
    win32Structure.MON5VRHigh = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.MON5VRLow = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.MON5VMBRHigh = Convert::ConstantTo<ResistanceHigh>( 10000 );
    win32Structure.MON5VMBRLow = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.MON5VMHRHigh = Convert::ConstantTo<ResistanceHigh>( 10000 );
    win32Structure.MON5VMHRLow = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.MON5VMSRHigh = Convert::ConstantTo<ResistanceHigh>( 10000 );
    win32Structure.MON5VMSRLow = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.BTNVABalancedIlluminationMax = UINT16_MAX;
    win32Structure.BTNVABalancedIlluminationMin = 0;
    win32Structure.BTNSKBalancedIlluminationMax = UINT16_MAX;
    win32Structure.BTNSKBalancedIlluminationMin = 0;
    win32Structure.BTNTCBalancedIlluminationMax = UINT16_MAX;
    win32Structure.BTNTCBalancedIlluminationMin = 0;
    win32Structure.HDLWarningBalancedIlluminationMax = UINT16_MAX;
    win32Structure.HDLWarningBalancedIlluminationMin = 0;
    win32Structure.HDLIndicationBalancedIlluminationMax = UINT16_MAX;
    win32Structure.HDLIndicationBalancedIlluminationMin = 0;
    win32Structure.HDLIndicationDIMBalancedIlluminationMax = UINT16_MAX;
    win32Structure.HDLIndicationDIMBalancedIlluminationMin = 0;
    win32Structure.CTRLBalancedIlluminationMax = UINT16_MAX;
    win32Structure.CTRLBalancedIlluminationMin = 0;
    win32Structure.LOCKBalancedIlluminationMax = UINT16_MAX;
    win32Structure.LOCKBalancedIlluminationMin = 0;
}
