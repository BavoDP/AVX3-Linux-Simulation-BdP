/// A base class to manage Menu Screens in the MainScreen area
///
/// @file   MenuScreen.h
/// @date   24/01/17
///

#pragma once

// Includes
#include <stdint.h>
#include "HJHAL/PipeDriver.h"
#include "GUI/MainArea/MainAreaSTM.h"

// Defines

// Types

namespace AVX3
{
class MenuScreen
{
public:
    /// Construct the MenuScreen
    ///
    MenuScreen() = default;

    /// Refresh all ViewModels in this screen.
    ///
    virtual void Refresh() = 0;

    enum class ButtonPress
    {
        None,
        NavUp,
        Select,
        NavDown,
        Softkey0,
        Softkey1,
        Softkey2,
        Softkey3,
        Softkey4
    };

    /// Handle Button Presses
    ///
    void HandleButtonPress( ButtonPress press );

    /// Perform any actions that must be done when entering this screen
    /// from a higher level menu.
    ///
    virtual void EnterFromTop() = 0;

    /// Provided here for convenience of the inheriting classes.
    /// Most MenuScreen Exit conditions don't pass any data.
    /// For those that do, custom Handler types can be created.
    using ExitHandler = void( void );

private:
    /// Handle a NavUp button press
    ///
    virtual void HandleNavUp() = 0;

    /// Handle a NavSelect button press
    ///
    virtual void HandleNavSelect() = 0;

    /// Handle a NavDown button press
    ///
    virtual void HandleNavDown() = 0;

    /// Handle Softkey Button press
    ///
    virtual void HandleSoftkey0() {}
    virtual void HandleSoftkey1() {}
    virtual void HandleSoftkey2() {}
    virtual void HandleSoftkey3() {}
    virtual void HandleSoftkey4() {}

};
}
