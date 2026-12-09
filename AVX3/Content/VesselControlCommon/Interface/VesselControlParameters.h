/// Defines the Parameters Interface required by the Vessel Control Common library.
///

#pragma once

// Includes
#include "AVX3Types/Types.h"
#include "HJTypes/Types.h"
#include "HamRTime/Collections/Span.h"
#include "HamRTime/Collections/ArrayWrapper.h"


// Types
namespace AVX3
{

    class DEPRECATEDVesselControlParameters
    {
    public:
        /// Global Configuration
        static bool ThrustVectorControlMethodIsEnabled();
        static bool IsLockable();
        static bool IsExemptFromRegistration();
        static HamJet::Types::HJTypes::VesselPropulsionType PropulsionType();
        static bool SDUBackupIsFitted();
        static bool FFSIsFitted();
        static bool DPIsFitted();

        /// Hybrid/Electric Configuration
        static bool HybridBoostModeIsFitted();
        static bool HybridBoostModeRequiresButtonHold();
        static bool HybridGenerationModeIsFitted();
        static bool HybridAutomaticModeIsFitted();
        static bool HybridPowerModeDependsOnBatterySOC();

        /// Autopilot Parameters
        static HamJet::Types::HJTypes::PercentageShort APEngageLimit();
        static bool AutopilotPreventsDP();

        /// StandardControl Parameters
        static HamJet::Types::HJTypes::ValidatedUInt8 HelmWheelCurveId();
        static HamJet::Types::HJTypes::ValidatedUInt8 HelmJoystickCurveId();
        static HamJet::Types::HJTypes::ValidatedUInt8 HelmTillerCurveId();
        static HamJet::Types::HJTypes::ValidatedUInt8 SteeringJoystickCurveId();
        static bool BucketAssistedSteeringOn();
        static HamJet::Types::HJTypes::PercentageShort LeverWidth();
        static bool CentreDemandAllocationIsCalculated();
        static HamJet::Types::HJTypes::PercentageShort CentreDemandAllocationBias();
        static HamJet::Types::HJTypes::PercentageUnipolar CombinedLeverMaximumAsternThrottle();
        static bool ForceEngineIdleOnEntryToRemoteBackup();

        static constexpr uint32_t MaximumThrottleLeverCurveCount = 15;
        static HamJet::RTE::Collections::Span<const HamJet::Types::HJTypes::InputDemandPair*> ThrottleLeverCurve();

        /// ThreeAxisControl Parameters
        static HamJet::Types::HJTypes::SignalBipolar ZeroInputDeadband();
        static HamJet::Types::HJTypes::PercentageShort FullAheadDemand();

        // This is the Percentage of the span! Not an outright Throttle Percentage Limit.
        // i.e. Idle Throttle at Maximum Gain is 25% of the allowable span
        static HamJet::Types::HJTypes::PercentageShort ThreeAxisIdleThrottleMaximum();

        // This is the Percentage of the span! Not an outright Throttle Percentage Limit.
        // i.e. Full Throttle and Minimum Gain is 75% of the allowable span
        static HamJet::Types::HJTypes::PercentageShort ThreeAxisFullThrottleMinimum();

        /// HMI Parameters
        static bool IlluminationOffIsAllowed();
        static bool NightVisionModeIsAllowed();

        /// JetOffsets Parameters
        static const uint_fast8_t JetOffsetsCapacity = 6;
        static const HamJet::Types::HJTypes::JetOffset* JetOffsets();
        static HamJet::Types::HJTypes::PropulsionLineLocation JetOffsetLocation( uint_fast8_t instance );
        static HamJet::Types::HJTypes::JetOffset JetOffset( HamJet::Types::HJTypes::PropulsionLineLocation location );

        /// AdvancedControls Parameters
        static HamJet::Types::HJTypes::TimeInterval SettleTimeout();
        static HamJet::Types::HJTypes::Velocity SurgeStationaryLimit();
        static HamJet::Types::HJTypes::Velocity SwayStationaryLimit();
        static HamJet::Types::HJTypes::AngularVelocity YawStationaryLimit();

        static bool AdvancedControlsOnlyUseOuterPropulsionLines();
        static bool AllowAdvancedControlsInElectricMode();

