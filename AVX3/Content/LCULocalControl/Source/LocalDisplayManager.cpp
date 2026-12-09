/// Manages the GUI display for the LCU LCD Screen
///

// Includes
#include "LocalDisplayManager.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "OperatingConditionManager.h"

#include "GUI/ImageData.h"
#include "GUI/MenuHelpers/MenuItemViewModel.h"
#include "GUI/MenuHelpers/TabItemViewModel.h"
#include "GUI/MenuHelpers/MenuScreen.h"
#include "GUI/ActiveAlarmListScreen.h"
#include "GUI/FaultScreens/ActiveFaultListScreen.h"
#include "GUI/FaultScreens/UnitFaultListScreen.h"
#include "GUI/FaultScreens/NodeFaultListScreen.h"
#include "GUI/SystemScreens/LampTestScreen.h"
#include "GUI/JetSetupScreens/JetSetupSummaryScreen.h"
#include "GUI/JetSetupScreens/JetSetupAxisScreen.h"
#include "LCULocalControlModelManager.h"
#include "LocalNotificationManager.h"
#include "LocalAvailabilityManager.h"
#include "Context.h"
#include "SettingsModel.h"
#include "IlluminationManager.h"
#include "LCULocalControlParameters.h"
#include "GUI/DiagnosticScreens/LocalDiagnosticsMonitor.h"
#include "GUI/DiagnosticScreens/DiagnosticListScreen.h"

#include "HJTypes/Utilities.h"
#include "HJDataUtilities/String.h"

using namespace AVX3;
using namespace HamJet::Types;
using namespace AVX3::SettingsModel;
using namespace HamJet::RTE::Utilities;
using namespace HamJet::RTE::Collections;

// Local data
namespace
{
    Adjustment<HJTypes::PercentageShortBipolar> minimumThrottleOutput( "Minimum Throttle",
                                                                       "Inc", "Dec",
                                                                       AVX3Types::AdjustmentItemID::MinimumThrottleOutput,
                                                                       AVX3Types::AdjustmentsRecordID::None,
                                                                       false,
                                                                       SettingsModel::SubType::Vertical );

    Adjustment<HJTypes::PercentageShortBipolar> maximumThrottleOutput( "Maximum Throttle",
                                                                       "Inc", "Dec",
                                                                       AVX3Types::AdjustmentItemID::MaximumThrottleOutput,
                                                                       AVX3Types::AdjustmentsRecordID::None,
                                                                       false,
                                                                       SettingsModel::SubType::Vertical );

    Adjustment<HJTypes::PercentageShortBipolar> steeringOpenLoopCurrent( "Steering Current",
                                                                         "Inc", "Dec",
                                                                         AVX3Types::AdjustmentItemID::SteeringOpenLoopCurrent,
                                                                         AVX3Types::AdjustmentsRecordID::None,
                                                                         false,
                                                                         SettingsModel::SubType::Vertical );

    Adjustment<HJTypes::PercentageShortBipolar> steeringOpenLoopPulseTime( "Steering Pulse Time",
                                                                           "Inc", "Dec",
                                                                           AVX3Types::AdjustmentItemID::SteeringOpenLoopPulseTime,
                                                                           AVX3Types::AdjustmentsRecordID::None,
                                                                           false,
                                                                           SettingsModel::SubType::Vertical );

    Adjustment<HJTypes::PercentageShortBipolar> reverseOpenLoopCurrent( "Reverse Current",
                                                                        "Inc", "Dec",
                                                                        AVX3Types::AdjustmentItemID::ReverseOpenLoopCurrent,
                                                                        AVX3Types::AdjustmentsRecordID::None,
                                                                        false,
                                                                        SettingsModel::SubType::Vertical );

    Adjustment<HJTypes::PercentageShortBipolar> reverseOpenLoopPulseTime( "Reverse Pulse Time",
                                                                          "Inc", "Dec",
                                                                          AVX3Types::AdjustmentItemID::ReverseOpenLoopPulseTime,
                                                                          AVX3Types::AdjustmentsRecordID::None,
                                                                          false,
                                                                          SettingsModel::SubType::Vertical );

    Adjustment<bool> forceOpenLoopBackup( "Open Loop Backup",
                                          "On", "Off",
                                          AVX3Types::AdjustmentItemID::ForceOpenLoopBackup,
                                          AVX3Types::AdjustmentsRecordID::None,
                                          false,
                                          SettingsModel::SubType::Default );

