/// Class to manage the NTU CAN Termination Screen in the MainScreen area
///

#include "NTUCANTerminationScreen.h"
#include "NTUCANTerminationController.h"
#include "HamRTime/Utilities/StringHelper.h"

using namespace AVX3;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::RTE::Utilities;

bool NTUCANTerminationScreen::_screenEntryGraceActive = false;


NTUCANTerminationScreen::NTUCANTerminationScreen() :
    _currentlyActiveItem( ActiveItem::None ),
    _screenEntryGraceTimer()
{}

void NTUCANTerminationScreen::Refresh()
{

    if ( _screenEntryGraceTimer.IsExpired() )
    {
        _canTerminationViewModel.SetUpdating( false );
        _screenEntryGraceTimer.Stop();
    }

    // Refresh the ViewModels in this Screen
    _canTerminationViewModel.Refresh();
    _canTerminationEnableViewModel.Refresh();
}

void NTUCANTerminationScreen::EnterFromTop()
{
    NTUCANTerminationController::SetActive(true);

    UpdateNTUCANTermination();

    // Start with it being editable on entry
    _canTerminationEnableViewModel.SetState( DropdownViewModel::DropdownState::Editable );
    _screenEntryGraceTimer.Start( _ScreenEntryGraceTime );
    _screenEntryGraceActive = true;
    _canTerminationViewModel.SetUpdating( true );

    _currentlyActiveItem = ActiveItem::NTUCANTerminationSetting;
    UpdateCurrentlyActiveItem();
}

void AVX3::NTUCANTerminationScreen::UpdateNTUCANTermination()
{
    NTUCANTerminationInfo ntu0Info = NTUCANTerminationController::NTU0CANTerminationInfo();
    NTUCANTerminationInfo ntu1Info = NTUCANTerminationController::NTU1CANTerminationInfo();

    if ( ( ntu0Info.UnitGUID == GUID28::Invalid ) && ( ntu1Info.UnitGUID == GUID28::Invalid ) )
    {
        _canTerminationViewModel.SetNTUsVisible( false );
    }
    else
    {
        if ( _screenEntryGraceActive )
        {
            // Atl least one NTU became visible

            // Sync the state of the Setting to the reported state of the NTUs
            // There could be a mismatch - in that case we default to On
            // as if one NTU has its CAN termination enabled it's likely both are supposed
            // to be terminated
            bool enabled = ( ( ntu0Info.UnitGUID != GUID28::Invalid ) && ( ntu0Info.TerminationState == Discrete::On ) ) ||
                           ( ( ntu1Info.UnitGUID != GUID28::Invalid ) && ( ntu1Info.TerminationState == Discrete::On ) );
            _canTerminationEnableViewModel.SetSelection( ( enabled ) ? NTUCANTerminationSettingViewModel::NTUCANTerminationState::On :
                                                                       NTUCANTerminationSettingViewModel::NTUCANTerminationState::Off );
            _canTerminationViewModel.SetNTUsVisible( true );

            // Cancel the on entry update
            _screenEntryGraceActive = false;
            _screenEntryGraceTimer.Stop();
            _canTerminationViewModel.SetUpdating( false );
        }
    }

    if ( ntu0Info.UnitGUID == GUID28::Invalid )
    {
        _canTerminationViewModel.SetNTU0Label( "" );
        _canTerminationViewModel.SetNTU0CANTerminationState( "" );
    }
    else
    {
        char ntu0Label[NTUCANTerminationViewModel::MaximumLabelLength];
        StringHelper::Format( ntu0Label, NTUCANTerminationViewModel::MaximumLabelLength, "NTU %u", ntu0Info.UnitGUID.BaseValue() );
        _canTerminationViewModel.SetNTU0Label( ntu0Label );
        _canTerminationViewModel.SetNTU0CANTerminationState( ToString(NTUCANTerminationController::NTU0CANTerminationInfo().TerminationState)  );
    }

    if ( ntu1Info.UnitGUID == GUID28::Invalid )
    {
        _canTerminationViewModel.SetNTU1Label( "" );
        _canTerminationViewModel.SetNTU1CANTerminationState( "" );
    }
    else
    {
        char ntu1Label[NTUCANTerminationViewModel::MaximumLabelLength];
        StringHelper::Format( ntu1Label, NTUCANTerminationViewModel::MaximumLabelLength, "NTU %u", ntu1Info.UnitGUID.BaseValue() );
        _canTerminationViewModel.SetNTU1Label( ntu1Label );
        _canTerminationViewModel.SetNTU1CANTerminationState( ToString(NTUCANTerminationController::NTU1CANTerminationInfo().TerminationState)  );

    }
}

