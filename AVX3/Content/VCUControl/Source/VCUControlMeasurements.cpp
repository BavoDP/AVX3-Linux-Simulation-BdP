/// Manages the Measurements for the other classes in this Node.
///

#include "VCUControlMeasurements.h"
#include "VCUControlParameters.h"
#include "OperatingConditionManager.h"
#include "MembershipManager.h"
#include "LeadershipManager.h"
#include "Context.h"
#include "DataItem.h"

#include "SystemModelBase/PropulsionLineMap.h"
#include "HamRTime/Macros.h"
#include "HJDataUtilities/Convert.h"
#include "HJNetworkComms/NetworkService.h"
#include "HJThrustModels/VesselModel.h"

using namespace AVX3;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Protocols;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::Comms::Network;
using namespace HamJet::DataAccess;
using namespace HamJet::Models::Control;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::Types;

using HamJet::Models::System::PropulsionLineMap;


namespace
{
    DataItems<HJTypes::ThrustLong, SystemConstraints::MaximumPropulsionLines> jetAheadMax( HJTypes::ThrustLong::NotFitted );
    DataItems<HJTypes::ThrustLong, SystemConstraints::MaximumPropulsionLines> jetAsternMax( HJTypes::ThrustLong::NotFitted );
    DataItems<HJTypes::ThrustLong, SystemConstraints::MaximumPropulsionLines> jetSwayMax( HJTypes::ThrustLong::NotFitted );

    DataItem<HJTypes::PercentageShort> maximumSwayThrottle( HJTypes::PercentageShort::NotFitted );
    DataItem<HJTypes::PercentageShort> maximumAheadThrottle( HJTypes::PercentageShort::NotFitted );
    DataItem<HJTypes::PercentageShort> maximumAsternThrottle( HJTypes::PercentageShort::NotFitted );
    DataItem<HJTypes::PercentageShort> maximumYawThrottle( HJTypes::PercentageShort::NotFitted );
    DataItem<HJTypes::PercentageShort> threeAxisMaximumThrottle( HJTypes::PercentageShort::NotFitted );
    bool threeAxisThrottleMeasurementsArePermanent = false;

    DataItem<HJTypes::AngleDegrees> helmCompensation( HJTypes::AngleDegrees::NotFitted );
    DataItem<HJTypes::PercentageShort> sidewaysAheadDemand( HJTypes::PercentageShort::NotFitted );
    bool threeAxisSwayMeasurementsArePermanent = false;

    DataItem<HJTypes::PercentageShort> advancedControlsIdleThrottleJack( HJTypes::PercentageShort::NotFitted );
    bool vesselThrottleMeasurementsArePermanent = false;
}
// Anonymous namespace


void VCUControlMeasurements::Init()
{
    // This is meant to just initialise the *class* - NOT to load any Measurements.
    if ( !Exists() )
    {
        static VCUControlMeasurements theInstance;

        theInstance._status = ErrorNo::ErrorOK;
        Trace::WriteLine( "%s: ", __FUNCTION__ );
    }
}

void VCUControlMeasurements::Setup()
{
    Trace::WriteLineIf( _Trace, "%s: ", __FUNCTION__ );

    Measurements::SetUp( AVX3Types::MeasurementsFunction::VCUControl );
}


HJTypes::ThrustLong VesselControlMeasurements::JetThrustEnvelopeAheadMax(HJTypes::PropulsionLineLocation location)
{
    int32_t index = PropulsionLineMap::Index(location);
    if (index < 0)
    {
        return HJTypes::ThrustLong::NotFitted;
    }

    return jetAheadMax.Value(index);
}

HJTypes::ThrustLong VesselControlMeasurements::JetThrustEnvelopeAsternMax(HJTypes::PropulsionLineLocation location)
{
    int32_t index = PropulsionLineMap::Index(location);
    if (index < 0)
    {
        return HJTypes::ThrustLong::NotFitted;
    }

    return jetAsternMax.Value(index);
}

HJTypes::ThrustLong VesselControlMeasurements::JetThrustEnvelopeSwayMax(HJTypes::PropulsionLineLocation location)
{
    int32_t index = PropulsionLineMap::Index(location);
    if (index < 0)
    {
        return HJTypes::ThrustLong::NotFitted;
    }

    return jetSwayMax.Value(index);
}