    MenuItemViewModel forceOpenLoopBackupItem{ forceOpenLoopBackup };
    MenuItemViewModel steeringOpenLoopCurrentItem{ steeringOpenLoopCurrent };
    MenuItemViewModel steeringOpenLoopPulseTimeItem{ steeringOpenLoopPulseTime };
    MenuItemViewModel reverseOpenLoopCurrentItem{ reverseOpenLoopCurrent };
    MenuItemViewModel reverseOpenLoopPulseTimeItem{ reverseOpenLoopPulseTime };
    // We will populate this on Binding...
    // "Not Fitted" / Not Applicable Adjustments are left out of the Vector at Binding time (dependent on the Jet Role)
    ReferenceVector<MenuItemViewModel, 5> openLoopAdjustmentsMenu;

    JetSetupSummaryScreen jetSetupSummaryScreen( Widgets::HJBlue );
    JetSetupAxisScreen jetSetupSteeringScreen( Widgets::HJBlue, HJTypes::JetAxis::Steering );
    JetSetupAxisScreen jetSetupReverseScreen( Widgets::HJBlue, HJTypes::JetAxis::Reverse );

    MenuItemViewModel jetSetupSummaryMenu{ "Summary", jetSetupSummaryScreen };
    MenuItemViewModel steeringNozzleMenu{ "Steering Nozzle", jetSetupSteeringScreen };
    MenuItemViewModel reverseDuctMenu{ "Reverse Duct", jetSetupReverseScreen };
    // We will populate this on Binding...
    ReferenceVector<MenuItemViewModel, 3> jetSetupMenu;

    MenuItemViewModel engineAdjustmentsMenu[] =
    {
        { minimumThrottleOutput },
        { maximumThrottleOutput },
    };

    MenuItemViewModel engineSettingsMenu{ "Engine Settings", engineAdjustmentsMenu };
    MenuItemViewModel openLoopSetupMenu{ "Open Loop Setup", openLoopAdjustmentsMenu };
    MenuItemViewModel jetSetupItemsMenu{ "Jet Setup", jetSetupMenu };
    // We will populate this on Binding...
    ReferenceVector<MenuItemViewModel, 3> adjustmentsMenu;

    LampTestScreen lampTestScreen( Widgets::LightBlue );

    MenuItemViewModel maintenanceMenu[] =
    {
        { "Lamp Test", lampTestScreen },
    };

    DiagnosticListScreen pcuUnitHealthScreen( "PCU Unit Health", DiagnosticScreenCategory::PCUUnitHealth, Widgets::MenuDarkPurpleBlue );
    DiagnosticListScreen jcuUnitHealthScreen( "JCU Unit Health", DiagnosticScreenCategory::JCUUnitHealth, Widgets::MenuDarkPurpleBlue );
    DiagnosticListScreen lcuUnitHealthScreen( "LCU Unit Health", DiagnosticScreenCategory::LCUUnitHealth, Widgets::MenuDarkPurpleBlue );
    DiagnosticListScreen esiuUnitHealthScreen( "ESIU Unit Health", DiagnosticScreenCategory::ESIUUnitHealth, Widgets::MenuDarkPurpleBlue );

    MenuItemViewModel pcuUnitHealthMenu { "PCU", pcuUnitHealthScreen };
    MenuItemViewModel jcuUnitHealthMenu { "JCU", jcuUnitHealthScreen };
    MenuItemViewModel lcuUnitHealthMenu { "LCU", lcuUnitHealthScreen };
    MenuItemViewModel esiuUnitHealthMenu { "ESIU", esiuUnitHealthScreen };

    ReferenceVector<MenuItemViewModel, 4> unitHealthScreens;

    DiagnosticListScreen pcuEngineIncDecDiagnosticListScreen( "Inc/Dec", DiagnosticScreenCategory::PCUEngineINCDEC, Widgets::MenuDarkPurpleBlue );
    DiagnosticListScreen pcuEngineThrottleDiagnosticListScreen( "Throttle", DiagnosticScreenCategory::PCUEngineThrottle, Widgets::MenuDarkPurpleBlue );

    MenuItemViewModel pcuEngineScreens[] =
    {
        { "Throttle", pcuEngineThrottleDiagnosticListScreen },
        { "Inc/Dec", pcuEngineIncDecDiagnosticListScreen },
    };

