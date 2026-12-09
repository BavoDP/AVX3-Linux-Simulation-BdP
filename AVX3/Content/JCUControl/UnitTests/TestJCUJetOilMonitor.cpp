/// Test the JetOilMonitor class.
///
///

// Includes

#include "HamRTime/Extensions/UnitTest/GoogleTest.h"
#include "HamRTime/Math/Math.h"
#include "HJTypes/Types.h"
#include "HJDataUtilities/Convert.h"

#include "AVX3Protocol/Protocol.h"
#include "AVX3Population/JCUmainPopulation.h"
#include "AVX3Calibration/JCUmainCalibration.h"
#include "AVX3NodeRecords/JCUControlNodeRecord.h"

#include "JetOilMonitor.h"

#include "JCUControlParameters.h"
#include "Generated/HWMap.h"

using namespace AVX3;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Drivers;
using namespace HamJet::RTE::Math;
using namespace HamJet::Characteristics::Population;
using namespace HamJet::Characteristics::Calibration;
using namespace HamJet::Protocols;

namespace MockVariables
{
    static SignalType HydraulicOilTemperatureSignalType;
    static JetSensorInput HydraulicOilTemperatureInput;
    static TemperatureBipolar HydraulicOilTemperatureOffset;
    static GainSuperHighLong HydraulicOilTemperatureGain;
    static TemperatureBipolarShortish HydraulicOilTemperatureSensorMaximum;
    static TemperatureBipolarShortish HydraulicOilTemperatureSensorMinimum;
    static TemperatureBipolarShortish HydraulicOilTemperatureHighLimit;

    static SignalType HydraulicOilPressureSignalType;
    static JetSensorInput HydraulicOilPressureInput;
    static PressureBipolar HydraulicOilPressureOffset;
    static GainSuperHighLong HydraulicOilPressureGain;
    static PressureShort HydraulicOilPressureSensorMaximum;
    static PressureShort HydraulicOilPressureSensorCapMaximum;
    static PressureShort HydraulicOilPressureSensorMinimum;
    static float HydraulicOilPressureSensorCapMinimum;
    static PressureShort HydraulicOilPressureHighLimit;
    static PressureShort HydraulicOilPressureLowLimit;

    static SignalType HydraulicOilLevelSignalType;
    static JetSensorInput HydraulicOilLevelInput;

    static SignalType BearingOilTemperatureSignalType;
    static JetSensorInput BearingOilTemperatureInput;
    static TemperatureBipolar BearingOilTemperatureOffset;
    static GainSuperHighLong BearingOilTemperatureGain;
    static TemperatureBipolarShortish BearingOilTemperatureSensorMaximum;
    static TemperatureBipolarShortish BearingOilTemperatureSensorMinimum;
    static TemperatureBipolarShortish BearingOilTemperatureHighLimit;

    static SignalType BearingOilPressureSignalType;
    static JetSensorInput BearingOilPressureInput;

    static SignalType BearingOilLevelSignalType;
    static JetSensorInput BearingOilLevelInput;

    static int32_t ADCFieldJHPU_LVL;
    static int32_t ADCFieldJHPU_TEMP;
    static int32_t ADCFieldBRNG_LVL;
    static int32_t ADCFieldFLEX_4TO20MA;
    static int32_t ADCFieldFLEX_RES;

    static HamJet::Protocols::BaseProtocol::IParameterGroup* pLastSentMessage;

    static float HydraulicOilPressureSensorFSD;

    AVX3::JCUControlNodeRecord::ParametersSection nodeRecordParameters;
}

class TestJetOilMonitor : public testing::Test
{
public:
    void SetUp() override
    {
        if ( JCUmainCalibration::Status == ErrorNotInitialised )
        {
            JCUmainCalibration::Init();
        }
        if ( JCUmainPopulation::Status == ErrorNotInitialised )
        {
            JCUmainPopulation::Init();
        }
        static AbsoluteSensorBuilder jhpuOilLevelSensorBuilder;
        static AbsoluteSensorBuilder jhpuOilTemperatureSensorBuilder;
        static AbsoluteSensorBuilder jhpuOilPressureSensorBuilder;
        static AbsoluteSensorBuilder bearingOilLevelSensorBuilder;
        static AbsoluteSensorBuilder bearingOilTemperatureSensorBuilder;
        static AbsoluteSensorBuilder bearingOilPressureSensorBuilder;

        JetOilMonitor::Init( JCUmainPopulation::Status, JCUmainCalibration::Status,
            JetOilMonitor::JetOilSensorBuilders{ &jhpuOilLevelSensorBuilder, &jhpuOilTemperatureSensorBuilder, &jhpuOilPressureSensorBuilder,
                                                 &bearingOilLevelSensorBuilder, &bearingOilTemperatureSensorBuilder, &bearingOilPressureSensorBuilder } );
    }

protected:

    // The following test sequences are called from multiple actual tests
    // so are defined as class methods
    void TestHydraulicOilTemperature( void ( *ptempSetFunction )( float, bool ) );
    void TestHydraulicOilPressure();
    void TestHydraulicOilLevel( void ( *plevelSetFunction )( Discrete ), bool testForUnpluggedSensor = true );

    void TestBearingOilTemperature( void ( *ptempSetFunction )( float, bool ) );
    void TestBearingOilTemperatureDiscrete( void ( *ptempSetFunction )( Discrete ) );
    void TestBearingOilLevel( void ( *plevelSetFunction )( Discrete ), bool testForUnpluggedSensor = true );
    void TestBearingOilPressure( void( *plevelSetFunction )( Discrete ) );
};

HJ_CONTAINS_DEATH( TestJetOilMonitor );


void SetNodeRecordParameters()
{
    auto& jetOilStatusParameters = MockVariables::nodeRecordParameters.PropulsionLine.JetOilStatus;

    jetOilStatusParameters.HydraulicOilTemperatureIsFitted = true;
    jetOilStatusParameters.HydraulicOilTemperature.SignalType = MockVariables::HydraulicOilTemperatureSignalType;
    jetOilStatusParameters.HydraulicOilTemperature.Input = MockVariables::HydraulicOilTemperatureInput;
    jetOilStatusParameters.HydraulicOilTemperature.Offset = MockVariables::HydraulicOilTemperatureOffset;
    jetOilStatusParameters.HydraulicOilTemperature.Gain = MockVariables::HydraulicOilTemperatureGain;
    jetOilStatusParameters.HydraulicOilTemperature.SensorMaximum = MockVariables::HydraulicOilTemperatureSensorMaximum;
    jetOilStatusParameters.HydraulicOilTemperature.SensorMinimum = MockVariables::HydraulicOilTemperatureSensorMinimum;
    jetOilStatusParameters.HydraulicOilTemperature.HighLimit = MockVariables::HydraulicOilTemperatureHighLimit;

    jetOilStatusParameters.HydraulicOilPressureIsFitted = true;
    jetOilStatusParameters.HydraulicOilPressure.SignalType = MockVariables::HydraulicOilPressureSignalType;
    jetOilStatusParameters.HydraulicOilPressure.Input = MockVariables::HydraulicOilPressureInput;
    jetOilStatusParameters.HydraulicOilPressure.Offset = MockVariables::HydraulicOilPressureOffset;
    jetOilStatusParameters.HydraulicOilPressure.Gain = MockVariables::HydraulicOilPressureGain;
    jetOilStatusParameters.HydraulicOilPressure.SensorMaximum = MockVariables::HydraulicOilPressureSensorMaximum;
    jetOilStatusParameters.HydraulicOilPressure.SensorMinimum = MockVariables::HydraulicOilPressureSensorMinimum;
    jetOilStatusParameters.HydraulicOilPressure.HighLimit = MockVariables::HydraulicOilPressureHighLimit;
    jetOilStatusParameters.HydraulicOilPressure.LowLimit = MockVariables::HydraulicOilPressureLowLimit;

    jetOilStatusParameters.HydraulicOilLevelIsFitted = true;
    jetOilStatusParameters.HydraulicOilLevel.SignalType = MockVariables::HydraulicOilLevelSignalType;
    jetOilStatusParameters.HydraulicOilLevel.Input = MockVariables::HydraulicOilLevelInput;

    jetOilStatusParameters.BearingOilTemperatureIsFitted = true;
    jetOilStatusParameters.BearingOilTemperature.SignalType = MockVariables::BearingOilTemperatureSignalType;
    jetOilStatusParameters.BearingOilTemperature.Input = MockVariables::BearingOilTemperatureInput;
    jetOilStatusParameters.BearingOilTemperature.Offset = MockVariables::BearingOilTemperatureOffset;
    jetOilStatusParameters.BearingOilTemperature.Gain = MockVariables::BearingOilTemperatureGain;
    jetOilStatusParameters.BearingOilTemperature.SensorMaximum = MockVariables::BearingOilTemperatureSensorMaximum;
    jetOilStatusParameters.BearingOilTemperature.SensorMinimum = MockVariables::BearingOilTemperatureSensorMinimum;
    jetOilStatusParameters.BearingOilTemperature.HighLimit = MockVariables::BearingOilTemperatureHighLimit;

    jetOilStatusParameters.BearingOilPressureIsFitted = true;
    jetOilStatusParameters.BearingOilPressure.SignalType = MockVariables::BearingOilPressureSignalType;
    jetOilStatusParameters.BearingOilPressure.Input = MockVariables::BearingOilPressureInput;

    jetOilStatusParameters.BearingOilLevelIsFitted = true;
    jetOilStatusParameters.BearingOilLevel.SignalType = MockVariables::BearingOilLevelSignalType;
    jetOilStatusParameters.BearingOilLevel.Input = MockVariables::BearingOilLevelInput;
}

void SetParametersNotFitted()
{
    MockVariables::HydraulicOilTemperatureSignalType = SignalType::NotFitted;
    MockVariables::HydraulicOilTemperatureInput = JetSensorInput::NotFitted;
    MockVariables::HydraulicOilPressureSignalType = SignalType::NotFitted;
    MockVariables::HydraulicOilPressureInput = JetSensorInput::NotFitted;
    MockVariables::HydraulicOilLevelSignalType = SignalType::NotFitted;
    MockVariables::HydraulicOilLevelInput = JetSensorInput::NotFitted;

    MockVariables::BearingOilTemperatureSignalType = SignalType::NotFitted;
    MockVariables::BearingOilTemperatureInput = JetSensorInput::NotFitted;
    MockVariables::BearingOilPressureSignalType = SignalType::NotFitted;
    MockVariables::BearingOilPressureInput = JetSensorInput::NotFitted;
    MockVariables::BearingOilLevelSignalType = SignalType::NotFitted;
    MockVariables::BearingOilLevelInput = JetSensorInput::NotFitted;

    SetNodeRecordParameters();
}


void SetRNLIParameters()
{
    MockVariables::HydraulicOilTemperatureHighLimit = Convert::IntegerTo<TemperatureBipolarShortish>( 90 );
    MockVariables::HydraulicOilPressureHighLimit = Convert::IntegerTo<PressureShort>( 9000 );
    MockVariables::HydraulicOilPressureLowLimit = Convert::IntegerTo<PressureShort>( 1000 );

    // LM60 on JHPU_TEMP
    MockVariables::HydraulicOilTemperatureSignalType = SignalType::Voltage;
    MockVariables::HydraulicOilTemperatureInput = JetSensorInput::JHPU_TEMP;
    MockVariables::HydraulicOilTemperatureOffset = Convert::FloatTo<TemperatureBipolar>( -68.24f );
    MockVariables::HydraulicOilTemperatureGain = Convert::FloatTo<GainSuperHighLong>( 160.722f );
    MockVariables::HydraulicOilTemperatureSensorMaximum = Convert::IntegerTo<TemperatureBipolarShortish>( 135 );
    MockVariables::HydraulicOilTemperatureSensorMinimum = Convert::IntegerTo<TemperatureBipolarShortish>( -10 );

    // Danfoss 4 to 20 mA on FLEX_4TO20MA
    MockVariables::HydraulicOilPressureSignalType = SignalType::Current;
    MockVariables::HydraulicOilPressureInput = JetSensorInput::FLEX_4TO20MA;
    MockVariables::HydraulicOilPressureOffset = Convert::IntegerTo<PressureBipolar>( -2500 );
    MockVariables::HydraulicOilPressureGain = Convert::IntegerTo<GainSuperHighLong>( 625000 );
    MockVariables::HydraulicOilPressureSensorMaximum = Convert::IntegerTo<PressureShort>( 11000 );
    MockVariables::HydraulicOilPressureSensorCapMaximum = Convert::IntegerTo<PressureShort>( 10000 );
    MockVariables::HydraulicOilPressureSensorMinimum = Convert::IntegerTo<PressureShort>( 0 );
    MockVariables::HydraulicOilPressureSensorCapMinimum = -600.0f;
    MockVariables::HydraulicOilPressureSensorFSD = 100.0f;

    // Honeywell Opto on JHPU_LVL
    // Note: Verion 9 and earlier Node Records will show this Parameter as SignalType::SwitchNormallyOpen.
    //       TTLSwitchNormallyLow added As Of SWB-26-7 : HTX52 sensors.
    //       Node record generation handles this re-mapping for older node records.
    MockVariables::HydraulicOilLevelSignalType = SignalType::TTLSwitchNormallyLow;
    MockVariables::HydraulicOilLevelInput = JetSensorInput::JHPU_LVL;

    MockVariables::BearingOilLevelSignalType = SignalType::NotFitted;
    MockVariables::BearingOilLevelInput = JetSensorInput::NotFitted;
    MockVariables::BearingOilPressureSignalType = SignalType::NotFitted;
    MockVariables::BearingOilPressureInput = JetSensorInput::NotFitted;
    MockVariables::BearingOilTemperatureSignalType = SignalType::NotFitted;
    MockVariables::BearingOilTemperatureInput = JetSensorInput::NotFitted;

    SetNodeRecordParameters();
}

void Set213LikeParameters()
{
    MockVariables::HydraulicOilTemperatureHighLimit = Convert::IntegerTo<TemperatureBipolarShortish>( 90 );
    MockVariables::HydraulicOilPressureHighLimit = Convert::IntegerTo<PressureShort>( 9000 );
    MockVariables::HydraulicOilPressureLowLimit = Convert::IntegerTo<PressureShort>( 1000 );
    MockVariables::BearingOilTemperatureHighLimit = Convert::IntegerTo<TemperatureBipolarShortish>( 90 );

    // LM60 on JHPU_TEMP
    MockVariables::HydraulicOilTemperatureSignalType = SignalType::Voltage;
    MockVariables::HydraulicOilTemperatureInput = JetSensorInput::JHPU_TEMP;
    MockVariables::HydraulicOilTemperatureOffset = Convert::FloatTo<TemperatureBipolar>( -68.24f );
    MockVariables::HydraulicOilTemperatureGain = Convert::FloatTo<GainSuperHighLong>( 160.722f );
    MockVariables::HydraulicOilTemperatureSensorMaximum = Convert::IntegerTo<TemperatureBipolarShortish>( 125 );
    MockVariables::HydraulicOilTemperatureSensorMinimum = Convert::IntegerTo<TemperatureBipolarShortish>( -20 );

    // Not Fitted
    MockVariables::HydraulicOilPressureSignalType = SignalType::NotFitted;
    MockVariables::HydraulicOilPressureInput = JetSensorInput::NotFitted;
    MockVariables::HydraulicOilPressureOffset = PressureBipolar::NotFitted;
    MockVariables::HydraulicOilPressureGain = GainSuperHighLong::NotFitted;
    MockVariables::HydraulicOilPressureSensorMaximum = PressureShort::NotFitted;
    MockVariables::HydraulicOilPressureSensorCapMaximum = Convert::IntegerTo<PressureShort>( 10000 );
    MockVariables::HydraulicOilPressureSensorMinimum = PressureShort::NotFitted;
    MockVariables::HydraulicOilPressureSensorCapMinimum = -600.0f;
    MockVariables::HydraulicOilPressureSensorFSD = 100.0f;

    // Honeywell Opto on JHPU_LVL
    MockVariables::HydraulicOilLevelSignalType = SignalType::TTLSwitchNormallyLow;
    MockVariables::HydraulicOilLevelInput = JetSensorInput::JHPU_LVL;

    // Not Fitted
    MockVariables::BearingOilLevelSignalType = SignalType::NotFitted;
    MockVariables::BearingOilLevelInput = JetSensorInput::NotFitted;

    // Not Fitted
    MockVariables::BearingOilPressureSignalType = SignalType::NotFitted;
    MockVariables::BearingOilPressureInput = JetSensorInput::NotFitted;

    // PT100 on FLEX_RES
    MockVariables::BearingOilTemperatureSignalType = SignalType::ResistanceVeryLow;
    MockVariables::BearingOilTemperatureInput = JetSensorInput::FLEX_RES;
    MockVariables::BearingOilTemperatureOffset = Convert::FloatTo<TemperatureBipolar>( -259.74f );
    MockVariables::BearingOilTemperatureGain = Convert::FloatTo<GainSuperHighLong>( 2.597f );
    MockVariables::BearingOilTemperatureSensorMaximum = Convert::IntegerTo<TemperatureBipolarShortish>( 150 );
    MockVariables::BearingOilTemperatureSensorMinimum = Convert::IntegerTo<TemperatureBipolarShortish>( -20 );

    SetNodeRecordParameters();
}

void Set521LikeParameters()
{
    MockVariables::HydraulicOilTemperatureHighLimit = Convert::IntegerTo<TemperatureBipolarShortish>( 90 );
    MockVariables::HydraulicOilPressureHighLimit = Convert::IntegerTo<PressureShort>( 9000 );
    MockVariables::HydraulicOilPressureLowLimit = Convert::IntegerTo<PressureShort>( 1000 );

    // Hydraulic Oil Temperature: PT100 on FLEX_RES ( resistance )
    MockVariables::HydraulicOilTemperatureSignalType = SignalType::ResistanceVeryLow;
    MockVariables::HydraulicOilTemperatureInput = JetSensorInput::FLEX_RES;
    MockVariables::HydraulicOilTemperatureOffset = Convert::FloatTo<TemperatureBipolar>( -259.74f );
    MockVariables::HydraulicOilTemperatureGain = Convert::FloatTo<GainSuperHighLong>( 2.597f );
    // For the PT100, ANY ADC reading could be a valid value!!
    MockVariables::HydraulicOilTemperatureSensorMaximum = TemperatureBipolarShortish::NotFitted;
    MockVariables::HydraulicOilTemperatureSensorMinimum = TemperatureBipolarShortish::NotFitted;

    // Hydraulic Oil Pressure: Danfoss 4 to 20 mA on FLEX_4TO20MA
    MockVariables::HydraulicOilPressureSignalType = SignalType::Current;
    MockVariables::HydraulicOilPressureInput = JetSensorInput::FLEX_4TO20MA;
    MockVariables::HydraulicOilPressureOffset = Convert::IntegerTo<PressureBipolar>( -2500 );
    MockVariables::HydraulicOilPressureGain = Convert::IntegerTo<GainSuperHighLong>( 625000 );
    MockVariables::HydraulicOilPressureSensorMaximum = Convert::IntegerTo<PressureShort>( 11000 );
    MockVariables::HydraulicOilPressureSensorCapMaximum = Convert::IntegerTo<PressureShort>( 10000 );
    MockVariables::HydraulicOilPressureSensorMinimum = Convert::IntegerTo<PressureShort>( 0 );
    MockVariables::HydraulicOilPressureSensorCapMinimum = -600.0f;
    MockVariables::HydraulicOilPressureSensorFSD = 100.0f;

    // Hydraulic Oil Level: Honeywell Opto on JHPU_LVL
    MockVariables::HydraulicOilLevelSignalType = SignalType::TTLSwitchNormallyLow;
    MockVariables::HydraulicOilLevelInput = JetSensorInput::JHPU_LVL;

    // Bearing Oil Level: Honeywell Opto on BRNG_LVL
    // Note: Verion 9 and earlier Node Records will show this Parameter as SignalType::SwitchNormallyOpen.
    //       TTLSwitchNormallyLow added As Of SWB-26-7 : HTX52 sensors.
    //       Node record generation handles this re-mapping for older node records.
    MockVariables::BearingOilLevelSignalType = SignalType::TTLSwitchNormallyLow;
    MockVariables::BearingOilLevelInput = JetSensorInput::BRNG_LVL;

    // Bearing Oil Pressure: Not Fitted
    MockVariables::BearingOilPressureSignalType = SignalType::NotFitted;
    MockVariables::BearingOilPressureInput = JetSensorInput::NotFitted;

    // Bearing Temperature: Normally Closed Switch on JHPU_TEMP
    MockVariables::BearingOilTemperatureSignalType = SignalType::SwitchNormallyClosed;
    MockVariables::BearingOilTemperatureInput = JetSensorInput::JHPU_TEMP;

    SetNodeRecordParameters();
}