HJTypes::PercentageShort VesselControlMeasurements::MaximumSwayThrottle()
{
    // Use initial parameter value if measured value has not been set.
    if ( maximumSwayThrottle.IsDefault() )
    {
        return VCUControlParameters::InitialMaximumSwayThrottle();
    }
    else
    {
        return maximumSwayThrottle.Value();
    }
}

HJTypes::PercentageShort VesselControlMeasurements::MaximumAheadThrottle()
{
    // Use initial parameter value if measured value has not been set.
    if ( maximumAheadThrottle.IsDefault() )
    {
        return VCUControlParameters::InitialMaximumAheadThrottle();
    }
    else
    {
        return maximumAheadThrottle.Value();
    }
}

HJTypes::PercentageShort VesselControlMeasurements::MaximumAsternThrottle()
{
    // Use initial parameter value if measured value has not been set.
    if ( maximumAsternThrottle.IsDefault() )
    {
        return VCUControlParameters::InitialMaximumAsternThrottle();
    }
    else
    {
        return maximumAsternThrottle.Value();
    }
}

HJTypes::PercentageShort VesselControlMeasurements::MaximumYawThrottle()
{
    // Use initial parameter value if measured value has not been set.
    if ( maximumYawThrottle.IsDefault() )
    {
        return VCUControlParameters::InitialMaximumYawThrottle();
    }
    else
    {
        return maximumYawThrottle.Value();
    }
}

HJTypes::PercentageShort VesselControlMeasurements::ThreeAxisMaximumThrottle()
{
    // Use initial parameter value if measured value has not been set.
    if ( threeAxisMaximumThrottle.IsDefault() )
    {
        return VCUControlParameters::InitialThreeAxisMaximumThrottle();
    }
    else
    {
        return threeAxisMaximumThrottle.Value();
    }
}

HJTypes::AngleDegrees VesselControlMeasurements::SwayHeadingCompensation()
{
    // Use initial parameter value if measured value has not been set.
    if ( helmCompensation.IsDefault() )
    {
        return VCUControlParameters::InitialHelmCompensation();
    }
    else
    {
        return helmCompensation.Value();
    }
}

HJTypes::PercentageShort VesselControlMeasurements::SwaySurgeCompensation()
{
    // Use initial parameter value if measured value has not been set.
    if ( sidewaysAheadDemand.IsDefault() )
    {
        return VCUControlParameters::InitialSidewaysAheadDemand();
    }
    else
    {
        return sidewaysAheadDemand.Value();
    }
}

HJTypes::PercentageShort VesselControlMeasurements::AdvancedControlsIdleThrottleJack()
{
    // Use initial parameter value if measured value has not been set.
    if ( advancedControlsIdleThrottleJack.IsDefault() )
    {
        // PENDING: JS - CAP once CAP is done these should be able to be combined into one
        return DEPRECATEDVesselControlParameters::AdvancedControlIdleThrottleJack();
    }
    else
    {
        return advancedControlsIdleThrottleJack.Value();
    }
}


