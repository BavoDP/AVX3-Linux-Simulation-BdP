/// A base class to manage Menu Screens in the MainScreen area
///
/// @file   Screen.cpp
/// @date   24/01/17
///

// Includes
#include "MenuScreen.h"

// Defines & Macros
using namespace AVX3;

// Types

// External Functions & Data

// Global data

// Local data

// Constant data

// Local Functions

// Class Implementation

void MenuScreen::HandleButtonPress( ButtonPress press )
{
    // Handle the passthrough of a button input
    switch ( press )
    {
    case AVX3::MenuScreen::ButtonPress::None:
        break;
    case AVX3::MenuScreen::ButtonPress::NavUp:
        HandleNavUp();
        break;
    case AVX3::MenuScreen::ButtonPress::Select:
        HandleNavSelect();
        break;
    case AVX3::MenuScreen::ButtonPress::NavDown:
        HandleNavDown();
        break;
    case AVX3::MenuScreen::ButtonPress::Softkey0:
        HandleSoftkey0();
        break;
    case AVX3::MenuScreen::ButtonPress::Softkey1:
        HandleSoftkey1();
        break;
    case AVX3::MenuScreen::ButtonPress::Softkey2:
        HandleSoftkey2();
        break;
    case AVX3::MenuScreen::ButtonPress::Softkey3:
        HandleSoftkey3();
        break;
    case AVX3::MenuScreen::ButtonPress::Softkey4:
        HandleSoftkey4();
        break;
    default:
        break;
    }
}