void Set651LikeParameters()
{
    MockVariables::HydraulicOilTemperatureHighLimit = Convert::IntegerTo<TemperatureBipolarShortish>( 90 );
    MockVariables::HydraulicOilPressureHighLimit = Convert::IntegerTo<PressureShort>( 9000 );
    MockVariables::HydraulicOilPressureLowLimit = Convert::IntegerTo<PressureShort>( 1000 );
    MockVariables::BearingOilTemperatureHighLimit = Convert::IntegerTo<TemperatureBipolarShortish>( 90 );

    // Hydraulic Oil Temperature: LM60 on JHPU_TEMP
    MockVariables::HydraulicOilTemperatureSignalType = SignalType::Voltage;
    MockVariables::HydraulicOilTemperatureInput = JetSensorInput::JHPU_TEMP;
    MockVariables::HydraulicOilTemperatureOffset = Convert::FloatTo<TemperatureBipolar>( -68.24f );
    MockVariables::HydraulicOilTemperatureGain = Convert::FloatTo<GainSuperHighLong>( 160.722f );
    MockVariables::HydraulicOilTemperatureSensorMaximum = Convert::IntegerTo<TemperatureBipolarShortish>( 125 );
    MockVariables::HydraulicOilTemperatureSensorMinimum = Convert::IntegerTo<TemperatureBipolarShortish>( -20 );

    // Hydraulic Oil Pressure: IFM PT5401 4 to 20 mA on FLEX_4TO20MA
    MockVariables::HydraulicOilPressureSignalType = SignalType::Current;
    MockVariables::HydraulicOilPressureInput = JetSensorInput::FLEX_4TO20MA;
    MockVariables::HydraulicOilPressureOffset = Convert::IntegerTo<PressureBipolar>( -6250 );
    MockVariables::HydraulicOilPressureGain = Convert::IntegerTo<GainSuperHighLong>( 1562500 );
    MockVariables::HydraulicOilPressureSensorMaximum = Convert::IntegerTo<PressureShort>( 25000 );
    MockVariables::HydraulicOilPressureSensorCapMaximum = Convert::IntegerTo<PressureShort>( 25000 );
    MockVariables::HydraulicOilPressureSensorMinimum = Convert::IntegerTo<PressureShort>( 0 );
    MockVariables::HydraulicOilPressureSensorCapMinimum = -1500.0f;
    MockVariables::HydraulicOilPressureSensorFSD = 250.0f;

    // Hydraulic Oil Level: Honeywell Opto on JHPU_LVL
    // Note: Verion 9 and earlier Node Records will show this Parameter as SignalType::SwitchNormallyOpen.
    //       TTLSwitchNormallyLow added As Of SWB-26-7 : HTX52 sensors.
    //       Node record generation handles this re-mapping for older node records.
    MockVariables::HydraulicOilLevelSignalType = SignalType::TTLSwitchNormallyLow;
    MockVariables::HydraulicOilLevelInput = JetSensorInput::JHPU_LVL;

    // Bearing Temperature: PT100 on FLEX_RES
    MockVariables::BearingOilTemperatureSignalType = SignalType::ResistanceVeryLow;
    MockVariables::BearingOilTemperatureInput = JetSensorInput::FLEX_RES;
    MockVariables::BearingOilTemperatureOffset = Convert::FloatTo<TemperatureBipolar>( -259.74f );
    MockVariables::BearingOilTemperatureGain = Convert::FloatTo<GainSuperHighLong>( 2.597f );
    // For the PT100, ANY ADC reading could be a valid value!!
    MockVariables::BearingOilTemperatureSensorMaximum = TemperatureBipolarShortish::NotFitted;
    MockVariables::BearingOilTemperatureSensorMinimum = TemperatureBipolarShortish::NotFitted;

    // Bearing Oil Pressure: Suco Switch on BRNG_LVL
    MockVariables::BearingOilPressureSignalType = SignalType::SwitchNormallyClosed;
    MockVariables::BearingOilPressureInput = JetSensorInput::BRNG_LVL;

    // Bearing Oil Level: Not Fitted
    // Note that in this configuration the a Suco switch bearing oil level sensor
    // may be fitted in parallel to the bearing oil pressure switch - but the software doesn't
    // need to worry about this - a fault on either will close the switch and trigger the pressure fault.
    // The alarm this triggers is "Bearing Oil Crtitical" which can be interpreted as *either* pressure or level
    // (and low oil level is likely to trigger low oil pressure anyway)
    MockVariables::BearingOilLevelSignalType = SignalType::NotFitted;
    MockVariables::BearingOilLevelInput = JetSensorInput::NotFitted;

    SetNodeRecordParameters();
}

void Set651CertifiedLikeParameters()
{
    MockVariables::HydraulicOilTemperatureHighLimit = Convert::IntegerTo<TemperatureBipolarShortish>( 90 );
    MockVariables::HydraulicOilPressureHighLimit = Convert::IntegerTo<PressureShort>( 9000 );
    MockVariables::HydraulicOilPressureLowLimit = Convert::IntegerTo<PressureShort>( 1000 );
    MockVariables::BearingOilTemperatureHighLimit = Convert::IntegerTo<TemperatureBipolarShortish>( 90 );

    // Hydraulic Oil Temperature: NotFitted
    MockVariables::HydraulicOilTemperatureSignalType = SignalType::NotFitted;
    MockVariables::HydraulicOilTemperatureInput = JetSensorInput::NotFitted;

    // Hydraulic Oil Pressure: IFM PT5401 4 to 20 mA on FLEX_4TO20MA
    MockVariables::HydraulicOilPressureSignalType = SignalType::Current;
    MockVariables::HydraulicOilPressureInput = JetSensorInput::FLEX_4TO20MA;
    MockVariables::HydraulicOilPressureOffset = Convert::IntegerTo<PressureBipolar>( -6250 );
    MockVariables::HydraulicOilPressureGain = Convert::IntegerTo<GainSuperHighLong>( 1562500 );
    MockVariables::HydraulicOilPressureSensorMaximum = Convert::IntegerTo<PressureShort>( 25000 );
    MockVariables::HydraulicOilPressureSensorCapMaximum = Convert::IntegerTo<PressureShort>( 25000 );
    MockVariables::HydraulicOilPressureSensorMinimum = Convert::IntegerTo<PressureShort>( 0 );
    MockVariables::HydraulicOilPressureSensorCapMinimum = -1500.0f;
    MockVariables::HydraulicOilPressureSensorFSD = 250.0f;

    // Hydraulic Oil Level: Honeywell Opto on JHPU_LVL
    MockVariables::HydraulicOilLevelSignalType = SignalType::TTLSwitchNormallyLow;
    MockVariables::HydraulicOilLevelInput = JetSensorInput::JHPU_LVL;

    // Bearing Temperature: PT100 on FLEX_RES
    MockVariables::BearingOilTemperatureSignalType = SignalType::ResistanceVeryLow;
    MockVariables::BearingOilTemperatureInput = JetSensorInput::FLEX_RES;
    MockVariables::BearingOilTemperatureOffset = Convert::FloatTo<TemperatureBipolar>( -259.74f );
    MockVariables::BearingOilTemperatureGain = Convert::FloatTo<GainSuperHighLong>( 2.597f );
    // For the PT100, ANY ADC reading could be a valid value!!
    MockVariables::BearingOilTemperatureSensorMaximum = TemperatureBipolarShortish::NotFitted;
    MockVariables::BearingOilTemperatureSensorMinimum = TemperatureBipolarShortish::NotFitted;

    // Bearing Oil Pressure: Suco Switch on JHPU_TEMP
    MockVariables::BearingOilPressureSignalType = SignalType::SwitchNormallyClosed;
    MockVariables::BearingOilPressureInput = JetSensorInput::JHPU_TEMP;

    // Bearing Oil Level: Honeywell Opto on BRNG_LVL
    // Note: Verion 9 and earlier Node Records will show this Parameter as SignalType::SwitchNormallyOpen.
    //       TTLSwitchNormallyLow added As Of SWB-26-7 : HTX52 sensors.
    //       Node record generation handles this re-mapping for older node records.
    MockVariables::BearingOilLevelSignalType = SignalType::TTLSwitchNormallyLow;
    MockVariables::BearingOilLevelInput = JetSensorInput::BRNG_LVL;

    SetNodeRecordParameters();
}

void Set810JCU1LikeParameters()
{
    MockVariables::HydraulicOilTemperatureHighLimit = Convert::IntegerTo<TemperatureBipolarShortish>( 90 );
    MockVariables::HydraulicOilPressureHighLimit = Convert::IntegerTo<PressureShort>( 9000 );
    MockVariables::HydraulicOilPressureLowLimit = Convert::IntegerTo<PressureShort>( 1000 );

    // Hydraulic Oil Temperature: Not Fitted
    MockVariables::HydraulicOilTemperatureSignalType = SignalType::NotFitted;
    MockVariables::HydraulicOilTemperatureInput = JetSensorInput::NotFitted;

    // Hydraulic Oil Pressure: Not Fitted
    MockVariables::HydraulicOilPressureSignalType = SignalType::NotFitted;
    MockVariables::HydraulicOilPressureInput = JetSensorInput::NotFitted;

    // Hydraulic Oil Level: Not Fitted
    MockVariables::HydraulicOilLevelSignalType = SignalType::NotFitted;
    MockVariables::HydraulicOilLevelInput = JetSensorInput::NotFitted;

    // Bearing Oil Level: Honeywell Opto switch on BRNG_LVL
    // Note: Verion 9 and earlier Node Records will show this Parameter as SignalType::SwitchNormallyOpen.
    //       TTLSwitchNormallyLow added As Of SWB-26-7 : HTX52 sensors.
    //       Node record generation handles this re-mapping for older node records.
    MockVariables::BearingOilLevelSignalType = SignalType::TTLSwitchNormallyLow;
    MockVariables::BearingOilLevelInput = JetSensorInput::BRNG_LVL;

    // Bearing Oil Pressure: Normally Open switch on JHPU_LVL
    MockVariables::BearingOilPressureSignalType = SignalType::SwitchNormallyClosed;
    MockVariables::BearingOilPressureInput = JetSensorInput::JHPU_LVL;

    // Bearing Oil Temperature: Normally Closed Switch on JHPU_TEMP
    MockVariables::BearingOilTemperatureSignalType = SignalType::SwitchNormallyClosed;
    MockVariables::BearingOilTemperatureInput = JetSensorInput::JHPU_TEMP;

    SetNodeRecordParameters();
}

void Set810JCU2LikeParameters()
{
    MockVariables::HydraulicOilTemperatureHighLimit = Convert::IntegerTo<TemperatureBipolarShortish>( 90 );
    MockVariables::HydraulicOilPressureHighLimit = Convert::IntegerTo<PressureShort>( 9000 );
    MockVariables::HydraulicOilPressureLowLimit = Convert::IntegerTo<PressureShort>( 1000 );

    // Hydraulic Oil Temperature: PT100 on FLEX_RES ( resistance )
    MockVariables::HydraulicOilTemperatureSignalType = SignalType::ResistanceVeryLow;
    MockVariables::HydraulicOilTemperatureInput = JetSensorInput::FLEX_RES;
    MockVariables::HydraulicOilTemperatureOffset = Convert::FloatTo<TemperatureBipolar>( -259.74f );
    MockVariables::HydraulicOilTemperatureGain = Convert::FloatTo<GainSuperHighLong>( 2.597f );
    // For the PT100, ANY ADC reading could be a valid value!!
    MockVariables::HydraulicOilTemperatureSensorMaximum = TemperatureBipolarShortish::NotFitted;
    MockVariables::HydraulicOilTemperatureSensorMinimum = TemperatureBipolarShortish::NotFitted;

    // Hydraulic Oil Pressure: Danfoss 4 to 20 mA on FLEX_4TO20MA
    MockVariables::HydraulicOilPressureSignalType = SignalType::Current;
    MockVariables::HydraulicOilPressureInput = JetSensorInput::FLEX_4TO20MA;
    MockVariables::HydraulicOilPressureOffset = Convert::IntegerTo<PressureBipolar>( -2500 );
    MockVariables::HydraulicOilPressureGain = Convert::IntegerTo<GainSuperHighLong>( 625000 );
    MockVariables::HydraulicOilPressureSensorMaximum = Convert::IntegerTo<PressureShort>( 11000 );
    MockVariables::HydraulicOilPressureSensorCapMaximum = Convert::IntegerTo<PressureShort>( 10000 );
    MockVariables::HydraulicOilPressureSensorMinimum = Convert::IntegerTo<PressureShort>( 0 );
    MockVariables::HydraulicOilPressureSensorCapMinimum = -600.0f;
    MockVariables::HydraulicOilPressureSensorFSD = 100.0f;

    // Hydraulic Oil Level: Honeywell Opto on JHPU_LVL
    // Note: Verion 9 and earlier Node Records will show this Parameter as SignalType::SwitchNormallyOpen.
    //       TTLSwitchNormallyLow added As Of SWB-26-7 : HTX52 sensors.
    //       Node record generation handles this re-mapping for older node records.
    MockVariables::HydraulicOilLevelSignalType = SignalType::TTLSwitchNormallyLow;
    MockVariables::HydraulicOilLevelInput = JetSensorInput::JHPU_LVL;

    // Bearing Oil Level: NotFitted
    MockVariables::BearingOilLevelSignalType = SignalType::NotFitted;
    MockVariables::BearingOilLevelInput = JetSensorInput::NotFitted;

    // Bearing Oil Pressure: Not Fitted
    MockVariables::BearingOilPressureSignalType = SignalType::NotFitted;
    MockVariables::BearingOilPressureInput = JetSensorInput::NotFitted;

    // Bearing Temperature: NotFitted
    MockVariables::BearingOilTemperatureSignalType = SignalType::NotFitted;
    MockVariables::BearingOilTemperatureInput = JetSensorInput::NotFitted;

    SetNodeRecordParameters();
}

void SetHTX52LikeParameters()
{
    MockVariables::BearingOilTemperatureHighLimit = Convert::IntegerTo<TemperatureBipolarShortish>( 90 );
    MockVariables::HydraulicOilTemperatureHighLimit = Convert::IntegerTo<TemperatureBipolarShortish>( 90 );
    MockVariables::HydraulicOilPressureHighLimit = Convert::IntegerTo<PressureShort>( 9000 );
    MockVariables::HydraulicOilPressureLowLimit = Convert::IntegerTo<PressureShort>( 1000 );

    // Hydraulic Oil Pressure: IFM PT5401 4 to 20 mA on FLEX_4TO20MA
    MockVariables::HydraulicOilPressureSignalType = SignalType::Current;
    MockVariables::HydraulicOilPressureInput = JetSensorInput::FLEX_4TO20MA;
    MockVariables::HydraulicOilPressureOffset = Convert::IntegerTo<PressureBipolar>( -6250 );
    MockVariables::HydraulicOilPressureGain = Convert::IntegerTo<GainSuperHighLong>( 1562500 );
    MockVariables::HydraulicOilPressureSensorMaximum = Convert::IntegerTo<PressureShort>( 25000 );
    MockVariables::HydraulicOilPressureSensorCapMaximum = Convert::IntegerTo<PressureShort>( 25000 );
    MockVariables::HydraulicOilPressureSensorMinimum = Convert::IntegerTo<PressureShort>( 0 );
    MockVariables::HydraulicOilPressureSensorCapMinimum = -1500.0f;
    MockVariables::HydraulicOilPressureSensorFSD = 250.0f;

    // Bearing Temperature: IFMEfector PT100 on FLEX_RES
    MockVariables::BearingOilTemperatureSignalType = SignalType::ResistanceVeryLow;
    MockVariables::BearingOilTemperatureInput = JetSensorInput::FLEX_RES;
    MockVariables::BearingOilTemperatureOffset = Convert::FloatTo<TemperatureBipolar>( -259.74f );
    MockVariables::BearingOilTemperatureGain = Convert::FloatTo<GainSuperHighLong>( 2.597f );
    MockVariables::BearingOilTemperatureSensorMaximum = Convert::IntegerTo<TemperatureBipolarShortish>( 150 );
    MockVariables::BearingOilTemperatureSensorMinimum = Convert::IntegerTo<TemperatureBipolarShortish>( -20 );

    // Hydraulic Oil Temperature: Stauff SLTS PT100 on JHPU_TEMP
    MockVariables::HydraulicOilTemperatureSignalType = SignalType::Voltage;
    MockVariables::HydraulicOilTemperatureInput = JetSensorInput::JHPU_TEMP;
    MockVariables::HydraulicOilTemperatureOffset = Convert::FloatTo<TemperatureBipolar>( -303.8f );
    MockVariables::HydraulicOilTemperatureGain = Convert::FloatTo<GainSuperHighLong>( 660.67f );
    MockVariables::HydraulicOilTemperatureSensorMaximum = Convert::IntegerTo<TemperatureBipolarShortish>( 150 );
    MockVariables::HydraulicOilTemperatureSensorMinimum = Convert::IntegerTo<TemperatureBipolarShortish>( -20 );

    // Hydraulic Oil Level: Stauff SLTS on JHPU_LVL
    MockVariables::HydraulicOilLevelSignalType = SignalType::SwitchNormallyClosed;
    MockVariables::HydraulicOilLevelInput = JetSensorInput::JHPU_LVL;

    // Bearing Oil Level: Stauff SLTS on BRNG_LVL
    MockVariables::BearingOilLevelSignalType = SignalType::SwitchNormallyClosed;
    MockVariables::BearingOilLevelInput = JetSensorInput::BRNG_LVL;

    // Bearing Oil Pressure: Not Fitted
    MockVariables::BearingOilPressureSignalType = SignalType::NotFitted;
    MockVariables::BearingOilPressureInput = JetSensorInput::NotFitted;

    SetNodeRecordParameters();
}

void SetAlternativeParameters1()
{
    // Just an alternative set of parameters not covered by the above configurations

    MockVariables::HydraulicOilTemperatureHighLimit = Convert::IntegerTo<TemperatureBipolarShortish>( 90 );
    MockVariables::HydraulicOilPressureHighLimit = Convert::IntegerTo<PressureShort>( 9000 );
    MockVariables::HydraulicOilPressureLowLimit = Convert::IntegerTo<PressureShort>( 1000 );
    MockVariables::BearingOilTemperatureHighLimit = Convert::IntegerTo<TemperatureBipolarShortish>( 90 );

    // NotFitted
    MockVariables::HydraulicOilTemperatureSignalType = SignalType::NotFitted;
    MockVariables::HydraulicOilTemperatureInput = JetSensorInput::NotFitted;

    // Not Fitted
    MockVariables::HydraulicOilPressureSignalType = SignalType::NotFitted;
    MockVariables::HydraulicOilPressureInput = JetSensorInput::NotFitted;
    MockVariables::HydraulicOilPressureSensorFSD = 100.0f;

    // Honeywell Opto on JHPU_LVL
    MockVariables::HydraulicOilLevelSignalType = SignalType::TTLSwitchNormallyLow;
    MockVariables::HydraulicOilLevelInput = JetSensorInput::JHPU_LVL;

    // Not Fitted
    MockVariables::BearingOilLevelSignalType = SignalType::NotFitted;
    MockVariables::BearingOilLevelInput = JetSensorInput::NotFitted;

    // Not Fitted
    MockVariables::BearingOilPressureSignalType = SignalType::NotFitted;
    MockVariables::BearingOilPressureInput = JetSensorInput::NotFitted;

    // PT100 on JHPU_TEMP
    MockVariables::BearingOilTemperatureSignalType = SignalType::Voltage;
    MockVariables::BearingOilTemperatureInput = JetSensorInput::JHPU_TEMP;
    MockVariables::BearingOilTemperatureOffset = Convert::FloatTo<TemperatureBipolar>( -297.27f );
    MockVariables::BearingOilTemperatureGain = Convert::FloatTo<GainSuperHighLong>( 648.73f );
    MockVariables::BearingOilTemperatureSensorMaximum = Convert::IntegerTo<TemperatureBipolarShortish>( 150 );
    MockVariables::BearingOilTemperatureSensorMinimum = Convert::IntegerTo<TemperatureBipolarShortish>( -20 );

    SetNodeRecordParameters();
}

void SetAlternativeParameters2()
{
    // Just an alternative set of parameters not covered by the above configurations

    MockVariables::HydraulicOilTemperatureHighLimit = Convert::IntegerTo<TemperatureBipolarShortish>( 90 );
    MockVariables::HydraulicOilPressureHighLimit = Convert::IntegerTo<PressureShort>( 9000 );
    MockVariables::HydraulicOilPressureLowLimit = Convert::IntegerTo<PressureShort>( 1000 );
    MockVariables::BearingOilTemperatureHighLimit = Convert::IntegerTo<TemperatureBipolarShortish>( 90 );

    // PT100 on FLEX_RES ( resistance )
    MockVariables::HydraulicOilTemperatureSignalType = SignalType::ResistanceVeryLow;
    MockVariables::HydraulicOilTemperatureInput = JetSensorInput::FLEX_RES;
    MockVariables::HydraulicOilTemperatureOffset = Convert::FloatTo<TemperatureBipolar>( -259.74f );
    MockVariables::HydraulicOilTemperatureGain = Convert::FloatTo<GainSuperHighLong>( 2.597f );
    // For the PT100, ANY ADC reading could be a valid value!!
    MockVariables::HydraulicOilTemperatureSensorMaximum = TemperatureBipolarShortish::NotFitted;
    MockVariables::HydraulicOilTemperatureSensorMinimum = TemperatureBipolarShortish::NotFitted;

    // Not Fitted
    MockVariables::HydraulicOilPressureSignalType = SignalType::NotFitted;
    MockVariables::HydraulicOilPressureInput = JetSensorInput::NotFitted;
    MockVariables::HydraulicOilPressureSensorFSD = 100.0f;

    // Honeywell Opto on JHPU_LVL
    MockVariables::HydraulicOilLevelSignalType = SignalType::TTLSwitchNormallyLow;
    MockVariables::HydraulicOilLevelInput = JetSensorInput::JHPU_LVL;

    // Not Fitted
    MockVariables::BearingOilLevelSignalType = SignalType::NotFitted;
    MockVariables::BearingOilLevelInput = JetSensorInput::NotFitted;

    // Bearing Pressure: Suco NO Switch on BRNG_LVL
    MockVariables::BearingOilPressureSignalType = SignalType::SwitchNormallyClosed;
    MockVariables::BearingOilPressureInput = JetSensorInput::BRNG_LVL;

    // Not Fitted
    MockVariables::BearingOilTemperatureSignalType = SignalType::NotFitted;
    MockVariables::BearingOilTemperatureInput = JetSensorInput::NotFitted;

    SetNodeRecordParameters();
}

void SetOilTempLM60Voltage( float temperature, bool unplugged = false )
{
    float voltage;
    if ( unplugged )
    {
        voltage = 0.023f;
    }
    else
    {
        // Voltage ranges from "117022C0 Power Domain Isolation"
        voltage = 1.01f + ( 2.86f - 1.01f ) * temperature / 125.0f;
    }
    MockVariables::ADCFieldJHPU_TEMP = (int32_t)( voltage / 3.3 * ADCDriver::BaseFSD );
}

void SetOilTempPT100Voltage( float temperature, bool unplugged = false )
{
    float voltage;
    if ( unplugged )
    {
        voltage = 3.3f;
    }
    else
    {
        // Voltage ranges from "117022C0 Power Domain Isolation"
        voltage = 1.09f + ( 1.53f - 1.09f ) * temperature / 120.0f;
    }
    MockVariables::ADCFieldJHPU_TEMP = (int32_t)( voltage / 3.3 * ADCDriver::BaseFSD );
}

