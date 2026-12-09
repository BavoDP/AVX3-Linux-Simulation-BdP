/// Manages the Measurements for the other classes in this Node.
///

#include "ACUControlMeasurements.h"
#include "ACUControlParameters.h"
#include "MembershipManager.h"
#include "OperatingConditionManager.h"
#include "Utilities.h"
#include "HJNetworkComms/NetworkService.h"
#include "HJDataUtilities/Convert.h"
#include "HamRTime/Math/Math.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Macros.h"

using namespace AVX3;
using namespace AVX3::Utilities;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Types;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Protocols;
using namespace HamJet::RTE::Math;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::DataAccess;
using namespace HamJet::Comms;
using namespace HamJet::Comms::Network;


// GPS Characteristics
DataItems<char, AVX3Protocol::GPSCharacteristics::SoftwareVersionCapacity> ACUControlMeasurements::_gpsSoftwareVersion( NULL );
bool ACUControlMeasurements::_gpsSoftwareVersionIsPermanent = false;

// Vessel Thrust Allocation Envelopes (indexed by Control Allocation Method)
DataItems<HJTypes::VesselThrustAllocationEnvelope, (uint8_t)HJTypes::ControlAllocationMethod::Count>
             ACUControlMeasurements::_vesselThrustAllocationEnvelopes( { HJTypes::ThrustTremendouslyHighLonger::NotFitted,
                                                                         HJTypes::ThrustTremendouslyHighLonger::NotFitted,
                                                                         HJTypes::TorqueTremendouslyHighLonger::NotFitted,
                                                                         HJTypes::ThrustTremendouslyHighLonger::NotFitted } );

bool ACUControlMeasurements::_vesselThrustAllocationEnvelopesArePermanent[(uint8_t)HJTypes::ControlAllocationMethod::Count] = { false };

// Vessel Kinematics Measurements
DataItem<HJTypes::LengthBipolar> ACUControlMeasurements::_gpsAntennaOffsetX( HJTypes::LengthBipolar::NotFitted );
DataItem<HJTypes::LengthBipolar> ACUControlMeasurements::_gpsAntennaOffsetY( HJTypes::LengthBipolar::NotFitted );
DataItem<HJTypes::LengthBipolar> ACUControlMeasurements::_gpsAntennaOffsetZ( HJTypes::LengthBipolar::NotFitted );

DataItem<HJTypes::TimeInterval> ACUControlMeasurements::_latitudeDelay( Convert::ConstantTo< HJTypes::TimeInterval>( 0 ) );
DataItem<HJTypes::TimeInterval> ACUControlMeasurements::_longitudeDelay( Convert::ConstantTo< HJTypes::TimeInterval>( 0 ) );
DataItem<HJTypes::TimeInterval> ACUControlMeasurements::_rollDelay( Convert::ConstantTo< HJTypes::TimeInterval>( 0 ) );
DataItem<HJTypes::TimeInterval> ACUControlMeasurements::_pitchDelay( Convert::ConstantTo< HJTypes::TimeInterval>( 0 ) );
DataItem<HJTypes::TimeInterval> ACUControlMeasurements::_yawDelay( Convert::ConstantTo< HJTypes::TimeInterval>( 0 ) );
DataItem<HJTypes::TimeInterval> ACUControlMeasurements::_rollVelocityDelay( Convert::ConstantTo< HJTypes::TimeInterval>( 0 ) );
DataItem<HJTypes::TimeInterval> ACUControlMeasurements::_pitchVelocityDelay( Convert::ConstantTo< HJTypes::TimeInterval>( 0 ) );
DataItem<HJTypes::TimeInterval> ACUControlMeasurements::_yawVelocityDelay( Convert::ConstantTo< HJTypes::TimeInterval>( 0 ) );
DataItem<HJTypes::TimeInterval> ACUControlMeasurements::_northVelocityDelay( Convert::ConstantTo< HJTypes::TimeInterval>( 0 ) );
DataItem<HJTypes::TimeInterval> ACUControlMeasurements::_eastVelocityDelay( Convert::ConstantTo< HJTypes::TimeInterval>( 0 ) );

DataItem<HJTypes::TimeInterval> ACUControlMeasurements::_rollFilterTimeConstant( Convert::ConstantTo< HJTypes::TimeInterval>( 0 ) );
DataItem<HJTypes::TimeInterval> ACUControlMeasurements::_pitchFilterTimeConstant( Convert::ConstantTo< HJTypes::TimeInterval>( 0 ) );
DataItem<HJTypes::TimeInterval> ACUControlMeasurements::_rollVelocityFilterTimeConstant( Convert::ConstantTo< HJTypes::TimeInterval>( 0 ) );
DataItem<HJTypes::TimeInterval> ACUControlMeasurements::_pitchVelocityFilterTimeConstant( Convert::ConstantTo< HJTypes::TimeInterval>( 0 ) );
DataItem<HJTypes::TimeInterval> ACUControlMeasurements::_northVelocityFilterTimeConstant( Convert::ConstantTo< HJTypes::TimeInterval>( 0 ) );
DataItem<HJTypes::TimeInterval> ACUControlMeasurements::_eastVelocityFilterTimeConstant( Convert::ConstantTo< HJTypes::TimeInterval>( 0 ) );
bool ACUControlMeasurements::_vesselKinematicsMeasurementsArePermanent = false;

// Vessel Dynamics Time Constants
DataItem<HJTypes::VesselAxisTimeIntervals> ACUControlMeasurements::_vesselSetPointFilterTimeConstants( { HJTypes::TimeInterval::NotFitted,
                                                                                                         HJTypes::TimeInterval::NotFitted,
                                                                                                         HJTypes::TimeInterval::NotFitted } );
DataItem<HJTypes::VesselAxisTimeIntervals> ACUControlMeasurements::_vesselVelocityFilterTimeConstants( { HJTypes::TimeInterval::NotFitted,
                                                                                                         HJTypes::TimeInterval::NotFitted,
                                                                                                         HJTypes::TimeInterval::NotFitted } );
DataItem<HJTypes::VesselAxisTimeIntervals> ACUControlMeasurements::_threeAxisInputFilterTimeConstants( { HJTypes::TimeInterval::NotFitted,
                                                                                                         HJTypes::TimeInterval::NotFitted,
                                                                                                         HJTypes::TimeInterval::NotFitted } );

// Vessel Velocity Maximums
DataItem<HJTypes::Velocity> ACUControlMeasurements::_maximumSurgeAheadVelocity( HJTypes::Velocity::NotFitted );
DataItem<HJTypes::Velocity> ACUControlMeasurements::_maximumSurgeAsternVelocity( HJTypes::Velocity::NotFitted );
DataItem<HJTypes::Velocity> ACUControlMeasurements::_maximumSwayVelocity( HJTypes::Velocity::NotFitted );
DataItem<HJTypes::AngularVelocity> ACUControlMeasurements::_maximumYawVelocity( HJTypes::AngularVelocity::NotFitted );
bool ACUControlMeasurements::_velocityMeasurementsArePermanent = false;

// Axis Controller Coefficients
DataItem<HJTypes::VesselAxisControlGains> ACUControlMeasurements::_surgeGains( { HJTypes::GainSuperHighLong::NotFitted,
                                                                                 HJTypes::GainTremendouslyHighLonger::NotFitted,
                                                                                 HJTypes::GainTremendouslyHighLonger::NotFitted,
                                                                                 HJTypes::GainSuperHighLong::NotFitted,
                                                                                 HJTypes::Ratio::NotFitted,
                                                                                 HJTypes::Ratio::NotFitted } );
