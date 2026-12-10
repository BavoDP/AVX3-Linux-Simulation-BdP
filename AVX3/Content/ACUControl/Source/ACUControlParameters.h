/// Manages the Parameters and Configuration from the Node Record for the other classes in this Node.
///

#pragma once

// Includes
#include "DataItem.h"
#include "HJDataUtilities/Convert.h"


// Defines

// Types
namespace AVX3
{
    class ACUControlParameters
    {
    public:
        static void Init();

        // Local Configuration
        static bool RTCMIsFitted();
        static HamJet::Types::HJTypes::GPSType GPSType();

        // AH Reference Parameters
        static HamJet::Types::HJTypes::UnityScalarBipolarLong AHReferenceQw();
        static HamJet::Types::HJTypes::UnityScalarBipolarLong AHReferenceQx();
        static HamJet::Types::HJTypes::UnityScalarBipolarLong AHReferenceQy();
        static HamJet::Types::HJTypes::UnityScalarBipolarLong AHReferenceQz();

        // GPS Antenna Location Parameters
        static HamJet::Types::HJTypes::LengthBipolar GPSAntennaOffsetX();
        static HamJet::Types::HJTypes::LengthBipolar GPSAntennaOffsetY();
        static HamJet::Types::HJTypes::LengthBipolar GPSAntennaOffsetZ();

        static HamJet::Types::HJTypes::FrequencyHigh GPSBaudRate();

        // Maximum Velocity Parameters
        static HamJet::Types::HJTypes::Velocity MaximumJETanchorSurgeVelocity();
        static HamJet::Types::HJTypes::Velocity InitialMaximumSwayVelocity();
        static HamJet::Types::HJTypes::AngularVelocity InitialMaximumYawVelocity();

        // Vessel Characteristics Parameters
        static HamJet::Types::HJTypes::LengthHigh WaterlineLength();

        // Advanced Controls Parameters
        static HamJet::Types::HJTypes::SignalBipolar ZeroInputDeadband();
        static HamJet::Types::HJTypes::DistanceSuperHighBipolarLong PositionJumpLimit();
        static HamJet::Types::HJTypes::AngleDegrees HeadingJumpLimit();
        static HamJet::Types::HJTypes::AngularVelocityCoarse NetRotationalVelocityLimit();
        static HamJet::Types::HJTypes::PercentageLowShort GPSHDOPLimit();
        static HamJet::Types::HJTypes::ValidatedUInt32 GPSMajorEventRecoverTimeMS();
        static HamJet::Types::HJTypes::ValidatedUInt32 GPSMinorEventRecoverTimeMS();
        static bool SendExtendedVesselDynamicsMessages();

        // Initial Gains Parameters
        static HamJet::Types::HJTypes::VesselAxisControlGains InitialSurgeGains();
        static HamJet::Types::HJTypes::VesselAxisControlGains InitialSwayGains();
        static HamJet::Types::HJTypes::VesselAxisControlGains InitialYawGains();

        // Anti Sway Parameter
        static HamJet::Types::HJTypes::GainSuperHighLong AntiSway();

        // Vessel Dynamics Time Constants Parameters
        static HamJet::Types::HJTypes::VesselAxisTimeIntervals VesselSetPointFilterTimeConstants();
        static HamJet::Types::HJTypes::VesselAxisTimeIntervals VesselVelocityFilterTimeConstants();
        static HamJet::Types::HJTypes::VesselAxisTimeIntervals StandardInputFilterTimeConstants();
        static HamJet::Types::HJTypes::VesselAxisTimeIntervals ThreeAxisInputFilterTimeConstants();

        static HamJet::Types::HJTypes::Ratio ControllerEnvelopeProportion();
        static HamJet::Types::HJTypes::Ratio FullThrustSteeringAllocationLimiterMargin();

        static HamJet::Types::HJTypes::Velocity LowSpeedModeMaximumVelocity();
        static HamJet::Types::HJTypes::Velocity HighSpeedModeMinimumVelocity();

    private:
        // Private constructor as this is a static class
        ACUControlParameters() = delete;

        /// @attribute Trigger(NewParametersLoaded, Function)
        ///
        static void NewParametersLoaded();