void SetOilTempPT100Resistance( float temperature, bool unplugged = false )
{
    float voltage;
    if ( unplugged )
    {
        voltage = 3.3f;
    }
    else
    {
        // Voltage ranges from "117022C0 Power Domain Isolation"
        voltage = 0.615f + ( 3.11f - 0.615f ) * temperature / 100.0f;
    }
    MockVariables::ADCFieldFLEX_RES = Min( (int32_t)( voltage / 3.3 * ADCDriver::BaseFSD ), (int32_t)ADCDriver::BaseFSD );
}

/// Pressure in kPa
///
void SetHydraulicOilPressure( float pressure, bool unplugged = false )
{
    float voltage;
    if ( unplugged )
    {
        voltage = 0.011f;
    }
    else
    {
        // Voltage ranges from "117022C0 Power Domain Isolation", taking into account the resistor divider
        float pressureBar = pressure / 100;
        voltage = 0.47f + ( 2.36f - 0.47f ) * pressureBar / MockVariables::HydraulicOilPressureSensorFSD;
    }
    MockVariables::ADCFieldFLEX_4TO20MA = (int32_t)( voltage / 3.3 * ADCDriver::BaseFSD );
}

// state indicates whether the level/pressure is OK (not faulty)
void SetJHPULvl( Discrete state )
{
    float voltage = 0;
    switch ( state )
    {
    case Discrete::On:
        voltage = 1.7f;
        break;
    case Discrete::Off:
        voltage = 3.3f;
        break;
    case Discrete::Error:
    case Discrete::NotFitted:
    default:
        voltage = 2.25f;
        break;
    }
    MockVariables::ADCFieldJHPU_LVL = (int32_t)( voltage / 3.3 * ADCDriver::BaseFSD );
}

// state indicates whether the level/pressure is OK (not faulty)
void SetJHPULvlSwitchNC( Discrete state )
{
    float voltage = 0;
    switch ( state )
    {
    case Discrete::On:
        voltage = 3.3f;
        break;
    case Discrete::Off:
    case Discrete::Error:
    case Discrete::NotFitted:
    default:
        voltage = 2.25f;
        break;
    }
    MockVariables::ADCFieldJHPU_LVL = (int32_t)( voltage / 3.3 * ADCDriver::BaseFSD );
}

// state indicates whether the level/pressure is OK (not faulty)
void SetBrngLvl( Discrete state )
{
    float voltage = 0;
    switch ( state )
    {
    case Discrete::On:
        voltage = 1.7f;
        break;
    case Discrete::Off:
        voltage = 3.3f;
        break;
    case Discrete::Error:
    case Discrete::NotFitted:
    default:
        voltage = 2.25f;
        break;
    }
    MockVariables::ADCFieldBRNG_LVL = (int32_t)( voltage / 3.3 * ADCDriver::BaseFSD );
}

// state indicates whether the level/pressure is OK (not faulty)
void SetBrngLvlSwitchNC( Discrete state )
{
    float voltage = 0;
    switch ( state )
    {
    case Discrete::On:
        voltage = 3.3f;
        break;
    case Discrete::Off:
    case Discrete::Error:
    case Discrete::NotFitted:
    default:
        voltage = 2.25f;
        break;
    }
    MockVariables::ADCFieldBRNG_LVL = (int32_t)( voltage / 3.3 * ADCDriver::BaseFSD );
}

// state indicates whether the level/pressure is OK (not faulty)
void SetJHPUTempDiscreteNO( Discrete state )
{
    // Normally Open Switch on JHPU_TEMP
    float voltage = 0;
    switch ( state )
    {
    case Discrete::Off:
        voltage = 3.3f;
        break;
    case Discrete::On:
    case Discrete::Error:
    case Discrete::NotFitted:
        voltage = 0.024f;
        break;
    }
    MockVariables::ADCFieldJHPU_TEMP = (int32_t)( voltage / 3.3 * ADCDriver::BaseFSD );
}

// state indicates whether the level/pressure is OK (not faulty)
void SetJHPUTempDiscreteNC( Discrete state )
{
    float voltage = 0;
    switch ( state )
    {
    case Discrete::On:
        voltage = 3.3f;
        break;
    case Discrete::Error:
    case Discrete::NotFitted:
    case Discrete::Off:
        voltage = 0.024f;
        break;
    }
    MockVariables::ADCFieldJHPU_TEMP = (int32_t)( voltage / 3.3 * ADCDriver::BaseFSD );
}

void TickTock( float seconds )
{
    uint32_t tickCount = (uint32_t)( seconds * 1000.0 / JetOilMonitor::TickPeriod );
    for ( uint32_t i = 0; i < tickCount; i++ )
    {
        JetOilMonitor::Tick();
    }
}

// Mock the Parameters for this test
SignalType JetControlParameters::HydraulicOilTemperatureSignalType() { return MockVariables::HydraulicOilTemperatureSignalType; };
JetSensorInput JetControlParameters::HydraulicOilTemperatureInput() { return MockVariables::HydraulicOilTemperatureInput; };
TemperatureBipolar JetControlParameters::HydraulicOilTemperatureOffset() { return MockVariables::HydraulicOilTemperatureOffset; };
GainSuperHighLong JetControlParameters::HydraulicOilTemperatureGain() { return MockVariables::HydraulicOilTemperatureGain; };
TemperatureBipolarShortish JetControlParameters::HydraulicOilTemperatureSensorMaximum()
{
    return MockVariables::HydraulicOilTemperatureSensorMaximum;
};
TemperatureBipolarShortish JetControlParameters::HydraulicOilTemperatureSensorMinimum()
{
    return MockVariables::HydraulicOilTemperatureSensorMinimum;
};
TemperatureBipolarShortish JetControlParameters::HydraulicOilTemperatureHighLimit() { return MockVariables::HydraulicOilTemperatureHighLimit; };

SignalType JetControlParameters::HydraulicOilPressureSignalType() { return MockVariables::HydraulicOilPressureSignalType; };
JetSensorInput JetControlParameters::HydraulicOilPressureInput() { return MockVariables::HydraulicOilPressureInput; };
PressureBipolar JetControlParameters::HydraulicOilPressureOffset() { return MockVariables::HydraulicOilPressureOffset; };
GainSuperHighLong JetControlParameters::HydraulicOilPressureGain() { return MockVariables::HydraulicOilPressureGain; };
PressureShort JetControlParameters::HydraulicOilPressureSensorMaximum() { return MockVariables::HydraulicOilPressureSensorMaximum; };
PressureShort JetControlParameters::HydraulicOilPressureSensorMinimum() { return MockVariables::HydraulicOilPressureSensorMinimum; };
PressureShort JetControlParameters::HydraulicOilPressureHighLimit() { return MockVariables::HydraulicOilPressureHighLimit; };
PressureShort JetControlParameters::HydraulicOilPressureLowLimit() { return MockVariables::HydraulicOilPressureLowLimit; };

SignalType JetControlParameters::HydraulicOilLevelSignalType() { return MockVariables::HydraulicOilLevelSignalType; };
JetSensorInput JetControlParameters::HydraulicOilLevelInput() { return MockVariables::HydraulicOilLevelInput; };

SignalType JetControlParameters::BearingOilTemperatureSignalType() { return MockVariables::BearingOilTemperatureSignalType; };
JetSensorInput JetControlParameters::BearingOilTemperatureInput() { return MockVariables::BearingOilTemperatureInput; };
TemperatureBipolar JetControlParameters::BearingOilTemperatureOffset() { return MockVariables::BearingOilTemperatureOffset; };
GainSuperHighLong JetControlParameters::BearingOilTemperatureGain() { return MockVariables::BearingOilTemperatureGain; };
TemperatureBipolarShortish JetControlParameters::BearingOilTemperatureSensorMaximum() { return MockVariables::BearingOilTemperatureSensorMaximum; };
TemperatureBipolarShortish JetControlParameters::BearingOilTemperatureSensorMinimum() { return MockVariables::BearingOilTemperatureSensorMinimum; };
TemperatureBipolarShortish JetControlParameters::BearingOilTemperatureHighLimit() { return MockVariables::BearingOilTemperatureHighLimit; }

SignalType JetControlParameters::BearingOilPressureSignalType() { return MockVariables::BearingOilPressureSignalType; };
JetSensorInput JetControlParameters::BearingOilPressureInput() { return MockVariables::BearingOilPressureInput; };

SignalType JetControlParameters::BearingOilLevelSignalType() { return MockVariables::BearingOilLevelSignalType; };
JetSensorInput JetControlParameters::BearingOilLevelInput() { return MockVariables::BearingOilLevelInput; };


// Mock HAL::ReadADC
bool HAL::ReadADC( HWMap::ADCChannel channel, int32_t& reading )
{
    bool readOK = false;
    switch ( channel )
    {
    case HWMap::ADCChannel::ADCJHPU_LVL:
        reading = MockVariables::ADCFieldJHPU_LVL;
        readOK = true;
        break;
    case HWMap::ADCChannel::ADCJHPU_TEMP:
        reading = MockVariables::ADCFieldJHPU_TEMP;
        readOK = true;
        break;
    case HWMap::ADCChannel::ADCBRNG_LVL:
        reading = MockVariables::ADCFieldBRNG_LVL;
        readOK = true;
        break;
    case HWMap::ADCChannel::ADCFLEX_4TO20MA:
        reading = MockVariables::ADCFieldFLEX_4TO20MA;
        readOK = true;
        break;
    case HWMap::ADCChannel::ADCFLEX_RES:
        reading = MockVariables::ADCFieldFLEX_RES;
        readOK = true;
        break;
    default:
        break;
    }
    return readOK;
}

// Mock RateLimitedSender
RateLimitedSender::RateLimitedSender( bool unused /*=false*/ ) :
    _defaultIsSuperSlow( false )
{ }

bool RateLimitedSender::Send( HamJet::Protocols::BaseProtocol::IParameterGroup* pparameterGroup, bool,
    HamJet::Comms::Network::NetworkPortReference /* = HamJet::Comms::Network::NetworkService::AllNetworks */,
    HamJet::Protocols::ISO11783Protocol::Address /* = HamJet::Protocols::ISO11783Protocol::AddressGlobal */,
    uint32_t additionalGrace /* = 0 */ )
{
    MockVariables::pLastSentMessage = pparameterGroup;

    return true;
}

void TestJetOilMonitor::TestHydraulicOilTemperature( void ( *ptempSetFunction )( float, bool ) )
{
    ASSERT_NE( nullptr, ptempSetFunction );

    float okTemperature = 50.0f;
    // Set to an in-range temperature
    ( *ptempSetFunction )( okTemperature, false );

    // Wait for 60 s to allow the filtering to catch up
    TickTock( 60 );

    // Should still all be ok!
    EXPECT_TRUE( JetOilMonitor::HydraulicOilTemperatureIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilTemperatureSensorIsOK() );
    auto pjetStatus = dynamic_cast<AVX3Protocol::JetOilStatus*>( MockVariables::pLastSentMessage );
    ASSERT_NE( nullptr, pjetStatus );
    EXPECT_NEAR( Convert::FloatTo<TemperatureBipolarShortish>( okTemperature ), pjetStatus->HydraulicOilTemperature, 1 );
    EXPECT_TRUE( pjetStatus->HydraulicOilTemperatureOK );


    // Set to a too high temperature
    const float tooHighTemp = Convert::ToFloat( MockVariables::HydraulicOilTemperatureHighLimit ) + 2.0f;
    ( *ptempSetFunction )( tooHighTemp, false );

    // Wait for 60 s to allow the filtering to catch up
    TickTock( 60 );

    // Now the temperature should be too high but the sensor OK
    EXPECT_FALSE( JetOilMonitor::HydraulicOilTemperatureIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilTemperatureSensorIsOK() );
    pjetStatus = dynamic_cast<AVX3Protocol::JetOilStatus*>( MockVariables::pLastSentMessage );
    ASSERT_NE( nullptr, pjetStatus );
    EXPECT_NEAR( Convert::FloatTo<TemperatureBipolarShortish>( tooHighTemp ), pjetStatus->HydraulicOilTemperature, 1 );
    EXPECT_FALSE( pjetStatus->HydraulicOilTemperatureOK );


    if ( IsInRange( MockVariables::HydraulicOilTemperatureSensorMaximum ) )
    {
        // Set to a temperature that is too high for the sensor to cope with
        const float sensorTooHighTemp = Convert::ToFloat( MockVariables::HydraulicOilTemperatureSensorMaximum ) + 2.0f;
        ( *ptempSetFunction )( sensorTooHighTemp, false );

        // Wait for 60 s to allow the filtering to catch up
        TickTock( 60 );

        // Now the temperature and temperature sensor should be not OK,
        EXPECT_FALSE( JetOilMonitor::HydraulicOilTemperatureIsOK() );
        EXPECT_FALSE( JetOilMonitor::HydraulicOilTemperatureSensorIsOK() );
        pjetStatus = dynamic_cast<AVX3Protocol::JetOilStatus*>( MockVariables::pLastSentMessage );
        ASSERT_NE( nullptr, pjetStatus );
        EXPECT_EQ( TemperatureBipolarShortish::Error, pjetStatus->HydraulicOilTemperature );
        EXPECT_FALSE( pjetStatus->HydraulicOilTemperatureOK );
    }


    // Set to an in-range temperature again
    ( *ptempSetFunction )( okTemperature, false );

    // Wait for 60 s to allow the filtering to catch up
    TickTock( 60 );

    // Should all be ok now
    EXPECT_TRUE( JetOilMonitor::HydraulicOilTemperatureIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilTemperatureSensorIsOK() );
    pjetStatus = dynamic_cast<AVX3Protocol::JetOilStatus*>( MockVariables::pLastSentMessage );
    ASSERT_NE( nullptr, pjetStatus );
    EXPECT_NEAR( Convert::FloatTo<TemperatureBipolarShortish>( okTemperature ), pjetStatus->HydraulicOilTemperature, 1 );
    EXPECT_TRUE( pjetStatus->HydraulicOilTemperatureOK );


    if ( IsInRange( MockVariables::HydraulicOilTemperatureSensorMaximum ) )
    {
        // Set to a temperature that is too low for the sensor to cope with
        const float sensorTooLowTemp = Convert::ToFloat( MockVariables::HydraulicOilTemperatureSensorMinimum ) - 2.0f;
        ( *ptempSetFunction )( sensorTooLowTemp, false );

        // Wait for 60 s to allow the filtering to catch up
        TickTock( 60 );

        // Now the temperature and temperature sensor should be not OK,
        EXPECT_FALSE( JetOilMonitor::HydraulicOilTemperatureIsOK() );
        EXPECT_FALSE( JetOilMonitor::HydraulicOilTemperatureSensorIsOK() );
        pjetStatus = dynamic_cast<AVX3Protocol::JetOilStatus*>( MockVariables::pLastSentMessage );
        ASSERT_NE( nullptr, pjetStatus );
        EXPECT_EQ( TemperatureBipolarShortish::Error, pjetStatus->HydraulicOilTemperature );
        EXPECT_FALSE( pjetStatus->HydraulicOilTemperatureOK );
    }


    // Set to an in-range temperature again
    ( *ptempSetFunction )( okTemperature, false );

    // Wait for 60 s to allow the filtering to catch up
    TickTock( 60 );

    // Should all be ok now
    EXPECT_TRUE( JetOilMonitor::HydraulicOilTemperatureIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilTemperatureSensorIsOK() );
    pjetStatus = dynamic_cast<AVX3Protocol::JetOilStatus*>( MockVariables::pLastSentMessage );
    ASSERT_NE( nullptr, pjetStatus );
    EXPECT_NEAR( Convert::FloatTo<TemperatureBipolarShortish>( okTemperature ), pjetStatus->HydraulicOilTemperature, 1 );
    EXPECT_TRUE( pjetStatus->HydraulicOilTemperatureOK );

    // Set the ADC to invalid
    ( *ptempSetFunction )( 0, true );
    // Wait for 60 s to allow the filtering to catch up
    TickTock( 60 );
    EXPECT_FALSE( JetOilMonitor::HydraulicOilTemperatureIsOK() );
    EXPECT_FALSE( JetOilMonitor::HydraulicOilTemperatureSensorIsOK() );
    pjetStatus = dynamic_cast<AVX3Protocol::JetOilStatus*>( MockVariables::pLastSentMessage );
    ASSERT_NE( nullptr, pjetStatus );
    EXPECT_EQ( TemperatureBipolarShortish::Error, pjetStatus->HydraulicOilTemperature );
    EXPECT_FALSE( pjetStatus->HydraulicOilTemperatureOK );

    // Set to an in-range temperature again
    ( *ptempSetFunction )( okTemperature, false );

    // Wait for 60 s to allow the filtering to catch up
    TickTock( 60 );

    // Should all be ok now
    EXPECT_TRUE( JetOilMonitor::HydraulicOilTemperatureIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilTemperatureSensorIsOK() );
    pjetStatus = dynamic_cast<AVX3Protocol::JetOilStatus*>( MockVariables::pLastSentMessage );
    ASSERT_NE( nullptr, pjetStatus );
    EXPECT_NEAR( Convert::FloatTo<TemperatureBipolarShortish>( okTemperature ), pjetStatus->HydraulicOilTemperature, 1 );
    EXPECT_TRUE( pjetStatus->HydraulicOilTemperatureOK );

}

void TestJetOilMonitor::TestBearingOilTemperature( void ( *ptempSetFunction )( float, bool ) )
{
    ASSERT_NE( nullptr, ptempSetFunction );

    float okTemperature = 50.0f;
    // Set to an in-range temperature
    ( *ptempSetFunction )( okTemperature, false );

    // Wait for 60 s to allow the filtering to catch up
    TickTock( 60 );

    // Should still all be ok!
    EXPECT_TRUE( JetOilMonitor::BearingOilTemperatureIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilTemperatureSensorIsOK() );
    auto pjetStatus = dynamic_cast<AVX3Protocol::JetOilStatus*>( MockVariables::pLastSentMessage );
    ASSERT_NE( nullptr, pjetStatus );
    EXPECT_NEAR( Convert::FloatTo<TemperatureBipolarShortish>( okTemperature ), pjetStatus->BearingOilTemperature, 1 );
    EXPECT_TRUE( pjetStatus->BearingOilTemperatureOK );


    // Set to a too high temperature
    const float tooHighTemp = Convert::ToFloat( MockVariables::BearingOilTemperatureHighLimit ) + 2.0f;
    ( *ptempSetFunction )( tooHighTemp, false );

    // Wait for 60 s to allow the filtering to catch up
    TickTock( 60 );

    // Now the temperature should be too high but the sensor OK
    EXPECT_FALSE( JetOilMonitor::BearingOilTemperatureIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilTemperatureSensorIsOK() );
    pjetStatus = dynamic_cast<AVX3Protocol::JetOilStatus*>( MockVariables::pLastSentMessage );
    ASSERT_NE( nullptr, pjetStatus );
    EXPECT_NEAR( Convert::FloatTo<TemperatureBipolarShortish>( tooHighTemp ), pjetStatus->BearingOilTemperature, 1 );
    EXPECT_FALSE( pjetStatus->BearingOilTemperatureOK );


    if ( IsInRange( MockVariables::BearingOilTemperatureSensorMaximum ) )
    {
        // Set to a temperature that is too high for the sensor to cope with
        const float sensorTooHighTemp = Convert::ToFloat( MockVariables::BearingOilTemperatureSensorMaximum ) + 2.0f;
        ( *ptempSetFunction )( sensorTooHighTemp, false );

        // Wait for 60 s to allow the filtering to catch up
        TickTock( 60 );

        // Now the temperature and temperature sensor should be not OK,
        EXPECT_FALSE( JetOilMonitor::BearingOilTemperatureIsOK() );
        EXPECT_FALSE( JetOilMonitor::BearingOilTemperatureSensorIsOK() );
        pjetStatus = dynamic_cast<AVX3Protocol::JetOilStatus*>( MockVariables::pLastSentMessage );
        ASSERT_NE( nullptr, pjetStatus );
        EXPECT_EQ( TemperatureBipolarShortish::Error, pjetStatus->BearingOilTemperature );
        EXPECT_FALSE( pjetStatus->BearingOilTemperatureOK );
    }


    // Set to an in-range temperature again
    ( *ptempSetFunction )( okTemperature, false );

    // Wait for 60 s to allow the filtering to catch up
    TickTock( 60 );

    // Should all be ok now
    EXPECT_TRUE( JetOilMonitor::BearingOilTemperatureIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilTemperatureSensorIsOK() );
    pjetStatus = dynamic_cast<AVX3Protocol::JetOilStatus*>( MockVariables::pLastSentMessage );
    ASSERT_NE( nullptr, pjetStatus );
    EXPECT_NEAR( Convert::FloatTo<TemperatureBipolarShortish>( okTemperature ), pjetStatus->BearingOilTemperature, 1 );
    EXPECT_TRUE( pjetStatus->BearingOilTemperatureOK );


    if ( IsInRange( MockVariables::BearingOilTemperatureSensorMaximum ) )
    {
        // Set to a temperature that is too low for the sensor to cope with
        const float sensorTooLowTemp = Convert::ToFloat( MockVariables::BearingOilTemperatureSensorMinimum ) - 2.0f;
        ( *ptempSetFunction )( sensorTooLowTemp, false );

        // Wait for 60 s to allow the filtering to catch up
        TickTock( 60 );

        // Now the temperature and temperature sensor should be not OK,
        EXPECT_FALSE( JetOilMonitor::BearingOilTemperatureIsOK() );
        EXPECT_FALSE( JetOilMonitor::BearingOilTemperatureSensorIsOK() );
        pjetStatus = dynamic_cast<AVX3Protocol::JetOilStatus*>( MockVariables::pLastSentMessage );
        ASSERT_NE( nullptr, pjetStatus );
        EXPECT_EQ( TemperatureBipolarShortish::Error, pjetStatus->BearingOilTemperature );
        EXPECT_FALSE( pjetStatus->BearingOilTemperatureOK );
    }

    // Set to an in-range temperature again
    ( *ptempSetFunction )( okTemperature, false );

    // Wait for 60 s to allow the filtering to catch up
    TickTock( 60 );

    // Should all be ok now
    EXPECT_TRUE( JetOilMonitor::BearingOilTemperatureIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilTemperatureSensorIsOK() );
    pjetStatus = dynamic_cast<AVX3Protocol::JetOilStatus*>( MockVariables::pLastSentMessage );
    ASSERT_NE( nullptr, pjetStatus );
    EXPECT_NEAR( Convert::FloatTo<TemperatureBipolarShortish>( okTemperature ), pjetStatus->BearingOilTemperature, 1 );
    EXPECT_TRUE( pjetStatus->BearingOilTemperatureOK );

    // Set the ADC to invalid
    ( *ptempSetFunction )( 0, true );
    // Wait for 60 s to allow the filtering to catch up
    TickTock( 60 );
    EXPECT_FALSE( JetOilMonitor::BearingOilTemperatureIsOK() );
    EXPECT_FALSE( JetOilMonitor::BearingOilTemperatureSensorIsOK() );
    pjetStatus = dynamic_cast<AVX3Protocol::JetOilStatus*>( MockVariables::pLastSentMessage );
    ASSERT_NE( nullptr, pjetStatus );
    EXPECT_EQ( TemperatureBipolarShortish::Error, pjetStatus->BearingOilTemperature );
    EXPECT_FALSE( pjetStatus->BearingOilTemperatureOK );


    // Set to an in-range temperature again
    ( *ptempSetFunction )( okTemperature, false );

    // Wait for 60 s to allow the filtering to catch up
    TickTock( 60 );

    // Should all be ok now
    EXPECT_TRUE( JetOilMonitor::BearingOilTemperatureIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilTemperatureSensorIsOK() );
    pjetStatus = dynamic_cast<AVX3Protocol::JetOilStatus*>( MockVariables::pLastSentMessage );
    ASSERT_NE( nullptr, pjetStatus );
    EXPECT_NEAR( Convert::FloatTo<TemperatureBipolarShortish>( okTemperature ), pjetStatus->BearingOilTemperature, 1 );
    EXPECT_TRUE( pjetStatus->BearingOilTemperatureOK );

}

