/// Class to manage the Registration Status Menu Screen in the MainScreen area
///

// Includes
#include "RegistrationStatusScreen.h"
#include "SDUDisplayParameters.h"
#include "VesselIdentityManager.h"

// Defines & Macros
using namespace AVX3;
using namespace HamJet::Types::AVX3Types;
using HamJet::Models::SystemModels::AVX3::RemoteController;

// Types

// External Functions & Data

// Global data

// Local data
RemoteController* RegistrationStatusScreen::_pactiveRemoteController = nullptr;

// Constant data

// Local Functions

// Class Implementation
RegistrationStatusScreen::RegistrationStatusScreen() : _crudTableViewModel( "crud_table" )
{}

void RegistrationStatusScreen::Refresh()
{
    UnitReplacementStatusManager::SetRequest( UnitReplacementStatusManager::RequestType::CumulativeRegistrationUpdateData );
    Populate();

    // Refresh the ViewModels in this Screen
    _viewModel.Refresh();
    _crudTableViewModel.Refresh();

}

void RegistrationStatusScreen::EnterFromTop()
{
    // Let the Refresh do the Population
    _crudTableViewModel.SetCursor( 0 );
}

void RegistrationStatusScreen::HandleVesselStatusUpdated( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController,
                                                          const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags )
{
    // This trigger is only pulled for our leader
    _pactiveRemoteController = &remoteController;
}

void RegistrationStatusScreen::Populate()
{
    RegistrationStatusViewModel::RegistrationStatus status = RegistrationStatusViewModel::RegistrationStatus::Unknown;
    if ( _pactiveRemoteController != nullptr )
    {
        switch ( _pactiveRemoteController->RegistrationStatus().Value( RegistrationStatus::Unknown ) )
        {
        case RegistrationStatus::NotFitted:
            status = RegistrationStatusViewModel::RegistrationStatus::Exempt;
            break;
        case RegistrationStatus::UpToDate:
            status = RegistrationStatusViewModel::RegistrationStatus::UpToDate;
            break;
        case RegistrationStatus::UpdateRequired:
            UpdateRegistrationRequiredStatus( status );
            PopulateCRUDTable( status );
            break;
        case RegistrationStatus::RegistrationRequired:
            status = RegistrationStatusViewModel::RegistrationStatus::Required;
            break;
        case RegistrationStatus::Mismatch:
            status = RegistrationStatusViewModel::RegistrationStatus::Mismatch;
            break;
        case RegistrationStatus::Unknown:
        default:
            // Leave as Unknown
            break;
        }
    }

    _viewModel.SetStatus( status );
    _viewModel.SetVesselKey( VesselIdentityManager::VesselKey() );
}

void RegistrationStatusScreen::HandleNavUp()
{
    _crudTableViewModel.CursorUp();
}

void RegistrationStatusScreen::HandleNavSelect()
{
    // Do nothing
}

void RegistrationStatusScreen::HandleNavDown()
{
    _crudTableViewModel.CursorDown();
}

void RegistrationStatusScreen::UpdateRegistrationRequiredStatus( RegistrationStatusViewModel::RegistrationStatus& status )
{
    // Check if we're finished requesting and modify state based on receive CRUD
    if ( UnitReplacementStatusManager::HasCRUD() )
    {
        // CRUD has been updated - set status on ViewModel
        status = RegistrationStatusViewModel::RegistrationStatus::RequiredWithUpdateData;
    }
    else
    {
        // This method was called because the remote controller still thinks a registration update is required
        // This ensures the correct message is still displayed
        status = RegistrationStatusViewModel::RegistrationStatus::Required;
    }
}

void RegistrationStatusScreen::PopulateCRUDTable( const RegistrationStatusViewModel::RegistrationStatus status )
{
    // We must have CRUD to display
    if ( status == RegistrationStatusViewModel::RegistrationStatus::RequiredWithUpdateData )
    {
       // Counting the CRUD
        uint32_t crudCount = 0;

        for ( uint32_t columnIndex = 0; columnIndex < UnitReplacementStatusManager::MaximumAvailableCRUDCount; columnIndex++ )
        {
            auto crud = UnitReplacementStatusManager::CRUD( columnIndex );

            // If CRUD are not set correctly we've scraped the bottom of the barrel
            if ( HamJet::Types::IsInRange( crud.AddedUnitGUID ) && HamJet::Types::IsInRange( crud.RemovedUnitGUID ) )
            {
                // Otherwise add them and count them
                const UnitReplacementDescription& removedDescription = UnitReplacementStatusManager::RemovedUnitDescription( columnIndex );
                _crudTableViewModel.SetText( 0, columnIndex, removedDescription.Value() );
                const UnitReplacementDescription& addedDescription = UnitReplacementStatusManager::AddedUnitDescription( columnIndex );
                _crudTableViewModel.SetText( 1, columnIndex, addedDescription.Value() );
                crudCount++;
            }
            else
            {
                // We've hit the void - no need to keep looping
                break;
            }
        }

        // Finally, set the count
        _crudTableViewModel.SetCount( crudCount );
    }
}