DataItem<HJTypes::VesselAxisControlGains> ACUControlMeasurements::_swayGains( { HJTypes::GainSuperHighLong::NotFitted,
                                                                                HJTypes::GainTremendouslyHighLonger::NotFitted,
                                                                                HJTypes::GainTremendouslyHighLonger::NotFitted,
                                                                                HJTypes::GainSuperHighLong::NotFitted,
                                                                                HJTypes::Ratio::NotFitted,
                                                                                HJTypes::Ratio::NotFitted } );
DataItem<HJTypes::VesselAxisControlGains> ACUControlMeasurements::_yawGains( { HJTypes::GainSuperHighLong::NotFitted,
                                                                               HJTypes::GainTremendouslyHighLonger::NotFitted,
                                                                               HJTypes::GainTremendouslyHighLonger::NotFitted,
                                                                               HJTypes::GainSuperHighLong::NotFitted,
                                                                               HJTypes::Ratio::NotFitted,
                                                                               HJTypes::Ratio::NotFitted } );
bool ACUControlMeasurements::_surgeCoefficientsArePermanent = false;
bool ACUControlMeasurements::_swayCoefficientsArePermanent = false;
bool ACUControlMeasurements::_yawCoefficientsArePermanent = false;


void ACUControlMeasurements::Init()
{
    // This is meant to just initialise the *class* - NOT to load any Measurements.
    if ( !Exists() )
    {
        static ACUControlMeasurements theInstance;

        theInstance._status = ErrorNo::ErrorOK;
        Trace::WriteLine( "%s: ", __FUNCTION__ );
    }
}

void ACUControlMeasurements::Setup()
{
    Trace::WriteLineIf( _Trace, "%s: ", __FUNCTION__ );

    Measurements::SetUp( MeasurementsFunction::ACUControl );
}


const char* ACUControlMeasurements::GPSSoftwareVersion()
{
    return _gpsSoftwareVersion.Values();
}

HJTypes::VesselThrustAllocationEnvelope ACUControlMeasurements::VesselThrustAllocationEnvelope( HJTypes::ControlAllocationMethod allocationMethod )
{
    // It's fine if the ControlAllocationMethod is Invalid, Value will just return the default value
    return _vesselThrustAllocationEnvelopes.Value( (uint8_t) allocationMethod );
}

HJTypes::VesselThrustAllocationEnvelope ACUControlMeasurements::ControllerThrustAllocationEnvelope( HJTypes::ControlAllocationMethod allocationMethod )
{
    HJTypes::VesselThrustAllocationEnvelope controllerThrust = ACUControlMeasurements::VesselThrustAllocationEnvelope( allocationMethod );
    const auto thrustScalingRatio = ACUControlParameters::ControllerEnvelopeProportion();
    controllerThrust.SurgeAheadMax = Convert::MultiplyByRatioWithGuaranteedRange( controllerThrust.SurgeAheadMax, thrustScalingRatio );
    controllerThrust.SurgeAsternMax = Convert::MultiplyByRatioWithGuaranteedRange( controllerThrust.SurgeAsternMax, thrustScalingRatio );
    controllerThrust.SwayMax = Convert::MultiplyByRatioWithGuaranteedRange( controllerThrust.SwayMax, thrustScalingRatio );
    controllerThrust.YawMax = Convert::MultiplyByRatioWithGuaranteedRange( controllerThrust.YawMax, thrustScalingRatio );

    return controllerThrust;
}

HJTypes::LengthBipolar ACUControlMeasurements::GPSAntennaOffsetX()
{
    // Use initial parameter value if measured value has not been set.
    if ( _gpsAntennaOffsetX.IsDefault() )
    {
        // PENDING: JS - CAP once CAP is done these should be able to be combined into one
        return ACUControlParameters::GPSAntennaOffsetX();
    }
    else
    {
        return _gpsAntennaOffsetX.Value();
    }
}

HJTypes::LengthBipolar ACUControlMeasurements::GPSAntennaOffsetY()
{
    // Use initial parameter value if measured value has not been set.
    if ( _gpsAntennaOffsetY.IsDefault() )
    {
        // PENDING: JS - CAP once CAP is done these should be able to be combined into one
        return ACUControlParameters::GPSAntennaOffsetY();
    }
    else
    {
        return _gpsAntennaOffsetY.Value();
    }
}

HJTypes::LengthBipolar ACUControlMeasurements::GPSAntennaOffsetZ()
{
    // Use initial parameter value if measured value has not been set.
    if ( _gpsAntennaOffsetZ.IsDefault() )
    {
        // PENDING: JS - CAP once CAP is done these should be able to be combined into one
        return ACUControlParameters::GPSAntennaOffsetZ();
    }
    else
    {
        return _gpsAntennaOffsetZ.Value();
    }
}

HJTypes::TimeInterval ACUControlMeasurements::LatitudeDelay()
{
    return _latitudeDelay.Value();
}

HJTypes::TimeInterval ACUControlMeasurements::LongitudeDelay()
{
    return _longitudeDelay.Value();
}

HJTypes::TimeInterval ACUControlMeasurements::RollDelay()
{
    return _rollDelay.Value();
}

HJTypes::TimeInterval ACUControlMeasurements::PitchDelay()
{
    return _pitchDelay.Value();
}

HJTypes::TimeInterval ACUControlMeasurements::YawDelay()
{
    return _yawDelay.Value();
}

HJTypes::TimeInterval ACUControlMeasurements::RollVelocityDelay()
{
    return _rollVelocityDelay.Value();
}

HJTypes::TimeInterval ACUControlMeasurements::PitchVelocityDelay()
{
    return _pitchVelocityDelay.Value();
}

HJTypes::TimeInterval ACUControlMeasurements::YawVelocityDelay()
{
    return _yawVelocityDelay.Value();
}

HJTypes::TimeInterval ACUControlMeasurements::NorthVelocityDelay()
{
    return _northVelocityDelay.Value();
}

HJTypes::TimeInterval ACUControlMeasurements::EastVelocityDelay()
{
    return _eastVelocityDelay.Value();
}

HJTypes::TimeInterval ACUControlMeasurements::RollFilterTimeConstant()
{
    return _rollFilterTimeConstant.Value();
}

HJTypes::TimeInterval ACUControlMeasurements::PitchFilterTimeConstant()
{
    return _pitchFilterTimeConstant.Value();
}

HJTypes::TimeInterval ACUControlMeasurements::RollVelocityFilterTimeConstant()
{
    return _rollVelocityFilterTimeConstant.Value();
}

HJTypes::TimeInterval ACUControlMeasurements::PitchVelocityFilterTimeConstant()
{
    return _pitchVelocityFilterTimeConstant.Value();
}

HJTypes::TimeInterval ACUControlMeasurements::NorthVelocityFilterTimeConstant()
{
    return _northVelocityFilterTimeConstant.Value();
}

HJTypes::TimeInterval ACUControlMeasurements::EastVelocityFilterTimeConstant()
{
    return _eastVelocityFilterTimeConstant.Value();
}

HJTypes::Velocity ACUControlMeasurements::MaximumSurgeAheadVelocity()
{
    // Use initial parameter value if measured value has not been set.
    if ( _maximumSurgeAheadVelocity.IsDefault() )
    {
        return ACUControlParameters::MaximumJETanchorSurgeVelocity();
    }
    else
    {
        return _maximumSurgeAheadVelocity.Value();
    }
}

HJTypes::Velocity ACUControlMeasurements::MaximumSurgeAsternVelocity()
{
    // Use initial parameter value if measured value has not been set.
    if ( _maximumSurgeAsternVelocity.IsDefault() )
    {
        return ACUControlParameters::MaximumJETanchorSurgeVelocity();
    }
    else
    {
        return _maximumSurgeAsternVelocity.Value();
    }
}

