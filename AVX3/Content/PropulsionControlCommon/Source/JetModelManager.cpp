/// Manages the instantiation, configuration and operation of the JetModel
///
/// Parameters and Configuration come from the Node Record via PropulsionControlParameters and
/// PropulsionControlMeasurements.
/// Requests to convert from vectored XY demand to SRT come from the PropulsionOutputController,
/// while requests to convert from SRT feedback to vectored XY come from the FeedbackManager
///

#include "JetModelManager.h"
#include "PropulsionControlParameters.h"
#include "PropulsionControlMeasurements.h"
#include "PropulsionOutputController.h"
#include "HJNetworkComms/NetworkService.h"
#include "Context.h"
#include "PowertrainOutput.h"
#include "Utilities.h"

#include "HamRTime/Math/Math.h"
#include "HJDataUtilities/Convert.h"

using namespace AVX3;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Protocols;
using namespace HamJet::RTE::Utilities;
using namespace HamJet::RTE::Math;
using namespace HamJet::RTE::Collections;
using namespace HamJet::Comms::Network;
using namespace HamJet::Models::Control;
using namespace HamJet::Types;
using namespace HamJet::Models;

static_assert( JetModelManager::ThrottleTableCapacity == PropulsionControlMeasurements::EngineSetupThrottleResponseMeasurementCount,
               "Expected sizes of throttle table in PropulsionLineMeasurements and JetModel to match" );

ErrorNo JetModelManager::_jetModelStatus = ErrorNo::ErrorNotInitialised;
HamJet::Models::Control::JetModel  JetModelManager::_jetModel;
HamJet::Models::Control::JetThrustEnvelope JetModelManager::_envelope;
bool JetModelManager::_throttleLookupIsRequired = true;
JetModelManager::ThrottleLookup JetModelManager::_throttleLookup;
float JetModelManager::_vesselSpeed = 0.0f;

constexpr float PercentPerUnit = 100.0f;
constexpr float MillimetersPerMeter = 1000.0f;
constexpr float WattsPerKiloWatt = 1000.0f;


bool JetModelManager::ThrustVectorControlMethodIsAvailable()
{
    // The Jet Model may be initialised but we aren't ready for Thrust Vector Control unless we also have a Throttle Calibration)
    return ( ( _jetModelStatus == ErrorNo::ErrorOK ) &&
             ( _throttleLookup.IsValid() || !PowertrainOutput::Controller().UsesEngineThrottle() || !_throttleLookupIsRequired ) );
}

void JetModelManager::HandleNewParametersLoaded()
{
    UpdateJetModel();
}

void JetModelManager::HandleMeasurementsUpdated()
{
    UpdateJetModel();
}