void TestJetOilMonitor::TestHydraulicOilPressure()
{
    float okPressure = 5000.0f;
    // Set to an in-range pressure
    SetHydraulicOilPressure( okPressure );

    JetOilMonitor::Tick();

    // Should still all be ok!
    EXPECT_TRUE( JetOilMonitor::HydraulicOilPressureIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilPressureSensorIsOK() );
    EXPECT_FALSE( JetOilMonitor::HydraulicOilPressureIsTooLow() );
    EXPECT_FALSE( JetOilMonitor::HydraulicOilPressureIsTooHigh() );
    auto pjetStatus = dynamic_cast<AVX3Protocol::JetOilStatus*>( MockVariables::pLastSentMessage );
    ASSERT_NE( nullptr, pjetStatus );
    EXPECT_NEAR( Convert::FloatTo<PressureShort>( okPressure ), pjetStatus->HydraulicOilPressure, 1 );
    EXPECT_TRUE( pjetStatus->HydraulicOilPressureOK );


    // Set to a too high pressure
    const float tooHighPressure = Convert::ToFloat( MockVariables::HydraulicOilPressureHighLimit ) + 150.0f;
    SetHydraulicOilPressure( tooHighPressure );

    // Wait for 10 s to allow any debouncing to happen
    TickTock( 10 );

    // Now the pressure should be too high but the sensor OK
    EXPECT_FALSE( JetOilMonitor::HydraulicOilPressureIsOK() );
    EXPECT_FALSE( JetOilMonitor::HydraulicOilPressureIsTooLow() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilPressureIsTooHigh() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilPressureSensorIsOK() );
    pjetStatus = dynamic_cast<AVX3Protocol::JetOilStatus*>( MockVariables::pLastSentMessage );
    ASSERT_NE( nullptr, pjetStatus );
    EXPECT_NEAR( Convert::FloatTo<PressureShort>( tooHighPressure ), pjetStatus->HydraulicOilPressure, 1 );
    EXPECT_FALSE( pjetStatus->HydraulicOilPressureOK );

    // Set to an in-range pressure again
    SetHydraulicOilPressure( okPressure );

    // Wait for 10 s to allow any debouncing to happen
    TickTock( 10 );

    // Should all be ok now
    EXPECT_TRUE( JetOilMonitor::HydraulicOilPressureIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilPressureSensorIsOK() );
    EXPECT_FALSE( JetOilMonitor::HydraulicOilPressureIsTooLow() );
    EXPECT_FALSE( JetOilMonitor::HydraulicOilPressureIsTooHigh() );
    pjetStatus = dynamic_cast<AVX3Protocol::JetOilStatus*>( MockVariables::pLastSentMessage );
    ASSERT_NE( nullptr, pjetStatus );
    EXPECT_NEAR( Convert::FloatTo<PressureShort>( okPressure ), pjetStatus->HydraulicOilPressure, 1 );
    EXPECT_TRUE( pjetStatus->HydraulicOilPressureOK );


    // Set to a too low pressure
    const float tooLowPressure = Convert::ToFloat( MockVariables::HydraulicOilPressureLowLimit ) - 100.0f;
    SetHydraulicOilPressure( tooLowPressure );

    // Wait for 10 s to allow any debouncing to happen
    TickTock( 60 );
    JetOilMonitor::Tick();

    // Now the pressure should be too low but the sensor OK
    EXPECT_FALSE( JetOilMonitor::HydraulicOilPressureIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilPressureIsTooLow() );
    EXPECT_FALSE( JetOilMonitor::HydraulicOilPressureIsTooHigh() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilPressureSensorIsOK() );
    pjetStatus = dynamic_cast<AVX3Protocol::JetOilStatus*>( MockVariables::pLastSentMessage );
    ASSERT_NE( nullptr, pjetStatus );
    EXPECT_NEAR( Convert::FloatTo<PressureShort>( tooLowPressure ), pjetStatus->HydraulicOilPressure, 1 );
    EXPECT_FALSE( pjetStatus->HydraulicOilPressureOK );


    // Set to a pressure that is slightly too high for the sensor so that it caps the value
    const float sensorSlightlyTooHighPressure = Convert::ToFloat( MockVariables::HydraulicOilPressureSensorCapMaximum ) + 100.0f;
    SetHydraulicOilPressure( sensorSlightlyTooHighPressure );

    // Wait for 10 s to allow any debouncing to happen
    TickTock( 10 );

    // Now the pressure should be not OK and pressure sensor be OK,
    // The TooLow function should return false and TooHigh should return True
    EXPECT_FALSE( JetOilMonitor::HydraulicOilPressureIsOK() );
    EXPECT_FALSE( JetOilMonitor::HydraulicOilPressureIsTooLow() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilPressureIsTooHigh() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilPressureSensorIsOK() );
    pjetStatus = dynamic_cast<AVX3Protocol::JetOilStatus*>( MockVariables::pLastSentMessage );
    ASSERT_NE( nullptr, pjetStatus );
    EXPECT_EQ( MockVariables::HydraulicOilPressureSensorCapMaximum, pjetStatus->HydraulicOilPressure );
    EXPECT_FALSE( pjetStatus->HydraulicOilPressureOK );


    // Set to an in-range pressure again
    SetHydraulicOilPressure( okPressure );

    // Wait for 10 s to allow any debouncing to happen
    TickTock( 10 );

    // Should all be ok now
    EXPECT_TRUE( JetOilMonitor::HydraulicOilPressureIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilPressureSensorIsOK() );
    pjetStatus = dynamic_cast<AVX3Protocol::JetOilStatus*>( MockVariables::pLastSentMessage );
    ASSERT_NE( nullptr, pjetStatus );
    EXPECT_NEAR( Convert::FloatTo<PressureShort>( okPressure ), pjetStatus->HydraulicOilPressure, 1 );
    EXPECT_TRUE( pjetStatus->HydraulicOilPressureOK );


    // Set to a pressure that is slightly too low for the sensor so that it caps the value
    const float sensorSlightlyTooLowPressure = Convert::ToFloat( MockVariables::HydraulicOilPressureSensorMinimum ) - 100.0f;
    SetHydraulicOilPressure( sensorSlightlyTooLowPressure );

    // Wait for 10 s to allow any debouncing to happen
    TickTock( 10 );

    // Now the pressure should be not OK and pressure sensor be OK,
    EXPECT_FALSE( JetOilMonitor::HydraulicOilPressureIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilPressureSensorIsOK() );
    pjetStatus = dynamic_cast<AVX3Protocol::JetOilStatus*>( MockVariables::pLastSentMessage );
    ASSERT_NE( nullptr, pjetStatus );
    EXPECT_EQ( MockVariables::HydraulicOilPressureSensorMinimum, pjetStatus->HydraulicOilPressure );
    EXPECT_FALSE( pjetStatus->HydraulicOilPressureOK );

    // Set to an in-range pressure again
    SetHydraulicOilPressure( okPressure );

    // Wait for 10 s to allow any debouncing to happen
    TickTock( 10 );

    // Should all be ok now
    EXPECT_TRUE( JetOilMonitor::HydraulicOilPressureIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilPressureSensorIsOK() );
    pjetStatus = dynamic_cast<AVX3Protocol::JetOilStatus*>( MockVariables::pLastSentMessage );
    ASSERT_NE( nullptr, pjetStatus );
    EXPECT_NEAR( Convert::FloatTo<PressureShort>( okPressure ), pjetStatus->HydraulicOilPressure, 1 );
    EXPECT_TRUE( pjetStatus->HydraulicOilPressureOK );


    // Set to a pressure that is too high for the sensor to cope with
    const float sensorTooHighPressure = Convert::ToFloat( MockVariables::HydraulicOilPressureSensorMaximum ) +
        Convert::ToFloat( MockVariables::HydraulicOilPressureSensorMaximum ) * 0.1f;
    SetHydraulicOilPressure( sensorTooHighPressure );

    // Wait for 10 s to allow any debouncing to happen
    TickTock( 10 );

    // Now the pressure and pressure sensor should be not OK,
    // The TooLow / TooHigh functions should return false
    // as with a sensor fault we don't know if the pressure is too high or too low
    EXPECT_FALSE( JetOilMonitor::HydraulicOilPressureIsOK() );
    EXPECT_FALSE( JetOilMonitor::HydraulicOilPressureIsTooLow() );
    EXPECT_FALSE( JetOilMonitor::HydraulicOilPressureIsTooHigh() );
    EXPECT_FALSE( JetOilMonitor::HydraulicOilPressureSensorIsOK() );
    pjetStatus = dynamic_cast<AVX3Protocol::JetOilStatus*>( MockVariables::pLastSentMessage );
    ASSERT_NE( nullptr, pjetStatus );
    EXPECT_EQ( PressureShort::Error, pjetStatus->HydraulicOilPressure );
    EXPECT_FALSE( pjetStatus->HydraulicOilPressureOK );


    // Set to an in-range pressure again
    SetHydraulicOilPressure( okPressure );

    // Wait for 10 s to allow any debouncing to happen
    TickTock( 10 );

    // Should all be ok now
    EXPECT_TRUE( JetOilMonitor::HydraulicOilPressureIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilPressureSensorIsOK() );
    pjetStatus = dynamic_cast<AVX3Protocol::JetOilStatus*>( MockVariables::pLastSentMessage );
    ASSERT_NE( nullptr, pjetStatus );
    EXPECT_NEAR( Convert::FloatTo<PressureShort>( okPressure ), pjetStatus->HydraulicOilPressure, 1 );
    EXPECT_TRUE( pjetStatus->HydraulicOilPressureOK );


    // Set to a pressure that is too low for the sensor to cope with
    const float sensorTooLowPressure = MockVariables::HydraulicOilPressureSensorCapMinimum - 100.0f;
    SetHydraulicOilPressure( sensorTooLowPressure );

    // Wait for 10 s to allow any debouncing to happen
    TickTock( 10 );

    // Now the pressure and temperature sensor should be not OK,
    EXPECT_FALSE( JetOilMonitor::HydraulicOilPressureIsOK() );
    EXPECT_FALSE( JetOilMonitor::HydraulicOilPressureSensorIsOK() );
    pjetStatus = dynamic_cast<AVX3Protocol::JetOilStatus*>( MockVariables::pLastSentMessage );
    ASSERT_NE( nullptr, pjetStatus );
    EXPECT_EQ( PressureShort::Error, pjetStatus->HydraulicOilPressure );
    EXPECT_FALSE( pjetStatus->HydraulicOilPressureOK );

    // Set to an in-range pressure again
    SetHydraulicOilPressure( okPressure );

    // Wait for 10 s to allow any debouncing to happen
    TickTock( 10 );

    // Should all be ok now
    EXPECT_TRUE( JetOilMonitor::HydraulicOilPressureIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilPressureSensorIsOK() );
    pjetStatus = dynamic_cast<AVX3Protocol::JetOilStatus*>( MockVariables::pLastSentMessage );
    ASSERT_NE( nullptr, pjetStatus );
    EXPECT_NEAR( Convert::FloatTo<PressureShort>( okPressure ), pjetStatus->HydraulicOilPressure, 1 );
    EXPECT_TRUE( pjetStatus->HydraulicOilPressureOK );


    // Set the ADC to invalid
    SetHydraulicOilPressure( 0, true );
    // Wait for 60 s to allow the filtering to catch up
    TickTock( 60 );
    EXPECT_FALSE( JetOilMonitor::HydraulicOilPressureIsOK() );
    EXPECT_FALSE( JetOilMonitor::HydraulicOilPressureSensorIsOK() );
    pjetStatus = dynamic_cast<AVX3Protocol::JetOilStatus*>( MockVariables::pLastSentMessage );
    ASSERT_NE( nullptr, pjetStatus );
    EXPECT_EQ( PressureShort::Error, pjetStatus->HydraulicOilPressure );
    EXPECT_FALSE( pjetStatus->HydraulicOilPressureOK );


    // Set to an in-range pressure again
    SetHydraulicOilPressure( okPressure );

    // Wait for 10 s to allow any debouncing to happen
    TickTock( 10 );

    // Should all be ok now
    EXPECT_TRUE( JetOilMonitor::HydraulicOilPressureIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilPressureSensorIsOK() );
    pjetStatus = dynamic_cast<AVX3Protocol::JetOilStatus*>( MockVariables::pLastSentMessage );
    ASSERT_NE( nullptr, pjetStatus );
    EXPECT_NEAR( Convert::FloatTo<PressureShort>( okPressure ), pjetStatus->HydraulicOilPressure, 1 );
    EXPECT_TRUE( pjetStatus->HydraulicOilPressureOK );

}

void TestJetOilMonitor::TestHydraulicOilLevel( void ( *plevelSetFunction )( Discrete ), bool testForUnpluggedSensor )
{
    ASSERT_NE( nullptr, plevelSetFunction );
    // Set to an OK level
    ( *plevelSetFunction )( Discrete::On );

    JetOilMonitor::Tick();

    // Should still all be ok!
    EXPECT_TRUE( JetOilMonitor::HydraulicOilLevelIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilLevelSensorIsOK() );
    auto pjetStatus = dynamic_cast<AVX3Protocol::JetOilStatus*>( MockVariables::pLastSentMessage );
    ASSERT_NE( nullptr, pjetStatus );
    EXPECT_EQ( PercentageShort::OK, pjetStatus->HydraulicOilLevel );
    EXPECT_TRUE( pjetStatus->HydraulicOilLevelOK );


    // Set to not OK
    ( *plevelSetFunction )( Discrete::Off );

    // Wait for 10 s to allow any debouncing to happen
    TickTock( 10 );

    // Now the level should be too high but the sensor OK
    EXPECT_FALSE( JetOilMonitor::HydraulicOilLevelIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilLevelSensorIsOK() );
    pjetStatus = dynamic_cast<AVX3Protocol::JetOilStatus*>( MockVariables::pLastSentMessage );
    ASSERT_NE( nullptr, pjetStatus );
    EXPECT_EQ( PercentageShort::OutOfLimit, pjetStatus->HydraulicOilLevel );
    EXPECT_FALSE( pjetStatus->HydraulicOilLevelOK );


    // Set to an OK level again
    ( *plevelSetFunction )( Discrete::On );

    // Wait for 10 s to allow any debouncing to happen
    TickTock( 10 );

    // Should all be ok now
    EXPECT_TRUE( JetOilMonitor::HydraulicOilLevelIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilLevelSensorIsOK() );
    pjetStatus = dynamic_cast<AVX3Protocol::JetOilStatus*>( MockVariables::pLastSentMessage );
    ASSERT_NE( nullptr, pjetStatus );
    EXPECT_EQ( PercentageShort::OK, pjetStatus->HydraulicOilLevel );
    EXPECT_TRUE( pjetStatus->HydraulicOilLevelOK );


    if ( testForUnpluggedSensor )
    {
        // Set to unplugged voltage
        ( *plevelSetFunction )( Discrete::Error );

        // Wait for 10 s to allow any debouncing to happen
        TickTock( 10 );

        // Now the level and temperature sensor should be not OK,
        EXPECT_FALSE( JetOilMonitor::HydraulicOilLevelIsOK() );
        EXPECT_FALSE( JetOilMonitor::HydraulicOilLevelSensorIsOK() );
        pjetStatus = dynamic_cast<AVX3Protocol::JetOilStatus*>( MockVariables::pLastSentMessage );
        ASSERT_NE( nullptr, pjetStatus );
        EXPECT_EQ( PercentageShort::Error, pjetStatus->HydraulicOilLevel );
        EXPECT_FALSE( pjetStatus->HydraulicOilLevelOK );


        // Set to an in-range level again
        ( *plevelSetFunction )( Discrete::On );

        // Wait for 10 s to allow any debouncing to happen
        TickTock( 10 );

        // Should all be ok now
        EXPECT_TRUE( JetOilMonitor::HydraulicOilLevelIsOK() );
        EXPECT_TRUE( JetOilMonitor::HydraulicOilLevelSensorIsOK() );
        pjetStatus = dynamic_cast<AVX3Protocol::JetOilStatus*>( MockVariables::pLastSentMessage );
        ASSERT_NE( nullptr, pjetStatus );
        EXPECT_EQ( PercentageShort::OK, pjetStatus->HydraulicOilLevel );
        EXPECT_TRUE( pjetStatus->HydraulicOilLevelOK );
    }
}

void TestJetOilMonitor::TestBearingOilTemperatureDiscrete( void ( *ptemperatureSetFunction )( Discrete ) )
{
    ASSERT_NE( nullptr, ptemperatureSetFunction );

    // Set to an OK temperature
    ( *ptemperatureSetFunction )( Discrete::On );

    JetOilMonitor::Tick();

    // Should still all be ok!
    EXPECT_TRUE( JetOilMonitor::BearingOilTemperatureIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilTemperatureSensorIsOK() );
    auto pjetStatus = dynamic_cast<AVX3Protocol::JetOilStatus*>( MockVariables::pLastSentMessage );
    ASSERT_NE( nullptr, pjetStatus );
    EXPECT_EQ( PercentageShort::OK, pjetStatus->BearingOilTemperature );
    EXPECT_TRUE( pjetStatus->BearingOilTemperatureOK );


    // Set to not OK
    ( *ptemperatureSetFunction )( Discrete::Off );

    // Wait for 10 s to allow any debouncing to happen
    TickTock( 10 );

    // Now the temperature should be too high but the sensor OK
    EXPECT_FALSE( JetOilMonitor::BearingOilTemperatureIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilTemperatureSensorIsOK() );
    pjetStatus = dynamic_cast<AVX3Protocol::JetOilStatus*>( MockVariables::pLastSentMessage );
    ASSERT_NE( nullptr, pjetStatus );
    EXPECT_EQ( TemperatureBipolarShortish::OutOfLimit, pjetStatus->BearingOilTemperature );
    EXPECT_FALSE( pjetStatus->BearingOilTemperatureOK );


    // Set to an OK temperature again
    ( *ptemperatureSetFunction )( Discrete::On );

    // Wait for 10 s to allow any debouncing to happen
    TickTock( 10 );

    // Should all be ok now
    EXPECT_TRUE( JetOilMonitor::BearingOilTemperatureIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilTemperatureSensorIsOK() );
    pjetStatus = dynamic_cast<AVX3Protocol::JetOilStatus*>( MockVariables::pLastSentMessage );
    ASSERT_NE( nullptr, pjetStatus );
    EXPECT_EQ( TemperatureBipolarShortish::OK, pjetStatus->BearingOilTemperature );
    EXPECT_TRUE( pjetStatus->BearingOilTemperatureOK );

    // Can't tell if this sensor is unplugged!!
}


