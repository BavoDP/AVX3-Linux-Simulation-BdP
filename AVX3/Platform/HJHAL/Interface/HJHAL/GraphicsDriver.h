/// Base class definition for Graphics Driver.
///
/// @file   GraphicsDriver.h
/// @date   10/1/2019
///
#pragma once

// Includes
#include <stdint.h>
#include <string.h>

#include "HamRTime/ErrorNo.h"

// Defines

// Types

namespace HamJet {
namespace Drivers
{

    struct RGBColour
    {
        RGBColour() = delete;

        // @param red RED 0x00 to 0xFF
        // @param green GREEN 0x00 to 0xFF
        // @param blue BLUE 0x00 to 0xFF
        constexpr RGBColour( uint8_t red, uint8_t green, uint8_t blue ) :
            Red( red ), Green( green ), Blue( blue )
        {};

        bool operator==( const RGBColour& rhs ) const
        {
            return ( (this->Red == rhs.Red ) &&
                     ( this->Green == rhs.Green ) &&
                     ( this->Blue == rhs.Blue ) );
        }

        bool operator!=( const RGBColour& rhs ) const
        {
            return !(*this == rhs);
        }

        uint8_t Red, Green, Blue;
    };

    enum TextFont
    {
        // The naming here corresponds to the font height in pixels
        Normal8 = 16,
        Normal13 = 20,
        Normal16 = 19,
        Normal17 = 21,
        Normal20 = 22,
        Normal22 = 23,
        Normal29 = 24,
        Normal38 = 25,
        Bold16 = 26,
        Bold20 = 27,
        Bold25 = 28,
        Bold28 = 29,
        Bold36 = 30,
        Bold49 = 31,
        Bold63 = 32,
        // PENDING: this is a bit of a cheat in that the values used here are FT810 specific
        // If we ever implement a different version of this driver, we will probably need to
        // implement translation tables and/or round a font height parameter to the nearest
        // supported font size
    };

    enum TextAnchor
    {
        // Specifies, for Text and Number, the location of the specified (x,y) coordinate in relation
        // to the rendered text. The first word relates to the vertical orientation and the 2nd, the horizontal.
        TopLeft,
        TopCenter,
        TopRight,
        CenterLeft,
        CenterCenter,
        CenterRight,
        // Not supported:
        //    BottomLeft,
        //    BottomCenter,
        //    BottomRight,
    };

    /// Generic graphics driver interface. The actual implementation is made
    /// available elsewhere.
    ///
    class GraphicsDriver
    {
    public:
        /// Maximum permissible lengths of strings passed into this API
        static constexpr uint32_t MaxTextLength = 80;
        static constexpr uint32_t MaxLabelLength = 20;

        /// Initialises the status
        GraphicsDriver() { }

        /// Init() should be called repeatedly, until Status() does not return ErrorNotInitialised
        ///
        virtual ErrorNo Init() = 0;

        /// The high level status of this driver. Used to report initialization and run-time
        /// errors.
        ///
        virtual ErrorNo Status() const
        {
            return ErrorNo::ErrorUnknown;
        }

        /// BeginUpdate() and EndUpdate() bracket the DrawXxx calls.
        /// BeginUpdate() will clear the screen buffer and setup the driver to buffer DrawXxx() calls.
        /// EndUpdate() will commit the draw operations to the screen. No screen activity will be visible
        /// until EndUpdate() is called.
        ///
        virtual bool BeginUpdate() = 0;
        virtual bool EndUpdate() = 0;

        /// In this API, all x, y, width, radius, size etc are specified in pixels.
        /// The exception is DrawScrollbar, where range specifies the maximum value, and value must be 0..range
        ///
        virtual void DrawText( const RGBColour& colour, int32_t x, int32_t y, TextAnchor anchor, TextFont font,
                               const char* ptext, uint32_t textLength ) = 0;
        virtual void DrawNumber( const RGBColour& colour, int32_t x, int32_t y, TextAnchor anchor, TextFont font, int32_t number ) = 0;
        virtual void DrawLine( const RGBColour& colour, int32_t x1, int32_t y1, int32_t x2, int32_t y2, uint32_t lineWidth ) = 0;
        virtual void DrawRectangle( const RGBColour& colour, int32_t x1, int32_t y1, int32_t x2, int32_t y2, uint32_t radius ) = 0;
        virtual void DrawRectangleWH( const RGBColour& colour, int32_t x1, int32_t y1, uint32_t width, uint32_t height, uint32_t radius )
        {
            DrawRectangle( colour, x1, y1, x1 + width, y1 + height, radius );
        }
        virtual void DrawCircle( const RGBColour& colour, int32_t x, int32_t y, uint32_t radius ) = 0;
        virtual void DrawScrollbar( const RGBColour& sliderColour, const RGBColour& backgroundColour, int32_t x, int32_t y,
                                    uint32_t width, uint32_t height, uint16_t value, uint32_t size, uint16_t range ) = 0;
        virtual void DrawToggle( const RGBColour& textColour, const RGBColour& knobColour, const RGBColour& backgroundColour, int32_t x, int32_t y,
                                 uint32_t width, TextFont font, bool on, const char* ponLabel, uint32_t onLabelLength,
                                 const char* poffLabel, uint32_t offLabelLength ) = 0;

        template<int N>
        void DrawText( const RGBColour& colour, int32_t x, int32_t y, TextAnchor anchor, TextFont font, const char (&text)[N] )
        {
            DrawText( colour, x, y, anchor, font, text, N-1 );
        }

        template<int N, int M>
        void DrawToggle( const RGBColour& textColour, const RGBColour& knobColour, const RGBColour& backgroundColour, int32_t x, int32_t y,
                         uint32_t width, TextFont font, bool on, const char (&onLabel)[N], const char (&offLabel)[M] )
        {
            DrawToggle( textColour, knobColour, backgroundColour, x, y, width, font, on, onLabel, N-1, offLabel, M-1 );
        }

        /// Load image data and correspond it to a unique ID, defined by the Application.
        /// The actual meaning of an image IDs and how images are stored and retrieved is implementation specific.
        ///
        virtual void LoadImage( uint_fast8_t id, const uint8_t* pdata, uint32_t ndata ) = 0;

        /// Width and Height must be the native resolution of the data.
        ///
        virtual void DrawImage( const RGBColour& colour, uint_fast8_t id, int32_t x, int32_t y, uint16_t width, uint16_t height ) = 0;

    };

}
}
