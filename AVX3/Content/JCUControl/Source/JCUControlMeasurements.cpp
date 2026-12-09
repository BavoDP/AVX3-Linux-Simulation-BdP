/// Manages the Measurements for the other classes in this Node.
///

#include "JCUControlMeasurements.h"
#include "OperatingConditionManager.h"
#include "MembershipManager.h"

#include "HJNetworkComms/NetworkService.h"
#include "HJIdentity/NodeIdentity.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Macros.h"

#include "ParameterManagerTemp.h"

using namespace AVX3;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Protocols;
using namespace HamJet::DataAccess;
using namespace HamJet::Comms::Network;
using namespace HamJet::Characteristics::Identity;
using namespace HamJet::RTE::Diagnostics;


// Local Data
namespace
{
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
}
// Anonymous namespace


// Class Implementation

void JCUControlMeasurements::Init()
{
    // This is meant to just initialise the *class* - NOT to load any Measurements.
    if ( !Exists() )
    {
        static JCUControlMeasurements theInstance;

        theInstance._status = ErrorNo::ErrorOK;
        Trace::WriteLine( "%s: ", __FUNCTION__ );
    }
}

void JCUControlMeasurements::Setup( NodeNumber nodeNumber,
                                    PropulsionLineLocation location /*= PropulsionLineLocation::Unknown*/,
                                    bool hasReverse /*= false*/, bool hasSteering /*= false*/ )
{
    Trace::WriteLineIf( _Trace, "%s: {%u: %s%s%s}", __FUNCTION__, (uint8_t)nodeNumber, HJTypes::ToString( location ),
                                                                        hasReverse ? ", Has Rev" : "",
                                                                        hasSteering ? ", Has Str" : "" );
    // Apply the Setup that was passed in
    // This is wot will get saved to NV if we don't have a Setup, or if we erase the Measurements below...
    AVX3Types::MeasurementsFunction function = MeasurementsFunction::Invalid;
    if ( IsValid( location ) )
    {
        // Determine what Function we are being set-up as
        if ( hasReverse )
        {
            if ( hasSteering )
            {
                function = AVX3Types::MeasurementsFunction::JCUControl;
            }
            else
            {
                function = AVX3Types::MeasurementsFunction::JCUControlR;
            }
        }
        else if ( hasSteering )
        {
            function = AVX3Types::MeasurementsFunction::JCUControlS;
        }
        else
        {
            function = AVX3Types::MeasurementsFunction::Invalid;
        }
    }

    Measurements::SetUp( function, (uint8_t) location, ( (uint8_t)nodeNumber ) & 0x1 );
    // NOTE that at this point the Current Generation will be 'NotFitted' (None) or valid (if we have been re-bound)
}


HamJet::Types::HJTypes::FileID JCUControlMeasurements::GetFileID( uint32_t index ) const
{
    // FileID::None terminates the restore sequence
    HJTypes::FileID fileID = HJTypes::FileID::None;

    switch ( Function() )
    {
        case MeasurementsFunction::JCUControlS:
            if ( index == 0 )
            {
                fileID = FileIDFrom( AVX3Protocol::PGNJetSetupAxisMeasurements, (uint8_t)JetAxis::Steering,
                                     Function(), Location(), InstanceNumber() );
            }
            break;
        case MeasurementsFunction::JCUControlR:
            if ( index == 0 )
            {
                fileID = FileIDFrom( AVX3Protocol::PGNJetSetupAxisMeasurements, (uint8_t)JetAxis::Reverse,
                                     Function(), Location(), InstanceNumber() );
            }
            break;
        case MeasurementsFunction::JCUControl:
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
            }
            break;
        case MeasurementsFunction::None:
            break;
        default:
            // We don't handle any other Measurements Functions - shouldn't get here
            _DEBUG_ASSERT_( false );
            break;
    }
    return fileID;
}

void JCUControlMeasurements::ResetMeasurements()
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
}

