/// A class to manage a MultiPageScreen in the LCU
///
/// @file   MultiPageScreen.h
/// @date   29/01/2019
///

#ifndef __MULTIPAGESCREEN_H__
#define __MULTIPAGESCREEN_H__

// Includes
#include "HJHAL/GraphicsDriver.h"
#include "GUI/Widgets.h"
#include "GUI/MainScreen.h"

// Defines

// Types

namespace AVX3
{
class MultiPageScreen : public MainScreen
{
public:
    MultiPageScreen() = delete;
    MultiPageScreen( const char* titleLine1, const char* titleLine2, uint32_t pages );

    /// Draw this MultiPageScreen
    void Draw( HamJet::Drivers::GraphicsDriver& graphicsDriver ) override;

protected:

    // Child class needs to update the scollbar value for showing multiple pages.
    Widgets::Scrollbar _scrollbar;

private:
    static constexpr uint32_t _ScrollbarOffsetX = 2;
    static constexpr uint32_t _ScrollbarOffsetY = 20;
    static constexpr uint32_t _ScrollbarWidth = 30;

};
} // namespace AVX3

// Global data

// Macros

// Functions

#endif // __MULTIPAGESCREEN_H__