HJTypes::Velocity ACUControlMeasurements::MaximumSwayVelocity()
{
    // Use initial parameter value if measured value has not been set.
    if ( _maximumSwayVelocity.IsDefault() )
    {
        return ACUControlParameters::InitialMaximumSwayVelocity();
    }
    else
    {
        return _maximumSwayVelocity.Value();
    }
}

HJTypes::AngularVelocity ACUControlMeasurements::MaximumYawVelocity()
{
    // Use initial parameter value if measured value has not been set.
    if ( _maximumYawVelocity.IsDefault() )
    {
        return ACUControlParameters::InitialMaximumYawVelocity();
    }
    else
    {
        return _maximumYawVelocity.Value();
    }
}

HJTypes::VesselAxisControlGains ACUControlMeasurements::SurgeGains()
{
    // Use initial parameter value if measured value has not been set.
    if ( _surgeGains.IsDefault() )
    {
        return ACUControlParameters::InitialSurgeGains();
    }
    else
    {
        return _surgeGains.Value();
    }
}

HJTypes::VesselAxisControlGains ACUControlMeasurements::SwayGains()
{
    // Use initial parameter value if measured value has not been set.
    if ( _swayGains.IsDefault() )
    {
        return ACUControlParameters::InitialSwayGains();
    }
    else
    {
        return _swayGains.Value();
    }
}

HJTypes::VesselAxisControlGains ACUControlMeasurements::YawGains()
{
    // Use initial parameter value if measured value has not been set.
    if ( _yawGains.IsDefault() )
    {
        return ACUControlParameters::InitialYawGains();
    }
    else
    {
        return _yawGains.Value();
    }
}

HJTypes::VesselAxisTimeIntervals ACUControlMeasurements::VesselSetPointFilterTimeConstants()
{
    // Use initial parameter value if measured value has not been set.
    if ( _vesselSetPointFilterTimeConstants.IsDefault() )
    {
        // PENDING: JS - CAP once CAP is done these should be able to be combined into one
        return ACUControlParameters::VesselSetPointFilterTimeConstants();
    }
    else
    {
        return _vesselSetPointFilterTimeConstants.Value();
    }
}

HJTypes::VesselAxisTimeIntervals ACUControlMeasurements::VesselVelocityFilterTimeConstants()
{
    // Use initial parameter value if measured value has not been set.
    if ( _vesselVelocityFilterTimeConstants.IsDefault() )
    {
        // PENDING: JS - CAP once CAP is done these should be able to be combined into one
        return ACUControlParameters::VesselVelocityFilterTimeConstants();
    }
    else
    {
        return _vesselVelocityFilterTimeConstants.Value();
    }
}

HJTypes::VesselAxisTimeIntervals ACUControlMeasurements::ThreeAxisInputFilterTimeConstants()
{
    // Use initial parameter value if measured value has not been set.
    if ( _threeAxisInputFilterTimeConstants.IsDefault() )
    {
        // PENDING: JS - CAP once CAP is done these should be able to be combined into one
        return ACUControlParameters::ThreeAxisInputFilterTimeConstants();
    }
    else
    {
        return _threeAxisInputFilterTimeConstants.Value();
    }
}


bool ACUControlMeasurements::HandleGPSCharacteristicsRequest( NetworkPortReference sourceNetwork,
                                                              ISO11783Protocol::Address sourceAddress,
                                                              ISO11783Protocol::AcknowledgementMessage& ack )
{
    // There are no fields that need to be set for this Request, so don't even bother unpacking the parameter
    // pair fields

    bool sendAck = true;

    Trace::WriteLineIf( _Trace, "%s: ", __FUNCTION__ );

    AVX3Protocol::GPSCharacteristics gpsCharacteristicsMsg( _gpsSoftwareVersionIsPermanent, (const uint8_t*)_gpsSoftwareVersion.Values(),
                                                            AVX3Protocol::GPSCharacteristics::SoftwareVersionCapacity );

    if ( NetworkService::Send( &gpsCharacteristicsMsg, sourceNetwork, sourceAddress ) )
    {
        // We've sent the Response - DON'T send the Ack
        sendAck = false;
    }

    return sendAck;
}

bool ACUControlMeasurements::HandleGPSCharacteristicsCommand( const AVX3Protocol::GPSCharacteristicsParameterPairs& fields,
                                                              NMEA2000Protocol::AcknowledgeGroupFunction& ack )
{
    if ( fields.Number() < fields.MaxNumber() )
    {
        // Haven't got everything we need...
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorIncompleteParameters;
    }
    else if ( !MembershipManager::IsOverridden() )
    {
        // Commanding measurements, but not Overridden...
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::AccessDenied;
    }
    else
    {
        // All good! Do that thang...
        // Assume success...
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::NoErrorAckOK;

        // All fields are relevant, we don't need to load prior values to handle non-relevant fields:
        AVX3Protocol::GPSCharacteristics values;
        fields.ApplyRelevantFieldsToParameterGroup( values );

        if ( fields.ValuesArePermanent.GetValue() )
        {
            File::FileID fileID = HJ_FILEID_FROM_PGN( values.PGN() );

            // Save to file if values are permanent (also updates the Generation)
            if ( !SavePGtoFile( fileID, values ) )
            {
                ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorUnknown;
            }
        }

        if ( ack.PGNErrorCode == NMEA2000Types::ErrorCodesAcknowledgement::NoErrorAckOK )
        {
            ApplyMeasurements( values );
            // Fire our trigger to inform the rest of the node of the change
            MeasurementsUpdated();
        }
    }

    // This is a Command - we ALWAYS send an Ack
    return true;
}


bool ACUControlMeasurements::HandleVesselThrustAllocationEnvelopeRequest( const AVX3Protocol::VesselThrustAllocationEnvelopeParameterPairs& fields,
                                                                          NetworkPortReference sourceNetwork,
                                                                          ISO11783Protocol::Address sourceAddress,
                                                                          NMEA2000Protocol::AcknowledgeGroupFunction& ack )
{
    bool sendAck = true;

    if ( fields.ControlAllocationMethod.IsRelevant() )
    {
        HJTypes::ControlAllocationMethod allocationMethod = fields.ControlAllocationMethod.GetValue();
        if ( allocationMethod >= HJTypes::ControlAllocationMethod::Count )
        {
            // Index out of range!
            ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorInvalidParameter;
        }
        else
        {
            HJTypes::VesselThrustAllocationEnvelope envelope = VesselThrustAllocationEnvelope( allocationMethod );

            bool permanent = _vesselThrustAllocationEnvelopesArePermanent[(uint8_t)allocationMethod];
            AVX3Protocol::VesselThrustAllocationEnvelope response( allocationMethod,
                                                                   permanent,
                                                                   // PENDING: BT merge.
                                                                   // For now, return NotFitted, identical to the prior fill behaviour.
                                                                   HJTypes::SwayAllocationMethod::NotFitted,
                                                                   envelope.SurgeAsternMax,
                                                                   envelope.SwayMax,
                                                                   envelope.YawMax,
                                                                   envelope.SurgeAheadMax );

            NetworkService::Send( &response, sourceNetwork, sourceAddress );

            // We've sent the Response - DON'T send the Ack
            sendAck = false;
        }
    }
    else
    {
        // Leave the ack as whatever the default was - other handlers may want to set
        // something specific...
    }

    return sendAck;
}

