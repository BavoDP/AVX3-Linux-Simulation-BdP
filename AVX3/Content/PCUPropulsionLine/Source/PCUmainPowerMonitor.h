/// Monitors power supplies on the PCUmain.
///
/// @file PCUmainPowerMonitor.h
/// @date 21/11/2016
///

#ifndef __PCUMAINPOWERMONITOR__
#define __PCUMAINPOWERMONITOR__

#include "PowerMonitor.h"
#include "MonitoredReading.h"

#include "AVX3Types/Types.h"
#include "HamRTime/ErrorNo.h"
#include "HamRTime/Utilities/WrapCounter.h"
#include "HamRTime/Diagnostics/LevelDiagnostic.h"


namespace AVX3
{
    class PCUmainPowerMonitor
    {
    public:

        static void Init();

        // Reset all of the monitoring variables to NotFitted.
        // Useful when we know that the supply has been reset and want to
        // invalidate any previous readings.
        static void Reset();

        /// Is the monitored power OK? If readIfInvalid is true, if the value of the monitoring variable
        /// is invalid (NotFitted or Error), will attempt to update it before checking.
        //
        /// Discrete::On = OK
        /// Discrete::Off = Not OK
        /// Discrete::NotFitted = Unknown (e.g. we didn't have control of the Mux last time we polled)
        /// Discrete::Error = An error occurred while reading.
        //
        static HamJet::Types::HJTypes::Discrete Power5VOK();
        // NOTE:- PCUmain-v1 ONLY!
        static HamJet::Types::HJTypes::Discrete Power5VSOK();
        // NOTE:- PCUmain-v2 ONLY!
        static HamJet::Types::HJTypes::Discrete Power3V3TCOK();
        static HamJet::Types::HJTypes::Discrete Power5VIAOK();
        static HamJet::Types::HJTypes::Discrete Power5VIBOK();
        static HamJet::Types::HJTypes::Discrete Power5VMOK();
        static HamJet::Types::HJTypes::Discrete Power3V3MOK();
        // NOTE:- PCUmain-v2 ONLY! ***
        static HamJet::Types::HJTypes::Discrete Power5VGOK();
        static HamJet::Types::HJTypes::Discrete Power3V3GOK();
        // *** PCUmain-v2 ONLY! ends here.
        static HamJet::Types::HJTypes::Discrete PowerJetBusA48VOK( bool blockingReadIfInvalid = false );
        static HamJet::Types::HJTypes::Discrete PowerJetBusA24VOK();
        // NOTE:- PCUmain-v2 ONLY!
        static HamJet::Types::HJTypes::Discrete PowerJetBusA5VOK();
        static HamJet::Types::HJTypes::Discrete PowerJetBusB48VOK( bool blockingReadIfInvalid = false );
        static HamJet::Types::HJTypes::Discrete PowerJetBusB24VOK();
        // NOTE:- PCUmain-v2 ONLY!
        static HamJet::Types::HJTypes::Discrete PowerJetBusB5VOK();
        static HamJet::Types::HJTypes::Discrete PowerVesselBus48VOK();
        static HamJet::Types::HJTypes::Discrete PowerVesselBus24VOK();
        static HamJet::Types::HJTypes::Discrete PowerInA24VOK( bool blockingReadIfInvalid = false );
        static HamJet::Types::HJTypes::Discrete PowerInB24VOK( bool blockingReadIfInvalid = false );
        // NOTE:- PCUmain-v2 ONLY! ***
        static HamJet::Types::HJTypes::Discrete PowerInA3V8OK();
        static HamJet::Types::HJTypes::Discrete PowerInB3V8OK();
        // *** PCUmain-v2 ONLY! ends here.
        static HamJet::Types::HJTypes::Discrete PowerGearboxInternal24VOK();
        static HamJet::Types::HJTypes::Discrete PowerGearboxExternal24VOK();
        // NOTE:- PCUmain-v2 ONLY! ***
        static HamJet::Types::HJTypes::Discrete PowerGearboxInputDrive3V8OK();
        static HamJet::Types::HJTypes::Discrete PowerGearboxInputNeutral3V8OK();
        static HamJet::Types::HJTypes::Discrete PowerGearboxInputBackflush3V8OK();
        // *** PCUmain-v2 ONLY! ends here.
        static HamJet::Types::HJTypes::Discrete Power3V3OK();

