/// Manages the Measurements for the other classes in this Node.
///

#include "CCUControlMeasurements.h"
#include "CCUControl.h"
#include "CCUControlParameters.h"
#include "OperatingConditionManager.h"
#include "MembershipManager.h"
#include "LeadershipManager.h"
#include "Context.h"

#include "AVX3SystemTracking/NodeTracker.h"
#include "AVX3SystemModel/Caster.h"
#include "SystemModelBase/PropulsionLineMap.h"
#include "HJDataUtilities/Unpacker.h"
#include "HJDataUtilities/Convert.h"
#include "HJNetworkComms/NetworkService.h"
#include "HJIdentity/NodeIdentity.h"
#include "HJThrustModels/VesselModel.h"
#include "HamRTime/Math/Math.h"
#include "HamRTime/Diagnostics/Debug.h"


using namespace AVX3;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Protocols;
using namespace HamJet::DataAccess;
using namespace HamJet::Comms::Network;
using namespace HamJet::Characteristics::Identity;
using namespace HamJet::Models;
using namespace HamJet::Models::Control;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::Data::Utilities;
using namespace HamJet::RTE;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::SystemAccess::AVX3;

using HamJet::Models::System::PropulsionLineMap;

namespace
{
    // Local Data
    using ThrottleResponseDataItems = DataItems<ShaftSpeedThrottleDemandPair, PropulsionControlMeasurements::EngineSetupThrottleResponseMeasurementCount>;
    ThrottleResponseDataItems primaryShaftSpeedThrottleResponse( { RPM::Error, PercentageUnipolar::Error } );

    DataItems<ThrustLong, SystemConstraints::MaximumPropulsionLines> jetAheadMax( ThrustLong::NotFitted );
    DataItems<ThrustLong, SystemConstraints::MaximumPropulsionLines> jetAsternMax( ThrustLong::NotFitted );
    DataItems<ThrustLong, SystemConstraints::MaximumPropulsionLines> jetSwayMax( ThrustLong::NotFitted );

    DataItem<PercentageShort> maximumSwayThrottle( PercentageShort::NotFitted );
    DataItem<PercentageShort> maximumAheadThrottle( PercentageShort::NotFitted );
    DataItem<PercentageShort> maximumAsternThrottle( PercentageShort::NotFitted );
    DataItem<PercentageShort> maximumYawThrottle( PercentageShort::NotFitted );
    DataItem<PercentageShort> threeAxisMaximumThrottle( PercentageShort::NotFitted );
    bool threeAxisThrottleMeasurementsArePermanent = false;

    DataItem<AngleDegrees> helmCompensation( AngleDegrees::NotFitted );
    DataItem<PercentageShort> sidewaysAheadDemand( PercentageShort::NotFitted );
    bool threeAxisSwayMeasurementsArePermanent = false;

    DataItem<Current> steeringPlusIdeadband( Current::NotFitted );
    DataItem<Current> steeringMinusIdeadband( Current::NotFitted );

    DataItem<Ratio> steeringLowPoint( Ratio::NotFitted );
    // PENDING:(WLF:):-Thunky-Jet-: Not used anymore! Remove altogether??? Or keep purely for User familiarity in Jet-Setup Screens???
    DataItem<Ratio> steeringCentre( Ratio::NotFitted );
    DataItem<Ratio> steeringHighPoint( Ratio::NotFitted );

    DataItem<Current> reversePlusIdeadband( Current::NotFitted );
    DataItem<Current> reverseMinusIdeadband( Current::NotFitted );

    DataItem<Ratio> reverseLowPoint( Ratio::NotFitted );
    // PENDING:(WLF:):-Thunky-Jet-: Not used anymore! Remove altogether??? Or keep purely for User familiarity in Jet-Setup Screens???
    DataItem<Ratio> reverseCentre( Ratio::NotFitted );
    DataItem<Ratio> reverseHighPoint( Ratio::NotFitted );

    DataItem<HJTypes::PercentageShort> advancedControlsIdleThrottleJack( HJTypes::PercentageShort::NotFitted );
    bool vesselThrottleMeasurementsArePermanent = false;

    DataItem<RPM> throttleControllerMaximumTotalContribution( RPM::NotFitted );
    DataItem<GainLow> throttleControllerProportionalGain( GainLow::NotFitted );
    DataItem<GainLow> throttleControllerIntegralGain( GainLow::NotFitted );
    DataItem<Gain> throttleControllerAntiWindup( Gain::NotFitted );