void JetModelManager::UpdateJetModel()
{
    // Innocent until proven guilty
    bool updateValid = true;

    _jetModel.Reset();

    // Initialise JetParameters
    JetParameters  jetParameters;
    {
        auto waterDensity = PropulsionControlParameters::WaterDensity();
        auto pumpEfficiency = PropulsionControlParameters::PumpEfficiency();
        auto inletEfficiency = PropulsionControlParameters::InletEfficiency();
        auto nozzleRadius = PropulsionControlParameters::NozzleRadius();
        auto wakeFactor = PropulsionControlParameters::WakeFactor();
        auto maximumStreamToVesselVelocityRatio = PropulsionControlParameters::MaximumStreamToVesselVelocityRatio();
        auto staticReductionFactor = PropulsionControlParameters::StaticReductionFactor();
        auto horizontalSplitterToBucketPivot = PropulsionControlParameters::HorizontalSplitterToBucketPivot();
        auto bucketCylinderEndToBucketPivot = PropulsionControlParameters::BucketCylinderEndToBucketPivot();
        auto bucketCylinderPivotToBucketPivot = PropulsionControlParameters::BucketCylinderPivotToBucketPivot();
        auto bucketPivotOffset = PropulsionControlParameters::BucketPivotOffset();
        auto horizontalSplitterToBucketCylinderEndAngle = PropulsionControlParameters::HorizontalSplitterToBucketCylinderEndAngle();
        auto bucketCylinderPivotAngle = PropulsionControlParameters::BucketCylinderPivotAngle();
        auto bucketPivotToNozzlePivotOffset = PropulsionControlParameters::BucketPivotToNozzlePivotOffset();
        auto minimumBucketCylinderPivotToBucketCylinderEnd = PropulsionControlParameters::MinimumBucketCylinderPivotToBucketCylinderEnd();
        auto ductOutletAngleInVertical = PropulsionControlParameters::DuctOutletAngleInVertical();
        auto ductOutletAngleInHorizontal = PropulsionControlParameters::DuctOutletAngleInHorizontal();
        auto ductEfficiency = PropulsionControlParameters::DuctEfficiency();
        auto steeringNozzleLimit = PropulsionControlParameters::SteeringNozzleLimit();
        auto minimumBucketCylinderExtension = PropulsionControlParameters::MinimumBucketCylinderExtension();
        auto cutBucketCylinderExtension = PropulsionControlParameters::CutBucketCylinderExtension();
        auto defaultZeroSpeedBucketCylinderExtension = PropulsionControlParameters::DefaultZeroSpeedBucketCylinderExtension();
        auto maximumBucketCylinderExtension = PropulsionControlParameters::MaximumBucketCylinderExtension();
        auto steeringSlope = PropulsionControlParameters::SteeringSlope();
        auto bucketCylinderSlope = PropulsionControlParameters::BucketCylinderSlope();
        auto impellerRatingAt1000 = PropulsionControlParameters::ImpellerRatingAt1000();

        updateValid &= IsInRange( waterDensity ) &&
            IsInRange( pumpEfficiency ) &&
            IsInRange( inletEfficiency ) &&
            IsInRange( nozzleRadius ) &&
            IsInRange( wakeFactor ) &&
            IsInRange( maximumStreamToVesselVelocityRatio ) &&
            IsInRange( staticReductionFactor ) &&
            IsInRange( horizontalSplitterToBucketPivot ) &&
            IsInRange( bucketCylinderEndToBucketPivot ) &&
            IsInRange( bucketCylinderPivotToBucketPivot ) &&
            IsInRange( bucketPivotOffset ) &&
            IsInRange( horizontalSplitterToBucketCylinderEndAngle ) &&
            IsInRange( bucketCylinderPivotAngle ) &&
            IsInRange( bucketPivotToNozzlePivotOffset ) &&
            IsInRange( minimumBucketCylinderPivotToBucketCylinderEnd ) &&
            IsInRange( ductOutletAngleInVertical ) &&
            IsInRange( ductOutletAngleInHorizontal ) &&
            IsInRange( ductEfficiency ) &&
            IsInRange( steeringNozzleLimit ) &&
            IsInRange( minimumBucketCylinderExtension ) &&
            IsInRange( cutBucketCylinderExtension ) &&
            IsInRange( defaultZeroSpeedBucketCylinderExtension ) &&
            IsInRange( maximumBucketCylinderExtension ) &&
            IsInRange( steeringSlope ) &&
            IsInRange( bucketCylinderSlope ) &&
            IsInRange( impellerRatingAt1000 );

        if ( updateValid )
        {
            jetParameters.WaterDensity = Convert::ToFloat( waterDensity );
            jetParameters.PumpEfficiency = Convert::ToFloat( pumpEfficiency ) / PercentPerUnit;
            jetParameters.InletEfficiency = Convert::ToFloat( inletEfficiency ) / PercentPerUnit;
            jetParameters.NozzleRadius = Convert::ToFloat( nozzleRadius ) * MillimetersPerMeter;
            jetParameters.WakeFactor = Convert::ToFloat( wakeFactor );
            jetParameters.MaximumStreamToVesselVelocityRatio = Convert::ToFloat( maximumStreamToVesselVelocityRatio );
            jetParameters.StaticReductionFactor = Convert::ToFloat( staticReductionFactor );
            jetParameters.HorizontalSplitterToBucketPivot = Convert::ToFloat( horizontalSplitterToBucketPivot ) * MillimetersPerMeter;
            jetParameters.BucketCylinderEndToBucketPivot = Convert::ToFloat( bucketCylinderEndToBucketPivot ) * MillimetersPerMeter;
            jetParameters.BucketCylinderPivotToBucketPivot = Convert::ToFloat( bucketCylinderPivotToBucketPivot ) * MillimetersPerMeter;
            jetParameters.BucketPivotOffset = Convert::ToFloat( bucketPivotOffset ) * MillimetersPerMeter;
            jetParameters.HorizontalSplitterToBucketCylinderEndAngle =
                DegreesToRadians( Convert::ToFloat( horizontalSplitterToBucketCylinderEndAngle ) );
            jetParameters.BucketCylinderPivotAngle = DegreesToRadians( Convert::ToFloat( bucketCylinderPivotAngle ) );
            jetParameters.BucketPivotToNozzlePivotOffset = Convert::ToFloat( bucketPivotToNozzlePivotOffset ) * MillimetersPerMeter;
            jetParameters.MinimumBucketCylinderPivotToBucketCylinderEnd =
                Convert::ToFloat( minimumBucketCylinderPivotToBucketCylinderEnd ) * MillimetersPerMeter;
            jetParameters.DuctOutletAngleInVertical = DegreesToRadians( Convert::ToFloat( ductOutletAngleInVertical ) );
            jetParameters.DuctOutletAngleInHorizontal = DegreesToRadians( Convert::ToFloat( ductOutletAngleInHorizontal ) );
            jetParameters.DuctEfficiency = Convert::ToFloat( ductEfficiency ) / PercentPerUnit;
            jetParameters.SteeringNozzleLimit = DegreesToRadians( Convert::ToFloat( steeringNozzleLimit ) );
            jetParameters.MinimumBucketCylinderExtension = Convert::ToFloat( minimumBucketCylinderExtension ) * MillimetersPerMeter;
            jetParameters.CutBucketCylinderExtension = Convert::ToFloat( cutBucketCylinderExtension ) * MillimetersPerMeter;
            jetParameters.DefaultZeroSpeedBucketCylinderExtension = Convert::ToFloat( defaultZeroSpeedBucketCylinderExtension ) * MillimetersPerMeter;
            jetParameters.MaximumBucketCylinderExtension = Convert::ToFloat( maximumBucketCylinderExtension ) * MillimetersPerMeter;
            jetParameters.SteeringSlope = Convert::ToFloat( steeringSlope );
            jetParameters.BucketCylinderSlope = Convert::ToFloat( bucketCylinderSlope );
            jetParameters.ImpellerRatingAt1000 = Convert::ToFloat( impellerRatingAt1000 ) / WattsPerKiloWatt;
        }
    }

    SteeringLookup steeringLookup;
    {
        // Note that depending on the linkage and the engineer recording the measurements the Angle may be +ve or -ve for Port or Starboard.
        // However the Jet Model requires the Port Steering Angle to ALWAYS be +ve (i.e. it assumes a certain linkage), and Starboard is always -ve.
        // So we just take what we're given and correct it here, if needed.
        // Dead-Ahead is always taken by definition as 0deg => 0%, as this is the baseline from which port and starboard angles are measured.
        // When 0 % is demanded, the actual measured dead-ahead will be used, which has the overall effect of warping this lookup to match
        // reality a little closer.
        // Also note that these angles INCLUDE the soft end-stops. So +/-100% here is at the soft end-stop.
        const SteeringLookup::Point table[]
        {
            {
                AlwaysPositive( PropulsionControlParameters::FullPortSteeringNozzleAngle() ),
                HJTypes::PercentageBipolar::FromConstant( -100.0f )
            },
            {
                HJTypes::AngleDegreesBipolar::FromConstant( 0.0 ),
                HJTypes::PercentageBipolar::FromConstant( 0.0f )
            },
            {
                AlwaysNegative( PropulsionControlParameters::FullStarboardSteeringNozzleAngle() ),
                HJTypes::PercentageBipolar::FromConstant( 100.0f )
            }
        };

        steeringLookup = SteeringLookup{ table };
        updateValid = updateValid && steeringLookup.IsValid();
    }

    ReverseLookup reverseLookup;
    {
        const auto fullyUpExtension = PropulsionOutputController::ReverseClearingIsEnabled()
                                                                    ? PropulsionControlParameters::CutBucketCylinderExtension()
                                                                    : PropulsionControlParameters::MinimumBucketCylinderExtension();

        // Unlike steering, the fully up extension is always the lower value (as the hydraulic ram is always on top of the reverse duct!)
        // Also unlike steering, zero speed is not a fixed baseline point. It is populated from the default here which is the "theoretical"
        // zero speed according to the model.
        // When 0 % is demanded, the actual measured zero-speed will be used, which has the overall effect of warping this lookup to match
        // reality a little closer.
        // Also note that these extensions INCLUDE the soft end-stops. So +/-100% here is at the soft end-stop.
        const ReverseLookup::Point table[]
        {
            {
                fullyUpExtension,
                HJTypes::PercentageBipolar::FromConstant( 100.0 )
            },
            {
                PropulsionControlParameters::DefaultZeroSpeedBucketCylinderExtension(),
                HJTypes::PercentageBipolar::FromConstant( 0.0 )
            },
            {
                PropulsionControlParameters::MaximumBucketCylinderExtension(),
                HJTypes::PercentageBipolar::FromConstant( -100.0 )
            }
        };

        reverseLookup = ReverseLookup{ table };
        updateValid = updateValid && reverseLookup.IsValid();
    }

    // Initialise ThrottleLookup
    HJTypes::RPM minimumShaftSpeed = HJTypes::RPM::Error;
    if ( Utilities::PropulsionIsElectricOnly( PropulsionControlParameters::PropulsionType() ) )
    {
        // For Electric or Series propulsion types, no throttle calibration is needed
        _throttleLookupIsRequired = false;
        _throttleLookup = {};
        // We take the minimum shaft speed from the Jet Model Parameters
        minimumShaftSpeed = PropulsionControlParameters::IdleRPM().Value;
    }
    else
    {
        // ... all other propulsion types require a throttle calibration
        _throttleLookupIsRequired = true;

        // PENDING - Apart from the throttle calibration accessors, Jet ModelManager's interface now deals in RPM
        // exclusively. So the throttle calibration doesn't really belong here any more - it doesn't have anything to
        // do with the jet model. Consider moving to be part of the Powertain Output Controller.

        // Don't consider a bad Throttle Lookup reason to not Init the Jet Model. It will still be partially useful without it.
        // There are always a fixed number of points, if any are OOR the calibration can be considered invalid.
        const auto* pbegin = PropulsionControlMeasurements::PrimaryShaftSpeedThrottleResponse();
        // We can construct directly from a Span of ShaftSpeedThrottleDemandPairs as each Pair is structurally equivalent to the ThrottleLookup::Point.
        _throttleLookup = ThrottleLookup{ Span{ pbegin, pbegin + PropulsionControlMeasurements::EngineSetupThrottleResponseMeasurementCount } };
        minimumShaftSpeed = _throttleLookup.InvertedGet( HJTypes::PercentageUnipolar::FromConstant( 0.0 ) );
    }

    // Check Vessel Parameters
    auto maximumShaftSpeed = PropulsionControlParameters::UpperJetShaftSpeedLimit().Value;
    auto jetDeadrise = PropulsionControlParameters::JetDeadrise();

    updateValid &= PropulsionControlParameters::ThrustVectorControlMethodIsEnabled() &&
                   IsInRange( maximumShaftSpeed ) &&
                   IsInRange( minimumShaftSpeed ) &&
                   IsInRange( jetDeadrise );

    // Initialise JetModel
    if ( updateValid )
    {
        _jetModel.Init( jetParameters,
                        Convert::ToInteger<uint16_t>( minimumShaftSpeed ),
                        Convert::ToInteger<uint16_t>( maximumShaftSpeed ),
                        DegreesToRadians( Convert::ToFloat( jetDeadrise ) ),
                        steeringLookup,
                        reverseLookup );
    }

    // Fetch the envelope from the JetModel
    const auto [status, envelope] = _jetModel.GetThrustEnvelope();
    _jetModelStatus = status;
    _envelope = envelope;
}