        // Accessors for the level diagnostics
        static HamJet::RTE::Diagnostics::LevelDiagnostic& Power5VDiagnostic();
        // NOTE:- PCUmain-v1 ONLY!
        static HamJet::RTE::Diagnostics::LevelDiagnostic& Power5VSDiagnostic();
        // NOTE:- PCUmain-v2 ONLY!
        static HamJet::RTE::Diagnostics::LevelDiagnostic& Power3V3TCDiagnostic();
        static HamJet::RTE::Diagnostics::LevelDiagnostic& Power5VIADiagnostic();
        static HamJet::RTE::Diagnostics::LevelDiagnostic& Power5VIBDiagnostic();
        static HamJet::RTE::Diagnostics::LevelDiagnostic& Power5VMDiagnostic();
        static HamJet::RTE::Diagnostics::LevelDiagnostic& Power3V3MDiagnostic();
        // NOTE:- PCUmain-v2 ONLY! ***
        static HamJet::RTE::Diagnostics::LevelDiagnostic& Power5VGDiagnostic();
        static HamJet::RTE::Diagnostics::LevelDiagnostic& Power3V3GDiagnostic();
        // *** PCUmain-v2 ONLY! ends here.
        static HamJet::RTE::Diagnostics::LevelDiagnostic& PowerJetBusA48VDiagnostic();
        static HamJet::RTE::Diagnostics::LevelDiagnostic& PowerJetBusA24VDiagnostic();
        // NOTE:- PCUmain-v2 ONLY!
        static HamJet::RTE::Diagnostics::LevelDiagnostic& PowerJetBusA5VDiagnostic();
        static HamJet::RTE::Diagnostics::LevelDiagnostic& PowerJetBusB48VDiagnostic();
        static HamJet::RTE::Diagnostics::LevelDiagnostic& PowerJetBusB24VDiagnostic();
        // NOTE:- PCUmain-v2 ONLY!
        static HamJet::RTE::Diagnostics::LevelDiagnostic& PowerJetBusB5VDiagnostic();
        static HamJet::RTE::Diagnostics::LevelDiagnostic& PowerVesselBus48VDiagnostic();
        static HamJet::RTE::Diagnostics::LevelDiagnostic& PowerVesselBus24VDiagnostic();
        static HamJet::RTE::Diagnostics::LevelDiagnostic& PowerInA24VDiagnostic();
        static HamJet::RTE::Diagnostics::LevelDiagnostic& PowerInB24VDiagnostic();
        // NOTE:- PCUmain-v2 ONLY! ***
        static HamJet::RTE::Diagnostics::LevelDiagnostic& PowerInA24VRawDiagnostic();
        static HamJet::RTE::Diagnostics::LevelDiagnostic& PowerInB24VRawDiagnostic();
        static HamJet::RTE::Diagnostics::LevelDiagnostic& PowerInA3V8Diagnostic();
        static HamJet::RTE::Diagnostics::LevelDiagnostic& PowerInB3V8Diagnostic();
        // *** PCUmain-v2 ONLY! ends here.
        static HamJet::RTE::Diagnostics::LevelDiagnostic& PowerGearboxInternal24VDiagnostic();
        static HamJet::RTE::Diagnostics::LevelDiagnostic& PowerGearboxExternal24VDiagnostic();
        // NOTE:- PCUmain-v2 ONLY! ***
        static HamJet::RTE::Diagnostics::LevelDiagnostic& PowerGearboxInputDrive3V8Diagnostic();
        static HamJet::RTE::Diagnostics::LevelDiagnostic& PowerGearboxInputNeutral3V8Diagnostic();
        static HamJet::RTE::Diagnostics::LevelDiagnostic& PowerGearboxInputBackflush3V8Diagnostic();
        // *** PCUmain-v2 ONLY! ends here.
        static HamJet::RTE::Diagnostics::LevelDiagnostic& Power3V3Diagnostic();

        // Raw voltage values. Will be set to Voltage::NotFitted if the node
        // didn't have control of the Mux last time it polled this channel.
        static HamJet::Types::HJTypes::Voltage PowerInA24V( bool readIfInvalid = false, bool readNow = false );
        static HamJet::Types::HJTypes::Voltage PowerInB24V( bool readIfInvalid = false, bool readNow = false );

        /// Poll. On each poll will read just ONE monitoring input, cycling through
        /// PowerInA24V, PowerInB24V and one of the low priority monitoring inputs (which
        /// are themselves cycled through).
        ///
        /// @attribute Handler(CommandTick, 50)
        ///
        static void Poll();

        static ErrorNo Status;

        /// The high priority variables are allowed an extra error, because
        /// it is possible for them to be read twice before the I2C has been recovered
        static const uint32_t MaxPermittedReadErrorsHighPriority = PowerMonitor::MaxPermittedReadErrors + 1;

    private:

        static const bool _Trace = false;

        /// Private constructor as this is a static class
        PCUmainPowerMonitor() = delete;

