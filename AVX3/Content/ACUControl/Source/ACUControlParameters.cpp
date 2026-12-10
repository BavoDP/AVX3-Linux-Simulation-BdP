/// Manages the Parameters and Configuration from the Node Record for the other classes in this Node.
///

#include "ACUControlParameters.h"
#include "ACUControl.h"
#include "HJDataUtilities\Convert.h"

using namespace AVX3;
using namespace HamJet::Types;
using namespace HamJet::Data::Utilities;

// Local Configuration
DataItem<bool> ACUControlParameters::_rtcmIsFitted( false );
DataItem<HJTypes::GPSType> ACUControlParameters::_gpsType( HJTypes::GPSType::Invalid );

// AH Reference Parameters
DataItem<HJTypes::UnityScalarBipolarLong> ACUControlParameters::_ahReferenceQw( HJTypes::UnityScalarBipolarLong::NotFitted );
DataItem<HJTypes::UnityScalarBipolarLong> ACUControlParameters::_ahReferenceQx( HJTypes::UnityScalarBipolarLong::NotFitted );
DataItem<HJTypes::UnityScalarBipolarLong> ACUControlParameters::_ahReferenceQy( HJTypes::UnityScalarBipolarLong::NotFitted );
DataItem<HJTypes::UnityScalarBipolarLong> ACUControlParameters::_ahReferenceQz( HJTypes::UnityScalarBipolarLong::NotFitted );

// GPS Antenna Location Parameters
DataItem<HJTypes::LengthBipolar> ACUControlParameters::_gpsAntennaOffsetX( HJTypes::LengthBipolar::NotFitted );
DataItem<HJTypes::LengthBipolar> ACUControlParameters::_gpsAntennaOffsetY( HJTypes::LengthBipolar::NotFitted );
DataItem<HJTypes::LengthBipolar> ACUControlParameters::_gpsAntennaOffsetZ( HJTypes::LengthBipolar::NotFitted );

// GPS Baud Rate
// In general most GPS's use the Baud rate of 38k4 so this makes a good default
DataItem<HJTypes::FrequencyHigh> ACUControlParameters::_gpsPortBaudRate = Convert::IntegerTo<HJTypes::FrequencyHigh>( 38400 );

// Fault Thresholds Parameters
DataItem<HJTypes::DistanceSuperHighBipolarLong> ACUControlParameters::_positionJumpLimit( HJTypes::DistanceSuperHighBipolarLong::NotFitted );
DataItem<HJTypes::AngleDegrees> ACUControlParameters::_headingJumpLimit( HJTypes::AngleDegrees::NotFitted );
DataItem<HJTypes::AngularVelocityCoarse> ACUControlParameters::_netRotationalVelocityLimit( HJTypes::AngularVelocityCoarse::NotFitted );

// Maximum Velocity Parameters
// PENDING: Systems to define default values
DataItem<HJTypes::Velocity> ACUControlParameters::_maximumJETanchorSurgeVelocity( HJTypes::Velocity::NotFitted );
DataItem<HJTypes::Velocity> ACUControlParameters::_initialMaximumSwayVelocity( HJTypes::Velocity::NotFitted );
DataItem<HJTypes::AngularVelocity> ACUControlParameters::_initialMaximumYawVelocity( HJTypes::AngularVelocity::NotFitted );

// Vessel Characteristics Parameters
DataItem<HJTypes::LengthHigh> ACUControlParameters::_waterlineLength( HJTypes::LengthHigh::NotFitted );

// Advanced Controls Parameters
DataItem<HJTypes::SignalBipolar> ACUControlParameters::_zeroInputDeadband( HJTypes::SignalBipolar::NotFitted );
// Initial Gains Parameters
// PENDING: Systems to define default values
DataItem<HJTypes::VesselAxisControlGains> ACUControlParameters::_initialSurgeGains( { HJTypes::GainSuperHighLong::NotFitted,
                                                                                      HJTypes::GainTremendouslyHighLonger::NotFitted,
                                                                                      HJTypes::GainTremendouslyHighLonger::NotFitted,
                                                                                      HJTypes::GainSuperHighLong::NotFitted,
                                                                                      HJTypes::Ratio::NotFitted,
                                                                                      HJTypes::Ratio::NotFitted } );
DataItem<HJTypes::VesselAxisControlGains> ACUControlParameters::_initialSwayGains( { HJTypes::GainSuperHighLong::NotFitted,
                                                                                     HJTypes::GainTremendouslyHighLonger::NotFitted,
                                                                                     HJTypes::GainTremendouslyHighLonger::NotFitted,
                                                                                     HJTypes::GainSuperHighLong::NotFitted,
                                                                                     HJTypes::Ratio::NotFitted,
                                                                                     HJTypes::Ratio::NotFitted } );
