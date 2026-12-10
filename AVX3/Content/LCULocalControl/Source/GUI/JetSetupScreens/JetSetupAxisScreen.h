/// Class to manage the JetSetup Axis Screen

#pragma once

#include "GUI/ListScreen.h"
#include "GUI/Widgets.h"
#include "HJTypes/Types.h"

namespace AVX3
{
    class JetSetupAxisScreen : public ListScreen
    {
    public:
        explicit JetSetupAxisScreen( const HamJet::Drivers::RGBColour& backgroundColour, HamJet::Types::HJTypes::JetAxis axis );

        virtual void EnterFromTop() override;

        virtual void Exit() override;

        virtual void Populate() override;

        /// Draw the ListScreen items
        ///
        virtual void DrawItem( HamJet::Drivers::GraphicsDriver& graphicsDriver, uint32_t itemIndex ) override;

        /// @see ListScreen::ItemCount
        ///
        uint32_t ItemCount() const override { return JetSetupAxisLine::NumberOfItems; }

        /// Handle a NavSelect button press, this should start/stop the Setup procedure as required
        ///
        virtual bool HandleNavSelect() override;

        /// @see Screen::HandleNavUp()
        /// Consume Nav button presses - no navigation
        ///
        bool HandleNavUp() override { return true; }

        /// @see Screen::HandleNavDown()
        /// Consume Nav button presses - no navigation
        ///
        bool HandleNavDown() override { return true; }

        /// Handle a NavEscape button press
        /// Cancels the Setup procedure if it is in progress, and then navs to previous screen
        ///
        bool HandleNavEscape() override;

    private:
        enum JetSetupAxisLine
        {
            Operation = 0,
            Progress,
            Failure,
            Node0,
            Node1,
            NumberOfItems
        };

        // Know-able constants for drawing values on screen
        static constexpr uint32_t _ItemsPerScreen = 5;
        static constexpr uint32_t _ColumnX = 230;
        static constexpr uint32_t _Bold28YOffset = 2;

        const HamJet::Types::HJTypes::JetAxis _axis;
    };
}