    DiagnosticListScreen pcuPowerDiagnosticListScreen( "Power", DiagnosticScreenCategory::PCUPower, Widgets::MenuDarkPurpleBlue );
    DiagnosticListScreen pcuGearboxDiagnosticListScreen( "Gearbox", DiagnosticScreenCategory::PCUGearbox, Widgets::MenuDarkPurpleBlue );
    DiagnosticListScreen pcuJetShaftDiagnosticListScreen( "Jet Shaft", DiagnosticScreenCategory::PCUJetShaft, Widgets::MenuDarkPurpleBlue );
    DiagnosticListScreen pcuRelayDiagnosticListScreen( "Relays", DiagnosticScreenCategory::PCURelays, Widgets::MenuDarkPurpleBlue );

    MenuItemViewModel engineMenu{ "Engine", pcuEngineScreens };
    MenuItemViewModel gearboxMenu{ "Gearbox", pcuGearboxDiagnosticListScreen };
    MenuItemViewModel jetShaftMenu{ "Jet Shaft", pcuJetShaftDiagnosticListScreen };
    MenuItemViewModel powerMenu{ "Power", pcuPowerDiagnosticListScreen };
    MenuItemViewModel unitHealthMenu{ "Unit Health", unitHealthScreens };
    MenuItemViewModel relaysMenu{ "Relays", pcuRelayDiagnosticListScreen };

    ReferenceVector<MenuItemViewModel, 6> propulsionLineMenu;

    DiagnosticListScreen jetPowerDiagnosticListScreen( "Power", DiagnosticScreenCategory::JCUJetPower, Widgets::MenuDarkPurpleBlue );
    DiagnosticListScreen jetHydraulicsDiagnosticListScreen( "Hydraulic Oil", DiagnosticScreenCategory::JCUJetHydraulicOil, Widgets::MenuDarkPurpleBlue );
    DiagnosticListScreen jetBearingDiagnosticListScreen( "Bearing Oil", DiagnosticScreenCategory::JCUJetBearingOil, Widgets::MenuDarkPurpleBlue );
    DiagnosticListScreen jetShaftSpeedDiagnosticListScreen( "Jet Shaft Speed", DiagnosticScreenCategory::JCUJetShaftSpeed, Widgets::MenuDarkPurpleBlue );
    DiagnosticListScreen jetSteeringDiagnosticListScreen( "Steering Nozzle", DiagnosticScreenCategory::JCUJetSteering, Widgets::MenuDarkPurpleBlue );
    DiagnosticListScreen jetReverseDiagnosticScreen( "Reverse Duct", DiagnosticScreenCategory::JCUJetReverse, Widgets::MenuDarkPurpleBlue );

    MenuItemViewModel jetSteeringDiagnosticItem{ "Steering Nozzle", jetSteeringDiagnosticListScreen };
    MenuItemViewModel jetReverseDiagnosticItem { "Reverse Duct", jetReverseDiagnosticScreen };
    MenuItemViewModel jetShaftSpeedDiagnosticItem{ "Jet Shaft Speed", jetShaftSpeedDiagnosticListScreen };
    MenuItemViewModel jetHydraulicsDiagnosticItem{ "Hydraulic Oil", jetHydraulicsDiagnosticListScreen };
    MenuItemViewModel jetBearingDiagnosticItem{ "Bearing Oil", jetBearingDiagnosticListScreen };
    MenuItemViewModel jetPowerDiagnosticItem{ "Power", jetPowerDiagnosticListScreen };

    ReferenceVector<MenuItemViewModel, 6> jetControlMenu;

    MenuItemViewModel diagnosticsMenu[] =
    {
        { "Propulsion Line", propulsionLineMenu },
        { "Jet Control", jetControlMenu },
    };

    ActiveAlarmListScreen activeAlarmsScreen( "Active Alarms" );
    ActiveFaultListScreen activeFaultsScreen( "Active Faults" );
    UnitFaultListScreen unitFaultsScreen;
    NodeFaultListScreen nodeFaultsScreen;

    MenuItemViewModel alarmsMenu[] =
    {
        { "Active Alarms", activeAlarmsScreen },
        { "Active Faults", activeFaultsScreen },
    };

    TabItemViewModel topMenu[] =
    {
        { "Alarms", Widgets::Red, alarmsMenu, ImageData::AlarmIconMetadata },
        { "Information", Widgets::MenuDarkPurpleBlue, diagnosticsMenu, ImageData::InformationIconMetadata },
        { "Settings", Widgets::HJBlue, adjustmentsMenu, ImageData::JetIconMetadata },
        { "Maintenance", Widgets::LightBlue, maintenanceMenu, ImageData::SetupIconMetadata },
    };

    bool IsLocalPropulsionLine( const HamJet::Models::SystemModels::AVX3::PropulsionLine& pline )
    {
        return pline.BoundLocation() == Context::PropulsionLineLocation();
    }