    DataItem<PercentageUnipolar> steeringMidPosition( PercentageUnipolar::NotFitted );
    DataItem<PercentageUnipolar> reverseMidPosition( PercentageUnipolar::NotFitted );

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
// Anonymous namespace


void CCUControlMeasurements::Init()
{
    // This is meant to just initialise the *class* - NOT to load any Measurements.
    if ( !Measurements::Exists() )
    {
        static CCUControlMeasurements theInstance;

        theInstance._status = ErrorNo::ErrorOK;
        Trace::WriteLine( "%s: ", __FUNCTION__ );
    }
}

void CCUControlMeasurements::Setup( NodeNumber nodeNumber,
                                    PropulsionLineLocation location /*= PropulsionLineLocation::Unknown*/ )
{
    Trace::WriteLineIf( _Trace, "%s: {%u: %s}", __FUNCTION__, (uint8_t)nodeNumber, ToString( location ) );

    // Apply the Setup that was passed in
    // This is wot will get saved to NV if we don't have a Setup, or if we erase the Measurements below...
    Measurements::SetUp( MeasurementsFunction::CCUControl, (uint8_t)location, ((uint8_t)nodeNumber) & 0x1 );
    // NOTE that at this point the Current Generation will be 'NotFitted' (None) or valid (if we have been re-bound)
}


FileID CCUControlMeasurements::GetFileID( uint32_t index ) const
{
    // FileID::None terminates the restore sequence
    FileID fileID = FileID::None;

    _DEBUG_ASSERT_( Function() == MeasurementsFunction::CCUControl );

    switch ( index )
    {
    case 0:
        fileID = FileIDFrom( AVX3Protocol::PGNJetSetupAxisMeasurements, (uint8_t)JetAxis::Steering,
                             Function(), Location(), InstanceNumber() );
        break;
    case 1:
        fileID = FileIDFrom( AVX3Protocol::PGNJetSetupAxisMeasurements, (uint8_t)JetAxis::Reverse,
                             Function(), Location(), InstanceNumber() );
        break;
    case 2:
        // Restore Vessel Throttle Measurements
        fileID = FileIDFrom( AVX3Protocol::PGNVesselThrottleMeasurements, 0,
                             Function(), Location(), InstanceNumber() );
        break;
    case 3:
        fileID = FileIDFrom( AVX3Protocol::PGNEngineSetupThrottleResponseMeasurements, (uint8_t)ThrottleSurface::Primary,
                             Function(), Location(), InstanceNumber() );
        break;
    case 4:
        // Restore Three Axis Control Throttle Measurements
        fileID = FileIDFrom( AVX3Protocol::PGNThreeAxisControlThrottleMeasurements, 0,
                             Function(), Location(), InstanceNumber() );
        break;
    case 5:
        // Restore Three Axis Control Sway Measurements
        fileID = FileIDFrom( AVX3Protocol::PGNThreeAxisControlSwayMeasurements, 0,
                             Function(), Location(), InstanceNumber() );
        break;
    case 6:
        fileID = FileIDFrom( AVX3Protocol::PGNPropulsionLineSetupAxisMeasurements, (uint8_t)JetAxis::Steering,
                             Function(), Location(), InstanceNumber() );
        break;
    case 7:
        fileID = FileIDFrom( AVX3Protocol::PGNPropulsionLineSetupAxisMeasurements, (uint8_t)JetAxis::Reverse,
                             Function(), Location(), InstanceNumber() );
        break;
    case 8:
    case 9:
    case 10:
    case 11:
        // Restore Thrust Envelopes (we always restore all 4 P-Lines)
        {
            uint_fast8_t boundPropulsionLineCount = Context::PropulsionLineCount();
            HJTypes::PropulsionLineLocation location = PropulsionLineMap::Location( index - 8, boundPropulsionLineCount );
            fileID = FileIDFrom( AVX3Protocol::PGNJetThrustEnvelope, (uint8_t) location, Function(), Location(), InstanceNumber() );
        }
        break;
    case 12:
        fileID = FileIDFrom( AVX3Protocol::PGNStaticCavitationProtectionMeasurements, 0,
                             Function(), Location(), InstanceNumber() );
        break;
    case 13:
        fileID = FileIDFrom( AVX3Protocol::PGNEngineSetupThrottleControllerCoefficients, 0,
                             Function(), Location(), InstanceNumber() );
        break;
    }

    return fileID;
}

void CCUControlMeasurements::ResetMeasurements()
{
    Trace::WriteLineIf( _Trace, "%s: ", __FUNCTION__ );

    // DO NOT TOUCH the 'Generation' here - JUST reset the Measurements...

    steeringPlusIdeadband.ResetToDefault();
    steeringMinusIdeadband.ResetToDefault();

    steeringLowPoint.ResetToDefault();
    steeringCentre.ResetToDefault();
    steeringHighPoint.ResetToDefault();

    reversePlusIdeadband.ResetToDefault();
    reverseMinusIdeadband.ResetToDefault();

    reverseLowPoint.ResetToDefault();
    reverseCentre.ResetToDefault();
    reverseHighPoint.ResetToDefault();

    maximumSwayThrottle.ResetToDefault();
    maximumAheadThrottle.ResetToDefault();
    maximumAsternThrottle.ResetToDefault();
    maximumYawThrottle.ResetToDefault();
    threeAxisMaximumThrottle.ResetToDefault();
    threeAxisThrottleMeasurementsArePermanent = false;

    advancedControlsIdleThrottleJack.ResetToDefault();
    vesselThrottleMeasurementsArePermanent = false;

    helmCompensation.ResetToDefault();
    sidewaysAheadDemand.ResetToDefault();
    threeAxisSwayMeasurementsArePermanent = false;

    primaryShaftSpeedThrottleResponse.ResetToDefault();

    throttleControllerMaximumTotalContribution.ResetToDefault();
    throttleControllerProportionalGain.ResetToDefault();
    throttleControllerIntegralGain.ResetToDefault();
    throttleControllerAntiWindup.ResetToDefault();

    jetAheadMax.ResetToDefault();
    jetAsternMax.ResetToDefault();
    jetSwayMax.ResetToDefault();

    steeringMidPosition.ResetToDefault();
    reverseMidPosition.ResetToDefault();

    staticCavitationProtectionCoefficientA.ResetToDefault();
    staticCavitationProtectionCoefficientB.ResetToDefault();
    staticCavitationProtectionCoefficientC.ResetToDefault();
}

bool CCUControlMeasurements::LoadMeasurements()
{
    Trace::WriteLineIf( _Trace, "%s: ", __FUNCTION__ );
    // It's quite possible to have only one of Steering/Reverse Measurements (such as a Dual JCU)
    // So we only care if SOMETHING got loaded...
    bool somethingLoaded = false;

    somethingLoaded |= LoadJetSetupAxisMeasurements( JetAxis::Steering );
    somethingLoaded |= LoadJetSetupAxisMeasurements( JetAxis::Reverse );
    somethingLoaded |= LoadPropulsionLineMeasurements();
    somethingLoaded |= LoadThreeAxisControlThrottleMeasurements();
    somethingLoaded |= LoadThreeAxisControlSwayMeasurements();
    somethingLoaded |= LoadVesselThrottleMeasurements();
    somethingLoaded |= LoadThrustEnvelope();

    Trace::WriteLineIf( _Trace && !somethingLoaded, "Couldn't Load ANY Measurements!!!" );
    return somethingLoaded;
}


bool CCUControlMeasurements::SetupIsValid() const
{
    return (IsValid( Function() ) && IsValid( (PropulsionLineLocation)Location() ));
}

void CCUControlMeasurements::OnChangeOfPositionDetected()
{
    // DO NOT ERASE the Measurements directory!!! This would also ERASE the Vessel Identity!!! Very bad!!!
    // For the CCUControl the Measurements were wiped when the Vessel Identifier (GUID) was written - so there won't be any
    // Measurements at all present at that point - and for CCUControl that should be the *ONLY* time this trigger gets pulled.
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

// PENDING CAP: Potentially temporary. We'll have another look at this soon.
const SystemModels::AVX3::NodeNetworkInfo* CCUControlMeasurements::FindBackupNodeNetworkInfo() const
{
    const SystemModels::AVX3::NodeNetworkInfo* pnetworkInfo = nullptr;
    if ( CCUControl::Binding().PropulsionLineCount == 1 )
    {
        // Single jet CCU, we need to look at the peer store as specified
        if ( ( CCUControl::Binding().PeerMeasurementsBackupStoreIsFitted ) &&
             ( CCUControl::Binding().PeerMeasurementsBackupStore.IsValid() ) )
        {
            auto* punit = NodeTracker::FindTrustedUnit( CCUControl::Binding().PeerMeasurementsBackupStore.UnitDesignReference );
            auto* psdu = Caster::Cast<StationDisplayUnit>( punit );
            if ( psdu != nullptr )
            {
                pnetworkInfo = psdu->DisplayNode().FirstPresentNetworkInfo();
            }
        }
    }
    else
    {
        // By default, the Backup is in the Leading CCUControl -
        // but we ARE the CCUControl, and we may be leading - so always look to our Peer...
        if ( auto* pnode = LeadershipManager::PeerNode();
             pnode != nullptr )
        {
            pnetworkInfo = pnode->FirstPresentNetworkInfo();
        }
    }
    return pnetworkInfo;
}


bool CCUControlMeasurements::LoadThreeAxisControlThrottleMeasurements()
{
    bool success = false;

    AVX3Protocol::ThreeAxisControlThrottleMeasurements pgdata;
    File::FileID fileID = HJ_FILEID_FROM_PGN( pgdata.PGN() );
    if ( ReadPGfromFile( fileID, pgdata ) )
    {
        ApplyMeasurements( pgdata );
        success = true;
    }
    // else, leave as their default
    return success;
}

bool CCUControlMeasurements::LoadThreeAxisControlSwayMeasurements()
{
    bool success = false;

    AVX3Protocol::ThreeAxisControlSwayMeasurements pgdata;
    File::FileID fileID = HJ_FILEID_FROM_PGN( pgdata.PGN() );
    if ( ReadPGfromFile( fileID, pgdata ) )
    {
        ApplyMeasurements( pgdata );
        success = true;
    }
    return success;
}

bool CCUControlMeasurements::LoadVesselThrottleMeasurements()
{
    bool success = false;

    AVX3Protocol::VesselThrottleMeasurements pgdata;

    File::FileID fileID = HJ_FILEID_FROM_PGN( pgdata.PGN() );
    if ( ReadPGfromFile( fileID, pgdata ) )
    {
        ApplyMeasurements( pgdata );
        success = true;
    }

    return success;
}

bool CCUControlMeasurements::LoadThrustEnvelope()
{
    bool success = false;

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
                success = true;
            }
            // else, leave as their default
        }
    }
    return success;
}

