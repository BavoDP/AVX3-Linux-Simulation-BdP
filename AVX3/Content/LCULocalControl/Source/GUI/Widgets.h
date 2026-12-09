/// Contains Widgets that can be drawn be a Graphics Driver
///
/// PENDING: This may end up splitting in to two: common widgets and LCU specific widgets
///          Current only LCU uses Graphics Driver to draw.
///

#pragma once

// Includes
#include "HJHAL/GraphicsDriver.h"
#include "HamRTime/Utilities/StringHelper.h"
#include "ImageData.h"

namespace AVX3::Widgets
{
    // Local Control Unit colours:
    static constexpr HamJet::Drivers::RGBColour LocalBlue{ 0x4A, 0x7E, 0xBB };

    // Colour values below are the same as in
    // SDUQTGUI\Resources\CustomStyles\Colours.qml

    // Base colours (from Hamilton Jet Logo):
    // (LightBlue has been adjusted to give better white contrast)
    static constexpr HamJet::Drivers::RGBColour White{ 0xFB, 0xFB, 0xFB };
    static constexpr HamJet::Drivers::RGBColour LightBlue{ 0x64, 0x95, 0xED };
    static constexpr HamJet::Drivers::RGBColour Blue{ 0x57, 0xB1, 0xC7 };
    static constexpr HamJet::Drivers::RGBColour DarkBlue{ 0x1C, 0x46, 0x54 };
    static constexpr HamJet::Drivers::RGBColour HJBlue{ 0x00, 0x8E, 0xB3 };

    // Colours chosen to balance against the base colours:
    static constexpr HamJet::Drivers::RGBColour Yellow{ 0xFF, 0xC8, 0x4B };
    static constexpr HamJet::Drivers::RGBColour DarkGrey{ 0x28, 0x28, 0x28 };
    static constexpr HamJet::Drivers::RGBColour MenuBlue{ 0x13, 0x59, 0x69 };
    static constexpr HamJet::Drivers::RGBColour MenuRed{ 0xAA, 0x2B, 0x1A };
    static constexpr HamJet::Drivers::RGBColour MenuDarkBlue{ 0x06, 0x3D, 0x6E };
    static constexpr HamJet::Drivers::RGBColour MenuDarkPurpleBlue{ 0x30, 0x10, 0x6B };

    // Colours from the plastics (see http://hamctl/trac/wiki/GrivoryGv )
    static constexpr HamJet::Drivers::RGBColour Grey{ 0x3D, 0x42, 0x42 };
    static constexpr HamJet::Drivers::RGBColour LightGrey{ 0x76, 0x7A, 0x7D };

    // Custom Colours
    static constexpr HamJet::Drivers::RGBColour GreyedOut{ 0xAA, 0xAA, 0xAA };

    // Standard primary colours:
    static constexpr HamJet::Drivers::RGBColour Black{ 0x00, 0x00, 0x00 };
    static constexpr HamJet::Drivers::RGBColour Red{ 0xB4, 0x00, 0x00 };
    static constexpr HamJet::Drivers::RGBColour Orange{ 0xEE, 0x71, 0x00 };
    static constexpr HamJet::Drivers::RGBColour Green{ 0x00, 0x70, 0x00 };

    // Helper functions for GUI Widgets

    /// Align the centre (X or Y) with the centre of another item.
    /// returns the position.
    ///
    constexpr int32_t Center( int32_t position, int32_t otherLength, int32_t thisLength )
    {
        return ( position + ( otherLength / 2 ) - ( thisLength / 2 ) );
    }

    struct Widget
    {
        Widget()
        {
        }

        virtual void Draw( HamJet::Drivers::GraphicsDriver& graphicsDriver ) const = 0;
    };

    struct Shape : public Widget
    {
        int32_t X;
        int32_t Y;
        const HamJet::Drivers::RGBColour& Colour;

        Shape() = delete;

        Shape( int32_t x, int32_t y, const HamJet::Drivers::RGBColour& colour ) : X( x ), Y( y ), Colour( colour )
        {
        }
    };

    struct Text : public Shape
    {
        HamJet::Drivers::TextAnchor Anchor;
        HamJet::Drivers::TextFont Font;
        const char* pText;