    // Local Functions
    void ConfigureMenus()
    {
        const auto jetRole = Context::JetRole();
        jetSetupSummaryScreen.SetHasReverse( HJTypes::Utilities::RoleHasReverse( jetRole ) );

        // Clear menus to avoid duplicate items
        adjustmentsMenu.Clear();
        openLoopAdjustmentsMenu.Clear();
        jetControlMenu.Clear();
        jetSetupMenu.Clear();
        propulsionLineMenu.Clear();
        unitHealthScreens.Clear();

        // Configure menu items as required for Jet Role...

        // === Open Loop Adjustments ===
        // PENDING BstJ:(WLF:) Is 'Force Open-Loop Backup' ALWAYS present??? Shouldn't it be hidden for a Boost Jet that has no Reverse or Steering???
        // It doesn't affect Throttle after all...
        if ( HJTypes::Utilities::RoleHasSteering( jetRole ) || HJTypes::Utilities::RoleHasReverse( jetRole ) )
        {
            openLoopAdjustmentsMenu.Add( forceOpenLoopBackupItem );
            if ( HJTypes::Utilities::RoleHasSteering( jetRole ) )
            {
                openLoopAdjustmentsMenu.Add( steeringOpenLoopCurrentItem );
                openLoopAdjustmentsMenu.Add( steeringOpenLoopPulseTimeItem );
}
            if ( HJTypes::Utilities::RoleHasReverse( jetRole ) )
            {
                openLoopAdjustmentsMenu.Add( reverseOpenLoopCurrentItem );
                openLoopAdjustmentsMenu.Add( reverseOpenLoopPulseTimeItem );
            }
        }

        // === Adjustments ===
        if ( !Utilities::PropulsionIsElectricOnly( LCULocalControlParameters::PropulsionType() ) )
        {
            // Engine Is Fitted
            adjustmentsMenu.Add( engineSettingsMenu );
        }
        // else: The Engine Settings only apply to the Diesel Engine Throttle, not the Electric Machine RPM, so omit this category

        if ( HJTypes::Utilities::RoleHasSteering( jetRole ) || HJTypes::Utilities::RoleHasReverse( jetRole ) )
        {
            // PENDING BstJ:(WLF:) Is 'Open-Loop Adjustments' ALWAYS present??? Shouldn't it be hidden for a Boost Jet that has no Reverse or Steering???
            // It doesn't affect Throttle after all...
            adjustmentsMenu.Add( openLoopSetupMenu );
            // Boost Jets that have no steering or reverse don't need Jet Setup at all...
            adjustmentsMenu.Add( jetSetupItemsMenu );
        }

        // === Jet Control ===
        if ( HJTypes::Utilities::RoleHasSteering( jetRole ) )
        {
             jetControlMenu.Add( jetSteeringDiagnosticItem );
        }
        if ( HJTypes::Utilities::RoleHasReverse( jetRole ) )
        {
            jetControlMenu.Add( jetReverseDiagnosticItem );
        }
        jetControlMenu.Add( jetShaftSpeedDiagnosticItem );
        // PENDING BstJ BK: Confirm when we need Hydraulic and Bearing diagnostics
        // WLF: AFAIK *ANY* kind of Boost Jet has no Hydraulic Sensors - they only do 'Steering + Bearing + RPM' - TBC with Systems...
        if ( !HJTypes::Utilities::IsBoostRole( jetRole ) )
        {
            jetControlMenu.Add( jetHydraulicsDiagnosticItem );
        }
        jetControlMenu.Add( jetBearingDiagnosticItem );
        jetControlMenu.Add( jetPowerDiagnosticItem );

        // === Jet Setup ===
        if ( HJTypes::Utilities::RoleHasSteering( jetRole ) || HJTypes::Utilities::RoleHasReverse( jetRole ) )
        {
            jetSetupMenu.Add( jetSetupSummaryMenu );
        }
        if ( HJTypes::Utilities::RoleHasSteering( jetRole ) )
        {
            jetSetupMenu.Add( steeringNozzleMenu );
        }
        if ( HJTypes::Utilities::RoleHasReverse( jetRole ) )
        {
            jetSetupMenu.Add( reverseDuctMenu );
        }

        // Propulsion-Line Menu
        // Only fit the Engine Menu if there is an Engine fitted.
        if ( !Utilities::PropulsionIsElectricOnly( LCULocalControlParameters::PropulsionType() ) )
        {
            propulsionLineMenu.Add( engineMenu );
        }
        // Only fit the Gearbox Menu if there is a Gearbox fitted.
        const auto& systemModel = LCULocalControlModelManager::Instance().SystemModel();
        const auto* ppropulsionLine = systemModel.PropulsionLines().Find( IsLocalPropulsionLine );
        if ( ( ppropulsionLine != nullptr ) && ( ppropulsionLine->Gearbox() != nullptr ) )
        {
            propulsionLineMenu.Add( gearboxMenu );
        }

        // These Menus are always fitted:
        propulsionLineMenu.Add( jetShaftMenu );
        propulsionLineMenu.Add( powerMenu );
        propulsionLineMenu.Add( unitHealthMenu );
        propulsionLineMenu.Add( relaysMenu );

        // These Menus are always fitted:
        unitHealthScreens.Add( pcuUnitHealthMenu );
        unitHealthScreens.Add( jcuUnitHealthMenu );
        unitHealthScreens.Add( lcuUnitHealthMenu );

        // Only fit the ESIU Unit Health Menu if an Electric Machine Interface is fitted.
        if ( (ppropulsionLine != nullptr) && (ppropulsionLine->ElectricMachineInterfaces().Count() > 0) )
        {
            unitHealthScreens.Add( esiuUnitHealthMenu );
        }
    }

}
// Anonymous namespace


