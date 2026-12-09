/// Manages the Measurements for the other classes in this Node.
///

#include "DPIUExternalInterfaceMeasurements.h"
#include "OperatingConditionManager.h"
#include "MembershipManager.h"
#include "DataItem.h"

#include "ParameterManagerTemp.h"

#include "HJNetworkComms/NetworkService.h"
#include "HJIdentity/NodeIdentity.h"
#include "HJDataUtilities/Convert.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Macros.h"

using namespace AVX3;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Protocols;
using namespace HamJet::DataAccess;
using namespace HamJet::Comms::Network;
using namespace HamJet::Characteristics::Identity;
using namespace HamJet::Data::Utilities;
using namespace HamJet::RTE::Diagnostics;


// Local Data
namespace
{
    // Calibration Values
    // NOTE that the Defaults are deliberately in-range and intended to give usable "neutral" values pre-calibration.
    // This means that users of these values don't ever need to check for in-range.

    DataItem<Signal> azimuthFeedbackLow( Signal::FromConstant( 0 ) );
    DataItem<Signal> azimuthFeedbackCentre( Signal::FromConstant( 50 ) );
    DataItem<Signal> azimuthFeedbackHigh( Signal::FromConstant( 100 ) );
    DataItem<Signal> magnitudeFeedbackLow( Signal::FromConstant( 0 ) );
    DataItem<Signal> magnitudeFeedbackHigh( Signal::FromConstant( 100 ) );

    DataItem<Signal> azimuthInputLow( Signal::FromConstant( 0 ) );
    DataItem<Signal> azimuthInputCentre( Signal::FromConstant( 50 ) );
    DataItem<Signal> azimuthInputHigh( Signal::FromConstant( 100 ) );
    DataItem<Signal> magnitudeInputLow( Signal::FromConstant( 0 ) );
    DataItem<Signal> magnitudeInputHigh( Signal::FromConstant( 100 ) );
}
// Anonymous namespace


// Class Implementation

void DPIUExternalInterfaceMeasurements::Init()
{
    // This is meant to just initialise the *class* - NOT to load any Measurements.
    if ( !Exists() )
    {
        static DPIUExternalInterfaceMeasurements theInstance;

        theInstance._status = ErrorNo::ErrorOK;
        Trace::WriteLine( "%s: ", __FUNCTION__ );
    }
}

void DPIUExternalInterfaceMeasurements::Setup( NodeNumber nodeNumber,  PropulsionLineLocation location /*= PropulsionLineLocation::Unknown*/,
                                               DirectPropulsionControlPriority dpPriority /*= DirectPropulsionControlPriority::None*/ )
{
    Trace::WriteLineIf( _Trace, "%s: {%u: %s}", __FUNCTION__, (uint8_t)nodeNumber, HJTypes::ToString( location ) );

    // Apply the Setup that was passed in
    // This is wot will get saved to NV if we don't have a Setup, or if we erase the Measurements below...
    AVX3Types::MeasurementsFunction function = MeasurementsFunction::Invalid;
    if ( IsValid( location ) )
    {
        // Determine what Function we are being set-up as
        switch ( dpPriority )
        {
        case DirectPropulsionControlPriority::One:
            function = AVX3Types::MeasurementsFunction::DPI1;
            break;
        case DirectPropulsionControlPriority::Two:
            function = AVX3Types::MeasurementsFunction::DPI2;
            break;
        case DirectPropulsionControlPriority::Three:
            function = AVX3Types::MeasurementsFunction::DPI3;
            break;
        default:
            // Leave `function` invalid...
            break;
        }
    }
    Measurements::SetUp( function, (uint8_t)location );
    // NOTE that at this point the Current Generation will be 'NotFitted' (None) or valid (if we have been re-bound)
}


void DPIUExternalInterfaceMeasurements::Apply( AVX3Protocol::DPInterfaceCalibrationMeasurements values )
{
    // NOTE that we restrict to in-range values instead of just "valid" as valid includes "Not Fitted"
    auto checkInRange = HamJet::RTE::Patterns::Function<bool, Signal>( &IsInRange );

    azimuthFeedbackLow.Set( values.AzimuthFeedbackLowPoint, checkInRange );
    azimuthFeedbackCentre.Set( values.AzimuthFeedbackCentre, checkInRange );
    azimuthFeedbackHigh.Set( values.AzimuthFeedbackHighPoint, checkInRange );
    magnitudeFeedbackLow.Set( values.MagnitudeFeedbackLowPoint, checkInRange );
    magnitudeFeedbackHigh.Set( values.MagnitudeFeedbackHighPoint, checkInRange );

    azimuthInputLow.Set( values.AzimuthInputLowPoint, checkInRange );
    azimuthInputCentre.Set( values.AzimuthInputCentre, checkInRange );
    azimuthInputHigh.Set( values.AzimuthInputHighPoint, checkInRange );
    magnitudeInputLow.Set( values.MagnitudeInputLowPoint, checkInRange );
    magnitudeInputHigh.Set( values.MagnitudeInputHighPoint, checkInRange );
}