        /// Gearbox & Shaft-Engagement Configuration
        static HamJet::Types::HJTypes::TimeInterval GearChangeWaitTime();
        static HamJet::Types::HJTypes::TimeInterval ElectricShaftEngagementWaitTime();
        static HamJet::Types::HJTypes::PercentageBipolarShortish AutoDriveReverseDuctThreshold();
        static HamJet::Types::HJTypes::PercentageShortFine AutoDriveThrottleThreshold();
        static HamJet::Types::HJTypes::TimeInterval AutomaticShaftEngagementTimeout();
        // NOTE that this also exists in 'PropulsionControlCommon' `PropulsionControlParameters` - THIS version is for ALL Boost Jets in the Vessel,
        // whereas THAT version is the specific delay for the specific Propulsion-Line. The CCUControl still only has ONE value (to rule them all),
        // and it reports the same number via both interfaces if appropriate (for a Normal Jet the CCUControl will return Zero via the
        // 'PropulsionControlCommon' interface).
        // NOTE: ALWAYS returns an In-Range value - which will be '0' if not applicable...
        static HamJet::Types::HJTypes::TimeInterval AutomaticShaftDisengagementDelay();
        static HamJet::Types::HJTypes::ElectricMachineCoupling ElectricMachineCoupling( HamJet::Types::HJTypes::PropulsionLineLocation location );

        /// Engine Control Parameters
        static HamJet::Types::HJTypes::PercentageShort MaximumIdleThrottleAdjustment();
        static HamJet::Types::HJTypes::PercentageShort AdvancedControlIdleThrottleLimit();
        static HamJet::Types::HJTypes::PercentageShort AdvancedControlIdleThrottleJack();

        /// Shaft Brake Parameters
        static HamJet::Types::HJTypes::ShaftBrakeConfiguration ShaftBrakeConfiguration( HamJet::Types::HJTypes::PropulsionLineLocation location );

        /// Fire Fighting Parameters
        static HamJet::Types::HJTypes::PercentageUnipolar FFSThrottleMaximum( HamJet::Types::HJTypes::PropulsionLineLocation location );
        static HamJet::Types::HJTypes::RatioHighShort FFSThrottleSensitivityFactor( HamJet::Types::HJTypes::PropulsionLineLocation location );
        static bool FiFiIsAllowedInThreeAxisControl();

        /// Shore Charging Parameters
        static HamJet::Types::HJTypes::TimeIntervalVeryHigh ShoreChargingChargePermissionExpiryTime();

    private:
        DEPRECATEDVesselControlParameters() = delete;
    };

}
// namespace AVX3

// PENDING: CAP Merge:
// These Parameters must exist to satisfy the code-gen Parameters.cpp, even though they are unused.
// Do not use these in trunk, this entire file should be merged from the CAP branch when it's ready.
namespace AVX3
{
    namespace AdvancedControlJetThrustEnvelopeParameters
    {
        inline constexpr auto MaximumJetThrustEnvelopeAheadMaxCount = 6;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::ThrustLong,6>& JetThrustEnvelopeAheadMax();
        inline constexpr auto MaximumJetThrustEnvelopeAsternMaxCount = 6;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::ThrustLong,6>& JetThrustEnvelopeAsternMax();
        inline constexpr auto MaximumJetThrustEnvelopeSwayMaxCount = 6;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::ThrustLong,6>& JetThrustEnvelopeSwayMax();
    }

    namespace GearboxControlParameters
    {
        HamJet::Types::HJTypes::TimeInterval GearChangeWaitTime();
    }

    namespace JetOffsetParameters
    {
        inline constexpr auto MaximumInXCount = 6;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::LengthHigh,6>& InX();
        inline constexpr auto MaximumInYCount = 6;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::Length,6>& InY();
    }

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
    }

    namespace ThreeAxisControlParameters
    {
        HamJet::Types::HJTypes::PercentageShort MaximumSwayThrottle();
        HamJet::Types::HJTypes::PercentageShort MaximumAheadThrottle();
        HamJet::Types::HJTypes::PercentageShort MaximumAsternThrottle();
        HamJet::Types::HJTypes::PercentageShort MaximumYawThrottle();
        HamJet::Types::HJTypes::AngleDegrees SwayHeadingCompensation();
        HamJet::Types::HJTypes::PercentageShort SwaySurgeCompensation();
        HamJet::Types::HJTypes::PercentageShort FullAheadDemand();
        HamJet::Types::HJTypes::PercentageShort MaximumThrottle();
        HamJet::Types::HJTypes::PercentageShort IdleThrottleMaximum();
        HamJet::Types::HJTypes::PercentageShort FullThrottleMinimum();
    }

    namespace ThreeAxisInputParameters
    {
        HamJet::Types::HJTypes::SignalBipolar ZeroInputDeadband();
    }

    namespace VesselControlParameters
    {
        HamJet::Types::HJTypes::TimeInterval SettleTimeout();
        bool AdvancedControlOnlyUseOuterPropulsionLines();
        HamJet::Types::HJTypes::PercentageShort MaximumIdleThrottleAdjustment();
        HamJet::Types::HJTypes::PercentageShort AdvancedControlIdleThrottleLimit();
        HamJet::Types::HJTypes::PercentageShort AdvancedControlIdleThrottleJack();
        bool IlluminationOffIsAllowed();
        bool NightVisionModeIsAllowed();
        HamJet::Types::HJTypes::PercentageShort AutopilotEngageLimit();

    }

}
