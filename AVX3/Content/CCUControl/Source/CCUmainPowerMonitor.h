/// Monitors power supplies on the CCUmain.
///

#pragma once

#include "PowerMonitor.h"
#include "MonitoredReading.h"

#include "AVX3Types/Types.h"
#include "HamRTime/ErrorNo.h"
#include "HamRTime/Diagnostics/LevelDiagnostic.h"


namespace AVX3
{
    class CCUmainPowerMonitor
    {
    public:

        static void Init();

        /// Handle when new Parameters are Loaded
        ///
        /// @attribute Handler(NewParametersLoaded, Function)
        ///
        static void HandleNewParametersLoaded();

        /// Is the monitored power OK? If readIfInvalid is true, if the value of the monitoring variable
        /// is invalid (NotFitted or Error), will attempt to update it before checking.
        ///
        /// Discrete::On = OK
        /// Discrete::Off = Not OK
        /// Discrete::NotFitted = Unknown (should never happen for VCUmain)
        /// Discrete::Error = An error occurred while reading.
        ///
        static HamJet::Types::HJTypes::Discrete PowerInAVOK( bool blockingReadIfInvalid = false );
        static HamJet::Types::HJTypes::Discrete PowerInBVOK( bool blockingReadIfInvalid = false );
        static HamJet::Types::HJTypes::Discrete PowerStationA48VOK();
        static HamJet::Types::HJTypes::Discrete PowerStationB48VOK();
        static HamJet::Types::HJTypes::Discrete Power24VOK();
        static HamJet::Types::HJTypes::Discrete Power13V2OK();
        static HamJet::Types::HJTypes::Discrete Power5VOK();
        static HamJet::Types::HJTypes::Discrete Power5VJOK();
        static HamJet::Types::HJTypes::Discrete Power3V3OK();
        static HamJet::Types::HJTypes::Discrete Power3V3EGOK();
        static HamJet::Types::HJTypes::Discrete Power3V3JOK();
        static HamJet::Types::HJTypes::Discrete PowerSensorAOK();
        static HamJet::Types::HJTypes::Discrete PowerSensorBOK();
        static HamJet::Types::HJTypes::Discrete PowerSensorCOK();
        static HamJet::Types::HJTypes::Discrete PowerSensorDOK();
        static HamJet::Types::HJTypes::Discrete PowerPositionOK();
        static HamJet::Types::HJTypes::Discrete PowerSteering9VOK();
        static HamJet::Types::HJTypes::Discrete PowerReverse9VOK();
        static HamJet::Types::HJTypes::Discrete PowerGearboxInputDrive3V8OK();
        static HamJet::Types::HJTypes::Discrete PowerGearboxInputNeutral3V8OK();
        static HamJet::Types::HJTypes::Discrete PowerGearboxInputBackflush3V8OK();
        static HamJet::Types::HJTypes::Discrete PowerPrimaryThrottleRefOK();
        static HamJet::Types::HJTypes::Discrete PowerSecondaryThrottleRefOK();

        // Accessors for the level diagnostics
        static HamJet::RTE::Diagnostics::LevelDiagnostic& PowerInAVDiagnostic() { return _pwrInAVDiagnostic; }
        static HamJet::RTE::Diagnostics::LevelDiagnostic& PowerInBVDiagnostic() { return _pwrInBVDiagnostic; }
        static HamJet::RTE::Diagnostics::LevelDiagnostic& PowerStationA48VDiagnostic() { return _stationA48VDiagnostic; }
        static HamJet::RTE::Diagnostics::LevelDiagnostic& PowerStationB48VDiagnostic() { return _stationB48VDiagnostic; }
        static HamJet::RTE::Diagnostics::LevelDiagnostic& Power24VDiagnostic() { return _24VDiagnostic; }
        static HamJet::RTE::Diagnostics::LevelDiagnostic& Power5VDiagnostic() { return _5VDiagnostic; };
        static HamJet::RTE::Diagnostics::LevelDiagnostic& Power3V3Diagnostic() { return _3V3Diagnostic; };
        static HamJet::RTE::Diagnostics::LevelDiagnostic& PowerSensorADiagnostic() { return _sensorPowerADiagnostic; };
        static HamJet::RTE::Diagnostics::LevelDiagnostic& PowerSensorBDiagnostic() { return _sensorPowerBDiagnostic; };
        static HamJet::RTE::Diagnostics::LevelDiagnostic& PowerSensorCDiagnostic() { return _sensorPowerCDiagnostic; };
        static HamJet::RTE::Diagnostics::LevelDiagnostic& PowerSensorDDiagnostic() { return _sensorPowerDDiagnostic; };
        static HamJet::RTE::Diagnostics::LevelDiagnostic& PowerPositionDiagnostic() { return _positionPowerDiagnostic; };
        static HamJet::RTE::Diagnostics::LevelDiagnostic& PowerSteering9VDiagnostic() { return _powerSteering9VDiagnostic; };
        static HamJet::RTE::Diagnostics::LevelDiagnostic& PowerReverse9VDiagnostic() { return _powerReverse9VDiagnostic; };