void JetModelManager::HandleHeadingAndVelocityFeedbackUpdated( SystemModels::AVX3::AdvancedController& advancedController,
                                                               const SystemModels::AVX3::SourceEvents& eventFlags )
{
    const auto surgeVesselVelocity = advancedController.SurgeVesselVelocityFeedback().Latched();
    const auto swayVesselVelocity = advancedController.SwayVesselVelocityFeedback().Latched();

    _vesselSpeed = ( surgeVesselVelocity.has_value() && swayVesselVelocity.has_value() )
                    ? Sign( Convert::ToFloat( surgeVesselVelocity.value() ) ) * Magnitude( Convert::ToFloat( surgeVesselVelocity.value() ),
                                                                                            Convert::ToFloat( swayVesselVelocity.value() ) )
                    : 0.0f;

    // We assume vessel velocity is 0 (because that's what bA2/CTL did)
    // PENDING: add vessel velocity - testing is required to confirm JetModel performs correctly with non-zero velocity
    _vesselSpeed = 0.0f;
}

void JetModelManager::PolarToSRT( HJTypes::AngleDegreesBipolar azimuth,
                                  HJTypes::PercentageUnipolar magnitude,
                                  HJTypes::ThrustLong maxMagnitude,
                                  HJTypes::RPM minimumShaftSpeed,
                                  HJTypes::PercentageBipolar& steering,
                                  HJTypes::PercentageBipolar& reverse,
                                  HJTypes::RPM& shaftSpeed )
{
    steering = steering.Unknown;
    reverse = reverse.Unknown;
    shaftSpeed = shaftSpeed.Unknown;

    if ( ThrustVectorControlMethodIsAvailable() && IsInRange( azimuth ) && IsInRange( magnitude ) )
    {
        // If we get a bung minimum shaft speed, stay with whatever we have now
        if ( IsInRange( minimumShaftSpeed ) )
        {
            _jetModel.SetMinimumShaftSpeed( Convert::ToFloat( minimumShaftSpeed ) );
        }

        float max = IsInRange( maxMagnitude ) ? maxMagnitude.ToFloat() : _envelope.Max();

        JetThrustInNewtons::Polar thrust{ DegreesToRadians( Convert::ToFloat( azimuth ) ),
                                          max * Convert::ToFloat( magnitude ) / 100.0f };

        const auto [status, jetSurfaceVariables] = _jetModel.CalculateJetSurfaceVariables( thrust, _vesselSpeed );
        if ( status == ErrorNo::ErrorOK )
        {
            steering = jetSurfaceVariables.Steering;
            reverse = jetSurfaceVariables.Reverse;
            shaftSpeed = jetSurfaceVariables.ShaftSpeed;
        }
    }
}