// Local Display Manager
bool LocalDisplayManager::_isOperational = false;
HamJet::Drivers::GraphicsDriver* LocalDisplayManager::_pgraphicsDriver = nullptr;
AdjustableIndicator* LocalDisplayManager::_pbacklight = nullptr;

// Screens
NotParticipatingScreen LocalDisplayManager::_notParticipatingScreen;
PropulsionLineStatusScreen LocalDisplayManager::_propulsionLineStatusScreen;
MenuScreen LocalDisplayManager::_menuScreen( topMenu );
ConfirmationOverlayScreen LocalDisplayManager::_confirmationOverlayScreen( Widgets::Red, nullptr, nullptr );
bool LocalDisplayManager::_confirmationScreenWantsActive = false;
AlarmOverlayScreen LocalDisplayManager::_alarmOverlayScreen( nullptr, nullptr );
bool LocalDisplayManager::_alarmScreenWantsActive = false;
WarningOverlayScreen LocalDisplayManager::_warningOverlayScreen( nullptr, nullptr );
bool LocalDisplayManager::_warningScreenWantsActive = false;

AdjustmentScreen LocalDisplayManager::_adjustmentScreen( Widgets::HJBlue );

Screen* LocalDisplayManager::_pactiveForegroundScreen = nullptr;
Screen* LocalDisplayManager::_pactiveBackgroundScreen = nullptr;

// Navigation stack (for background screens)
Stack<Screen*, LocalDisplayManager::NavigationStackDepth> LocalDisplayManager::_navigationStack;


void LocalDisplayManager::Init( HamJet::Drivers::GraphicsDriver& graphicsDriver, AdjustableIndicator& backlight )
{
    _pgraphicsDriver = &graphicsDriver;
    _pbacklight = &backlight;

    graphicsDriver.LoadImage( ImageData::AlarmIconMetadata.DriverID(),
                              ImageData::AlarmIcon,
                              ImageData::AlarmIconMetadata.DataCount );
    graphicsDriver.LoadImage( ImageData::InformationIconMetadata.DriverID(),
                              ImageData::InformationIcon,
                              ImageData::InformationIconMetadata.DataCount );
    graphicsDriver.LoadImage( ImageData::SetupIconMetadata.DriverID(),
                              ImageData::SetupIcon,
                              ImageData::SetupIconMetadata.DataCount );
    graphicsDriver.LoadImage( ImageData::JetIconMetadata.DriverID(),
                              ImageData::JetIcon,
                              ImageData::JetIconMetadata.DataCount );
    graphicsDriver.LoadImage( ImageData::JETfighterIconMetadata.DriverID(),
                              ImageData::JETfighterIcon,
                              ImageData::JETfighterIconMetadata.DataCount );
}