bool CCUControlMeasurements::LoadPropulsionLineMeasurements()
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

    Trace::WriteLineIf( _Trace && !somethingLoaded, "Couldn't Load ANY Propulsion-Line Measurements!!!" );
    return somethingLoaded;
}


bool CCUControlMeasurements::LoadJetSetupAxisMeasurements( JetAxis jetAxis )
{
    bool success = false;

    AVX3Protocol::JetSetupAxisMeasurements measurement;
    File::FileID fileID = HJ_FILEID_FROM_PGN_AND_QUALIFIER( measurement.PGN(), jetAxis );
    if ( ReadPGfromFile( fileID, measurement ) )
    {
        success = ApplyMeasurements( measurement );
    }
    // else, leave as their default
    return success;
}


bool CCUControlMeasurements::SaveJetSetupAxisMeasurements( const AVX3Protocol::JetSetupAxisMeasurements& values )
{
    bool success = false;
    File::FileID fileID = HJ_FILEID_FROM_PGN_AND_QUALIFIER( values.PGN(), values.Axis );

    // Save to file (also updates the Generation)
    if ( SavePGtoFile( fileID, values ) )
    {
        // Apply the new Measurements and tell everyone else
        if ( ApplyMeasurements( values ) )
        {
            MeasurementsUpdated();
            success = true;
        }
    }
    return success;
}


