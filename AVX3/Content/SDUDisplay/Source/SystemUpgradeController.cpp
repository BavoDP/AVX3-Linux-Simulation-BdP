/// Static class for controlling system upgrade
///

// Includes
#include "SystemUpgradeController.h"
#include "SoftwareCompatibilityChecker.h"
#include "SupportOperationsController.h"
#include "GUI/MainArea/MainAreaManager.h"

#include "AVX3Types/Types.h"
#include "HamRTime/Diagnostics/Debug.h"

using namespace AVX3;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::RTE::Diagnostics;

// Constant data

// Class Implementation
SystemUpgradeController::State SystemUpgradeController::_state( SystemUpgradeController::State::Failed );


void SystemUpgradeController::Tick()
{
    switch ( _state )
    {
    case State::Succeeded:
    case State::Failed:
    {
        if ( StartingFileExits() )
        {
            // We can start now!
            SetState( State::Starting );
        }
        break;
    }
    case State::Starting:
        if ( SoftwareCompatibilityChecker::Result() == SoftwareCompatibilityChecker::State::ManualUpdateReady )
        {
            SetState( State::InProgress );
        }
        break;
    case State::InProgress:
        if ( SupportOperationsController::Operation() == SupportOperation::ReportSuccess )
        {
            SetState( State::Succeeded );
        }
        else if ( ( SupportOperationsController::Operation() == SupportOperation::ReportFailure ) ||
                  ( SupportOperationsController::Operation() == SupportOperation::Error ) ||
                  ( SupportOperationsController::Operation() == SupportOperation::None ) )
        {
            SetState( State::Failed );
        }
        else
        {
            // Still in progress.
        }
        break;
    default:
        // Not handled!
        _DEBUG_ASSERT_( false );
        break;
    }
}

void SystemUpgradeController::SetState( State state )
{
    if ( _state == state )
    {
        // Already in the same state. Do nothing.
        return;
    }

    _state = state;
    Trace::WriteLine( "%s, %d", __FUNCTION__, state );
    switch ( state )
    {
    case State::Starting:
        // No screen for this just yet...
        SoftwareCompatibilityChecker::Start( true );
        break;
    case State::InProgress:
        // Show the update screen and the procedure will be ticked off from there!
        MainAreaManager::ShowSystemSoftwareUpgrade();
        break;
    case State::Succeeded:
    case State::Failed:
        RemoveStartingFile();
        break;
    default:
        // Not handled!
        _DEBUG_ASSERT_( false );
        break;
    }

}