DataItem<HJTypes::VesselAxisControlGains> ACUControlParameters::_initialYawGains( { HJTypes::GainSuperHighLong::NotFitted,
                                                                                    HJTypes::GainTremendouslyHighLonger::NotFitted,
                                                                                    HJTypes::GainTremendouslyHighLonger::NotFitted,
                                                                                    HJTypes::GainSuperHighLong::NotFitted,
                                                                                    HJTypes::Ratio::NotFitted,
                                                                                    HJTypes::Ratio::NotFitted } );

// Anti Sway Parameter
DataItem<HamJet::Types::HJTypes::GainSuperHighLong> ACUControlParameters::_antiSway( HJTypes::GainSuperHighLong::NotFitted );

// Vessel Dynamics Time Constants Parameters
DataItem<HamJet::Types::HJTypes::VesselAxisTimeIntervals> ACUControlParameters::_vesselSetPointFilterTimeConstants( { HJTypes::TimeInterval::NotFitted,
                                                                                                                      HJTypes::TimeInterval::NotFitted,
                                                                                                                      HJTypes::TimeInterval::NotFitted } );
DataItem<HamJet::Types::HJTypes::VesselAxisTimeIntervals> ACUControlParameters::_vesselVelocityFilterTimeConstants( { HJTypes::TimeInterval::NotFitted,
                                                                                                                      HJTypes::TimeInterval::NotFitted,
                                                                                                                      HJTypes::TimeInterval::NotFitted } );
DataItem<HamJet::Types::HJTypes::VesselAxisTimeIntervals> ACUControlParameters::_standardInputFilterTimeConstants( { HJTypes::TimeInterval::NotFitted,
                                                                                                                     HJTypes::TimeInterval::NotFitted,
                                                                                                                     HJTypes::TimeInterval::NotFitted } );
DataItem<HamJet::Types::HJTypes::VesselAxisTimeIntervals> ACUControlParameters::_threeAxisInputFilterTimeConstants( { HJTypes::TimeInterval::NotFitted,
                                                                                                                      HJTypes::TimeInterval::NotFitted,
                                                                                                                      HJTypes::TimeInterval::NotFitted } );

// GPS Error Parameters
// default hdop is 2.5% defined in AVX3_R1_MISC_051_AVX Faults.xlsx
DataItem<HJTypes::PercentageLowShort> ACUControlParameters::_hdopLimit( Convert::FloatTo<HJTypes::PercentageLowShort>( 2.5f ) );

DataItem<HJTypes::TimeIntervalUltraHigh> ACUControlParameters::_gpsMajorEventRecoverTime( Convert::ConstantTo<HJTypes::TimeIntervalUltraHigh>( 60 ) );
DataItem<HJTypes::TimeIntervalUltraHigh> ACUControlParameters::_gpsMinorEventRecoverTime( Convert::ConstantTo<HJTypes::TimeIntervalUltraHigh>( 15 ) );
DataItem<bool> ACUControlParameters::_sendExtendedVesselDynamicsMessages( false );

DataItem<HJTypes::Ratio> ACUControlParameters::_controllerEnvelopeProportion( HJTypes::Ratio::FromConstant( 1 ) );
DataItem<HJTypes::Ratio> ACUControlParameters::_fullThrustSteeringAllocationLimiterMargin( HJTypes::Ratio::FromConstant( 0 ) );

DataItem<HJTypes::Velocity> ACUControlParameters::_lowSpeedModeMaximumVelocity( HJTypes::Velocity::NotFitted );
DataItem<HJTypes::Velocity> ACUControlParameters::_highSpeedModeMinimumVelocity( HJTypes::Velocity::NotFitted );

