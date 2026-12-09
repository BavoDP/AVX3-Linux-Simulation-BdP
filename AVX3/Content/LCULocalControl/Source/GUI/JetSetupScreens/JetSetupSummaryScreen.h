/// Class to manage the JetSetup Summary Screen

#pragma once

#include "GUI/ListScreen.h"
#include "JetSetupController.h"

namespace AVX3
{
    class JetSetupSummaryScreen : public ListScreen
    {
    public:
        explicit JetSetupSummaryScreen( const HamJet::Drivers::RGBColour& backgroundColour );

        virtual void EnterFromTop() override;

        /// Draw the ListScreen items
        ///
        virtual void DrawItem( HamJet::Drivers::GraphicsDriver& graphicsDriver, uint32_t itemIndex ) override;


        /// @see ListScreen::ItemCount
        /// Note: It just so happens that steering is first so taking the first half of the enum causes only the steering
        ///       To be drawn - if this becomes untenable we can create a separate JetSetupSteeringOnlySummaryLine enum
        uint32_t ItemCount() const override { return _hasReverse ? JetSetupSummaryLine::NumberOfItems :
                                                                   ( JetSetupSummaryLine::NumberOfItems / 2 ); }

        void SetHasReverse( bool hasReverse ) { _hasReverse = hasReverse; }

    private:
        enum JetSetupSummaryLine
        {
            SteeringTitle = 0,
            SteeringNode0,
            SteeringNode1,
            SteeringDeadbandPlus,
            SteeringDeadbandMinus,
            ReverseTitle,
            ReverseNode0,
            ReverseNode1,
            ReverseDeadbandPlus,
            ReverseDeadbandMinus,
            NumberOfItems
        };

        // Know-able constants for drawing values on screen
        static constexpr uint32_t _ItemsPerScreen = 5;
        static constexpr int32_t _LineItemPixelHeight = 36;
        static constexpr uint32_t _Bold28ToBold20Offset = 7;
        static constexpr uint32_t ColumnSpacing = 65;
        static constexpr uint32_t LowColumnX = 160;
        static constexpr uint32_t MidColumnX = LowColumnX + ColumnSpacing;
        static constexpr uint32_t HighColumnX = MidColumnX + ColumnSpacing;

        bool _hasReverse = false;

        void DrawLowMidHighValues( HamJet::Drivers::GraphicsDriver& graphicsDriver, int32_t lineY, const AVX3::JetSetupController::PositionMeasurement& position );

    };
}
// namespace AVX3