        /// Indicate, to any handlers, that the "PowerIn" values have been updated
        ///
        /// @attribute Trigger(PowerInValuesUpdated, Function)
        ///
        static void PowerInValuesUpdated( bool updateNow );
    };


    class PCUmainPowerMonitorLimits
    {
    protected:
        // Limits for detecting low and high voltage faults
        static constexpr auto _PwrInA24VHighLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 36.0f );
        static constexpr auto _PwrInB24VHighLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 36.0f );
        // NOTE:- PCUmain-v2 ONLY!
        static constexpr auto _PwrInA3V8LowLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 3.3f );
        static constexpr auto _PwrInA3V8HighLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 4.2f );
        static constexpr auto _PwrInB3V8LowLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 3.3f );
        static constexpr auto _PwrInB3V8HighLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 4.2f );
        // *** PCUmain-v2 ONLY! ends here.
        static constexpr auto _5VLowLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 4.6f );
        static constexpr auto _5VHighLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 5.5f );
        // NOTE:- PCUmain-v1 ONLY!
        static constexpr auto _5VSLowLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 4.6f );
        static constexpr auto _5VSHighLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 5.5f );
        // NOTE:- PCUmain-v2 ONLY!
        // PENDING: Currently an unofficial copy-paste guess
        static constexpr auto _3V3TCLowLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 3.0f );
        static constexpr auto _3V3TCHighLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 3.6f );
        static constexpr auto _5VIALowLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 4.6f );
        static constexpr auto _5VIAHighLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 5.5f );
        static constexpr auto _5VIBLowLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 4.6f );
        static constexpr auto _5VIBHighLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 5.5f );
        static constexpr auto _5VMLowLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 3.15f );
        static constexpr auto _5VMHighLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 5.5f );
        static constexpr auto _3V3MLowLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 3.15f );
        static constexpr auto _3V3MHighLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 3.6f );
        // NOTE:- PCUmain-v2 ONLY!
        // PENDING: Currently an unofficial copy-paste guess
        static constexpr auto _5VGLowLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 4.6f );
        static constexpr auto _5VGHighLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 5.5f );
        // NOTE:- PCUmain-v2 ONLY!
        // PENDING: Currently an unofficial copy-paste guess
        static constexpr auto _3V3GLowLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 3.0f );
        static constexpr auto _3V3GHighLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 3.6f );
        static constexpr auto _3V3LowLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 3.0f );
        static constexpr auto _3V3HighLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 3.6f );
        static constexpr auto _JetBusA48VLowLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 45.0f );
        static constexpr auto _JetBusA48VHighLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 53.0f );
        static constexpr auto _JetBusA24VLowLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 18.0f );
        static constexpr auto _JetBusA24VHighLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 36.0f );
        static constexpr auto _JetBusB48VLowLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 45.0f );
        static constexpr auto _JetBusB48VHighLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 53.0f );
        static constexpr auto _JetBusB24VLowLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 18.0f );
        static constexpr auto _JetBusB24VHighLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 36.0f );
        // NOTE:- PCUmain-v2 ONLY!
        static constexpr auto _JetBusA5VLowLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 4.5f );
        static constexpr auto _JetBusA5VHighLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 5.5f );
        static constexpr auto _JetBusB5VLowLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 4.5f );
        static constexpr auto _JetBusB5VHighLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 5.5f );
        // *** PCUmain-v2 ONLY! ends here.
        static constexpr auto _VesselBus48VLowLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 45.0f );
        static constexpr auto _VesselBus48VHighLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 53.0f );
        static constexpr auto _VesselBus24VLowLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 18.0f );
        static constexpr auto _VesselBus24VHighLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 36.0f );
        static constexpr auto _GBPower24VInternalLowLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 18.0f );
        static constexpr auto _GBPower24VInternalHighLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 36.0f );
        static constexpr auto _GBPower24VExternalLowLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 18.0f );
        static constexpr auto _GBPower24VExternalHighLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 36.0f );
        // NOTE:- PCUmain-v2 ONLY!
        static constexpr auto _GBPower3V8InputDriveLowLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 3.3f );
        static constexpr auto _GBPower3V8InputDriveHighLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 4.2f );
        static constexpr auto _GBPower3V8InputNeutralLowLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 3.3f );
        static constexpr auto _GBPower3V8InputNeutralHighLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 4.2f );
        static constexpr auto _GBPower3V8InputBackflushLowLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 3.3f );
        static constexpr auto _GBPower3V8InputBackflushHighLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 4.2f );
        // *** PCUmain-v2 ONLY! ends here.

    private:
        /// Private constructor as this is a static class
        PCUmainPowerMonitorLimits() = delete;

    };

} // namespace AVX3


#endif //__PCUMAINPOWERMONITOR__