void ACUControlParameters::Init()
{
    if ( ACUControl::NodeRecordExists() )
    {
        _rtcmIsFitted.Set( ACUControl::Configuration().Local.RTCMIsFitted );
        _gpsType.Set( ACUControl::Configuration().Local.GPSType );

        _ahReferenceQw.Set( ACUControl::Parameters().AHReference.Qw );
        _ahReferenceQx.Set( ACUControl::Parameters().AHReference.Qx );
        _ahReferenceQy.Set( ACUControl::Parameters().AHReference.Qy );
        _ahReferenceQz.Set( ACUControl::Parameters().AHReference.Qz );

        _gpsAntennaOffsetX.Set( ACUControl::Parameters().GPSAntennaLocation.OffsetX );
        _gpsAntennaOffsetY.Set( ACUControl::Parameters().GPSAntennaLocation.OffsetY );
        _gpsAntennaOffsetZ.Set( ACUControl::Parameters().GPSAntennaLocation.OffsetZ );

        _gpsPortBaudRate.Set( ACUControl::Parameters().GPSBaud.GPSBaudRate );

        _maximumJETanchorSurgeVelocity.Set( ACUControl::Parameters().MaximumVelocity.MaximumSurgeVelocity );
        _initialMaximumSwayVelocity.Set( ACUControl::Parameters().MaximumVelocity.InitialMaximumSwayVelocity );
        _initialMaximumYawVelocity.Set( ACUControl::Parameters().MaximumVelocity.InitialMaximumYawVelocity );

        _waterlineLength.Set( ACUControl::Parameters().VesselCharacteristics.WaterlineLength );

        _zeroInputDeadband.Set( ACUControl::Parameters().AdvancedControls.ZeroInputDeadband );
        _positionJumpLimit.Set( ACUControl::Parameters().AdvancedControls.PositionJumpLimit );
        _headingJumpLimit.Set( ACUControl::Parameters().AdvancedControls.HeadingJumpLimit );
        _netRotationalVelocityLimit.Set( ACUControl::Parameters().AdvancedControls.NetRotationalVelocityLimit );

        HJTypes::VesselAxisControlGains initialGains;
        initialGains.PositionKp = ACUControl::Parameters().InitialSurgeGains.PositionKp;
        initialGains.RateKp = ACUControl::Parameters().InitialSurgeGains.RateKp;
        initialGains.RateKi = ACUControl::Parameters().InitialSurgeGains.RateKi;
        initialGains.RateKaw = ACUControl::Parameters().InitialSurgeGains.RateKaw;
        initialGains.RateKfftb = HJTypes::Ratio::NotFitted;
        initialGains.RateKff = HJTypes::Ratio::NotFitted;
        _initialSurgeGains.Set( initialGains );

        initialGains.PositionKp = ACUControl::Parameters().InitialSwayGains.PositionKp;
        initialGains.RateKp = ACUControl::Parameters().InitialSwayGains.RateKp;
        initialGains.RateKi = ACUControl::Parameters().InitialSwayGains.RateKi;
        initialGains.RateKaw = ACUControl::Parameters().InitialSwayGains.RateKaw;
        initialGains.RateKfftb = HJTypes::Ratio::NotFitted;
        initialGains.RateKff = HJTypes::Ratio::NotFitted;
        _initialSwayGains.Set( initialGains );

        initialGains.PositionKp = ACUControl::Parameters().InitialYawGains.PositionKp;
        initialGains.RateKp = ACUControl::Parameters().InitialYawGains.RateKp;
        initialGains.RateKi = ACUControl::Parameters().InitialYawGains.RateKi;
        initialGains.RateKaw = ACUControl::Parameters().InitialYawGains.RateKaw;
        initialGains.RateKfftb = HJTypes::Ratio::NotFitted;
        initialGains.RateKff = HJTypes::Ratio::NotFitted;
        _initialYawGains.Set( initialGains );

        _antiSway.Set( ACUControl::Parameters().AntiSway.PositionKp );

        HJTypes::VesselAxisTimeIntervals timeConstants;
        timeConstants.Surge = ACUControl::Parameters().VesselSetPointFilterTimeConstants.Surge;
        timeConstants.Sway = ACUControl::Parameters().VesselSetPointFilterTimeConstants.Sway;
        timeConstants.Yaw = ACUControl::Parameters().VesselSetPointFilterTimeConstants.Yaw;
        _vesselSetPointFilterTimeConstants.Set( timeConstants );

        timeConstants.Surge = ACUControl::Parameters().VesselVelocityFilterTimeConstants.Surge;
        timeConstants.Sway = ACUControl::Parameters().VesselVelocityFilterTimeConstants.Sway;
        timeConstants.Yaw = ACUControl::Parameters().VesselVelocityFilterTimeConstants.Yaw;
        _vesselVelocityFilterTimeConstants.Set( timeConstants );

        timeConstants.Surge = ACUControl::Parameters().StandardInputFilterTimeConstants.Surge;
        timeConstants.Sway = ACUControl::Parameters().StandardInputFilterTimeConstants.Sway;
        timeConstants.Yaw = ACUControl::Parameters().StandardInputFilterTimeConstants.Yaw;
        _standardInputFilterTimeConstants.Set( timeConstants );

        timeConstants.Surge = ACUControl::Parameters().ThreeAxisInputFilterTimeConstants.Surge;
        timeConstants.Sway = ACUControl::Parameters().ThreeAxisInputFilterTimeConstants.Sway;
        timeConstants.Yaw = ACUControl::Parameters().ThreeAxisInputFilterTimeConstants.Yaw;
        _threeAxisInputFilterTimeConstants.Set( timeConstants );

        _hdopLimit.Set( ACUControl::Parameters().AdvancedControls.HDOPLimit );

        _gpsMajorEventRecoverTime.Set( ACUControl::Parameters().AdvancedControls.GPSMajorEventRecoveryTime );
        _gpsMinorEventRecoverTime.Set( ACUControl::Parameters().AdvancedControls.GPSMinorEventRecoveryTime );
        _sendExtendedVesselDynamicsMessages.Set( ACUControl::Parameters().AdvancedControls.SendExtendedVesselDynamicsMessages );

        _controllerEnvelopeProportion.Set( ACUControl::Parameters().AdvancedControls.ControllerEnvelopeProportion );
        _fullThrustSteeringAllocationLimiterMargin.Set( ACUControl::Parameters().AdvancedControls.FullThrustSteeringAllocationLimiterMargin );

        _lowSpeedModeMaximumVelocity.Set( ACUControl::Parameters().AdvancedControls.LowSpeedModeMaximumVelocity );
        _highSpeedModeMinimumVelocity.Set( ACUControl::Parameters().AdvancedControls.HighSpeedModeMinimumVelocity );
    }
    else
    {
        _rtcmIsFitted.ResetToDefault();
        _gpsType.ResetToDefault();

        _ahReferenceQw.ResetToDefault();
        _ahReferenceQx.ResetToDefault();
        _ahReferenceQy.ResetToDefault();
        _ahReferenceQz.ResetToDefault();

        _gpsAntennaOffsetX.ResetToDefault();
        _gpsAntennaOffsetY.ResetToDefault();
        _gpsAntennaOffsetZ.ResetToDefault();

        _gpsPortBaudRate.ResetToDefault();

        _positionJumpLimit.ResetToDefault();
        _headingJumpLimit.ResetToDefault();
        _netRotationalVelocityLimit.ResetToDefault();

        _maximumJETanchorSurgeVelocity.ResetToDefault();
        _initialMaximumSwayVelocity.ResetToDefault();
        _initialMaximumYawVelocity.ResetToDefault();

        _waterlineLength.ResetToDefault();

        _zeroInputDeadband.ResetToDefault();

        _initialSurgeGains.ResetToDefault();
        _initialSwayGains.ResetToDefault();
        _initialYawGains.ResetToDefault();
        _antiSway.ResetToDefault();

        _vesselSetPointFilterTimeConstants.ResetToDefault();
        _vesselVelocityFilterTimeConstants.ResetToDefault();
        _standardInputFilterTimeConstants.ResetToDefault();
        _threeAxisInputFilterTimeConstants.ResetToDefault();

        _hdopLimit.ResetToDefault();

        _gpsMajorEventRecoverTime.ResetToDefault();
        _gpsMinorEventRecoverTime.ResetToDefault();
        _sendExtendedVesselDynamicsMessages.ResetToDefault();

        _controllerEnvelopeProportion.ResetToDefault();
        _fullThrustSteeringAllocationLimiterMargin.ResetToDefault();

        _lowSpeedModeMaximumVelocity.ResetToDefault();
        _highSpeedModeMinimumVelocity.ResetToDefault();
    }
    // NOTE: Dependent classes expect this to be called EVEN if
    // the parameters are all left at their default values.
    NewParametersLoaded();
}