        static HamJet::RTE::Diagnostics::LevelDiagnostic& PowerGearboxInputDrive3V8Diagnostic() { return _gbPower3V8InputDriveDiagnostic; }
        static HamJet::RTE::Diagnostics::LevelDiagnostic& PowerGearboxInputNeutral3V8Diagnostic() { return _gbPower3V8InputNeutralDiagnostic; }
        static HamJet::RTE::Diagnostics::LevelDiagnostic& PowerGearboxInputBackflush3V8Diagnostic() { return _gbPower3V8InputBackflushDiagnostic; }

        static HamJet::RTE::Diagnostics::LevelDiagnostic& PowerPrimaryThrottleRefDiagnostic() { return _pwrPrimaryThrottleRefDiagnostic; }
        static HamJet::RTE::Diagnostics::LevelDiagnostic& PowerSecondaryThrottleRefDiagnostic() { return _pwrSecondaryThrottleRefDiagnostic; }

        // Raw voltage values. Will be set to Voltage::NotFitted if the node
        // didn't have control of the Mux last time it polled this channel.
        static HamJet::Types::HJTypes::Voltage PowerInAV( bool readIfInvalid = false, bool readNow = false );
        static HamJet::Types::HJTypes::Voltage PowerInBV( bool readIfInvalid = false, bool readNow = false );


        /// PENDING: NCF: Just made up the tick time
        /// On each poll will read just ONE monitoring input, cycling through a list.
        ///
        /// @attribute Handler(CommandTick, 100)
        ///
        static void Poll();

        /// PENDING: NCF: Just made up the tick time
        ///
        /// @attribute Handler(MainTick, 1000)
        ///
        static void PollMainTickADCs();

        static ErrorNo Status;

    private:

        // Enable/Disable Trace message output
        static const bool _Trace = false;

        /// Indicate, to any handlers, that the "PowerIn" values have been updated
        ///
        /// @attribute Trigger(PowerInValuesUpdated, Function)
        ///
        static void PowerInValuesUpdated( bool updateNow );

