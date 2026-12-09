/// Monitors power supplies on the JCUmain.
///

#pragma once

#include "PowerMonitor.h"
#include "MonitoredReading.h"

#include "AVX3Types/Types.h"
#include "HamRTime/ErrorNo.h"
#include "HamRTime/Diagnostics/LevelDiagnostic.h"

namespace AVX3
{

class JCUmainPowerMonitor
{
public:

    static void Init();

    /// Is the monitored power OK? If readIfInvalid is true, if the value of the monitoring variable
    /// is invalid (NotFitted or Error), will attempt to update it before checking.
    //
    /// Discrete::On = OK
    /// Discrete::Off = Not OK
    /// Discrete::NotFitted = Unknown
    /// Discrete::Error = An error occurred while reading.
    //
    static HamJet::Types::HJTypes::Discrete Power48VOK( bool blockingReadIfInvalid = false );
    static HamJet::Types::HJTypes::Discrete Power5VOK( bool blockingReadIfInvalid = false );
    static HamJet::Types::HJTypes::Discrete PowerPosition5VOK( bool blockingReadIfInvalid = false );
    static HamJet::Types::HJTypes::Discrete PowerSensor5VOK();
    static HamJet::Types::HJTypes::Discrete PowerJHPU5VOK();
    static HamJet::Types::HJTypes::Discrete Power13V6OK( bool blockingReadIfInvalid = false );
    static HamJet::Types::HJTypes::Discrete Power12VOK();
    static HamJet::Types::HJTypes::Discrete PowerFlex12VOK();
    static HamJet::Types::HJTypes::Discrete PowerRPM12VOK();
    static HamJet::Types::HJTypes::Discrete Power3V3OK();

    static HamJet::RTE::Diagnostics::LevelDiagnostic& Power48VDiagnostic() { return _48VDiagnostic; };
    static HamJet::RTE::Diagnostics::LevelDiagnostic& Power5VDiagnostic() { return _5VDiagnostic; };
    static HamJet::RTE::Diagnostics::LevelDiagnostic& PowerPosition5VDiagnostic() { return _position5VDiagnostic; };
    static HamJet::RTE::Diagnostics::LevelDiagnostic& PowerSensor5VDiagnostic() { return _sensor5VDiagnostic; };
    static HamJet::RTE::Diagnostics::LevelDiagnostic& PowerJHPU5VDiagnostic() { return _jhpu5VDiagnostic; };
    static HamJet::RTE::Diagnostics::LevelDiagnostic& Power13V6Diagnostic() { return _13V6Diagnostic; };
    static HamJet::RTE::Diagnostics::LevelDiagnostic& Power12VDiagnostic() { return _12VDiagnostic; };
    static HamJet::RTE::Diagnostics::LevelDiagnostic& PowerFlex12VDiagnostic() { return _flex12VDiagnostic; };
    static HamJet::RTE::Diagnostics::LevelDiagnostic& PowerRPM12VDiagnostic() { return _rpm12VDiagnostic; };
    static HamJet::RTE::Diagnostics::LevelDiagnostic& Power3V3Diagnostic() { return _3V3Diagnostic; };


    /// PENDING: NCF: Just made up the tick time
    ///
    /// @attribute Handler(CommandTick, 1000)
    ///
    static void Poll( bool criticalOnly = false );

    static ErrorNo Status;

private:
    static const HamJet::Types::HJTypes::Voltage _48VLowLimit;
    static const HamJet::Types::HJTypes::Voltage _48VHighLimit;
    static const HamJet::Types::HJTypes::Voltage _5VLowLimit;
    static const HamJet::Types::HJTypes::Voltage _5VHighLimit;
    static const HamJet::Types::HJTypes::Voltage _Position5VLowLimit;
    static const HamJet::Types::HJTypes::Voltage _Position5VHighLimit;
    static const HamJet::Types::HJTypes::Voltage _Sensor5VLowLimit;
    static const HamJet::Types::HJTypes::Voltage _Sensor5VHighLimit;
    static const HamJet::Types::HJTypes::Voltage _JHPU5VLowLimit;
    static const HamJet::Types::HJTypes::Voltage _JHPU5VHighLimit;
    static const HamJet::Types::HJTypes::Voltage _13V6LowLimit;
    static const HamJet::Types::HJTypes::Voltage _13V6HighLimit;
    static const HamJet::Types::HJTypes::Voltage _12VLowLimit;
    static const HamJet::Types::HJTypes::Voltage _12VHighLimit;
    static const HamJet::Types::HJTypes::Voltage _FLEX12VLowLimit;
    static const HamJet::Types::HJTypes::Voltage _FLEX12VHighLimit;
    static const HamJet::Types::HJTypes::Voltage _RPM12VLowLimit;
    static const HamJet::Types::HJTypes::Voltage _RPM12VHighLimit;
    static const HamJet::Types::HJTypes::Voltage _3V3LowLimit;
    static const HamJet::Types::HJTypes::Voltage _3V3HighLimit;

    JCUmainPowerMonitor();

    static void Read48V();
    static void Read5V();
    static void ReadPosition5V();
    static void ReadSensor5V();
    static void ReadJHPU5V();
    static void Read13V6();
    static void Read12V();
    static void ReadFlex12V();
    static void ReadRPM12V();
    static void Read3V3();

    static VoltageReading _48V;
    static VoltageReading _5V;
    static VoltageReading _position5V;
    static VoltageReading _sensor5V;
    static VoltageReading _jhpu5V;
    static VoltageReading _13V6;
    static VoltageReading _12V;
    static VoltageReading _flex12V;
    static VoltageReading _rpm12V;
    static VoltageReading _3V3;

    static HamJet::RTE::Diagnostics::LevelDiagnostic _48VDiagnostic;
    static HamJet::RTE::Diagnostics::LevelDiagnostic _5VDiagnostic;
    static HamJet::RTE::Diagnostics::LevelDiagnostic _position5VDiagnostic;
    static HamJet::RTE::Diagnostics::LevelDiagnostic _sensor5VDiagnostic;
    static HamJet::RTE::Diagnostics::LevelDiagnostic _jhpu5VDiagnostic;
    static HamJet::RTE::Diagnostics::LevelDiagnostic _13V6Diagnostic;
    static HamJet::RTE::Diagnostics::LevelDiagnostic _12VDiagnostic;
    static HamJet::RTE::Diagnostics::LevelDiagnostic _flex12VDiagnostic;
    static HamJet::RTE::Diagnostics::LevelDiagnostic _rpm12VDiagnostic;
    static HamJet::RTE::Diagnostics::LevelDiagnostic _3V3Diagnostic;

};

}
// namespace AVX3