bool ACUControlMeasurements::HandleVesselThrustAllocationEnvelopeCommand( const AVX3Protocol::VesselThrustAllocationEnvelopeParameterPairs& fields,
                                                                          NMEA2000Protocol::AcknowledgeGroupFunction& ack )
{
    // PENDING: BT merge will additionally require SwayAllocationMethod to be relevant.
    // For now, we ignore that field and tolerate it regardless of whether it is relevant or irrelevant.
    // Even if it's relevant, we ignore it and store NotFitted, identical to prior behaviour.
    if ( !fields.ControlAllocationMethod.IsRelevant() ||
         !fields.ValuesArePermanent.IsRelevant() ||
         !fields.SurgeAsternMax.IsRelevant() ||
         !fields.SwayMax.IsRelevant() ||
         !fields.YawMax.IsRelevant() ||
         !fields.SurgeAheadMax.IsRelevant() ||
         !fields.ValuesArePermanent.IsRelevant() )
    {
        // Haven't got everything we need...
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorIncompleteParameters;
    }
    else if ( !MembershipManager::IsOverridden() )
    {
        // Commanding measurements, but not Overridden...
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::AccessDenied;
    }
    else
    {
        // All good! Do that thang...
        // Assume success...
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::NoErrorAckOK;

        if (fields.ControlAllocationMethod.GetValue() >= HJTypes::ControlAllocationMethod::Count)
        {
            // Index out of range!
            ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorInvalidParameter;
        }
        else
        {
            AVX3Protocol::VesselThrustAllocationEnvelope values(
                fields.ControlAllocationMethod.GetValue(),
                fields.ValuesArePermanent.GetValue(),
                // PENDING: BT merge.
                // For now, fill with NotFitted, identical to the prior fill behaviour.
                HJTypes::SwayAllocationMethod::NotFitted,
                fields.SurgeAsternMax.GetValue(),
                fields.SwayMax.GetValue(),
                fields.YawMax.GetValue(),
                fields.SurgeAheadMax.GetValue() );

            if ( fields.ValuesArePermanent.GetValue() )
            {
                File::FileID fileID = HJ_FILEID_FROM_PGN_AND_QUALIFIER( AVX3Protocol::PGNVesselThrustAllocationEnvelope,
                                                                        values.ControlAllocationMethod );

                // Save to file if values are permanent (also updates the Generation)
                if ( !SavePGtoFile( fileID, values ) )
                {
                    ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorUnknown;
                }
            }
            if ( ack.PGNErrorCode == NMEA2000Types::ErrorCodesAcknowledgement::NoErrorAckOK )
            {
                ApplyMeasurements( values );
                // Fire our trigger to inform the rest of the node of the change
                MeasurementsUpdated();
            }
        }
    }

    // This is a Command - we ALWAYS send an Ack
    return true;
}