        Text() = delete;

        Text( const HamJet::Drivers::RGBColour& colour, int32_t x, int32_t y,
              HamJet::Drivers::TextAnchor anchor, HamJet::Drivers::TextFont font, const char* ptext ) :
            Shape( x, y, colour ), Anchor( anchor ), Font( font ), pText( ptext )
        {
        }

        void Draw( HamJet::Drivers::GraphicsDriver& graphicsDriver ) const override
        {
            graphicsDriver.DrawText( Colour, X, Y, Anchor, Font, pText,
                                     HamJet::RTE::Utilities::StringHelper::Length( pText, HamJet::Drivers::GraphicsDriver::MaxTextLength ) );
        }
    };

    struct Number : public Shape
    {
        HamJet::Drivers::TextAnchor Anchor;
        HamJet::Drivers::TextFont Font;
        int32_t Value;

        Number() = delete;

        Number( const HamJet::Drivers::RGBColour& colour, int32_t x, int32_t y,
                HamJet::Drivers::TextAnchor anchor, HamJet::Drivers::TextFont font, int32_t value ) :
            Shape( x, y, colour ), Anchor( anchor ), Font( font ), Value( value )
        {
        }

        void Draw( HamJet::Drivers::GraphicsDriver& graphicsDriver ) const override
        {
            graphicsDriver.DrawNumber( Colour, X, Y, Anchor, Font, Value );
        }
    };

    struct Line : public Shape
    {
        int16_t X2;
        int16_t Y2;
        int Width;

        Line() = delete;

        Line( const HamJet::Drivers::RGBColour& colour, int32_t x1, int32_t y1, int32_t x2, int32_t y2, uint32_t lineWidth ) :
            Shape( x1, y1, colour ), X2( x2 ), Y2( y2 ), Width( lineWidth )
        {
        }

        void Draw( HamJet::Drivers::GraphicsDriver& graphicsDriver ) const override
        {
            graphicsDriver.DrawLine( Colour, X, Y, X2, Y2, Width );
        }
    };

    struct Rectangle : public Shape
    {
        int16_t X2;
        int16_t Y2;
        int Radius;

        Rectangle() = delete;

        // Our Graphics Driver implementation does not yet support sharp edge rectangle.
        // Update implementation if there is a need to draw sharp edge rectangle.
        Rectangle( const HamJet::Drivers::RGBColour& colour, int32_t x1, int32_t y1, int32_t x2, int32_t y2, uint32_t radius ) :
            Shape( x1, y1, colour ), X2( x2 ), Y2( y2 ), Radius( radius )
        {
        }

        void Draw( HamJet::Drivers::GraphicsDriver& graphicsDriver ) const override
        {
            graphicsDriver.DrawRectangle( Colour, X, Y, X2, Y2, Radius );
        }
    };

    struct Circle : public Shape
    {
        int Radius;

        Circle() = delete;

        Circle( const HamJet::Drivers::RGBColour& colour, int32_t x, int32_t y, uint32_t radius ) :
            Shape( x, y, colour ), Radius( radius )
        {
        }

        void Draw( HamJet::Drivers::GraphicsDriver& graphicsDriver ) const override
        {
            graphicsDriver.DrawCircle( Colour, X, Y, Radius );
        }
    };

    struct Scrollbar : public Shape
    {
        HamJet::Drivers::RGBColour BackgroundColour;
        uint32_t Width;
        uint32_t Height;
        uint16_t Value;
        uint32_t Size;
        uint16_t Range;

        Scrollbar() = delete;

        Scrollbar( const HamJet::Drivers::RGBColour& sliderColour,
                   const HamJet::Drivers::RGBColour& backgroundColour,
                   int32_t x, int32_t y, uint32_t width, uint32_t height,
                   uint16_t value, uint32_t size, uint16_t range ) :
            Shape( x, y, sliderColour ),
            BackgroundColour( backgroundColour ),
            Width( width ), Height( height ),
            Value( value ), Size( size ), Range( range )
        {
        }

