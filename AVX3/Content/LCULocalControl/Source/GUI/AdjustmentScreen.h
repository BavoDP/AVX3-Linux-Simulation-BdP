/// A class to manage an adjustments screen in the LCU
///

#pragma once

// Includes
#include "HJHAL/GraphicsDriver.h"
#include "Screen.h"
#include "Widgets.h"
#include "SettingsModel.h"

// Defines

// Types

namespace AVX3
{

    class AdjustmentScreen : public Screen
    {
    public:

        explicit AdjustmentScreen( const HamJet::Drivers::RGBColour& backgroundColour );

        /// Configure this screen for the passed in adjustment
        ///
        void Configure( AVX3::SettingsModel::BaseAdjustment* padjustment );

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

        AVX3::Widgets::AdjustmentWidget* GetWidgetViewDependent( AVX3::SettingsModel::AdjustmentViewType viewType );

        static constexpr uint8_t _StandardLineWidth = 1;
        static constexpr uint8_t _Margin = 3;

        static constexpr uint16_t _IndicatorHeight = 18;
        static constexpr uint16_t _IndicatorWidth = 20;
        static constexpr uint16_t _IndicatorMargin = 6;
        static constexpr uint16_t _IndicatorX = 30;

        static constexpr uint16_t _VerticalBarSize = 120;
        static constexpr uint16_t _HorizontalBarSize = 150;
        static constexpr uint16_t _BarWidth = 24;

        static constexpr uint16_t _VerticalBarTop = 70;

        static constexpr uint16_t _CentreX = ( Screen::_ScreenWidth / 2 );
        static constexpr uint16_t _CentreY = ( Screen::_ScreenHeight / 2 );

        AVX3::SettingsModel::BaseAdjustment* _padjustment;

        Widgets::Rectangle _background;
        Widgets::Text _title;

        // Up/Down indicator/text are drawn on the left of the screen adjacent to the up/down keys
        Widgets::UpIndicator _upIndicator;
        Widgets::DownIndicator _downIndicator;
        Widgets::Text _textUp;
        Widgets::Text _textDown;

        // Adjustor Widgets
        Widgets::HorizontalBarAdjustor _horizontalBar;
        Widgets::VerticalBarAdjustor _verticalBar;
        Widgets::BipolarVerticalBarAdjustor _bipolarVerticalBar;
        Widgets::EnableDisableAdjustor _enableDisable;
    };

}

// Global data

// Macros

// Functions