void JetModelManager::CartesianToSRT( HJTypes::PercentageBipolar x,
                                      HJTypes::PercentageBipolar y,
                                      HJTypes::RPM minimumShaftSpeed,
                                      HJTypes::PercentageBipolar& steering,
                                      HJTypes::PercentageBipolar& reverse,
                                      HJTypes::RPM& shaftSpeed )
{
    steering = steering.Unknown;
    reverse = reverse.Unknown;
    shaftSpeed = shaftSpeed.Unknown;

    if ( ThrustVectorControlMethodIsAvailable() && IsInRange( x ) && IsInRange( y ) )
    {
        // If we get a bung minimum shaft speed, stay with whatever we have now
        if ( IsInRange( minimumShaftSpeed ) )
        {
            _jetModel.SetMinimumShaftSpeed( Convert::ToFloat( minimumShaftSpeed ) );
        }

        JetThrustInNewtons::Cartesian thrust{ Convert::ToFloat( x ) / PercentPerUnit * _envelope.XMax( Convert::ToFloat( x ) > 0.0f ),
                                              Convert::ToFloat( y ) / PercentPerUnit * _envelope.YMax() };

        const auto [status, jetSurfaceVariables] = _jetModel.CalculateJetSurfaceVariables( thrust, _vesselSpeed );
        if ( status == ErrorNo::ErrorOK )
        {
            steering = jetSurfaceVariables.Steering;
            reverse = jetSurfaceVariables.Reverse;
            shaftSpeed = jetSurfaceVariables.ShaftSpeed;
        }
    }
}