        // Local Configuration
        static DataItem<bool> _rtcmIsFitted;
        static DataItem<HamJet::Types::HJTypes::GPSType> _gpsType;

        // AH Reference Parameters
        static DataItem<HamJet::Types::HJTypes::UnityScalarBipolarLong> _ahReferenceQw;
        static DataItem<HamJet::Types::HJTypes::UnityScalarBipolarLong> _ahReferenceQx;
        static DataItem<HamJet::Types::HJTypes::UnityScalarBipolarLong> _ahReferenceQy;
        static DataItem<HamJet::Types::HJTypes::UnityScalarBipolarLong> _ahReferenceQz;

        // GPS Antenna Location Parameters
        static DataItem<HamJet::Types::HJTypes::LengthBipolar> _gpsAntennaOffsetX;
        static DataItem<HamJet::Types::HJTypes::LengthBipolar> _gpsAntennaOffsetY;
        static DataItem<HamJet::Types::HJTypes::LengthBipolar> _gpsAntennaOffsetZ;

        // GPS Baud Rate
        static DataItem<HamJet::Types::HJTypes::FrequencyHigh> _gpsPortBaudRate;

        // Fault Thresholds Parameters
        static DataItem<HamJet::Types::HJTypes::DistanceSuperHighBipolarLong> _positionJumpLimit;
        static DataItem<HamJet::Types::HJTypes::AngleDegrees> _headingJumpLimit;
        static DataItem<HamJet::Types::HJTypes::AngularVelocityCoarse> _netRotationalVelocityLimit;

        // Maximum Velocity Parameters
        static DataItem<HamJet::Types::HJTypes::Velocity> _maximumJETanchorSurgeVelocity;
        static DataItem<HamJet::Types::HJTypes::Velocity> _initialMaximumSwayVelocity;
        static DataItem<HamJet::Types::HJTypes::AngularVelocity> _initialMaximumYawVelocity;
        // Vessel Characteristics Parameters
        static DataItem<HamJet::Types::HJTypes::LengthHigh> _waterlineLength;

        // Advanced Controls Parameters
        static DataItem<HamJet::Types::HJTypes::SignalBipolar> _zeroInputDeadband;
        static DataItem<HamJet::Types::HJTypes::PercentageLowShort> _hdopLimit;
        static DataItem<HamJet::Types::HJTypes::TimeIntervalUltraHigh> _gpsMajorEventRecoverTime;
        static DataItem<HamJet::Types::HJTypes::TimeIntervalUltraHigh> _gpsMinorEventRecoverTime;
        static DataItem<bool> _sendExtendedVesselDynamicsMessages;

        // Initial Gains Parameters
        static DataItem<HamJet::Types::HJTypes::VesselAxisControlGains> _initialSurgeGains;
        static DataItem<HamJet::Types::HJTypes::VesselAxisControlGains> _initialSwayGains;
        static DataItem<HamJet::Types::HJTypes::VesselAxisControlGains> _initialYawGains;

        // Anti Sway Parameter
        static DataItem<HamJet::Types::HJTypes::GainSuperHighLong> _antiSway;

        // Vessel Dynamics Time Constants Parameters
        static DataItem<HamJet::Types::HJTypes::VesselAxisTimeIntervals> _vesselSetPointFilterTimeConstants;
        static DataItem<HamJet::Types::HJTypes::VesselAxisTimeIntervals> _vesselVelocityFilterTimeConstants;
        static DataItem<HamJet::Types::HJTypes::VesselAxisTimeIntervals> _standardInputFilterTimeConstants;
        static DataItem<HamJet::Types::HJTypes::VesselAxisTimeIntervals> _threeAxisInputFilterTimeConstants;

        static DataItem<HamJet::Types::HJTypes::Ratio> _controllerEnvelopeProportion;
        static DataItem<HamJet::Types::HJTypes::Ratio> _fullThrustSteeringAllocationLimiterMargin;
        static DataItem<HamJet::Types::HJTypes::Velocity> _lowSpeedModeMaximumVelocity;
        static DataItem<HamJet::Types::HJTypes::Velocity> _highSpeedModeMinimumVelocity;
    };

}
// namespace AVX3
