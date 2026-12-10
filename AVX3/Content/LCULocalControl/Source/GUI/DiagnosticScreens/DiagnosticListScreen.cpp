/// Screen for displaying lists of Diagnostic Items on the LCU
///

#include "DiagnosticListScreen.h"
#include "LocalDisplayManager.h"
#include "HamRTime/Utilities/StringHelper.h"

using namespace AVX3;
using namespace HamJet::Drivers;
using namespace HamJet::RTE::Utilities;

DiagnosticListScreen::DiagnosticListScreen( const char* ptitle,
                                            DiagnosticScreenCategory diagnosticScreenCategory,
                                            const RGBColour& backgroundColour ) :
    ListScreen( ptitle, false, _ItemsPerScreen, backgroundColour ),
    _myDiagnosticScreenCategory( diagnosticScreenCategory )
{
    // No extra construction
}

void AVX3::DiagnosticListScreen::DrawItem( GraphicsDriver& graphicsDriver, uint32_t itemIndex )
{
    uint32_t activeItemIndex = _itemOffset + itemIndex;
    if ( activeItemIndex < _activeItems.Count() )
    {
        DiagnosticItemBase& item = _activeItems.Item( activeItemIndex );
        /// Draw Title
        int32_t labelY = ( ListTop + ( itemIndex * _DiagnosticItemPixelHeight ) );
        const char* ptitle = item.TitleText();
        uint32_t titleLength = StringHelper::Length( ptitle );
        graphicsDriver.DrawText( Widgets::White, ListLeft, labelY, TextAnchor::TopLeft, TextFont::Bold20, ptitle, titleLength );

        // Draw Value
        int32_t valueY = ( labelY + _DiagnositicValuePixelHeightSpacer );
        char valueText[GraphicsDriver::MaxTextLength] = "";
        item.ValueText( valueText, NUM_ELEMS( valueText ) );
        uint32_t valueLength = StringHelper::Length( valueText, GraphicsDriver::MaxTextLength );
        graphicsDriver.DrawText( item.IsExpired() ? Widgets::GreyedOut : Widgets::White,
                                 _ValueX, valueY, TextAnchor::TopRight, TextFont::Bold20, valueText, valueLength );

        // Draw Separator
        int32_t separatorY = valueY + 20;
        graphicsDriver.DrawLine( Widgets::GreyedOut, _SeparatorX1, separatorY, _SeparatorX2, separatorY, 1 );
    }
}

void DiagnosticListScreen::EnterFromTop()
{
    DiagnosticsMonitor::SetActiveDiagnosticScreenCategory( static_cast<uint32_t>( _myDiagnosticScreenCategory ) );

    // Copy (references) from the diagnostic category into the active items
    _activeItems.Clear();
    auto* pdiagnostics = DiagnosticsMonitor::RelevantDiagnosticItems( static_cast<uint32_t>( _myDiagnosticScreenCategory ) );
    if ( pdiagnostics != nullptr )
    {

        for ( auto& iterator : *pdiagnostics )
        {
            _activeItems.Add( iterator.Item() );
        }
    }

    ListScreen::EnterFromTop();
}

bool DiagnosticListScreen::HandleNavEscape()
{
    // Make sure the diagnostics stop updating
    DiagnosticsMonitor::SetActiveDiagnosticScreenCategory( static_cast<uint32_t>( DiagnosticScreenCategory::None ) );

    // Pretend like we didn't handle the nav so regular navigation continues
    return false;
}

void DiagnosticListScreen::Populate()
{
    DiagnosticsMonitor::UpdateRelevantDiagnosticItems( static_cast<uint32_t>( _myDiagnosticScreenCategory ) );
}

uint32_t DiagnosticListScreen::ItemCount() const
{
    return _activeItems.Count();
}
