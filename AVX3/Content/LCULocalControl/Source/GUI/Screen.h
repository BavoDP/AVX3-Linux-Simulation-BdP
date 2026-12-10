/// A class to manage a screen in the LCU
///

#pragma once

// Includes
#include "HJHAL/GraphicsDriver.h"

// Defines

// Types

namespace AVX3
{
class Screen
{
public:
    Screen() = default;

    enum class ButtonPress
    {
        None,
        NavUp,
        NavDown,
        Select,
        Escape
    };

    /// Called by the (Local)DisplayManager when the screen is initially invoked
    /// Provided so that derived classes can perform initial setup etc.
    /// Called when the screen is first invoked, but not when navigating back.
    ///
    virtual void EnterFromTop()
    {
    }

    /// Called by the (Local)DisplayManager when the screen is re-entered via backward
    /// navigation. When a screen is entered, the DisplayManager will either call
    /// EnterFromTop() or Reenter(), but not both.
    ///
    virtual void Reenter()
    {
    }

    /// Called by the (Local)DisplayManager when the screen is exited
    ///
    virtual void Exit()
    {
    }

    /// Draw this screen
    virtual void Draw( HamJet::Drivers::GraphicsDriver& graphicsDriver ) = 0;

    /// Handle button presses by this screen
    /// Returns: button press is handled
    ///
    bool HandleButtonPress( ButtonPress press );

protected:
    // Protected so the child class knows how big the screen is and
    // where to put the objects.
    static constexpr uint32_t _ScreenWidth = 320;
    static constexpr uint32_t _ScreenHeight = 240;

    // These xx ButtonYLocations are the screen locations of the horizontal
    // centre of the physical buttons on the LCU. They can be used to assist
    // alignment of drawn screen entities with the physical buttons.
    static constexpr uint16_t _UpButtonYLocation = 80;
    static constexpr uint16_t _DownButtonYLocation = 160;

private:

    /// Handle a NavUp button press
    ///
    virtual bool HandleNavUp()
    {
        // Do nothing in the base implementation
        return false;
    };

    /// Handle a NavDown button press
    ///
    virtual bool HandleNavDown()
    {
        // Do nothing in the base implementation
        return false;
    };

    /// Handle a NavSelect button press
    ///
    virtual bool HandleNavSelect()
    {
        // Do nothing in the base implementation
        return false;
    };

    /// Handle a NavEscape button press
    ///
    virtual bool HandleNavEscape()
    {
        // Do nothing in the base implementation
        return false;
    };
};
}

// Global data

// Macros

// Functions
