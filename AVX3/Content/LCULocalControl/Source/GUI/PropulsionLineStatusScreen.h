/// Propulsion Line Status Screen View
///
/// @file   PropulsionLineStatusScreen.h
/// @date   21/01/2019
///

#pragma once

// Includes
#include "GUI/Widgets.h"
#include "GUI/MultiPageScreen.h"

#include "GUI/PropulsionLineStatusViewModel.h"

// Defines

// Types

namespace AVX3
{

class PropulsionLineStatusScreen : public MultiPageScreen
{
public:
    PropulsionLineStatusScreen();

    /// Draw this screen
    ///
    void Draw( HamJet::Drivers::GraphicsDriver& graphicsDriver ) override;

private:

    /// @see Screen::HandleNavUp()
    ///
    bool HandleNavUp() override;

    /// @see Screen::HandleNavDown()
    ///
    bool HandleNavDown() override;

    static constexpr uint32_t _FirstStatusItemX = 50;
    static constexpr uint32_t _FirstStatusItemY = 71;

    Widgets::StatusItem _item1;
    Widgets::StatusItem _item2;

    static constexpr uint32_t _MenuIconX = 295;
    static constexpr uint32_t _MenuIconY = 172;

    const Widgets::MenuIcon _MenuIcon;

    PropulsionLineStatusViewModel _propulsionLineStatusViewModel;

};
}
