//
// Class to manage the JetSetup Axis Screen

#include "JetSetupAxisScreen.h"
#include "JetSetupController.h"
#include "LCUJetSetupController.h"
#include "LocalDisplayManager.h"
#include "LocalAvailabilityManager.h"
#include "HJDataUtilities/DataHelpers.h"
#include "Context.h"
#include "HamRTime/Diagnostics/Trace.h"

using namespace AVX3;
using namespace HamJet::Drivers;
using namespace HamJet::RTE::Utilities;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::RTE::Diagnostics;

JetSetupAxisScreen::JetSetupAxisScreen( const RGBColour& backgroundColour, JetAxis axis ) :
    ListScreen( axis == JetAxis::Reverse ? "Reverse Setup" : "Steering Setup", true, _ItemsPerScreen, backgroundColour ),
    _axis( axis )

{
    // No extra construction
}

void JetSetupAxisScreen::EnterFromTop()
{
    if ( !LocalAvailabilityManager::RequestingLocal() )
    {
        LocalAvailabilityManager::RequestLocalConfirmation();
    }

    JetSetupController::SetStage( Context::PropulsionLineLocation(), _axis );

    LCUJetSetupController::EnterSetup();
}

void JetSetupAxisScreen::Exit()
{
    LCUJetSetupController::Exit();
}

void JetSetupAxisScreen::Populate()
{
    // We don't have anything to populate! ... we're just here so we can tick the JetSetupController
    LCUJetSetupController::Tick();
}

void DrawValue( GraphicsDriver& graphicsDriver, const RGBColour& colour, int32_t x, int32_t y, TextAnchor anchor, TextFont font, float value )
{
    if ( isfinite( value ) )
    {
        ListScreen::TextBuffer buffer;
        auto bufferLength = StringHelper::Format( buffer.Text, buffer.Size, "%0.1f%%", value );

        graphicsDriver.DrawText( colour, x, y, anchor, font, buffer.Text, bufferLength );
    }
    else
    {
        graphicsDriver.DrawText( colour, x, y, anchor, font, "-" );
    }
}

void JetSetupAxisScreen::DrawItem( GraphicsDriver& graphicsDriver, uint32_t itemIndex )
{
    int32_t lineY = ( ListTop + ( itemIndex * ItemPixelHeight ) );

    switch ( _itemOffset + itemIndex )
    {
    case Operation:
            if ( JetSetupController::State() == JetSetupController::JetSetupStageState::Ready )
            {
                graphicsDriver.DrawText( Widgets::White, ListLeft, lineY - _Bold28YOffset, TextAnchor::TopLeft, TextFont::Bold28, "Start" );
            }
            else if ( JetSetupController::State() == JetSetupController::JetSetupStageState::Finish )
            {
                graphicsDriver.DrawText( Widgets::White, ListLeft, lineY - _Bold28YOffset, TextAnchor::TopLeft, TextFont::Bold28, "Exit" );
            }
            else
            {
                graphicsDriver.DrawText( Widgets::White, ListLeft, lineY - _Bold28YOffset, TextAnchor::TopLeft, TextFont::Bold28, "Cancel" );
            }
            break;

        case Progress:
            switch ( JetSetupController::State() )
            {
                case JetSetupController::JetSetupStageState::EnteringSetup:
                    graphicsDriver.DrawText( Widgets::White, ListLeft, lineY, TextAnchor::TopLeft, TextFont::Bold20, "Entering Setup..." );
                    break;
                case JetSetupController::JetSetupStageState::RequestDrive:
                    graphicsDriver.DrawText( Widgets::White, ListLeft, lineY, TextAnchor::TopLeft, TextFont::Bold20, "Requesting Drive..." );
                    break;
                case JetSetupController::JetSetupStageState::MeasuringIDeadband:
                    graphicsDriver.DrawText( Widgets::White, ListLeft, lineY, TextAnchor::TopLeft, TextFont::Bold20, "Setting up Solenoids..." );
                    break;
                case JetSetupController::JetSetupStageState::MeasuringEndStops:
                    graphicsDriver.DrawText( Widgets::White, ListLeft, lineY, TextAnchor::TopLeft, TextFont::Bold20, "Finding End Stops..." );
                    break;
                case JetSetupController::JetSetupStageState::Finish:
                    if ( JetSetupController::Result() == JetSetupResult::Succeed )
                    {
                        graphicsDriver.DrawText( Widgets::White, ListLeft, lineY, TextAnchor::TopLeft, TextFont::Bold20, "JET SETUP SUCCEEDED" );
                    }
                    else
                    {
                        graphicsDriver.DrawText( Widgets::White, ListLeft, lineY, TextAnchor::TopLeft, TextFont::Bold20, "JET SETUP FAILED" );
                    }
                    break;
                case JetSetupController::JetSetupStageState::Ready:
                    // Nothing to draw
                    break;
            }
            break;

        case Failure:
            switch ( JetSetupController::State() )
            {
            case JetSetupController::JetSetupStageState::Finish:
                if ( JetSetupController::Result() != JetSetupResult::Succeed )
                {
                    const char* pfailureString = ToString( JetSetupController::Result() );
                    graphicsDriver.DrawText( Widgets::White, ListLeft, lineY, TextAnchor::TopLeft, TextFont::Bold20, pfailureString,
                        StringHelper::Length( pfailureString ) );
                }
                else
                {
                    // Empty Line
                    graphicsDriver.DrawText( Widgets::White, ListLeft, lineY, TextAnchor::TopLeft, TextFont::Bold20, "-" );
                }
                break;
            default:
                // Empty Line
                graphicsDriver.DrawText( Widgets::White, ListLeft, lineY, TextAnchor::TopLeft, TextFont::Bold20, "-" );
                break;
            }
            break;

        case Node0:
            graphicsDriver.DrawText( Widgets::White, ListLeft, lineY, TextAnchor::TopLeft, TextFont::Bold20, "Node 0" );
            DrawValue( graphicsDriver, Widgets::White, _ColumnX, lineY, TextAnchor::TopCenter, TextFont::Bold20,
                       JetSetupController::PositionFeedback0() );
            break;
        case Node1:
            graphicsDriver.DrawText( Widgets::White, ListLeft, lineY, TextAnchor::TopLeft, TextFont::Bold20, "Node 1" );
            DrawValue( graphicsDriver, Widgets::White, _ColumnX, lineY, TextAnchor::TopCenter, TextFont::Bold20,
                       JetSetupController::PositionFeedback1() );
            break;
    }
}

bool JetSetupAxisScreen::HandleNavSelect()
{
    // If the One and only item is selected
    if ( SelectedItemIndex() == 0 )
    {
        if ( JetSetupController::State() == JetSetupController::JetSetupStageState::Finish )
        {
            LocalDisplayManager::PopBackgroundScreen();
        }
        else if ( JetSetupController::State() == JetSetupController::JetSetupStageState::Ready )
        {
            JetSetupController::StartJetSetup();
        }
        else
        {
            JetSetupController::CancelJetSetup();
        }
    }

    return true;
 }

bool JetSetupAxisScreen::HandleNavEscape()
{
    // Cancel any setup in progress
    if ( JetSetupController::State() != JetSetupController::JetSetupStageState::Ready )
    {
        JetSetupController::CancelJetSetup();
    }

    // Pretend like we didn't handle the button press so the navigation carries on
    return false;
}
