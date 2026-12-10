/// The ViewModel for Jet Setup screen
///

#include "JetSetupViewModel.h"
#include "IPCServer.h"

using namespace AVX3;
using HamJet::Protocols::GUIProtocol::IPCResult;

JetSetupViewModel::JetSetupViewModel()
    :
    _state( SDUGUITypes::JetSetupStageState::EnteringSetup ),
    _positionFeedback0( 0.0 ),
    _positionFeedback1( 0.0 ),
    _midPoint( "" ),
    _result( SDUGUITypes::JetSetupResult::Measuring ),
    _resultReason( "" )
{
    IPCServer::RegisterViewModel( "jet_setup", this );
}

IPCResult JetSetupViewModel::Populate( int32_t argc, char *argv[] )
{
    char n[1] = { '\0' };
    char* attrib = ( argc > 2 && argv[2] != nullptr ) ? argv[2] : n;
    char* value = ( argc > 3 && argv[3] != nullptr ) ? argv[3] : n;

    IPCResult result = IPCResult::Unknown;
    bool changed = false;

    if ( strcmp( attrib, "state" ) == 0 )
    {
        result = PopulateEnum( _state, value, SDUGUITypes::JetSetupStageState::Count, changed );
        if ( changed )
        {
            emit stateChanged();
        }
    }
    else if ( strcmp( attrib, "position_0" ) == 0 )
    {
        result = PopulateQReal( _positionFeedback0, value, changed );
        if ( changed )
        {
            emit positionFeedback0Changed();
        }
    }
    else if ( strcmp( attrib, "position_1" ) == 0 )
    {
        result = PopulateQReal( _positionFeedback1, value, changed );
        if ( changed )
        {
            emit positionFeedback1Changed();
        }
    }
    else if ( strcmp( attrib, "mid_point" ) == 0 )
    {
        result = PopulateQString( _midPoint, value, changed );
        if ( changed )
        {
            emit midPointChanged();
        }
    }
    else if ( strcmp( attrib, "result" ) == 0 )
    {
        result = PopulateEnum( _result, value, SDUGUITypes::JetSetupResult::Count, changed );
        if ( changed )
        {
            emit resultChanged();
            emit resultReasonChanged();
        }
    }
    else
    {
    }

    return result;
}

QString JetSetupViewModel::resultReason()
{
    QString result = "Undefined";

    switch ( _result )
    {
    case SDUGUITypes::JetSetupResult::FailedCommanding:
        result = "Failed to Command";
        break;

    case SDUGUITypes::JetSetupResult::InvalidMeasurement:
        result = "Invalid Measurement";
        break;

    case SDUGUITypes::JetSetupResult::MaximumCurrentReached:
        result = "Maximum Current Reached";
        break;

    case SDUGUITypes::JetSetupResult::TooFarFromMiddle:
        result = "Too Far From Middle";
        break;

    case SDUGUITypes::JetSetupResult::WrongDirection:
        result = "Wrong Direction";
        break;

    case SDUGUITypes::JetSetupResult::Measuring:
        result = "Measuring";
        break;

    case SDUGUITypes::JetSetupResult::Succeed:
        result = "Succeed";
        break;

    default:
        // Leave Undefined
        break;
    }

    return result;
}