        void Draw( HamJet::Drivers::GraphicsDriver& graphicsDriver ) const override
        {
            graphicsDriver.DrawScrollbar( Colour, BackgroundColour, X, Y, Width, Height, Value, Size, Range );
        }
    };

    struct Toggle : public Shape
    {
        HamJet::Drivers::RGBColour KnobColour;
        HamJet::Drivers::RGBColour BackgroundColour;
        uint32_t Width;
        HamJet::Drivers::TextFont Font;
        bool On;
        const char* pOnLabel;
        const char* pOffLabel;

        Toggle() = delete;

        Toggle( const HamJet::Drivers::RGBColour& textColour,
                const HamJet::Drivers::RGBColour& knobColour,
                const HamJet::Drivers::RGBColour& backgroundColour,
                int32_t x, int32_t y, uint32_t width,
                HamJet::Drivers::TextFont font, bool on,
                const char* ponLabel, const char* poffLabel ) :
            Shape( x, y, textColour ),
            KnobColour( knobColour ),
            BackgroundColour( backgroundColour ),
            Width( width ), Font( font ), On( on ),
            pOnLabel( ponLabel ), pOffLabel( poffLabel )
        {
        }

        void Draw( HamJet::Drivers::GraphicsDriver& graphicsDriver ) const override
        {
            graphicsDriver.DrawToggle( Colour, KnobColour, BackgroundColour,
                                       X, Y, Width, Font, On,
                                       pOnLabel,
                                       HamJet::RTE::Utilities::StringHelper::Length( pOnLabel, HamJet::Drivers::GraphicsDriver::MaxLabelLength ),
                                       pOffLabel,
                                       HamJet::RTE::Utilities::StringHelper::Length( pOffLabel, HamJet::Drivers::GraphicsDriver::MaxLabelLength ) );
        }
    };

    struct StatusItem : public Shape
    {
        Line Separator;
        Text ItemName;
        Text SubItem1Name;
        Text SubItem1Value;
        const ImageData::Metadata* psubItem1Icon;
        Text SubItem2Name;
        Text SubItem2Value;

        static constexpr uint32_t ItemWidth = 220;
        static constexpr uint32_t ItemHeight = 85;
        static constexpr uint32_t SeparatorLineWidth = 1;

        static constexpr uint32_t ItemNameOffsetYFromSeparator = 5;
        static constexpr uint32_t SubItemNameOffsetXFromItemName = 15;
        static constexpr uint32_t SubItemOffsetY = 25;
        static constexpr uint32_t SubItemNameOffsetYFromItemName = 5 + SubItemOffsetY;
        // This needs to leave enough room for "Not Fitted"
        static constexpr uint32_t SubItemValueOffsetXFromSubItemName = 123;

        static constexpr uint32_t IconOffsetXFromRight = 10;
        static constexpr HamJet::Drivers::TextFont _Font = HamJet::Drivers::Bold25;
        static constexpr uint32_t _FontHeight = 25;

        StatusItem() = delete;
        StatusItem( const HamJet::Drivers::RGBColour& colour, int32_t x, int32_t y, const ImageData::Metadata* pitem1Icon=nullptr ) :
            Shape(x, y, colour),
            Separator( LocalBlue, x, y, x + ItemWidth, y, SeparatorLineWidth ),
            ItemName( colour, x, y + ItemNameOffsetYFromSeparator,
                      HamJet::Drivers::TopLeft, _Font, "" ),
            SubItem1Name( colour, x + SubItemNameOffsetXFromItemName, y + SubItemNameOffsetYFromItemName,
                          HamJet::Drivers::TopLeft, _Font, "" ),
            SubItem1Value( colour, SubItem1Name.X + SubItemValueOffsetXFromSubItemName, SubItem1Name.Y,
                           HamJet::Drivers::TopLeft, _Font, "" ),
            psubItem1Icon( pitem1Icon ),
            SubItem2Name( colour, x + SubItemNameOffsetXFromItemName, y + SubItemNameOffsetYFromItemName + _FontHeight,
                          HamJet::Drivers::TopLeft, _Font, "" ),
            SubItem2Value( colour, SubItem2Name.X + SubItemValueOffsetXFromSubItemName, SubItem2Name.Y,
                           HamJet::Drivers::TopLeft, _Font, "" )
        {
        }

