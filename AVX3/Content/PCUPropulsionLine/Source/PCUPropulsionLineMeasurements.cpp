/// Manages the Measurements for the other classes in this Node.
///

#include "PCUPropulsionLineMeasurements.h"
#include "PropulsionControlMeasurements.h"
#include "PropulsionControlParameters.h"
#include "OperatingConditionManager.h"
#include "MembershipManager.h"

#include "HJNetworkComms/NetworkService.h"
#include "HJFileSystem/File.h"
#include "HJFileSystem/FileSystemManager.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Macros.h"
#include "HJDataUtilities/Unpacker.h"

using namespace AVX3;
using namespace HamJet::Types;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Protocols;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::DataAccess;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Comms::Network;


namespace
{
    // Local Data
    using ThrottleResponseDataItems = DataItems<ShaftSpeedThrottleDemandPair,
                                                PropulsionControlMeasurements::EngineSetupThrottleResponseMeasurementCount>;

    ThrottleResponseDataItems primaryShaftSpeedThrottleResponse( { RPM::Error, PercentageUnipolar::Error } );
    DataItem<PercentageUnipolar> steeringMidPosition( PercentageUnipolar::NotFitted );
    DataItem<PercentageUnipolar> reverseMidPosition( PercentageUnipolar::NotFitted );

    DataItem<RPM> throttleControllerMaximumTotalContribution( RPM::NotFitted );
    DataItem<GainLow> throttleControllerProportionalGain( GainLow::NotFitted );
    DataItem<GainLow> throttleControllerIntegralGain( GainLow::NotFitted );
    DataItem<Gain> throttleControllerAntiWindup( Gain::NotFitted );

    DataItem<HamJet::Types::HJTypes::GainBipolarHigh> staticCavitationProtectionCoefficientA( GainBipolarHigh::Error );
    DataItem<HamJet::Types::HJTypes::GainBipolarHigh> staticCavitationProtectionCoefficientB( GainBipolarHigh::Error );
    DataItem<HamJet::Types::HJTypes::RPM> staticCavitationProtectionCoefficientC( RPM::Error );

    // Local Functions
    ThrottleResponseDataItems* GetThrottleResponseMeasurements( ThrottleSurface throttleSurface )
    {
        ThrottleResponseDataItems* pthrottleMeasurements = nullptr;
        switch ( throttleSurface )
        {
            case ThrottleSurface::Primary:
                pthrottleMeasurements = &primaryShaftSpeedThrottleResponse;
                break;

            case ThrottleSurface::Secondary:
                Trace::WriteLine( "%s: Surface Not supported at this stage", __FUNCTION__ );
                break;

            default:
                Trace::WriteLine( "%s: Unsupported Surface", __FUNCTION__ );
                break;
        }

        return pthrottleMeasurements;
    }
}



void PCUPropulsionLineMeasurements::Init()
{
    // This is meant to just initialise the *class* - NOT to load any Measurements.
    if ( !Exists() )
    {
        static PCUPropulsionLineMeasurements theInstance;

        theInstance._status = ErrorNo::ErrorOK;
        Trace::WriteLine( "%s: ", __FUNCTION__ );
    }
}

void PCUPropulsionLineMeasurements::SetUp( PropulsionLineLocation location /*= PropulsionLineLocation::Unknown*/ )
{
    Trace::WriteLineIf( _Trace, "%s: {%s}", __FUNCTION__, ToString( location ) );

    Measurements::SetUp( MeasurementsFunction::PCUPropulsionLine, (uint8_t)location );
}


