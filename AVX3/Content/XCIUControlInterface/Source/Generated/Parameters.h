/// Parameter access for Node.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ParameterGen/Source/ParameterGen.py
/// XML Model:
///     BuildTools/CodeGen/ParameterGen/Source/ParameterCodeModel.py
/// Generator Command Line:
///     -a XCIUControlInterface -t ../Common//Templates/Parameters.h.tmpl -o Source/Generated/Parameters.h -d ../../Platform/AVX3Types/Definitions/Types.xml,../../Platform/HJTypes/Definitions/Types.xml,../../Platform/NMEA0183Types/Definitions/Types.xml,../../Platform/XCTypes/Definitions/Types.xml -p ../../Platform/AVX3Protocol/Definitions/Protocol.xml ../..//Platform/AVX3ParameterDefinitions/NodeParameterPGs.xml
///
/// $generated
///

#pragma once

#include "HJTypes/Types.h"
#include "AVX3Types/Types.h"
#include "XCTypes/Types.h"
#include "NMEA0183Types/Types.h"
#include "HamRTime/Collections/ArrayWrapper.h"

namespace AVX3
{

        // XCIUControlInterface
    namespace ExternalControlAddressingParameters
    {
        HamJet::Types::HJTypes::Discrete J1939CANTermination();
        HamJet::Types::HJTypes::Discrete CAN2Termination();
        bool GatewayArbitraryAddressCapable();
        HamJet::Types::XCTypes::Address GatewayLowestArbitraryAddress();
        HamJet::Types::XCTypes::Address GatewayHighestArbitraryAddress();
        HamJet::Types::XCTypes::Address GatewayPreferredAddress();
        inline constexpr auto MaximumStationsPreferredAddressCount = 6;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::XCTypes::Address,6>& StationsPreferredAddress();
        inline constexpr auto MaximumEnginesPreferredAddressCount = 6;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::XCTypes::Address,6>& EnginesPreferredAddress();
        inline constexpr auto MaximumWaterjetsPreferredAddressCount = 6;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::XCTypes::Address,6>& WaterjetsPreferredAddress();
        HamJet::Types::XCTypes::Address ElectricalSystemAlarmControllerPreferredAddress();
        inline constexpr auto MaximumAssociatedHMIsSourceAddressCount = 15;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::XCTypes::Address,15>& AssociatedHMIsSourceAddress();
         ();
    }

    namespace GearboxInterlocksParameters
    {
        inline constexpr auto MaximumThrottleOutputEngageLimitCount = 6;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::PercentageUnipolar,6>& ThrottleOutputEngageLimit();
        inline constexpr auto MaximumThrottleOutputDisengageLimitCount = 6;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::PercentageUnipolar,6>& ThrottleOutputDisengageLimit();
         ();
    }

    namespace ThreeAxisInputParameters
    {
        HamJet::Types::HJTypes::SignalBipolar ZeroInputDeadband();
    }

    namespace ExternalInterfaceParameters
    {
        HamJet::Types::HJTypes::Velocity VesselSpeedThreshold();
    }

}