        void Draw( HamJet::Drivers::GraphicsDriver& graphicsDriver ) const override
        {
            Separator.Draw( graphicsDriver );
            ItemName.Draw( graphicsDriver );
            SubItem1Name.Draw( graphicsDriver );
            SubItem1Value.Draw( graphicsDriver );
            SubItem2Name.Draw( graphicsDriver );
            SubItem2Value.Draw( graphicsDriver );

            if ( psubItem1Icon != nullptr )
            {
                graphicsDriver.DrawImage( Widgets::White, psubItem1Icon->DriverID(),
                                          // Set offset to the right
                                          SubItem1Name.X + ItemWidth - psubItem1Icon->Width - IconOffsetXFromRight,
                                          // Align to the center of sub item 1
                                          Widgets::Center( SubItem1Name.Y, _FontHeight, psubItem1Icon->Height ),
                                          psubItem1Icon->Width, psubItem1Icon->Height );
            }
        }
    };

    struct MenuIcon : Shape
    {
        Rectangle MenuBoundary;
        Rectangle MenuInnerBackground;
        Line Line1;
        Line Line2;
        Line Line3;

        static constexpr int32_t MenuWidth = 18;
        static constexpr int32_t MenuHeight = 20;

        static constexpr int32_t LineOffsetX = 2;
        static constexpr int32_t LineOffsetY = 5;
        static constexpr int32_t LineLength = 14;

        static constexpr int32_t LineWidth = 1;
        static constexpr int32_t Radius = 3;

        MenuIcon() = delete;
        MenuIcon( int32_t x, int32_t y):
            Shape( x, y, White ),
            MenuBoundary( Colour, x, y, x + MenuWidth, y + MenuHeight, Radius ),
            MenuInnerBackground( Black, MenuBoundary.X + (LineWidth * 2), MenuBoundary.Y + (LineWidth * 2),
                                 MenuBoundary.X2 - (LineWidth * 2), MenuBoundary.Y2 - (LineWidth * 2), Radius ),
            Line1( Colour, x + LineOffsetX, y + LineOffsetY, x + LineOffsetX + LineLength, y + LineOffsetY, LineWidth ),
            Line2( Colour, Line1.X, Line1.Y + LineOffsetY, Line1.X2, Line1.Y + LineOffsetY, LineWidth ),
            Line3( Colour, Line1.X, Line2.Y + LineOffsetY, Line1.X2, Line2.Y + LineOffsetY, LineWidth )
        {
        }

        void Draw( HamJet::Drivers::GraphicsDriver& graphicsDriver ) const override
        {
            MenuBoundary.Draw( graphicsDriver );
            MenuInnerBackground.Draw( graphicsDriver );
            Line1.Draw( graphicsDriver );
            Line2.Draw( graphicsDriver );
            Line3.Draw( graphicsDriver );
        }
    };

    // Box Cursor represents a rectangle drawn around some content.
    //
    // The X, Y members represent the top left of the cursor (@ CursorIndex=0)
    // The Right member represents the X location of the right side of the cursor and
    // the cursor will be drawn with an ItemHeight.
    // Each increment to CursorIndex will bump the cursor _down_ the screen by ItemHeight.
    //
    // This class does not draw the content - it is important that the Draw() method is called _before_
    // the content is drawn, as this implementation uses filled rectangles, which will overwrite
    // previously drawn items.
    //
    struct BoxCursor : Shape
    {
        static constexpr int32_t LineWidth = 2;
        static constexpr int32_t Radius = 3;

        HamJet::Drivers::RGBColour BackgroundColour;
        uint32_t Right;
        uint32_t ItemHeight;
        uint32_t CursorHeight;
        uint32_t CursorIndex;

        BoxCursor() = delete;
        BoxCursor( const HamJet::Drivers::RGBColour& cursorColour,
                   const HamJet::Drivers::RGBColour& backgroundColour,
                   int32_t x, int32_t y, uint32_t right, uint32_t itemHeight ) :
            Shape( x, y, cursorColour ),
            BackgroundColour( backgroundColour ),
            Right( right ),
            ItemHeight( itemHeight ),
            CursorHeight( itemHeight - Radius*2 ),
            CursorIndex ( 0 )
        {
        }

