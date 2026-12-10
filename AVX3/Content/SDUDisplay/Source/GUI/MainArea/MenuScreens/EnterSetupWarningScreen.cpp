/// Class to manage the Enter Setup Warning Screen in the MainScreen area
///

// Includes
#include "EnterSetupWarningScreen.h"
#include "SupportOperationsController.h"

// Defines & Macros
using namespace AVX3;

// Class Implementation

EnterSetupWarningScreen::EnterSetupWarningScreen( ExitHandler* pconfirm,
                                                  ExitHandler* pexit ) :
    _confirm( *pconfirm ),
    _exit( *pexit ),
    _supportOperationsAreAvailable( false ),
    _supportNodeInitTimer()
{
}

void EnterSetupWarningScreen::Refresh()
{
    _supportOperationsAreAvailable = SupportOperationsController::SupportOperationsAreAvailable();
    _viewModel.SetSupportOperationsAreAvailable( _supportOperationsAreAvailable );
    _viewModel.SetSupportOperationsAreInitialising( !_supportNodeInitTimer.IsExpired() );
    _viewModel.Refresh();
}

void EnterSetupWarningScreen::EnterFromTop()
{
    SupportOperationsController::StartSupportNodeProcess();
    // Once Support Operations are available that screen will take precedence so we can just let this Timer run until it Expires.
    _supportNodeInitTimer.Start( _SupportNodeInitTimeoutMs );
}

void EnterSetupWarningScreen::HandleNavSelect()
{
    if ( _supportOperationsAreAvailable )
    {
        _confirm();
    }
    else
    {
        _exit();
    }
}