bool ACUControlParameters::RTCMIsFitted()
{
    return _rtcmIsFitted.Value();
}

HJTypes::GPSType ACUControlParameters::GPSType()
{
    return _gpsType.Value();
}

HJTypes::UnityScalarBipolarLong ACUControlParameters::AHReferenceQw()
{
    return _ahReferenceQw.Value();
}

HJTypes::UnityScalarBipolarLong ACUControlParameters::AHReferenceQx()
{
    return _ahReferenceQx.Value();
}

HJTypes::UnityScalarBipolarLong ACUControlParameters::AHReferenceQy()
{
    return _ahReferenceQy.Value();
}

HJTypes::UnityScalarBipolarLong ACUControlParameters::AHReferenceQz()
{
    return _ahReferenceQz.Value();
}

HJTypes::LengthBipolar ACUControlParameters::GPSAntennaOffsetX()
{
    return _gpsAntennaOffsetX.Value();
}

HJTypes::LengthBipolar ACUControlParameters::GPSAntennaOffsetY()
{
    return _gpsAntennaOffsetY.Value();
}

HJTypes::LengthBipolar ACUControlParameters::GPSAntennaOffsetZ()
{
    return _gpsAntennaOffsetZ.Value();
}


HJTypes::FrequencyHigh ACUControlParameters::GPSBaudRate()
{
    return _gpsPortBaudRate.Value();
}