bool ACUControlMeasurements::HandleVesselKinematicsMeasurementsRequest( NetworkPortReference sourceNetwork,
                                                                        ISO11783Protocol::Address sourceAddress,
                                                                        ISO11783Protocol::AcknowledgementMessage& ack )
{
    bool sendAck = true;
    Trace::WriteLineIf( _Trace, "%s: ", __FUNCTION__ );
    AVX3Protocol::VesselKinematicsMeasurements response;
    response.ValuesArePermanent = _vesselKinematicsMeasurementsArePermanent;
    response.GPSAntennaOffsetX = GPSAntennaOffsetX();
    response.GPSAntennaOffsetY = GPSAntennaOffsetY();
    response.GPSAntennaOffsetZ = GPSAntennaOffsetZ();
    response.LatitudeDelay = LatitudeDelay();
    response.LongitudeDelay = LongitudeDelay();
    response.RollDelay = RollDelay();
    response.PitchDelay = PitchDelay();
    response.YawDelay = YawDelay();
    response.RollVelocityDelay = RollVelocityDelay();
    response.PitchVelocityDelay = PitchVelocityDelay();
    response.YawVelocityDelay = YawVelocityDelay();
    response.NorthVelocityDelay = NorthVelocityDelay();
    response.EastVelocityDelay = EastVelocityDelay();
    response.RollFilterTimeConstant = RollFilterTimeConstant();
    response.PitchFilterTimeConstant = PitchFilterTimeConstant();
    response.RollVelocityFilterTimeConstant = RollVelocityFilterTimeConstant();
    response.PitchVelocityFilterTimeConstant = PitchVelocityFilterTimeConstant();
    response.NorthVelocityFilterTimeConstant = NorthVelocityFilterTimeConstant();
    response.EastVelocityFilterTimeConstant = EastVelocityFilterTimeConstant();
    response.VesselSetPointSurgeFilterTimeConstant = VesselSetPointFilterTimeConstants().Surge;
    response.VesselSetPointSwayFilterTimeConstant = VesselSetPointFilterTimeConstants().Sway;
    response.VesselSetPointYawFilterTimeConstant = VesselSetPointFilterTimeConstants().Yaw;
    response.VesselVelocitySurgeFilterTimeConstant = VesselVelocityFilterTimeConstants().Surge;
    response.VesselVelocitySwayFilterTimeConstant = VesselVelocityFilterTimeConstants().Sway;
    response.VesselVelocityYawFilterTimeConstant = VesselVelocityFilterTimeConstants().Yaw;
    response.ThreeAxisInputSurgeFilterTimeConstant = ThreeAxisInputFilterTimeConstants().Surge;
    response.ThreeAxisInputSwayFilterTimeConstant = ThreeAxisInputFilterTimeConstants().Sway;
    response.ThreeAxisInputYawFilterTimeConstant = ThreeAxisInputFilterTimeConstants().Yaw;

    if ( NetworkService::Send( &response, sourceNetwork, sourceAddress ) )
    {
        // We've sent the Response - DON'T send the Ack
        sendAck = false;
    }
    return sendAck;
}
bool ACUControlMeasurements::HandleVesselKinematicsMeasurementsCommand( const AVX3Protocol::VesselKinematicsMeasurementsParameterPairs& fields,
                                                                        NMEA2000Protocol::AcknowledgeGroupFunction& ack )
{
    if ( !MembershipManager::IsOverridden() )
    {
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::AccessDenied;
    }
    else
    {
        // All good! Do that thang...
        // Assume success...
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::NoErrorAckOK;
        if ( fields.GPSAntennaOffsetX.IsRelevant() )
        {
            _gpsAntennaOffsetX.Set( fields.GPSAntennaOffsetX.GetValue() );
        }

        if ( fields.GPSAntennaOffsetY.IsRelevant() )
        {
            _gpsAntennaOffsetY.Set( fields.GPSAntennaOffsetY.GetValue() );
        }

        if ( fields.GPSAntennaOffsetZ.IsRelevant() )
        {
            _gpsAntennaOffsetZ.Set( fields.GPSAntennaOffsetZ.GetValue() );
        }

        if ( fields.RollFilterTimeConstant.IsRelevant() )
        {
            _rollFilterTimeConstant.Set( fields.RollFilterTimeConstant.GetValue() );
        }

        if ( fields.PitchFilterTimeConstant.IsRelevant() )
        {
            _pitchFilterTimeConstant.Set( fields.PitchFilterTimeConstant.GetValue() );
        }

        if ( fields.LatitudeDelay.IsRelevant() )
        {
            _latitudeDelay.Set( fields.LatitudeDelay.GetValue() );
        }

        if ( fields.LongitudeDelay.IsRelevant() )
        {
            _longitudeDelay.Set( fields.LongitudeDelay.GetValue() );
        }

        if ( fields.RollDelay.IsRelevant() )
        {
            _rollDelay.Set( fields.RollDelay.GetValue() );
        }

        if ( fields.PitchDelay.IsRelevant() )
        {
            _pitchDelay.Set( fields.PitchDelay.GetValue() );
        }

        if ( fields.YawDelay.IsRelevant() )
        {
            _yawDelay.Set( fields.YawDelay.GetValue() );
        }

        if ( fields.RollVelocityDelay.IsRelevant() )
        {
            _rollVelocityDelay.Set( fields.RollVelocityDelay.GetValue() );
        }

        if ( fields.PitchVelocityDelay.IsRelevant() )
        {
            _pitchVelocityDelay.Set( fields.PitchVelocityDelay.GetValue() );
        }

        if ( fields.YawVelocityDelay.IsRelevant() )
        {
            _yawVelocityDelay.Set( fields.YawVelocityDelay.GetValue() );
        }

        if ( fields.NorthVelocityDelay.IsRelevant() )
        {
            _northVelocityDelay.Set( fields.NorthVelocityDelay.GetValue() );
        }

        if ( fields.EastVelocityDelay.IsRelevant() )
        {
            _eastVelocityDelay.Set( fields.EastVelocityDelay.GetValue() );
        }

        if ( fields.RollVelocityFilterTimeConstant.IsRelevant() )
        {
            _rollVelocityFilterTimeConstant.Set( fields.RollVelocityFilterTimeConstant.GetValue() );
        }

        if ( fields.PitchVelocityFilterTimeConstant.IsRelevant() )
        {
            _pitchVelocityFilterTimeConstant.Set( fields.PitchVelocityFilterTimeConstant.GetValue() );
        }

        if ( fields.NorthVelocityFilterTimeConstant.IsRelevant() )
        {
            _northVelocityFilterTimeConstant.Set( fields.NorthVelocityFilterTimeConstant.GetValue() );
        }

        if ( fields.EastVelocityFilterTimeConstant.IsRelevant() )
        {
            _eastVelocityFilterTimeConstant.Set( fields.EastVelocityFilterTimeConstant.GetValue() );
        }

        if ( fields.VesselSetPointSurgeFilterTimeConstant.IsRelevant() &&
             fields.VesselSetPointSwayFilterTimeConstant.IsRelevant() &&
             fields.VesselSetPointYawFilterTimeConstant.IsRelevant() )
        {
            VesselAxisTimeIntervals value;
            value.Surge = fields.VesselSetPointSurgeFilterTimeConstant.GetValue();
            value.Sway = fields.VesselSetPointSwayFilterTimeConstant.GetValue();
            value.Yaw = fields.VesselSetPointYawFilterTimeConstant.GetValue();
            _vesselSetPointFilterTimeConstants.Set( value );
        }

        if ( fields.VesselVelocitySurgeFilterTimeConstant.IsRelevant() &&
             fields.VesselVelocitySwayFilterTimeConstant.IsRelevant() &&
             fields.VesselVelocityYawFilterTimeConstant.IsRelevant() )
        {
            VesselAxisTimeIntervals value;
            value.Surge = fields.VesselVelocitySurgeFilterTimeConstant.GetValue();
            value.Sway = fields.VesselVelocitySwayFilterTimeConstant.GetValue();
            value.Yaw = fields.VesselVelocityYawFilterTimeConstant.GetValue();
            _vesselVelocityFilterTimeConstants.Set( value );
        }

        if ( fields.ThreeAxisInputSurgeFilterTimeConstant.IsRelevant() &&
             fields.ThreeAxisInputSwayFilterTimeConstant.IsRelevant() &&
             fields.ThreeAxisInputYawFilterTimeConstant.IsRelevant() )
        {
            VesselAxisTimeIntervals value;
            value.Surge = fields.ThreeAxisInputSurgeFilterTimeConstant.GetValue();
            value.Sway = fields.ThreeAxisInputSwayFilterTimeConstant.GetValue();
            value.Yaw = fields.ThreeAxisInputYawFilterTimeConstant.GetValue();
            _threeAxisInputFilterTimeConstants.Set( value );
        }

        if ( fields.ValuesArePermanent.GetValue() )
        {
            File::FileID fileID = HJ_FILEID_FROM_PGN( AVX3Protocol::PGNVesselKinematicsMeasurements );
            AVX3Protocol::VesselKinematicsMeasurements values( true,
                                                               _gpsAntennaOffsetX.Value(),
                                                               _gpsAntennaOffsetY.Value(),
                                                               _gpsAntennaOffsetZ.Value(),
                                                               _latitudeDelay.Value(),
                                                               _longitudeDelay.Value(),
                                                               _rollDelay.Value(),
                                                               _pitchDelay.Value(),
                                                               _yawDelay.Value(),
                                                               _rollVelocityDelay.Value(),
                                                               _pitchVelocityDelay.Value(),
                                                               _yawVelocityDelay.Value(),
                                                               _northVelocityDelay.Value(),
                                                               _eastVelocityDelay.Value(),
                                                               _rollFilterTimeConstant.Value(),
                                                               _pitchFilterTimeConstant.Value(),
                                                               _rollVelocityFilterTimeConstant.Value(),
                                                               _pitchVelocityFilterTimeConstant.Value(),
                                                               _northVelocityFilterTimeConstant.Value(),
                                                               _eastVelocityFilterTimeConstant.Value(),
                                                               _vesselSetPointFilterTimeConstants.Value().Surge,
                                                               _vesselSetPointFilterTimeConstants.Value().Sway,
                                                               _vesselSetPointFilterTimeConstants.Value().Yaw,
                                                               _vesselVelocityFilterTimeConstants.Value().Surge,
                                                               _vesselVelocityFilterTimeConstants.Value().Sway,
                                                               _vesselVelocityFilterTimeConstants.Value().Yaw,
                                                               _threeAxisInputFilterTimeConstants.Value().Surge,
                                                               _threeAxisInputFilterTimeConstants.Value().Sway,
                                                               _threeAxisInputFilterTimeConstants.Value().Yaw );

            // Save to file if values are permanent (also updates the Generation)
            if ( SavePGtoFile( fileID, values ) )
            {
                _vesselKinematicsMeasurementsArePermanent = true;
            }
            else
            {
                ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorUnknown;
                _vesselKinematicsMeasurementsArePermanent = false;
            }
        }
        else
        {
            _vesselKinematicsMeasurementsArePermanent = false;
        }
        // Fire our trigger to inform the rest of the node of the change
        MeasurementsUpdated();
    }
    // This is a Command - we ALWAYS send an Ack
    return true;
}

bool ACUControlMeasurements::HandleMaximumVelocityMeasurementsRequest( NetworkPortReference sourceNetwork,
                                                                       ISO11783Protocol::Address sourceAddress,
                                                                       ISO11783Protocol::AcknowledgementMessage& ack )
{
    // There are no fields that need to be set for this Request, so don't even bother unpacking the parameter
    // pair fields

    AVX3Protocol::MaximumVelocityMeasurements response;

    response.ValuesArePermanent = _velocityMeasurementsArePermanent;
    response.MaximumSurgeAheadVelocity = _maximumSurgeAheadVelocity.Value();
    response.MaximumSurgeAsternVelocity = _maximumSurgeAsternVelocity.Value();
    response.MaximumSwayVelocity = _maximumSwayVelocity.Value();
    response.MaximumYawVelocity = _maximumYawVelocity.Value();
    NetworkService::Send( &response, sourceNetwork, sourceAddress );

    // We've sent the Response - DON'T send the Ack
    return false;
}