void LocalDisplayManager::Tick()
{
    if ( _pgraphicsDriver != nullptr )
    {
        // Turn backlight on only once we're initialised - after that, Backlight is super-always on ( Checked with Systems )
        _pbacklight->SetState( _pgraphicsDriver->Status() == ErrorNo::ErrorOK );
        // Set the Illumination Level - NOTE that this sets the level for EVERYTHING to 'Maximum' - which is what the LCU has actually
        // always done - but up until now it has done it silently in the background...
        // In NVIS Mode this will only really affect the Backlight as everything else is OFF when Indication is disabled.
        static constexpr HJTypes::IlluminationLevel MaxLevel = HJTypes::IlluminationLevel::Maximum;
        // This has been determined empirically as a good level to use.
        // It matches the "Dark: 7.8% (0.25 candelas)" from the normal Illumination Control.
        static constexpr HJTypes::IlluminationLevel MinLevel = (HJTypes::IlluminationLevel::BaseT)(0.078 * (HJTypes::IlluminationLevel::BaseT) HJTypes::IlluminationLevel::Maximum);
        IlluminationManager::SetLevel( Indicator::IndicationIsEnabled() ? MaxLevel
                                                                        : MinLevel );

        if ( _pgraphicsDriver->Status() == ErrorNo::ErrorNotInitialised )
        {
            (void)_pgraphicsDriver->Init();
        }
        else if ( _pgraphicsDriver->Status() == ErrorNo::ErrorOK )
        {
            // Refresh the display
            Refresh();
        }
        else
        {
            // PENDING: Driver error. What to do???
            _DEBUG_ASSERT_( false );
        }
    }
    else
    {
        // Not Init()'ed yet - Do nothing.
    }
}

void LocalDisplayManager::HandleOperatingConditionSTMStateChanged( const AVX3::OperatingConditionSTM* psignallingSTM,
                                                                   AVX3::OperatingConditionSTM::State previous,
                                                                   AVX3::OperatingConditionSTM::State current )
{
    bool operational = psignallingSTM->SubstateOfOperational( current );

    if ( ( operational != _isOperational ) || ( _pactiveBackgroundScreen == nullptr ) )
    {
        // operating state has changed - save for next time ...
        _isOperational = operational;

        if ( !LocalAvailabilityManager::RequestingLocal() )
        {
            // ... and set initial screen
            if ( _isOperational )
            {
                _pactiveBackgroundScreen = &_propulsionLineStatusScreen;
            }
            else
            {
                _pactiveBackgroundScreen = &_notParticipatingScreen;
            }
            _navigationStack.Clear();
        }
        // else, We're doing our own thang (Probably a JetSetup)
    }
}

void LocalDisplayManager::HandleNavigateUpButtonEvent( HamJet::Types::HJTypes::ButtonEvent buttonEvent )
{
    if ( ButtonWasPressed( buttonEvent ) )
    {
        HandleButtonPress( Screen::ButtonPress::NavUp );
    }
    else
    {
        // Not a button press
    }
}

void LocalDisplayManager::HandleNavigateDownButtonEvent( HamJet::Types::HJTypes::ButtonEvent buttonEvent )
{
    if ( ButtonWasPressed( buttonEvent ) )
    {
        HandleButtonPress( Screen::ButtonPress::NavDown );
    }
    else
    {
        // Not a button press
    }
}

void LocalDisplayManager::HandleNavigateSelectButtonEvent( HamJet::Types::HJTypes::ButtonEvent buttonEvent )
{
    if ( ButtonWasPressed( buttonEvent ) )
    {
        HandleButtonPress( Screen::ButtonPress::Select );
    }
    else
    {
        // Not a button press
    }
}

void LocalDisplayManager::HandleNavigateEscapeButtonEvent( HamJet::Types::HJTypes::ButtonEvent buttonEvent )
{
    if ( ButtonWasPressed( buttonEvent ) )
    {
        HandleButtonPress( Screen::ButtonPress::Escape );
    }
    else
    {
        // Not a button press
    }
}


