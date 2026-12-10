/// Parameter access for Node.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ParameterGen/Source/ParameterGen.py
/// XML Model:
///     BuildTools/CodeGen/ParameterGen/Source/ParameterCodeModel.py
/// Generator Command Line:
///     -a VCUControl -t ../Common//Templates/Parameters.h.tmpl -o Source/Generated/Parameters.h -d ../../Platform/AVX3Types/Definitions/Types.xml,../../Platform/HJTypes/Definitions/Types.xml,../../Platform/NMEA0183Types/Definitions/Types.xml,../../Platform/XCTypes/Definitions/Types.xml -p ../../Platform/AVX3Protocol/Definitions/Protocol.xml ../..//Platform/AVX3ParameterDefinitions/NodeParameterPGs.xml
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

        // VCUControl
    // Advanced Control Jet Thrust Envelope Parameters exist here but are exposed via the VesselControlParameters like so...
    /*
    namespace AdvancedControlJetThrustEnvelopeParameters
    {
        inline constexpr auto MaximumJetThrustEnvelopeAheadMaxCount = 6;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::ThrustLong,6>& JetThrustEnvelopeAheadMax();
        inline constexpr auto MaximumJetThrustEnvelopeAsternMaxCount = 6;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::ThrustLong,6>& JetThrustEnvelopeAsternMax();
        inline constexpr auto MaximumJetThrustEnvelopeSwayMaxCount = 6;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::ThrustLong,6>& JetThrustEnvelopeSwayMax();
    }
    */

    namespace AutomaticGearboxControlParameters
    {
        HamJet::Types::HJTypes::TimeInterval AutomaticShaftDisengagementDelay();
    }

    // Battery Charge Level Parameters exist here but are exposed via the VesselControlParameters like so...
    /*
    namespace BatteryChargeLevelParameters
    {
        HamJet::Types::HJTypes::PercentageShortish DeadFlatIfBelowReportedSOC();
        HamJet::Types::HJTypes::PercentageShortish FlatIfBelowReportedSOC();
        HamJet::Types::HJTypes::PercentageShortish FullIfBelowReportedSOC();
        HamJet::Types::HJTypes::PercentageShortish LowIfBelowUserSOC();
        HamJet::Types::HJTypes::PercentageShortish MediumIfBelowUserSOC();
         ();
    }
    */

    // Bow Thruster Offset Parameters exist here but are exposed via the VesselControlParameters like so...
    /*
    namespace BowThrusterOffsetParameters
    {
        inline constexpr auto MaximumInXCount = 3;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::LengthHigh,3>& InX();
        inline constexpr auto MaximumInYCount = 3;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::Length,3>& InY();
    }
    */

    // Vector Control Bow Thruster Thrust Envelope Parameters exist here but are exposed via the VesselControlParameters like so...
    /*
    namespace VectorControlBowThrusterThrustEnvelopeParameters
    {
        inline constexpr auto MaximumMaximumSwayThrustCount = 3;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::ThrustLong,3>& MaximumSwayThrust();
    }
    */

    // Gearbox Control Parameters exist here but are exposed via the VesselControlParameters like so...
    /*
    namespace GearboxControlParameters
    {
        HamJet::Types::HJTypes::TimeInterval GearChangeWaitTime();
    }
    */

    // Jet Offset Parameters exist here but are exposed via the VesselControlParameters like so...
    /*
    namespace JetOffsetParameters
    {
        inline constexpr auto MaximumInXCount = 6;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::LengthHigh,6>& InX();
        inline constexpr auto MaximumInYCount = 6;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::Length,6>& InY();
    }
    */

    namespace RPMLimitsParameters
    {
        inline constexpr auto MaximumIdleJetShaftRPMCount = 6;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::RPM,6>& IdleJetShaftRPM();
        inline constexpr auto MaximumMaximumJetShaftRPMCount = 6;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::RPM,6>& MaximumJetShaftRPM();
         ();
    }

    // Standard Control Parameters exist here but are exposed via the VesselControlParameters like so...
    /*
    namespace StandardControlParameters
    {
        HamJet::Types::HJTypes::ValidatedUInt8 HelmWheelCurveId();
        HamJet::Types::HJTypes::ValidatedUInt8 HelmJoystickCurveId();
        HamJet::Types::HJTypes::ValidatedUInt8 HelmTillerCurveId();
        HamJet::Types::HJTypes::ValidatedUInt8 SteeringJoystickCurveId();
        bool BucketAssistedSteeringOn();
        HamJet::Types::HJTypes::PercentageShort LeverWidth();
        bool CentreDemandAllocationIsCalculated();
        HamJet::Types::HJTypes::PercentageShort CentreDemandAllocationBias();
        HamJet::Types::HJTypes::PercentageUnipolar CombinedLeverMaximumAsternThrottle();
        bool ForceEngineIdleOnEntryToRemoteBackup();
         ();
    }
    */

    // Three Axis Control Parameters exist here but are exposed via the VesselControlParameters like so...
    /*
    namespace ThreeAxisControlParameters
    {
        HamJet::Types::HJTypes::PercentageShort MaximumSwayThrottle();
        HamJet::Types::HJTypes::PercentageShort MaximumSwayThrottleWithBowThruster();
        HamJet::Types::HJTypes::PercentageShort MaximumAheadThrottle();
        HamJet::Types::HJTypes::PercentageShort MaximumAsternThrottle();
        HamJet::Types::HJTypes::PercentageShort MaximumYawThrottle();
        HamJet::Types::HJTypes::AngleDegrees SwayHeadingCompensation();
        HamJet::Types::HJTypes::PercentageShort SwaySurgeCompensation();
        HamJet::Types::HJTypes::PercentageShort FullAheadDemand();
        HamJet::Types::HJTypes::PercentageShort MaximumThrottle();
        HamJet::Types::HJTypes::PercentageShort IdleThrottleMaximum();
        HamJet::Types::HJTypes::PercentageShort FullThrottleMinimum();
        HamJet::Types::HJTypes::PercentageShort FullThrottleMaximum();
        HamJet::Types::HJTypes::PercentageUnipolar ThrottleSlew();
        HamJet::Types::HJTypes::TimeIntervalHigh MaximumThrottleSustainTime();
        HamJet::Types::HJTypes::UnityScalar AtEndstopMargin();
        bool UseGatedGain();
    }
    */

    // Three Axis Input Parameters exist here but are exposed via the VesselControlParameters like so...
    /*
    namespace ThreeAxisInputParameters
    {
        HamJet::Types::HJTypes::SignalBipolar ZeroInputDeadband();
    }
    */

    // Throttle Lever Curve Parameters exist here but are exposed via the VesselControlParameters like so...
    /*
    namespace ThrottleLeverCurveParameters
    {
        inline constexpr auto MaximumInputCount = 15;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::PercentageUnipolar,15>& Input();
        inline constexpr auto MaximumDemandCount = 15;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::PercentageUnipolar,15>& Demand();
         ();
    }
    */

    // Vessel Control Parameters exist here but are exposed via the VesselControlParameters like so...
    /*
    namespace VesselControlParameters
    {
        HamJet::Types::HJTypes::TimeInterval SettleTimeout();
        HamJet::Types::HJTypes::Velocity SurgeStationaryLimit();
        HamJet::Types::HJTypes::Velocity SwayStationaryLimit();
        HamJet::Types::HJTypes::AngularVelocity YawStationaryLimit();
        bool AdvancedControlOnlyUseOuterPropulsionLines();
        HamJet::Types::HJTypes::PercentageShort MaximumIdleThrottleAdjustment();
        HamJet::Types::HJTypes::PercentageShort AdvancedControlIdleThrottleLimit();
        HamJet::Types::HJTypes::PercentageShort AdvancedControlIdleThrottleJack();
        bool IlluminationOffIsAllowed();
        HamJet::Types::HJTypes::PercentageShort AutopilotEngageLimit();
        bool AllowAdvancedControlsInElectricMode();
        bool NightVisionModeIsAllowed();
        HamJet::Types::HJTypes::TimeIntervalUltraHigh AdvancedControlMaximumThrustAlarmTimeLimit();
        HamJet::Types::HJTypes::LengthHigh AdvancedControlCannotHoldPositionWarningLimit();
        HamJet::Types::HJTypes::LengthHigh AdvancedControlCannotHoldPositionAlarmLimit();
        HamJet::Types::HJTypes::AngleDegreesShortish AdvancedControlCannotHoldHeadingWarningLimit();
        HamJet::Types::HJTypes::AngleDegreesShortish AdvancedControlCannotHoldHeadingAlarmLimit();
        HamJet::Types::HJTypes::TimeInterval ElectricShaftEngagementWaitTime();
        HamJet::Types::HJTypes::PercentageShortFine AutomaticShaftEngagementThrottleThreshold();
        HamJet::Types::HJTypes::TimeInterval AutomaticShaftEngagementDelay();
        HamJet::Types::HJTypes::PercentageBipolarShortish AutomaticShaftEngagementReverseDuctThreshold();
        bool AutopilotPreventsDP();
        HamJet::Types::HJTypes::TimeIntervalVeryHigh ChargePermissionExpiryTime();
         ();
    }
    */

    // Vessel FiFi Control Parameters exist here but are exposed via the VesselControlParameters like so...
    /*
    namespace VesselFiFiControlParameters
    {
        inline constexpr auto MaximumFiFiThrottleSensitivityFactorCount = 6;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::RatioHighShort,6>& FiFiThrottleSensitivityFactor();
        bool FiFiIsAllowedInThreeAxisControl();
         ();
    }
    */

    // FiFi Control Set Throttle Control Parameters exist here but are exposed via the VesselControlParameters like so...
    /*
    namespace FiFiControlSetThrottleControlParameters
    {
        inline constexpr auto MaximumThrottleMaximumCount = 6;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::PercentageShortish,6>& ThrottleMaximum();
         ();
    }
    */

}
