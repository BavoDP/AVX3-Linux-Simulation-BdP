/// Class that models the Main Menu in the GUI
///

// Includes
#include "MainMenuViewModel.h"

// Defines & Macros

// Types

// External Functions & Data

// Global data

// Local data

// Constant data

// Local Functions

// Class Implementation

using namespace AVX3;

MainMenuViewModel::MainMenuViewModel() :
_tab( "main_menu", "tab", static_cast<uint32_t>( Tab::Top ) ),
_enableAdjustments( "main_menu", "enable_adjustments", false )
{
}

void MainMenuViewModel::Refresh()
{
    _tab.NotifyChanged();
    _enableAdjustments.NotifyChanged();
}

MainMenuViewModel::Tab MainMenuViewModel::SelectedTab()
{
    return static_cast<Tab>( _tab.Value() );
}

bool MainMenuViewModel::SetSelectedTab( Tab value )
{
    if ( ( _enableAdjustments.Value() == false ) &&
         ( ( value == Tab::Adjustments ) ||
           ( value == Tab::PropulsionSettings ) ) )
    {
        value = Tab::Top;
    }
    return _tab.SetValue( static_cast<uint32_t>( value ) );
}

bool MainMenuViewModel::SelectionUp()
{
    Tab current = SelectedTab();
    if ( current == Tab::Top )
    {
        // Wrap to bottom
        return _tab.SetValue( static_cast<uint32_t>( Tab::Bottom ) );
    }

    if ( _enableAdjustments.Value() == false )
    {
        return SkipAdjustmentTabs( current, -1 );
    }
    return _tab.SetValue( static_cast<uint32_t>( current ) - 1 );
}

bool MainMenuViewModel::SelectionDown()
{
    Tab current = SelectedTab();
    if ( current >= Tab::Bottom )
    {
        // Wrap to top
        return _tab.SetValue( static_cast<uint32_t>( Tab::Top ) );
    }

    if ( _enableAdjustments.Value() == false )
    {
        return SkipAdjustmentTabs( current, 1 );
    }

    return _tab.SetValue( static_cast<uint32_t>( current ) + 1 );
}

bool MainMenuViewModel::SetEnableAdjustments( bool value )
{
    Tab selectedTab = SelectedTab();
    if ( ( value == false ) &&
         ( ( selectedTab == Tab::Adjustments ) ||
           ( selectedTab == Tab::PropulsionSettings ) ) )
    {
        static_assert( ( Tab::Adjustments != Tab::Top ) && ( Tab::PropulsionSettings != Tab::Top ), "Can't go to top!" );
        SetSelectedTab( Tab::Top );
    }
    return _enableAdjustments.SetValue( value );
}

bool MainMenuViewModel::SkipAdjustmentTabs( Tab current, int32_t step )
{
    uint32_t nextTab = static_cast<uint32_t>( current ) + step;
    static_assert( ( static_cast<uint32_t>( Tab::Bottom ) > 1), "Need more tabs than just 2." );
    while ( ( nextTab == static_cast<uint32_t>( Tab::Adjustments ) ) ||
            ( nextTab == static_cast<uint32_t>( Tab::PropulsionSettings ) ) )
    {
        nextTab += step;
    }

    return _tab.SetValue( nextTab );
}
