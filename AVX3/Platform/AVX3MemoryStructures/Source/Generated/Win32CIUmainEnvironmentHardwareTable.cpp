/// Environment Hardware Table Memory Structure for the CIUmain.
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
///     -t Templates/Win32MemoryStructure.cpp.tmpl -d ../../Platform/HJTypes/Definitions/Types.xml -o Source/Generated/Win32CIUmainEnvironmentHardwareTable.cpp Definitions/CIUmainEnvironmentHardwareTable.xml
///

// Includes
#include <stdint.h>
// This is required for 'strcmp'
#include <string.h>

#include "AVX3MemoryStructures/CIUmainEnvironmentHardwareTable.h"
#include "HJDataUtilities/Convert.h"
#include "HJConsoleApp/Configuration.h"

using namespace HamJet::Structures::AVX3MemoryStructures;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types;

// Local data
// Create CIUmainEnvironmentHardwareTable at file scope, with internal linkage to prevent others
// accessing it directly before it is initialised
static CIUmainEnvironmentHardwareTable win32Structure;


// Local functions
static void Init();

/// Get a pointer to a CIUmainEnvironmentHardwareTable.
/// The first time this method is called the table is populated according to Configuration options.
const CIUmainEnvironmentHardwareTable* CIUmainEnvironmentHardwareTable::Get()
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
    win32Structure.Header.Format.Major = CIUmainEnvironmentHardwareTable::FormatMajor;
    win32Structure.Header.Format.Minor = CIUmainEnvironmentHardwareTable::FormatMinor;

    // Set the length. Not strictly necessary for Win32 as the length check always returns true
    win32Structure.Header.Length = sizeof( CIUmainEnvironmentHardwareTable );

    const char* UnitType = Configuration::Get( "HW", "unittype" );

    // Set the fields
    win32Structure.MLX1Fitted = true;
    // Taken from AVX3_R1_MISC_007 v0.18 or HTU Drawing 'CTHLM17000_HELM_TILLER_UNIT_(HTU)_AVX3'
    win32Structure.Axis1RangeLow = Convert::ConstantTo<AngleDegrees>( 150 );
    if ( (UnitType != nullptr) && (strcmp( UnitType, "HJU") == 0) )
    {
        // Taken from AVX3_R1_MISC_007 v0.18 or HTU Drawing 'CTHLM17000_HELM_TILLER_UNIT_(HTU)_AVX3'
    win32Structure.Axis1RangeLow = Convert::ConstantTo<AngleDegrees>( 30 );
    }
    if ( (UnitType != nullptr) && (strcmp( UnitType, "HTU") == 0) )
    {
        // Taken from AVX3_R1_MISC_007 v0.18 or HTU Drawing 'CTHLM17000_HELM_TILLER_UNIT_(HTU)_AVX3'
    win32Structure.Axis1RangeLow = Convert::ConstantTo<AngleDegrees>( 50 );
    }
    if ( (UnitType != nullptr) && (strcmp( UnitType, "DLU") == 0) )
    {
        // Taken from AVX3_R1_MISC_007 v0.18 or HTU Drawing 'CTHLM17000_HELM_TILLER_UNIT_(HTU)_AVX3'
    win32Structure.Axis1RangeLow = Convert::ConstantTo<AngleDegrees>( 65 );
    }
    win32Structure.Axis1RangeLow = Configuration::GetUInt( "HW", "Axis1RangeLow", nullptr, win32Structure.Axis1RangeLow );

    // Taken from AVX3_R1_MISC_007 v0.18 or HTU Drawing 'CTHLM17000_HELM_TILLER_UNIT_(HTU)_AVX3'
    win32Structure.Axis1RangeHigh = Convert::ConstantTo<AngleDegrees>( 150 );
    if ( (UnitType != nullptr) && (strcmp( UnitType, "HJU") == 0) )
    {
        // Taken from AVX3_R1_MISC_007 v0.18 or HTU Drawing 'CTHLM17000_HELM_TILLER_UNIT_(HTU)_AVX3'
    win32Structure.Axis1RangeHigh = Convert::ConstantTo<AngleDegrees>( 30 );
    }
    if ( (UnitType != nullptr) && (strcmp( UnitType, "HTU") == 0) )
    {
        // Taken from AVX3_R1_MISC_007 v0.18 or HTU Drawing 'CTHLM17000_HELM_TILLER_UNIT_(HTU)_AVX3'
    win32Structure.Axis1RangeHigh = Convert::ConstantTo<AngleDegrees>( 50 );
    }
    if ( (UnitType != nullptr) && (strcmp( UnitType, "DLU") == 0) )
    {
        // Taken from AVX3_R1_MISC_007 v0.18 or HTU Drawing 'CTHLM17000_HELM_TILLER_UNIT_(HTU)_AVX3'
    win32Structure.Axis1RangeHigh = Convert::ConstantTo<AngleDegrees>( 65 );
    }
    win32Structure.Axis1RangeHigh = Configuration::GetUInt( "HW", "Axis1RangeHigh", nullptr, win32Structure.Axis1RangeHigh );

    win32Structure.MLX1Low = (FieldValue::Maximum / 2) - ((FieldValue::Maximum * 150) / 360);
    if ( (UnitType != nullptr) && (strcmp( UnitType, "HJU") == 0) )
    {
        win32Structure.MLX1Low = (FieldValue::Maximum / 2) - ((FieldValue::Maximum * 30) / 360);
    }
    if ( (UnitType != nullptr) && (strcmp( UnitType, "HTU") == 0) )
    {
        win32Structure.MLX1Low = (FieldValue::Maximum / 2) - ((FieldValue::Maximum * 50) / 360);
    }
    if ( (UnitType != nullptr) && (strcmp( UnitType, "DLU") == 0) )
    {
        win32Structure.MLX1Low = (FieldValue::Maximum / 2) - ((FieldValue::Maximum * 65) / 360);
    }
    win32Structure.MLX1Low = Configuration::GetUInt( "HW", "MLX1Low", nullptr, win32Structure.MLX1Low );

    win32Structure.Axis1Low = Convert::ConstantTo<SignalBipolar>( -102 );
    win32Structure.Axis1Low = Configuration::GetInt( "HW", "Axis1Low", nullptr, win32Structure.Axis1Low );

    win32Structure.MLX1Mid = (FieldValue::Maximum / 2);
    win32Structure.MLX1Mid = Configuration::GetUInt( "HW", "MLX1Mid", nullptr, win32Structure.MLX1Mid );

    win32Structure.Axis1Mid = Convert::ConstantTo<SignalBipolar>( 0 );
    win32Structure.Axis1Mid = Configuration::GetInt( "HW", "Axis1Mid", nullptr, win32Structure.Axis1Mid );

    win32Structure.MLX1High = (FieldValue::Maximum / 2) + ((FieldValue::Maximum * 150) / 360);
    if ( (UnitType != nullptr) && (strcmp( UnitType, "HJU") == 0) )
    {
        win32Structure.MLX1High = (FieldValue::Maximum / 2) + ((FieldValue::Maximum * 30) / 360);
    }
    if ( (UnitType != nullptr) && (strcmp( UnitType, "HTU") == 0) )
    {
        win32Structure.MLX1High = (FieldValue::Maximum / 2) + ((FieldValue::Maximum * 50) / 360);
    }
    if ( (UnitType != nullptr) && (strcmp( UnitType, "DLU") == 0) )
    {
        win32Structure.MLX1High = (FieldValue::Maximum / 2) + ((FieldValue::Maximum * 65) / 360);
    }
    win32Structure.MLX1High = Configuration::GetUInt( "HW", "MLX1High", nullptr, win32Structure.MLX1High );

    win32Structure.Axis1High = Convert::ConstantTo<SignalBipolar>( 102 );
    win32Structure.Axis1High = Configuration::GetInt( "HW", "Axis1High", nullptr, win32Structure.Axis1High );

    win32Structure.MLX2Fitted = false;
    if ( (UnitType != nullptr) && (strcmp( UnitType, "DLU") == 0) )
    {
        win32Structure.MLX2Fitted = true;
    }
    win32Structure.MLX2Fitted = Configuration::GetUInt( "HW", "MLX2Fitted", nullptr, win32Structure.MLX2Fitted );

    win32Structure.Axis2RangeLow = AngleDegrees::NotFitted;
    if ( (UnitType != nullptr) && (strcmp( UnitType, "DLU") == 0) )
    {
        win32Structure.Axis2RangeLow = Convert::ConstantTo<AngleDegrees>( 65 );
    }
    win32Structure.Axis2RangeLow = Configuration::GetUInt( "HW", "Axis2RangeLow", nullptr, win32Structure.Axis2RangeLow );

    win32Structure.Axis2RangeHigh = AngleDegrees::NotFitted;
    if ( (UnitType != nullptr) && (strcmp( UnitType, "DLU") == 0) )
    {
        win32Structure.Axis2RangeHigh = Convert::ConstantTo<AngleDegrees>( 65 );
    }
    win32Structure.Axis2RangeHigh = Configuration::GetUInt( "HW", "Axis2RangeHigh", nullptr, win32Structure.Axis2RangeHigh );

    win32Structure.MLX2Low = FieldValue::Minimum;
    if ( (UnitType != nullptr) && (strcmp( UnitType, "DLU") == 0) )
    {
        win32Structure.MLX2Low = (FieldValue::Maximum / 2) - ((FieldValue::Maximum * 65) / 360);
    }
    win32Structure.MLX2Low = Configuration::GetUInt( "HW", "MLX2Low", nullptr, win32Structure.MLX2Low );

    win32Structure.Axis2Low = Convert::ConstantTo<SignalBipolar>( -102 );
    win32Structure.Axis2Low = Configuration::GetInt( "HW", "Axis2Low", nullptr, win32Structure.Axis2Low );

    win32Structure.MLX2Mid = (FieldValue::Maximum / 2);
    win32Structure.MLX2Mid = Configuration::GetUInt( "HW", "MLX2Mid", nullptr, win32Structure.MLX2Mid );

    win32Structure.Axis2Mid = Convert::ConstantTo<SignalBipolar>( 0 );
    win32Structure.Axis2Mid = Configuration::GetInt( "HW", "Axis2Mid", nullptr, win32Structure.Axis2Mid );

    win32Structure.MLX2High = FieldValue::Maximum;
    if ( (UnitType != nullptr) && (strcmp( UnitType, "DLU") == 0) )
    {
        win32Structure.MLX2High = (FieldValue::Maximum / 2) + ((FieldValue::Maximum * 65) / 360);
    }
    win32Structure.MLX2High = Configuration::GetUInt( "HW", "MLX2High", nullptr, win32Structure.MLX2High );

    win32Structure.Axis2High = Convert::ConstantTo<SignalBipolar>( 102 );
    win32Structure.Axis2High = Configuration::GetInt( "HW", "Axis2High", nullptr, win32Structure.Axis2High );

    win32Structure.BTN1Fitted = false;
    win32Structure.BTN2Fitted = false;
    win32Structure.BTN3Fitted = true;
    if ( (UnitType != nullptr) && (strcmp( UnitType, "DLU") == 0) )
    {
        win32Structure.BTN3Fitted = false;
    }
    win32Structure.MON48VRHigh = Convert::ConstantTo<ResistanceHigh>( 47000 );
    win32Structure.MON48VRLow = Convert::ConstantTo<ResistanceHigh>( 2400 );
    win32Structure.MON5VRHigh = Convert::ConstantTo<ResistanceHigh>( 10000 );
    win32Structure.MON5VRLow = Convert::ConstantTo<ResistanceHigh>( 10000 );
    win32Structure.MON5VSRHigh = Convert::ConstantTo<ResistanceHigh>( 10000 );
    win32Structure.MON5VSRLow = Convert::ConstantTo<ResistanceHigh>( 10000 );
    win32Structure.InternalADCVREF = Convert::ConstantTo<Voltage>( 3.3 );
    win32Structure.LEDDriverFitted = true;
    if ( (UnitType != nullptr) && (strcmp( UnitType, "DLU") == 0) )
    {
        win32Structure.LEDDriverFitted = false;
    }
    win32Structure.LEDDriverFitted = Configuration::GetUInt( "HW", "LEDDriverFitted", nullptr, win32Structure.LEDDriverFitted );

    win32Structure.BTN3NotPressedThreshold = Convert::ConstantTo<Voltage>( 1.1 );
    if ( (UnitType != nullptr) && (strcmp( UnitType, "DLU") == 0) )
    {
        win32Structure.BTN3NotPressedThreshold = Voltage::NotFitted;
    }
    win32Structure.BTN3NotPressedThreshold = Configuration::GetUInt( "HW", "BTN3NotPressedThreshold", nullptr, win32Structure.BTN3NotPressedThreshold );

    win32Structure.BTN3PressedThreshold = Convert::ConstantTo<Voltage>( 0.5 );
    if ( (UnitType != nullptr) && (strcmp( UnitType, "DLU") == 0) )
    {
        win32Structure.BTN3PressedThreshold = Voltage::NotFitted;
    }
    win32Structure.BTN3PressedThreshold = Configuration::GetUInt( "HW", "BTN3PressedThreshold", nullptr, win32Structure.BTN3PressedThreshold );


    // EXTENSION 1.1
    // Illumination balancing values
    win32Structure.BTNBalancedIlluminationMax = UINT16_MAX;
    win32Structure.BTNBalancedIlluminationMin = 0;
    win32Structure.CTRLBalancedIlluminationMax = UINT16_MAX;
    win32Structure.CTRLBalancedIlluminationMin = 0;
    win32Structure.LOCKBalancedIlluminationMax = UINT16_MAX;
    win32Structure.LOCKBalancedIlluminationMin = 0;
}