/// Handle a request for the Control Surface Set-up Data.
///
bool PCUPropulsionLineMeasurements::HandleEngineSetupThrottleResponseRequest(
                                                                const AVX3Protocol::EngineSetupThrottleResponseMeasurementsParameterPairs& fields,
                                                                NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress,
                                                                NMEA2000Protocol::AcknowledgeGroupFunction& ack )
{
    bool sendAck = true;

    if ( fields.Surface.IsRelevant() )
    {
        AVX3Protocol::EngineSetupThrottleResponseMeasurements response;
        response.Surface = fields.Surface.GetValue();

        ThrottleResponseDataItems* pthrottleMeasurements = GetThrottleResponseMeasurements( response.Surface );
        if ( pthrottleMeasurements != nullptr )
        {
            bool valuesAreInRange = true;
            for ( uint_fast8_t i = 0; i < PropulsionControlMeasurements::EngineSetupThrottleResponseMeasurementCount; i++ )
            {
                response.JetShaftSpeed[i] = pthrottleMeasurements->Value(i).ShaftSpeed;
                response.ThrottleOutput[i] = pthrottleMeasurements->Value(i).ThrottleDemand;

                valuesAreInRange &= ( IsInRange( response.JetShaftSpeed[i] ) && IsInRange( response.ThrottleOutput[i] ) );
            }

            if ( valuesAreInRange )
            {
                // All-good, send it
                NetworkService::Send( &response, sourceNetwork, sourceAddress );

                // We've sent the Response - DON'T send the Ack
                sendAck = false;
            }
            else
            {
                // The measurement is in error
                ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::CurrentlyUnavailable;
            }
        }
        else
        {
            // Unsupported Surface
            ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorInvalidParameter;
        }
    }
    else
    {
        // Leave the ack as whatever the default was - other handlers may want to set
        // something specific...
    }
    return sendAck;
}

/// Handle a command to set the Control Surface Set-up Data.
///
bool PCUPropulsionLineMeasurements::HandleEngineSetupThrottleResponseCommand(
                                                                const AVX3Protocol::EngineSetupThrottleResponseMeasurementsParameterPairs& fields,
                                                                NMEA2000Protocol::AcknowledgeGroupFunction& ack )
{
    if (OperatingConditionManager::OperatingCondition() != OperatingCondition::NonParticipating)
    {
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::AccessDenied;
    }
    else if (fields.Number() < fields.MaxNumber())
    {
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorIncompleteParameters;
    }
    else if ( fields.Surface.GetValue() != ThrottleSurface::Primary )
    {
        // Only support Primary at this stage
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorInvalidParameter;
    }
    else
    {
        // All good! Do that thang...
        // Assume success...
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::NoErrorAckOK;
        // All fields are relevant, we don't need to load prior values to handle non-relevant fields:
        AVX3Protocol::EngineSetupThrottleResponseMeasurements values;
        fields.ApplyRelevantFieldsToParameterGroup( values );

        // Save to file (also updates the Generation)
        if ( SavePGtoFile( PropulsionControlMeasurements::NVPrimaryThrottleFileID, values ) )
        {
            // Apply the new Measurements and tell everyone else
            ApplyMeasurements( values );
            MeasurementsUpdated();
        }
        else
        {
            ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorUnknown;
        }
    }
    // This is a Command - we ALWAYS send an Ack
    return true;
}

// Handle a request for the Propulsion-Line Axis Set-up Data.
//
bool PCUPropulsionLineMeasurements::HandlePropulsionLineSetupAxisRequest(
                                                                const AVX3Protocol::PropulsionLineSetupAxisMeasurementsParameterPairs& fields,
                                                                NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress,
                                                                NMEA2000Protocol::AcknowledgeGroupFunction& ack )
{
    bool sendAck = true;

    if ( fields.Axis.IsRelevant() )
    {
        AVX3Protocol::PropulsionLineSetupAxisMeasurements response;
        response.Axis = fields.Axis.GetValue();

        if ( IsValid( response.Axis ) )
        {
            response.Mid = ( response.Axis == JetAxis::Steering ) ? steeringMidPosition.Value()
                                                                  : reverseMidPosition.Value();
            if ( IsInRange( response.Mid ) )
            {
                // All-good, send it
                NetworkService::Send( &response, sourceNetwork, sourceAddress );

                // We've sent the Response - DON'T send the Ack
                sendAck = false;
            }
            else
            {
                // The measurement is in error
                ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::CurrentlyUnavailable;
            }
        }
        else
        {
            // Unsupported Axis
            ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorInvalidParameter;
        }
    }
    else
    {
        // Leave the ack as whatever the default was - other handlers may want to set something specific...
    }
    return sendAck;
}