        // Limits for detecting low and high voltage faults
        static constexpr auto _PwrIn24VLowLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 18.0f );
        static constexpr auto _PwrIn24VHighLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 36.0f );
        static constexpr auto _PwrIn12VLowLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 9.0f );
        static constexpr auto _PwrIn12VHighLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 18.0f );
        static constexpr auto _24VLowLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 18.0f );
        static constexpr auto _24VHighLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 36.0f );
        static constexpr auto _5VLowLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 4.6f );
        static constexpr auto _5VHighLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 5.5f );
        static constexpr auto _3V3LowLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 3.0f );
        static constexpr auto _3V3HighLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 3.6f );

        static constexpr auto _Sensor5VLowLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 4.5f );
        static constexpr auto _Sensor5VHighLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 5.5f );
        static constexpr auto _Sensor12VLowLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 11.0f );
        static constexpr auto _Sensor12VHighLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 13.5f );
        static constexpr auto _Position5VLowLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 4.75f );
        static constexpr auto _Position5VHighLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 5.25f );
        static constexpr auto _Position12VLowLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 11.0f );
        static constexpr auto _Position12VHighLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 13.5f );

        static constexpr auto _Station48VLowLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 46.0f );
        static constexpr auto _Station48VHighLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 54.0f );

        static constexpr auto _PowerSolenoid9VLowLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 8.0f );
        static constexpr auto _PowerSolenoid9VHighLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 10.5f );

        static constexpr auto _GBPower3V8InputDriveLowLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 3.3f );
        static constexpr auto _GBPower3V8InputDriveHighLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 4.2f );
        static constexpr auto _GBPower3V8InputNeutralLowLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 3.3f );
        static constexpr auto _GBPower3V8InputNeutralHighLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 4.2f );
        static constexpr auto _GBPower3V8InputBackflushLowLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 3.3f );
        static constexpr auto _GBPower3V8InputBackflushHighLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 4.2f );

        static constexpr auto _13V2LowLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 12.0f );
        static constexpr auto _13V2HighLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 15.0f );
        static constexpr auto _5VJLowLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 4.5f );
        static constexpr auto _5VJHighLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 5.5f );
        static constexpr auto _3V3EGLowLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 3.0f );
        static constexpr auto _3V3EGHighLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 3.6f );
        static constexpr auto _3V3JLowLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 3.0f );
        static constexpr auto _3V3JHighLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 3.6f );

        static constexpr auto _ThrottleRefLowLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 3.9f );
        static constexpr auto _ThrottleRefHighLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 4.2f );



        /// Private constructor as this is a static class
        CCUmainPowerMonitor() = delete;

        static void ReadPwrInAV( bool blocking = false );
        static void ReadPwrInBV( bool blocking = false );
        static void ReadStationA48V();
        static void ReadStationB48V();
        static void Read24V();
        static void Read13V2();
        static void Read5V();
        static void Read5VJ();
        static void Read3V3();
        static void Read3V3EG();
        static void Read3V3J();
        static void ReadSensorPowerA();
        static void ReadSensorPowerB();
        static void ReadSensorPowerC();
        static void ReadSensorPowerD();
        static void ReadPositionPower();
        static void ReadSteering9VPower();
        static void ReadReverse9VPower();
        static void ReadGBPower3V8InputDrive();
        static void ReadGBPower3V8InputNeutral();
        static void ReadGBPower3V8InputBackflush();
        static void ReadPowerPrimaryThrottleRef();
        static void ReadPowerSecondaryThrottleRef();

        // Callback functions for asynchronous reads
        static void UpdatePwrInAV( bool success, int32_t reading );
        static void UpdatePwrInBV( bool success, int32_t reading );
        static void UpdateStationA48V( bool success, int32_t reading );
        static void UpdateStationB48V( bool success, int32_t reading );
        static void UpdateGBPower3V8InputDrive( bool success, int32_t reading );
        static void UpdateGBPower3V8InputNeutral( bool success, int32_t reading );
        static void UpdateGBPower3V8InputBackflush( bool success, int32_t reading );

        static VoltageReading _pwrInAV;
        static VoltageReading _pwrInBV;
        static VoltageReading _stationA48V;
        static VoltageReading _stationB48V;
        static VoltageReading _24V;
        static VoltageReading _13V2;
        static VoltageReading _5V;
        static VoltageReading _5VJ;
        static VoltageReading _3V3;
        static VoltageReading _3V3EG;
        static VoltageReading _3V3J;
        static VoltageReading _sensorPowerA;
        static VoltageReading _sensorPowerB;
        static VoltageReading _sensorPowerC;
        static VoltageReading _sensorPowerD;
        static VoltageReading _positionPower;
        static VoltageReading _steering9VPower;
        static VoltageReading _reverse9VPower;
        static VoltageReading _gbPower3V8InputDrive;
        static VoltageReading _gbPower3V8InputNeutral;
        static VoltageReading _gbPower3V8InputBackflush;

        static VoltageReading _pwrPrimaryThrottleRef;
        static VoltageReading _pwrSecondaryThrottleRef;

        // Level diagnostics
        static HamJet::RTE::Diagnostics::LevelDiagnostic _pwrInAVDiagnostic;
        static HamJet::RTE::Diagnostics::LevelDiagnostic _pwrInBVDiagnostic;
        static HamJet::RTE::Diagnostics::LevelDiagnostic _stationA48VDiagnostic;
        static HamJet::RTE::Diagnostics::LevelDiagnostic _stationB48VDiagnostic;
        static HamJet::RTE::Diagnostics::LevelDiagnostic _24VDiagnostic;
        static HamJet::RTE::Diagnostics::LevelDiagnostic _13V2Diagnostic;
        static HamJet::RTE::Diagnostics::LevelDiagnostic _5VDiagnostic;
        static HamJet::RTE::Diagnostics::LevelDiagnostic _5VJDiagnostic;
        static HamJet::RTE::Diagnostics::LevelDiagnostic _3V3Diagnostic;
        static HamJet::RTE::Diagnostics::LevelDiagnostic _3V3EGDiagnostic;
        static HamJet::RTE::Diagnostics::LevelDiagnostic _3V3JDiagnostic;
        static HamJet::RTE::Diagnostics::LevelDiagnostic _sensorPowerADiagnostic;
        static HamJet::RTE::Diagnostics::LevelDiagnostic _sensorPowerBDiagnostic;
        static HamJet::RTE::Diagnostics::LevelDiagnostic _sensorPowerCDiagnostic;
        static HamJet::RTE::Diagnostics::LevelDiagnostic _sensorPowerDDiagnostic;
        static HamJet::RTE::Diagnostics::LevelDiagnostic _positionPowerDiagnostic;
        static HamJet::RTE::Diagnostics::LevelDiagnostic _powerSteering9VDiagnostic;
        static HamJet::RTE::Diagnostics::LevelDiagnostic _powerReverse9VDiagnostic;

        static HamJet::RTE::Diagnostics::LevelDiagnostic _gbPower3V8InputDriveDiagnostic;
        static HamJet::RTE::Diagnostics::LevelDiagnostic _gbPower3V8InputNeutralDiagnostic;
        static HamJet::RTE::Diagnostics::LevelDiagnostic _gbPower3V8InputBackflushDiagnostic;

        static HamJet::RTE::Diagnostics::LevelDiagnostic _pwrPrimaryThrottleRefDiagnostic;
        static HamJet::RTE::Diagnostics::LevelDiagnostic _pwrSecondaryThrottleRefDiagnostic;


        // Array of function pointers for reading the monitoring variables
        using ReadFunction = void (*)();
        static const ReadFunction _Reads[];
        static const uint_fast8_t _ReadsCount;
        static uint8_t _counter;

        // Raw ADC values from polling the MON_POS_PWR on the Main Thread
        static PowerMonitor::ADCResult _positionPowerRawADC;

    };

}
// namespace AVX3