void LocalDisplayManager::HandleNewNodeRecordLoaded()
    {
    // +1 for null terminator
    constexpr uint32_t MaxLength = 1 +
                                   HamJet::Data::Utilities::String::MaximumLength( "Port Inner", "Starboard Inner",
                                                                                   "Port Outer", "Starboard Outer",
                                                                                   "Centre Port", "Centre", "Centre Starboard",
                                                                                   "Centre Boost", "Status", "Boost Status" );
    // Need to be static as Screen just takes pointers (has no internal storage)...
    static char statusTitle1[MaxLength];
    static char statusTitle2[MaxLength];

    statusTitle2[0] = '\0';
    StringHelper::Format( statusTitle1, MaxLength, "%s", ToString( Context::PropulsionLineLocation() ) );
    // There are several ways we could check for this. I originally checked for spaces (' ') in the Location.
    // We could also check for length. But I decided that this is simplest and exactly matches what the SysEng wants:
    // "Only Centre LCU has 'Boost' on the top line".
    if ( Context::PropulsionLineLocation() == HJTypes::PropulsionLineLocation::Centre )
    {
        if ( HJTypes::Utilities::IsBoostRole( Context::JetRole() ) )
        {
            StringHelper::Concatenate( statusTitle1, MaxLength, " Boost" );
        }
    }
    else
    {
        if ( HJTypes::Utilities::IsBoostRole( Context::JetRole() ) )
        {
            StringHelper::Concatenate( statusTitle2, MaxLength, "Boost " );
        }
    }
    StringHelper::Concatenate( statusTitle2, MaxLength, "Status" );

    _propulsionLineStatusScreen.SetTitleText( statusTitle1, statusTitle2 );

    ConfigureMenus();

    // Now that we are bound, set the correct record id on all our adjustments
    AVX3Types::AdjustmentsRecordID recordID = PropulsionLineRecordId( Context::PropulsionLineLocation() );
    minimumThrottleOutput.SetRecordID( recordID );
    maximumThrottleOutput.SetRecordID( recordID );
    steeringOpenLoopCurrent.SetRecordID( recordID );
    steeringOpenLoopPulseTime.SetRecordID( recordID );
    reverseOpenLoopCurrent.SetRecordID( recordID );
    reverseOpenLoopPulseTime.SetRecordID( recordID );
    forceOpenLoopBackup.SetRecordID( recordID );
}

bool LocalDisplayManager::ButtonWasPressed( HJTypes::ButtonEvent buttonEvent )
{
    bool pressed = false;
    switch ( buttonEvent )
    {
    case HJTypes::ButtonEvent::ShortPress:
        case HJTypes::ButtonEvent::LongPress:
            // Accept either a short or long press as a press
            pressed = true;
            break;

        case HJTypes::ButtonEvent::None:
        case HJTypes::ButtonEvent::Pressed:
        case HJTypes::ButtonEvent::Held:
        case HJTypes::ButtonEvent::Stuck:
        case HJTypes::ButtonEvent::Unstuck:
        case HJTypes::ButtonEvent::Invalid:
        default:
            // Do nothing.
            break;
    }

    return pressed;
}

void LocalDisplayManager::HandleButtonPress( Screen::ButtonPress buttonPress )
{
    // Button Press is handled in the order of:
    // 1. Active foreground screen
    // 2. Active background screen
    // 3. Screen transition state machine
    // Button press is only handled once.
    // When a button press is handled, it will stop passing to the next handler.

    bool handled = false;
    if ( _pactiveForegroundScreen != nullptr )
    {
        // 1. Active foreground screen
        handled = _pactiveForegroundScreen->HandleButtonPress( buttonPress );
    }

    if ( !handled && ( _pactiveBackgroundScreen != nullptr ) )
    {
        // 2. Active background screen
        handled = _pactiveBackgroundScreen->HandleButtonPress( buttonPress );
    }

    if ( !handled )
    {
        // 3. Screen transition state machine
        (void)StateMachineHandleButtonPress( buttonPress );
    }
}

void LocalDisplayManager::PopBackgroundScreen()
{
    _pactiveBackgroundScreen->Exit();
    _navigationStack.Pop( _pactiveBackgroundScreen );
    _pactiveBackgroundScreen->Reenter();
}

void LocalDisplayManager::Refresh()
{
    _pgraphicsDriver->BeginUpdate();

    // Draw the active background screen if there is one
    if ( _pactiveBackgroundScreen != nullptr )
    {
        _pactiveBackgroundScreen->Draw( *_pgraphicsDriver );
    }

    // Draw the active foreground screen on top if there is one
    if ( _pactiveForegroundScreen != nullptr )
    {
        _pactiveForegroundScreen->Draw( *_pgraphicsDriver );
    }

    _pgraphicsDriver->EndUpdate();
}

void LocalDisplayManager::SetActiveConfirmation( const char* pconfirmationText1, const char* pconfirmationText2,
                                                 void( *pconfirmHandler )(void), void( *pcancelHandler )(void) )
{
    _confirmationOverlayScreen.SetText( pconfirmationText1, pconfirmationText2 );
    _confirmationOverlayScreen.SetHandlers( pconfirmHandler, pcancelHandler );

    // PENDING - foreground screen is currently "last in gets it"
    _pactiveForegroundScreen = &_confirmationOverlayScreen;
    _confirmationScreenWantsActive = true;
}

