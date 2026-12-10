/// Mocks the Parameters and Configuration in this Node for Unit Tests.
///
/// Not really a 'Mock' in the true sense of the word - just really provides an easy way for
/// us to change Parameters and get new values for them into the Unit Tests.
///
/// @file   MockACUControlParameters.cpp
/// @date   16/02/2018
///

#include "MockACUControlParameters.h"
#include "HJDataUtilities/Convert.h"


using namespace AVX3;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Types;

// Configuration
DataItem<bool> ACUControlParameters::_rtcmIsFitted(false);
bool MockACUControlParameters::RTCMIsFitted = false;

// AH Reference
DataItem<HJTypes::UnityScalarBipolarLong> ACUControlParameters::_ahReferenceQw( HJTypes::UnityScalarBipolarLong::NotFitted );
DataItem<HJTypes::UnityScalarBipolarLong> ACUControlParameters::_ahReferenceQx( HJTypes::UnityScalarBipolarLong::NotFitted );
DataItem<HJTypes::UnityScalarBipolarLong> ACUControlParameters::_ahReferenceQy( HJTypes::UnityScalarBipolarLong::NotFitted );
DataItem<HJTypes::UnityScalarBipolarLong> ACUControlParameters::_ahReferenceQz( HJTypes::UnityScalarBipolarLong::NotFitted );
HJTypes::UnityScalarBipolarLong MockACUControlParameters::AHReferenceQw = HJTypes::UnityScalarBipolarLong::NotFitted;
HJTypes::UnityScalarBipolarLong MockACUControlParameters::AHReferenceQx = HJTypes::UnityScalarBipolarLong::NotFitted;
HJTypes::UnityScalarBipolarLong MockACUControlParameters::AHReferenceQy = HJTypes::UnityScalarBipolarLong::NotFitted;
HJTypes::UnityScalarBipolarLong MockACUControlParameters::AHReferenceQz = HJTypes::UnityScalarBipolarLong::NotFitted;

// GPS Antenna Location
DataItem<HJTypes::LengthBipolar> ACUControlParameters::_gpsAntennaOffsetX( HJTypes::LengthBipolar::NotFitted );
DataItem<HJTypes::LengthBipolar> ACUControlParameters::_gpsAntennaOffsetY( HJTypes::LengthBipolar::NotFitted );
DataItem<HJTypes::LengthBipolar> ACUControlParameters::_gpsAntennaOffsetZ( HJTypes::LengthBipolar::NotFitted );
// Mock a 20m long antenna directly above the centre of the boat
HJTypes::LengthBipolar MockACUControlParameters::GPSAntennaOffsetX = Convert::ConstantTo<HJTypes::LengthBipolar>( 0 );
HJTypes::LengthBipolar MockACUControlParameters::GPSAntennaOffsetY = Convert::ConstantTo<HJTypes::LengthBipolar>( 0 );
HJTypes::LengthBipolar MockACUControlParameters::GPSAntennaOffsetZ = Convert::ConstantTo<HJTypes::LengthBipolar>( -20 );

// PENDING:(WLF:) "Alarms" name taken direct from blueARROW - better name required...
// Alarms
DataItem<HJTypes::DistanceSuperHighBipolarLong> ACUControlParameters::_positionJumpLimit( HJTypes::DistanceSuperHighBipolarLong::NotFitted );
DataItem<HJTypes::AngleDegrees> ACUControlParameters::_headingJumpLimit( HJTypes::AngleDegrees::NotFitted );
HJTypes::DistanceSuperHighBipolarLong MockACUControlParameters::PositionJumpLimit = Convert::ConstantTo<HJTypes::DistanceSuperHighBipolarLong>( 20 );
HJTypes::AngleDegrees MockACUControlParameters::HeadingJumpLimit = Convert::ConstantTo<HJTypes::AngleDegrees>( 90 );

// Vessel Characteristics Parameters
DataItem<HJTypes::LengthHigh> ACUControlParameters::_waterlineLength(HJTypes::LengthHigh::NotFitted);
HJTypes::LengthHigh MockACUControlParameters::WaterlineLength = Convert::ConstantTo<HJTypes::LengthHigh>( 10 );

// Advanced Controls Parameters
DataItem<HJTypes::SignalBipolar> ACUControlParameters::_zeroInputDeadband(HJTypes::SignalBipolar::NotFitted);
HJTypes::SignalBipolar MockACUControlParameters::ZeroInputDeadband = Convert::ConstantTo<HJTypes::SignalBipolar>( 10 );


void ACUControlParameters::Init()
{
    _rtcmIsFitted.Set( MockACUControlParameters::RTCMIsFitted );

    _ahReferenceQw.Set( MockACUControlParameters::AHReferenceQw );
    _ahReferenceQx.Set( MockACUControlParameters::AHReferenceQx );
    _ahReferenceQy.Set( MockACUControlParameters::AHReferenceQy );
    _ahReferenceQz.Set( MockACUControlParameters::AHReferenceQz );

    _gpsAntennaOffsetX.Set( MockACUControlParameters::GPSAntennaOffsetX );
    _gpsAntennaOffsetY.Set( MockACUControlParameters::GPSAntennaOffsetY );
    _gpsAntennaOffsetZ.Set( MockACUControlParameters::GPSAntennaOffsetZ );

    _positionJumpLimit.Set( MockACUControlParameters::PositionJumpLimit );
    _headingJumpLimit.Set( MockACUControlParameters::HeadingJumpLimit );

    _waterlineLength.Set( MockACUControlParameters::WaterlineLength );

    _zeroInputDeadband.Set( MockACUControlParameters::ZeroInputDeadband );

    NewParametersLoaded();
}

bool ACUControlParameters::RTCMIsFitted()
{
    return _rtcmIsFitted.Value();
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

HJTypes::DistanceSuperHighBipolarLong ACUControlParameters::PositionJumpLimit()
{
    return _positionJumpLimit.Value();
}

HJTypes::AngleDegrees ACUControlParameters::HeadingJumpLimit()
{
    return _headingJumpLimit.Value();
}

HJTypes::LengthHigh ACUControlParameters::WaterlineLength()
{
    return _waterlineLength.Value();
}

HJTypes::SignalBipolar ACUControlParameters::ZeroInputDeadband()
{
    return _zeroInputDeadband.Value();
}
