/// Managing the view model for Propulsion Line Status Screen
///

// Includes
#include "PropulsionLineStatusViewModel.h"
#include "LCULocalControlModelManager.h"
#include "LCULocalControl.h"
#include "LocalNotificationController.h"
#include "LCULocalControlParameters.h"

#include "AVX3SystemModel/SystemModel.h"

#include "AVX3Types/Types.h"
#include "HJTypes/Utilities.h"

#include "HJDataUtilities/Convert.h"
#include "HamRTime/Utilities/StringHelper.h"
#include "SystemFaultTracker.h"
#include "Utilities.h"

using namespace AVX3;
using HamJet::Models::SystemModels::AVX3::SystemModel;
using HamJet::Models::SystemModels::AVX3::PropulsionLine;
using HamJet::Models::SystemModels::AVX3::PropulsionOutputController;
using namespace HamJet::Types;
using namespace HamJet::Data::Utilities;
using namespace HamJet::RTE::Utilities;


// Local Functions
namespace
{
    // We need special treatment for NotFitted here: "Not Fitted" is too long and isn't too helpful
    // "Direct" is shorter.
    const char* GearboxStateToString( HJTypes::GearboxState value )
    {
        if ( value == HJTypes::GearboxState::NotFitted )
        {
            return "Direct";
        }

        return HJTypes::ToString( value );
    }

    std::optional<HJTypes::GearboxState> GearboxOutput( const PropulsionOutputController& outputController )
    {
        if ( const auto* ppropulsionLine = outputController.Parent();
             ppropulsionLine != nullptr && ppropulsionLine->Gearbox() != nullptr )
        {
            return outputController.PhysicalGearboxOutput().Latched();
        }
        else
        {
            // We know the Gearbox is Not Fitted, so don't check the Source.
            // The Source will say "Not Fitted" too, but this prevents displaying "Lost" when the Source is Non-Functional.
            return HJTypes::GearboxState::NotFitted;
        }
    }
}

// Class Implementation

PropulsionLineStatusViewModel::PropulsionLineStatusViewModel( Widgets::StatusItem& item1,
                                                              Widgets::StatusItem& item2 ) :
    MultiPageScreenViewModel( ( uint32_t )StatusPage::StatusPageCount ),
    _statusItem1( item1 ),
    _statusItem2( item2 ),
    _propulsionLineState( "State", "Control:", "Faults:" ),
    _alarmStatus( "Alarm Status", "Alarms:", "" ),
    _engineDemand( "Engine Demand", "Throttle:", "" ),
    _gearboxDemand( "Gearbox Demand", "Gear:", "" ),
    _jetShaftFeedback( "Jet Shaft Feedback", "Shaft RPM:", "Shaft Brake:" ),
    _jetAxisFeedback( "Waterjet Feedback", "Steering:", "Reverse:" )
{ }