void TestJetOilMonitor::TestBearingOilLevel( void ( *plevelSetFunction )( Discrete ), bool testForUnpluggedSensor )
{
    ASSERT_NE( nullptr, plevelSetFunction );
    // Set to an OK level
    ( *plevelSetFunction )( Discrete::On );

    JetOilMonitor::Tick();

    // Should still all be ok!
    EXPECT_TRUE( JetOilMonitor::BearingOilLevelIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilLevelSensorIsOK() );
    auto pjetStatus = dynamic_cast<AVX3Protocol::JetOilStatus*>( MockVariables::pLastSentMessage );
    ASSERT_NE( nullptr, pjetStatus );
    EXPECT_EQ( PercentageShort::OK, pjetStatus->BearingOilLevel );
    EXPECT_TRUE( pjetStatus->BearingOilLevelOK );


    // Set to not OK
    ( *plevelSetFunction )( Discrete::Off );

    // Wait for 10 s to allow any debouncing to happen
    TickTock( 10 );

    // Now the level should be too high but the sensor OK
    EXPECT_FALSE( JetOilMonitor::BearingOilLevelIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilLevelSensorIsOK() );
    pjetStatus = dynamic_cast<AVX3Protocol::JetOilStatus*>( MockVariables::pLastSentMessage );
    ASSERT_NE( nullptr, pjetStatus );
    EXPECT_EQ( PercentageShort::OutOfLimit, pjetStatus->BearingOilLevel );
    EXPECT_FALSE( pjetStatus->BearingOilLevelOK );


    // Set to an OK level again
    ( *plevelSetFunction )( Discrete::On );

    // Wait for 10 s to allow any debouncing to happen
    TickTock( 10 );

    // Should all be ok now
    EXPECT_TRUE( JetOilMonitor::BearingOilLevelIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilLevelSensorIsOK() );
    pjetStatus = dynamic_cast<AVX3Protocol::JetOilStatus*>( MockVariables::pLastSentMessage );
    ASSERT_NE( nullptr, pjetStatus );
    EXPECT_EQ( PercentageShort::OK, pjetStatus->BearingOilLevel );
    EXPECT_TRUE( pjetStatus->BearingOilLevelOK );

    if ( testForUnpluggedSensor )
    {
        // Set to unplugged voltage
        ( *plevelSetFunction )( Discrete::Error );

        // Wait for 10 s to allow any debouncing to happen
        TickTock( 10 );

        // Now the level sensor should be not OK,
        EXPECT_FALSE( JetOilMonitor::BearingOilLevelIsOK() );
        EXPECT_FALSE( JetOilMonitor::BearingOilLevelSensorIsOK() );
        pjetStatus = dynamic_cast<AVX3Protocol::JetOilStatus*>( MockVariables::pLastSentMessage );
        ASSERT_NE( nullptr, pjetStatus );
        EXPECT_EQ( PercentageShort::Error, pjetStatus->BearingOilLevel );
        EXPECT_FALSE( pjetStatus->BearingOilLevelOK );


        // Set to an in-range level again
        ( *plevelSetFunction )( Discrete::On );

        // Wait for 10 s to allow any debouncing to happen
        TickTock( 10 );

        // Should all be ok now
        EXPECT_TRUE( JetOilMonitor::BearingOilLevelIsOK() );
        EXPECT_TRUE( JetOilMonitor::BearingOilLevelSensorIsOK() );
        pjetStatus = dynamic_cast<AVX3Protocol::JetOilStatus*>( MockVariables::pLastSentMessage );
        ASSERT_NE( nullptr, pjetStatus );
        EXPECT_EQ( PercentageShort::OK, pjetStatus->BearingOilLevel );
        EXPECT_TRUE( pjetStatus->BearingOilLevelOK );
    }
}


void TestJetOilMonitor::TestBearingOilPressure( void ( *plevelSetFunction )( Discrete ) )
{
    // Set to Ok
    ( *plevelSetFunction )( Discrete::On );

    JetOilMonitor::Tick();

    // Should still all be ok!
    EXPECT_TRUE( JetOilMonitor::BearingOilPressureIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilPressureSensorIsOK() );
    auto pjetStatus = dynamic_cast<AVX3Protocol::JetOilStatus*>( MockVariables::pLastSentMessage );
    ASSERT_NE( nullptr, pjetStatus );
    EXPECT_EQ( PressureShort::OK, pjetStatus->BearingOilPressure );
    EXPECT_TRUE( pjetStatus->BearingOilPressureOK );

    // Set to a too high pressure
    ( *plevelSetFunction )( Discrete::Off );

    // Wait for 10 s to allow any debouncing to happen
    TickTock( 10 );

    // Now the pressure should be too high but the sensor OK
    EXPECT_FALSE( JetOilMonitor::BearingOilPressureIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilPressureSensorIsOK() );
    pjetStatus = dynamic_cast<AVX3Protocol::JetOilStatus*>( MockVariables::pLastSentMessage );
    ASSERT_NE( nullptr, pjetStatus );
    EXPECT_NEAR( PressureShort::OutOfLimit, pjetStatus->BearingOilPressure, 1 );
    EXPECT_FALSE( pjetStatus->BearingOilPressureOK );


    // Set to an in-range pressure again
    ( *plevelSetFunction )( Discrete::On );

    // Wait for 10 s to allow any debouncing to happen
    TickTock( 10 );

    // Should all be ok now
    EXPECT_TRUE( JetOilMonitor::BearingOilPressureIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilPressureSensorIsOK() );
    pjetStatus = dynamic_cast<AVX3Protocol::JetOilStatus*>( MockVariables::pLastSentMessage );
    ASSERT_NE( nullptr, pjetStatus );
    EXPECT_NEAR( PressureShort::OK, pjetStatus->BearingOilPressure, 1 );
    EXPECT_TRUE( pjetStatus->BearingOilPressureOK );

}

TEST_F( TestJetOilMonitor, TestRNLILikeSetup )
{
    SetRNLIParameters();
    ASSERT_TRUE( JetOilMonitor::ParametersAreSupported( MockVariables::nodeRecordParameters.PropulsionLine.JetOilStatus ) );
    JetOilMonitor::HandleNewParametersLoaded();

    // Calling after loading parameters but before a Tick - everything should read OK
    EXPECT_TRUE( JetOilMonitor::HydraulicOilTemperatureIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilTemperatureSensorIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilPressureIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilPressureSensorIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilLevelIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilLevelSensorIsOK() );

    EXPECT_TRUE( JetOilMonitor::BearingOilTemperatureIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilTemperatureSensorIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilPressureIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilPressureSensorIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilLevelIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilLevelSensorIsOK() );

    // Set OK values for everything
    SetJHPULvl( Discrete::On );
    SetOilTempLM60Voltage( 0.0f );
    SetHydraulicOilPressure( 5000.0f );

    // Tick for a second to allow any filtering or debouncing to happen
    TickTock( 1 );

    // Should still all be ok!
    EXPECT_TRUE( JetOilMonitor::HydraulicOilTemperatureIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilTemperatureSensorIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilPressureIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilPressureSensorIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilLevelIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilLevelSensorIsOK() );

    EXPECT_TRUE( JetOilMonitor::BearingOilTemperatureIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilTemperatureSensorIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilPressureIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilPressureSensorIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilLevelIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilLevelSensorIsOK() );

    auto pjetStatus = dynamic_cast<AVX3Protocol::JetOilStatus*>( MockVariables::pLastSentMessage );

    ASSERT_NE( nullptr, pjetStatus );

    EXPECT_EQ( PercentageShort::OK, pjetStatus->HydraulicOilLevel );
    EXPECT_NEAR( Convert::FloatTo<PressureShort>( 5000.0f ), pjetStatus->HydraulicOilPressure, 1 );
    EXPECT_EQ( Convert::FloatTo<TemperatureBipolarShortish>( 0.0f ), pjetStatus->HydraulicOilTemperature );
    EXPECT_TRUE( pjetStatus->HydraulicOilLevelOK );
    EXPECT_TRUE( pjetStatus->HydraulicOilPressureOK );
    EXPECT_TRUE( pjetStatus->HydraulicOilTemperatureOK );
    EXPECT_EQ( PercentageShort::NotFitted, pjetStatus->BearingOilLevel );
    EXPECT_EQ( PressureShort::NotFitted, pjetStatus->BearingOilPressure );
    EXPECT_EQ( TemperatureBipolarShortish::NotFitted, pjetStatus->BearingOilTemperature );
    EXPECT_TRUE( pjetStatus->BearingOilLevelOK );
    EXPECT_TRUE( pjetStatus->BearingOilPressureOK );
    EXPECT_TRUE( pjetStatus->BearingOilTemperatureOK );

    TestHydraulicOilTemperature( &SetOilTempLM60Voltage );

    TestHydraulicOilPressure();

    TestHydraulicOilLevel( &SetJHPULvl );
}

TEST_F( TestJetOilMonitor, Test521LikeSetup )
{
    Set521LikeParameters();
    ASSERT_TRUE( JetOilMonitor::ParametersAreSupported( MockVariables::nodeRecordParameters.PropulsionLine.JetOilStatus ) );
    JetOilMonitor::HandleNewParametersLoaded();

    // Calling after loading parameters but before a Tick - everything should read OK
    EXPECT_TRUE( JetOilMonitor::HydraulicOilTemperatureIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilTemperatureSensorIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilPressureIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilPressureSensorIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilLevelIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilLevelSensorIsOK() );

    EXPECT_TRUE( JetOilMonitor::BearingOilTemperatureIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilTemperatureSensorIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilPressureIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilPressureSensorIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilLevelIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilLevelSensorIsOK() );

    // Set OK values for everything
    SetJHPULvl( Discrete::On );
    SetOilTempPT100Resistance( 0.0f );
    SetHydraulicOilPressure( 5000.0f );

    SetBrngLvl( Discrete::On );
    SetJHPUTempDiscreteNC( Discrete::On );

    // Tick for a second to allow any filtering or debouncing to happen
    TickTock( 1 );

    // Should still all be ok!
    EXPECT_TRUE( JetOilMonitor::HydraulicOilTemperatureIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilTemperatureSensorIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilPressureIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilPressureSensorIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilLevelIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilLevelSensorIsOK() );

    EXPECT_TRUE( JetOilMonitor::BearingOilTemperatureIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilTemperatureSensorIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilPressureIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilPressureSensorIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilLevelIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilLevelSensorIsOK() );

    auto pjetStatus = dynamic_cast<AVX3Protocol::JetOilStatus*>( MockVariables::pLastSentMessage );

    ASSERT_NE( nullptr, pjetStatus );

    EXPECT_EQ( PercentageShort::OK, pjetStatus->HydraulicOilLevel );
    EXPECT_NEAR( Convert::FloatTo<PressureShort>( 5000.0f ), pjetStatus->HydraulicOilPressure, 1 );
    EXPECT_EQ( Convert::FloatTo<TemperatureBipolarShortish>( 0.0f ), pjetStatus->HydraulicOilTemperature );
    EXPECT_TRUE( pjetStatus->HydraulicOilLevelOK );
    EXPECT_TRUE( pjetStatus->HydraulicOilPressureOK );
    EXPECT_TRUE( pjetStatus->HydraulicOilTemperatureOK );
    EXPECT_EQ( PercentageShort::OK, pjetStatus->BearingOilLevel );
    EXPECT_EQ( PressureShort::NotFitted, pjetStatus->BearingOilPressure );
    EXPECT_EQ( TemperatureBipolarShortish::OK, pjetStatus->BearingOilTemperature );
    EXPECT_TRUE( pjetStatus->BearingOilLevelOK );
    EXPECT_TRUE( pjetStatus->BearingOilPressureOK );
    EXPECT_TRUE( pjetStatus->BearingOilTemperatureOK );

    TestHydraulicOilTemperature( &SetOilTempPT100Resistance );
    TestHydraulicOilPressure();
    TestHydraulicOilLevel( &SetJHPULvl );

    TestBearingOilTemperatureDiscrete( &SetJHPUTempDiscreteNC );
    TestBearingOilLevel( &SetBrngLvl );
}

TEST_F( TestJetOilMonitor, Test651LikeSetup )
{
    Set651LikeParameters();
    ASSERT_TRUE( JetOilMonitor::ParametersAreSupported( MockVariables::nodeRecordParameters.PropulsionLine.JetOilStatus ) );
    JetOilMonitor::HandleNewParametersLoaded();

    // Calling after loading parameters but before a Tick - everything should read OK
    EXPECT_TRUE( JetOilMonitor::HydraulicOilTemperatureIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilTemperatureSensorIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilPressureIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilPressureSensorIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilLevelIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilLevelSensorIsOK() );

    EXPECT_TRUE( JetOilMonitor::BearingOilTemperatureIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilTemperatureSensorIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilPressureIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilPressureSensorIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilLevelIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilLevelSensorIsOK() );

    // Set OK values for everything
    SetOilTempLM60Voltage( 0.0f );
    SetJHPULvl( Discrete::On );
    SetHydraulicOilPressure( 5000.0f );

    SetBrngLvlSwitchNC( Discrete::On );
    SetOilTempPT100Resistance( 0.0f );

    // Tick for a second to allow any filtering or debouncing to happen
    TickTock( 1 );

    // Should still all be ok!
    EXPECT_TRUE( JetOilMonitor::HydraulicOilTemperatureIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilTemperatureSensorIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilPressureIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilPressureSensorIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilLevelIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilLevelSensorIsOK() );

    EXPECT_TRUE( JetOilMonitor::BearingOilTemperatureIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilTemperatureSensorIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilPressureIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilPressureSensorIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilLevelIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilLevelSensorIsOK() );

    auto pjetStatus = dynamic_cast<AVX3Protocol::JetOilStatus*>( MockVariables::pLastSentMessage );

    ASSERT_NE( nullptr, pjetStatus );

    EXPECT_EQ( PercentageShort::OK, pjetStatus->HydraulicOilLevel );
    EXPECT_NEAR( Convert::FloatTo<PressureShort>( 5000.0f ), pjetStatus->HydraulicOilPressure, 1 );
    EXPECT_EQ( Convert::FloatTo<TemperatureBipolarShortish>( 0.0f ), pjetStatus->HydraulicOilTemperature );
    EXPECT_TRUE( pjetStatus->HydraulicOilLevelOK );
    EXPECT_TRUE( pjetStatus->HydraulicOilPressureOK );
    EXPECT_TRUE( pjetStatus->HydraulicOilTemperatureOK );
    EXPECT_EQ( PercentageShort::NotFitted, pjetStatus->BearingOilLevel );
    EXPECT_EQ( PressureShort::OK, pjetStatus->BearingOilPressure );
    EXPECT_EQ( Convert::FloatTo<TemperatureBipolarShortish>( 0.0f ), pjetStatus->BearingOilTemperature );
    EXPECT_TRUE( pjetStatus->BearingOilLevelOK );
    EXPECT_TRUE( pjetStatus->BearingOilPressureOK );
    EXPECT_TRUE( pjetStatus->BearingOilTemperatureOK );

    TestHydraulicOilTemperature( &SetOilTempLM60Voltage );
    TestHydraulicOilPressure();
    TestHydraulicOilLevel( &SetJHPULvl );

    TestBearingOilTemperature( &SetOilTempPT100Resistance );
    TestBearingOilPressure( &SetBrngLvlSwitchNC );
}

TEST_F( TestJetOilMonitor, Test651CertifiedLikeSetup )
{
    Set651CertifiedLikeParameters();
    ASSERT_TRUE( JetOilMonitor::ParametersAreSupported( MockVariables::nodeRecordParameters.PropulsionLine.JetOilStatus ) );
    JetOilMonitor::HandleNewParametersLoaded();

    // Calling after loading parameters but before a Tick - everything should read OK
    EXPECT_TRUE( JetOilMonitor::HydraulicOilTemperatureIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilTemperatureSensorIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilPressureIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilPressureSensorIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilLevelIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilLevelSensorIsOK() );

    EXPECT_TRUE( JetOilMonitor::BearingOilTemperatureIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilTemperatureSensorIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilPressureIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilPressureSensorIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilLevelIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilLevelSensorIsOK() );

    // Set OK values for everything
    SetJHPULvl( Discrete::On );
    SetHydraulicOilPressure( 5000.0f );

    SetOilTempPT100Resistance( 0.0f );
    SetBrngLvl( Discrete::On );
    SetJHPUTempDiscreteNC( Discrete::On );

    // Tick for a second to allow any filtering or debouncing to happen
    TickTock( 1 );

    // Should still all be ok!
    EXPECT_TRUE( JetOilMonitor::HydraulicOilTemperatureIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilTemperatureSensorIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilPressureIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilPressureSensorIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilLevelIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilLevelSensorIsOK() );

    EXPECT_TRUE( JetOilMonitor::BearingOilTemperatureIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilTemperatureSensorIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilPressureIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilPressureSensorIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilLevelIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilLevelSensorIsOK() );

    auto pjetStatus = dynamic_cast<AVX3Protocol::JetOilStatus*>( MockVariables::pLastSentMessage );

    ASSERT_NE( nullptr, pjetStatus );

    EXPECT_EQ( PercentageShort::OK, pjetStatus->HydraulicOilLevel );
    EXPECT_NEAR( Convert::FloatTo<PressureShort>( 5000.0f ), pjetStatus->HydraulicOilPressure, 1 );
    EXPECT_EQ( TemperatureBipolarShortish::NotFitted, pjetStatus->HydraulicOilTemperature );
    EXPECT_TRUE( pjetStatus->HydraulicOilLevelOK );
    EXPECT_TRUE( pjetStatus->HydraulicOilPressureOK );
    EXPECT_TRUE( pjetStatus->HydraulicOilTemperatureOK );
    EXPECT_EQ( PercentageShort::OK, pjetStatus->BearingOilLevel );
    EXPECT_EQ( PressureShort::OK, pjetStatus->BearingOilPressure );
    EXPECT_EQ( Convert::FloatTo<TemperatureBipolarShortish>( 0.0f ), pjetStatus->BearingOilTemperature );
    EXPECT_TRUE( pjetStatus->BearingOilLevelOK );
    EXPECT_TRUE( pjetStatus->BearingOilPressureOK );
    EXPECT_TRUE( pjetStatus->BearingOilTemperatureOK );

    TestHydraulicOilPressure();
    TestHydraulicOilLevel( &SetJHPULvl );

    TestBearingOilTemperature( &SetOilTempPT100Resistance );
    TestBearingOilPressure( &SetJHPUTempDiscreteNC );
    TestBearingOilLevel( &SetBrngLvl );
}

TEST_F( TestJetOilMonitor, Test810JUC1LikeSetup )
{
    Set810JCU1LikeParameters();
    ASSERT_TRUE( JetOilMonitor::ParametersAreSupported( MockVariables::nodeRecordParameters.PropulsionLine.JetOilStatus ) );
    JetOilMonitor::HandleNewParametersLoaded();

    // Calling after loading parameters but before a Tick - everything should read OK
    EXPECT_TRUE( JetOilMonitor::HydraulicOilTemperatureIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilTemperatureSensorIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilPressureIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilPressureSensorIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilLevelIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilLevelSensorIsOK() );

    EXPECT_TRUE( JetOilMonitor::BearingOilTemperatureIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilTemperatureSensorIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilPressureIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilPressureSensorIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilLevelIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilLevelSensorIsOK() );

    // Set OK values for everything
    SetBrngLvl( Discrete::On );
    SetJHPULvlSwitchNC( Discrete::On );
    SetJHPUTempDiscreteNC( Discrete::On );

    // Tick for a second to allow any filtering or debouncing to happen
    TickTock( 1 );

    // Should still all be ok!
    EXPECT_TRUE( JetOilMonitor::HydraulicOilTemperatureIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilTemperatureSensorIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilPressureIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilPressureSensorIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilLevelIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilLevelSensorIsOK() );

    EXPECT_TRUE( JetOilMonitor::BearingOilTemperatureIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilTemperatureSensorIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilPressureIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilPressureSensorIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilLevelIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilLevelSensorIsOK() );

    auto pjetStatus = dynamic_cast<AVX3Protocol::JetOilStatus*>( MockVariables::pLastSentMessage );

    ASSERT_NE( nullptr, pjetStatus );

    EXPECT_EQ( PercentageShort::NotFitted, pjetStatus->HydraulicOilLevel );
    EXPECT_EQ( PressureShort::NotFitted, pjetStatus->HydraulicOilPressure );
    EXPECT_EQ( TemperatureBipolarShortish::NotFitted, pjetStatus->HydraulicOilTemperature );
    EXPECT_TRUE( pjetStatus->HydraulicOilLevelOK );
    EXPECT_TRUE( pjetStatus->HydraulicOilPressureOK );
    EXPECT_TRUE( pjetStatus->HydraulicOilTemperatureOK );
    EXPECT_EQ( PercentageShort::OK, pjetStatus->BearingOilLevel );
    EXPECT_EQ( PressureShort::OK, pjetStatus->BearingOilPressure );
    EXPECT_EQ( TemperatureBipolarShortish::OK, pjetStatus->BearingOilTemperature );
    EXPECT_TRUE( pjetStatus->BearingOilLevelOK );
    EXPECT_TRUE( pjetStatus->BearingOilPressureOK );
    EXPECT_TRUE( pjetStatus->BearingOilTemperatureOK );

    TestBearingOilTemperatureDiscrete( &SetJHPUTempDiscreteNC );
    TestBearingOilLevel( &SetBrngLvl );
    TestBearingOilPressure( &SetJHPULvlSwitchNC );
}

TEST_F( TestJetOilMonitor, Test810JCU2LikeSetup )
{
    Set810JCU2LikeParameters();
    ASSERT_TRUE( JetOilMonitor::ParametersAreSupported( MockVariables::nodeRecordParameters.PropulsionLine.JetOilStatus ) );
    JetOilMonitor::HandleNewParametersLoaded();

    // Calling after loading parameters but before a Tick - everything should read OK
    EXPECT_TRUE( JetOilMonitor::HydraulicOilTemperatureIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilTemperatureSensorIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilPressureIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilPressureSensorIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilLevelIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilLevelSensorIsOK() );

    EXPECT_TRUE( JetOilMonitor::BearingOilTemperatureIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilTemperatureSensorIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilPressureIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilPressureSensorIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilLevelIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilLevelSensorIsOK() );

    // Set OK values for everything
    SetJHPULvl( Discrete::On );
    SetOilTempPT100Resistance( 0.0f );
    SetHydraulicOilPressure( 5000.0f );

    // Tick for a second to allow any filtering or debouncing to happen
    TickTock( 1 );

    // Should still all be ok!
    EXPECT_TRUE( JetOilMonitor::HydraulicOilTemperatureIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilTemperatureSensorIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilPressureIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilPressureSensorIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilLevelIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilLevelSensorIsOK() );

    EXPECT_TRUE( JetOilMonitor::BearingOilTemperatureIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilTemperatureSensorIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilPressureIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilPressureSensorIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilLevelIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilLevelSensorIsOK() );

    auto pjetStatus = dynamic_cast<AVX3Protocol::JetOilStatus*>( MockVariables::pLastSentMessage );

    ASSERT_NE( nullptr, pjetStatus );

    EXPECT_EQ( PercentageShort::OK, pjetStatus->HydraulicOilLevel );
    EXPECT_NEAR( Convert::FloatTo<PressureShort>( 5000.0f ), pjetStatus->HydraulicOilPressure, 1 );
    EXPECT_EQ( Convert::FloatTo<TemperatureBipolarShortish>( 0.0f ), pjetStatus->HydraulicOilTemperature );
    EXPECT_TRUE( pjetStatus->HydraulicOilLevelOK );
    EXPECT_TRUE( pjetStatus->HydraulicOilPressureOK );
    EXPECT_TRUE( pjetStatus->HydraulicOilTemperatureOK );
    EXPECT_EQ( PercentageShort::NotFitted, pjetStatus->BearingOilLevel );
    EXPECT_EQ( PressureShort::NotFitted, pjetStatus->BearingOilPressure );
    EXPECT_EQ( TemperatureBipolarShortish::NotFitted, pjetStatus->BearingOilTemperature );
    EXPECT_TRUE( pjetStatus->BearingOilLevelOK );
    EXPECT_TRUE( pjetStatus->BearingOilPressureOK );
    EXPECT_TRUE( pjetStatus->BearingOilTemperatureOK );

    TestHydraulicOilTemperature( &SetOilTempPT100Resistance );
    TestHydraulicOilPressure();
    TestHydraulicOilLevel( &SetJHPULvl );
}

