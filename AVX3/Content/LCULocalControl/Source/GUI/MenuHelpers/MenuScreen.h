/// Class to manage the Menu Screen
///
/// Initialised with a Tab/MenuItemViewModel structure which the MenuScreen then
/// allows the user to navigate over.
/// The Up/Down/Enter/Esc navigation is handled by the MenuScreen class, which utilises
/// a navigation stack to handle the backwards navigation. The maximum menu depth is
/// dictated by the stack depth, which is set by MaxMenuDepth.
///
/// @file   MenuScreen.h
/// @date   21/01/2019
///

#pragma once

// Includes
#include "GUI/Widgets.h"
#include "GUI/MainScreen.h"
#include "GUI/MenuHelpers/TabItemViewModel.h"
#include "HamRTime/Collections/Stack.h"

// Defines

// Types

namespace AVX3
{

    class MenuScreen : public Screen
    {
    public:
        static constexpr int32_t MaxMenuDepth = 10;

        static constexpr uint32_t Margin = 3;

        static constexpr int32_t TabWidth = 50;
        static constexpr int32_t TabRadius = 15;

        static constexpr uint32_t ListTop = 50;
        static constexpr uint32_t ListLeft = 60;

        static constexpr int32_t ItemPixelHeight = 28;

        MenuScreen() = delete;

        template<uint32_t N>
        explicit MenuScreen( TabItemViewModel ( &topMenu )[N] ) :
            Screen(),
            _ptopMenu( topMenu ),
            _topMenuCount( N ),
            _cursor( Widgets::White, Widgets::Black, ListLeft, ListTop, Screen::_ScreenWidth - 15, ItemPixelHeight ),
            _pcurrentMenu( nullptr ),
            _selectedItem( 0 ),
            _selectedTab( 0 )
        {
        }

        /// Draw this screen
        ///
        void Draw( HamJet::Drivers::GraphicsDriver& graphicsDriver ) override;

        // Handle entry/display to the top level of the menu screen
        virtual void EnterFromTop() override;

    private:
        TabItemViewModel* _ptopMenu;
        uint32_t _topMenuCount;

        Widgets::BoxCursor _cursor;
        MenuItemViewModel* _pcurrentMenu;
        uint32_t _selectedItem;
        uint32_t _selectedTab;

        // stack of MenuItemViewModel* and MenuItem index
        HamJet::RTE::Collections::Stack2< MenuItemViewModel*, uint32_t, MaxMenuDepth> _navigationStack;

        bool HandleNavUp() override;
        bool HandleNavDown() override;
        bool HandleNavSelect() override;
        bool HandleNavEscape() override;

    };

}

// Global data

// Macros

// Functions