        void Draw( HamJet::Drivers::GraphicsDriver& graphicsDriver ) const override
        {
            // Outer rectangle
            graphicsDriver.DrawRectangle( Colour,
                                          X,
                                          Y + CursorIndex * ItemHeight,
                                          Right,
                                          Y + CursorHeight + CursorIndex * ItemHeight,
                                          Radius );

            // Inner rectangle
            graphicsDriver.DrawRectangle( BackgroundColour,
                                          X + LineWidth,
                                          Y + LineWidth + CursorIndex * ItemHeight,
                                          Right - LineWidth,
                                          Y + CursorHeight - LineWidth + CursorIndex * ItemHeight,
                                          Radius );
        }
    };

    // The base Arrow Indicator
    // Accepts a starting point, width and height of the arrow indicator
    // Child Arrow Indicators must provide Drawing
    // Don't feed it zeroes
    struct ArrowIndicator : public Shape
    {
        static constexpr uint8_t StandardLineWidth = 1;
        static constexpr uint8_t BoldLineWidth = 2;

        ArrowIndicator() = delete;

        ArrowIndicator( const HamJet::Drivers::RGBColour& colour, int32_t startX, int32_t startY,
                        uint16_t width, uint16_t height ) :
            Shape( startX, startY, colour ),
            _HalfWidth( width / 2 ),
            _Width(width),
            _Height(height),
            _animatePending( false )
        {
        }

        void StartAnimation()
        {
            _animatePending = true;
        }

        void DrawWithAnimation( HamJet::Drivers::GraphicsDriver& graphicsDriver )
        {
            Draw( graphicsDriver );

            _animatePending = false;
        }

        // Not modifiable after construction
        protected:

            uint16_t LineWidth() const
            {
                uint16_t lineWidth = _animatePending ? BoldLineWidth : StandardLineWidth;

                return lineWidth;
            }

            const uint16_t _HalfWidth;
            const uint16_t _Width;
            const uint16_t _Height;
            bool _animatePending;
    };

    struct UpIndicator : public ArrowIndicator
    {
        UpIndicator() = delete;

        // Use ArrowIndicator constructor
        using ArrowIndicator::ArrowIndicator;

        void Draw( HamJet::Drivers::GraphicsDriver& graphicsDriver ) const override
        {
            graphicsDriver.DrawLine( Colour, X, Y, X + _Width, Y, LineWidth() );
            graphicsDriver.DrawLine( Colour, X, Y, X + _HalfWidth, Y - _Height, LineWidth() );
            graphicsDriver.DrawLine( Colour, X + _HalfWidth, Y - _Height, X + _Width, Y, LineWidth() );
        }
    };

    struct DownIndicator : public ArrowIndicator
    {
        DownIndicator() = delete;

        // Use ArrowIndicator constructor
        using ArrowIndicator::ArrowIndicator;

        void Draw( HamJet::Drivers::GraphicsDriver& graphicsDriver ) const override
        {
            graphicsDriver.DrawLine( Colour, X, Y, X + _Width, Y, LineWidth() );
            graphicsDriver.DrawLine( Colour, X, Y, X + _HalfWidth, Y + _Height, LineWidth() );
            graphicsDriver.DrawLine( Colour, X + _HalfWidth, Y + _Height, X + _Width, Y, LineWidth() );
        }
    };

    struct LeftIndicator : public ArrowIndicator
    {
        LeftIndicator() = delete;

        // Use ArrowIndicator constructor
        using ArrowIndicator::ArrowIndicator;

        void Draw( HamJet::Drivers::GraphicsDriver& graphicsDriver ) const override
        {
            graphicsDriver.DrawLine( Colour, X, Y, X, Y + _Width, LineWidth() );
            graphicsDriver.DrawLine( Colour, X, Y, X - _Height, Y + _HalfWidth, LineWidth() );
            graphicsDriver.DrawLine( Colour, X - _Height, Y + _HalfWidth, X, Y + _Width, LineWidth() );
        }
    };