TEST_F( TestJetOilMonitor, TestHTX52LikeSetup )
{
    SetHTX52LikeParameters();
    ASSERT_TRUE( JetOilMonitor::ParametersAreSupported( MockVariables::nodeRecordParameters.PropulsionLine.JetOilStatus ) );
    JetOilMonitor::HandleNewParametersLoaded();

    // Calling after loading parameters but before a Tick - everything should read OK
    EXPECT_TRUE( JetOilMonitor::HydraulicOilTemperatureIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilTemperatureSensorIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilPressureIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilPressureSensorIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilLevelIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilLevelSensorIsOK() );

    EXPECT_TRUE( JetOilMonitor::BearingOilTemperatureIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilTemperatureSensorIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilPressureIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilPressureSensorIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilLevelIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilLevelSensorIsOK() );

    // Set OK values for everything
    SetJHPULvlSwitchNC( Discrete::On );
    SetBrngLvlSwitchNC( Discrete::On );
    // Shoul expect zero degrees at 1.09V according to Sensor Transfer Functions.xlsx
    SetOilTempPT100Voltage( 1.09f );
    SetOilTempPT100Resistance( 0.0f );
    SetHydraulicOilPressure( 5000.0f );

    // Tick for a second to allow any filtering or debouncing to happen
    TickTock( 1 );

    // Should still all be ok!
    EXPECT_TRUE( JetOilMonitor::HydraulicOilTemperatureIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilTemperatureSensorIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilPressureIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilPressureSensorIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilLevelIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilLevelSensorIsOK() );

    EXPECT_TRUE( JetOilMonitor::BearingOilTemperatureIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilTemperatureSensorIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilPressureIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilPressureSensorIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilLevelIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilLevelSensorIsOK() );

    auto pjetStatus = dynamic_cast<AVX3Protocol::JetOilStatus*>( MockVariables::pLastSentMessage );

    ASSERT_NE( nullptr, pjetStatus );

    EXPECT_NEAR( Convert::FloatTo<PressureShort>( 5000.0f ), pjetStatus->HydraulicOilPressure, 1 );
    EXPECT_NEAR( 0, pjetStatus->HydraulicOilTemperature, 1 );
    EXPECT_EQ( Convert::FloatTo<TemperatureBipolarShortish>( 0.0f ), pjetStatus->BearingOilTemperature );
    EXPECT_EQ( PercentageShort::OK, pjetStatus->HydraulicOilLevel );
    EXPECT_EQ( PercentageShort::OK, pjetStatus->BearingOilLevel );

    EXPECT_TRUE( pjetStatus->HydraulicOilLevelOK );
    EXPECT_TRUE( pjetStatus->HydraulicOilPressureOK );
    EXPECT_TRUE( pjetStatus->HydraulicOilTemperatureOK );
    EXPECT_TRUE( pjetStatus->BearingOilLevelOK );
    EXPECT_TRUE( pjetStatus->BearingOilPressureOK );
    EXPECT_TRUE( pjetStatus->BearingOilTemperatureOK );
    EXPECT_EQ( PressureShort::NotFitted, pjetStatus->BearingOilPressure );

    TestHydraulicOilPressure();
    TestBearingOilTemperature( &SetOilTempPT100Resistance );
    TestHydraulicOilLevel( &SetJHPULvlSwitchNC, false );
    TestBearingOilLevel( &SetBrngLvlSwitchNC, false );
}

TEST_F( TestJetOilMonitor, TestNotFitted )
{
    // Set everything to NotFitted, and should get NotFitted out in the message
    // and all OKs should return true
    SetParametersNotFitted();
    ASSERT_TRUE( JetOilMonitor::ParametersAreSupported( MockVariables::nodeRecordParameters.PropulsionLine.JetOilStatus ) );
    JetOilMonitor::HandleNewParametersLoaded();

    MockVariables::pLastSentMessage = nullptr;

    JetOilMonitor::Tick();

    auto pjetStatus = dynamic_cast<AVX3Protocol::JetOilStatus*>( MockVariables::pLastSentMessage );

    if ( pjetStatus != nullptr )
    {
        EXPECT_TRUE( JetOilMonitor::HydraulicOilTemperatureIsOK() );
        EXPECT_TRUE( JetOilMonitor::HydraulicOilTemperatureSensorIsOK() );
        EXPECT_TRUE( JetOilMonitor::HydraulicOilPressureIsOK() );
        EXPECT_TRUE( JetOilMonitor::HydraulicOilPressureSensorIsOK() );
        EXPECT_TRUE( JetOilMonitor::HydraulicOilLevelIsOK() );
        EXPECT_TRUE( JetOilMonitor::HydraulicOilLevelSensorIsOK() );

        EXPECT_TRUE( JetOilMonitor::BearingOilTemperatureIsOK() );
        EXPECT_TRUE( JetOilMonitor::BearingOilTemperatureSensorIsOK() );
        EXPECT_TRUE( JetOilMonitor::BearingOilPressureIsOK() );
        EXPECT_TRUE( JetOilMonitor::BearingOilPressureSensorIsOK() );
        EXPECT_TRUE( JetOilMonitor::BearingOilLevelIsOK() );
        EXPECT_TRUE( JetOilMonitor::BearingOilLevelSensorIsOK() );

        // NotFitted all round
        EXPECT_EQ( PercentageShort::NotFitted, pjetStatus->HydraulicOilLevel );
        EXPECT_EQ( PressureShort::NotFitted, pjetStatus->HydraulicOilPressure );
        EXPECT_EQ( TemperatureBipolarShortish::NotFitted, pjetStatus->HydraulicOilTemperature );
        EXPECT_TRUE( pjetStatus->HydraulicOilLevelOK );
        EXPECT_TRUE( pjetStatus->HydraulicOilPressureOK );
        EXPECT_TRUE( pjetStatus->HydraulicOilTemperatureOK );
        EXPECT_EQ( PercentageShort::NotFitted, pjetStatus->BearingOilLevel );
        EXPECT_EQ( PressureShort::NotFitted, pjetStatus->BearingOilPressure );
        EXPECT_EQ( TemperatureBipolarShortish::NotFitted, pjetStatus->BearingOilTemperature );
        EXPECT_TRUE( pjetStatus->BearingOilLevelOK );
        EXPECT_TRUE( pjetStatus->BearingOilPressureOK );
        EXPECT_TRUE( pjetStatus->BearingOilTemperatureOK );
    }

}

TEST_F( TestJetOilMonitor, TestInvalidSetup )
{
    MockVariables::HydraulicOilTemperatureSignalType = SignalType::Invalid;
    MockVariables::HydraulicOilPressureSignalType = SignalType::Invalid;
    MockVariables::HydraulicOilLevelSignalType = SignalType::Invalid;
    MockVariables::BearingOilLevelSignalType = SignalType::Invalid;
    MockVariables::BearingOilPressureSignalType = SignalType::Invalid;
    MockVariables::BearingOilTemperatureSignalType = SignalType::Invalid;
    SetNodeRecordParameters();
    EXPECT_FALSE( JetOilMonitor::ParametersAreSupported( MockVariables::nodeRecordParameters.PropulsionLine.JetOilStatus ) );

    JetOilMonitor::HandleNewParametersLoaded();

    MockVariables::pLastSentMessage = nullptr;

    JetOilMonitor::Tick();

    auto pjetStatus = dynamic_cast<AVX3Protocol::JetOilStatus*>( MockVariables::pLastSentMessage );

    if ( pjetStatus != nullptr )
    {
        EXPECT_FALSE( JetOilMonitor::HydraulicOilTemperatureIsOK() );
        EXPECT_FALSE( JetOilMonitor::HydraulicOilTemperatureSensorIsOK() );
        EXPECT_FALSE( JetOilMonitor::HydraulicOilPressureIsOK() );
        EXPECT_FALSE( JetOilMonitor::HydraulicOilPressureSensorIsOK() );
        EXPECT_FALSE( JetOilMonitor::HydraulicOilLevelIsOK() );
        EXPECT_FALSE( JetOilMonitor::HydraulicOilLevelSensorIsOK() );

        EXPECT_FALSE( JetOilMonitor::BearingOilTemperatureIsOK() );
        EXPECT_FALSE( JetOilMonitor::BearingOilTemperatureSensorIsOK() );
        EXPECT_FALSE( JetOilMonitor::BearingOilPressureIsOK() );
        EXPECT_FALSE( JetOilMonitor::BearingOilPressureSensorIsOK() );
        EXPECT_FALSE( JetOilMonitor::BearingOilLevelIsOK() );
        EXPECT_FALSE( JetOilMonitor::BearingOilLevelSensorIsOK() );

        // Errors all round
        EXPECT_EQ( PercentageShort::Error, pjetStatus->HydraulicOilLevel );
        EXPECT_EQ( PressureShort::Error, pjetStatus->HydraulicOilPressure );
        EXPECT_EQ( TemperatureBipolarShortish::Error, pjetStatus->HydraulicOilTemperature );
        EXPECT_FALSE( pjetStatus->HydraulicOilLevelOK );
        EXPECT_FALSE( pjetStatus->HydraulicOilPressureOK );
        EXPECT_FALSE( pjetStatus->HydraulicOilTemperatureOK );
        EXPECT_EQ( PercentageShort::Error, pjetStatus->BearingOilLevel );
        EXPECT_EQ( PressureShort::Error, pjetStatus->BearingOilPressure );
        EXPECT_EQ( TemperatureBipolarShortish::Error, pjetStatus->BearingOilTemperature );
        EXPECT_FALSE( pjetStatus->BearingOilLevelOK );
        EXPECT_FALSE( pjetStatus->BearingOilPressureOK );
        EXPECT_FALSE( pjetStatus->BearingOilTemperatureOK );
    }

}

TEST_F( TestJetOilMonitor, TestInvalidSignalTypes )
{
    MockVariables::HydraulicOilTemperatureSignalType = SignalType::Current;
    MockVariables::HydraulicOilPressureSignalType = SignalType::Voltage;
    MockVariables::HydraulicOilLevelSignalType = SignalType::SwitchNormallyClosed;
    MockVariables::BearingOilLevelSignalType = SignalType::SwitchNormallyClosed;
    MockVariables::BearingOilPressureSignalType = SignalType::ResistanceVeryLow;
    MockVariables::BearingOilTemperatureSignalType = SignalType::Current;
    SetNodeRecordParameters();
    EXPECT_FALSE( JetOilMonitor::ParametersAreSupported( MockVariables::nodeRecordParameters.PropulsionLine.JetOilStatus ) );

    JetOilMonitor::HandleNewParametersLoaded();

    MockVariables::pLastSentMessage = nullptr;

    JetOilMonitor::Tick();

    auto pjetStatus = dynamic_cast<AVX3Protocol::JetOilStatus*>( MockVariables::pLastSentMessage );

    if ( pjetStatus != nullptr )
    {
        // In Debug builds, initialisation doesn't complete, and the Tick DEBUG_ASSERTS
        // so the message does not get populated. Only run these tests in Release

        EXPECT_FALSE( JetOilMonitor::HydraulicOilTemperatureIsOK() );
        EXPECT_FALSE( JetOilMonitor::HydraulicOilTemperatureSensorIsOK() );
        EXPECT_FALSE( JetOilMonitor::HydraulicOilPressureIsOK() );
        EXPECT_FALSE( JetOilMonitor::HydraulicOilPressureSensorIsOK() );
        EXPECT_FALSE( JetOilMonitor::HydraulicOilLevelIsOK() );
        EXPECT_FALSE( JetOilMonitor::HydraulicOilLevelSensorIsOK() );

        EXPECT_FALSE( JetOilMonitor::BearingOilTemperatureIsOK() );
        EXPECT_FALSE( JetOilMonitor::BearingOilTemperatureSensorIsOK() );
        EXPECT_FALSE( JetOilMonitor::BearingOilPressureIsOK() );
        EXPECT_FALSE( JetOilMonitor::BearingOilPressureSensorIsOK() );
        EXPECT_FALSE( JetOilMonitor::BearingOilLevelIsOK() );
        EXPECT_FALSE( JetOilMonitor::BearingOilLevelSensorIsOK() );

        // Errors all round
        EXPECT_EQ( PercentageShort::Error, pjetStatus->HydraulicOilLevel );
        EXPECT_EQ( PressureShort::Error, pjetStatus->HydraulicOilPressure );
        EXPECT_EQ( TemperatureBipolarShortish::Error, pjetStatus->HydraulicOilTemperature );
        EXPECT_FALSE( pjetStatus->HydraulicOilLevelOK );
        EXPECT_FALSE( pjetStatus->HydraulicOilPressureOK );
        EXPECT_FALSE( pjetStatus->HydraulicOilTemperatureOK );
        EXPECT_EQ( PercentageShort::Error, pjetStatus->BearingOilLevel );
        EXPECT_EQ( PressureShort::Error, pjetStatus->BearingOilPressure );
        EXPECT_EQ( TemperatureBipolarShortish::Error, pjetStatus->BearingOilTemperature );
        EXPECT_FALSE( pjetStatus->BearingOilLevelOK );
        EXPECT_FALSE( pjetStatus->BearingOilPressureOK );
        EXPECT_FALSE( pjetStatus->BearingOilTemperatureOK );
    }

}

TEST_F( TestJetOilMonitor, TestConflictingSetup )
{
    // Set RNLI parameters first to get the gains & offsets set up
    SetRNLIParameters();

    // Now overload the bearing Pressure and Temperatures are using channels that conflict
    // with those used by hydraulic oil.
    // HydraulicOilPressure is already using the current based pressure sensor!
    MockVariables::BearingOilPressureSignalType = SignalType::Current;
    MockVariables::BearingOilPressureInput = JetSensorInput::FLEX_4TO20MA;
    // HydraulicOilTemperature is already using the input for switch (& voltage) temperature sensors!
    MockVariables::BearingOilTemperatureSignalType = SignalType::SwitchNormallyClosed;
    MockVariables::BearingOilTemperatureInput = JetSensorInput::JHPU_TEMP;
    MockVariables::BearingOilLevelSignalType = SignalType::SwitchNormallyOpen;
    MockVariables::BearingOilLevelInput = JetSensorInput::JHPU_TEMP;

    SetNodeRecordParameters();
    EXPECT_FALSE( JetOilMonitor::ParametersAreSupported( MockVariables::nodeRecordParameters.PropulsionLine.JetOilStatus ) );
    JetOilMonitor::HandleNewParametersLoaded();

    MockVariables::pLastSentMessage = nullptr;

    // Set OK values for everything
    SetJHPULvl( Discrete::On );
    SetOilTempLM60Voltage( 0.0f );
    SetHydraulicOilPressure( 5000.0f );
    SetBrngLvl( Discrete::On );
    JetOilMonitor::Tick();

    auto pjetStatus = dynamic_cast<AVX3Protocol::JetOilStatus*>( MockVariables::pLastSentMessage );

    if ( pjetStatus != nullptr )
    {
        // In Debug builds, initialisation doesn't complete, and the Tick DEBUG_ASSERTS
        // so the message does not get populated. Only run these tests in Release

        // If a conflicting setup is detected ALL sensor configurations are invalidated!
        EXPECT_FALSE( JetOilMonitor::HydraulicOilTemperatureIsOK() );
        EXPECT_FALSE( JetOilMonitor::HydraulicOilTemperatureSensorIsOK() );
        EXPECT_FALSE( JetOilMonitor::HydraulicOilPressureIsOK() );
        EXPECT_FALSE( JetOilMonitor::HydraulicOilPressureSensorIsOK() );
        EXPECT_FALSE( JetOilMonitor::HydraulicOilLevelIsOK() );
        EXPECT_FALSE( JetOilMonitor::HydraulicOilLevelSensorIsOK() );

        EXPECT_FALSE( JetOilMonitor::BearingOilTemperatureIsOK() );
        EXPECT_FALSE( JetOilMonitor::BearingOilTemperatureSensorIsOK() );
        EXPECT_FALSE( JetOilMonitor::BearingOilPressureIsOK() );
        EXPECT_FALSE( JetOilMonitor::BearingOilPressureSensorIsOK() );
        EXPECT_FALSE( JetOilMonitor::BearingOilLevelIsOK() );
        EXPECT_FALSE( JetOilMonitor::BearingOilLevelSensorIsOK() );

        // Errors for all the sensors
        EXPECT_EQ( PercentageShort::Error, pjetStatus->HydraulicOilLevel );
        EXPECT_NEAR( PressureShort::Error, pjetStatus->HydraulicOilPressure, 1 );
        EXPECT_EQ( TemperatureBipolarShortish::Error, pjetStatus->HydraulicOilTemperature );
        EXPECT_FALSE( pjetStatus->HydraulicOilLevelOK );
        EXPECT_FALSE( pjetStatus->HydraulicOilPressureOK );
        EXPECT_FALSE( pjetStatus->HydraulicOilTemperatureOK );
        EXPECT_EQ( PercentageShort::Error, pjetStatus->BearingOilLevel );
        EXPECT_EQ( PressureShort::Error, pjetStatus->BearingOilPressure );
        EXPECT_EQ( TemperatureBipolarShortish::Error, pjetStatus->BearingOilTemperature );
        EXPECT_FALSE( pjetStatus->BearingOilLevelOK );
        EXPECT_FALSE( pjetStatus->BearingOilPressureOK );
        EXPECT_FALSE( pjetStatus->BearingOilTemperatureOK );
    }

}

TEST_F( TestJetOilMonitor, Test213LikeSetup )
{
    Set213LikeParameters();
    ASSERT_TRUE( JetOilMonitor::ParametersAreSupported( MockVariables::nodeRecordParameters.PropulsionLine.JetOilStatus ) );
    JetOilMonitor::HandleNewParametersLoaded();

    // Calling after loading parameters but before a Tick - everything should read OK
    EXPECT_TRUE( JetOilMonitor::HydraulicOilTemperatureIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilTemperatureSensorIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilPressureIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilPressureSensorIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilLevelIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilLevelSensorIsOK() );

    EXPECT_TRUE( JetOilMonitor::BearingOilTemperatureIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilTemperatureSensorIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilPressureIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilPressureSensorIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilLevelIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilLevelSensorIsOK() );

    // Set OK values for everything
    SetJHPULvl( Discrete::On );
    SetOilTempLM60Voltage( 0.0f );
    SetOilTempPT100Resistance( 0.0f );

    // Tick for a second to allow any filtering or debouncing to happen
    TickTock( 1 );

    // Should still all be ok!
    EXPECT_TRUE( JetOilMonitor::HydraulicOilTemperatureIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilTemperatureSensorIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilPressureIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilPressureSensorIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilLevelIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilLevelSensorIsOK() );

    EXPECT_TRUE( JetOilMonitor::BearingOilTemperatureIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilTemperatureSensorIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilPressureIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilPressureSensorIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilLevelIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilLevelSensorIsOK() );

    auto pjetStatus = dynamic_cast<AVX3Protocol::JetOilStatus*>( MockVariables::pLastSentMessage );

    ASSERT_NE( nullptr, pjetStatus );

    EXPECT_EQ( PercentageShort::OK, pjetStatus->HydraulicOilLevel );
    EXPECT_EQ( PressureShort::NotFitted, pjetStatus->HydraulicOilPressure );
    EXPECT_EQ( Convert::FloatTo<TemperatureBipolarShortish>( 0.0f ), pjetStatus->HydraulicOilTemperature );
    EXPECT_TRUE( pjetStatus->HydraulicOilLevelOK );
    EXPECT_TRUE( pjetStatus->HydraulicOilPressureOK );
    EXPECT_TRUE( pjetStatus->HydraulicOilTemperatureOK );
    EXPECT_EQ( PercentageShort::NotFitted, pjetStatus->BearingOilLevel );
    EXPECT_EQ( PressureShort::NotFitted, pjetStatus->BearingOilPressure );
    EXPECT_EQ( Convert::FloatTo<TemperatureBipolarShortish>( 0.0f ), pjetStatus->BearingOilTemperature );
    EXPECT_TRUE( pjetStatus->BearingOilLevelOK );
    EXPECT_TRUE( pjetStatus->BearingOilPressureOK );
    EXPECT_TRUE( pjetStatus->BearingOilTemperatureOK );

    TestHydraulicOilTemperature( &SetOilTempLM60Voltage );

    TestHydraulicOilLevel( &SetJHPULvl );

    TestBearingOilTemperature( &SetOilTempPT100Resistance );
}


