/// Screen for displaying lists of Single String Items on the LCU screen
///
/// @file   SingleStringItemListScreen.h
/// @date   9/07/2019
///

#pragma once

// Includes
#include "ListScreen.h"
#include "HamRTime/Collections/Array.h"
#include "GUI/DiagnosticScreens/LocalDiagnosticsMonitor.h"

namespace AVX3
{
    class SingleStringItemListScreen : public ListScreen
    {
    public:
        SingleStringItemListScreen( const char* ptitle,
                                    bool selectableItems,
                                    const HamJet::Drivers::RGBColour& backgroundColour,
                                    HamJet::RTE::Collections::Array<TextBuffer>& itemBuffer );

        void DrawItem( HamJet::Drivers::GraphicsDriver& graphicsDriver, uint32_t itemIndex ) override;

    protected:
        /// @see ListScreen::ItemCount
        ///
        uint32_t ItemCount() const override { return _itemCount; }

        void Clear() { _itemCount = 0; }

        int32_t AddItem( const char* pitem );

    private:
        static constexpr uint32_t _ItemsPerScreen = 7;

        // buffer to store the displayable list items
        HamJet::RTE::Collections::Array<TextBuffer>& _itemBuffer;
        uint32_t _itemCount;
    };
}