void NTUCANTerminationScreen::UpdateCurrentlyActiveItem()
{
    if ( _currentlyActiveItem == ActiveItem::NTUCANTerminationSetting )
    {
        if ( _canTerminationEnableViewModel.State() == DropdownViewModel::DropdownState::NotSelected )
        {
            _canTerminationEnableViewModel.SetState( DropdownViewModel::DropdownState::Selected );
        }
    }
    else
    {
        // Nothing active
    }
}

void NTUCANTerminationScreen::HandleNavUp()
{
    switch ( _currentlyActiveItem )
    {
    case ActiveItem::NTUCANTerminationSetting:
        if ( _canTerminationEnableViewModel.State() == DropdownViewModel::DropdownState::Editable )
        {
            _canTerminationEnableViewModel.SelectionUp();
        }
        else
        {
            // No dropdowns above NTU CAN Termination Setting
        }
        break;
    case ActiveItem::None:
    default:
        _currentlyActiveItem = ActiveItem::NTUCANTerminationSetting;
        break;
    }
    UpdateCurrentlyActiveItem();
}

void NTUCANTerminationScreen::HandleNavSelect()
{
    switch ( _currentlyActiveItem )
    {
    case ActiveItem::NTUCANTerminationSetting:
        if ( _canTerminationEnableViewModel.State() == DropdownViewModel::DropdownState::Editable )
        {
            // Option selected: Execute if required and close the dropdown
            if ( _canTerminationEnableViewModel.Selection() == _lastCommittedCANTermination )
            {
                // No change
            }
            else
            {
                if ( _canTerminationEnableViewModel.Selection() == NTUCANTerminationSettingViewModel::NTUCANTerminationState::On )
                {
                    NTUCANTerminationController::SetTerminationState( true );
                }
                else if ( _canTerminationEnableViewModel.Selection() == NTUCANTerminationSettingViewModel::NTUCANTerminationState::Off )
                {
                    NTUCANTerminationController::SetTerminationState( false );
                }
                else
                {
                    // Unhandled state!
                    _DEBUG_ASSERT_( false );
                }
            }
            _lastCommittedCANTermination = _canTerminationEnableViewModel.Selection();
            _canTerminationEnableViewModel.SetState( DropdownViewModel::DropdownState::Selected );
        }
        else
        {
            // Open the dropdown
            _canTerminationEnableViewModel.SetState( DropdownViewModel::DropdownState::Editable );
        }
        break;
    case ActiveItem::None:
    default:
        _currentlyActiveItem = ActiveItem::NTUCANTerminationSetting;
        break;
    }
    UpdateCurrentlyActiveItem();
}

void NTUCANTerminationScreen::HandleNavDown()
{
    switch ( _currentlyActiveItem )
    {
    case ActiveItem::NTUCANTerminationSetting:
        if ( _canTerminationEnableViewModel.State() == DropdownViewModel::DropdownState::Editable )
        {
            _canTerminationEnableViewModel.SelectionDown();
        }
        else
        {
            // No dropdowns below NTUCANTerminationSetting
        }
        break;
    case ActiveItem::None:
    default:
        _currentlyActiveItem = ActiveItem::NTUCANTerminationSetting;
        break;
    }
    UpdateCurrentlyActiveItem();
}
