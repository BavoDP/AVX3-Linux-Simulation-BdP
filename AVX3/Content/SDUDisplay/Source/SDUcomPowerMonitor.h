/// Monitors power supplies on the SDUcom.
///
/// @file SDUcomPowerMonitor.h
/// @date 29/04/2019
///

#pragma once

#include "PowerMonitor.h"
#include "MonitoredReading.h"

#include "AVX3Types/Types.h"
#include "HamRTime/ErrorNo.h"
#include "HamRTime/Diagnostics/LevelDiagnostic.h"
#include "HJDataUtilities/Convert.h"

namespace AVX3
{

    class SDUcomPowerMonitor
    {
    public:

        static void Init();

        /// Is the monitored power OK?
        /// Discrete::On = OK
        /// Discrete::Off = Not OK
        /// Discrete::NotFitted = Unknown
        /// Discrete::Error = An error occurred while reading.
        ///
        static HamJet::Types::HJTypes::Discrete Power48VCOK();
        static HamJet::Types::HJTypes::Discrete Power24VCOK();
        static HamJet::Types::HJTypes::Discrete Power3V3COK();

        static HamJet::RTE::Diagnostics::LevelDiagnostic& Power48VCDiagnostic() { return _48VCDiagnostic; };
        static HamJet::RTE::Diagnostics::LevelDiagnostic& Power24VCDiagnostic() { return _24VCDiagnostic; };
        static HamJet::RTE::Diagnostics::LevelDiagnostic& Power3V3CDiagnostic() { return _3V3CDiagnostic; };

        /// PENDING: NCF: Just made up the tick time
        ///
        /// @attribute Handler(CommandTick, 1000)
        ///
        static void Poll();

        static ErrorNo Status;

    private:
        static constexpr auto _48VCLowLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 36.0 );
        static constexpr auto _48VCHighLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 53.0 );
        static constexpr auto _24VCLowLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 22.0 );
        static constexpr auto _24VCHighLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 27.5 );
        static constexpr auto _3V3CLowLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 3.15 );
        static constexpr auto _3V3CHighLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 3.45 );

        SDUcomPowerMonitor();

        // PENDING: Implemented on a per target basis as we don't have a Linux ADC Driver in HJHAL
        static void Read48VC();
        static void Read24VC();
        static void Read3V3C();

        static VoltageReading _48VC;
        static VoltageReading _24VC;
        static VoltageReading _3V3C;

        static HamJet::RTE::Diagnostics::LevelDiagnostic _48VCDiagnostic;
        static HamJet::RTE::Diagnostics::LevelDiagnostic _24VCDiagnostic;
        static HamJet::RTE::Diagnostics::LevelDiagnostic _3V3CDiagnostic;

    };

}
