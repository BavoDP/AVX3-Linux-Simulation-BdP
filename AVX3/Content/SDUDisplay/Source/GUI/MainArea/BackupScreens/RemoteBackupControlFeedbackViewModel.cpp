/// Class that models steering, dual reverse and dual throttle state (input/demand/feedback/output) for display on the GUI
///

// Includes
#include "RemoteBackupControlFeedbackViewModel.h"
#include "SDUDisplayParameters.h"
#include "Utilities.h"
#include "HJTypes/Types.h"



// Defines & Macros

// Types

// External Functions & Data

// Global data

// Local data

// Constant data

// Local Functions

// Class Implementation

using namespace AVX3;
using namespace HamJet::Types::HJTypes;
using HamJet::Types::IsInRange;

RemoteBackupControlFeedbackViewModel::RemoteBackupControlFeedbackViewModel( const char* pname ) :
    _inControl( pname, "inControl", false ),
    _steeringInOpenLoop( pname, "strOpenL", false ),
    _reverseInOpenLoop( pname, "revOpenL", false ),
    _reverseThrustControlOption( pname, "controlOption", static_cast< uint32_t >( ReverseThrustControlOption::Unknown ) ),
    _reverseIncDecFeedback( pname, "reverseIncDec", static_cast< uint32_t >( IncDec::None) ),
    _steeringIncDecFeedback( pname, "steeringIncDec", static_cast< uint32_t >( IncDec::None) ),
    _steeringPort( pname, "steeringPort", false ),
    _steeringCentre( pname, "steeringCentre", false ),
    _steeringStbd( pname, "steeringStbd", false ),
    _backupLocation( pname, "backupLocation", static_cast< uint32_t >( BackupLocation::NoneInBackup ) )
{ }

void RemoteBackupControlFeedbackViewModel::Refresh()
{
    _inControl.NotifyChanged();
    _steeringInOpenLoop.NotifyChanged();
    _reverseInOpenLoop.NotifyChanged();
    _reverseThrustControlOption.NotifyChanged();
    _reverseIncDecFeedback.NotifyChanged();
    _steeringIncDecFeedback.NotifyChanged();
    _steeringPort.NotifyChanged();
    _steeringCentre.NotifyChanged();
    _steeringStbd.NotifyChanged();
    _backupLocation.NotifyChanged();
}

bool RemoteBackupControlFeedbackViewModel::SetInControl( bool inControl )
{
    return _inControl.SetValue( inControl );
}

bool RemoteBackupControlFeedbackViewModel::SetReverseThrustControlOption( ReverseThrustControlOption value )
{
    return _reverseThrustControlOption.SetValue( static_cast<uint32_t>( value ) );
}

bool RemoteBackupControlFeedbackViewModel::SetSteeringPort( PercentageBipolar value )
{
    return _steeringPort.SetValue( Utilities::ConvertToPercentageInteger( value ) );
}

bool RemoteBackupControlFeedbackViewModel::SetSteeringCentre( PercentageBipolar value )
{
    return _steeringCentre.SetValue( Utilities::ConvertToPercentageInteger( value ) );
}

bool RemoteBackupControlFeedbackViewModel::SetSteeringStbd( PercentageBipolar value )
{
    return _steeringStbd.SetValue( Utilities::ConvertToPercentageInteger( value ) );
}

bool RemoteBackupControlFeedbackViewModel::SetReverseIncDecFeedback( IncDec feedback )
{
    return _reverseIncDecFeedback.SetValue( static_cast<uint32_t>( feedback ) );
}

bool RemoteBackupControlFeedbackViewModel::SetSteeringIncDecFeedback( IncDec feedback )
{
    return _steeringIncDecFeedback.SetValue( static_cast<uint32_t>( feedback ) );
}

bool RemoteBackupControlFeedbackViewModel::SetBackupLocation( BackupLocation value )
{
    return _backupLocation.SetValue( static_cast<uint32_t>( value ) );
}

bool RemoteBackupControlFeedbackViewModel::SetSteeringInOpenLoop( bool inOpenLoop )
{
    return _steeringInOpenLoop.SetValue( inOpenLoop );
}

bool RemoteBackupControlFeedbackViewModel::SetReverseInOpenLoop( bool inOpenLoop )
{
    return _reverseInOpenLoop.SetValue( inOpenLoop );
}
