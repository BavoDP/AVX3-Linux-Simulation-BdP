/// Class to manage the Lamp Test Screen

#pragma once

#include "LampTester.h"
#include "GUI/SingleStringItemListScreen.h"
#include "GUI/Widgets.h"
#include "HJTypes/Types.h"
#include "AVX3Types/Types.h"


namespace AVX3
{
    // There should be only one item in the LastTestScreen List
    static constexpr uint8_t LampTestScreenCapacity = 1;

    class LampTestScreen : public SingleStringItemListScreen
    {
    public:
        explicit LampTestScreen( const HamJet::Drivers::RGBColour& backgroundColour );

        /// Draw this screen
        ///
        void Draw( HamJet::Drivers::GraphicsDriver& graphicsDriver ) override;

        /// Populate the ListScreen items
        ///
        void Populate() override;

        /// Handle a NavSelect button press, this should start/stop the Lamp Test as required
        ///
        virtual bool HandleNavSelect() override;

        /// Handle a NavUp button press, this should increment the test duration
        ///
        bool HandleNavUp() override;

        /// Handle a NavDown button press, this should decrement the test duration
        ///
        bool HandleNavDown() override;

        /// Handle a NavEscape button press
        /// Cancels the Lamp Test if it is in progress, and then navs up
        ///
        bool HandleNavEscape() override;

    private:
        /// Draws the text version of the Remaining Duration in seconds
        ///
        void DrawRemainingDurationText( HamJet::Drivers::GraphicsDriver& graphicsDriver );

        /// Draws the relevant version of the arrow indicators
        ///
        void DrawRelevantDurationAdjustmentIndicators( HamJet::Drivers::GraphicsDriver& graphicsDriver );

        // Constants for drawing the indicators and text
        static constexpr int32_t _StartDrawX = 180;
        static constexpr int32_t _StartDrawY = 150;
        // The X margins set the gap between the indicators and the text
        static constexpr uint16_t _MarginX = 56;
        // The Y margin sets the vertical gap between the indicators
        static constexpr uint16_t _MarginY = 6;

        static constexpr uint16_t _IndicatorHeight = 18;
        static constexpr uint16_t _IndicatorWidth = 24;

        static constexpr int32_t _InitialX = _StartDrawX - _MarginX - _IndicatorWidth;
        static constexpr int32_t _InitialY = _StartDrawY - _MarginY;
        static constexpr int32_t _InitialYInverted = _StartDrawY + _MarginY;

        static constexpr uint8_t _StandardLineWidth = 1;
        static constexpr uint8_t _BoldLineWidth = 2;

        static constexpr uint8_t _DurationTextBufferSize = 8;
        char _remainingDurationTextBuffer[_DurationTextBufferSize];

        char _title[MaxTitleSize];

        Widgets::UpIndicator _adjustableUpIndicator;
        Widgets::DownIndicator _adjustableDownIndicator;
        Widgets::UpIndicator _nonAdjustableUpIndicator;
        Widgets::DownIndicator _nonAdjustableDownIndicator;

        // item buffer passed into the ListScreen base class for its storage
        HamJet::RTE::Collections::FixedSizeArray<TextBuffer, LampTestScreenCapacity> _itemBuffer;

        LampTester::Duration _testDuration;
    };
}