/// The Screen for the Unit Replacement Status
/// Used by the operator as the entry point to view unit replacement status
/// and/or start unit replacement operations.
///

// Includes
#include "UnitReplacementScreen.h"
#include "UnitReplacementStatusManager.h"
#include "SoftwareCompatibilityChecker.h"
#include "HamRTime/Utilities/StringHelper.h"
#include "HJDataUtilities/DataHelpers.h"

using namespace AVX3;
using HamJet::RTE::Utilities::StringHelper;

// Class Implementation
UnitReplacementScreen::UnitReplacementScreen( ExitHandler* pexitToMissingUnitList,
                                              ExitHandler* pexitToUnexpectedUnitList,
                                              ExitHandler* pexitToMovedUnitList,
                                              ExitHandler* pexitToRetrySoftwareCompatibility,
                                              ExitHandler* pexitToReplacementConfirmationList ) :
    _exitToMissingUnitList( *pexitToMissingUnitList ),
    _exitToUnexpectedUnitList( *pexitToUnexpectedUnitList ),
    _exitToMovedUnitList( *pexitToMovedUnitList ),
    _exitToRetrySoftwareCompatibility( *pexitToRetrySoftwareCompatibility ),
    _exitToReplacementConfirmationList( *pexitToReplacementConfirmationList ),
    _unitReplacementViewModel( "unit_replacement", BaseListViewModel::Mode::TitleFixed, 0, true )
{}

void UnitReplacementScreen::Refresh()
{
    UnitReplacementStatusManager::SetRequest( UnitReplacementStatusManager::RequestType::UnitReplacementStatus );

    // ListViewModel takes by copy, so we only need one working buffer for all the strings.
    // Set to the size of the longest possible string:
    constexpr uint32_t workingBufferSize = NUM_ELEMS( "Confirm Replacement (NNN available)" );
    char workingBuffer[workingBufferSize] = { '\0' };
    uint32_t itemCount = 0;

    {
        uint32_t missingUnitCount = UnitReplacementStatusManager::MissingUnitCount();
        if ( missingUnitCount == 0 )
        {
            _unitReplacementViewModel.SetText( itemCount, "No missing units detected" );
        }
        else if ( missingUnitCount == 1 )
        {
            _unitReplacementViewModel.SetText( itemCount, "1 missing unit detected" );
        }
        else
        {
            StringHelper::Format( workingBuffer, workingBufferSize, "%u missing units detected", missingUnitCount );
            _unitReplacementViewModel.SetText( itemCount, workingBuffer );
        }
        itemCount++;
    }

    {
        uint32_t unexpectedUnitCount = UnitReplacementStatusManager::UnexpectedUnitCount();
        if ( unexpectedUnitCount == 0 )
        {
            _unitReplacementViewModel.SetText( itemCount, "No unexpected units detected" );
        }
        else if ( unexpectedUnitCount == 1 )
        {
            _unitReplacementViewModel.SetText( itemCount, "1 unexpected unit detected" );
        }
        else
        {
            StringHelper::Format( workingBuffer, workingBufferSize, "%u unexpected units detected", unexpectedUnitCount );
            _unitReplacementViewModel.SetText( itemCount, workingBuffer );
        }
        itemCount++;
    }

    {
        uint32_t movedUnitCount = UnitReplacementStatusManager::MovedUnitCount();
        if ( movedUnitCount == 0 )
        {
            _unitReplacementViewModel.SetText( itemCount, "No moved units detected" );
        }
        else if ( movedUnitCount == 1 )
        {
            _unitReplacementViewModel.SetText( itemCount, "1 moved unit detected" );
        }
        else
        {
            StringHelper::Format( workingBuffer, workingBufferSize, "%u moved units detected", movedUnitCount );
            _unitReplacementViewModel.SetText( itemCount, workingBuffer );
        }
        itemCount++;
    }

    {
        uint32_t softwareUpdateFailureCount = SoftwareCompatibilityChecker::SoftwareUpdateFailureCount();
        StringHelper::Format( workingBuffer, workingBufferSize, "Software Update (%u required)", softwareUpdateFailureCount );
        _unitReplacementViewModel.SetText( itemCount, workingBuffer );
        itemCount++;
    }

    {
        uint32_t availableCount = UnitReplacementStatusManager::AvailableConfirmationCount();
        StringHelper::Format( workingBuffer, workingBufferSize, "Confirm Replacement (%u available)", availableCount );
        _unitReplacementViewModel.SetText( itemCount, workingBuffer );
        itemCount++;
    }

    _unitReplacementViewModel.SetItemCount( itemCount );
    // Refresh the ViewModels in this Screen
    _unitReplacementViewModel.Refresh();
}

void UnitReplacementScreen::EnterFromTop()
{
    _unitReplacementViewModel.SetCursor( 0 );
}

void UnitReplacementScreen::HandleNavUp()
{
    _unitReplacementViewModel.CursorUp();
}

void UnitReplacementScreen::HandleNavSelect()
{
    MenuOption option = static_cast<MenuOption>( _unitReplacementViewModel.Cursor() );
    switch ( option )
    {
    case MenuOption::MissingUnitList:
        _exitToMissingUnitList();
        break;
    case MenuOption::UnexpectedUnitList:
        _exitToUnexpectedUnitList();
        break;
    case MenuOption::MovedUnitList:
        _exitToMovedUnitList();
        break;
    case MenuOption::RetrySoftwareCompatibility:
        if ( SoftwareCompatibilityChecker::SoftwareUpdateFailureCount() > 0 )
        {
            _exitToRetrySoftwareCompatibility();
        }
        break;
    case MenuOption::ReplacementConfirmationList:
        _exitToReplacementConfirmationList();
        break;
    case MenuOption::Count:
    default:
        // On an invalid option!
        _DEBUG_ASSERT_( false );
        _unitReplacementViewModel.SetCursor( 0 );
        break;
    }
}

void UnitReplacementScreen::HandleNavDown()
{
    _unitReplacementViewModel.CursorDown();
}