    struct RightIndicator : public ArrowIndicator
    {
        RightIndicator() = delete;

        // Use ArrowIndicator constructor
        using ArrowIndicator::ArrowIndicator;

        void Draw( HamJet::Drivers::GraphicsDriver& graphicsDriver ) const override
        {
            graphicsDriver.DrawLine( Colour, X, Y, X, Y + _Width, LineWidth() );
            graphicsDriver.DrawLine( Colour, X, Y, X + _Height, Y + _HalfWidth, LineWidth() );
            graphicsDriver.DrawLine( Colour, X + _Height, Y + _HalfWidth, X, Y + _Width, LineWidth() );
        }
    };

    struct AdjustmentWidget : public Widget
    {
        int8_t Value;

        AdjustmentWidget( ) : Value( 0 )
        {
        }
    };

    struct EnableDisableAdjustor : public AdjustmentWidget, Shape
    {
        static constexpr uint_fast8_t TextBorderXSpacer = 52;
        static constexpr uint_fast8_t TextBorderYSpacer = 19;
        static constexpr uint_fast8_t IconSpacer = 8;

        const char* pEnabledText;
        const char* pDisabledText;
        uint32_t EnabledTextLength;
        uint32_t DisabledTextLength;

        uint16_t UpIconX;
        uint16_t UpIconY;
        uint16_t DownIconX;
        uint16_t DownIconY;

        int32_t TextBorderX1;
        int32_t TextBorderX2;
        uint32_t TextBorderY;
        uint32_t TextBorderHeight;

        Widgets::BoxCursor TextBorder;
        Widgets::UpIndicator UpIcon;
        Widgets::DownIndicator DownIcon;

        EnableDisableAdjustor() = delete;

        // The EnableDisableAdjustor should centre itself around the given X and Y
        EnableDisableAdjustor( int32_t x, int32_t y, const HamJet::Drivers::RGBColour& colour, const HamJet::Drivers::RGBColour& borderColour,
                               const HamJet::Drivers::RGBColour& backgroundColour, uint16_t arrowIndicatorWidth, uint16_t arrowIndicatorHeight ) :
            Shape( x, y, colour ),
            pEnabledText( "Enabled" ),
            pDisabledText( "Disabled" ),
            UpIconX( X - ( arrowIndicatorWidth / 2 ) ),
            UpIconY( ( Y - ( TextBorderYSpacer + IconSpacer ) ) - 2 ),
            DownIconX( UpIconX ),
            DownIconY( Y + ( TextBorderYSpacer + IconSpacer ) ),
            TextBorderX1( X - TextBorderXSpacer ),
            TextBorderX2( X + TextBorderXSpacer ),
            TextBorderY( Y - TextBorderYSpacer ),
            TextBorderHeight( (  TextBorderYSpacer * 2 ) + ( Widgets::BoxCursor::LineWidth * 2 ) ),
            TextBorder( borderColour, backgroundColour, TextBorderX1, TextBorderY, TextBorderX2, TextBorderHeight ),
            UpIcon( colour, UpIconX, UpIconY, arrowIndicatorWidth, arrowIndicatorHeight ),
            DownIcon(colour, DownIconX, DownIconY, arrowIndicatorWidth, arrowIndicatorHeight )
        {
            EnabledTextLength = HamJet::RTE::Utilities::StringHelper::Length( pEnabledText, HamJet::Drivers::GraphicsDriver::MaxTextLength );
            DisabledTextLength = HamJet::RTE::Utilities::StringHelper::Length( pDisabledText, HamJet::Drivers::GraphicsDriver::MaxTextLength );
        }

        void Draw( HamJet::Drivers::GraphicsDriver& graphicsDriver ) const override
        {
            // Draw border rectangle
            TextBorder.Draw( graphicsDriver );

            // Draw Up and down Arrows above and below the text
            UpIcon.Draw( graphicsDriver );
            DownIcon.Draw( graphicsDriver );

            // Pick and choose correct text based on current value
            if ( Value == 0 )
            {
                graphicsDriver.DrawText( Widgets::White, X, Y, HamJet::Drivers::CenterCenter,
                                         HamJet::Drivers::Bold25, pDisabledText, DisabledTextLength );
            }
            else if ( Value == 1 )
            {
                graphicsDriver.DrawText( Widgets::White, X, Y, HamJet::Drivers::CenterCenter,
                                         HamJet::Drivers::Bold25, pEnabledText, EnabledTextLength );
            }
            else
            {
                // PENDING: What to do if value has been mis-set?
            }
        }
    };