bool ACUControlMeasurements::HandleMaximumVelocityMeasurementsCommand( const AVX3Protocol::MaximumVelocityMeasurementsParameterPairs& fields,
                                                                       NMEA2000Protocol::AcknowledgeGroupFunction& ack )
{
    if ( fields.Number() < fields.MaxNumber() )
    {
        // Haven't got everything we need...
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorIncompleteParameters;
    }
    else if ( !MembershipManager::IsOverridden() )
    {
        // Commanding velocity measurements, but not Overridden...
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::AccessDenied;
    }
    else
    {
        // All good! Do that thang...
        // Assume success...
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::NoErrorAckOK;

        AVX3Protocol::MaximumVelocityMeasurements values(
            fields.ValuesArePermanent.GetValue(),
            fields.MaximumSwayVelocity.GetValue(),
            fields.MaximumYawVelocity.GetValue(),
            fields.MaximumSurgeAheadVelocity.GetValue(),
            fields.MaximumSurgeAsternVelocity.GetValue() );

        if ( fields.ValuesArePermanent.GetValue() )
        {
            File::FileID fileID = HJ_FILEID_FROM_PGN( AVX3Protocol::PGNMaximumVelocityMeasurements );

            // Save to file if values are permanent (also updates the Generation)
            if ( !SavePGtoFile( fileID, values ) )
            {
                ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorUnknown;
            }
        }
        if ( ack.PGNErrorCode == NMEA2000Types::ErrorCodesAcknowledgement::NoErrorAckOK )
        {
            ApplyMeasurements( values );
            // Fire our trigger to inform the rest of the node of the change
            MeasurementsUpdated();
        }
    }

    // This is a Command - we ALWAYS send an Ack
    return true;
}


bool ACUControlMeasurements::HandleAxisControllerCoefficientsRequest( const AVX3Protocol::AxisControllerCoefficientsParameterPairs& fields,
                                                                      NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress,
                                                                      NMEA2000Protocol::AcknowledgeGroupFunction& ack )
{
    bool sendAck = true;

    if ( fields.Axis.IsRelevant() )
    {
        AVX3Protocol::AxisControllerCoefficients response;

        response.Axis = fields.Axis.GetValue();
        switch ( fields.Axis.GetValue() )
        {
        case HJTypes::VesselAxis::Surge:
            {
                response.ValuesArePermanent = _surgeCoefficientsArePermanent;
                response.PositionProportionalGain = _surgeGains.Value().PositionKp;
                response.RateProportionalGain = _surgeGains.Value().RateKp;
                response.RateIntegralGain = _surgeGains.Value().RateKi;
                response.RateAntiWindupFactor = _surgeGains.Value().RateKaw;
                response.RateFeedforwardTargetBiasGain = _surgeGains.Value().RateKfftb;
                response.RateFeedforwardGain = _surgeGains.Value().RateKff;
                // We're sending a Response - DON'T send the Ack
                sendAck = false;
                break;
            }
        case HJTypes::VesselAxis::Sway:
            {
                response.ValuesArePermanent = _swayCoefficientsArePermanent;
                response.PositionProportionalGain = _swayGains.Value().PositionKp;
                response.RateProportionalGain = _swayGains.Value().RateKp;
                response.RateIntegralGain = _swayGains.Value().RateKi;
                response.RateAntiWindupFactor = _swayGains.Value().RateKaw;
                response.RateFeedforwardTargetBiasGain = _swayGains.Value().RateKfftb;
                response.RateFeedforwardGain = _swayGains.Value().RateKff;
                // We're sending a Response - DON'T send the Ack
                sendAck = false;
                break;
            }
        case HJTypes::VesselAxis::Yaw:
            {
                response.ValuesArePermanent = _yawCoefficientsArePermanent;
                response.PositionProportionalGain = _yawGains.Value().PositionKp;
                response.RateProportionalGain = _yawGains.Value().RateKp;
                response.RateIntegralGain = _yawGains.Value().RateKi;
                response.RateAntiWindupFactor = _yawGains.Value().RateKaw;
                response.RateFeedforwardTargetBiasGain = _yawGains.Value().RateKfftb;
                response.RateFeedforwardGain = _yawGains.Value().RateKff;
                // We're sending a Response - DON'T send the Ack
                sendAck = false;
                break;
            }
        default:
            {
                // Invalid Axis
                ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorInvalidParameter;
                break;
            }
        }
        if ( !sendAck )
        {
            // Send the actual response...
            NetworkService::Send( &response, sourceNetwork, sourceAddress );
        }
    }
    else
    {
        // Leave the ack as whatever the default was - other handlers may want to set
        // something specific...
    }

    return sendAck;
}

bool ACUControlMeasurements::HandleAxisControllerCoefficientsCommand( const AVX3Protocol::AxisControllerCoefficientsParameterPairs& fields,
                                                                      NMEA2000Protocol::AcknowledgeGroupFunction& ack )
{
    // We retain support for the two DEPRECATED Rate Gain fields, as well as adding the new, larger type replacements.
    // We accept Commands and write to NV whatever we are sent, as long as we get a complete set of usable gains.
    // When we load from NV, we need to support all of these cases anyway, to support a seamless upgrade without requiring a re-tune.
    // So if we restricted Command handling here it would only be arbitrary: there's no reason we can't just accept what we're given.
    // If Field Support only sends the new replacements, this Vessel will function just fine, but will no longer be able to be downgraded without a re-tune.
    // If Field Support only sends the DEPRECATED fields, this Vessel will also be able to function just fine, as long as the Gains fit in the older, smaller type.
    // If Field Support sends both, this Vessel will use the new fields, but will retain the old fields to support downgrading, if the Gains are small enough for that to be possible.
    // We do not check that the Gains match if both are sent: that's up to Field Support to get right.
    if ( !fields.Axis.IsRelevant() ||
         !fields.ValuesArePermanent.IsRelevant() ||
         !fields.PositionProportionalGain.IsRelevant() ||
         ( !fields.DEPRECATEDRateProportionalGain.IsRelevant() && !fields.RateProportionalGain.IsRelevant() ) ||
         ( !fields.DEPRECATEDRateIntegralGain.IsRelevant() && !fields.RateIntegralGain.IsRelevant() ) ||
         !fields.RateAntiWindupFactor.IsRelevant() ||
         !fields.RateFeedforwardTargetBiasGain.IsRelevant() ||
         !fields.RateFeedforwardGain.IsRelevant() )
    {
        // Haven't got everything we need...
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorIncompleteParameters;
    }
    else if ( !MembershipManager::IsOverridden() )
    {
        // Commanding Gains, but not Overridden...
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::AccessDenied;
    }
    else
    {
        // Everything is awesome!
        // Assume success...
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::NoErrorAckOK;

        if ( ( fields.Axis.GetValue() == HJTypes::VesselAxis::Surge ) ||
             ( fields.Axis.GetValue() == HJTypes::VesselAxis::Sway ) ||
             ( fields.Axis.GetValue() == HJTypes::VesselAxis::Yaw ) )
        {
            AVX3Protocol::AxisControllerCoefficients values{};
            fields.ApplyRelevantFieldsToParameterGroup( values );

            if ( values.ValuesArePermanent )
            {
                File::FileID fileID = HJ_FILEID_FROM_PGN_AND_QUALIFIER( AVX3Protocol::PGNAxisControllerCoefficients, values.Axis );

                // Save to file if values are permanent (also updates the Generation)
                if ( !SavePGtoFile( fileID, values ) )
                {
                    ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorUnknown;
                }
            }
            if ( ack.PGNErrorCode == NMEA2000Types::ErrorCodesAcknowledgement::NoErrorAckOK )
            {
                ApplyMeasurements( values );

                // Fire our trigger to inform the rest of the node of the change
                MeasurementsUpdated();
            }
        }
        else
        {
            // Bad Axis!
            ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorInvalidParameter;
        }
    }

    // This is a Command - we ALWAYS send an Ack
    return true;
}

bool ACUControlMeasurements::AllAdvancedControlsMeasurementsPermanent()
{
    bool allVesselThrustAllocationEnvelopesArePermanent = true;
    for ( int i = 0;
          ( ( i < _vesselThrustAllocationEnvelopes.Count ) && allVesselThrustAllocationEnvelopesArePermanent );
          i++ )
    {
        allVesselThrustAllocationEnvelopesArePermanent &= _vesselThrustAllocationEnvelopesArePermanent[i];
    }

    return ( allVesselThrustAllocationEnvelopesArePermanent &&
             _vesselKinematicsMeasurementsArePermanent &&
             _velocityMeasurementsArePermanent &&
             _surgeCoefficientsArePermanent &&
             _swayCoefficientsArePermanent &&
             _yawCoefficientsArePermanent );
}

