/// The ViewModel for a Backup Control Feedback Screen
///

#include "RemoteBackupControlFeedbackViewModel.h"
#include "IPCServer.h"

using namespace AVX3;
using HamJet::Protocols::GUIProtocol::IPCResult;

RemoteBackupControlFeedbackViewModel::RemoteBackupControlFeedbackViewModel()
    :
    _inControl( 0 ),
    _steeringInOpenLoop( 0 ),
    _reverseInOpenLoop( 0 ),
    _steeringPort( INT8_MAX ),
    _steeringCentre( INT8_MAX ),
    _steeringStbd( INT8_MAX ),
    _reverseThrustControlOption( SDUGUITypes::ReverseThrustControlOption::ThrottleControl ),
    _reverseIncDecFeedback( SDUGUITypes::IncDec::None ),
    _steeringIncDecFeedback( SDUGUITypes::IncDec::None ),
    _backupLocation( SDUGUITypes::BackupLocation::All )
{
    IPCServer::RegisterViewModel( "feedbackBackupControl", this );
}

IPCResult RemoteBackupControlFeedbackViewModel::Populate( int32_t argc, char *argv[] )
{
    IPCResult result = IPCResult::Unknown;

    char n[1] = { '\0' };
    char* attrib = ( argc > 2 && argv[2] != nullptr ) ? argv[2] : n;
    char* value = ( argc > 3 && argv[3] != nullptr ) ? argv[3] : n;

    bool changed = false;
    if ( strcmp( attrib, "inControl" ) == 0 )
    {
        result = PopulateInt( _inControl, value, changed );
        if ( changed )
        {
            emit inControlChanged();
        }
    }
    else if ( strcmp( attrib, "controlOption" ) == 0 )
    {
        result = PopulateEnum( _reverseThrustControlOption, value, SDUGUITypes::ReverseThrustControlOption::Count, changed );
        if ( changed )
        {
            emit reverseThrustControlOptionChanged();
        }
    }
    else if ( strcmp( attrib, "reverseIncDec" ) == 0 )
    {
        result = PopulateEnum( _reverseIncDecFeedback, value, SDUGUITypes::IncDec::Count, changed );
        if ( changed )
        {
            emit reverseIncDecFeedbackChanged();
        }
    }
    else if ( strcmp( attrib, "steeringIncDec" ) == 0 )
    {
        result = PopulateEnum( _steeringIncDecFeedback, value, SDUGUITypes::IncDec::Count, changed );
        if ( changed )
        {
            emit steeringIncDecFeedbackChanged();
        }
    }
    else if ( strcmp( attrib, "steeringPort" ) == 0 )
    {
        result = PopulateInt( _steeringPort, value, changed );
        if ( changed )
        {
            emit steeringPortChanged();
        }
    }
    else if ( strcmp( attrib, "steeringCentre" ) == 0 )
    {
        result = PopulateInt( _steeringCentre, value, changed );
        if ( changed )
        {
            emit steeringCentreChanged();
        }
    }
    else if ( strcmp( attrib, "steeringStbd" ) == 0 )
    {
        result = PopulateInt( _steeringStbd, value, changed );
        if ( changed )
        {
            emit steeringStbdChanged();
        }
    }
    else if ( strcmp( attrib, "backupLocation" ) == 0 )
    {
        result = PopulateEnum( _backupLocation, value, SDUGUITypes::BackupLocation::Count, changed );
        if ( changed )
        {
            emit backupLocationChanged();
        }
    }
    else if ( strcmp( attrib, "strOpenL" ) == 0 )
    {
        result = PopulateInt( _steeringInOpenLoop, value, changed );
        if ( changed )
        {
            emit steeringInOpenLoopChanged();
        }
    }
    else if ( strcmp( attrib, "revOpenL" ) == 0 )
    {
        result = PopulateInt( _reverseInOpenLoop, value, changed );
        if ( changed )
        {
            emit reverseInOpenLoopChanged();
        }
    }
    else
    {
    }


    return result;
}
