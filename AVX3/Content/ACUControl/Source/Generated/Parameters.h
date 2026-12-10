/// Parameter access for Node.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ParameterGen/Source/ParameterGen.py
/// XML Model:
///     BuildTools/CodeGen/ParameterGen/Source/ParameterCodeModel.py
/// Generator Command Line:
///     -a ACUControl -t ../Common//Templates/Parameters.h.tmpl -o Source/Generated/Parameters.h -d ../../Platform/AVX3Types/Definitions/Types.xml,../../Platform/HJTypes/Definitions/Types.xml,../../Platform/NMEA0183Types/Definitions/Types.xml,../../Platform/XCTypes/Definitions/Types.xml -p ../../Platform/AVX3Protocol/Definitions/Protocol.xml ../..//Platform/AVX3ParameterDefinitions/NodeParameterPGs.xml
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

        // ACUControl
    namespace AdvancedControlGainParameters
    {
        // Surge
        HamJet::Types::HJTypes::GainSuperHighLong SurgePositionKp();
        HamJet::Types::HJTypes::GainTremendouslyHighLonger SurgeRateKp();
        HamJet::Types::HJTypes::GainTremendouslyHighLonger SurgeRateKi();
        HamJet::Types::HJTypes::GainSuperHighLong SurgeRateKaw();
        HamJet::Types::HJTypes::Ratio SurgeRateKfftb();
        HamJet::Types::HJTypes::Ratio SurgeRateKff();
    }

    namespace AdvancedControlGainParameters
    {
        // Sway
        HamJet::Types::HJTypes::GainSuperHighLong SwayPositionKp();
        HamJet::Types::HJTypes::GainTremendouslyHighLonger SwayRateKp();
        HamJet::Types::HJTypes::GainTremendouslyHighLonger SwayRateKi();
        HamJet::Types::HJTypes::GainSuperHighLong SwayRateKaw();
        HamJet::Types::HJTypes::Ratio SwayRateKfftb();
        HamJet::Types::HJTypes::Ratio SwayRateKff();
    }

    namespace AdvancedControlGainParameters
    {
        // Yaw
        HamJet::Types::HJTypes::GainSuperHighLong YawPositionKp();
        HamJet::Types::HJTypes::GainTremendouslyHighLonger YawRateKp();
        HamJet::Types::HJTypes::GainTremendouslyHighLonger YawRateKi();
        HamJet::Types::HJTypes::GainSuperHighLong YawRateKaw();
        HamJet::Types::HJTypes::Ratio YawRateKfftb();
        HamJet::Types::HJTypes::Ratio YawRateKff();
    }

    namespace AdvancedControllerInterfaceParameters
    {
        HamJet::Types::HJTypes::UnityScalarBipolarLong IMUOrientationQw();
        HamJet::Types::HJTypes::UnityScalarBipolarLong IMUOrientationQx();
        HamJet::Types::HJTypes::UnityScalarBipolarLong IMUOrientationQy();
        HamJet::Types::HJTypes::UnityScalarBipolarLong IMUOrientationQz();
        HamJet::Types::HJTypes::LengthBipolar GPSAntennaOffsetX();
        HamJet::Types::HJTypes::LengthBipolar GPSAntennaOffsetY();
        HamJet::Types::HJTypes::LengthBipolar GPSAntennaOffsetZ();
        HamJet::Types::HJTypes::GPSType GPSAntennaType();
        inline constexpr auto MaximumGPSSoftwareVersionCount = 36;
        const HamJet::RTE::Collections::ArrayWrapper<uint8_t,36>& GPSSoftwareVersion();
        HamJet::Types::HJTypes::FrequencyHigh GPSBaudRate();
        bool RTCMIsFitted();
        HamJet::Types::HJTypes::TimeInterval LatitudeDelay();
        HamJet::Types::HJTypes::TimeInterval LongitudeDelay();
        HamJet::Types::HJTypes::TimeInterval RollDelay();
        HamJet::Types::HJTypes::TimeInterval PitchDelay();
        HamJet::Types::HJTypes::TimeInterval YawDelay();
        HamJet::Types::HJTypes::TimeInterval RollVelocityDelay();
        HamJet::Types::HJTypes::TimeInterval PitchVelocityDelay();
        HamJet::Types::HJTypes::TimeInterval YawVelocityDelay();
        HamJet::Types::HJTypes::TimeInterval NorthVelocityDelay();
        HamJet::Types::HJTypes::TimeInterval EastVelocityDelay();
        HamJet::Types::HJTypes::TimeInterval RollFilterTimeConstant();
        HamJet::Types::HJTypes::TimeInterval PitchFilterTimeConstant();
        HamJet::Types::HJTypes::TimeInterval RollVelocityFilterTimeConstant();
        HamJet::Types::HJTypes::TimeInterval PitchVelocityFilterTimeConstant();
        HamJet::Types::HJTypes::TimeInterval NorthVelocityFilterTimeConstant();
        HamJet::Types::HJTypes::TimeInterval EastVelocityFilterTimeConstant();
         ();
    }

    namespace AdvancedControlVesselThrustEnvelopeParameters
    {
        // YawUsingSteeringSwayUsingJetOnly
        HamJet::Types::HJTypes::ThrustTremendouslyHighLonger YawUsingSteeringSwayUsingJetOnlySurgeAsternMax();
        HamJet::Types::HJTypes::ThrustTremendouslyHighLonger YawUsingSteeringSwayUsingJetOnlySwayMax();
        HamJet::Types::HJTypes::TorqueTremendouslyHighLonger YawUsingSteeringSwayUsingJetOnlyYawMax();
        HamJet::Types::HJTypes::ThrustTremendouslyHighLonger YawUsingSteeringSwayUsingJetOnlySurgeAheadMax();
    }

    namespace AdvancedControlVesselThrustEnvelopeParameters
    {
        // YawUsingDifferentialSwayUsingJetOnly
        HamJet::Types::HJTypes::ThrustTremendouslyHighLonger YawUsingDifferentialSwayUsingJetOnlySurgeAsternMax();
        HamJet::Types::HJTypes::ThrustTremendouslyHighLonger YawUsingDifferentialSwayUsingJetOnlySwayMax();
        HamJet::Types::HJTypes::TorqueTremendouslyHighLonger YawUsingDifferentialSwayUsingJetOnlyYawMax();
        HamJet::Types::HJTypes::ThrustTremendouslyHighLonger YawUsingDifferentialSwayUsingJetOnlySurgeAheadMax();
    }

    namespace AdvancedControlVesselThrustEnvelopeParameters
    {
        // YawUsingDifferentialAndSteeringSwayUsingJetOnly
        HamJet::Types::HJTypes::ThrustTremendouslyHighLonger YawUsingDifferentialAndSteeringSwayUsingJetOnlySurgeAsternMax();
        HamJet::Types::HJTypes::ThrustTremendouslyHighLonger YawUsingDifferentialAndSteeringSwayUsingJetOnlySwayMax();
        HamJet::Types::HJTypes::TorqueTremendouslyHighLonger YawUsingDifferentialAndSteeringSwayUsingJetOnlyYawMax();
        HamJet::Types::HJTypes::ThrustTremendouslyHighLonger YawUsingDifferentialAndSteeringSwayUsingJetOnlySurgeAheadMax();
    }

    namespace AdvancedControlVesselThrustEnvelopeParameters
    {
        // YawUsingSteeringSwayUsingJetAndBowThruster
        HamJet::Types::HJTypes::ThrustTremendouslyHighLonger YawUsingSteeringSwayUsingJetAndBowThrusterSurgeAsternMax();
        HamJet::Types::HJTypes::ThrustTremendouslyHighLonger YawUsingSteeringSwayUsingJetAndBowThrusterSwayMax();
        HamJet::Types::HJTypes::TorqueTremendouslyHighLonger YawUsingSteeringSwayUsingJetAndBowThrusterYawMax();
        HamJet::Types::HJTypes::ThrustTremendouslyHighLonger YawUsingSteeringSwayUsingJetAndBowThrusterSurgeAheadMax();
    }

    namespace AdvancedControlVesselThrustEnvelopeParameters
    {
        // YawUsingDifferentialSwayUsingJetAndBowThruster
        HamJet::Types::HJTypes::ThrustTremendouslyHighLonger YawUsingDifferentialSwayUsingJetAndBowThrusterSurgeAsternMax();
        HamJet::Types::HJTypes::ThrustTremendouslyHighLonger YawUsingDifferentialSwayUsingJetAndBowThrusterSwayMax();
        HamJet::Types::HJTypes::TorqueTremendouslyHighLonger YawUsingDifferentialSwayUsingJetAndBowThrusterYawMax();
        HamJet::Types::HJTypes::ThrustTremendouslyHighLonger YawUsingDifferentialSwayUsingJetAndBowThrusterSurgeAheadMax();
    }

    namespace AdvancedControlVesselThrustEnvelopeParameters
    {
        // YawUsingDifferentialAndSteeringSwayUsingJetAndBowThruster
        HamJet::Types::HJTypes::ThrustTremendouslyHighLonger YawUsingDifferentialAndSteeringSwayUsingJetAndBowThrusterSurgeAsternMax();
        HamJet::Types::HJTypes::ThrustTremendouslyHighLonger YawUsingDifferentialAndSteeringSwayUsingJetAndBowThrusterSwayMax();
        HamJet::Types::HJTypes::TorqueTremendouslyHighLonger YawUsingDifferentialAndSteeringSwayUsingJetAndBowThrusterYawMax();
        HamJet::Types::HJTypes::ThrustTremendouslyHighLonger YawUsingDifferentialAndSteeringSwayUsingJetAndBowThrusterSurgeAheadMax();
    }

    namespace AdvancedControlParameters
    {
        HamJet::Types::HJTypes::Velocity MaximumJETanchorSurgeVelocity();
        HamJet::Types::HJTypes::Velocity MaximumSurgeAheadVelocity();
        HamJet::Types::HJTypes::Velocity MaximumSurgeAsternVelocity();
        HamJet::Types::HJTypes::Velocity MaximumSwayVelocity();
        HamJet::Types::HJTypes::AngularVelocity MaximumYawVelocity();
        HamJet::Types::HJTypes::LengthHigh WaterlineLength();
        bool SendExtendedVesselDynamicsMessages();
        HamJet::Types::HJTypes::TimeIntervalUltraHigh GPSMajorEventRecoveryTime();
        HamJet::Types::HJTypes::TimeIntervalUltraHigh GPSMinorEventRecoveryTime();
        HamJet::Types::HJTypes::DistanceSuperHighBipolarLong PositionJumpLimit();
        HamJet::Types::HJTypes::AngleDegrees HeadingJumpLimit();
        HamJet::Types::HJTypes::AngularVelocityCoarse NetRotationalVelocityLimit();
        HamJet::Types::HJTypes::PercentageLowShort GPSHDOPLimit();
        HamJet::Types::HJTypes::TimeInterval VesselSetPointSurgeFilterTimeConstant();
        HamJet::Types::HJTypes::TimeInterval VesselSetPointSwayFilterTimeConstant();
        HamJet::Types::HJTypes::TimeInterval VesselSetPointYawFilterTimeConstant();
        HamJet::Types::HJTypes::TimeInterval VesselVelocitySurgeFilterTimeConstant();
        HamJet::Types::HJTypes::TimeInterval VesselVelocitySwayFilterTimeConstant();
        HamJet::Types::HJTypes::TimeInterval VesselVelocityYawFilterTimeConstant();
        HamJet::Types::HJTypes::TimeInterval ThreeAxisInputSurgeFilterTimeConstant();
        HamJet::Types::HJTypes::TimeInterval ThreeAxisInputSwayFilterTimeConstant();
        HamJet::Types::HJTypes::TimeInterval ThreeAxisInputYawFilterTimeConstant();
        HamJet::Types::HJTypes::TimeInterval StandardInputSurgeFilterTimeConstant();
        HamJet::Types::HJTypes::TimeInterval StandardInputSwayFilterTimeConstant();
        HamJet::Types::HJTypes::TimeInterval StandardInputYawFilterTimeConstant();
        HamJet::Types::HJTypes::GainSuperHighLong AntiSwayPositionKp();
        HamJet::Types::HJTypes::Ratio ControllerEnvelopeProportion();
        HamJet::Types::HJTypes::Ratio FullThrustSteeringAllocationLimiterMargin();
        HamJet::Types::HJTypes::Velocity LowSpeedModeMaximumVelocity();
        HamJet::Types::HJTypes::Velocity HighSpeedModeMinimumVelocity();
        HamJet::Types::HJTypes::Ratio SwayWithBowThrusterEnvelopeProportion();
        HamJet::Types::HJTypes::TimeIntervalUltraHigh MaximumThrustFaultTimeLimit();
         ();
    }

    namespace ThreeAxisInputParameters
    {
        HamJet::Types::HJTypes::SignalBipolar ZeroInputDeadband();
    }

}