// Handle a command to set the Propulsion-Line Axis Set-up Data.
//
bool PCUPropulsionLineMeasurements::HandlePropulsionLineSetupAxisCommand(
                                                                const AVX3Protocol::PropulsionLineSetupAxisMeasurementsParameterPairs& fields,
                                                                NMEA2000Protocol::AcknowledgeGroupFunction& ack)
{
    if ( !MembershipManager::IsOverridden() )
    {
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::AccessDenied;
    }
    else if ( fields.Number() < fields.MaxNumber() )
    {
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorIncompleteParameters;
    }
    else if ( !IsValid( fields.Axis.GetValue() ) )
    {
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorInvalidParameter;
    }
    else
    {
        // All good! Do that thang...
        // Assume success...
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::NoErrorAckOK;

        AVX3Protocol::PropulsionLineSetupAxisMeasurements values( (JetAxis)fields.Axis.GetValue(),
                                                                   fields.Mid.GetValue() );
        // Save to file (also updates the Generation)
        if ( SavePGtoFile( values.Axis == JetAxis::Steering ? PropulsionControlMeasurements::NVSteeringAxisFileID
                                                            : PropulsionControlMeasurements::NVReverseAxisFileID, values ) )
        {
            // Apply the new Measurements and tell everyone else
            ApplyMeasurements( values );
            MeasurementsUpdated();
        }
        else
        {
            ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorUnknown;
        }
    }
    // This is a Command - we ALWAYS send an Ack
    return true;
}


bool PCUPropulsionLineMeasurements::HandleStaticCavitationProtectionRequest(
                                                                NetworkPortReference sourceNetwork,
                                                                ISO11783Protocol::Address sourceAddress,
                                                                ISO11783Protocol::AcknowledgementMessage& ack )
{
    AVX3Protocol::StaticCavitationProtectionMeasurements response( staticCavitationProtectionCoefficientA.Value(),
                                                                   staticCavitationProtectionCoefficientB.Value(),
                                                                   staticCavitationProtectionCoefficientC.Value() );

    NetworkService::Send( &response, sourceNetwork, sourceAddress );

    // We've sent the Response - DON'T send the Ack
    return false;
}

bool PCUPropulsionLineMeasurements::HandleStaticCavitationProtectionCommand(
                                                                const AVX3Protocol::StaticCavitationProtectionMeasurementsParameterPairs& fields,
                                                                NMEA2000Protocol::AcknowledgeGroupFunction& ack )
{
    if ( !MembershipManager::IsOverridden() )
    {
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::AccessDenied;
    }
    else if ( fields.Number() < fields.MaxNumber() )
    {
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorIncompleteParameters;
    }
    else
    {
        // All good! Do that thang...
        // Assume success...
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::NoErrorAckOK;

        AVX3Protocol::StaticCavitationProtectionMeasurements values( fields.CoefficientA.GetValue(),
                                                                     fields.CoefficientB.GetValue(),
                                                                     fields.CoefficientC.GetValue() );

        // Save to file (also updates the Generation)
        if ( SavePGtoFile( PropulsionControlMeasurements::NVStaticCavitationProtectionFileID, values ) )
        {
            // Apply the new Measurements and tell everyone else
            ApplyMeasurements( values );
            MeasurementsUpdated();
        }
        else
        {
            ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorUnknown;
        }
    }
    // This is a Command - we ALWAYS send an Ack
    return true;
}