void LocalDisplayManager::ClearActiveConfirmation()
{
    if ( _pactiveForegroundScreen == &_confirmationOverlayScreen )
    {
        if ( _alarmScreenWantsActive )
        {
            _pactiveForegroundScreen = &_alarmOverlayScreen;
        }
        else if ( _warningScreenWantsActive )
        {
            _pactiveForegroundScreen = &_warningOverlayScreen;
        }
        else
        {
            _pactiveForegroundScreen = nullptr;
        }
    }

    _confirmationScreenWantsActive = false;
}

void LocalDisplayManager::SetActiveAlarm( const char* palarmText1, const char* palarmText2 )
{
    _alarmOverlayScreen.SetAlarmCount( LocalNotificationManager::ScheduledAlarmCount() );
    _alarmOverlayScreen.SetText( palarmText1, palarmText2 );

    // PENDING - foreground screen is currently "last in gets it"
    _pactiveForegroundScreen = &_alarmOverlayScreen;
    _alarmScreenWantsActive = true;
}

void LocalDisplayManager::ClearActiveAlarm()
{
    if ( _pactiveForegroundScreen == &_alarmOverlayScreen )
    {
        if ( _warningScreenWantsActive )
        {
            _pactiveForegroundScreen = &_warningOverlayScreen;
        }
        else if ( _confirmationScreenWantsActive )
        {
            _pactiveForegroundScreen = &_confirmationOverlayScreen;
        }
        else
        {
            _pactiveForegroundScreen = nullptr;
        }
    }
    _alarmScreenWantsActive = false;
}

void LocalDisplayManager::SetActiveWarning( const char * pwarningText1, const char * pwarningText2 )
{
    _warningOverlayScreen.SetText( pwarningText1, pwarningText2 );
    _pactiveForegroundScreen = &_warningOverlayScreen;
    _warningScreenWantsActive = true;
}

void LocalDisplayManager::ClearActiveWarning()
{
    if ( _pactiveForegroundScreen == &_warningOverlayScreen )
    {
        if ( _alarmScreenWantsActive )
        {
            _pactiveForegroundScreen = &_alarmOverlayScreen;
        }
        else if ( _confirmationScreenWantsActive )
        {
            _pactiveForegroundScreen = &_confirmationOverlayScreen;
        }
        else
        {
            _pactiveForegroundScreen = nullptr;
        }
    }
    _warningScreenWantsActive = false;
}

void LocalDisplayManager::PushBackgroundScreen( Screen* pscreen )
{
    if ( _navigationStack.Push( _pactiveBackgroundScreen ) )
    {
        _pactiveBackgroundScreen = pscreen;

        _pactiveBackgroundScreen->EnterFromTop();
    }
    //else, we've run out of navigation stack capacity - we'll just ignore the navigation request
}

void LocalDisplayManager::PushAdjustmentScreen( BaseAdjustment* padjustment )
{
    _adjustmentScreen.Configure( padjustment );
    PushBackgroundScreen( &_adjustmentScreen );
}

void LocalDisplayManager::HandleActiveFaultListExitToUnitFaultList( HamJet::Types::HJTypes::GUID28 unitGUID,
                                                                    HamJet::Types::AVX3Types::UnitType unitType )
{
    // A unit has been selected on the ActiveFaultListScreen - configure for the selected unit ...
    unitFaultsScreen.Configure( unitGUID, unitType );

    // ... and display the UnitFaultList
    PushBackgroundScreen( &unitFaultsScreen );
}

void LocalDisplayManager::HandleUnitFaultListExitToNodeFaultList( HamJet::Types::HJTypes::GUID28 unitGUID,
                                                                  HamJet::Types::AVX3Types::NodeType nodeType,
                                                                  HamJet::Types::HJTypes::NodeNumber nodeNumber,
                                                                  bool nodeIsRedundant )
{
    // A node has been selected on the UnitFaultListScreen - configure for the selected node ...
    nodeFaultsScreen.Configure( unitGUID, nodeType, nodeNumber, nodeIsRedundant );

    // ... and display the NodeFaultList
    PushBackgroundScreen( &nodeFaultsScreen );
}

bool LocalDisplayManager::StateMachineHandleButtonPress( Screen::ButtonPress press )
{
    bool pressHandled = false;
    switch ( press )
    {
        case Screen::ButtonPress::Select:
            if ( _navigationStack.Empty() )
            {
                // Invoke the menu
                PushBackgroundScreen( &_menuScreen );
                pressHandled = true;
            }
            break;

        case Screen::ButtonPress::Escape:
            PopBackgroundScreen();
            pressHandled = true;
            break;

        case Screen::ButtonPress::NavUp:
        case Screen::ButtonPress::NavDown:
        case Screen::ButtonPress::None:
        default:
            break;
    }

    return pressHandled;
}
