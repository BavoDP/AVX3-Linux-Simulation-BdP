/// A class to manage a screen in the LCU
///

// Includes
#include "GUI/Screen.h"

// Defines & Macros
using namespace AVX3;

// Types

// External Functions & Data

// Global data

// Local data

// Constant data

// Local Functions

// Class Implementation

bool Screen::HandleButtonPress( ButtonPress press )
{
    bool handled = false;
    // Handle the passthrough of a button input
    if ( press == ButtonPress::Select )
    {
        handled = HandleNavSelect();
    }
    else if ( press == ButtonPress::Escape )
    {
        handled = HandleNavEscape();
    }
    else if ( press == ButtonPress::NavUp )
    {
        handled = HandleNavUp();
    }
    else if ( press == ButtonPress::NavDown )
    {
        handled = HandleNavDown();
    }
    else
    {
        // Not a press
    }

    return handled;
}