    struct AdjustorBar : public AdjustmentWidget
    {
        static constexpr uint_fast8_t StandardLineWidth = 1;
        const HamJet::Drivers::RGBColour& BarColour;
        const HamJet::Drivers::RGBColour& FillColour;
        uint16_t BarWidth;
        uint16_t BarSize;
        uint16_t BarTop;
        uint16_t BarLeft;
        uint16_t BarBottom;
        uint16_t BarRight;
        uint16_t BarCenter;

        AdjustorBar() = delete;

        AdjustorBar( const HamJet::Drivers::RGBColour& fillColour, const HamJet::Drivers::RGBColour& barColour, uint16_t barWidth, uint16_t barSize,
            uint16_t barTop, uint16_t barLeft, uint16_t barBottom, uint16_t barRight, uint16_t barCenter ) :
            BarColour( barColour ),
            FillColour( fillColour ),
            BarWidth( barWidth ),
            BarSize( barSize ),
            BarTop( barTop ),
            BarLeft( barLeft ),
            BarBottom( barBottom ),
            BarRight( barRight ),
            BarCenter( barCenter )
        {
        }

        void Draw( HamJet::Drivers::GraphicsDriver& graphicsDriver ) const override
        {
            // Draw Bar borders, L,T,R and B
            graphicsDriver.DrawLine( BarColour, BarLeft, BarTop, BarLeft, BarBottom, StandardLineWidth );
            graphicsDriver.DrawLine( BarColour, BarLeft, BarTop, BarRight, BarTop, StandardLineWidth );
            graphicsDriver.DrawLine( BarColour, BarRight, BarTop, BarRight, BarBottom, StandardLineWidth );
            graphicsDriver.DrawLine( BarColour, BarLeft, BarBottom, BarRight, BarBottom, StandardLineWidth );
        }
    };

    struct HorizontalBarAdjustor : public AdjustorBar
    {
        Widgets::LeftIndicator LeftIcon;
        Widgets::RightIndicator RightIcon;

        HorizontalBarAdjustor() = delete;

        HorizontalBarAdjustor( const HamJet::Drivers::RGBColour& fillColour, const HamJet::Drivers::RGBColour& barColour,
                               uint16_t arrowIndicatorWidth, uint16_t arrowIndicatorHeight, uint32_t screenWidth,
                               uint32_t screenHeight, uint16_t barWidth, uint16_t barSize, uint16_t indicatorMargin ) :
            AdjustorBar( fillColour, barColour, barWidth, barSize,
            ( ( screenHeight - barWidth ) / 2 ),
            ( ( screenWidth - barSize ) / 2 ),
            ( ( screenHeight + barWidth ) / 2 ),
            ( ( screenWidth + barSize ) / 2 ),
            ( ( ( ( screenWidth + barSize ) / 2 ) + ( ( screenWidth - barSize ) / 2 ) ) / 2 ) ),
            LeftIcon( fillColour, ( BarLeft - indicatorMargin ),
                      ( ( screenHeight - arrowIndicatorWidth ) / 2 ), arrowIndicatorWidth, arrowIndicatorHeight ),
            RightIcon( fillColour, ( BarRight + indicatorMargin ),
                       ( ( screenHeight - arrowIndicatorWidth ) / 2 ), arrowIndicatorWidth, arrowIndicatorHeight )
        {
        }

        void Draw( HamJet::Drivers::GraphicsDriver& graphicsDriver ) const override
        {
            LeftIcon.Draw( graphicsDriver );
            RightIcon.Draw( graphicsDriver );

            // Draw Bar fill
            if ( Value != 0 )
            {
                graphicsDriver.DrawRectangle( FillColour, BarCenter, BarTop,
                                             ( BarCenter - ( ( ( BarSize / 2 ) * Value ) / 100 ) ), BarBottom, StandardLineWidth );
            }

            // Base draw for the bar outlines
            AdjustorBar::Draw( graphicsDriver );

            // Draw Bar centre
            graphicsDriver.DrawLine( BarColour, BarCenter, BarTop, BarCenter, BarBottom, StandardLineWidth );
        }
    };