bool PCUPropulsionLineMeasurements::HandleEngineSetupThrottleControllerCoefficientsRequest( HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                                                            HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                                                                            HamJet::Protocols::ISO11783Protocol::AcknowledgementMessage& ack )
{
    bool sendAck = true;

    Trace::WriteLineIf( _Trace, "%s: ", __FUNCTION__ );

    AVX3Protocol::EngineSetupThrottleControllerCoefficients values
    {
        throttleControllerMaximumTotalContribution.Value(),
        throttleControllerProportionalGain.Value(),
        throttleControllerIntegralGain.Value(),
        throttleControllerAntiWindup.Value()
    };

    if ( NetworkService::Send( &values, sourceNetwork, sourceAddress ) )
    {
        // We've sent the Response - DON'T send the Ack
        sendAck = false;
    }

    return sendAck;
}


bool PCUPropulsionLineMeasurements::HandleEngineSetupThrottleControllerCoefficientsCommand( const HamJet::Protocols::AVX3Protocol::EngineSetupThrottleControllerCoefficientsParameterPairs& fields,
                                                                                            HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack )
{
    // We only need to be overridden for this to work. This allows live-tuning from FST.
    // Note: Always applied permanently, and missing values will just be left as is.
    // This is a bit different to some other measurements, but is going in a similar direction to the CAP design.
    if ( !MembershipManager::IsOverridden() )
    {
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::AccessDenied;
    }
    else
    {
        auto valueOrDefault = []( const auto& parameterPair, const auto fallback )
        {
            return parameterPair.IsRelevant() ? parameterPair.GetValue() : fallback;
        };
        // All good! Do that thang...

        AVX3Protocol::EngineSetupThrottleControllerCoefficients values
        {
            valueOrDefault( fields.MaximumTotalContribution,
                            PropulsionControlMeasurements::ThrottleControllerMaximumTotalContribution() ),
            valueOrDefault( fields.ProportionalGain,
                            PropulsionControlMeasurements::ThrottleControllerProportionalGain() ),
            valueOrDefault( fields.IntegralGain,
                            PropulsionControlMeasurements::ThrottleControllerIntegralGain() ),
            valueOrDefault( fields.AntiWindup,
                            PropulsionControlMeasurements::ThrottleControllerAntiWindup() )
        };

        // Assume success...
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::NoErrorAckOK;

        // Save to file (also updates the Generation)
        if ( SavePGtoFile( PropulsionControlMeasurements::NVThrottleControllerFileID, values ) )
        {
            // Apply the new Measurements and tell everyone else
            ApplyMeasurements( values );
            MeasurementsUpdated();
        }
        else
        {
            ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorUnknown;
        }
    }
    // This is a Command - we ALWAYS send an Ack
    return true;
}

void PCUPropulsionLineMeasurements::ApplyMeasurements( const AVX3Protocol::EngineSetupThrottleResponseMeasurements& values )
{
    auto pthrottleMeasurements = GetThrottleResponseMeasurements( values.Surface );
    if ( pthrottleMeasurements != nullptr )
    {
        for ( uint_fast8_t i = 0;
            ( i < PropulsionControlMeasurements::EngineSetupThrottleResponseMeasurementCount );
            i++ )
        {
            pthrottleMeasurements->Set( i, { values.JetShaftSpeed[i], values.ThrottleOutput[i] } );
        }
    }
}

void PCUPropulsionLineMeasurements::ApplyMeasurements( const HamJet::Protocols::AVX3Protocol::EngineSetupThrottleControllerCoefficients& values )
{
    throttleControllerMaximumTotalContribution.Set( values.MaximumTotalContribution );
    throttleControllerProportionalGain.Set( values.ProportionalGain );
    throttleControllerIntegralGain.Set( values.IntegralGain );
    throttleControllerAntiWindup.Set( values.AntiWindup );
}