bool JCUControlMeasurements::LoadMeasurements()
{
    Trace::WriteLineIf( _Trace, "%s: ", __FUNCTION__ );
    // It's quite possible to have only one of Steering/Reverse Measurements (such as a Dual JCU)
    // So we only care if SOMETHING got loaded...
    bool somethingLoaded = false;

    somethingLoaded |= LoadJetSetupAxisMeasurements( JetAxis::Steering );
    somethingLoaded |= LoadJetSetupAxisMeasurements( JetAxis::Reverse );

    Trace::WriteLineIf( _Trace && !somethingLoaded, "Couldn't Load ANY Measurements!!!" );
    return somethingLoaded;
}

bool JCUControlMeasurements::SetupIsValid() const
{
    return ( IsValid( Function() ) && IsValid( (PropulsionLineLocation)Location() ) );
}


bool JCUControlMeasurements::LoadJetSetupAxisMeasurements( JetAxis jetAxis )
{
    bool success = false;

    // Load Jet Setup for the Axis
    {
        AVX3Protocol::JetSetupAxisMeasurements measurement;

        File::FileID fileID = HJ_FILEID_FROM_PGN_AND_QUALIFIER( measurement.PGN(), jetAxis );

        if ( ReadPGfromFile( fileID, measurement ) )
        {
            if ( ApplyJetSetupAxisMeasurements( measurement ) )
            {
                success = true;
            }
        }
        // else, leave as their default
    }
    return success;
}

bool JCUControlMeasurements::SaveJetSetupAxisMeasurements( AVX3Protocol::JetSetupAxisMeasurements& values )
{
    bool success = false;
    File::FileID fileID = HJ_FILEID_FROM_PGN_AND_QUALIFIER( values.PGN(), values.Axis );

    // Save to file (also updates the Generation)
    if ( SavePGtoFile( fileID, values ) )
    {
        // Apply the new Measurements and tell everyone else
        if ( ApplyJetSetupAxisMeasurements( values ) )
        {
            MeasurementsUpdated();
            success = true;
        }
    }
    return success;
}


bool JCUControlMeasurements::ApplyJetSetupAxisMeasurements( AVX3Protocol::JetSetupAxisMeasurements values )
{
    bool applied = false;

    switch (values.Axis)
    {
    case JetAxis::Steering:
        steeringPlusIdeadband.Set(values.PlusIdeadband);
        steeringMinusIdeadband.Set(values.MinusIdeadband);

        steeringLowPoint.Set(values.LowPoint);
        steeringCentre.Set(values.Centre);
        steeringHighPoint.Set(values.HighPoint);

        applied = true;
        break;

    case JetAxis::Reverse:
        reversePlusIdeadband.Set(values.PlusIdeadband);
        reverseMinusIdeadband.Set(values.MinusIdeadband);

        reverseLowPoint.Set(values.LowPoint);
        reverseCentre.Set(values.Centre);
        reverseHighPoint.Set(values.HighPoint);

        applied = true;
        break;

    default:
        Trace::WriteLineIf(_Trace, "%s: Failed to Apply Unsupported JetSetupAxisMeasurements", __FUNCTION__ );

        // Unsupported axis, do nothing
        break;
    }

    return applied;
}

const HamJet::Models::SystemModels::AVX3::NodeNetworkInfo* JCUControlMeasurements::FindBackupNodeNetworkInfo() const
{
    return ParameterManager::BackupStoreNetworkInfo();
}


/// Handle a request for the Jet Axis Set-up Data.
///
bool JCUControlMeasurements::HandleJetSetupAxisMeasurementsRequest( const AVX3Protocol::JetSetupAxisMeasurementsParameterPairs& fields,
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
bool JCUControlMeasurements::HandleJetSetupAxisMeasurementsCommand( const AVX3Protocol::JetSetupAxisMeasurementsParameterPairs& fields,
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


// Save the given JetSetupAxisMeasurements
bool JetControlMeasurements::SaveJetSetupAxisMeasurements( AVX3Protocol::JetSetupAxisMeasurements& values )
{
    return JCUControlMeasurements::SaveJetSetupAxisMeasurements( values );
}