TEST_F( TestJetOilMonitor, TestAlternativeSetup1 )
{
    SetAlternativeParameters1();
    ASSERT_TRUE( JetOilMonitor::ParametersAreSupported( MockVariables::nodeRecordParameters.PropulsionLine.JetOilStatus ) );
    JetOilMonitor::HandleNewParametersLoaded();

    // Calling after loading parameters but before a Tick - everything should read OK
    EXPECT_TRUE( JetOilMonitor::HydraulicOilTemperatureIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilTemperatureSensorIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilPressureIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilPressureSensorIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilLevelIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilLevelSensorIsOK() );

    EXPECT_TRUE( JetOilMonitor::BearingOilTemperatureIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilTemperatureSensorIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilPressureIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilPressureSensorIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilLevelIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilLevelSensorIsOK() );

    // Set OK values for everything
    SetJHPULvl( Discrete::On );
    SetOilTempPT100Voltage( 0.0f );

    // Tick for a second to allow any filtering or debouncing to happen
    TickTock( 1 );

    // Should still all be ok!
    EXPECT_TRUE( JetOilMonitor::HydraulicOilTemperatureIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilTemperatureSensorIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilPressureIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilPressureSensorIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilLevelIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilLevelSensorIsOK() );

    EXPECT_TRUE( JetOilMonitor::BearingOilTemperatureIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilTemperatureSensorIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilPressureIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilPressureSensorIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilLevelIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilLevelSensorIsOK() );

    auto pjetStatus = dynamic_cast<AVX3Protocol::JetOilStatus*>( MockVariables::pLastSentMessage );

    ASSERT_NE( nullptr, pjetStatus );

    EXPECT_EQ( PercentageShort::OK, pjetStatus->HydraulicOilLevel );
    EXPECT_EQ( PressureShort::NotFitted, pjetStatus->HydraulicOilPressure );
    EXPECT_EQ( TemperatureBipolarShortish::NotFitted, pjetStatus->HydraulicOilTemperature );
    EXPECT_TRUE( pjetStatus->HydraulicOilLevelOK );
    EXPECT_TRUE( pjetStatus->HydraulicOilPressureOK );
    EXPECT_TRUE( pjetStatus->HydraulicOilTemperatureOK );
    EXPECT_EQ( PercentageShort::NotFitted, pjetStatus->BearingOilLevel );
    EXPECT_EQ( PressureShort::NotFitted, pjetStatus->BearingOilPressure );
    EXPECT_EQ( Convert::FloatTo<TemperatureBipolarShortish>( 0.0f ), pjetStatus->BearingOilTemperature );
    EXPECT_TRUE( pjetStatus->BearingOilLevelOK );
    EXPECT_TRUE( pjetStatus->BearingOilPressureOK );
    EXPECT_TRUE( pjetStatus->BearingOilTemperatureOK );

    TestHydraulicOilLevel( &SetJHPULvl );

    TestBearingOilTemperature( &SetOilTempPT100Voltage );
}

TEST_F( TestJetOilMonitor, TestAlternativeSetup2 )
{
    SetAlternativeParameters2();
    ASSERT_TRUE( JetOilMonitor::ParametersAreSupported( MockVariables::nodeRecordParameters.PropulsionLine.JetOilStatus ) );
    JetOilMonitor::HandleNewParametersLoaded();

    // Calling after loading parameters but before a Tick - everything should read OK
    EXPECT_TRUE( JetOilMonitor::HydraulicOilTemperatureIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilTemperatureSensorIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilPressureIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilPressureSensorIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilLevelIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilLevelSensorIsOK() );

    EXPECT_TRUE( JetOilMonitor::BearingOilTemperatureIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilTemperatureSensorIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilPressureIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilPressureSensorIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilLevelIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilLevelSensorIsOK() );

    // Set OK values for everything
    SetJHPULvl( Discrete::On );
    SetJHPUTempDiscreteNO( Discrete::On );
    SetOilTempPT100Resistance( 0.0f );
    SetBrngLvlSwitchNC( Discrete::On );

    // Tick for a second to allow any filtering or debouncing to happen
    TickTock( 1 );

    // Should still all be ok!
    EXPECT_TRUE( JetOilMonitor::HydraulicOilTemperatureIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilTemperatureSensorIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilPressureIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilPressureSensorIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilLevelIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilLevelSensorIsOK() );

    EXPECT_TRUE( JetOilMonitor::BearingOilTemperatureIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilTemperatureSensorIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilPressureIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilPressureSensorIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilLevelIsOK() );
    EXPECT_TRUE( JetOilMonitor::BearingOilLevelSensorIsOK() );

    auto pjetStatus = dynamic_cast<AVX3Protocol::JetOilStatus*>( MockVariables::pLastSentMessage );

    ASSERT_NE( nullptr, pjetStatus );

    EXPECT_EQ( PercentageShort::OK, pjetStatus->HydraulicOilLevel );
    EXPECT_EQ( PressureShort::NotFitted, pjetStatus->HydraulicOilPressure );
    EXPECT_EQ( Convert::FloatTo<TemperatureBipolarShortish>( 0.0f ), pjetStatus->HydraulicOilTemperature );
    EXPECT_TRUE( pjetStatus->HydraulicOilLevelOK );
    EXPECT_TRUE( pjetStatus->HydraulicOilPressureOK );
    EXPECT_TRUE( pjetStatus->HydraulicOilTemperatureOK );
    EXPECT_EQ( PercentageShort::NotFitted, pjetStatus->BearingOilLevel );
    EXPECT_EQ( PressureShort::OK, pjetStatus->BearingOilPressure );
    EXPECT_EQ( TemperatureBipolarShortish::NotFitted, pjetStatus->BearingOilTemperature );
    EXPECT_TRUE( pjetStatus->BearingOilLevelOK );
    EXPECT_TRUE( pjetStatus->BearingOilPressureOK );
    EXPECT_TRUE( pjetStatus->BearingOilTemperatureOK );

    TestHydraulicOilTemperature( &SetOilTempPT100Resistance );

    TestHydraulicOilLevel( &SetJHPULvl );

    TestBearingOilPressure( &SetBrngLvlSwitchNC );
}

TEST_F( TestJetOilMonitor, TestParametersAreSupportedAllNotFitted )
{
    SetParametersNotFitted();
    EXPECT_TRUE( JetOilMonitor::ParametersAreSupported( MockVariables::nodeRecordParameters.PropulsionLine.JetOilStatus ) );
}

TEST_F( TestJetOilMonitor, TestParametersAreSupportedOneInvalid )
{
    AVX3::JCUControlNodeRecord::ParametersSection nodeRecordParameters;

    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperatureIsFitted = true;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.Input = JetSensorInput::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressureIsFitted = true;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressure.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressure.Input = JetSensorInput::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilLevelIsFitted = true;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilLevel.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilLevel.Input = JetSensorInput::NotFitted;

    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperatureIsFitted = true;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.Input = JetSensorInput::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilPressureIsFitted = true;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilPressure.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilPressure.Input = JetSensorInput::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilLevelIsFitted = true;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilLevel.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilLevel.Input = JetSensorInput::NotFitted;

    ASSERT_TRUE( JetOilMonitor::ParametersAreSupported( nodeRecordParameters.PropulsionLine.JetOilStatus ) );

    // Any "Invalid" signal type is not supported.

    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.Input = JetSensorInput::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressure.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressure.Input = JetSensorInput::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilLevel.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilLevel.Input = JetSensorInput::NotFitted;

    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.Input = JetSensorInput::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilPressure.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilPressure.Input = JetSensorInput::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilLevel.SignalType = SignalType::NotFitted;

    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.SignalType = SignalType::Invalid;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.Input = JetSensorInput::Invalid;
    EXPECT_FALSE( JetOilMonitor::ParametersAreSupported( nodeRecordParameters.PropulsionLine.JetOilStatus ) );
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.Input = JetSensorInput::NotFitted;

    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressure.SignalType = SignalType::Invalid;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressure.Input = JetSensorInput::Invalid;
    EXPECT_FALSE( JetOilMonitor::ParametersAreSupported( nodeRecordParameters.PropulsionLine.JetOilStatus ) );
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressure.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressure.Input = JetSensorInput::NotFitted;

    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilLevel.SignalType = SignalType::Invalid;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilLevel.Input = JetSensorInput::Invalid;
    EXPECT_FALSE( JetOilMonitor::ParametersAreSupported( nodeRecordParameters.PropulsionLine.JetOilStatus ) );
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilLevel.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilLevel.Input = JetSensorInput::NotFitted;

    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.SignalType = SignalType::Invalid;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.Input = JetSensorInput::Invalid;
    EXPECT_FALSE( JetOilMonitor::ParametersAreSupported( nodeRecordParameters.PropulsionLine.JetOilStatus ) );
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.Input = JetSensorInput::NotFitted;

    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilPressure.SignalType = SignalType::Invalid;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilPressure.Input = JetSensorInput::Invalid;
    EXPECT_FALSE( JetOilMonitor::ParametersAreSupported( nodeRecordParameters.PropulsionLine.JetOilStatus ) );
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilPressure.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilPressure.Input = JetSensorInput::NotFitted;

    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilLevel.SignalType = SignalType::Invalid;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilLevel.Input = JetSensorInput::Invalid;
    EXPECT_FALSE( JetOilMonitor::ParametersAreSupported( nodeRecordParameters.PropulsionLine.JetOilStatus ) );
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilLevel.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilLevel.Input = JetSensorInput::NotFitted;
}

TEST_F( TestJetOilMonitor, TestParametersAreSupportedRNLILike )
{
    AVX3::JCUControlNodeRecord::ParametersSection nodeRecordParameters;

    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperatureIsFitted = true;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.Input = JetSensorInput::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressureIsFitted = true;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressure.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressure.Input = JetSensorInput::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilLevelIsFitted = true;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilLevel.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilLevel.Input = JetSensorInput::NotFitted;

    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperatureIsFitted = true;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.Input = JetSensorInput::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilPressureIsFitted = true;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilPressure.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilPressure.Input = JetSensorInput::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilLevelIsFitted = true;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilLevel.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilLevel.Input = JetSensorInput::NotFitted;

    ASSERT_TRUE( JetOilMonitor::ParametersAreSupported( nodeRecordParameters.PropulsionLine.JetOilStatus ) );

    // Check that an RNLI-like setup is supported

    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.SignalType = SignalType::Voltage;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.Input = JetSensorInput::JHPU_TEMP;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.Offset = Convert::FloatTo<TemperatureBipolar>( -68.24f );
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.Gain = Convert::FloatTo<GainSuperHighLong>( 160.722f );
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.SensorMaximum = Convert::IntegerTo<TemperatureBipolarShortish>( 135 );
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.SensorMinimum = Convert::IntegerTo<TemperatureBipolarShortish>( -10 );
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.HighLimit = Convert::IntegerTo<TemperatureBipolarShortish>( 65 );

    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressure.SignalType = SignalType::Current;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressure.Input = JetSensorInput::FLEX_4TO20MA;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressure.Offset = Convert::IntegerTo<PressureBipolar>( -2500 );
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressure.Gain = Convert::FloatTo<GainSuperHighLong>( 625000.0f );
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressure.SensorMaximum = Convert::IntegerTo<PressureShort>( 11000 );
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressure.SensorMinimum = Convert::IntegerTo<PressureShort>( 0 );
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressure.HighLimit = Convert::IntegerTo<PressureShort>( 9000 );
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressure.LowLimit = Convert::IntegerTo<PressureShort>( 1000 );

    // Note: Verion 9 and earlier Node Records will show this Parameter as SignalType::SwitchNormallyOpen.
    //       TTLSwitchNormallyLow added As Of SWB-26-7 : HTX52 sensors.
    //       Node record generation handles this re-mapping for older node records.
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilLevel.SignalType = SignalType::TTLSwitchNormallyLow;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilLevel.Input = JetSensorInput::JHPU_LVL;

    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.Input = JetSensorInput::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilPressure.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilPressure.Input = JetSensorInput::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilLevel.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilLevel.Input = JetSensorInput::NotFitted;

    EXPECT_TRUE( JetOilMonitor::ParametersAreSupported( nodeRecordParameters.PropulsionLine.JetOilStatus ) );
}

TEST_F( TestJetOilMonitor, TestParametersAreSupportedMissing )
{
    AVX3::JCUControlNodeRecord::ParametersSection nodeRecordParameters;

    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperatureIsFitted = true;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.Input = JetSensorInput::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressureIsFitted = true;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressure.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressure.Input = JetSensorInput::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilLevelIsFitted = true;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilLevel.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilLevel.Input = JetSensorInput::NotFitted;

    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperatureIsFitted = true;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.Input = JetSensorInput::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilPressureIsFitted = true;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilPressure.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilPressure.Input = JetSensorInput::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilLevelIsFitted = true;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilLevel.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilLevel.Input = JetSensorInput::NotFitted;

    ASSERT_TRUE( JetOilMonitor::ParametersAreSupported( nodeRecordParameters.PropulsionLine.JetOilStatus ) );

    // Test an RNLI-like setup with any single gain/offset/limit/range parameter not set
    // is not supported

    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.SignalType = SignalType::Voltage;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.Input = JetSensorInput::JHPU_TEMP;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.Offset = Convert::FloatTo<TemperatureBipolar>( -68.24f );
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.Gain = Convert::FloatTo<GainSuperHighLong>( 160.722f );
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.SensorMaximum = Convert::IntegerTo<TemperatureBipolarShortish>( 135 );
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.SensorMinimum = Convert::IntegerTo<TemperatureBipolarShortish>( -10 );
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.HighLimit = Convert::IntegerTo<TemperatureBipolarShortish>( 65 );

    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressure.SignalType = SignalType::Current;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressure.Input = JetSensorInput::FLEX_4TO20MA;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressure.Offset = Convert::IntegerTo<PressureBipolar>( -2500 );
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressure.Gain = Convert::FloatTo<GainSuperHighLong>( 625000.0f );
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressure.SensorMaximum = Convert::IntegerTo<PressureShort>( 11000 );
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressure.SensorMinimum = Convert::IntegerTo<PressureShort>( 0 );
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressure.HighLimit = Convert::IntegerTo<PressureShort>( 9000 );
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressure.LowLimit = Convert::IntegerTo<PressureShort>( 1000 );

    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilLevel.SignalType = SignalType::TTLSwitchNormallyLow;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilLevel.Input = JetSensorInput::JHPU_LVL;

    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.Input = JetSensorInput::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilPressure.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilPressure.Input = JetSensorInput::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilLevel.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilLevel.Input = JetSensorInput::NotFitted;

    // So far so good..
    EXPECT_TRUE( JetOilMonitor::ParametersAreSupported( nodeRecordParameters.PropulsionLine.JetOilStatus ) );

    // But changing any single gain/offset/limit/range parameter for a "Fitted" sensor to "NotFitted" is not supported
    // Apart from sensor limits - these may be "NotFitted"
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.Offset = TemperatureBipolar::NotFitted;
    EXPECT_FALSE( JetOilMonitor::ParametersAreSupported( nodeRecordParameters.PropulsionLine.JetOilStatus ) );
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.Offset = Convert::FloatTo<TemperatureBipolar>( -68.24f );

    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.Gain = GainSuperHighLong::NotFitted;
    EXPECT_FALSE( JetOilMonitor::ParametersAreSupported( nodeRecordParameters.PropulsionLine.JetOilStatus ) );
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.Gain = Convert::FloatTo<GainSuperHighLong>( 160.722f );
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.HighLimit = TemperatureBipolarShortish::NotFitted;
    EXPECT_FALSE( JetOilMonitor::ParametersAreSupported( nodeRecordParameters.PropulsionLine.JetOilStatus ) );
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.HighLimit = Convert::IntegerTo<TemperatureBipolarShortish>( 65 );

    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressure.Offset = PressureBipolar::NotFitted;
    EXPECT_FALSE( JetOilMonitor::ParametersAreSupported( nodeRecordParameters.PropulsionLine.JetOilStatus ) );
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressure.Offset = Convert::IntegerTo<PressureBipolar>( -2500 );

    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressure.Gain = GainSuperHighLong::NotFitted;
    EXPECT_FALSE( JetOilMonitor::ParametersAreSupported( nodeRecordParameters.PropulsionLine.JetOilStatus ) );
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressure.Gain = Convert::FloatTo<GainSuperHighLong>( 625000.0f );

    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressure.HighLimit = PressureShort::NotFitted;
    EXPECT_FALSE( JetOilMonitor::ParametersAreSupported( nodeRecordParameters.PropulsionLine.JetOilStatus ) );
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressure.HighLimit = Convert::IntegerTo<PressureShort>( 9000 );

    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressure.LowLimit = PressureShort::NotFitted;
    EXPECT_FALSE( JetOilMonitor::ParametersAreSupported( nodeRecordParameters.PropulsionLine.JetOilStatus ) );
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressure.LowLimit = Convert::IntegerTo<PressureShort>( 1000 );

}

TEST_F( TestJetOilMonitor, TestParametersAreSupported213Like )
{
    AVX3::JCUControlNodeRecord::ParametersSection nodeRecordParameters;

    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperatureIsFitted = true;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.Input = JetSensorInput::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressureIsFitted = true;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressure.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressure.Input = JetSensorInput::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilLevelIsFitted = true;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilLevel.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilLevel.Input = JetSensorInput::NotFitted;

    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperatureIsFitted = true;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.Input = JetSensorInput::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilPressureIsFitted = true;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilPressure.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilPressure.Input = JetSensorInput::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilLevelIsFitted = true;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilLevel.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilLevel.Input = JetSensorInput::NotFitted;

    ASSERT_TRUE( JetOilMonitor::ParametersAreSupported( nodeRecordParameters.PropulsionLine.JetOilStatus ) );

    // Test that the 213-like setup is supported

    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.SignalType = SignalType::Voltage;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.Input = JetSensorInput::JHPU_TEMP;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.Offset = Convert::FloatTo<TemperatureBipolar>( -68.24f );
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.Gain = Convert::FloatTo<GainSuperHighLong>( 160.722f );
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.SensorMaximum = Convert::IntegerTo<TemperatureBipolarShortish>( 135 );
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.SensorMinimum = Convert::IntegerTo<TemperatureBipolarShortish>( -20 );
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.HighLimit = Convert::IntegerTo<TemperatureBipolarShortish>( 65 );

    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressure.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressure.Input = JetSensorInput::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressure.Offset = PressureBipolar::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressure.Gain = GainSuperHighLong::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressure.SensorMaximum = PressureShort::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressure.SensorMinimum = PressureShort::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressure.HighLimit = PressureShort::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressure.LowLimit = PressureShort::NotFitted;

    // Note: Verion 9 and earlier Node Records will show this Parameter as SignalType::SwitchNormallyOpen.
    //       TTLSwitchNormallyLow added As Of SWB-26-7 : HTX52 sensors.
    //       Node record generation handles this re-mapping for older node records.
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilLevel.SignalType = SignalType::TTLSwitchNormallyLow;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilLevel.Input = JetSensorInput::JHPU_LVL;

    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.SignalType = SignalType::ResistanceVeryLow;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.Input = JetSensorInput::FLEX_RES;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.Offset = Convert::FloatTo<TemperatureBipolar>( -259.74f );
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.Gain = Convert::FloatTo<GainSuperHighLong>( 2.597f );
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.SensorMaximum = Convert::IntegerTo<TemperatureBipolarShortish>( 150 );
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.SensorMinimum = Convert::IntegerTo<TemperatureBipolarShortish>( -20 );
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.HighLimit = Convert::IntegerTo<TemperatureBipolarShortish>( 90 );

    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilPressure.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilPressure.Input = JetSensorInput::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilLevel.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilLevel.Input = JetSensorInput::NotFitted;

    EXPECT_TRUE( JetOilMonitor::ParametersAreSupported( nodeRecordParameters.PropulsionLine.JetOilStatus ) );
}

TEST_F( TestJetOilMonitor, TestParametersAreSupported521Like )
{
    AVX3::JCUControlNodeRecord::ParametersSection nodeRecordParameters;

    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperatureIsFitted = true;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.Input = JetSensorInput::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressureIsFitted = true;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressure.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressure.Input = JetSensorInput::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilLevelIsFitted = true;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilLevel.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilLevel.Input = JetSensorInput::NotFitted;

    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperatureIsFitted = true;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.Input = JetSensorInput::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilPressureIsFitted = true;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilPressure.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilPressure.Input = JetSensorInput::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilLevelIsFitted = true;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilLevel.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilLevel.Input = JetSensorInput::NotFitted;

    ASSERT_TRUE( JetOilMonitor::ParametersAreSupported( nodeRecordParameters.PropulsionLine.JetOilStatus ) );

    // Test that the 512-like setup is supported

    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.SignalType = SignalType::ResistanceVeryLow;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.Input = JetSensorInput::FLEX_RES;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.Offset = Convert::FloatTo<TemperatureBipolar>( -259.74f );
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.Gain = Convert::FloatTo<GainSuperHighLong>( 2.597f );
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.SensorMaximum = Convert::IntegerTo<TemperatureBipolarShortish>( 135 );
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.SensorMinimum = Convert::IntegerTo<TemperatureBipolarShortish>( -10 );
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.HighLimit = Convert::IntegerTo<TemperatureBipolarShortish>( 90 );

    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressure.SignalType = SignalType::Current;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressure.Input = JetSensorInput::FLEX_4TO20MA;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressure.Offset = Convert::IntegerTo<PressureBipolar>( -2500 );
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressure.Gain = Convert::IntegerTo<GainSuperHighLong>( 625000 );
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressure.SensorMaximum = Convert::IntegerTo<PressureShort>( 11000 );
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressure.SensorMinimum = Convert::IntegerTo<PressureShort>( 0 );
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressure.HighLimit = Convert::IntegerTo<PressureShort>( 9000 );
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressure.LowLimit = Convert::IntegerTo<PressureShort>( 1000 );

    // Note: Verion 9 and earlier Node Records will show this Parameter as SignalType::SwitchNormallyOpen.
    //       TTLSwitchNormallyLow added As Of SWB-26-7 : HTX52 sensors.
    //       Node record generation handles this re-mapping for older node records.
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilLevel.SignalType = SignalType::TTLSwitchNormallyLow;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilLevel.Input = JetSensorInput::JHPU_LVL;

    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.SignalType = SignalType::SwitchNormallyClosed;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.Input = JetSensorInput::JHPU_TEMP;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilPressure.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilPressure.Input = JetSensorInput::NotFitted;
    // Honeywell Opto on BRNG_LVL
    // Note: Verion 9 and earlier Node Records will show this Parameter as SignalType::SwitchNormallyOpen.
    //       TTLSwitchNormallyLow added As Of SWB-26-7 : HTX52 sensors.
    //       Node record generation handles this re-mapping for older node records.
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilLevel.SignalType = SignalType::TTLSwitchNormallyLow;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilLevel.Input = JetSensorInput::BRNG_LVL;

    EXPECT_TRUE( JetOilMonitor::ParametersAreSupported( nodeRecordParameters.PropulsionLine.JetOilStatus ) );
}