void PCUPropulsionLineMeasurements::ApplyMeasurements( const AVX3Protocol::PropulsionLineSetupAxisMeasurements& values )
{
    if ( values.Axis == JetAxis::Steering )
    {
        steeringMidPosition.Set( values.Mid );
    }
    else if( values.Axis == JetAxis::Reverse )
    {
        reverseMidPosition.Set( values.Mid );
    }
    else
    {
        // Unrecognised Axis - someone has some work to do!
    }
}

void PCUPropulsionLineMeasurements::ApplyMeasurements( AVX3Protocol::StaticCavitationProtectionMeasurements values )
{
    staticCavitationProtectionCoefficientA.Set( values.CoefficientA );
    staticCavitationProtectionCoefficientB.Set( values.CoefficientB );
    staticCavitationProtectionCoefficientC.Set( values.CoefficientC );
}


FileID PCUPropulsionLineMeasurements::GetFileID( uint32_t index ) const
{
    // FileID::None terminates the restore sequence
    FileID fileID = FileID::None;

    _DEBUG_ASSERT_( Function() == MeasurementsFunction::PCUPropulsionLine );

    switch ( index )
    {
        case 0:
            fileID = FileIDFrom( AVX3Protocol::PGNEngineSetupThrottleResponseMeasurements, (uint8_t)ThrottleSurface::Primary,
                                 Function(), Location(), InstanceNumber() );
            break;
        case 1:
            fileID = FileIDFrom( AVX3Protocol::PGNPropulsionLineSetupAxisMeasurements, (uint8_t)JetAxis::Steering,
                                 Function(), Location(), InstanceNumber() );
            break;
        case 2:
            fileID = FileIDFrom( AVX3Protocol::PGNPropulsionLineSetupAxisMeasurements, (uint8_t)JetAxis::Reverse,
                                 Function(), Location(), InstanceNumber() );
            break;
        case 3:
            fileID = FileIDFrom( AVX3Protocol::PGNStaticCavitationProtectionMeasurements, 0,
                                 Function(), Location(), InstanceNumber() );
            break;
        case 4:
            fileID = FileIDFrom( AVX3Protocol::PGNEngineSetupThrottleControllerCoefficients, 0,
                                 Function(), Location(), InstanceNumber() );
            break;
    }
    return fileID;
}

void PCUPropulsionLineMeasurements::ResetMeasurements()
{
    Trace::WriteLineIf( _Trace, "%s: ", __FUNCTION__ );

    // DO NOT TOUCH the 'Generation' here - JUST reset the Measurements...

    primaryShaftSpeedThrottleResponse.ResetToDefault();
    throttleControllerMaximumTotalContribution.ResetToDefault();
    throttleControllerProportionalGain.ResetToDefault();
    throttleControllerIntegralGain.ResetToDefault();
    throttleControllerAntiWindup.ResetToDefault();
    steeringMidPosition.ResetToDefault();
    reverseMidPosition.ResetToDefault();
    staticCavitationProtectionCoefficientA.ResetToDefault();
    staticCavitationProtectionCoefficientB.ResetToDefault();
    staticCavitationProtectionCoefficientC.ResetToDefault();
}