    struct VerticalBarAdjustor : public AdjustorBar
    {
        Widgets::UpIndicator UpIcon;
        Widgets::DownIndicator DownIcon;

        VerticalBarAdjustor() = delete;

        VerticalBarAdjustor( const HamJet::Drivers::RGBColour& fillColour, const HamJet::Drivers::RGBColour& barColour, uint16_t arrowIndicatorWidth,
            uint16_t arrowIndicatorHeight, uint32_t screenWidth, uint32_t screenHeight, uint16_t barWidth, uint16_t barSize,
            uint16_t indicatorMargin, uint16_t verticalBarTop ) :
            AdjustorBar( fillColour, barColour, barWidth, barSize,
                verticalBarTop,
                ( ( screenWidth - barWidth ) / 2 ),
                ( verticalBarTop + barSize ),
                ( ( screenWidth + barWidth ) / 2 ),
                ( ( ( verticalBarTop + barSize ) + verticalBarTop ) / 2 ) ),
            UpIcon( fillColour, ( ( screenWidth - arrowIndicatorWidth ) / 2 ),
                    ( verticalBarTop - indicatorMargin ), arrowIndicatorWidth, arrowIndicatorHeight ),
            DownIcon( fillColour, ( ( screenWidth - arrowIndicatorWidth ) / 2 ),
                      ( BarBottom + indicatorMargin ), arrowIndicatorWidth, arrowIndicatorHeight )
        {
        }

        void Draw( HamJet::Drivers::GraphicsDriver& graphicsDriver ) const override
        {
            UpIcon.Draw( graphicsDriver );
            DownIcon.Draw( graphicsDriver );

            // Draw Bar fill
            if ( Value != 0 )
            {
                graphicsDriver.DrawRectangle( FillColour, BarLeft, BarCenter, BarRight,
                                              ( BarBottom - ( ( BarSize * Value ) / 100 ) ), StandardLineWidth );
            }

            // Base draw for the bar outlines
            AdjustorBar::Draw( graphicsDriver );

            // Draw Bar centre
            graphicsDriver.DrawLine( BarColour, BarLeft, BarCenter, BarRight, BarCenter, StandardLineWidth );
        }
    };

    struct BipolarVerticalBarAdjustor : public VerticalBarAdjustor
    {
        BipolarVerticalBarAdjustor() = delete;

        BipolarVerticalBarAdjustor( const HamJet::Drivers::RGBColour& fillColour, const HamJet::Drivers::RGBColour& barColour,
            uint16_t arrowIndicatorWidth, uint16_t arrowIndicatorHeight, uint32_t screenWidth, uint32_t screenHeight, uint16_t barWidth,
            uint16_t barSize, uint16_t indicatorMargin, uint16_t verticalBarTop ) :
            VerticalBarAdjustor( fillColour, barColour, arrowIndicatorWidth, arrowIndicatorHeight, screenWidth,
                                 screenHeight, barWidth, barSize, indicatorMargin, verticalBarTop )
        {
        }

        void Draw( HamJet::Drivers::GraphicsDriver& graphicsDriver ) const override
        {
            UpIcon.Draw( graphicsDriver );
            DownIcon.Draw( graphicsDriver );

            // Draw Bar fill
            if ( Value != 0 )
            {
                graphicsDriver.DrawRectangle( FillColour, BarLeft, BarCenter, BarRight,
                                              ( BarCenter - ( ( ( BarSize / 2 ) * Value ) / 100 ) ), StandardLineWidth );
            }

            // Base draw for the bar outlines
            AdjustorBar::Draw( graphicsDriver );

            // Draw Bar centre
            graphicsDriver.DrawLine( BarColour, BarLeft, BarCenter, BarRight, BarCenter, StandardLineWidth );
        }
    };

}
// namespace AVX3::Widgets
