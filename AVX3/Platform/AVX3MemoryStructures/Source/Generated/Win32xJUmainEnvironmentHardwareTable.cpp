/// Environment Hardware Table Memory Structure for the xJUmain.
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
///     -t Templates/Win32MemoryStructure.cpp.tmpl -d ../../Platform/HJTypes/Definitions/Types.xml -o Source/Generated/Win32xJUmainEnvironmentHardwareTable.cpp Definitions/xJUmainEnvironmentHardwareTable.xml
///

// Includes
#include <stdint.h>
// This is required for 'strcmp'
#include <string.h>

#include "AVX3MemoryStructures/xJUmainEnvironmentHardwareTable.h"
#include "HJDataUtilities/Convert.h"
#include "HJConsoleApp/Configuration.h"

using namespace HamJet::Structures::AVX3MemoryStructures;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types;

// Local data
// Create xJUmainEnvironmentHardwareTable at file scope, with internal linkage to prevent others
// accessing it directly before it is initialised
static xJUmainEnvironmentHardwareTable win32Structure;


// Local functions
static void Init();

/// Get a pointer to a xJUmainEnvironmentHardwareTable.
/// The first time this method is called the table is populated according to Configuration options.
const xJUmainEnvironmentHardwareTable* xJUmainEnvironmentHardwareTable::Get()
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
    win32Structure.Header.Format.Major = xJUmainEnvironmentHardwareTable::FormatMajor;
    win32Structure.Header.Format.Minor = xJUmainEnvironmentHardwareTable::FormatMinor;

    // Set the length. Not strictly necessary for Win32 as the length check always returns true
    win32Structure.Header.Length = sizeof( xJUmainEnvironmentHardwareTable );

    const char* UnitType = Configuration::Get( "HW", "unittype" );

    // Set the fields
    win32Structure.AxisRFitted = true;
    if ( (UnitType != nullptr) && (strcmp( UnitType, "FFCU") == 0) )
    {
        win32Structure.AxisRFitted = false;
    }
    win32Structure.AxisRSPIFitted = false;
    if ( (UnitType != nullptr) && (strcmp( UnitType, "SJU") == 0) )
    {
        win32Structure.AxisRSPIFitted = true;
    }
    win32Structure.AxisRRangeLow = Convert::ConstantTo<AngleDegrees>( 30 );
    if ( (UnitType != nullptr) && (strcmp( UnitType, "SJU") == 0) )
    {
        win32Structure.AxisRRangeLow = Convert::ConstantTo<AngleDegrees>( 25 );
    }
    if ( (UnitType != nullptr) && (strcmp( UnitType, "FFCU") == 0) )
    {
        win32Structure.AxisRRangeLow = AngleDegrees::NotFitted;
    }
    win32Structure.AxisRRangeLow = Configuration::GetUInt( "HW", "AxisRRangeLow", nullptr, win32Structure.AxisRRangeLow );

    win32Structure.AxisRRangeHigh = Convert::ConstantTo<AngleDegrees>( 30 );
    if ( (UnitType != nullptr) && (strcmp( UnitType, "SJU") == 0) )
    {
        win32Structure.AxisRRangeHigh = Convert::ConstantTo<AngleDegrees>( 25 );
    }
    if ( (UnitType != nullptr) && (strcmp( UnitType, "FFCU") == 0) )
    {
        win32Structure.AxisRRangeHigh = AngleDegrees::NotFitted;
    }
    win32Structure.AxisRRangeHigh = Configuration::GetUInt( "HW", "AxisRRangeHigh", nullptr, win32Structure.AxisRRangeHigh );

    win32Structure.FieldRLow = (FieldValue::Maximum / 2) - ((FieldValue::Maximum) * 30 / 360);
    if ( (UnitType != nullptr) && (strcmp( UnitType, "SJU") == 0) )
    {
        win32Structure.FieldRLow = (FieldValue::Maximum / 2) - ((FieldValue::Maximum) * 25 / 360);
    }
    if ( (UnitType != nullptr) && (strcmp( UnitType, "FFCU") == 0) )
    {
        win32Structure.FieldRLow = FieldValue::NotFitted;
    }
    win32Structure.FieldRLow = Configuration::GetUInt( "HW", "FieldRLow", nullptr, win32Structure.FieldRLow );

    win32Structure.AxisRLow = Convert::ConstantTo<SignalBipolar>( -102 );
    if ( (UnitType != nullptr) && (strcmp( UnitType, "FFCU") == 0) )
    {
        win32Structure.AxisRLow = SignalBipolar::NotFitted;
    }
    win32Structure.AxisRLow = Configuration::GetInt( "HW", "AxisRLow", nullptr, win32Structure.AxisRLow );

    win32Structure.FieldRMid = (FieldValue::Maximum / 2);
    if ( (UnitType != nullptr) && (strcmp( UnitType, "FFCU") == 0) )
    {
        win32Structure.FieldRMid = FieldValue::NotFitted;
    }
    win32Structure.FieldRMid = Configuration::GetUInt( "HW", "FieldRMid", nullptr, win32Structure.FieldRMid );

    win32Structure.AxisRMid = Convert::ConstantTo<SignalBipolar>( 0 );
    if ( (UnitType != nullptr) && (strcmp( UnitType, "FFCU") == 0) )
    {
        win32Structure.AxisRMid = SignalBipolar::NotFitted;
    }
    win32Structure.AxisRMid = Configuration::GetInt( "HW", "AxisRMid", nullptr, win32Structure.AxisRMid );

    win32Structure.FieldRHigh = (FieldValue::Maximum / 2) + ((FieldValue::Maximum) * 30 / 360);
    if ( (UnitType != nullptr) && (strcmp( UnitType, "SJU") == 0) )
    {
        win32Structure.FieldRHigh = (FieldValue::Maximum / 2) + ((FieldValue::Maximum) * 25 / 360);
    }
    if ( (UnitType != nullptr) && (strcmp( UnitType, "FFCU") == 0) )
    {
        win32Structure.FieldRHigh = FieldValue::NotFitted;
    }
    win32Structure.FieldRHigh = Configuration::GetUInt( "HW", "FieldRHigh", nullptr, win32Structure.FieldRHigh );

    win32Structure.AxisRHigh = Convert::ConstantTo<SignalBipolar>( 102 );
    if ( (UnitType != nullptr) && (strcmp( UnitType, "FFCU") == 0) )
    {
        win32Structure.AxisRHigh = SignalBipolar::NotFitted;
    }
    win32Structure.AxisRHigh = Configuration::GetInt( "HW", "AxisRHigh", nullptr, win32Structure.AxisRHigh );

    win32Structure.AxisXFitted = true;
    if ( (UnitType != nullptr) && (strcmp( UnitType, "SJU") == 0) )
    {
        win32Structure.AxisXFitted = false;
    }
    win32Structure.AxisXSPIFitted = false;
    if ( (UnitType != nullptr) && (strcmp( UnitType, "FFCU") == 0) )
    {
        win32Structure.AxisXSPIFitted = true;
    }
    win32Structure.AxisXRangeLow = Convert::ConstantTo<AngleDegrees>( 18 );
    if ( (UnitType != nullptr) && (strcmp( UnitType, "SJU") == 0) )
    {
        win32Structure.AxisXRangeLow = AngleDegrees::NotFitted;
    }
    if ( (UnitType != nullptr) && (strcmp( UnitType, "FFCU") == 0) )
    {
        win32Structure.AxisXRangeLow = AngleDegrees::NotFitted;
    }
    win32Structure.AxisXRangeLow = Configuration::GetUInt( "HW", "AxisXRangeLow", nullptr, win32Structure.AxisXRangeLow );

    win32Structure.AxisXRangeHigh = Convert::ConstantTo<AngleDegrees>( 18 );
    if ( (UnitType != nullptr) && (strcmp( UnitType, "SJU") == 0) )
    {
        win32Structure.AxisXRangeHigh = AngleDegrees::NotFitted;
    }
    if ( (UnitType != nullptr) && (strcmp( UnitType, "FFCU") == 0) )
    {
        win32Structure.AxisXRangeHigh = AngleDegrees::NotFitted;
    }
    win32Structure.AxisXRangeHigh = Configuration::GetUInt( "HW", "AxisXRangeHigh", nullptr, win32Structure.AxisXRangeHigh );

    win32Structure.FieldXLow = (FieldValue::Maximum / 2) - ((FieldValue::Maximum) * 18 / 360);
    if ( (UnitType != nullptr) && (strcmp( UnitType, "SJU") == 0) )
    {
        win32Structure.FieldXLow = FieldValue::NotFitted;
    }
    if ( (UnitType != nullptr) && (strcmp( UnitType, "FFCU") == 0) )
    {
        win32Structure.FieldXLow = FieldValue::Minimum;
    }
    win32Structure.FieldXLow = Configuration::GetUInt( "HW", "FieldXLow", nullptr, win32Structure.FieldXLow );

    win32Structure.AxisXLow = Convert::ConstantTo<SignalBipolar>( -102 );
    if ( (UnitType != nullptr) && (strcmp( UnitType, "SJU") == 0) )
    {
        win32Structure.AxisXLow = SignalBipolar::NotFitted;
    }
    if ( (UnitType != nullptr) && (strcmp( UnitType, "FFCU") == 0) )
    {
        win32Structure.AxisXLow = SignalBipolar::NominalMinimum;
    }
    win32Structure.AxisXLow = Configuration::GetInt( "HW", "AxisXLow", nullptr, win32Structure.AxisXLow );

    win32Structure.FieldXMid = (FieldValue::Maximum / 2);
    if ( (UnitType != nullptr) && (strcmp( UnitType, "SJU") == 0) )
    {
        win32Structure.FieldXMid = FieldValue::NotFitted;
    }
    if ( (UnitType != nullptr) && (strcmp( UnitType, "FFCU") == 0) )
    {
        win32Structure.FieldXMid = FieldValue::NotFitted;
    }
    win32Structure.FieldXMid = Configuration::GetUInt( "HW", "FieldXMid", nullptr, win32Structure.FieldXMid );

    win32Structure.AxisXMid = Convert::ConstantTo<SignalBipolar>( 0 );
    if ( (UnitType != nullptr) && (strcmp( UnitType, "SJU") == 0) )
    {
        win32Structure.AxisXMid = SignalBipolar::NotFitted;
    }
    if ( (UnitType != nullptr) && (strcmp( UnitType, "FFCU") == 0) )
    {
        win32Structure.AxisXMid = SignalBipolar::NotFitted;
    }
    win32Structure.AxisXMid = Configuration::GetInt( "HW", "AxisXMid", nullptr, win32Structure.AxisXMid );

    win32Structure.FieldXHigh = (FieldValue::Maximum / 2) + ((FieldValue::Maximum) * 18 / 360);
    if ( (UnitType != nullptr) && (strcmp( UnitType, "SJU") == 0) )
    {
        win32Structure.FieldXHigh = FieldValue::NotFitted;
    }
    if ( (UnitType != nullptr) && (strcmp( UnitType, "FFCU") == 0) )
    {
        win32Structure.FieldXHigh = FieldValue::Maximum;
    }
    win32Structure.FieldXHigh = Configuration::GetUInt( "HW", "FieldXHigh", nullptr, win32Structure.FieldXHigh );

    win32Structure.AxisXHigh = Convert::ConstantTo<SignalBipolar>( 102 );
    if ( (UnitType != nullptr) && (strcmp( UnitType, "SJU") == 0) )
    {
        win32Structure.AxisXHigh = SignalBipolar::NotFitted;
    }
    if ( (UnitType != nullptr) && (strcmp( UnitType, "FFCU") == 0) )
    {
        win32Structure.AxisXHigh = Convert::ConstantTo<SignalBipolar>( 0 );
    }
    win32Structure.AxisXHigh = Configuration::GetInt( "HW", "AxisXHigh", nullptr, win32Structure.AxisXHigh );

    win32Structure.AxisYFitted = true;
    if ( (UnitType != nullptr) && (strcmp( UnitType, "SJU") == 0) )
    {
        win32Structure.AxisYFitted = false;
    }
    if ( (UnitType != nullptr) && (strcmp( UnitType, "SMJU") == 0) )
    {
        win32Structure.AxisYFitted = false;
    }
    win32Structure.AxisYSPIFitted = false;
    if ( (UnitType != nullptr) && (strcmp( UnitType, "FFCU") == 0) )
    {
        win32Structure.AxisYSPIFitted = true;
    }
    win32Structure.AxisYRangeLow = Convert::ConstantTo<AngleDegrees>( 18 );
    if ( (UnitType != nullptr) && (strcmp( UnitType, "SJU") == 0) )
    {
        win32Structure.AxisYRangeLow = AngleDegrees::NotFitted;
    }
    if ( (UnitType != nullptr) && (strcmp( UnitType, "SMJU") == 0) )
    {
        win32Structure.AxisYRangeLow = AngleDegrees::NotFitted;
    }
    if ( (UnitType != nullptr) && (strcmp( UnitType, "FFCU") == 0) )
    {
        win32Structure.AxisYRangeLow = AngleDegrees::NotFitted;
    }
    win32Structure.AxisYRangeLow = Configuration::GetUInt( "HW", "AxisYRangeLow", nullptr, win32Structure.AxisYRangeLow );

    win32Structure.AxisYRangeHigh = Convert::ConstantTo<AngleDegrees>( 18 );
    if ( (UnitType != nullptr) && (strcmp( UnitType, "SJU") == 0) )
    {
        win32Structure.AxisYRangeHigh = AngleDegrees::NotFitted;
    }
    if ( (UnitType != nullptr) && (strcmp( UnitType, "SMJU") == 0) )
    {
        win32Structure.AxisYRangeHigh = AngleDegrees::NotFitted;
    }
    if ( (UnitType != nullptr) && (strcmp( UnitType, "FFCU") == 0) )
    {
        win32Structure.AxisYRangeHigh = AngleDegrees::NotFitted;
    }
    win32Structure.AxisYRangeHigh = Configuration::GetUInt( "HW", "AxisYRangeHigh", nullptr, win32Structure.AxisYRangeHigh );

    win32Structure.FieldYLow = (FieldValue::Maximum / 2) - ((FieldValue::Maximum) * 18 / 360);
    if ( (UnitType != nullptr) && (strcmp( UnitType, "SJU") == 0) )
    {
        win32Structure.FieldYLow = FieldValue::NotFitted;
    }
    if ( (UnitType != nullptr) && (strcmp( UnitType, "SMJU") == 0) )
    {
        win32Structure.FieldYLow = FieldValue::NotFitted;
    }
    if ( (UnitType != nullptr) && (strcmp( UnitType, "FFCU") == 0) )
    {
        win32Structure.FieldYLow = FieldValue::Minimum;
    }
    win32Structure.FieldYLow = Configuration::GetUInt( "HW", "FieldYLow", nullptr, win32Structure.FieldYLow );

    win32Structure.AxisYLow = Convert::ConstantTo<SignalBipolar>( -102 );
    if ( (UnitType != nullptr) && (strcmp( UnitType, "SJU") == 0) )
    {
        win32Structure.AxisYLow = SignalBipolar::NotFitted;
    }
    if ( (UnitType != nullptr) && (strcmp( UnitType, "SMJU") == 0) )
    {
        win32Structure.AxisYLow = SignalBipolar::NotFitted;
    }
    if ( (UnitType != nullptr) && (strcmp( UnitType, "FFCU") == 0) )
    {
        win32Structure.AxisYLow = Convert::ConstantTo<SignalBipolar>( -50 );
    }
    win32Structure.AxisYLow = Configuration::GetInt( "HW", "AxisYLow", nullptr, win32Structure.AxisYLow );

    win32Structure.FieldYMid = (FieldValue::Maximum / 2);
    if ( (UnitType != nullptr) && (strcmp( UnitType, "SJU") == 0) )
    {
        win32Structure.FieldYMid = FieldValue::NotFitted;
    }
    if ( (UnitType != nullptr) && (strcmp( UnitType, "SMJU") == 0) )
    {
        win32Structure.FieldYMid = FieldValue::NotFitted;
    }
    if ( (UnitType != nullptr) && (strcmp( UnitType, "FFCU") == 0) )
    {
        win32Structure.FieldYMid = FieldValue::NotFitted;
    }
    win32Structure.FieldYMid = Configuration::GetUInt( "HW", "FieldYMid", nullptr, win32Structure.FieldYMid );

    win32Structure.AxisYMid = Convert::ConstantTo<SignalBipolar>( 0 );
    if ( (UnitType != nullptr) && (strcmp( UnitType, "SJU") == 0) )
    {
        win32Structure.AxisYMid = SignalBipolar::NotFitted;
    }
    if ( (UnitType != nullptr) && (strcmp( UnitType, "SMJU") == 0) )
    {
        win32Structure.AxisYMid = SignalBipolar::NotFitted;
    }
    if ( (UnitType != nullptr) && (strcmp( UnitType, "FFCU") == 0) )
    {
        win32Structure.AxisYMid = SignalBipolar::NotFitted;
    }
    win32Structure.AxisYMid = Configuration::GetInt( "HW", "AxisYMid", nullptr, win32Structure.AxisYMid );

    win32Structure.FieldYHigh = (FieldValue::Maximum / 2) + ((FieldValue::Maximum) * 18 / 360);
    if ( (UnitType != nullptr) && (strcmp( UnitType, "SJU") == 0) )
    {
        win32Structure.FieldYHigh = FieldValue::NotFitted;
    }
    if ( (UnitType != nullptr) && (strcmp( UnitType, "SMJU") == 0) )
    {
        win32Structure.FieldYHigh = FieldValue::NotFitted;
    }
    if ( (UnitType != nullptr) && (strcmp( UnitType, "FFCU") == 0) )
    {
        win32Structure.FieldYHigh = FieldValue::Maximum;
    }
    win32Structure.FieldYHigh = Configuration::GetUInt( "HW", "FieldYHigh", nullptr, win32Structure.FieldYHigh );

    win32Structure.AxisYHigh = Convert::ConstantTo<SignalBipolar>( 102 );
    if ( (UnitType != nullptr) && (strcmp( UnitType, "SJU") == 0) )
    {
        win32Structure.AxisYHigh = SignalBipolar::NotFitted;
    }
    if ( (UnitType != nullptr) && (strcmp( UnitType, "SMJU") == 0) )
    {
        win32Structure.AxisYHigh = SignalBipolar::NotFitted;
    }
    if ( (UnitType != nullptr) && (strcmp( UnitType, "FFCU") == 0) )
    {
        win32Structure.AxisYHigh = Convert::ConstantTo<SignalBipolar>( 50 );
    }
    win32Structure.AxisYHigh = Configuration::GetInt( "HW", "AxisYHigh", nullptr, win32Structure.AxisYHigh );

    win32Structure.BTNVAFitted = true;
    if ( (UnitType != nullptr) && (strcmp( UnitType, "SJU") == 0) )
    {
        win32Structure.BTNVAFitted = false;
    }
    win32Structure.BTNSKFitted = true;
    if ( (UnitType != nullptr) && (strcmp( UnitType, "SJU") == 0) )
    {
        win32Structure.BTNSKFitted = false;
    }
    if ( (UnitType != nullptr) && (strcmp( UnitType, "FFCU") == 0) )
    {
        win32Structure.BTNSKFitted = false;
    }
    win32Structure.BTNTCFitted = true;
    win32Structure.BTNVANotPressedThreshold = Convert::ConstantTo<Voltage>( 1.1 );
    win32Structure.BTNVAPressedThreshold = Convert::ConstantTo<Voltage>( 0.5 );
    win32Structure.BTNSKNotPressedThreshold = Convert::ConstantTo<Voltage>( 1.1 );
    win32Structure.BTNSKPressedThreshold = Convert::ConstantTo<Voltage>( 0.5 );
    win32Structure.BTNTCNotPressedThreshold = Convert::ConstantTo<Voltage>( 1.1 );
    win32Structure.BTNTCPressedThreshold = Convert::ConstantTo<Voltage>( 0.5 );
    win32Structure.DMSWFitted = false;
    if ( (UnitType != nullptr) && (strcmp( UnitType, "HRJU") == 0) )
    {
        win32Structure.DMSWFitted = true;
    }
    win32Structure.DMSWEngagedThreshold = Voltage::NotFitted;
    if ( (UnitType != nullptr) && (strcmp( UnitType, "HRJU") == 0) )
    {
        win32Structure.DMSWEngagedThreshold = Convert::ConstantTo<Voltage>( 0.5 );
    }
    win32Structure.DMSWDisengagedThreshold = Voltage::NotFitted;
    if ( (UnitType != nullptr) && (strcmp( UnitType, "HRJU") == 0) )
    {
        win32Structure.DMSWDisengagedThreshold = Convert::ConstantTo<Voltage>( 1.1 );
    }
    win32Structure.BEEPFitted = false;
    if ( (UnitType != nullptr) && (strcmp( UnitType, "HRJU") == 0) )
    {
        win32Structure.BEEPFitted = true;
    }
    win32Structure.MON48VRHigh = Convert::ConstantTo<ResistanceHigh>( 47000 );
    win32Structure.MON48VRLow = Convert::ConstantTo<ResistanceHigh>( 2400 );
    win32Structure.MON5VRHigh = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.MON5VRLow = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.BUF5VCRHigh = Convert::ConstantTo<ResistanceHigh>( 10000 );
    win32Structure.BUF5VCRLow = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.InternalADCVREF = Convert::ConstantTo<Voltage>( 3.3 );
    win32Structure.BTNVABalancedIlluminationMax = UINT16_MAX;
    if ( (UnitType != nullptr) && (strcmp( UnitType, "SJU") == 0) )
    {
        win32Structure.BTNVABalancedIlluminationMax = 0;
    }
    win32Structure.BTNVABalancedIlluminationMin = 0;
    win32Structure.BTNSKBalancedIlluminationMax = UINT16_MAX;
    if ( (UnitType != nullptr) && (strcmp( UnitType, "SJU") == 0) )
    {
        win32Structure.BTNSKBalancedIlluminationMax = 0;
    }
    if ( (UnitType != nullptr) && (strcmp( UnitType, "FFCU") == 0) )
    {
        win32Structure.BTNSKBalancedIlluminationMax = 0;
    }
    win32Structure.BTNSKBalancedIlluminationMin = 0;
    win32Structure.BTNTCBalancedIlluminationMax = UINT16_MAX;
    win32Structure.BTNTCBalancedIlluminationMin = 0;
    win32Structure.WarningBalancedIlluminationMax = UINT16_MAX;
    if ( (UnitType != nullptr) && (strcmp( UnitType, "SJU") == 0) )
    {
        win32Structure.WarningBalancedIlluminationMax = 0;
    }
    win32Structure.WarningBalancedIlluminationMin = 0;
    win32Structure.Indication1BalancedIlluminationMax = UINT16_MAX;
    if ( (UnitType != nullptr) && (strcmp( UnitType, "SJU") == 0) )
    {
        win32Structure.Indication1BalancedIlluminationMax = 0;
    }
    if ( (UnitType != nullptr) && (strcmp( UnitType, "FFCU") == 0) )
    {
        win32Structure.Indication1BalancedIlluminationMax = 0;
    }
    win32Structure.Indication1BalancedIlluminationMin = 0;
    win32Structure.CTRLBalancedIlluminationMax = UINT16_MAX;
    win32Structure.CTRLBalancedIlluminationMin = 0;
    win32Structure.LOCK1BalancedIlluminationMax = UINT16_MAX;
    win32Structure.LOCK1BalancedIlluminationMin = 0;
    win32Structure.LOCK2BalancedIlluminationMax = UINT16_MAX;
    win32Structure.LOCK2BalancedIlluminationMin = 0;
    win32Structure.Indication2BalancedIlluminationMax = UINT16_MAX;
    if ( (UnitType != nullptr) && (strcmp( UnitType, "SJU") == 0) )
    {
        win32Structure.Indication2BalancedIlluminationMax = 0;
    }
    if ( (UnitType != nullptr) && (strcmp( UnitType, "FFCU") == 0) )
    {
        win32Structure.Indication2BalancedIlluminationMax = 0;
    }
    win32Structure.Indication2BalancedIlluminationMin = 0;
    win32Structure.JETanchorBalancedIlluminationMax = UINT16_MAX;
    if ( (UnitType != nullptr) && (strcmp( UnitType, "SJU") == 0) )
    {
        win32Structure.JETanchorBalancedIlluminationMax = 0;
    }
    if ( (UnitType != nullptr) && (strcmp( UnitType, "FFCU") == 0) )
    {
        win32Structure.JETanchorBalancedIlluminationMax = 0;
    }
    win32Structure.JETanchorBalancedIlluminationMin = 0;
    win32Structure.SKBalancedIlluminationMax = UINT16_MAX;
    if ( (UnitType != nullptr) && (strcmp( UnitType, "SJU") == 0) )
    {
        win32Structure.SKBalancedIlluminationMax = 0;
    }
    if ( (UnitType != nullptr) && (strcmp( UnitType, "FFCU") == 0) )
    {
        win32Structure.SKBalancedIlluminationMax = 0;
    }
    win32Structure.SKBalancedIlluminationMin = 0;
    win32Structure.VABalancedIlluminationMax = UINT16_MAX;
    if ( (UnitType != nullptr) && (strcmp( UnitType, "SJU") == 0) )
    {
        win32Structure.VABalancedIlluminationMax = 0;
    }
    if ( (UnitType != nullptr) && (strcmp( UnitType, "FFCU") == 0) )
    {
        win32Structure.VABalancedIlluminationMax = 0;
    }
    win32Structure.VABalancedIlluminationMin = 0;
}