void ACUControlMeasurements::ApplyMeasurements( const AVX3Protocol::GPSCharacteristics& values )
{
    _gpsSoftwareVersionIsPermanent = values.ValuesArePermanent;
    for ( uint_fast8_t i = 0; i < AVX3Protocol::GPSCharacteristics::SoftwareVersionCapacity; i++ )
    {
        _gpsSoftwareVersion.Set( i, (char)values.SoftwareVersion[i] );
    }
}

void ACUControlMeasurements::ApplyMeasurements(const AVX3Protocol::VesselThrustAllocationEnvelope& values)
{
    uint_fast8_t index = (uint_fast8_t)values.ControlAllocationMethod;
    _DEBUG_ASSERT_(index < _vesselThrustAllocationEnvelopes.Count);

    HJTypes::VesselThrustAllocationEnvelope envelope;
    // These fields using the larger data type have the default values set to Error.
    // NotFitted is used to indicate a force that is not provided and it is completely valid.
    // Defaulting these to Error means that for older systems upgraded to this structure, the code can fall back
    // to the existing measurement by taking the value from the deprecated field.
    envelope.SurgeAsternMax = ValidValueOrFallback( values.SurgeAsternMax,
                                                    Convert::TypeToWithSpecialValues<HJTypes::ThrustTremendouslyHighLonger>( values.DEPRECATEDSurgeAsternMax ) );
    envelope.SwayMax = ValidValueOrFallback( values.SwayMax,
                                             Convert::TypeToWithSpecialValues<HJTypes::ThrustTremendouslyHighLonger>( values.DEPRECATEDSwayMax ) );
    envelope.YawMax = ValidValueOrFallback( values.YawMax,
                                            Convert::TypeToWithSpecialValues<HJTypes::TorqueTremendouslyHighLonger>( values.DEPRECATEDYawMax ) );
    envelope.SurgeAheadMax = ValidValueOrFallback( values.SurgeAheadMax,
                                                   Convert::TypeToWithSpecialValues<HJTypes::ThrustTremendouslyHighLonger>( values.DEPRECATEDSurgeAheadMax ) );

    _vesselThrustAllocationEnvelopesArePermanent[index] = values.ValuesArePermanent;
    _vesselThrustAllocationEnvelopes.Set(index, envelope);
}

void ACUControlMeasurements::ApplyMeasurements( const AVX3Protocol::VesselKinematicsMeasurements& values )
{
    _vesselKinematicsMeasurementsArePermanent = values.ValuesArePermanent;
    _gpsAntennaOffsetX.Set( values.GPSAntennaOffsetX );
    _gpsAntennaOffsetY.Set( values.GPSAntennaOffsetY );
    _gpsAntennaOffsetZ.Set( values.GPSAntennaOffsetZ );
    _latitudeDelay.Set( values.LatitudeDelay );
    _longitudeDelay.Set( values.LongitudeDelay );
    _rollDelay.Set( values.RollDelay );
    _pitchDelay.Set( values.PitchDelay );
    _yawDelay.Set( values.YawDelay );
    _rollVelocityDelay.Set( values.RollVelocityDelay );
    _pitchVelocityDelay.Set( values.PitchVelocityDelay );
    _yawVelocityDelay.Set( values.YawVelocityDelay );
    _northVelocityDelay.Set( values.NorthVelocityDelay );
    _eastVelocityDelay.Set( values.EastVelocityDelay );
    _rollFilterTimeConstant.Set( values.RollFilterTimeConstant );
    _pitchFilterTimeConstant.Set( values.PitchFilterTimeConstant );
    _rollVelocityFilterTimeConstant.Set( values.RollVelocityFilterTimeConstant );
    _pitchVelocityFilterTimeConstant.Set( values.PitchVelocityFilterTimeConstant );
    _northVelocityFilterTimeConstant.Set( values.NorthVelocityFilterTimeConstant );
    _eastVelocityFilterTimeConstant.Set( values.EastVelocityFilterTimeConstant );

    {
        VesselAxisTimeIntervals value;
        value.Surge = values.VesselSetPointSurgeFilterTimeConstant;
        value.Sway = values.VesselSetPointSwayFilterTimeConstant;
        value.Yaw = values.VesselSetPointYawFilterTimeConstant;
        _vesselSetPointFilterTimeConstants.Set( value );
    }
    {
        VesselAxisTimeIntervals value;
        value.Surge = values.VesselVelocitySurgeFilterTimeConstant;
        value.Sway = values.VesselVelocitySwayFilterTimeConstant;
        value.Yaw = values.VesselVelocityYawFilterTimeConstant;
        _vesselVelocityFilterTimeConstants.Set( value );
    }
    {
        VesselAxisTimeIntervals value;
        value.Surge = values.ThreeAxisInputSurgeFilterTimeConstant;
        value.Sway = values.ThreeAxisInputSwayFilterTimeConstant;
        value.Yaw = values.ThreeAxisInputYawFilterTimeConstant;
        _threeAxisInputFilterTimeConstants.Set( value );
    }
}

void ACUControlMeasurements::ApplyMeasurements( const AVX3Protocol::AxisControllerCoefficients& values )
{
    HJTypes::VesselAxisControlGains gains;
    gains.PositionKp = values.PositionProportionalGain;

    // Prefer the current, larger type Gain values, but allow falling back to the smaller DEPRECATED values.
    // This will occur if the data has not been updated since a Software update, and we don't want to force a re-tune for no good reason.
    gains.RateKp = InRangeValueOrFallback( values.RateProportionalGain,
                                           Convert::TypeTo<HJTypes::GainTremendouslyHighLonger>( values.DEPRECATEDRateProportionalGain ) );

    gains.RateKi = InRangeValueOrFallback( values.RateIntegralGain,
                                           Convert::TypeTo<HJTypes::GainTremendouslyHighLonger>( values.DEPRECATEDRateIntegralGain ) );

    gains.RateKaw = values.RateAntiWindupFactor;
    gains.RateKfftb = values.RateFeedforwardTargetBiasGain;
    gains.RateKff = values.RateFeedforwardGain;

    switch ( values.Axis )
    {
    case HJTypes::VesselAxis::Surge:
        _surgeCoefficientsArePermanent = values.ValuesArePermanent;
        _surgeGains.Set(gains);
        break;
    case HJTypes::VesselAxis::Sway:
        _swayCoefficientsArePermanent = values.ValuesArePermanent;
        _swayGains.Set( gains );
        break;
    case HJTypes::VesselAxis::Yaw:
        _yawCoefficientsArePermanent = values.ValuesArePermanent;
        _yawGains.Set( gains );
        break;
    default:
        break;
    }
}

void ACUControlMeasurements::ApplyMeasurements( const AVX3Protocol::MaximumVelocityMeasurements& values )
{
    _maximumSurgeAheadVelocity.Set( values.MaximumSurgeAheadVelocity );
    _maximumSurgeAsternVelocity.Set( values.MaximumSurgeAsternVelocity );
    _maximumSwayVelocity.Set( values.MaximumSwayVelocity );
    _maximumYawVelocity.Set( values.MaximumYawVelocity );
    _velocityMeasurementsArePermanent = values.ValuesArePermanent;
}