FileID DPIUExternalInterfaceMeasurements::GetFileID( uint32_t index ) const
{
    // FileID::None terminates the restore sequence
    HJTypes::FileID fileID = HJTypes::FileID::None;

    switch ( index )
    {
    case 0:
        fileID = FileIDFrom( AVX3Protocol::PGNDPInterfaceCalibrationMeasurements, 0, Function(), Location() );
        break;
    default:
        break;
    }
    return fileID;
}

void DPIUExternalInterfaceMeasurements::ResetMeasurements()
{
    Trace::WriteLineIf( _Trace, "%s: ", __FUNCTION__ );

    // DO NOT TOUCH the 'Generation' here - JUST reset the Measurements...

    azimuthFeedbackLow.ResetToDefault();
    azimuthFeedbackCentre.ResetToDefault();
    azimuthFeedbackHigh.ResetToDefault();
    magnitudeFeedbackLow.ResetToDefault();
    magnitudeFeedbackHigh.ResetToDefault();

    azimuthInputLow.ResetToDefault();
    azimuthInputCentre.ResetToDefault();
    azimuthInputHigh.ResetToDefault();
    magnitudeInputLow.ResetToDefault();
    magnitudeInputHigh.ResetToDefault();
}

bool DPIUExternalInterfaceMeasurements::LoadMeasurements()
{
    Trace::WriteLineIf( _Trace, "%s: ", __FUNCTION__ );
    bool somethingLoaded = false;

    // Load DP Interface Calibration Measurements
    {
        AVX3Protocol::DPInterfaceCalibrationMeasurements pgdata;

        File::FileID fileID = HJ_FILEID_FROM_PGN( pgdata.PGN() );

        if ( ReadPGfromFile( fileID, pgdata ) )
        {
            Apply( pgdata );
            somethingLoaded = true;
        }
        // else, leave as the default
    }

    Trace::WriteLineIf( _Trace && !somethingLoaded, "Couldn't Load ANY Measurements!!!" );
    return somethingLoaded;
}

bool DPIUExternalInterfaceMeasurements::SetupIsValid() const
{
    return ( IsValid( Function() ) && IsValid( (PropulsionLineLocation)Location() ) );
}


// PENDING: CAP
// For Edison only!
const HamJet::Models::SystemModels::AVX3::NodeNetworkInfo* DPIUExternalInterfaceMeasurements::FindBackupNodeNetworkInfo() const
{
    return ParameterManager::BackupStoreNetworkInfo();
}


/// Handle a request for the DP Interface Calibration Data.
///
bool DPIUExternalInterfaceMeasurements::HandleRequest( NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress,
                                                       ISO11783Protocol::AcknowledgementMessage& ack )
{
    // NOT USED - we ALWAYS send the response...
    (void)ack;

    AVX3Protocol::DPInterfaceCalibrationMeasurements response( azimuthFeedbackLow.Value(),
                                                               azimuthFeedbackCentre.Value(),
                                                               azimuthFeedbackHigh.Value(),
                                                               magnitudeFeedbackLow.Value(),
                                                               magnitudeFeedbackHigh.Value(),
                                                               azimuthInputLow.Value(),
                                                               azimuthInputCentre.Value(),
                                                               azimuthInputHigh.Value(),
                                                               magnitudeInputLow.Value(),
                                                               magnitudeInputHigh.Value() );
    NetworkService::Send( &response, sourceNetwork, sourceAddress );
    // We've sent the Response - DON'T send the Ack
    return false;
}