TEST_F( TestJetOilMonitor, TestConflictingParameters )
{
    AVX3::JCUControlNodeRecord::ParametersSection nodeRecordParameters;

    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperatureIsFitted = true;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.Input = JetSensorInput::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressureIsFitted = true;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressure.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressure.Input = JetSensorInput::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilLevelIsFitted = true;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilLevel.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilLevel.Input = JetSensorInput::NotFitted;

    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperatureIsFitted = true;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.Input = JetSensorInput::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilPressureIsFitted = true;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilPressure.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilPressure.Input = JetSensorInput::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilLevelIsFitted = true;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilLevel.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilLevel.Input = JetSensorInput::NotFitted;

    ASSERT_TRUE( JetOilMonitor::ParametersAreSupported( nodeRecordParameters.PropulsionLine.JetOilStatus ) );

    // Test configurations where invalid combinations of SignalType and Inpu are selected

    // Hydraulic Oil Temperature Volatge - only valid input is JHPU_TEMP
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.SignalType = SignalType::Voltage;

    // Get it configured OK first
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.Input = JetSensorInput::JHPU_TEMP;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.Offset = Convert::FloatTo<TemperatureBipolar>( -259.74f );
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.Gain = Convert::FloatTo<GainSuperHighLong>( 2.597f );
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.SensorMaximum = Convert::IntegerTo<TemperatureBipolarShortish>( 135 );
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.SensorMinimum = Convert::IntegerTo<TemperatureBipolarShortish>( -10 );
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.HighLimit = Convert::IntegerTo<TemperatureBipolarShortish>( 90 );
    EXPECT_TRUE( JetOilMonitor::ParametersAreSupported( nodeRecordParameters.PropulsionLine.JetOilStatus ) );

    // Any other value for the Input is invalid (including NotFitted, because we specified a SignalType)
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.Input = JetSensorInput::NotFitted;
    EXPECT_FALSE( JetOilMonitor::ParametersAreSupported( nodeRecordParameters.PropulsionLine.JetOilStatus ) );

    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.Input = JetSensorInput::JHPU_LVL;
    EXPECT_FALSE( JetOilMonitor::ParametersAreSupported( nodeRecordParameters.PropulsionLine.JetOilStatus ) );
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.Input = JetSensorInput::BRNG_LVL;
    EXPECT_FALSE( JetOilMonitor::ParametersAreSupported( nodeRecordParameters.PropulsionLine.JetOilStatus ) );
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.Input = JetSensorInput::FLEX_4TO20MA;
    EXPECT_FALSE( JetOilMonitor::ParametersAreSupported( nodeRecordParameters.PropulsionLine.JetOilStatus ) );
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.Input = JetSensorInput::FLEX_RES;
    EXPECT_FALSE( JetOilMonitor::ParametersAreSupported( nodeRecordParameters.PropulsionLine.JetOilStatus ) );
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.Input = JetSensorInput::RPM_PRSR;
    EXPECT_FALSE( JetOilMonitor::ParametersAreSupported( nodeRecordParameters.PropulsionLine.JetOilStatus ) );
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.Input = JetSensorInput::STR;
    EXPECT_FALSE( JetOilMonitor::ParametersAreSupported( nodeRecordParameters.PropulsionLine.JetOilStatus ) );
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.Input = JetSensorInput::REV;
    EXPECT_FALSE( JetOilMonitor::ParametersAreSupported( nodeRecordParameters.PropulsionLine.JetOilStatus ) );
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.Input = JetSensorInput::Invalid;
    EXPECT_FALSE( JetOilMonitor::ParametersAreSupported( nodeRecordParameters.PropulsionLine.JetOilStatus ) );

    // Make ok again
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.Input = JetSensorInput::NotFitted;
    EXPECT_TRUE( JetOilMonitor::ParametersAreSupported( nodeRecordParameters.PropulsionLine.JetOilStatus ) );

    // Bearing Oil Temperature Volatge - only valid input is JHPU_TEMP

    // Get it configured OK first
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.SignalType = SignalType::Voltage;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.Input = JetSensorInput::JHPU_TEMP;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.Offset = Convert::FloatTo<TemperatureBipolar>( -259.74f );
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.Gain = Convert::FloatTo<GainSuperHighLong>( 2.597f );
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.SensorMaximum = TemperatureBipolarShortish::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.SensorMinimum = TemperatureBipolarShortish::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.HighLimit = Convert::IntegerTo<TemperatureBipolarShortish>( 90 );
    EXPECT_TRUE( JetOilMonitor::ParametersAreSupported( nodeRecordParameters.PropulsionLine.JetOilStatus ) );

    // Any other value for the Input is invalid (including NotFitted, because we specified a SignalType)
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.Input = JetSensorInput::NotFitted;
    EXPECT_FALSE( JetOilMonitor::ParametersAreSupported( nodeRecordParameters.PropulsionLine.JetOilStatus ) );

    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.Input = JetSensorInput::JHPU_LVL;
    EXPECT_FALSE( JetOilMonitor::ParametersAreSupported( nodeRecordParameters.PropulsionLine.JetOilStatus ) );
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.Input = JetSensorInput::BRNG_LVL;
    EXPECT_FALSE( JetOilMonitor::ParametersAreSupported( nodeRecordParameters.PropulsionLine.JetOilStatus ) );
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.Input = JetSensorInput::FLEX_4TO20MA;
    EXPECT_FALSE( JetOilMonitor::ParametersAreSupported( nodeRecordParameters.PropulsionLine.JetOilStatus ) );
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.Input = JetSensorInput::FLEX_RES;
    EXPECT_FALSE( JetOilMonitor::ParametersAreSupported( nodeRecordParameters.PropulsionLine.JetOilStatus ) );
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.Input = JetSensorInput::RPM_PRSR;
    EXPECT_FALSE( JetOilMonitor::ParametersAreSupported( nodeRecordParameters.PropulsionLine.JetOilStatus ) );
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.Input = JetSensorInput::STR;
    EXPECT_FALSE( JetOilMonitor::ParametersAreSupported( nodeRecordParameters.PropulsionLine.JetOilStatus ) );
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.Input = JetSensorInput::REV;
    EXPECT_FALSE( JetOilMonitor::ParametersAreSupported( nodeRecordParameters.PropulsionLine.JetOilStatus ) );
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.Input = JetSensorInput::Invalid;
    EXPECT_FALSE( JetOilMonitor::ParametersAreSupported( nodeRecordParameters.PropulsionLine.JetOilStatus ) );

    // PENDING - Test all the other invalid combinations
}

TEST_F( TestJetOilMonitor, TestParametersAreSupported651Like )
{
    AVX3::JCUControlNodeRecord::ParametersSection nodeRecordParameters;

    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperatureIsFitted = true;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.Input = JetSensorInput::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressureIsFitted = true;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressure.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressure.Input = JetSensorInput::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilLevelIsFitted = true;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilLevel.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilLevel.Input = JetSensorInput::NotFitted;

    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperatureIsFitted = true;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.Input = JetSensorInput::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilPressureIsFitted = true;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilPressure.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilPressure.Input = JetSensorInput::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilLevelIsFitted = true;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilLevel.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilLevel.Input = JetSensorInput::NotFitted;

    ASSERT_TRUE( JetOilMonitor::ParametersAreSupported( nodeRecordParameters.PropulsionLine.JetOilStatus ) );

    // Test that the 651-like setup is supported

    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.SignalType = SignalType::Voltage;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.Input = JetSensorInput::JHPU_TEMP;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.Offset = Convert::FloatTo<TemperatureBipolar>( -259.74f );
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.Gain = Convert::FloatTo<GainSuperHighLong>( 2.597f );
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.SensorMaximum = Convert::IntegerTo<TemperatureBipolarShortish>( 135 );
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.SensorMinimum = Convert::IntegerTo<TemperatureBipolarShortish>( -10 );
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.HighLimit = Convert::IntegerTo<TemperatureBipolarShortish>( 90 );

    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressure.SignalType = SignalType::Current;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressure.Input = JetSensorInput::FLEX_4TO20MA;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressure.Offset = Convert::IntegerTo<PressureBipolar>( -6250 );
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressure.Gain = Convert::IntegerTo<GainSuperHighLong>( 1562500 );
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressure.SensorMaximum = Convert::IntegerTo<PressureShort>( 25000 );
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressure.SensorMinimum = Convert::IntegerTo<PressureShort>( 0 );
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressure.HighLimit = Convert::IntegerTo<PressureShort>( 9000 );
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressure.LowLimit = Convert::IntegerTo<PressureShort>( 1000 );

    // Note: Verion 9 and earlier Node Records will show this Parameter as SignalType::SwitchNormallyOpen.
    //       TTLSwitchNormallyLow added As Of SWB-26-7 : HTX52 sensors.
    //       Node record generation handles this re-mapping for older node records.
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilLevel.SignalType = SignalType::TTLSwitchNormallyLow;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilLevel.Input = JetSensorInput::JHPU_LVL;

    // IFMEfectorPT100:
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.SignalType = SignalType::ResistanceVeryLow;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.Input = JetSensorInput::FLEX_RES;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.HighLimit = TemperatureBipolarShortish::FromConstant( 80.0 );
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.SensorMinimum = TemperatureBipolarShortish::FromConstant( -50.0 );
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.SensorMaximum = TemperatureBipolarShortish::FromConstant( 150.0 );
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.Gain = GainSuperHighLong::FromConstant( 2.597 );
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.Offset = TemperatureBipolar::FromConstant( -259.74 );

    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilPressure.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilPressure.Input = JetSensorInput::NotFitted;

    // Note: Verion 9 and earlier Node Records will show this Parameter as SignalType::SwitchNormallyOpen.
    //       TTLSwitchNormallyLow added As Of SWB-26-7 : HTX52 sensors.
    //       Node record generation handles this re-mapping for older node records.
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilLevel.SignalType = SignalType::TTLSwitchNormallyLow;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilLevel.Input = JetSensorInput::BRNG_LVL;

    EXPECT_TRUE( JetOilMonitor::ParametersAreSupported( nodeRecordParameters.PropulsionLine.JetOilStatus ) );
}

TEST_F( TestJetOilMonitor, TestConflictingInputsBearingTemperature )
{
    AVX3::JCUControlNodeRecord::ParametersSection nodeRecordParameters;

    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperatureIsFitted = true;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.Input = JetSensorInput::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressureIsFitted = true;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressure.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressure.Input = JetSensorInput::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilLevelIsFitted = true;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilLevel.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilLevel.Input = JetSensorInput::NotFitted;

    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperatureIsFitted = true;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.Input = JetSensorInput::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilPressureIsFitted = true;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilPressure.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilPressure.Input = JetSensorInput::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilLevelIsFitted = true;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilLevel.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilLevel.Input = JetSensorInput::NotFitted;

    ASSERT_TRUE( JetOilMonitor::ParametersAreSupported( nodeRecordParameters.PropulsionLine.JetOilStatus ) );

    // Test configurations where two sensors are configured on the same input

    // LM60 on JHPU_TEMP
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.SignalType = SignalType::Voltage;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.Input = JetSensorInput::JHPU_TEMP;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.Offset = Convert::FloatTo<TemperatureBipolar>( -259.74f );
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.Gain = Convert::FloatTo<GainSuperHighLong>( 2.597f );
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.SensorMaximum = Convert::IntegerTo<TemperatureBipolarShortish>( 135 );
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.SensorMinimum = Convert::IntegerTo<TemperatureBipolarShortish>( -10 );
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.HighLimit = Convert::IntegerTo<TemperatureBipolarShortish>( 90 );

    EXPECT_TRUE( JetOilMonitor::ParametersAreSupported( nodeRecordParameters.PropulsionLine.JetOilStatus ) );

    // Configure the bearing oil temperature as an LM60 on JHPU_TEMP
    // Not allowed because the Hydraulic Oil Temperature sensor is already using this input
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.SignalType = SignalType::Voltage;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.Input = JetSensorInput::JHPU_TEMP;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.Offset = Convert::FloatTo<TemperatureBipolar>( -259.74f );
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.Gain = Convert::FloatTo<GainSuperHighLong>( 2.597f );
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.SensorMaximum = TemperatureBipolarShortish::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.SensorMinimum = TemperatureBipolarShortish::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.HighLimit = Convert::IntegerTo<TemperatureBipolarShortish>( 90 );

    EXPECT_FALSE( JetOilMonitor::ParametersAreSupported( nodeRecordParameters.PropulsionLine.JetOilStatus ) );

    // Make it ok again
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.Input = JetSensorInput::NotFitted;
    EXPECT_TRUE( JetOilMonitor::ParametersAreSupported( nodeRecordParameters.PropulsionLine.JetOilStatus ) );

    // Also can't be switch type inputs as they also use JHPU_TEMP
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.SignalType = SignalType::SwitchNormallyOpen;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.Input = JetSensorInput::JHPU_TEMP;
    EXPECT_FALSE( JetOilMonitor::ParametersAreSupported( nodeRecordParameters.PropulsionLine.JetOilStatus ) );

    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.SignalType = SignalType::SwitchNormallyClosed;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.Input = JetSensorInput::JHPU_TEMP;
    EXPECT_FALSE( JetOilMonitor::ParametersAreSupported( nodeRecordParameters.PropulsionLine.JetOilStatus ) );

    // Make it ok again
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.Input = JetSensorInput::NotFitted;
    EXPECT_TRUE( JetOilMonitor::ParametersAreSupported( nodeRecordParameters.PropulsionLine.JetOilStatus ) );

    // Two temperature sensors on FLEX_RES is also verboten
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.SignalType = SignalType::ResistanceVeryLow;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.Input = JetSensorInput::FLEX_RES;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.SignalType = SignalType::ResistanceVeryLow;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.Input = JetSensorInput::FLEX_RES;
    EXPECT_FALSE( JetOilMonitor::ParametersAreSupported( nodeRecordParameters.PropulsionLine.JetOilStatus ) );

    // Should be OK
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.Input = JetSensorInput::NotFitted;
    EXPECT_TRUE( JetOilMonitor::ParametersAreSupported( nodeRecordParameters.PropulsionLine.JetOilStatus ) );
}


TEST_F( TestJetOilMonitor, TestConflictingInputsBearingOilPressure )
{
    AVX3::JCUControlNodeRecord::ParametersSection nodeRecordParameters;

    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperatureIsFitted = true;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.Input = JetSensorInput::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressureIsFitted = true;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressure.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressure.Input = JetSensorInput::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilLevelIsFitted = true;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilLevel.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilLevel.Input = JetSensorInput::NotFitted;

    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperatureIsFitted = true;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.Input = JetSensorInput::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilPressureIsFitted = true;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilPressure.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilPressure.Input = JetSensorInput::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilLevelIsFitted = true;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilLevel.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilLevel.Input = JetSensorInput::NotFitted;

    ASSERT_TRUE( JetOilMonitor::ParametersAreSupported( nodeRecordParameters.PropulsionLine.JetOilStatus ) );

    // Bearing Oil Pressure sensor using BRNG_LVL
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilPressure.SignalType = SignalType::SwitchNormallyClosed;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilPressure.Input = JetSensorInput::BRNG_LVL;
    EXPECT_TRUE( JetOilMonitor::ParametersAreSupported( nodeRecordParameters.PropulsionLine.JetOilStatus ) );

    // Not OK if the Bearing Level is also using this input
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilLevel.SignalType = SignalType::SwitchNormallyOpen;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilLevel.Input = JetSensorInput::BRNG_LVL;
    EXPECT_FALSE( JetOilMonitor::ParametersAreSupported( nodeRecordParameters.PropulsionLine.JetOilStatus ) );
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilLevel.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilLevel.Input = JetSensorInput::NotFitted;
    EXPECT_TRUE( JetOilMonitor::ParametersAreSupported( nodeRecordParameters.PropulsionLine.JetOilStatus ) );

    // Bearing Oil Pressure sensor using JHPU_LVL
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilPressure.SignalType = SignalType::SwitchNormallyClosed;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilPressure.Input = JetSensorInput::JHPU_LVL;
    EXPECT_TRUE( JetOilMonitor::ParametersAreSupported( nodeRecordParameters.PropulsionLine.JetOilStatus ) );

    // Not OK if the Hydraulic Oil Level is also using this input
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilLevel.SignalType = SignalType::SwitchNormallyClosed;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilLevel.Input = JetSensorInput::JHPU_LVL;
    EXPECT_FALSE( JetOilMonitor::ParametersAreSupported( nodeRecordParameters.PropulsionLine.JetOilStatus ) );
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilLevel.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilLevel.Input = JetSensorInput::NotFitted;
    EXPECT_TRUE( JetOilMonitor::ParametersAreSupported( nodeRecordParameters.PropulsionLine.JetOilStatus ) );

    // Bearing Oil Pressure sensor using JHPU_TEMP
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilPressure.SignalType = SignalType::SwitchNormallyClosed;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilPressure.Input = JetSensorInput::JHPU_TEMP;
    EXPECT_TRUE( JetOilMonitor::ParametersAreSupported( nodeRecordParameters.PropulsionLine.JetOilStatus ) );

    // Not OK if the Hydraulic Oil Temperature is also using this input
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.SignalType = SignalType::Voltage;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.Input = JetSensorInput::JHPU_TEMP;
    EXPECT_FALSE( JetOilMonitor::ParametersAreSupported( nodeRecordParameters.PropulsionLine.JetOilStatus ) );
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.Input = JetSensorInput::NotFitted;
    EXPECT_TRUE( JetOilMonitor::ParametersAreSupported( nodeRecordParameters.PropulsionLine.JetOilStatus ) );

    // Not OK if the Bearing Oil Temperature is also using this input
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.SignalType = SignalType::Voltage;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.Input = JetSensorInput::JHPU_TEMP;
    EXPECT_FALSE( JetOilMonitor::ParametersAreSupported( nodeRecordParameters.PropulsionLine.JetOilStatus ) );
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.Input = JetSensorInput::NotFitted;
    EXPECT_TRUE( JetOilMonitor::ParametersAreSupported( nodeRecordParameters.PropulsionLine.JetOilStatus ) );
}

TEST_F( TestJetOilMonitor, TestConflictingInputsBearingOilLevel )
{
    AVX3::JCUControlNodeRecord::ParametersSection nodeRecordParameters;

    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperatureIsFitted = true;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilTemperature.Input = JetSensorInput::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressureIsFitted = true;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressure.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilPressure.Input = JetSensorInput::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilLevelIsFitted = true;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilLevel.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.HydraulicOilLevel.Input = JetSensorInput::NotFitted;

    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperatureIsFitted = true;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.Input = JetSensorInput::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilPressureIsFitted = true;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilPressure.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilPressure.Input = JetSensorInput::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilLevelIsFitted = true;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilLevel.SignalType = SignalType::NotFitted;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilLevel.Input = JetSensorInput::NotFitted;

    ASSERT_TRUE( JetOilMonitor::ParametersAreSupported( nodeRecordParameters.PropulsionLine.JetOilStatus ) );

    // Bearing Oil Level sensor using BRNG_LVL
    // Note: Verion 9 and earlier Node Records will show this Parameter as SignalType::SwitchNormallyOpen.
    //       TTLSwitchNormallyLow added As Of SWB-26-7 : HTX52 sensors.
    //       Node record generation handles this re-mapping for older node records.
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilLevel.SignalType = SignalType::TTLSwitchNormallyLow;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilLevel.Input = JetSensorInput::BRNG_LVL;
    EXPECT_TRUE( JetOilMonitor::ParametersAreSupported( nodeRecordParameters.PropulsionLine.JetOilStatus ) );

    // Not OK if the bearing oil pressure is also using this input
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilPressure.SignalType = SignalType::SwitchNormallyClosed;
    nodeRecordParameters.PropulsionLine.JetOilStatus.BearingOilTemperature.Input = JetSensorInput::BRNG_LVL;
    EXPECT_FALSE( JetOilMonitor::ParametersAreSupported( nodeRecordParameters.PropulsionLine.JetOilStatus ) );
}


TEST_F( TestJetOilMonitor, TestTicket7403HighOilPressureAlarmOnClutchIn )
{
    // Interesting read if you wonder what's going on here:
    // http://hamctl/trac/ticket/7403

    Set651CertifiedLikeParameters();
    ASSERT_TRUE( JetOilMonitor::ParametersAreSupported( MockVariables::nodeRecordParameters.PropulsionLine.JetOilStatus ) );
    JetOilMonitor::HandleNewParametersLoaded();

    // WHEN1: Sensor reads out-of-range current for just under the fault set debounce time
    // THEN1: No faults are set
    MockVariables::ADCFieldFLEX_4TO20MA = (int32_t)( 3.3 / 3.3 * ADCDriver::BaseFSD );
    TickTock( 4.95f );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilPressureIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilPressureSensorIsOK() );
    EXPECT_FALSE( JetOilMonitor::HydraulicOilPressureIsTooHigh() );
    EXPECT_FALSE( JetOilMonitor::HydraulicOilPressureIsTooLow() );

    // WHEN2: Oil pressure spike on clutch in
    // THEN2: High oil pressure fault is set with high oil pressure for a short time
    SetHydraulicOilPressure( 15000.0f );
    TickTock( 0.2f );
    EXPECT_FALSE( JetOilMonitor::HydraulicOilPressureIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilPressureSensorIsOK() );
    EXPECT_TRUE( JetOilMonitor::HydraulicOilPressureIsTooHigh() );
    EXPECT_FALSE( JetOilMonitor::HydraulicOilPressureIsTooLow() );
}