// Save the given JetSetupAxisMeasurements
bool JetControlMeasurements::SaveJetSetupAxisMeasurements( AVX3Protocol::JetSetupAxisMeasurements& values )
{
    return CCUControlMeasurements::SaveJetSetupAxisMeasurements( values );
}

bool CCUControlMeasurements::HandleJetThrustEnvelopeRequest( const AVX3Protocol::JetThrustEnvelopeParameterPairs& fields,
                                                             NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress,
                                                             NMEA2000Protocol::AcknowledgeGroupFunction& ack )
{
    bool sendAck = true;

    if ( fields.Location.IsRelevant() )
    {
        PropulsionLineLocation location = fields.Location.GetValue();
        if ( !IsValid( location ) )
        {
            ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorInvalidParameter;
        }
        else
        {
            AVX3Protocol::JetThrustEnvelope response( location,
                                                      VesselControlMeasurements::JetThrustEnvelopeAheadMax( location ),
                                                      VesselControlMeasurements::JetThrustEnvelopeAsternMax( location ),
                                                      VesselControlMeasurements::JetThrustEnvelopeSwayMax( location ) );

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

bool CCUControlMeasurements::HandleJetThrustEnvelopeCommand( const AVX3Protocol::JetThrustEnvelopeParameterPairs& fields,
                                                             NMEA2000Protocol::AcknowledgeGroupFunction& ack )
{
    if ( OperatingConditionManager::OperatingCondition() != AVX3Types::OperatingCondition::NonParticipating )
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

        PropulsionLineLocation location = fields.Location.GetValue();
        if ( !IsValid( location ) )
        {
            // Index out of range!
            ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorInvalidParameter;
        }
        else
        {
            AVX3Protocol::JetThrustEnvelope values( location,
                                                    fields.AheadMax.GetValue(),
                                                    fields.AsternMax.GetValue(),
                                                    fields.SwayMax.GetValue() );

            File::FileID fileID = HJ_FILEID_FROM_PGN_AND_QUALIFIER( AVX3Protocol::PGNJetThrustEnvelope, values.Location );

            // Save to file (also updates the Generation)
            if ( SavePGtoFile( fileID, values ) )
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

bool CCUControlMeasurements::HandleVesselThrustAllocationEnvelopeRequest( const AVX3Protocol::VesselThrustAllocationEnvelopeParameterPairs& fields,
                                                                          NetworkPortReference sourceNetwork,
                                                                          ISO11783Protocol::Address sourceAddress,
                                                                          NMEA2000Protocol::AcknowledgeGroupFunction& ack )
{
    bool sendAck = true;

    if ( fields.ControlAllocationMethod.IsRelevant() )
    {
        ControlAllocationMethod controlAllocationMethod = fields.ControlAllocationMethod.GetValue();
        if ( controlAllocationMethod == ControlAllocationMethod::Invalid )
        {
            ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorInvalidParameter;
        }
        else
        {
            VesselThrustEnvelope vesselEnvelope = VesselModel::VesselThrustAllocationEnvelope( controlAllocationMethod );

            AVX3Protocol::VesselThrustAllocationEnvelope response( controlAllocationMethod, true,
                                                                   // PENDING: BT merge.
                                                                   // For now, return Not Fitted, identical to the prior fill behaviour.
                                                                   HJTypes::SwayAllocationMethod::NotFitted,
                                                                   Convert::FloatTo<HJTypes::ThrustTremendouslyHighLonger>( vesselEnvelope.SurgeAsternMax() ),
                                                                   Convert::FloatTo<HJTypes::ThrustTremendouslyHighLonger>( vesselEnvelope.SwayMax() ),
                                                                   Convert::FloatTo<HJTypes::TorqueTremendouslyHighLonger>( vesselEnvelope.YawMax() ),
                                                                   Convert::FloatTo<HJTypes::ThrustTremendouslyHighLonger>( vesselEnvelope.SurgeAheadMax() ) );

            if ( IsInRange( response.SurgeAheadMax ) &&
                 IsInRange( response.SurgeAsternMax ) &&
                 IsInRange( response.SwayMax ) &&
                 IsInRange( response.YawMax ) )
            {
                // the envelope is all-good, send it
                NetworkService::Send( &response, sourceNetwork, sourceAddress );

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

bool CCUControlMeasurements::HandleThreeAxisControlThrottleMeasurementsRequest( NetworkPortReference sourceNetwork,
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

bool CCUControlMeasurements::HandleThreeAxisControlThrottleMeasurementsCommand(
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

bool CCUControlMeasurements::HandleThreeAxisControlSwayMeasurementsRequest( NetworkPortReference sourceNetwork,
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

bool CCUControlMeasurements::HandleThreeAxisControlSwayMeasurementsCommand( const AVX3Protocol::ThreeAxisControlSwayMeasurementsParameterPairs& fields,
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

bool CCUControlMeasurements::HandleVesselThrottleMeasurementsRequest( NetworkPortReference sourceNetwork,
                                                                      ISO11783Protocol::Address sourceAddress,
                                                                      ISO11783Protocol::AcknowledgementMessage& ack )
{
    AVX3Protocol::VesselThrottleMeasurements response( vesselThrottleMeasurementsArePermanent, VesselControlMeasurements::AdvancedControlsIdleThrottleJack() );

    // All-good, send it
    NetworkService::Send( &response, sourceNetwork, sourceAddress );

    // We've sent the Response - DON'T send the Ack
    return false;
}

bool CCUControlMeasurements::HandleVesselThrottleMeasurementsCommand( const AVX3Protocol::VesselThrottleMeasurementsParameterPairs& fields,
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

/// Handle a request for the Jet Axis Set-up Data.
///
bool CCUControlMeasurements::HandleJetSetupAxisMeasurementsRequest( const AVX3Protocol::JetSetupAxisMeasurementsParameterPairs& fields,
                                                                    NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress,
                                                                    NMEA2000Protocol::AcknowledgeGroupFunction& ack )
{
    bool sendAck = true;

    if ( fields.Axis.IsRelevant() )
    {
        AVX3Protocol::JetSetupAxisMeasurements response;
        File::FileID fileID = HJ_FILEID_FROM_PGN_AND_QUALIFIER( response.PGN(), fields.Axis.GetValue() );

        if ( ReadPGfromFile( fileID, response ) )
        {
            NetworkService::Send( &response, sourceNetwork, sourceAddress );
            // We've sent the Response - DON'T send the Ack
            sendAck = false;
        }
        else
        {
            ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::AccessDenied;
        }
    }
    else
    {
        // Leave the ack as whatever the default was - other handlers may want to set
        // something specific...
    }

    return sendAck;
}

/// Handle a command to set the Jet Axis Set-up Data.
///
bool CCUControlMeasurements::HandleJetSetupAxisMeasurementsCommand( const AVX3Protocol::JetSetupAxisMeasurementsParameterPairs& fields,
                                                                    NMEA2000Protocol::AcknowledgeGroupFunction& ack )
{
    if ( !MembershipManager::IsOverridden() )
    {
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::AccessDenied;
    }
    else if ( !fields.Axis.IsRelevant() )
    {
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorIncompleteParameters;
    }
    else
    {
        Trace::WriteLineIf( _Trace, "%s: Axis=%s", __FUNCTION__, ToString( fields.Axis.GetValue() ) );

        // All good! Do that thang...
        // Assume success...
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::NoErrorAckOK;
        JetAxis axis = fields.Axis.GetValue();
        AVX3Protocol::JetSetupAxisMeasurements values( fields.Axis.GetValue(),
                                    fields.PlusIdeadband.IsRelevant() ? fields.PlusIdeadband.GetValue()
                                                                      : axis == JetAxis::Reverse ? JetControlMeasurements::ReversePlusIdeadband()
                                                                                                 : JetControlMeasurements::SteeringPlusIdeadband(),
                                    fields.MinusIdeadband.IsRelevant() ? fields.MinusIdeadband.GetValue()
                                                                       : axis == JetAxis::Reverse ? JetControlMeasurements::ReverseMinusIdeadband()
                                                                                                  : JetControlMeasurements::SteeringMinusIdeadband(),
                                    fields.LowPoint.IsRelevant() ? fields.LowPoint.GetValue()
                                                                 : axis == JetAxis::Reverse ? JetControlMeasurements::ReverseLowPoint()
                                                                                            : JetControlMeasurements::SteeringLowPoint(),
                                    fields.Centre.IsRelevant() ? fields.Centre.GetValue()
                                                               : axis == JetAxis::Reverse ? JetControlMeasurements::ReverseCentre()
                                                                                          : JetControlMeasurements::SteeringCentre(),
                                    fields.HighPoint.IsRelevant() ? fields.HighPoint.GetValue()
                                                                  : axis == JetAxis::Reverse ? JetControlMeasurements::ReverseHighPoint()
                                                                                             : JetControlMeasurements::SteeringHighPoint() );
        if ( !SaveJetSetupAxisMeasurements( values ) )
        {
            ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorUnknown;
        }
    }
    // This is a Command - we ALWAYS send an Ack
    return true;
}

/// Handle a request for the Control Surface Set-up Data.
///
bool CCUControlMeasurements::HandleEngineSetupThrottleResponseRequest( const AVX3Protocol::EngineSetupThrottleResponseMeasurementsParameterPairs& fields,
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
                response.JetShaftSpeed[i] = pthrottleMeasurements->Value( i ).ShaftSpeed;
                response.ThrottleOutput[i] = pthrottleMeasurements->Value( i ).ThrottleDemand;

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

/// Handle a command to set the Throttle Surface Set-up Data.
///
bool CCUControlMeasurements::HandleEngineSetupThrottleResponseCommand( const AVX3Protocol::EngineSetupThrottleResponseMeasurementsParameterPairs& fields,
                                                                       NMEA2000Protocol::AcknowledgeGroupFunction& ack )
{
    if ( OperatingConditionManager::OperatingCondition() != OperatingCondition::NonParticipating )
    {
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::AccessDenied;
    }
    else if ( fields.Number() < fields.MaxNumber() )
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

bool CCUControlMeasurements::HandleEngineSetupThrottleControllerCoefficientsRequest( NetworkPortReference sourceNetwork,
                                                                                     ISO11783Protocol::Address sourceAddress,
                                                                                     ISO11783Protocol::AcknowledgementMessage& ack )
{
    bool sendAck = true;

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

bool CCUControlMeasurements::HandleEngineSetupThrottleControllerCoefficientsCommand( const AVX3Protocol::EngineSetupThrottleControllerCoefficientsParameterPairs& fields,
                                                                                     NMEA2000Protocol::AcknowledgeGroupFunction& ack )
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
        auto valueOrDefault = [] ( const auto& parameterPair, const auto fallback )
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

// Handle a request for the Propulsion-Line Axis Set-up Data.
//
bool CCUControlMeasurements::HandlePropulsionLineSetupAxisRequest( const AVX3Protocol::PropulsionLineSetupAxisMeasurementsParameterPairs& fields,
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
bool CCUControlMeasurements::HandlePropulsionLineSetupAxisCommand( const AVX3Protocol::PropulsionLineSetupAxisMeasurementsParameterPairs& fields,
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
bool CCUControlMeasurements::HandleStaticCavitationProtectionRequest( NetworkPortReference sourceNetwork,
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

bool CCUControlMeasurements::HandleStaticCavitationProtectionCommand( const AVX3Protocol::StaticCavitationProtectionMeasurementsParameterPairs& fields,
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

        bool changed = ( fields.CoefficientA.GetValue() != staticCavitationProtectionCoefficientA.Value() ) ||
            ( fields.CoefficientB.GetValue() != staticCavitationProtectionCoefficientB.Value() ) ||
            ( fields.CoefficientC.GetValue() != staticCavitationProtectionCoefficientC.Value() );

        if ( changed )
        {
            AVX3Protocol::StaticCavitationProtectionMeasurements values( fields.CoefficientA.GetValue(),
                                                                         fields.CoefficientB.GetValue(),
                                                                         fields.CoefficientC.GetValue() );

            // Save to file (also updates the Generation)
            if ( SavePGtoFile( PropulsionControlMeasurements::NVStaticCavitationProtectionFileID, values ) )
            {
                // Apply the Measurements and tell everyone else
                ApplyMeasurements( values );
                MeasurementsUpdated();
            }
            else
            {
                ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorUnknown;
            }
        }
        else
        {
            // Do nothing
        }
    }
    // This is a Command - we ALWAYS send an Ack
    return true;
}


ThrustLong VesselControlMeasurements::JetThrustEnvelopeAheadMax( PropulsionLineLocation location )
{
    int32_t index = PropulsionLineMap::Index( location );
    if ( index < 0 )
    {
        return ThrustLong::NotFitted;
    }

    return jetAheadMax.Value( index );
}

ThrustLong VesselControlMeasurements::JetThrustEnvelopeAsternMax( PropulsionLineLocation location )
{
    int32_t index = PropulsionLineMap::Index( location );
    if ( index < 0 )
    {
        return ThrustLong::NotFitted;
    }

    return jetAsternMax.Value( index );
}

ThrustLong VesselControlMeasurements::JetThrustEnvelopeSwayMax( PropulsionLineLocation location )
{
    int32_t index = PropulsionLineMap::Index( location );
    if ( index < 0 )
    {
        return ThrustLong::NotFitted;
    }

    return jetSwayMax.Value( index );
}

PercentageShort VesselControlMeasurements::MaximumSwayThrottle()
{
    // Use initial parameter value if measured value has not been set.
    if ( maximumSwayThrottle.IsDefault() )
    {
        return CCUControlParameters::InitialMaximumSwayThrottle();
    }
    else
    {
        return maximumSwayThrottle.Value();
    }
}

PercentageShort VesselControlMeasurements::MaximumAheadThrottle()
{
    // Use initial parameter value if measured value has not been set.
    if ( maximumAheadThrottle.IsDefault() )
    {
        return CCUControlParameters::InitialMaximumAheadThrottle();
    }
    else
    {
        return maximumAheadThrottle.Value();
    }
}

PercentageShort VesselControlMeasurements::MaximumAsternThrottle()
{
    // Use initial parameter value if measured value has not been set.
    if ( maximumAsternThrottle.IsDefault() )
    {
        return CCUControlParameters::InitialMaximumAsternThrottle();
    }
    else
    {
        return maximumAsternThrottle.Value();
    }
}

PercentageShort VesselControlMeasurements::MaximumYawThrottle()
{
    // Use initial parameter value if measured value has not been set.
    if ( maximumYawThrottle.IsDefault() )
    {
        return CCUControlParameters::InitialMaximumYawThrottle();
    }
    else
    {
        return maximumYawThrottle.Value();
    }
}

PercentageShort VesselControlMeasurements::ThreeAxisMaximumThrottle()
{
    // Use initial parameter value if measured value has not been set.
    if ( threeAxisMaximumThrottle.IsDefault() )
    {
        return CCUControlParameters::InitialThreeAxisMaximumThrottle();
    }
    else
    {
        return threeAxisMaximumThrottle.Value();
    }
}

AngleDegrees VesselControlMeasurements::SwayHeadingCompensation()
{
    // Use initial parameter value if measured value has not been set.
    if ( helmCompensation.IsDefault() )
    {
        return CCUControlParameters::InitialHelmCompensation();
    }
    else
    {
        return helmCompensation.Value();
    }
}

PercentageShort VesselControlMeasurements::SwaySurgeCompensation()
{
    // Use initial parameter value if measured value has not been set.
    if ( sidewaysAheadDemand.IsDefault() )
    {
        return CCUControlParameters::InitialSidewaysAheadDemand();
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


// Steering Axis Measurements
Current JetControlMeasurements::SteeringPlusIdeadband()
{
    return steeringPlusIdeadband.Value();
}

Current JetControlMeasurements::SteeringMinusIdeadband()
{
    return steeringMinusIdeadband.Value();
}

Ratio JetControlMeasurements::SteeringLowPoint()
{
    return steeringLowPoint.Value();
}

Ratio JetControlMeasurements::SteeringCentre()
{
    return steeringCentre.Value();
}

Ratio JetControlMeasurements::SteeringHighPoint()
{
    return steeringHighPoint.Value();
}

// Reverse Axis Measurements
Current JetControlMeasurements::ReversePlusIdeadband()
{
    return reversePlusIdeadband.Value();
}

Current JetControlMeasurements::ReverseMinusIdeadband()
{
    return reverseMinusIdeadband.Value();
}

Ratio JetControlMeasurements::ReverseLowPoint()
{
    return reverseLowPoint.Value();
}

Ratio JetControlMeasurements::ReverseCentre()
{
    return reverseCentre.Value();
}

Ratio JetControlMeasurements::ReverseHighPoint()
{
    return reverseHighPoint.Value();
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

void CCUControlMeasurements::ApplyMeasurements( const AVX3Protocol::ThreeAxisControlSwayMeasurements& values )
{
    helmCompensation.Set( values.SwayHeadingCompensation );
    sidewaysAheadDemand.Set( values.SwaySurgeCompensation );
    threeAxisSwayMeasurementsArePermanent = values.ValuesArePermanent;
}

void CCUControlMeasurements::ApplyMeasurements( const AVX3Protocol::ThreeAxisControlThrottleMeasurements& values )
{
    maximumSwayThrottle.Set( values.MaximumSwayThrottle );
    maximumAheadThrottle.Set( values.MaximumAheadThrottle );
    maximumAsternThrottle.Set( values.MaximumAsternThrottle );
    maximumYawThrottle.Set( values.MaximumYawThrottle );
    threeAxisMaximumThrottle.Set( values.MaximumThrottle );
    threeAxisThrottleMeasurementsArePermanent = values.ValuesArePermanent;
}

// Save these measurement into local members for use by CCUControlParameters
void CCUControlMeasurements::ApplyMeasurements( const AVX3Protocol::JetThrustEnvelope& values )
{
    int32_t index = PropulsionLineMap::Index( values.Location );
    _DEBUG_ASSERT_( 0 <= index && index < jetAheadMax.Count );
    _DEBUG_ASSERT_( 0 <= index && index < jetAsternMax.Count );
    _DEBUG_ASSERT_( 0 <= index && index < jetSwayMax.Count );

    jetAheadMax.Set( index, values.AheadMax );
    jetAsternMax.Set( index, values.AsternMax );
    jetSwayMax.Set( index, values.SwayMax );
}

void CCUControlMeasurements::ApplyMeasurements( const AVX3Protocol::VesselThrottleMeasurements& values )
{
    vesselThrottleMeasurementsArePermanent = values.ValuesArePermanent;
    advancedControlsIdleThrottleJack.Set( values.AdvancedControlsIdleThrottleJack );
}

void CCUControlMeasurements::ApplyMeasurements( const AVX3Protocol::PropulsionLineSetupAxisMeasurements& values )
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

bool CCUControlMeasurements::ApplyMeasurements( const AVX3Protocol::JetSetupAxisMeasurements& values )
{
    bool applied = false;

    switch ( values.Axis )
    {
    case JetAxis::Steering:
        steeringPlusIdeadband.Set( values.PlusIdeadband );
        steeringMinusIdeadband.Set( values.MinusIdeadband );

        steeringLowPoint.Set( values.LowPoint );
        steeringCentre.Set( values.Centre );
        steeringHighPoint.Set( values.HighPoint );

        applied = true;
        break;

    case JetAxis::Reverse:
        reversePlusIdeadband.Set( values.PlusIdeadband );
        reverseMinusIdeadband.Set( values.MinusIdeadband );

        reverseLowPoint.Set( values.LowPoint );
        reverseCentre.Set( values.Centre );
        reverseHighPoint.Set( values.HighPoint );

        applied = true;
        break;

    default:
        Trace::WriteLineIf( _Trace, "%s: Failed to Apply Unsupported JetSetupAxisMeasurements", __FUNCTION__ );

        // Unsupported axis, do nothing
        break;
    }

    return applied;
}

bool CCUControlMeasurements::ApplyMeasurements( const AVX3Protocol::EngineSetupThrottleResponseMeasurements& values )
{
    auto pthrottleMeasurements = GetThrottleResponseMeasurements( values.Surface );
    if ( pthrottleMeasurements != nullptr )
    {
        static_assert( AVX3Protocol::EngineSetupThrottleResponseMeasurements::JetShaftSpeedCapacity <=
                       AVX3Protocol::EngineSetupThrottleResponseMeasurements::ThrottleOutputCapacity,
                       "Incorrect assumption about AVX3Protocol::EngineSetupThrottleResponseMeasurements capacity" );
        for ( uint_fast8_t i = 0;
            ( i < PropulsionControlMeasurements::EngineSetupThrottleResponseMeasurementCount ) && ( i < values.JetShaftSpeedCapacity );
            i++ )
        {
            pthrottleMeasurements->Set( i, { values.JetShaftSpeed[i], values.ThrottleOutput[i] } );
        }
        return true;
    }
    return false;
}

void CCUControlMeasurements::ApplyMeasurements( const HamJet::Protocols::AVX3Protocol::EngineSetupThrottleControllerCoefficients& values )
{
    throttleControllerMaximumTotalContribution.Set( values.MaximumTotalContribution );
    throttleControllerProportionalGain.Set( values.ProportionalGain );
    throttleControllerIntegralGain.Set( values.IntegralGain );
    throttleControllerAntiWindup.Set( values.AntiWindup );
}

void CCUControlMeasurements::ApplyMeasurements( const AVX3Protocol::StaticCavitationProtectionMeasurements& values )
{
    staticCavitationProtectionCoefficientA.Set( values.CoefficientA );
    staticCavitationProtectionCoefficientB.Set( values.CoefficientB );
    staticCavitationProtectionCoefficientC.Set( values.CoefficientC );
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