bool PCUPropulsionLineMeasurements::LoadMeasurements()
{
    Trace::WriteLineIf( _Trace, "%s: ", __FUNCTION__ );
    bool somethingLoaded = false;

    // Load Engine Setup Throttle Response
    {
        AVX3Protocol::EngineSetupThrottleResponseMeasurements pgdata;

        if ( ReadPGfromFile( PropulsionControlMeasurements::NVPrimaryThrottleFileID, pgdata ) )
        {
            ApplyMeasurements( pgdata );
            somethingLoaded = true;
        }
        // else, leave as their default
    }
    // Load Engine Setup Throttle Controller Coefficients
    {
        AVX3Protocol::EngineSetupThrottleControllerCoefficients pgdata;

        if ( ReadPGfromFile( PropulsionControlMeasurements::NVThrottleControllerFileID, pgdata ) )
        {
            ApplyMeasurements( pgdata );
            somethingLoaded = true;
        }
        // else, leave as their default
    }
    // Load Steering Axis Setup Data
    {
        AVX3Protocol::PropulsionLineSetupAxisMeasurements pgdata;

        if ( ReadPGfromFile( PropulsionControlMeasurements::NVSteeringAxisFileID, pgdata ) )
        {
            ApplyMeasurements( pgdata );
            somethingLoaded = true;
        }
        // else, leave as their default
    }
    // Load Reverse Axis Setup Data
    {
        AVX3Protocol::PropulsionLineSetupAxisMeasurements pgdata;

        if ( ReadPGfromFile( PropulsionControlMeasurements::NVReverseAxisFileID, pgdata ) )
        {
            ApplyMeasurements( pgdata );
            somethingLoaded = true;
        }
        // else, leave as their default
    }

    // Load Static Cavitation Protection Measurements
    {
        AVX3Protocol::StaticCavitationProtectionMeasurements pgdata;

        if ( ReadPGfromFile( PropulsionControlMeasurements::NVStaticCavitationProtectionFileID, pgdata ) )
        {
            ApplyMeasurements( pgdata );
            somethingLoaded = true;
        }
        // else, leave as their default
    }

    Trace::WriteLineIf( _Trace && !somethingLoaded, "Couldn't Load ANY Measurements!!!" );
    return somethingLoaded;
}

bool PCUPropulsionLineMeasurements::SetupIsValid() const
{
    return IsValid( (PropulsionLineLocation)Location() );
}


const ShaftSpeedThrottleDemandPair* PropulsionControlMeasurements::PrimaryShaftSpeedThrottleResponse()
{
    return primaryShaftSpeedThrottleResponse.Values();
}

ShaftSpeedThrottleDemandPair PropulsionControlMeasurements::PrimaryShaftSpeedThrottleResponse( uint_fast8_t instance )
{
    return primaryShaftSpeedThrottleResponse.Value( instance );
}

RPM PropulsionControlMeasurements::ThrottleControllerMaximumTotalContribution()
{
    return throttleControllerMaximumTotalContribution.Value();
}

GainLow PropulsionControlMeasurements::ThrottleControllerProportionalGain()
{
    return throttleControllerProportionalGain.Value();
}

GainLow PropulsionControlMeasurements::ThrottleControllerIntegralGain()
{
    return throttleControllerIntegralGain.Value();
}

Gain PropulsionControlMeasurements::ThrottleControllerAntiWindup()
{
    return throttleControllerAntiWindup.Value();
}

PercentageUnipolar PropulsionControlMeasurements::SteeringMidPosition()
{
    // Use default calculated from parameter values if measured value has not been set.
    if ( steeringMidPosition.IsDefault() )
    {
        return PropulsionControlParameters::DefaultSteeringMidPosition();
    }
    return steeringMidPosition.Value();
}

PercentageUnipolar PropulsionControlMeasurements::ReverseMidPosition()
{
    // Use default calculated from parameter values if measured value has not been set.
    if ( reverseMidPosition.IsDefault() )
    {
        return PropulsionControlParameters::DefaultReverseMidPosition();
    }
    return reverseMidPosition.Value();
}

HamJet::Types::HJTypes::GainBipolarHigh PropulsionControlMeasurements::StaticCavitationProtectionCoefficientA()
{
    return staticCavitationProtectionCoefficientA.Value();
}

HamJet::Types::HJTypes::GainBipolarHigh PropulsionControlMeasurements::StaticCavitationProtectionCoefficientB()
{
    return staticCavitationProtectionCoefficientB.Value();
}

HamJet::Types::HJTypes::RPM PropulsionControlMeasurements::StaticCavitationProtectionCoefficientC()
{
    return staticCavitationProtectionCoefficientC.Value();
}
