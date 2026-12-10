/// Not Participating Screen
///
/// @file   NotParticipatingScreen.cpp
/// @date   10/6/2019
///

// Includes
#include "NotParticipatingScreen.h"

// Defines & Macros
using namespace AVX3;
using namespace HamJet::Drivers;

// Types

// External Functions & Data

// Global data

// Local data

// Constant data

// Local Functions

// Class Implementation

void NotParticipatingScreen::Draw( GraphicsDriver& graphicsDriver )
{
    graphicsDriver.DrawText( Widgets::White, 270, _ScreenHeight / 2 - 50 / 2, TextAnchor::CenterRight, TextFont::Bold49, "HamiltonJet" );
    graphicsDriver.DrawText( Widgets::Blue, 270, _ScreenHeight / 2 + 50 / 2, TextAnchor::CenterRight, TextFont::Bold36, "/AVX" );
}
