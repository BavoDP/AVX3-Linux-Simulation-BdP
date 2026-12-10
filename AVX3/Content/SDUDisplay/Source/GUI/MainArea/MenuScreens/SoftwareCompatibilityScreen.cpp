/// Screen definition for the Software Compatibility Screen.
///

// Includes
#include "SoftwareCompatibilityScreen.h"
#include "SoftwareCompatibilityChecker.h"

using namespace AVX3;

// Class Implementation
SoftwareCompatibilityScreen::SoftwareCompatibilityScreen( ExitHandler* psoftwareOK,
                                                          ExitHandler* pconfirmAutomaticUpdate,
                                                          ExitHandler* pexit ) :
    _softwareOK( *psoftwareOK ),
    _confirmAutomaticUpdate( *pconfirmAutomaticUpdate ),
    _exit( *pexit ),
    _compatibilityTableViewModel( "sw_compat_table" )
{}

void SoftwareCompatibilityScreen::Refresh()
{
    // Convert the result from the check into a result for the View
    using CheckResult = SoftwareCompatibilityChecker::State;
    using ViewResult = SoftwareCompatibilityViewModel::Result;
    CheckResult result = SoftwareCompatibilityChecker::Result();
    switch ( result )
    {
    case CheckResult::AutomaticUpdateNotAllowed:
        _compatibilityViewModel.SetResult( ViewResult::AutomaticUpdateNotAllowed );
        break;
    case CheckResult::AutomaticUpdateRequired:
        _compatibilityViewModel.SetResult( ViewResult::AutomaticUpdateRequired );
        break;
    case CheckResult::UpdateNotRequired:
        // All done, and all good! Time to get out of here, no need to update the ViewModel
        _softwareOK();
        break;
    case CheckResult::Inactive:
    case CheckResult::Discovering:
    case CheckResult::CheckingPackageVersion:
    default:
        _compatibilityViewModel.SetResult( ViewResult::Checking );
        break;
    }

    // Add the details
    uint32_t unitCount = 0;
    SoftwareCompatibilityChecker::DiscoveredNode* pnode = SoftwareCompatibilityChecker::GetFirstIncompatibleNode();
    while ( pnode != nullptr )
    {
        _compatibilityTableViewModel.SetText( 0, unitCount,
                                                SoftwareCompatibilityChecker::GetUnitDescription( *pnode ) );
        _compatibilityTableViewModel.SetText( 1, unitCount,
                                                SoftwareCompatibilityChecker::GetPackageUpgradeDescription( *pnode ) );
        unitCount++;
        pnode = SoftwareCompatibilityChecker::GetFirstIncompatibleNodeOfNextUnit();
    }
    _compatibilityTableViewModel.SetCount( unitCount );

    // Finally, refresh the view models
    _compatibilityViewModel.Refresh();
    _compatibilityTableViewModel.Refresh();
}

void SoftwareCompatibilityScreen::EnterFromTop()
{
    SoftwareCompatibilityChecker::Start();
    _compatibilityTableViewModel.SetCursor( 0 );
}

void SoftwareCompatibilityScreen::HandleNavUp()
{
    _compatibilityTableViewModel.CursorUp();
}

void SoftwareCompatibilityScreen::HandleNavSelect()
{
    auto result = SoftwareCompatibilityChecker::Result();
    switch ( result )
    {
    case SoftwareCompatibilityChecker::State::AutomaticUpdateNotAllowed:
        _exit();
        break;
    case SoftwareCompatibilityChecker::State::AutomaticUpdateRequired:
        _confirmAutomaticUpdate();
        break;
    case SoftwareCompatibilityChecker::State::Inactive:
    case SoftwareCompatibilityChecker::State::Discovering:
    case SoftwareCompatibilityChecker::State::CheckingPackageVersion:
    case SoftwareCompatibilityChecker::State::UpdateNotRequired:
    default:
        // Ignore button presses
        break;
    }
}

void SoftwareCompatibilityScreen::HandleNavDown()
{
    _compatibilityTableViewModel.CursorDown();
}