HamJet::Types::HJTypes::FileID ACUControlMeasurements::GetFileID( uint32_t index ) const
{
    // FileID::None terminates the restore sequence
    HJTypes::FileID fileID = HJTypes::FileID::None;

    _DEBUG_ASSERT_(Function() == AVX3Types::MeasurementsFunction::ACUControl );

    switch ( index )
    {
        case 0:
            fileID = FileIDFrom( AVX3Protocol::PGNGPSCharacteristics, 0, Function(), Location(), InstanceNumber() );
            break;
        // There are 3 (HJTypes::ControlAllocationMethod::Count) VesselThrustAllocationEnvelopes ...
        case 1:
            fileID = FileIDFrom( AVX3Protocol::PGNVesselThrustAllocationEnvelope, 0, Function(), Location(), InstanceNumber() );
            break;
        case 2:
            fileID = FileIDFrom( AVX3Protocol::PGNVesselThrustAllocationEnvelope, 1, Function(), Location(), InstanceNumber() );
            break;
        case 3:
            fileID = FileIDFrom( AVX3Protocol::PGNVesselThrustAllocationEnvelope, 2, Function(), Location(), InstanceNumber() );
            break;
        case 4:
            fileID = FileIDFrom( AVX3Protocol::PGNMaximumVelocityMeasurements, 0, Function(), Location(), InstanceNumber() );
            break;
        case 5:
            fileID = FileIDFrom( AVX3Protocol::PGNAxisControllerCoefficients, (uint8_t)VesselAxis::Surge, Function(), Location(), InstanceNumber() );
            break;
        case 6:
            fileID = FileIDFrom( AVX3Protocol::PGNAxisControllerCoefficients, (uint8_t)VesselAxis::Sway, Function(), Location(), InstanceNumber() );
            break;
        case 7:
            fileID = FileIDFrom( AVX3Protocol::PGNAxisControllerCoefficients, (uint8_t)VesselAxis::Yaw, Function(), Location(), InstanceNumber() );
            break;
        case 8:
            fileID = FileIDFrom( AVX3Protocol::PGNVesselKinematicsMeasurements, 0, Function(), Location(), InstanceNumber() );
            break;
    }

    return fileID;
}


void ACUControlMeasurements::ResetMeasurements()
{
    Trace::WriteLineIf( _Trace, "%s: ", __FUNCTION__ );

    // DO NOT TOUCH the 'Generation' here - JUST reset the Measurements...

    _gpsSoftwareVersion.ResetToDefault();
    _gpsSoftwareVersionIsPermanent = false;

    _vesselThrustAllocationEnvelopes.ResetToDefault();
    for ( int i = 0; ( i < _vesselThrustAllocationEnvelopes.Count ); i++ )
    {
        _vesselThrustAllocationEnvelopesArePermanent[i] = false;
    }

    _gpsAntennaOffsetX.ResetToDefault();
    _gpsAntennaOffsetY.ResetToDefault();
    _gpsAntennaOffsetZ.ResetToDefault();

    _latitudeDelay.ResetToDefault();
    _longitudeDelay.ResetToDefault();
    _rollDelay.ResetToDefault();
    _pitchDelay.ResetToDefault();
    _yawDelay.ResetToDefault();
    _rollVelocityDelay.ResetToDefault();
    _pitchVelocityDelay.ResetToDefault();
    _yawVelocityDelay.ResetToDefault();
    _northVelocityDelay.ResetToDefault();
    _eastVelocityDelay.ResetToDefault();

    _rollFilterTimeConstant.ResetToDefault();
    _pitchFilterTimeConstant.ResetToDefault();
    _rollVelocityFilterTimeConstant.ResetToDefault();
    _pitchVelocityFilterTimeConstant.ResetToDefault();
    _northVelocityFilterTimeConstant.ResetToDefault();
    _eastVelocityFilterTimeConstant.ResetToDefault();
    _vesselSetPointFilterTimeConstants.ResetToDefault();
    _vesselVelocityFilterTimeConstants.ResetToDefault();
    _threeAxisInputFilterTimeConstants.ResetToDefault();
    _vesselKinematicsMeasurementsArePermanent = false;

    _maximumSurgeAheadVelocity.ResetToDefault();
    _maximumSurgeAsternVelocity.ResetToDefault();
    _maximumSwayVelocity.ResetToDefault();
    _maximumYawVelocity.ResetToDefault();
    _velocityMeasurementsArePermanent = false;

    _surgeGains.ResetToDefault();
    _swayGains.ResetToDefault();
    _yawGains.ResetToDefault();
    _surgeCoefficientsArePermanent = false;
    _swayCoefficientsArePermanent = false;
    _yawCoefficientsArePermanent = false;
}

bool ACUControlMeasurements::LoadMeasurements()
{
    Trace::WriteLineIf( _Trace, "%s: ", __FUNCTION__ );
    bool somethingLoaded = false;

    // Load GPS Characteristics
    {
        AVX3Protocol::GPSCharacteristics pgdata;

        File::FileID fileID = HJ_FILEID_FROM_PGN( pgdata.PGN() );

        if ( ReadPGfromFile( fileID, pgdata ) )
        {
            ApplyMeasurements( pgdata );
            somethingLoaded = true;
        }
        // else, leave as their default
    }

    for ( uint_fast8_t index = 0; index < _vesselThrustAllocationEnvelopes.Count; ++index )
    {
        AVX3Protocol::VesselThrustAllocationEnvelope pgdata;

        File::FileID fileID = HJ_FILEID_FROM_PGN_AND_QUALIFIER( AVX3Protocol::PGNVesselThrustAllocationEnvelope, index );

        if ( ReadPGfromFile( fileID, pgdata ) )
        {
            // Deal with potential Extensions
            if ( !IsInRange( pgdata.SurgeAheadMax ) )
            {
                pgdata.SurgeAheadMax = pgdata.SurgeAsternMax;
            }
            ApplyMeasurements( pgdata );
            somethingLoaded = true;
        }
        // else, leave as their default
    }

    // Vessel Kinematics Measurements
    {
        AVX3Protocol::VesselKinematicsMeasurements pgdata;
        File::FileID fileID = HJ_FILEID_FROM_PGN( AVX3Protocol::PGNVesselKinematicsMeasurements );
        if ( ReadPGfromFile( fileID, pgdata ) )
        {
            ApplyMeasurements( pgdata );
            somethingLoaded = true;
        }
        // else, leave as their default
    }

    // Load Maximum Velocity Measurements
    {
        AVX3Protocol::MaximumVelocityMeasurements pgdata;

        File::FileID fileID = HJ_FILEID_FROM_PGN( AVX3Protocol::PGNMaximumVelocityMeasurements );

        if ( ReadPGfromFile( fileID, pgdata ) )
        {
            // This PG has been extended - but the new items default to the DataItem Default - and that reports with
            // values from Parameters if it is 'At Default'
            ApplyMeasurements( pgdata );
            somethingLoaded = true;
        }
        // else, leave as their default
    }

    static const HJTypes::VesselAxis axes[] = { HJTypes::VesselAxis::Surge, HJTypes::VesselAxis::Sway, HJTypes::VesselAxis::Yaw };
    for ( uint_fast8_t i = 0; i < NUM_ELEMS( axes ); i++ )
    {
        AVX3Protocol::AxisControllerCoefficients pgdata;

        File::FileID fileID = HJ_FILEID_FROM_PGN_AND_QUALIFIER( AVX3Protocol::PGNAxisControllerCoefficients, axes[i] );

        if ( ReadPGfromFile( fileID, pgdata ) )
        {
            ApplyMeasurements( pgdata );
            somethingLoaded = true;
        }
        // else, leave as their default
    }

    Trace::WriteLineIf( _Trace && !somethingLoaded, "Couldn't Load ANY Measurements!!!" );
    return somethingLoaded;
}