/// Handle a command to set the DP Interface Calibration Data.
///
bool DPIUExternalInterfaceMeasurements::HandleCommand( const AVX3Protocol::DPInterfaceCalibrationMeasurementsParameterPairs& fields,
                                                       NMEA2000Protocol::AcknowledgeGroupFunction& ack )
{
    if ( fields.Number() < fields.MaxNumber() )
    {
        // Haven't got everything we need... Apparently most Measurements are ALL or NOTHING - seems a bit unnecessary to me TBH...
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorIncompleteParameters;
    }
    else if ( !MembershipManager::IsOverridden() )
    {
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::AccessDenied;
    }
    else if ( !IsInRange( fields.AzimuthFeedbackLowPoint.GetValue() ) ||
              !IsInRange( fields.AzimuthFeedbackCentre.GetValue() ) ||
              !IsInRange( fields.AzimuthFeedbackHighPoint.GetValue() ) ||
              !IsInRange( fields.MagnitudeFeedbackLowPoint.GetValue() ) ||
              !IsInRange( fields.MagnitudeFeedbackHighPoint.GetValue() ) ||
              !IsInRange( fields.AzimuthInputLowPoint.GetValue() ) ||
              !IsInRange( fields.AzimuthInputCentre.GetValue() ) ||
              !IsInRange( fields.AzimuthInputHighPoint.GetValue() ) ||
              !IsInRange( fields.MagnitudeInputLowPoint.GetValue() ) ||
              !IsInRange( fields.MagnitudeInputHighPoint.GetValue() ) )
    {
        // NOTE that we restrict to in-range values instead of just "valid" as valid includes "Not Fitted"
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorInvalidParameter;
    }
    else if ( ( fields.AzimuthFeedbackLowPoint.GetValue() >= fields.AzimuthFeedbackCentre.GetValue() ) ||
              ( fields.AzimuthFeedbackCentre.GetValue() >= fields.AzimuthFeedbackHighPoint.GetValue() ) ||
              ( fields.MagnitudeFeedbackLowPoint.GetValue() >= fields.MagnitudeFeedbackHighPoint.GetValue() ) ||
              ( fields.AzimuthInputLowPoint.GetValue() >= fields.AzimuthInputCentre.GetValue() ) ||
              ( fields.AzimuthInputCentre.GetValue() >= fields.AzimuthInputHighPoint.GetValue() ) ||
              ( fields.MagnitudeInputLowPoint.GetValue() >= fields.MagnitudeInputHighPoint.GetValue() ) )
    {
        // Calibration doesn't make sense! NOTE that this is not the place for "inversion" - we do that in the output configuration itself
        // by making the max Voltage / Current / Frequency / PWM smaller than the min.
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorInvalidParameter;
    }
    else
    {
        // All good! Do that thang...
        Trace::WriteLineIf( _Trace, "%s: DPInterfaceCalibrationMeasurements", __FUNCTION__ );

        // Assume success...
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::NoErrorAckOK;
        AVX3Protocol::DPInterfaceCalibrationMeasurements values( fields.AzimuthFeedbackLowPoint.GetValue(),
                                                                 fields.AzimuthFeedbackCentre.GetValue(),
                                                                 fields.AzimuthFeedbackHighPoint.GetValue(),
                                                                 fields.MagnitudeFeedbackLowPoint.GetValue(),
                                                                 fields.MagnitudeFeedbackHighPoint.GetValue(),
                                                                 fields.AzimuthInputLowPoint.GetValue(),
                                                                 fields.AzimuthInputCentre.GetValue(),
                                                                 fields.AzimuthInputHighPoint.GetValue(),
                                                                 fields.MagnitudeInputLowPoint.GetValue(),
                                                                 fields.MagnitudeInputHighPoint.GetValue() );
        File::FileID fileID = HJ_FILEID_FROM_PGN( values.PGN() );

        // Save to file (also updates the Generation)
        if ( SavePGtoFile( fileID, values ) )
        {
            // Apply the new Measurements and tell everyone else
            Apply( values );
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


// Accessors:

Signal DPIUExternalInterfaceMeasurements::AzimuthFeedbackLowPoint()
{
    return azimuthFeedbackLow.Value();
}

Signal DPIUExternalInterfaceMeasurements::AzimuthFeedbackCentre()
{
    return azimuthFeedbackCentre.Value();
}

Signal DPIUExternalInterfaceMeasurements::AzimuthFeedbackHighPoint()
{
    return azimuthFeedbackHigh.Value();
}

Signal DPIUExternalInterfaceMeasurements::MagnitudeFeedbackLowPoint()
{
    return magnitudeFeedbackLow.Value();
}

Signal DPIUExternalInterfaceMeasurements::MagnitudeFeedbackHighPoint()
{
    return magnitudeFeedbackHigh.Value();
}

Signal DPIUExternalInterfaceMeasurements::AzimuthInputLowPoint()
{
    return azimuthInputLow.Value();
}

Signal DPIUExternalInterfaceMeasurements::AzimuthInputCentre()
{
    return azimuthInputCentre.Value();
}

Signal DPIUExternalInterfaceMeasurements::AzimuthInputHighPoint()
{
    return azimuthInputHigh.Value();
}

Signal DPIUExternalInterfaceMeasurements::MagnitudeInputLowPoint()
{
    return magnitudeInputLow.Value();
}

Signal DPIUExternalInterfaceMeasurements::MagnitudeInputHighPoint()
{
    return magnitudeInputHigh.Value();
}
