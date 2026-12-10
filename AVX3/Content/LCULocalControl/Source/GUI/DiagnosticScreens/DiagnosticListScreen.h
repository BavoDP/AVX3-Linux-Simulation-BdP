/// Screen for displaying lists of Diagnostic Items on the LCU
///

#pragma once

// Includes
#include "GUI/ListScreen.h"
#include "DiagnosticsMonitor.h"
#include "LocalDiagnosticsMonitor.h"
#include "HamRTime/Collections/Vector.h"

namespace AVX3
{
    class DiagnosticListScreen : public ListScreen
    {
    public:
        DiagnosticListScreen( const char* ptitle,
                              DiagnosticScreenCategory diagnosticScreenCategory,
                              const HamJet::Drivers::RGBColour& backgroundColour );

        void DrawItem( HamJet::Drivers::GraphicsDriver& graphicsDriver, uint32_t itemIndex ) override;

        /// @see Screen::EnterFromTop()
        ///
        virtual void EnterFromTop();

        /// @see Screen::HandleNavEscape()
        ///
        bool HandleNavEscape() override;

        /// Populate the ListScreen items
        ///
        virtual void Populate();

    protected:
        /// @see ListScreen::ItemCount
        ///
        uint32_t ItemCount() const override;

    private:
        // Know-able constants for drawing values on screen
        static constexpr uint32_t _ItemsPerScreen = 4;
        static constexpr int32_t _DiagnosticItemPixelHeight = 42;
        static constexpr int32_t _DiagnositicValuePixelHeightSpacer = 20;

        static constexpr int32_t _SeparatorX1 = ListLeft;
        static constexpr int32_t _SeparatorX2 = ( Screen::_ScreenWidth - ListLeft );
        static constexpr int32_t _ValueX = ( Screen::_ScreenWidth - ListLeft );

        // Item buffer required for specifically typed item storage
        DiagnosticsMonitor::DiagnosticItems _activeItems;

    protected:
        DiagnosticScreenCategory _myDiagnosticScreenCategory;
    };
}