HJTypes::Velocity ACUControlParameters::MaximumJETanchorSurgeVelocity()
{
    return _maximumJETanchorSurgeVelocity.Value();
}

HJTypes::Velocity ACUControlParameters::InitialMaximumSwayVelocity()
{
    return _initialMaximumSwayVelocity.Value();
}

HJTypes::AngularVelocity ACUControlParameters::InitialMaximumYawVelocity()
{
    return _initialMaximumYawVelocity.Value();
}
HJTypes::LengthHigh ACUControlParameters::WaterlineLength()
{
    return _waterlineLength.Value();
}

HJTypes::DistanceSuperHighBipolarLong ACUControlParameters::PositionJumpLimit()
{
    return _positionJumpLimit.Value();
}

HJTypes::AngleDegrees ACUControlParameters::HeadingJumpLimit()
{
    return _headingJumpLimit.Value();
}

HJTypes::AngularVelocityCoarse ACUControlParameters::NetRotationalVelocityLimit()
{
    return _netRotationalVelocityLimit.Value();
}

HJTypes::SignalBipolar ACUControlParameters::ZeroInputDeadband()
{
    return _zeroInputDeadband.Value();
}

HJTypes::VesselAxisControlGains ACUControlParameters::InitialSurgeGains()
{
    return _initialSurgeGains.Value();
}

HJTypes::VesselAxisControlGains ACUControlParameters::InitialSwayGains()
{
    return _initialSwayGains.Value();
}

HJTypes::VesselAxisControlGains ACUControlParameters::InitialYawGains()
{
    return _initialYawGains.Value();
}

HJTypes::GainSuperHighLong ACUControlParameters::AntiSway()
{
    return _antiSway.Value();
}

HJTypes::VesselAxisTimeIntervals ACUControlParameters::VesselSetPointFilterTimeConstants()
{
    return _vesselSetPointFilterTimeConstants.Value();
}

HJTypes::VesselAxisTimeIntervals ACUControlParameters::VesselVelocityFilterTimeConstants()
{
    return _vesselVelocityFilterTimeConstants.Value();
}

HJTypes::VesselAxisTimeIntervals ACUControlParameters::StandardInputFilterTimeConstants()
{
    return _standardInputFilterTimeConstants.Value();
}

HJTypes::VesselAxisTimeIntervals ACUControlParameters::ThreeAxisInputFilterTimeConstants()
{
    return _threeAxisInputFilterTimeConstants.Value();
}

HJTypes::PercentageLowShort ACUControlParameters::GPSHDOPLimit()
{
    return _hdopLimit.Value();
}

HJTypes::ValidatedUInt32 ACUControlParameters::GPSMajorEventRecoverTimeMS()
{
    return IsInRange( _gpsMajorEventRecoverTime.Value() ) ? ((uint32_t)Convert::IntegerTo<HJTypes::TimeIntervalUltraHigh>( _gpsMajorEventRecoverTime.Value() * 1000 ) ) : 60000;
}

HJTypes::ValidatedUInt32 ACUControlParameters::GPSMinorEventRecoverTimeMS()
{
    return IsInRange( _gpsMinorEventRecoverTime.Value() ) ? ( ( uint32_t)Convert::IntegerTo<HJTypes::TimeIntervalUltraHigh>( _gpsMinorEventRecoverTime.Value() * 1000 ) ) : 60000;
}

HJTypes::Ratio ACUControlParameters::ControllerEnvelopeProportion()
{
    return _controllerEnvelopeProportion.Value();
}

HJTypes::Ratio ACUControlParameters::FullThrustSteeringAllocationLimiterMargin()
{
    return _fullThrustSteeringAllocationLimiterMargin.Value();
}

HJTypes::Velocity ACUControlParameters::LowSpeedModeMaximumVelocity()
{
    return _lowSpeedModeMaximumVelocity.Value();
}

HJTypes::Velocity ACUControlParameters::HighSpeedModeMinimumVelocity()
{
    return _highSpeedModeMinimumVelocity.Value();
}

bool ACUControlParameters::SendExtendedVesselDynamicsMessages()
{
    return _sendExtendedVesselDynamicsMessages.Value();
}