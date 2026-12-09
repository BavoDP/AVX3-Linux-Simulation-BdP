/// Class to manage the Menu Screen
///

#include "MenuScreen.h"
#include "HJDataUtilities/DataHelpers.h"
#include "LocalDisplayManager.h"

using namespace AVX3;
using namespace HamJet::Drivers;

void MenuScreen::Draw( GraphicsDriver& graphicsDriver )
{
    if ( _pcurrentMenu == nullptr )
    {
        int32_t tabHeight = Screen::_ScreenHeight / _topMenuCount;

        // No menu active - so we're in 'tab view' ...
        // Draw our tabs down the left hand side of the screen
        for ( uint32_t tabIndex = 0; tabIndex < _topMenuCount; ++tabIndex )
        {
            int32_t tabX1 = TabRadius;
            int32_t tabX2 = TabWidth;
            int32_t tabY1 = tabIndex * tabHeight + TabRadius;
            int32_t tabY2 = tabIndex * tabHeight + tabHeight - TabRadius;

            graphicsDriver.DrawRectangle( _ptopMenu[tabIndex].Colour, tabX1, tabY1,
                                          tabX2, tabY2, TabRadius );

            const ImageData::Metadata& icon = _ptopMenu[tabIndex].Icon;
            int32_t iconX = Widgets::Center( tabX1, ( TabWidth - TabRadius * 2 ), icon.Width );
            int32_t iconY = Widgets::Center( tabY1, ( tabHeight - TabRadius * 2 ), icon.Height );
            graphicsDriver.DrawImage( Widgets::White, icon.DriverID(),
                                      iconX, iconY,
                                      icon.Width, icon.Height );

        }
    }

    // Draw our background colour
    graphicsDriver.DrawRectangle( _ptopMenu[_selectedTab].Colour, (_pcurrentMenu == nullptr) ? TabWidth : 0, 0, Screen::_ScreenWidth, 240, 1 );

    // Draw selected menu title
    {
        uint_fast8_t labelLength;
        const char* plabel = nullptr;
        if ( _pcurrentMenu == nullptr )
        {
            plabel = _ptopMenu[_selectedTab].Label( &labelLength );
        }
        else
        {
            plabel = _pcurrentMenu->Label( &labelLength );
        }
        graphicsDriver.DrawText( Widgets::White, ListLeft, Margin, TextAnchor::TopLeft, Bold36, plabel, labelLength );
    }

    // Draw menu cursor, if required
    if ( _pcurrentMenu != nullptr )
    {
        _cursor.BackgroundColour = _ptopMenu[_selectedTab].Colour;
        _cursor.CursorIndex = _selectedItem;
        _cursor.Draw( graphicsDriver );
    }

    // Draw selected menu items
    {
        MenuItemViewModel* pmenuToDraw = ( _pcurrentMenu != nullptr ) ? _pcurrentMenu : &_ptopMenu[_selectedTab];
        uint32_t drawCount = ( _pcurrentMenu != nullptr ) ? _pcurrentMenu->ChildMenuCount() : _ptopMenu[_selectedTab].ChildMenuCount();
        for ( uint32_t itemIndex = 0; itemIndex < drawCount; ++itemIndex )
        {
            uint_fast8_t labelLength;
            const char* plabel = pmenuToDraw->ChildMenuItem( itemIndex )->Label( &labelLength );
            graphicsDriver.DrawText( Widgets::White, ListLeft, ListTop + itemIndex* ItemPixelHeight,
                                     TextAnchor::TopLeft, TextFont::Bold25, plabel, labelLength );
        }
    }
}

void MenuScreen::EnterFromTop()
{
    // Reset to top of menu
    _pcurrentMenu = nullptr;
    _selectedItem = 0;
    _selectedTab = 0;
}

bool MenuScreen::HandleNavUp()
{
    if ( _pcurrentMenu == nullptr )
    {
        if ( _selectedTab > 0 )
        {
            --_selectedTab;
        }
    }
    else if ( _selectedItem > 0 )
    {
        --_selectedItem;
    }
    else
    {
        // We're all outa 'up'
    }

    return true;
}

bool MenuScreen::HandleNavDown()
{
    if ( _pcurrentMenu == nullptr )
    {
        if ( ( _selectedTab + 1 ) < _topMenuCount )
        {
            ++_selectedTab;
        }
    }
    else if ( ( _selectedItem + 1 ) < _pcurrentMenu->ChildMenuCount() )
    {
        ++_selectedItem;
    }
    else
    {
        // We're all outa 'down'
    }

    return true;
}

bool MenuScreen::HandleNavSelect()
{
    if ( _pcurrentMenu == nullptr )
    {
        // We're at the top tab level
        // Save the current menu so we can 'ESC' back to it
        _navigationStack.Push( nullptr, _selectedTab );

        // make the menu that is currently displayed on the tab selectable
        _pcurrentMenu = &_ptopMenu[_selectedTab];
        _selectedItem = 0;
    }
    else if ( _pcurrentMenu->ChildMenuItem( _selectedItem ) != nullptr )
    {
        // We have a current menu displayed, and user has selected a menu item

        MenuItemViewModel* pselectedMenuItem = _pcurrentMenu->ChildMenuItem( _selectedItem );

        if ( pselectedMenuItem->ChildScreen() != nullptr )
        {
            // User has selected a screen
            LocalDisplayManager::PushBackgroundScreen( pselectedMenuItem->ChildScreen() );
        }
        else if ( pselectedMenuItem->ChildAdjustment() != nullptr )
        {
            // User has selected an adjustment
            LocalDisplayManager::PushAdjustmentScreen( pselectedMenuItem->ChildAdjustment() );
        }
        else
        {
            // User has selected another menu

            // Save the current menu so we can 'ESC' back to it
            if ( _navigationStack.Push( _pcurrentMenu, _selectedItem ) )
            {
                // step down to the next level
                _pcurrentMenu = pselectedMenuItem;
                _selectedItem = 0;
            }
            // else, MaxMenuDepth needs to be increased. For now we will just fail to select the menu
        }
    }
    else
    {
        // Should never happen - user has selected an item that doesn't exist
    }

    return true;
}

bool MenuScreen::HandleNavEscape()
{
    bool handled = false;

    uint32_t item;
    if ( _navigationStack.Pop( _pcurrentMenu, item ) )
    {
        if ( _pcurrentMenu == nullptr )
        {
            // We're popping back to a tab, set the selectedTab
            _selectedTab = item;
        }
        else
        {
            // We're popping back to a menu, set the selectedItem
            _selectedItem = item;
        }

        handled = true;
    }

    return handled;
}