void JetModelManager::SRTToPolar( HamJet::Types::HJTypes::PercentageBipolar steering,
                                  HamJet::Types::HJTypes::PercentageBipolar reverse,
                                  HamJet::Types::HJTypes::RPM shaftSpeed,
                                  HamJet::Types::HJTypes::AngleDegreesBipolar& azimuth,
                                  HamJet::Types::HJTypes::Signal& magnitude,
                                  HamJet::Types::HJTypes::ThrustLong maxMagnitude )
{
    azimuth = azimuth.Error;
    magnitude = magnitude.Error;

    if ( ThrustVectorControlMethodIsAvailable() && IsInRange( steering ) && IsInRange( reverse ) && IsInRange( shaftSpeed ) )
    {
        auto [status, thrust] = _jetModel.CalculateThrusts( JetSurfaceVariables{ steering, reverse, shaftSpeed },
                                                            _vesselSpeed );
        if ( status == ErrorNo::ErrorOK )
        {
            azimuth = Convert::FloatTo<HJTypes::AngleDegreesBipolar>( RadiansToDegrees( thrust.Azimuth() ) );
            magnitude = Convert::FloatTo<HJTypes::Signal>( thrust.Magnitude() * PercentPerUnit / maxMagnitude.ToFloat( _envelope.Max() ), true );
        }
    }
}