bool VCUControlMeasurements::HandleJetThrustEnvelopeRequest( const AVX3Protocol::JetThrustEnvelopeParameterPairs& fields,
                                                             NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress,
                                                             NMEA2000Protocol::AcknowledgeGroupFunction& ack)
{
    bool sendAck = true;

    if (fields.Location.IsRelevant())
    {
        HJTypes::PropulsionLineLocation location = fields.Location.GetValue();
        if ( !IsValid( location ) )
        {
            ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorInvalidParameter;
        }
        else
        {
            AVX3Protocol::JetThrustEnvelope response(location,
                                                     VesselControlMeasurements::JetThrustEnvelopeAheadMax(location),
                                                     VesselControlMeasurements::JetThrustEnvelopeAsternMax(location),
                                                     VesselControlMeasurements::JetThrustEnvelopeSwayMax(location));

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

bool VCUControlMeasurements::HandleJetThrustEnvelopeCommand( const AVX3Protocol::JetThrustEnvelopeParameterPairs& fields,
                                                             NMEA2000Protocol::AcknowledgeGroupFunction& ack)
{
    if (OperatingConditionManager::OperatingCondition() != AVX3Types::OperatingCondition::NonParticipating)
    {
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::AccessDenied;
    }
    else if (fields.Number() < fields.MaxNumber())
    {
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorIncompleteParameters;
    }
    else
    {
        // All good! Do that thang...
        // Assume success...
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::NoErrorAckOK;

        HJTypes::PropulsionLineLocation location = fields.Location.GetValue();
        if ( !IsValid( location ) )
        {
            ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorInvalidParameter;
        }
        else
        {
            AVX3Protocol::JetThrustEnvelope values( location,
                                                    fields.AheadMax.GetValue(),
                                                    fields.AsternMax.GetValue(),
                                                    fields.SwayMax.GetValue() );

            File::FileID fileID = HJ_FILEID_FROM_PGN_AND_QUALIFIER(HamJet::Protocols::AVX3Protocol::PGNJetThrustEnvelope, values.Location);

            // Save to file (also updates the Generation)
            if ( SavePGtoFile(fileID, values) )
            {
                // Apply the new thrust envelopes to the local copy
                ApplyMeasurements( values );
                // Fire our trigger to inform the rest of the node of the change
                MeasurementsUpdated();
            }
            else
            {
                ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorUnknown;
            }
        }
    }

    // This is a Command - we ALWAYS send an Ack
    return true;
}

bool VCUControlMeasurements::HandleVesselThrustAllocationEnvelopeRequest( const AVX3Protocol::VesselThrustAllocationEnvelopeParameterPairs& fields,
                                                                          NetworkPortReference sourceNetwork,
                                                                          ISO11783Protocol::Address sourceAddress,
                                                                          NMEA2000Protocol::AcknowledgeGroupFunction& ack )
{
    bool sendAck = true;

    if (fields.ControlAllocationMethod.IsRelevant())
    {
        HJTypes::ControlAllocationMethod controlAllocationMethod = fields.ControlAllocationMethod.GetValue();
        if (controlAllocationMethod == HJTypes::ControlAllocationMethod::Invalid)
        {
            ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorInvalidParameter;
        }
        else
        {
            VesselThrustEnvelope vesselEnvelope = VesselModel::VesselThrustAllocationEnvelope(controlAllocationMethod);

            AVX3Protocol::VesselThrustAllocationEnvelope response( controlAllocationMethod, true,
                                                                   // PENDING: BT merge.
                                                                   // For now, return NotFitted, identical to the prior fill behaviour.
                                                                   HJTypes::SwayAllocationMethod::NotFitted,
                                                                   Convert::FloatTo<HJTypes::ThrustTremendouslyHighLonger>( vesselEnvelope.SurgeAsternMax() ),
                                                                   Convert::FloatTo<HJTypes::ThrustTremendouslyHighLonger>( vesselEnvelope.SwayMax() ),
                                                                   Convert::FloatTo<HJTypes::TorqueTremendouslyHighLonger>( vesselEnvelope.YawMax() ),
                                                                   Convert::FloatTo<HJTypes::ThrustTremendouslyHighLonger>( vesselEnvelope.SurgeAheadMax() ) );

            if (IsInRange(response.SurgeAheadMax) &&
                IsInRange(response.SurgeAsternMax) &&
                IsInRange(response.SwayMax) &&
                IsInRange(response.YawMax))
            {
                // the envelope is all-good, send it
                NetworkService::Send(&response, sourceNetwork, sourceAddress );

                // We've sent the Response - DON'T send the Ack
                sendAck = false;
            }
            else
            {
                // the envelope is in error, presumably it can't be calculated because of an invalid jetThrustEnvelope ...
                ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::CurrentlyUnavailable;
            }
        }
    }
    else
    {
        // Leave the ack as whatever the default was - other handlers may want to set
        // something specific...
    }
    return sendAck;
}

bool VCUControlMeasurements::HandleThreeAxisControlThrottleMeasurementsRequest( NetworkPortReference sourceNetwork,
                                                                                ISO11783Protocol::Address sourceAddress,
                                                                                ISO11783Protocol::AcknowledgementMessage& ack )
{
    AVX3Protocol::ThreeAxisControlThrottleMeasurements response;

    response.ValuesArePermanent = threeAxisThrottleMeasurementsArePermanent;
    response.MaximumSwayThrottle = VesselControlMeasurements::MaximumSwayThrottle();
    response.MaximumAheadThrottle = VesselControlMeasurements::MaximumAheadThrottle();
    response.MaximumAsternThrottle = VesselControlMeasurements::MaximumAsternThrottle();
    response.MaximumYawThrottle = VesselControlMeasurements::MaximumYawThrottle();
    response.MaximumThrottle = VesselControlMeasurements::ThreeAxisMaximumThrottle();
    NetworkService::Send( &response, sourceNetwork, sourceAddress );

    // We've sent the Response - DON'T send the Ack
    return false;
}

bool VCUControlMeasurements::HandleThreeAxisControlThrottleMeasurementsCommand(
                                                                    const AVX3Protocol::ThreeAxisControlThrottleMeasurementsParameterPairs& fields,
    NMEA2000Protocol::AcknowledgeGroupFunction & ack )
{
    if ( fields.Number() < fields.MaxNumber() )
    {
        // Haven't got everything we need...
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorIncompleteParameters;
    }
    else if ( !MembershipManager::IsOverridden() )
    {
        // Commanding three axis throttle measurements, but not Overridden...
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::AccessDenied;
    }
    else
    {
        // All good! Do that thang...
        // Assume success...
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::NoErrorAckOK;

        AVX3Protocol::ThreeAxisControlThrottleMeasurements values( fields.ValuesArePermanent.GetValue(),
                                                                   fields.MaximumSwayThrottle.GetValue(),
                                                                   fields.MaximumAheadThrottle.GetValue(),
                                                                   fields.MaximumAsternThrottle.GetValue(),
                                                                   fields.MaximumYawThrottle.GetValue(),
                                                                   fields.MaximumThrottle.GetValue(),
                                                                   fields.MaximumSwayThrottleWithBowThruster.GetValue() );
        if ( values.ValuesArePermanent )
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

bool VCUControlMeasurements::HandleThreeAxisControlSwayMeasurementsRequest( NetworkPortReference sourceNetwork,
                                                                            ISO11783Protocol::Address sourceAddress,
                                                                            ISO11783Protocol::AcknowledgementMessage& ack )
{
    AVX3Protocol::ThreeAxisControlSwayMeasurements response;

    response.ValuesArePermanent = threeAxisSwayMeasurementsArePermanent;
    response.SwayHeadingCompensation = VesselControlMeasurements::SwayHeadingCompensation();
    response.SwaySurgeCompensation = VesselControlMeasurements::SwaySurgeCompensation();
    NetworkService::Send( &response, sourceNetwork, sourceAddress );

    // We've sent the Response - DON'T send the Ack
    return false;
}

bool VCUControlMeasurements::HandleThreeAxisControlSwayMeasurementsCommand( const AVX3Protocol::ThreeAxisControlSwayMeasurementsParameterPairs& fields,
                                                                            NMEA2000Protocol::AcknowledgeGroupFunction & ack )
{
    if ( fields.Number() < fields.MaxNumber() )
    {
        // Haven't got everything we need...
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorIncompleteParameters;
    }
    else if ( !MembershipManager::IsOverridden() )
    {
        // Commanding three axis sway measurements, but not Overridden...
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::AccessDenied;
    }
    else
    {
        // All good! Do that thang...
        // Assume success...
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::NoErrorAckOK;

        AVX3Protocol::ThreeAxisControlSwayMeasurements values( fields.ValuesArePermanent.GetValue(),
                                                               fields.SwayHeadingCompensation.GetValue(),
                                                               fields.SwaySurgeCompensation.GetValue() );

        if ( values.ValuesArePermanent )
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

bool VCUControlMeasurements::HandleVesselThrottleMeasurementsRequest( NetworkPortReference sourceNetwork,
                                                                      ISO11783Protocol::Address sourceAddress,
                                                                      ISO11783Protocol::AcknowledgementMessage& ack )
{
    AVX3Protocol::VesselThrottleMeasurements response( vesselThrottleMeasurementsArePermanent, VesselControlMeasurements::AdvancedControlsIdleThrottleJack() );

    // All-good, send it
    NetworkService::Send( &response, sourceNetwork, sourceAddress );

    // We've sent the Response - DON'T send the Ack
    return false;
}

bool VCUControlMeasurements::HandleVesselThrottleMeasurementsCommand( const AVX3Protocol::VesselThrottleMeasurementsParameterPairs& fields,
                                                                      NMEA2000Protocol::AcknowledgeGroupFunction& ack )
{
    if ( fields.Number() < fields.MaxNumber() )
    {
        // Haven't got everything we need...
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorIncompleteParameters;
    }
    else if ( !MembershipManager::IsOverridden() )
    {
        // Commanding, but not Overridden...
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::AccessDenied;
    }
    else
    {
        // All good! Do that thang...
        // Assume success...
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::NoErrorAckOK;

        AVX3Protocol::VesselThrottleMeasurements values( fields.ValuesArePermanent.GetValue(), fields.AdvancedControlsIdleThrottleJack.GetValue() );

        if ( values.ValuesArePermanent )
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


// Save these measurement into local members for use by VCUControlParameters
void VCUControlMeasurements::ApplyMeasurements(const AVX3Protocol::JetThrustEnvelope& values)
{
    int32_t index = PropulsionLineMap::Index(values.Location);
    _DEBUG_ASSERT_(0 <= index && index < jetAheadMax.Count);
    _DEBUG_ASSERT_(0 <= index && index < jetAsternMax.Count);
    _DEBUG_ASSERT_(0 <= index && index < jetSwayMax.Count);

    jetAheadMax.Set(index, values.AheadMax);
    jetAsternMax.Set(index, values.AsternMax);
    jetSwayMax.Set(index, values.SwayMax);
}

void VCUControlMeasurements::ApplyMeasurements( const AVX3Protocol::ThreeAxisControlSwayMeasurements& values )
{
    helmCompensation.Set( values.SwayHeadingCompensation );
    sidewaysAheadDemand.Set( values.SwaySurgeCompensation );
    threeAxisSwayMeasurementsArePermanent = values.ValuesArePermanent;
}

void VCUControlMeasurements::ApplyMeasurements( const AVX3Protocol::ThreeAxisControlThrottleMeasurements& values )
{
    maximumSwayThrottle.Set( values.MaximumSwayThrottle );
    maximumAheadThrottle.Set( values.MaximumAheadThrottle );
    maximumAsternThrottle.Set( values.MaximumAsternThrottle );
    maximumYawThrottle.Set( values.MaximumYawThrottle );
    threeAxisMaximumThrottle.Set( values.MaximumThrottle );
    threeAxisThrottleMeasurementsArePermanent = values.ValuesArePermanent;
}

void VCUControlMeasurements::ApplyMeasurements( const AVX3Protocol::VesselThrottleMeasurements& values )
{
    vesselThrottleMeasurementsArePermanent = values.ValuesArePermanent;
    advancedControlsIdleThrottleJack.Set( values.AdvancedControlsIdleThrottleJack );
}

HJTypes::FileID VCUControlMeasurements::GetFileID( uint32_t index ) const
{
    // FileID::None terminates the restore sequence
    HJTypes::FileID fileID = HJTypes::FileID::None;

    _DEBUG_ASSERT_( Function() == AVX3Types::MeasurementsFunction::VCUControl );

    switch ( index )
    {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            // Restore Thrust Envelopes (we always restore all 6 P-Lines)
            {
                uint_fast8_t boundPropulsionLineCount = Context::PropulsionLineCount();
                HJTypes::PropulsionLineLocation location = PropulsionLineMap::Location( index, boundPropulsionLineCount );
                fileID = HJ_FILEID_FROM_PGN_AND_QUALIFIER( AVX3Protocol::PGNJetThrustEnvelope, location );
            }
            break;
        case 6:
            // Restore Three Axis Control Throttle Measurements
            fileID = HJ_FILEID_FROM_PGN( AVX3Protocol::PGNThreeAxisControlThrottleMeasurements );
            break;
        case 7:
            // Restore Three Axis Control Sway Measurements
            fileID = HJ_FILEID_FROM_PGN( AVX3Protocol::PGNThreeAxisControlSwayMeasurements );
            break;
        case 8:
            // Restore Vessel Throttle Measurements
            fileID = HJ_FILEID_FROM_PGN( AVX3Protocol::PGNVesselThrottleMeasurements );
            break;
    }

    return fileID;
}

HJTypes::FileID VCUControlMeasurements::LocalFileIDFrom( HJTypes::FileID backupFileID ) const
{
    // We asked for (and got) exactly what we need...
    return backupFileID;
}

void VCUControlMeasurements::ResetMeasurements()
{
    Trace::WriteLineIf( _Trace, "%s: ", __FUNCTION__ );

    // DO NOT TOUCH the 'Generation' here - JUST reset the Measurements...

    jetAheadMax.ResetToDefault();
    jetAsternMax.ResetToDefault();
    jetSwayMax.ResetToDefault();

    helmCompensation.ResetToDefault();
    sidewaysAheadDemand.ResetToDefault();
    threeAxisSwayMeasurementsArePermanent = false;

    maximumSwayThrottle.ResetToDefault();
    maximumAheadThrottle.ResetToDefault();
    maximumAsternThrottle.ResetToDefault();
    maximumYawThrottle.ResetToDefault();
    threeAxisMaximumThrottle.ResetToDefault();
    threeAxisThrottleMeasurementsArePermanent = false;

    advancedControlsIdleThrottleJack.ResetToDefault();
    vesselThrottleMeasurementsArePermanent = false;
}

bool VCUControlMeasurements::LoadMeasurements()
{
    Trace::WriteLineIf( _Trace, "%s: ", __FUNCTION__ );
    bool somethingLoaded = false;

    // Load Thrust Envelope
    {
        uint_fast8_t boundPropulsionLineCount = Context::PropulsionLineCount();
        if ( boundPropulsionLineCount == 0 )
        {
            // No Propulsion-Lines to Load Measurements for.
            // More than likely just not bound yet.
        }
        else
        {
            for ( uint_fast8_t propulsionLineIndex = 0; propulsionLineIndex < SystemConstraints::MaximumPropulsionLines; ++propulsionLineIndex )
            {
                AVX3Protocol::JetThrustEnvelope jetThrustEnvelope;

                File::FileID fileID = HJ_FILEID_FROM_PGN_AND_QUALIFIER( jetThrustEnvelope.PGN(),
                                                                PropulsionLineMap::Location( propulsionLineIndex, boundPropulsionLineCount ) );

                if ( ReadPGfromFile( fileID, jetThrustEnvelope ) )
                {
                    ApplyMeasurements( jetThrustEnvelope );
                    somethingLoaded = true;
                }
                // else, leave as their default
            }
        }
    }

    // Load Three Axis Control Throttle Measurements
    {
        AVX3Protocol::ThreeAxisControlThrottleMeasurements pgdata;

        File::FileID fileID = HJ_FILEID_FROM_PGN( pgdata.PGN() );

        if ( ReadPGfromFile( fileID, pgdata ) )
        {
            ApplyMeasurements( pgdata );
            somethingLoaded = true;
        }
        // else, leave as their default
    }

    // Load Three Axis Control Sway Measurements
    {
        AVX3Protocol::ThreeAxisControlSwayMeasurements pgdata;

        File::FileID fileID = HJ_FILEID_FROM_PGN( pgdata.PGN() );

        if ( ReadPGfromFile( fileID, pgdata ) )
        {
            ApplyMeasurements( pgdata );
            somethingLoaded = true;
        }
        // else, leave as their default
    }

    // Load Vessel Throttle Measurements
    {
        AVX3Protocol::VesselThrottleMeasurements pgdata;

        File::FileID fileID = HJ_FILEID_FROM_PGN( pgdata.PGN() );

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


void VCUControlMeasurements::OnChangeOfPositionDetected()
{
    // DO NOT ERASE the Measurements directory!!! This would also ERASE the Vessel Identity!!! Very bad!!!
    // For the VCUControl the Measurements were wiped when the Vessel Identifier (GUID) was written - so there won't be any
    // Measurements at all present at that point - and for VCUControl that should be the *ONLY* time this trigger gets pulled.
    // *UNLESS* the Measurements Setup File has become bung somehow. If it exists then it's clearly not right somehow, so let's
    // delete it and trigger a restore...
    Trace::WriteLine( "%s: Measurements Setup File and Generation cleared...", __FUNCTION__ );
    if ( HamJet::DataAccess::NVFileSystem* pfileSystem = HamJet::DataAccess::FileSystemManager::NVFileSystem();
         pfileSystem != nullptr )
    {
        (void)pfileSystem->DeleteFile( _StorageNVDirectoryID, SetupFileID );
    }
    // Wipe the Generation as we want this to trigger a Restore from Backup if that's possible
    ClearGeneration();
}

const NodeNetworkInfo* VCUControlMeasurements::FindBackupNodeNetworkInfo() const
{
    // By default, the Backup is in the Leading VCUControl - but we ARE the VCUControl, and we may be leading - so always look to our Peer...
    if ( auto* pnode = LeadershipManager::PeerNode();
         pnode != nullptr )
    {
        return pnode->FirstPresentNetworkInfo();
    }
    return nullptr;
}
