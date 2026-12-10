/// Class to manage the Wifi Settings Screen in the MainScreen area
/// Note the implementation is more complex than is required for a single menu item,
/// however it has been left like this to allow the easy addition of other menu items in
/// the future if required.
///

// Includes
#include "WifiSettingsScreen.h"
#include "WifiAccessPoint.h"

// Defines & Macros
using namespace AVX3;

// Types

// External Functions & Data

// Global data

// Local data

// Constant data

// Local Functions

// Class Implementation

WifiSettingsScreen::WifiSettingsScreen() :
    _lastCommittedWifiEnable( WifiEnableViewModel::WifiEnableState::Disable ),
    _currentlyActiveItem( ActiveItem::None )
{}

void WifiSettingsScreen::Refresh()
{
    // Refresh the ViewModels in this Screen
    _wifiEnableViewModel.Refresh();
}

void WifiSettingsScreen::EnterFromTop()
{
    // Align the wifi enabled setting with the currently demanded state
    if ( WifiAccessPoint::DemandingEnabled() )
    {
        _wifiEnableViewModel.SetSelection( WifiEnableViewModel::WifiEnableState::Enable );
    }
    else
    {
        _wifiEnableViewModel.SetSelection( WifiEnableViewModel::WifiEnableState::Disable );
    }
    // Start with it being editable on entry
    _wifiEnableViewModel.SetState( DropdownViewModel::DropdownState::Editable );
    _lastCommittedWifiEnable = _wifiEnableViewModel.Selection();
    _currentlyActiveItem = ActiveItem::WifiEnable;
    UpdateCurrentlyActiveItem();
}

void WifiSettingsScreen::UpdateCurrentlyActiveItem()
{
    if ( _currentlyActiveItem == ActiveItem::WifiEnable )
    {
        if ( _wifiEnableViewModel.State() == DropdownViewModel::DropdownState::NotSelected )
        {
            _wifiEnableViewModel.SetState( DropdownViewModel::DropdownState::Selected );
        }
    }
    else
    {
        // Nothing active
    }
}

void WifiSettingsScreen::HandleNavUp()
{
    switch ( _currentlyActiveItem )
    {
    case ActiveItem::WifiEnable:
        if ( _wifiEnableViewModel.State() == DropdownViewModel::DropdownState::Editable )
        {
            _wifiEnableViewModel.SelectionUp();
        }
        else
        {
            // No dropdowns above WifiEnable
        }
        break;
    case ActiveItem::None:
    default:
        _currentlyActiveItem = ActiveItem::WifiEnable;
        break;
    }
    UpdateCurrentlyActiveItem();
}

void WifiSettingsScreen::HandleNavSelect()
{
    switch ( _currentlyActiveItem )
    {
    case ActiveItem::WifiEnable:
        if ( _wifiEnableViewModel.State() == DropdownViewModel::DropdownState::Editable )
        {
            // Option selected: Execute if required and close the dropdown
            if ( _wifiEnableViewModel.Selection() == _lastCommittedWifiEnable )
            {
                // No change
            }
            else
            {
                if ( _wifiEnableViewModel.Selection() == WifiEnableViewModel::WifiEnableState::Enable )
                {
                    if ( WifiAccessPoint::Start() == false )
                    {
                        // Failed to start AP: kick back to Disable
                        _wifiEnableViewModel.SetSelection( WifiEnableViewModel::WifiEnableState::Disable );
                    }
                }
                else if ( _wifiEnableViewModel.Selection() == WifiEnableViewModel::WifiEnableState::Disable )
                {
                    if ( WifiAccessPoint::Stop() == false )
                    {
                        // Failed to stop AP: kick back to Enable
                        _wifiEnableViewModel.SetSelection( WifiEnableViewModel::WifiEnableState::Enable );
                    }
                }
                else
                {
                    // Unhandled state!
                    _DEBUG_ASSERT_( false );
                }
            }
            _lastCommittedWifiEnable = _wifiEnableViewModel.Selection();
            _wifiEnableViewModel.SetState( DropdownViewModel::DropdownState::Selected );
        }
        else
        {
            // Open the dropdown
            _wifiEnableViewModel.SetState( DropdownViewModel::DropdownState::Editable );
        }
        break;
    case ActiveItem::None:
    default:
        _currentlyActiveItem = ActiveItem::WifiEnable;
        break;
    }
    UpdateCurrentlyActiveItem();
}

void WifiSettingsScreen::HandleNavDown()
{
    switch ( _currentlyActiveItem )
    {
    case ActiveItem::WifiEnable:
        if ( _wifiEnableViewModel.State() == DropdownViewModel::DropdownState::Editable )
        {
            _wifiEnableViewModel.SelectionDown();
        }
        else
        {
            // No dropdowns below WifiEnable
        }
        break;
    case ActiveItem::None:
    default:
        _currentlyActiveItem = ActiveItem::WifiEnable;
        break;
    }
    UpdateCurrentlyActiveItem();
}