void JetModelManager::SRTToCartesian( HamJet::Types::HJTypes::PercentageBipolar steering,
                                      HamJet::Types::HJTypes::PercentageBipolar reverse,
                                      HamJet::Types::HJTypes::RPM shaftSpeed,
                                      HamJet::Types::HJTypes::SignalBipolar& x,
                                      HamJet::Types::HJTypes::SignalBipolar& y )
{
    x = x.Error;
    y = y.Error;

    if ( ThrustVectorControlMethodIsAvailable() && IsInRange( steering ) && IsInRange( reverse ) && IsInRange( shaftSpeed ) )
    {
        auto [status, thrust] = _jetModel.CalculateThrusts( JetSurfaceVariables { steering, reverse, shaftSpeed },
                                                            _vesselSpeed );
        if ( status == ErrorNo::ErrorOK )
        {
            x = Convert::FloatTo<HJTypes::SignalBipolar>( PercentPerUnit * thrust.X() / _envelope.XMax( ( thrust.X() > 0.0f ) ) );
            y = Convert::FloatTo<HJTypes::SignalBipolar>( PercentPerUnit * thrust.Y() / _envelope.YMax() );
        }
    }
}

PhysicalThrottle JetModelManager::ShaftRPMToEngineThrottle( JetShaftRPM shaftSpeed )
{
    const auto rpm = shaftSpeed.Value;
    HJTypes::PercentageUnipolar throttle = HJTypes::PercentageUnipolar::Unknown;
    if ( _throttleLookup.IsValid() )
    {
        throttle = _throttleLookup.Get( rpm );
    }
    else
    {
        // Fallback to a completely linear approximation
        // This is required to tune the Lookup in the first place!
        const auto idleRPM = PropulsionControlParameters::IdleRPM();
        const auto maximumRPM = PropulsionControlParameters::MaximumRPM();
        if ( IsInRange( idleRPM ) &&
             IsInRange( maximumRPM ) )
        {
            throttle = Convert::ScaleTo<HJTypes::PercentageUnipolar>( rpm, idleRPM.Value, maximumRPM.Value );
        }
    }
    return PhysicalThrottle{ throttle };
}

JetShaftRPM JetModelManager::EngineThrottleToShaftRPM( PhysicalThrottle throttle )
{
    HJTypes::RPM rpm = HJTypes::RPM::Error;
    if ( _throttleLookup.IsValid() )
    {
        rpm = _throttleLookup.InvertedGet( throttle.Value );
    }
    else
    {
        // Fallback to a completely linear approximation
        // This is required to tune the Lookup in the first place!
        const auto idleRPM = PropulsionControlParameters::IdleRPM();
        const auto maximumRPM = PropulsionControlParameters::MaximumRPM();
        if ( IsInRange( idleRPM ) &&
             IsInRange( maximumRPM ) )
        {
            rpm = Convert::ScaleTo<HJTypes::RPM>( throttle.Value, idleRPM.Value, maximumRPM.Value );
        }
    }
    return JetShaftRPM{ rpm };
}

bool JetModelManager::HandleJetThrustEnvelopeRequest( const AVX3Protocol::JetThrustEnvelopeParameterPairs& fields,
                                                      NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress,
                                                      NMEA2000Protocol::AcknowledgeGroupFunction& ack)
{
    bool sendAck = true;
    HJTypes::PropulsionLineLocation location = Context::PropulsionLineLocation();

    if ( fields.Location.IsRelevant() )
    {
        // This request is for retrieving the stored JetThrustEnvelope. Ignore.
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::AccessDenied;
    }
    else
    {
        if ( ErrorOK == _jetModelStatus )
        {
            AVX3Protocol::JetThrustEnvelope response( location,
                                                      Convert::FloatTo<HJTypes::ThrustLong>( _envelope.XAheadMax() ),
                                                      Convert::FloatTo<HJTypes::ThrustLong>( _envelope.XAsternMax() ),
                                                      Convert::FloatTo<HJTypes::ThrustLong>( _envelope.YMax() ) );

            NetworkService::Send( &response, sourceNetwork, sourceAddress );
            // We've sent the Response - DON'T send the Ack
            sendAck = false;
        }
        else
        {
            ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::CurrentlyUnavailable;
        }
    }

    return sendAck;
}