// The Meat
void PropulsionLineStatusViewModel::Update()
{
    SystemModel& systemModel = LCULocalControlModelManager::Instance().SystemModel();

    for ( const auto& iterator : systemModel.PropulsionLines() )
    {
        // Find the propulsion line at our location
        PropulsionLine& propulsionLine = iterator.Item();
        if ( LCULocalControl::Context().Local.Location == propulsionLine.BoundLocation() )
        {
            if ( const auto mode = propulsionLine.Mode().Latched();
                 mode.has_value() )
            {
                // P-Line Mode
                StringHelper::Copy( _propulsionLineState.pSubItemValue1, _propulsionLineState.ItemValueCount,
                                    ( mode.value() == AVX3Types::PropulsionLineMode::ThrottleShutdown ) ?
                                    "F-Idle" :
                                    AVX3Types::ToString( mode.value() ) );
            }
            else
            {
                StringHelper::Copy( _propulsionLineState.pSubItemValue1, _propulsionLineState.ItemValueCount, "Unknown" );
            }

            // Faults
            uint8_t faultCount = SystemFaultTracker::FaultCount();
            if ( faultCount == 0 )
            {
                StringHelper::Copy( _propulsionLineState.pSubItemValue2, _propulsionLineState.ItemValueCount, "None" );
            }
            else
            {
                StringHelper::Format( _propulsionLineState.pSubItemValue2, _propulsionLineState.ItemValueCount, "%u", faultCount );
            }

            // Alarms
            uint8_t alarmCount = LocalNotificationController::ActiveAlarmCount();
            if ( alarmCount == 0 )
            {
                StringHelper::Copy( _alarmStatus.pSubItemValue1, _alarmStatus.ItemValueCount, "None" );
            }
            else
            {
                StringHelper::Format( _alarmStatus.pSubItemValue1, _alarmStatus.ItemValueCount, "%u", alarmCount );
            }

            if ( auto* poutputController = propulsionLine.PropulsionOutputController();
                 poutputController != nullptr )
            {
                // "Engine Demand" can either be a Throttle Output %, or an RPM Demand:
                if ( Utilities::PropulsionIsElectricOnly( LCULocalControlParameters::PropulsionType() ) )
                {
                    // Electric Machine RPM demand
                    _engineDemand = { "Electric Motor Demand", "RPM", "" };
                    if ( const auto output = poutputController->ElectricMachineRPMOutput().Latched();
                         output.has_value() )
                    {
                        StringHelper::Format( _engineDemand.pSubItemValue1, _engineDemand.ItemValueCount, "%d",
                                              Convert::ToInteger<int16_t>( output.value() ) );
                    }
                    else
                    {
                        StringHelper::Copy( _engineDemand.pSubItemValue1, _engineDemand.ItemValueCount, "Lost" );
                    }
                }
                else
                {
                    // Throttle demand
                    _engineDemand = { "Engine Demand", "Throttle:", "" };
                    if ( const auto throttleOutput = poutputController->ThrottleOutput().Latched();
                         throttleOutput.has_value() )
                    {
                        StringHelper::Format( _engineDemand.pSubItemValue1, _engineDemand.ItemValueCount, "%d%%",
                                              Convert::ToInteger<int8_t>( throttleOutput.value() ) );
                    }
                    else
                    {
                        StringHelper::Copy( _engineDemand.pSubItemValue1, _engineDemand.ItemValueCount, "Lost" );
                    }
                }

                bool showJETfighterIcon = false;
                if ( const auto* pffsController = propulsionLine.FFSController();
                     pffsController != nullptr )
                {
                    const auto fifiState = pffsController->State().Value( HJTypes::JETfighterState::Unknown );
                    showJETfighterIcon = HJTypes::Utilities::JETfighterIsActive( fifiState );
                }
                _engineDemand.pSubItem1Icon = showJETfighterIcon ? &ImageData::JETfighterIconMetadata : nullptr;

                // Gearbox demand
                if ( const auto gearboxOutput = GearboxOutput( *poutputController );
                     gearboxOutput.has_value() )
                {
                    const auto value = gearboxOutput.value();
                    if ( ( HJTypes::GearboxState::AutoNeutral == value ) ||
                         ( HJTypes::GearboxState::AutoDrive == value ) )
                    {
                        // NOTE: This is carefully chosen so "Drive" or "Neutral" doesn't move - so this should account for EXACTLY
                        // the width of "Auto-"
                        _gearboxDemand.SubItem1ValueOffsetFromName = StatusItemModelData::DefaultValueOffsetX - 55;
                    }
                    else
                    {
                        _gearboxDemand.SubItem1ValueOffsetFromName = StatusItemModelData::DefaultValueOffsetX;
                    }
                    // NOTE that High-Ratio (Drive-2) will only be applied to 'Drive' - not N or B
                    const bool highRatio = propulsionLine.PropulsionOutputController()->GearboxHighRatioOutput().Equals( HJTypes::Discrete::On );
                    StringHelper::Format( _gearboxDemand.pSubItemValue1, _gearboxDemand.ItemValueCount, "%s%s",
                                          GearboxStateToString( value ), highRatio ? "-2" : "" );
                }
                else
                {
                    StringHelper::Copy( _gearboxDemand.pSubItemValue1, _gearboxDemand.ItemValueCount, "Lost" );
                }
            }

            // Jet Shaft Feedback:
            // Note: ordering is consistent between this, and the LocalDiagnosticMonitor's PCUJetShaftScreenItems and JetShaftSpeedScreenItems
            // If you re-order one, think about re-ordering all.
            if ( const auto rpmFeedback = propulsionLine.IndicationJetShaftSpeedFeedback().Latched();
                 rpmFeedback.has_value() )
            {
                StringHelper::Format( _jetShaftFeedback.pSubItemValue1, _jetAxisFeedback.ItemValueCount, "%d",
                                      Convert::ToInteger<int16_t>( rpmFeedback.value() ) );
            }
            else
            {
                StringHelper::Copy( _jetShaftFeedback.pSubItemValue1, _jetAxisFeedback.ItemValueCount, "Lost" );
            }

            const bool shaftBrakeIsFitted = ( LCULocalControlParameters::ShaftBrakeConfiguration() != HJTypes::ShaftBrakeConfiguration::NotFitted );
            if ( shaftBrakeIsFitted )
            {
                _jetShaftFeedback.pSubItemName2 = "Shaft Brake:";

                if ( const auto shaftBrakeStatus = propulsionLine.ShaftBrakeStatus().Latched();
                     shaftBrakeStatus.has_value() )
                {
                    StringHelper::Copy( _jetShaftFeedback.pSubItemValue2, _jetShaftFeedback.ItemValueCount,
                                        HJTypes::ToString( shaftBrakeStatus.value() ) );
                }
                else
                {
                    StringHelper::Copy( _jetShaftFeedback.pSubItemValue2, _jetShaftFeedback.ItemValueCount, "Lost" );
                }
            }
            else
            {
                _jetShaftFeedback.pSubItemName2 = "";
                _jetShaftFeedback.pSubItemValue2[0] = '\0';
            }

            // Jet Axis Feedback:
            if ( const auto steeringFeedback = propulsionLine.IndicationSteeringFeedback().Latched();
                 steeringFeedback.has_value() )
            {
                // Use 'Convert To String' so we preserve "Not Fitted", "Error", etc.
                // Matters much for Boost Jets...
                Convert::ToString( steeringFeedback.value(), _jetAxisFeedback.pSubItemValue1, _jetAxisFeedback.ItemValueCount );
            }
            else
            {
                StringHelper::Copy( _jetAxisFeedback.pSubItemValue1, _jetAxisFeedback.ItemValueCount, "Lost" );
            }

            if ( const auto reverseFeedback = propulsionLine.IndicationReverseFeedback().Latched();
                 reverseFeedback.has_value() )
            {
                // Use 'Convert To String' so we preserve "Not Fitted", "Error", etc.
                // Matters much for Boost Jets...
                Convert::ToString( reverseFeedback.value(), _jetAxisFeedback.pSubItemValue2, _jetAxisFeedback.ItemValueCount );
            }
            else
            {
                StringHelper::Copy( _jetAxisFeedback.pSubItemValue2, _jetAxisFeedback.ItemValueCount, "Lost" );
            }
        }
    }

    switch ( static_cast<StatusPage>( PageNumber() ) )
    {
    case StatusPage::PLineState:
        PopulateViewItem( _statusItem1, _propulsionLineState );
        PopulateViewItem( _statusItem2, _alarmStatus );
        break;
    case StatusPage::ControlDemand:
        PopulateViewItem( _statusItem1, _engineDemand );
        PopulateViewItem( _statusItem2, _gearboxDemand );
        break;
    case StatusPage::ControlFeedback:
        PopulateViewItem( _statusItem1, _jetShaftFeedback );
        PopulateViewItem( _statusItem2, _jetAxisFeedback );
        break;
    default:
        // Unhandled page
        _DEBUG_ASSERT_( false );
        break;
    }
}
