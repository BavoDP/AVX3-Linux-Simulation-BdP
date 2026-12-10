/// Manages the Gearbox State Indicators: Drive, Neutral and Backflush for the LCU.
///
/// Consists of three AdjustableIndicators for D, N, B.
///
/// NOTE that for the LCULocalControl the actual 'Update' of the indication considers several factors - incl. things such
/// as the Propulsion-Line Mode.
///

// Includes
#include "LocalGearboxLamp.h"

#include "SystemModelManager.h"
#include "OperatingConditionManager.h"
#include "LocalDemandController.h"

using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;


namespace AVX3
{
    void LocalGearboxLamp::Init( AdjustableIndicator& driveIndicator,
                                 AdjustableIndicator& neutralIndicator,
                                 AdjustableIndicator& backflushIndicator )
    {
        // There is no "button" Availability Indicator on the LCU
        GearboxLamp::Init( driveIndicator,
                           neutralIndicator,
                           backflushIndicator,
                           nullptr );
    }

    void LocalGearboxLamp::Tick()
    {
        if ( OperatingConditionManager::IsOperational() && SystemModelManager::Exists() )
        {
            // Only THIS Propulsion-Line is built and bound so this MUST be for us...
            if ( auto* pparentPropulsionLine = SystemModelManager::Instance().SystemModel().FindPropulsionLine( 0 );
                 pparentPropulsionLine != nullptr )
            {
                auto gearboxFeedback = pparentPropulsionLine->ControlShaftEngagementFeedback().Value( GearboxState::Unknown );
                // The Gearbox Demand will change depending on Mode
                auto mode = pparentPropulsionLine->Mode().Value( PropulsionLineMode::Unknown );

                GearboxState gearboxDemand;
                // As we are part of the Local System, show the Local Demand if the Propulsion-Line
                // is in Local, otherwise just trust the Propulsion-Line Output.
                if ( mode == PropulsionLineMode::Local )
                {
                    gearboxDemand = LocalDemandController::GearboxDemand();
                }
                else
                {
                    // Set the "demand" as what the Gearbox is currently changing to.
                    gearboxDemand = pparentPropulsionLine->PropulsionOutputController()->ShaftEngagementOutput().Value( GearboxState::Unknown );
                }
                UpdateIndication( gearboxFeedback, gearboxDemand );
            }
        }
        else
        {
            // This will turn the Indicators OFF (once any running Lamp Test completes, of course)...
            GearboxLamp::UpdateIndication( GearboxState::Unknown, GearboxState::Unknown );
        }
        // Tick the base class
        GearboxLamp::Tick();
    }

}