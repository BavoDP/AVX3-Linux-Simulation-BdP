/// Static class to manage the Main Area of the GUI. This controls what screen is shown in the main area,
/// and redirects button events to the MainAreaSTM. The MenuScreens are all owned by this class, while the HomeScreens
/// are just Initialised and Refreshed by this Manager.
///

// Includes
#include <algorithm>

#include "AVX3Types/Types.h"
#include "HJTypes/Types.h"
#include "AVX3SystemModel/Layout/PropulsionLine/PropulsionLine.h"
#include "AVX3SystemModel/Layout/ElectricalSystemController.h"
#include "AVX3SystemModel/ElectricalSystemLookup.h"
#include "SystemModelBase/SourceHelpers.h"
#include "AVX3SystemTracking/NodeTracker.h"
#include "SystemModelBase/PropulsionLineMap.h"
#include "HJDataUtilities/DataHelpers.h"
#include "DiagnosticsMonitor.h"
#include "HamRTime/Collections/Flags.h"

#include "SDUDisplay.h"
#include "Context.h"
#include "SDUDisplayParameters.h"
#include "SupportFunctionsLock.h"
#include "MainAreaManager.h"
#include "DisplayModelManager.h"
#include "OperatingConditionManager.h"
#include "MembershipManager.h"
#include "NTUCANTerminationController.h"
#include "UnitReplacementStatusManager.h"
#include "SupportOperationsController.h"
#include "SplashScreenSelector.h"

#include "SDUDisplayInControlTracker.h"
#include "GUI/PropulsionLineModel.h"
#include "GUI/BatteryStatusViewModel.h"
#include "HomeScreens/InControlFeedbackScreenWithBattery.h"
#include "HomeScreens/InControlFeedbackScreen.h"
#include "HomeScreens/NotInControlInputScreen.h"
#include "HomeScreens/NotInRemotePropulsionLineScreen.h"
#include "HomeScreens/ThreeAxisInControlFeedbackScreen.h"
#include "HomeScreens/ThreeAxisNotInControlInputScreen.h"
#include "HomeScreens/SetPointTrackingScreen.h"
#include "HomeScreens/VirtualAnchorScreen.h"
#include "HomeScreens/HeadingAndVelocityScreen.h"
#include "HomeScreens/NotParticipatingScreen.h"

using namespace HamJet::Models::SystemModels::AVX3;

// Defines & Macros
using namespace AVX3;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Types;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Models;
using namespace HamJet::Models::System;
using namespace HamJet::RTE::Collections;
using namespace SettingsModel;
using namespace DiagnosticsModel;
using HamJet::Models::SystemModels::AVX3::Source;
using HamJet::Models::SystemModels::AVX3::SystemModel;
using HamJet::Models::System::PropulsionLineMap;
using HamJet::Models::SystemModels::AVX3::PropulsionLine;
using HamJet::Models::SystemModels::AVX3::SupportInterface;
using HamJet::Models::SystemModels::AVX3::EnergyStorageSystem;
using HamJet::SystemAccess::AVX3::NodeTracker;
using HamJet::Types::HJTypes::ShoreChargingInletStatusFlagID;
using HamJet::Types::HJTypes::EnergyStorageSystemStatus;
using HamJet::Types::HJTypes::VesselPropulsionType;


// Local data
bool MainAreaManager::_initialised = false;
bool MainAreaManager::_externalProgrammingIsInProgress = false;
bool MainAreaManager::_allowAccessToAdjustments = false;
bool MainAreaManager::_allowAccessToClearElectricalSystemFaults = false;
bool MainAreaManager::_backButtonDirectToHome = false;

MainViewModel MainAreaManager::_mainViewModel;
MainAreaViewModel MainAreaManager::_mainAreaViewModel;
WifiIndicatorViewModel MainAreaManager::_wifiIndicatorViewModel;
CommonFeedbackViewModel MainAreaManager::_commonFeedbackViewModel;
BatteryStatusViewModel MainAreaManager::_batteryStatusViewModels[_MaximumBatterySystems]
                                        {
                                            BatteryStatusViewModel( 0u ),
                                            BatteryStatusViewModel( 1u ),
                                        };
BatteryStatusViewModel  MainAreaManager::_aggregatedBatteryStatusViewModel;
ShoreChargingViewModel MainAreaManager::_shoreChargingViewModel;
MainAreaSTM MainAreaManager::_mainAreaStateMachine;
StandardControlSetScreenViewModel MainAreaManager::_standardControlSetScreen;

bool MainAreaManager::_batteryFeedbackIsFitted;

namespace
{
    using InletStatusFlags = Flags16<ShoreChargingInletStatusFlagID>;

    constexpr InletStatusFlags PlugFaultFlags(
        {
            HJTypes::ShoreChargingInletStatusFlagID::PlugFault,
            HJTypes::ShoreChargingInletStatusFlagID::PlugUnknown,
            HJTypes::ShoreChargingInletStatusFlagID::CommsFault
        } );

    constexpr InletStatusFlags LockFaultFlags(
        {
            HJTypes::ShoreChargingInletStatusFlagID::LockFault,
            HJTypes::ShoreChargingInletStatusFlagID::LockUnknown,
            HJTypes::ShoreChargingInletStatusFlagID::CommsFault
        } );

    constexpr InletStatusFlags ChargingFaultFlags = PlugFaultFlags | LockFaultFlags;

    InletStatusFlags GetInletStatusFlags( const ElectricalSystem* pes )
    {
        // No ES or non-functional Source => set the Comms Fault flag (rather than just going NotFitted)
        static constexpr InletStatusFlags Default{ ShoreChargingInletStatusFlagID::CommsFault };
        InletStatusFlags inletStatus = Default;
        if ( pes != nullptr )
        {
            inletStatus = InletStatusFlags{ pes->ShoreChargingInletStatusFlags().Value( Default.Value() ) };
        }
        return inletStatus;
    }

    HJTypes::ShoreChargingChargeState GetShoreChargingState( const ElectricalSystem* pes )
    {
        static constexpr HJTypes::ShoreChargingChargeState Default = HJTypes::ShoreChargingChargeState::Error;
        HJTypes::ShoreChargingChargeState result = Default;
        if ( pes != nullptr )
        {
            result = pes->ShoreChargingState().Value( Default );
        }
        return result;
    }

    BatteryStatus GetBatteryStatus( EnergyStorageSystemStatus status)
    {
        if ( status == HJTypes::EnergyStorageSystemStatus::VesselCharging ||
             status == HJTypes::EnergyStorageSystemStatus::ShoreCharging )
        {
            return BatteryStatus::Charging;
        }
        else if ( status == HJTypes::EnergyStorageSystemStatus::Disconnected )
        {
            return BatteryStatus::Disconnected;
        }
        else if ( status == HJTypes::EnergyStorageSystemStatus::Discharging )
        {
            return BatteryStatus::Discharging;
        }
        else if ( status == HJTypes::EnergyStorageSystemStatus::Unknown )
        {
            return BatteryStatus::Unknown;
        }
        else
        {
            return BatteryStatus::NotFitted;
        }
    }

    PowerSupplyStatus GetPowerSupplyStatus( EnergyStorageSystemStatus status, VesselPropulsionType propulsionType, bool shoreChargingOnly )
    {
        if ( ( status == HJTypes::EnergyStorageSystemStatus::VesselCharging ) && !shoreChargingOnly )
        {
            return ( propulsionType == HJTypes::VesselPropulsionType::SeriesHybrid ) ?
                PowerSupplyStatus::GensetCharging : PowerSupplyStatus::EngineCharging;
        }
        else if ( status == HJTypes::EnergyStorageSystemStatus::ShoreCharging )
        {
            return  PowerSupplyStatus::ShoreCharging;
        }
        else
        {
            return PowerSupplyStatus::None;
        }
    }

    using EnergyStorageSystemMapItem = Pair<const HJTypes::ElectricalSystemScope, const EnergyStorageSystem*>;
    const auto& UserFacingStateOfChargeSource( const EnergyStorageSystemMapItem& item ) { return item.Item2->StateOfCharge(); }
    const auto& ChargeLevelSource( const EnergyStorageSystemMapItem& item ) { return item.Item2->ChargeLevel(); }
    const auto& TimeToFullChargeSource( const EnergyStorageSystemMapItem& item ) { return item.Item2->TimeToFullCharge(); }
    const auto& DischargePowerSource( const EnergyStorageSystemMapItem& item ) { return item.Item2->DischargePower(); }
    const auto& BatteryStatusSource( const EnergyStorageSystemMapItem& item ) { return item.Item2->BatteryStatus(); }
    // Parent() is never nullptr, we created our Map from the top down so it's not possible we have an orphan Energy Storage System
    const auto& ShoreChargingChargePowerSource( const EnergyStorageSystemMapItem& item ) { return item.Item2->Parent()->ShoreChargingChargePower(); }
    const auto& EnergyStorageSystemHasFaultSource( const EnergyStorageSystemMapItem& item ) { return item.Item2->HasFault(); }
    const auto& ShoreChargingStateSource( const EnergyStorageSystemMapItem& item ) { return item.Item2->Parent()->ShoreChargingState(); }
}

// Menu Screens (and all Exit Handler definitions):
// If you're paranoid like me you'll be wondering whether passing a lambda declared like this is valid.
// It certainly looks a lot like taking a pointer to an xvalue!
// What's happening under the hood is that each lambda creates a class with a
// "static inline void __invoke()" function, which the object's operator() calls.
// When it implicitly converts to a function pointer, it gives us the address of that
// __invoke function, NOT the operator() of the soon-to-expire lambda object.
// So we can treat each of these just like named static functions.
// Shout-out to Godbolt and cppinsights for easing my conscience...
MainMenuScreen MainAreaManager::_mainMenuScreen
{
    // Alarm Menu:
    []()
    {
        _alarmMenuScreen.EnterFromTop();
        _mainAreaStateMachine.EnterMenuAlarm();
    },
    // Diagnostic Menu:
    []()
    {
        _diagnosticMenuScreen.EnterFromTop();
        _mainAreaStateMachine.EnterMenuDiagnostic();
    },
    // Vessel Settings Menu:
    []()
    {
        _vesselSettingsMenuScreen.EnterFromTop();
        _mainAreaStateMachine.EnterMenuAdjustments();
    },
    // Propulsion Settings Menu:
    []()
    {
        _propulsionSettingsMenuScreen.EnterFromTop();
        _mainAreaStateMachine.EnterMenuPropulsionSettings();
    },
    // System Menu:
    []()
    {
        _systemMenuScreen.EnterFromTop();
        _mainAreaStateMachine.EnterMenuSystem();
    }
};

RemoteBackupControlFeedbackScreen MainAreaManager::_remoteBackupFeedbackScreen;
RemoteBackupHelpScreen MainAreaManager::_remoteBackupHelpScreen
{
    []() { _mainAreaStateMachine.EnterHome(); }
};

RemoteBackupConfirmationScreen MainAreaManager::_remoteBackupConfirmationScreen
{
    // To Help Screen
    []()
    {
        _remoteBackupHelpScreen.EnterFromTop();
        _mainAreaStateMachine.EnterBackupControlHelp();
    },

    // Confirm Enter Backup:
    []()
    {
        _remoteBackupFeedbackScreen.EnterFromTop();
        _mainAreaStateMachine.EnterRemoteBackupControlFeedback();
    },

        // Timeout:
        []() { _mainAreaStateMachine.TimerExpired(); }

};

AlarmMenuScreen MainAreaManager::_alarmMenuScreen
{
    // Active Alarm List:
    []()
    {
        _activeAlarmListScreen.EnterFromTop();
        _mainAreaStateMachine.EnterActiveAlarmList();
    },
    // Active Fault List:
    []()
    {
        _activeFaultListScreen.EnterFromTop();
        _mainAreaStateMachine.EnterActiveFaultList();
    },
    // Clear Electrical System Faults:
    []( HJTypes::ElectricalSystemScope scope )
    {
        _clearElectricalSystemFaultsConfirmationScreen.Configure( scope );
        _clearElectricalSystemFaultsConfirmationScreen.EnterFromTop();
        _mainAreaStateMachine.EnterClearElectricalSystemFaultsConfirmation();
    }
};

SystemMenuScreen MainAreaManager::_systemMenuScreen
{
    // WiFi Settings:
    []()
    {
        if ( SupportFunctionsLock::IsLocked() )
        {
            _supportPasscodeScreen.EnterFromTop();
            _mainAreaStateMachine.EnterSupportPasscodeForWiFiSettings();
        }
        else
        {
            _wifiSettingsScreen.EnterFromTop();
            _mainAreaStateMachine.EnterWifiSettings();
        }
    },
    // NTU CAN Termination:
    []()
    {
        if ( SupportFunctionsLock::IsLocked() )
        {
            _supportPasscodeScreen.EnterFromTop();
            _mainAreaStateMachine.EnterSupportPasscodeForNTUCANTermination();
        }
        else
        {
            _ntuCANTerminationWarningScreen.EnterFromTop();
            _mainAreaStateMachine.EnterNTUCANTerminationWarning();
        }
    },
        // Repair Menu:
        []()
        {
            _repairMenuScreen.EnterFromTop();
            _mainAreaStateMachine.EnterRepairMenu();
        },
        // Lamp Test:
        []()
        {
            _lampTestScreen.EnterFromTop();
            _mainAreaStateMachine.EnterLampTest();
        }
};

ActiveAlarmListScreen MainAreaManager::_activeAlarmListScreen;

ActiveFaultListScreen MainAreaManager::_activeFaultListScreen
{
    // Unit Fault List:
    []( HJTypes::GUID28 unitGUID, AVX3Types::UnitType unitType )
    {
        _unitFaultListScreen.Configure( unitGUID, unitType );
        _unitFaultListScreen.EnterFromTop();
        _mainAreaStateMachine.EnterUnitFaultList();
    }
};

UnitFaultListScreen MainAreaManager::_unitFaultListScreen
{
    // Node Fault List:
    []( HJTypes::GUID28 unitGUID, AVX3Types::NodeType nodeType,
        HJTypes::NodeNumber nodeNumber, bool nodeIsRedundant )
    {
        _nodeFaultListScreen.Configure( unitGUID, nodeType, nodeNumber, nodeIsRedundant );
        _nodeFaultListScreen.EnterFromTop();
        _mainAreaStateMachine.EnterNodeFaultList();
    }
};

NodeFaultListScreen MainAreaManager::_nodeFaultListScreen;
WifiSettingsScreen MainAreaManager::_wifiSettingsScreen;

SupportPasscodeScreen MainAreaManager::_supportPasscodeScreen
{
    // Confirmation Attempt:
    []( HJTypes::FourDigitPIN passcodeAttempt )
    {
        if ( SupportFunctionsLock::Unlock( passcodeAttempt ) )
        {
            switch ( _mainAreaStateMachine.GetState() )
            {
            case MainAreaSTM::State::SupportPasscodeForWiFiSettings:
                _wifiSettingsScreen.EnterFromTop();
                break;
            case MainAreaSTM::State::SupportPasscodeForNTUCANTermination:
                _ntuCANTerminationWarningScreen.EnterFromTop();
                break;
            case MainAreaSTM::State::SupportPasscodeForAutomaticSoftwareUpdate:
            case MainAreaSTM::State::SupportPasscodeForReplacementConfirmation:
            case MainAreaSTM::State::SupportPasscodeForSystemRecovery:
                _enterSetupWarningScreen.EnterFromTop();
                break;
            default:
                // Unhandled Support Pass-code exit condition
                _DEBUG_ASSERT_( false );
                break;
            }
            _mainAreaStateMachine.SupportPasscodeConfirmed();
        }
        else
        {
            // Pass-code failed, start again
            _supportPasscodeScreen.NotifyFailed();
        }
    }
};

LampTestScreen MainAreaManager::_lampTestScreen;

DiagnosticMenuScreen MainAreaManager::_diagnosticMenuScreen
{
    // DiagnosticSubMenu:
    []( DiagnosticSubMenu& selectedDiagnosticSubMenu )
    {
        _diagnosticSubMenuScreen.Configure( selectedDiagnosticSubMenu );
        _diagnosticSubMenuScreen.EnterFromTop();
        _mainAreaStateMachine.EnterDiagnosticSubMenu();
    },

    // PropulsionLine Diagnostic Menu
    []( DiagnosticSubMenu& selectedDiagnosticSubMenu )
    {
        _propulsionLineDiagnosticMenuScreen.Configure( selectedDiagnosticSubMenu, Context::PropulsionLineCount() );
        _propulsionLineDiagnosticMenuScreen.EnterFromTop();
        _mainAreaStateMachine.EnterPropulsionLineDiagnosticMenu();
    }
};

DiagnosticSubMenuScreen MainAreaManager::_diagnosticSubMenuScreen
{
    // DiagnosticList:
    []( const DiagnosticListVector& diagnosticLists, uint32_t index )
    {
        _diagnosticListScreen.Configure( diagnosticLists, index );
        _diagnosticListScreen.EnterFromTop();
        _mainAreaStateMachine.EnterDiagnosticList();
    }
};

DiagnosticListScreen MainAreaManager::_diagnosticListScreen;

PropulsionLineDiagnosticMenuScreen MainAreaManager::_propulsionLineDiagnosticMenuScreen
{
    // Propulsion Setting Category List:
    []( DiagnosticSubMenu& selectedDiagnosticSubMenu, HJTypes::PropulsionLineLocation location, HJTypes::JetRole role )
    {
        // Do this first so that the Title is modified based on the Role before the Screen accesses it
        _diagnosticMenuScreen.SetSelectedJetRole( role );

        _propulsionLineDiagnosticSubMenuScreen.Configure( selectedDiagnosticSubMenu, location, role );
        _propulsionLineDiagnosticSubMenuScreen.EnterFromTop();
        _mainAreaStateMachine.EnterPropulsionLineDiagnosticSubMenu();
    }
};

PropulsionLineDiagnosticListScreen MainAreaManager::_propulsionLineDiagnosticListScreen;

PropulsionLineDiagnosticSubMenuScreen MainAreaManager::_propulsionLineDiagnosticSubMenuScreen
{
    // DiagnosticList:
    []( const DiagnosticsModel::DiagnosticListVector& diagnosticLists, HJTypes::PropulsionLineLocation location, uint32_t index )
    {
        _propulsionLineDiagnosticListScreen.Configure( diagnosticLists, index, location );
        _propulsionLineDiagnosticListScreen.EnterFromTop();
        _mainAreaStateMachine.EnterPropulsionLineDiagnosticList();
    }
};

SettingsMenuScreen MainAreaManager::_vesselSettingsMenuScreen
{
    // Settings List:
    []( SettingCategory& selectedSettingsCategory )
    {
        if ( selectedSettingsCategory.Type == SettingsModel::CategoryType::ShoreCharging )
        {
            _shoreChargingScreen.EnterFromTop();
            _mainAreaStateMachine.EnterShoreCharging();
        }
        else
        {
            _adjustmentListScreen.Configure( selectedSettingsCategory );
            _adjustmentListScreen.EnterFromTop();
            _mainAreaStateMachine.EnterAdjustmentList();
        }
    },
};

AdjustmentListScreen MainAreaManager::_adjustmentListScreen
{
    // Adjustment:
    []( BaseAdjustment& selectedAdjustment )
    {
        _adjustmentScreen.Configure( selectedAdjustment );
        _adjustmentScreen.EnterFromTop();
        _currentSettingScreen = SettingsModel::SettingType::Adjustment;
        _mainAreaStateMachine.EnterAdjustment();
    },
    // Selection:
    []( SelectionList& selection )
    {
        _selectionScreen.Configure( selection );
        _selectionScreen.EnterFromTop();
        _currentSettingScreen = SettingsModel::SettingType::SelectionList;
        _mainAreaStateMachine.EnterAdjustment();
    }
};

AdjustmentScreen MainAreaManager::_adjustmentScreen;
SelectionListScreen MainAreaManager::_selectionScreen;

PropulsionSettingsMenuScreen MainAreaManager::_propulsionSettingsMenuScreen
{
    // Propulsion Setting Category List:
    []( HJTypes::PropulsionLineLocation location, HJTypes::JetRole role )
    {
        _propulsionSettingCategoryListScreen.Configure( location, role, SDUDisplayParameters::PropulsionType() );
        _propulsionSettingCategoryListScreen.EnterFromTop();
        _mainAreaStateMachine.EnterPropulsionSettingCategoryList();
    }
};

PropulsionSettingCategoryListScreen MainAreaManager::_propulsionSettingCategoryListScreen
{
    // Propulsion Setting List:
    []( HJTypes::PropulsionLineLocation location, HJTypes::JetRole role, SettingCategory& selectedSettingCategory )
    {
        if ( selectedSettingCategory.Type == CategoryType::Adjustment )
        {
            _propulsionAdjustmentListScreen.Configure( location, role, selectedSettingCategory );
            _propulsionAdjustmentListScreen.EnterFromTop();
            _mainAreaStateMachine.EnterPropulsionAdjustmentList();
        }
        else
        {
            _jetSetupProcedureListScreen.Configure( location, selectedSettingCategory );
            _jetSetupProcedureListScreen.EnterFromTop();
            _mainAreaStateMachine.EnterJetSetupProcedureList();
        }
    }
};

PropulsionAdjustmentListScreen MainAreaManager::_propulsionAdjustmentListScreen
{
    // Adjustment:
    []( BaseAdjustment& selectedAdjustment )
    {
        _adjustmentScreen.Configure( selectedAdjustment );
        _adjustmentScreen.EnterFromTop();
        _currentSettingScreen = SettingsModel::SettingType::Adjustment;
        _mainAreaStateMachine.EnterPropulsionAdjustment();
    }
};

NTUCANTerminationWarningScreen MainAreaManager::_ntuCANTerminationWarningScreen
{
    // Confirm:
    []()
    {
        _ntuCANTerminationScreen.EnterFromTop();
        _mainAreaStateMachine.WarningAcknowledged();
    }
};

JetSetupProcedureListScreen MainAreaManager::_jetSetupProcedureListScreen
{
    // Jet Setup Procedure List
    []( JetMeasurement* pselectedMeasurement )
    {
        if ( pselectedMeasurement->ViewType == MeasurementViewType::SummaryPage )
        {
            // Configure for the Summary Screen
            _jetSetupSummaryScreen.Configure( *pselectedMeasurement );
            _jetSetupSummaryScreen.EnterFromTop();
            _mainAreaStateMachine.EnterJetSetupSummary();
        }
        else
        {
            // Configure for Steering or Reverse Screen
            _jetSetupScreen.Configure( *pselectedMeasurement );
            _enterSetupWarningScreen.EnterFromTop();
            _mainAreaStateMachine.EnterJetSetup();
        }
    }
};

JetSetupScreen MainAreaManager::_jetSetupScreen
{
    []() { _mainAreaStateMachine.ConfirmOrExit(); }
};

JetSetupSummaryScreen MainAreaManager::_jetSetupSummaryScreen;
NTUCANTerminationScreen MainAreaManager::_ntuCANTerminationScreen;

UnitReplacementUnavailableScreen MainAreaManager::_unitReplacementUnavailableScreen
{
    // exit:
    []()
    {
        _repairMenuScreen.EnterFromTop();
        _mainAreaStateMachine.Exit();
    }
};

RepairMenuScreen MainAreaManager::_repairMenuScreen
{
    // Unit Replacement:
    []()
    {
        // We are using Indicator::IndicationIsEnabled() as a proxy for "Night Vision Mode is OFF".
        if ( Indicator::IndicationIsEnabled() )
        {
            // This is going to send us to check Software Compatibility first...
            _softwareCompatibilityScreen.EnterFromTop();
            _mainAreaStateMachine.EnterUnitReplacement();
        }
        else
        {
            // Show Unavailable screen when indication is off.
            _unitReplacementUnavailableScreen.EnterFromTop();
            _mainAreaStateMachine.EnterUnitReplacementUnavailable();
        }
    },
    // Registration Status:
    []()
    {
        _registrationStatusScreen.EnterFromTop();
        _mainAreaStateMachine.EnterRegistrationStatus();
    },
        // System Recovery:
        []()
        {
            if ( SupportFunctionsLock::IsLocked() )
            {
                _supportPasscodeScreen.EnterFromTop();
                _mainAreaStateMachine.EnterSupportPasscodeForSystemRecovery();
            }
            else
            {
                _enterSetupWarningScreen.EnterFromTop();
                _mainAreaStateMachine.EnterSystemRecoveryWarning();
            }
        },
        // Update Registration:
        []()
        {
            _updateRegistrationScreen.EnterFromTop();
            _mainAreaStateMachine.EnterUpdateRegistration();
        },
};
RegistrationStatusScreen MainAreaManager::_registrationStatusScreen;

EnterSetupWarningScreen MainAreaManager::_enterSetupWarningScreen
{
    // Confirm:
    []()
    {
        switch ( _mainAreaStateMachine.GetState() )
        {
        case MainAreaSTM::State::SystemRecoveryWarning:
            _systemRecoveryScreen.EnterFromTop();
            break;
        case MainAreaSTM::State::ReplacementConfirmationWarning:
            _replacementConfirmationProgressScreen.EnterFromTop();
            break;
        case MainAreaSTM::State::AutomaticSoftwareUpdateWarning:
        case MainAreaSTM::State::RetryAutomaticSoftwareUpdateWarning:
            _softwareUpdateProgressScreen.SetForSystemSoftwareUpgrade( false );
            _softwareUpdateProgressScreen.EnterFromTop();
            break;
        case MainAreaSTM::State::JetSetupWarning:
            _jetSetupScreen.EnterFromTop();
            break;
        default:
            // Unhandled Support Pass-code exit condition
            _DEBUG_ASSERT_( false );
            break;
        }
        _mainAreaStateMachine.WarningAcknowledged();
    },
    // Exit:
    []() { _mainAreaStateMachine.Exit(); }
};

SystemRecoveryScreen MainAreaManager::_systemRecoveryScreen
{
    // Confirm or Exit:
    []()
    {
        _mainAreaStateMachine.ConfirmOrExit();
    }
};

UnitReplacementScreen MainAreaManager::_unitReplacementScreen
{
    // Missing Unit List:
    []()
    {
        _missingUnitListScreen.EnterFromTop();
        _mainAreaStateMachine.EnterMissingUnitList();
    },
    // Unexpected Unit List:
    []()
    {
        _unexpectedUnitListScreen.EnterFromTop();
        _mainAreaStateMachine.EnterUnexpectedUnitList();
    },
        // Moved Unit List:
        []()
        {
            _movedUnitListScreen.EnterFromTop();
            _mainAreaStateMachine.EnterMovedUnitList();
        },
        // Retry Software Compatibility:
        []()
        {
            _softwareCompatibilityScreen.EnterFromTop();
            _mainAreaStateMachine.EnterRetrySoftwareCompatibility();
        },
            // Replacement Confirmation List:
            []()
            {
                _replacementConfirmationListScreen.EnterFromTop();
                _mainAreaStateMachine.EnterReplacementConfirmationList();
            },
};

MissingUnitListScreen MainAreaManager::_missingUnitListScreen;
UnexpectedUnitListScreen MainAreaManager::_unexpectedUnitListScreen;
MovedUnitListScreen MainAreaManager::_movedUnitListScreen;

ReplacementConfirmationListScreen MainAreaManager::_replacementConfirmationListScreen
{
    // Confirm Replacement:
    []( HJTypes::GUID28 boundUnitGUID,
        HJTypes::GUID28 replacementUnitGUID )
    {
        // PENDING: Not implementing Replacement Confirmation HMI for Buller.
        // Go straight to performing the replacement.
        // Configure it now so when we get to it it's set up correctly:
        _replacementConfirmationProgressScreen.Configure( boundUnitGUID, replacementUnitGUID );
        if ( SupportFunctionsLock::IsLocked() )
        {
            _supportPasscodeScreen.EnterFromTop();
            _mainAreaStateMachine.EnterSupportPasscodeForReplacementConfirmation();
        }
        else
        {
            _enterSetupWarningScreen.EnterFromTop();
            _mainAreaStateMachine.EnterReplacementConfirmationWarning();
        }
    },
    // Confirm Swap:
    []( HJTypes::GUID28 boundUnitGUID,
        HJTypes::GUID28 replacementUnitGUID )
    {
        // PENDING: Not implementing Swap Confirmation HMI for Buller.
        // Go straight to performing the replacement.
        // Configure it now so when we get to it it's set up correctly:
        _replacementConfirmationProgressScreen.Configure( boundUnitGUID, replacementUnitGUID );
        if ( SupportFunctionsLock::IsLocked() )
        {
            _supportPasscodeScreen.EnterFromTop();
            _mainAreaStateMachine.EnterSupportPasscodeForReplacementConfirmation();
        }
        else
        {
            _enterSetupWarningScreen.EnterFromTop();
            _mainAreaStateMachine.EnterReplacementConfirmationWarning();
        }
    }
};

ReplacementConfirmationProgressScreen MainAreaManager::_replacementConfirmationProgressScreen
{
    // Confirm or Exit:
    []()
    {
        _mainAreaStateMachine.ConfirmOrExit();
    }
};

UpdateRegistrationScreen MainAreaManager::_updateRegistrationScreen
{
    // Registration OK:
    []()
    {
        // This can occur on the initial Refresh, so double check if we should act:
        if ( _mainAreaStateMachine.GetState() == MainAreaSTM::State::UpdateRegistration )
        {
            _registrationStatusScreen.EnterFromTop();
            _mainAreaStateMachine.EnterRegistrationStatus();
        }
    }
};

SoftwareCompatibilityScreen MainAreaManager::_softwareCompatibilityScreen
{
    // Software OK:
    []()
    {
        _unitReplacementScreen.EnterFromTop();
        _mainAreaStateMachine.EnterUnitReplacement();
    },
    // Confirm Automatic Update:
    []()
    {
        if ( SupportFunctionsLock::IsLocked() )
        {
            _supportPasscodeScreen.EnterFromTop();
            _mainAreaStateMachine.EnterSuportPasscodeForAutomaticSoftwareUpdate();
        }
        else
        {
            _enterSetupWarningScreen.EnterFromTop();
            _mainAreaStateMachine.EnterAutomaticSoftwareUpdateWarning();
        }
    },
        // Exit:
        []() { _mainAreaStateMachine.Exit(); }
};

SoftwareUpdateProgressScreen MainAreaManager::_softwareUpdateProgressScreen
{
    // Confirm for unit replacement:
    []()
    {
        _unitReplacementScreen.EnterFromTop();
        _mainAreaStateMachine.EnterUnitReplacement();
    },
    // Confirm for system upgrade:
    []()
    {
        _mainAreaStateMachine.EnterHome();
    }
};

ClearElectricalSystemFaultsConfirmationScreen MainAreaManager::_clearElectricalSystemFaultsConfirmationScreen
{
    // Confirm:
    []()
    {
        _alarmMenuScreen.EnterFromTop();
        _mainAreaStateMachine.ConfirmClearElectricalSystemFaults();
    }
};

ShoreChargingScreen MainAreaManager::_shoreChargingScreen;


MenuScreen* const MainAreaManager::_pmenuScreens[] =
{
    &_mainMenuScreen,
    &_alarmMenuScreen,
    &_systemMenuScreen,
    &_activeAlarmListScreen,
    &_activeFaultListScreen,
    &_unitFaultListScreen,
    &_nodeFaultListScreen,
    &_wifiSettingsScreen,
    &_supportPasscodeScreen,
    &_vesselSettingsMenuScreen,
    &_adjustmentListScreen,
    &_adjustmentScreen,
    &_propulsionSettingsMenuScreen,
    &_propulsionSettingCategoryListScreen,
    &_propulsionAdjustmentListScreen,
    &_ntuCANTerminationWarningScreen,
    &_ntuCANTerminationScreen,
    &_jetSetupScreen,
    &_jetSetupSummaryScreen,
    &_repairMenuScreen,
    &_registrationStatusScreen,
    &_enterSetupWarningScreen,
    &_systemRecoveryScreen,
    &_unitReplacementScreen,
    &_missingUnitListScreen,
    &_unexpectedUnitListScreen,
    &_movedUnitListScreen,
    &_replacementConfirmationListScreen,
    &_replacementConfirmationProgressScreen,
    &_updateRegistrationScreen,
    &_softwareCompatibilityScreen,
    &_softwareUpdateProgressScreen,
    &_diagnosticMenuScreen,
    &_diagnosticSubMenuScreen,
    &_diagnosticListScreen,
    &_remoteBackupHelpScreen,
    &_remoteBackupConfirmationScreen,
    &_remoteBackupFeedbackScreen,
    &_clearElectricalSystemFaultsConfirmationScreen,
    &_unitReplacementUnavailableScreen,
    &_propulsionLineDiagnosticMenuScreen,
    &_propulsionLineDiagnosticSubMenuScreen,
    &_propulsionLineDiagnosticListScreen,
    &_shoreChargingScreen
};

SettingsModel::SettingType MainAreaManager::_currentSettingScreen = SettingsModel::SettingType::None;

// Class Implementation

void MainAreaManager::Init()
{
    // Note it is important _initialised is set before attempting to set the home state
    _initialised = true;

    switch ( OperatingConditionManager::OperatingCondition() )
    {
    case AVX3Types::OperatingCondition::FullyOperational:
    case AVX3Types::OperatingCondition::OperationalWithNonCriticalFaults:
        _mainAreaStateMachine.SetParticipating( true );
        break;
    case AVX3Types::OperatingCondition::NonFunctional:
    case AVX3Types::OperatingCondition::NonParticipating:
    default:
        _mainAreaStateMachine.SetParticipating( false );
        break;
    }

    _mainAreaStateMachine.CheckHome();

    // Send the initial Refresh for all screens
    InControlFeedbackScreen::Refresh();
    NotInControlInputScreen::Refresh();
    NotInRemotePropulsionLineScreen::Refresh();
    ThreeAxisInControlFeedbackScreen::Refresh();
    ThreeAxisNotInControlInputScreen::Refresh();
    SetPointTrackingScreen::Refresh();
    VirtualAnchorScreen::Refresh();
    HeadingAndVelocityScreen::Refresh();
    InControlFeedbackScreenWithBattery::Refresh();

    for ( MenuScreen* pmenuScreen : _pmenuScreens )
    {
        pmenuScreen->Refresh();
    }
}

void MainAreaManager::Configure( uint8_t propulsionLineCount, uint8_t threeAxisControlSetCount, bool shoreChargingIsFitted )
{
    // Engine Sync is only Fitted if there is more than one propulsion line.
    _vesselSettingsMenuScreen.EngineSyncAdjustment().IsFitted = propulsionLineCount > 1;
    // Three Axis Gain is only Fitted if there is at least one three axis control set.
    _vesselSettingsMenuScreen.ThreeAxisGainAdjustment().IsFitted = threeAxisControlSetCount > 0;

    _vesselSettingsMenuScreen.Refresh();

    // Set diagnostic menu items.
    // PENDING: BT: No bow thruster support yet. Update this to Context::BowThrusterCount().
    static constexpr uint_fast8_t BowThrusterCount = 0;
    _diagnosticMenuScreen.SetMenuItems( Context::PropulsionLineCount(),
                                        SDUDisplayParameters::PropulsionType(),
                                        BowThrusterCount, shoreChargingIsFitted );
}

void MainAreaManager::HandleNewParametersLoaded()
{
    _alarmMenuScreen.Configure( _allowAccessToClearElectricalSystemFaults &&
                                SDUDisplayParameters::ElectricalSystemFaultClearingIsFitted(),
                                ElectricalSystemLookup::ElectricalSystemScopes() );
}

void MainAreaManager::HandlePropulsionLineModeUpdated( SystemModels::AVX3::PropulsionLine& propulsionLine,
                                                       const SystemModels::AVX3::SourceEvents& eventFlags )
{
    CheckPropulsionLines();
}

void MainAreaManager::CheckPropulsionLines()
{
    // If any of the known PropulsionLines are in backup, local, or throttle shutdown, or have an engine or electric machine
    // in local, the indicators must show so.
    SystemModel& systemModel = DisplayModelManager::Instance().SystemModel();
    const auto& propulsionLines = systemModel.PropulsionLines();
    const bool anyNotInRemote = std::any_of( propulsionLines.begin(), propulsionLines.end(),
                                             []( const auto& iterator )
                                             {
                                                 const PropulsionLine& propulsionLine = iterator.Item();
                                                 const auto mode = propulsionLine.Mode().Value( AVX3Types::PropulsionLineMode::Unknown );
                                                 return ( ( mode == AVX3Types::PropulsionLineMode::Backup ) ||
                                                          ( mode == AVX3Types::PropulsionLineMode::Local ) ||
                                                          ( mode == AVX3Types::PropulsionLineMode::ThrottleShutdown ) ||
                                                          ( mode == AVX3Types::PropulsionLineMode::Direct ) ||
                                                          ( propulsionLine.Engine() != nullptr &&
                                                            propulsionLine.Engine()->InLocal().Equals( true ) ) ||
                                                          ( propulsionLine.ElectricMachineInLocal().Equals( true ) ) );
                                             } );

    _mainAreaStateMachine.SetAnyNotInRemote( anyNotInRemote );
    _mainAreaStateMachine.CheckHome();
}

void MainAreaManager::HandleInControlSetUpdated( SystemModels::AVX3::RemoteController& remoteController,
                                                 const SystemModels::AVX3::SourceEvents& eventFlags )
{
    // Only follow our current Leader...
    // Updates can only come from a Bound Unit - no need to check for BoundUnit() == nullptr
    if ( !MembershipManager::IsLastSeenLeader( *remoteController.BoundUnit() ) )
    {
        return;
    }

    bool isEngineeringStation = false;
    bool inControl = true;

    if ( const auto inControlSet = remoteController.InControlSetContext().Latched();
         eventFlags.LatchedSourceUpdated && inControlSet.has_value() )
    {
        if ( SDUDisplay::NodeRecordExists() )
        {
            const auto area = SDUDisplay::Context().Local.AreaIndex;
            const auto controlStation = SDUDisplay::Context().LocalOperatingPosition.ControlStationIndex;
            const auto operatingPosition = SDUDisplay::Context().LocalOperatingPosition.OperatingPositionIndex;

            inControl = inControlSet.value().OperatingPositionMatches( area, controlStation, operatingPosition );

            if ( Context::IsBoundToOperatingPosition() )
            {
                // Only allow access into the Adjustments Menus when in control
                _allowAccessToAdjustments = inControl;
                // Clear Electrical System Faults is allowed at all Operating Positions at the In Control Station
                _allowAccessToClearElectricalSystemFaults = inControlSet.value().ControlStationMatches( area, controlStation );
                isEngineeringStation = false;
            }
            else
            {
                // Can't be In Control if we're not bound to a Control Station
                // However, that means we're at an Engineering Station, which can ALWAYS do Adjustments
                // and Clear Electrical System Faults (if fitted)
                _allowAccessToAdjustments = true;
                _allowAccessToClearElectricalSystemFaults = true;
                isEngineeringStation = true;
            }

            _mainAreaStateMachine.SetInControl( inControl );
            _mainAreaStateMachine.SetControlSetTypeIsStandard( inControlSet.value().Type() == HJTypes::ControlSetType::Standard );
            _mainAreaStateMachine.SetControlSetTypeIsThreeAxis( inControlSet.value().Type() == HJTypes::ControlSetType::ThreeAxis );
            // If it's not one of these two, it will be 'Targeted'
        }
        else
        {
            // Don't update when not bound, but also don't allow Adjustments or Clear Electrical System Faults
            _allowAccessToAdjustments = false;
        }
    }
    else
    {
        // Allow access until we know someone else is in control.
        _allowAccessToAdjustments = true;
        _mainAreaStateMachine.SetInControl( false );
        // But not to Clear Electrical System Faults - the VCU won't handle the request if we're not in control
        // so its misleading to make the option available
        _allowAccessToClearElectricalSystemFaults = false;
    }

    // Adjustment Menus can be disabled from the parameter but not the shortcut.
    _mainMenuScreen.SetEnableAdjustmentMenus( _allowAccessToAdjustments &&
                                              SDUDisplayParameters::AdjustmentsMenuIsEnabled() );
    DisplayButtonManager::SetAdjustmentShortcutAvailability( _allowAccessToAdjustments );

    // Backup Control shortcut is available when inControl and for CCU systems only.
    // EngineeringStation SDU's should also hide the RemoteBackupControlButton availability
    DisplayButtonManager::SetRemoteBackupControlAvailability( inControl && SDUDisplayParameters::SDUBackupIsFitted() && !isEngineeringStation );

    _alarmMenuScreen.Configure( _allowAccessToClearElectricalSystemFaults &&
                                SDUDisplayParameters::ElectricalSystemFaultClearingIsFitted(),
                                ElectricalSystemLookup::ElectricalSystemScopes() );

    if ( ( !_allowAccessToAdjustments ) && _mainAreaStateMachine.InAdjustmentMenu() )
    {
        _mainAreaStateMachine.EnterHome();
    }

    if ( !_allowAccessToClearElectricalSystemFaults &&
         ( _mainAreaStateMachine.GetState() == MainAreaSTM::State::ClearElectricalSystemFaultsConfirmation ) )
    {
        _mainAreaStateMachine.EnterHome();
    }

    _mainAreaStateMachine.CheckHome();
}

void MainAreaManager::HandleControlMethodUpdated( SystemModels::AVX3::RemoteController& remoteController,
                                                  const SystemModels::AVX3::SourceEvents& eventFlags )
{
    // Only follow our current Leader...
    // Updates can only come from a Bound Unit - no need to check for BoundUnit() == nullptr
    if ( !MembershipManager::IsLastSeenLeader( *remoteController.BoundUnit() ) )
    {
        return;
    }

    // PENDING: Check if this is the correct behaviour
    const auto controlMethod = remoteController.ControlMethod().Value( HJTypes::ControlMethod::DirectSurface );
    _mainAreaStateMachine.SetControlMethodIsDirectSurface( controlMethod == HJTypes::ControlMethod::DirectSurface );

    _mainAreaStateMachine.CheckHome();
}

void AVX3::MainAreaManager::HandleRemoteBackupControlUpdated( SystemModels::AVX3::RemoteDemandController& remoteDemandController,
                                                              const SystemModels::AVX3::SourceEvents& eventFlags )
{
    // Only follow our current Leader...
    if ( MembershipManager::IsLastSeenLeader( *remoteDemandController.BoundUnit() ) )
    {
        if ( !SDUDisplayParameters::SDUBackupIsFitted() )
        {
            return;
        }

        // Only follow our current Leader...
        if ( MembershipManager::IsLastSeenLeader( *remoteDemandController.BoundUnit() ) )
        {
            HamJet::Models::System::PropulsionLineSpecific<bool> remoteBackupIsActive( false );
            for ( auto& iterator : DisplayModelManager::Instance().SystemModel().PropulsionLines() )
            {
                auto location = iterator.Item().BoundLocation();
                remoteBackupIsActive[location] = remoteDemandController.RemoteBackupControllerIsActive( location ).Value( false );
            }

            auto portInBackup = remoteBackupIsActive[HJTypes::PropulsionLineLocation::PortOuter];
            auto stbdInBackup = remoteBackupIsActive[HJTypes::PropulsionLineLocation::StarboardOuter];
            auto centreInBackup = remoteBackupIsActive[HJTypes::PropulsionLineLocation::Centre];

            _mainAreaStateMachine.SetRemoteInBackup( portInBackup || stbdInBackup || centreInBackup );

            if ( InBackupControlConfirmationScreen() )
            {
                _remoteBackupConfirmationScreen.HandleRemoteBackupIsActiveUpdated( portInBackup || stbdInBackup || centreInBackup );
            }
            else if ( const auto screen = _mainAreaStateMachine.GetState();
                      ( screen == MainAreaSTM::State::RemoteBackupInControlFeedback ||
                        screen == MainAreaSTM::State::RemoteBackupNotInControlFeedback ) )
            {
                _remoteBackupFeedbackScreen.HandleRemoteBackupIsActiveUpdated( portInBackup, stbdInBackup, centreInBackup );
            }
            else
            {
                // do nothing. Other screens don't need this
            }

            _mainAreaStateMachine.CheckHome();
        }
    }
}

void MainAreaManager::HandleVesselOpenLoopControlUpdated( SystemModels::AVX3::RemoteDemandController& remoteDemandController,
                                                          const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags )
{
    // PENDING - Why does this method ignore expiries, but not check that the message is from the Leader like
    // most of the other handlers in this class that handle updaes from the vessel controller?

    // Only interested in Updates (ignore Expiries)
    if ( !eventFlags.LatchedSourceUpdated )
    {
        return;
    }

    MainAreaSTM::State screen = _mainAreaStateMachine.GetState();
    if ( screen == MainAreaSTM::State::RemoteBackupInControlFeedback || screen == MainAreaSTM::State::RemoteBackupNotInControlFeedback )
    {
        _remoteBackupFeedbackScreen.HandleVesselOpenLoopControlUpdated( remoteDemandController.RemoteBackupSteeringInOpenLoop().Equals( true ),
                                                                        remoteDemandController.RemoteBackupReverseInOpenLoop().Equals( true ) );
    }
}

void MainAreaManager::HandleEnergyStorageSystemStatusUpdated( SystemModels::AVX3::EnergyStorageSystem& ess,
                                                              const SystemModels::AVX3::SourceEvents& eventFlags )
{
    // The SDU System Model contains both the Aggregated ESS Status provided by the vessel controller,
    // which is also our leader, AND the individual ESS System. We need both for the GUI!

    // We only want to follow updates from the vessel controller which is currently our leader.
    // Updates can only come from a Bound Unit - no need to check for BoundUnit() == nullptr
    if ( MembershipManager::IsLastSeenLeader( *ess.BoundUnit() ) )
    {
        UpdateAggregatedEnergyStorageSystemStatus( &ess );
    }

    // For the individual ESS Status we need to check all possible Electrical System Interfaces,
    // and use the first that has functional values. It's easier to do that on Tick
}

void MainAreaManager::HandleElectricalSystemStatusUpdated( const SystemModels::AVX3::ElectricalSystem& electricalSystem,
                                                           const SystemModels::AVX3::SourceEvents& eventFlags )
{
    // The SDU System Model only has the Combined ESS Status which is provided by the vessel controller,
    // which is also our leader. We only want to follow updates from the vessel controller which is
    // currently our leader.
    // Updates can only come from a Bound Unit - no need to check for BoundUnit() == nullptr
    if ( !MembershipManager::IsLastSeenLeader( *electricalSystem.BoundUnit() ) )
    {
        return;
    }
    UpdateAggregatedShoreChargingInletStatus( &electricalSystem );
}

void MainAreaManager::HandleControlModeAndActionUpdated( SystemModels::AVX3::RemoteController& remoteController,
                                                         const SystemModels::AVX3::SourceEvents& eventFlags )
{
    // PENDING - Why doesn't this method check that the message is from the Leader like
    // most of the other handlers in this class that handle updaes from the vessel controller?

    // PENDING: Check if this is the correct behaviour (set false on non-Functional)
    _mainAreaStateMachine.SetControlModeIsVirtualAnchor( remoteController.ControlMode().Equals( HJTypes::ControlMode::VirtualAnchor ) );
    _mainAreaStateMachine.SetControlModeIsHeadingAndVelocity( remoteController.ControlMode().Equals( HJTypes::ControlMode::HeadingAndVelocity ) ||
                                                              remoteController.ControlMode().Equals( HJTypes::ControlMode::HeadingAndSurgeThrust ) ||
                                                              remoteController.ControlMode().Equals( HJTypes::ControlMode::YawThrustAndVelocity ) );
    _mainAreaStateMachine.SetControlActionIsHolding( remoteController.ControlAction().Equals( HJTypes::ControlAction::Holding ) );

    _mainAreaStateMachine.CheckHome();
}

// PENDING:(WLF:) CAP: THIS CAN GO AWAY WITH CAPS2!!! This should really be a Parameter - but the only reason it isn't was to avoid having
// a new PG with ONE bool in it ONLY! With the change to the node-centric design instead of the PG-centric design this limitation no longer
// exists - we can add a single Parameter without it needing to belong to a gorilla group of other (potentially unwanted) Parameters...
// If/When we get back to CAPS2 REPLACE 'Night-Vision Mode Is Available' WITH A PARAMETER (same as VCU/CCU).
void MainAreaManager::HandleRemoteAvailabilityUpdated( SystemModels::AVX3::RemoteController& remoteController,
                                                       const SystemModels::AVX3::SourceEvents& eventFlags )
{
    const bool nightVisionIsAvailable = remoteController.NightVisionModeIsAvailable().Value( false );
    const bool changed = _vesselSettingsMenuScreen.NightVisionAdjustment().IsFitted != nightVisionIsAvailable;
    _vesselSettingsMenuScreen.NightVisionAdjustment().IsFitted = nightVisionIsAvailable;

    if ( changed )
    {
        // Need to re-populate this Screen as the Night Vision Adjustment has just appeared or disappeared...
        _vesselSettingsMenuScreen.Populate();
        // ... and do a redraw in case we're on that screen
        UpdateMainArea();
    }
}

void MainAreaManager::HandleRemoteElectricalSystemControlAvailabilityUpdated( SystemModels::AVX3::RemoteController& remoteController,
                                                                              const SystemModels::AVX3::SourceEvents& eventFlags )
{
    // Updates can only come from a Bound Unit - no need to check for BoundUnit() == nullptr
    if ( !MembershipManager::IsLastSeenLeader( *remoteController.BoundUnit() ) )
    {
        return;
    }
    // Shore Charging Start/Stop:
    {
        static bool startWasAvailable = false;
        static bool stopWasAvailable = false;

        const bool startIsAvailable = remoteController.ShoreChargingStartIsAvailable().Value( false );
        const bool stopIsAvailable = remoteController.ShoreChargingStopIsAvailable().Value( false );

        // We expect that only one of Start or Stop will be available at any time.
        // There is only one button on the shore charging screen. If for some reason the RemoteController
        // does set both StopIsAvailable and StartIsAvailable true, then we prioritise the Stop button
        // as being able to stop charging is more important from a safety point of view than starting.
        if ( stopIsAvailable )
        {
            _shoreChargingScreen.SetActiveButton( ShoreChargingScreen::Button::Stop );
            _shoreChargingViewModel.SetButtonText( "Stop" );
            _shoreChargingViewModel.SetButtonIsAvailable( true );
        }
        else if ( startIsAvailable )
        {
            _shoreChargingScreen.SetActiveButton( ShoreChargingScreen::Button::Start );
            _shoreChargingViewModel.SetButtonText( "Start" );
            _shoreChargingViewModel.SetButtonIsAvailable( true );
        }
        else
        {
            // Even if Start isn't available, we still set the button text to "Start" because we want
            // to show a disabled Start button
            _shoreChargingScreen.SetActiveButton( ShoreChargingScreen::Button::None );
            _shoreChargingViewModel.SetButtonText( "Start" );
            _shoreChargingViewModel.SetButtonIsAvailable( false );
        }
        if ( startWasAvailable != startIsAvailable ||
             stopWasAvailable != stopIsAvailable )
        {
            _shoreChargingViewModel.Refresh();
        }
        stopWasAvailable = stopIsAvailable;
        startWasAvailable = startIsAvailable;
    }
    // Electric System Start/Stop:
    {
        _vesselSettingsMenuScreen.HandleRemoteElectricalSystemControlAvailabilityUpdated( remoteController );
    }
}

void MainAreaManager::HandleAdvancedControlsSetpointStatusUpdated( SystemModels::AVX3::AdvancedController& advancedController,
                                                                   const SystemModels::AVX3::SourceEvents& eventFlags )
{
    _mainAreaStateMachine.SetIsTrackingSetPoint( advancedController.SetpointType().NotEquals( HJTypes::SetpointType::None ) );
    _mainAreaStateMachine.CheckHome();
}

void MainAreaManager::HandleCANTerminationStatusUpdated()
{
    _ntuCANTerminationScreen.UpdateNTUCANTermination();
}


void MainAreaManager::Tick()
{
    if ( _initialised )
    {
        _mainAreaStateMachine.CheckTimer();
        _mainAreaStateMachine.CheckHome();

        // Refresh the active screen in this Area
        // Do this first so that the active screen is updated before it is shown
        // Keep track of the prior screen so that the GUI has at least one Tick
        // to get the screen ready before it is shown
        static MainAreaSTM::State priorScreen = _mainAreaStateMachine.GetState();
        MenuScreen* pmenuScreen = GetCurrentMenuScreen();
        if ( pmenuScreen != nullptr )
        {
            pmenuScreen->Refresh();
        }

        if ( pmenuScreen != &_diagnosticListScreen && pmenuScreen != &_propulsionLineDiagnosticListScreen )
        {
            DiagnosticsMonitor::SetActiveDiagnosticScreenCategory( DiagnosticsMonitor::DiagnosticScreenCategoryNone,
                                                                   HJTypes::PropulsionLineLocation::Unknown );
        }

        // Only non-menu Screens or any special handling needs to be handled here
        MainAreaSTM::State screen = _mainAreaStateMachine.GetState();
        switch ( screen )
        {
        case MainAreaSTM::State::HomeNotParticipating:
            NotParticipatingScreen::Refresh();
            break;
        case MainAreaSTM::State::HomeWifiSettings:
            _wifiSettingsScreen.Refresh();
            break;
        case MainAreaSTM::State::HomeNotInRemote:
            NotInRemotePropulsionLineScreen::Refresh();
            break;
        case MainAreaSTM::State::HomeInControlFeedback:
            InControlFeedbackScreen::Refresh();
            break;
        case MainAreaSTM::State::HomeInControlFeedbackWithBattery:
            InControlFeedbackScreenWithBattery::Refresh();
            break;
        case MainAreaSTM::State::HomeNotInControl:
            NotInControlInputScreen::Refresh();
            break;
        case MainAreaSTM::State::MenuMain:
            // _mainMenuScreen should have already been refreshed.
            // Refresh all Screens that are previewed by the MainMenu as well:
            _alarmMenuScreen.Refresh();
            _diagnosticMenuScreen.Refresh();
            _systemMenuScreen.Refresh();
            _vesselSettingsMenuScreen.Refresh();
            _propulsionSettingsMenuScreen.Refresh();
            break;
        case MainAreaSTM::State::ThreeAxisHomeInControlFeedback:
            ThreeAxisInControlFeedbackScreen::Refresh();
            break;
        case MainAreaSTM::State::ThreeAxisHomeNotInControl:
            ThreeAxisNotInControlInputScreen::Refresh();
            break;
        case MainAreaSTM::State::HomeVirtualAnchor:
            VirtualAnchorScreen::Refresh();
            break;
        case MainAreaSTM::State::HomeSetPointTracking:
            SetPointTrackingScreen::Refresh();
            break;
        case MainAreaSTM::State::HomeHeadingAndVelocity:
            HeadingAndVelocityScreen::Refresh();
            break;
        case MainAreaSTM::State::HomeNotTracking:
            // The same as the normal Three Axis In Control Home Screen
            ThreeAxisInControlFeedbackScreen::Refresh();
            break;
        case MainAreaSTM::State::RemoteBackupNotInControlFeedback:
            _remoteBackupFeedbackScreen.Refresh();
            break;
        case MainAreaSTM::State::Invalid:
        default:
            // Refresh nothing, maybe already handled by the menu screen refresh
            break;
        }

        // Individual Unit Replacement Menu Screens will request the correct type.
        // But once we're not on those screens we need to stop requesting
        if ( _mainAreaStateMachine.InUnitReplacementMenu() == false )
        {
            UnitReplacementStatusManager::SetRequest( UnitReplacementStatusManager::RequestType::None );
        }

        _mainViewModel.SetExternalProgrammingIsInProgress( _externalProgrammingIsInProgress ? 1U : 0U );

        // When vessel indication is disabled, set to night vision mode
        _mainViewModel.SetNightVisionModeIsEnabled( !Indicator::IndicationIsEnabled() );

        // Lamp test is unavailable when indication is disabled
        _lampTestScreen.SetLampTestIsAvailable( Indicator::IndicationIsEnabled() );

        // SplashScreen changes on Binding and on 'Indication' change
        NotParticipatingScreen::SetSplashScreen( SplashScreenSelector::PathToSplashScreenImage() );

        _mainViewModel.Refresh();

        UpdateWifiIndicator();
        UpdateEnergyStorageSystemStatus();

        // Don't refresh the MainArea ViewModel on the same tick as a screen change
        if ( priorScreen == screen )
        {
            _mainAreaViewModel.Refresh();
        }
        priorScreen = screen;

        // Always refresh the WiFi and Battery Status Indicators and the Standard Control Set Screen
        _wifiIndicatorViewModel.Refresh();

        // Refresh all battery status view models
        for ( auto& battery : _batteryStatusViewModels )
        {
            battery.Refresh();
        }
        _aggregatedBatteryStatusViewModel.Refresh();
        _shoreChargingViewModel.Refresh();
        _standardControlSetScreen.Refresh();
    }
}

void MainAreaManager::HandleMainAreaSTMStateChanged( AVX3::MainAreaSTM::State previous, AVX3::MainAreaSTM::State current )
{
    // The menu screens only have to know if there was a change
    if ( previous != current )
    {
        // Special handling for going to the Main Menu from Home.
        if ( ( _mainAreaStateMachine.SubstateOfHome( previous ) ) && ( _mainAreaStateMachine.SubstateOfMenu( current ) ) )
        {
            _mainMenuScreen.EnterFromTop();
        }
        // Special handling for entering/leaving the password protected Settings screens
        if ( ( previous == MainAreaSTM::State::WifiSettings ) || ( previous == MainAreaSTM::State::NTUCANTermination ) )
        {
            SupportFunctionsLock::StartLockTimer();
        }
        if ( ( current == MainAreaSTM::State::WifiSettings ) || ( current == MainAreaSTM::State::NTUCANTermination ) )
        {
            SupportFunctionsLock::CancelLockTimer();
        }
        if ( previous == MainAreaSTM::State::NTUCANTermination )
        {
            NTUCANTerminationController::SetActive( false );
        }

        // Special handling for exiting a Lamp Test screen (to ensure any Lamp Test is cancelled
        if ( previous == MainAreaSTM::State::LampTest )
        {
            _lampTestScreen.CancelRunningTest();
        }

        if ( SDUDisplayParameters::SDUBackupIsFitted() )
        {
            if ( previous == MainAreaSTM::State::BackupControlConfirmation ||
                 previous == MainAreaSTM::State::BackupControlHelp ||
                 previous == MainAreaSTM::State::RemoteBackupInControlFeedback )
            {
                BackupScreenBase::ResetButtonFunctions();
            }

            if ( current == MainAreaSTM::State::BackupControlConfirmation )
            {
                // Handling when moving into BackupControlConfirmation.
                _remoteBackupConfirmationScreen.EnterFromTop();
            }
            else if ( current == MainAreaSTM::State::RemoteBackupInControlFeedback )
            {
                // Handling when the state change into RemoteBackupInControlFeedback. This guarantee that Button Functions are correctly
                //  set to the Screen purpose.
                _remoteBackupFeedbackScreen.EnterFromTop();
            }
            else
            {
            }

            // Notify other classes whether we are showing the Backup Control Confirmation or Help Screen
            MainAreaInBackupScreen( current == MainAreaSTM::State::BackupControlConfirmation || current == MainAreaSTM::State::BackupControlHelp );
        }
    }

    if ( _mainAreaStateMachine.SubstateOfMenu( current ) )
    {
        // Artificially expire the timer, we've gone into a menu and when we come back out we expect to be on the proper
        // screen
        _mainAreaStateMachine.ExpireTimer();
    }

    // We want to make sure things are up to date even on re-entrant transitions
    UpdateMainArea();
}

void MainAreaManager::HandleMainAreaSTMSignal( AVX3::MainAreaSTM::Signal signal )
{
    // Do nothing
}

void MainAreaManager::HandleOperatingConditionSTMStateChanged( const OperatingConditionSTM* psignallingSTM,
                                                               OperatingConditionSTM::State previous, OperatingConditionSTM::State current )
{
    (void)previous;
    if ( _initialised )
    {
        bool participating = psignallingSTM->SubstateOfOperational( current );
        _mainAreaStateMachine.SetParticipating( participating );
        _mainAreaStateMachine.CheckHome();
    }
}

void MainAreaManager::HandleDisplayButtonEvent( HJTypes::ButtonEvent buttonEvent, DisplayButtonManager::Function function )
{
    auto AdjustmentShortcutButtonPressed = []( const DisplayButtonManager::Function function )
    {
        // Walk down to the correct Adjustment for the given shortcut. Does nothing if the function isn't correctly handled here yet.
        auto* pcategory = GetAdjustmentCategory( function );
        auto* padjustment = GetAdjustmentShortcut( function );
        if ( pcategory != nullptr &&
             padjustment != nullptr )
        {
            _adjustmentListScreen.Configure( *pcategory );
            _adjustmentListScreen.EnterFromTop();
            _adjustmentScreen.Configure( *padjustment );
            _currentSettingScreen = SettingsModel::SettingType::Adjustment;
            _adjustmentScreen.EnterFromTop();
            _mainAreaStateMachine.AdjustmentListShortcutPressed();
        }
    };

    if ( ( buttonEvent == HJTypes::ButtonEvent::ShortPress ) || ( buttonEvent == HJTypes::ButtonEvent::LongPress ) )
    {
        switch ( function )
        {
        case DisplayButtonManager::Function::NavigateSelect:
            // Do nothing on long press (release after hold)
            if ( buttonEvent == HJTypes::ButtonEvent::ShortPress )
            {
                // A short press is select.
                ProcessButtonPress( MenuScreen::ButtonPress::Select, []() { _mainAreaStateMachine.EnterMenu(); } );
            }
            break;
        case DisplayButtonManager::Function::EngineIdleAdjustmentShortcut:
        case DisplayButtonManager::Function::ThreeAxisGainAdjustmentShortcut:
            //#8632 - In entering adjustment from shortcut, it would be preferable for "Back" to go directly back to the previous screen
            _backButtonDirectToHome = true;

            AdjustmentShortcutButtonPressed( function );
            break;
        case DisplayButtonManager::Function::NightVisionAdjustmentShortcut:

            //#8632 - In entering adjustment from shortcut, it would be preferable for "Back" to go directly back to the previous screen
            _backButtonDirectToHome = true;

            if ( InBackupControlFeedbackScreen() )
            {
                // When in Backup Screen, handle Softkey3 button press. This takes care of things it need to do in transition to NightVision Menu.
                ProcessButtonPress( MenuScreen::ButtonPress::Softkey3 );

                UpdateMainArea();
            }
            AdjustmentShortcutButtonPressed( function );
        break;
        case DisplayButtonManager::Function::ShoreChargingScreenShortcut:
            _backButtonDirectToHome = true;
            _mainAreaStateMachine.ShoreChargingShortcutPressed();
            break;
        case DisplayButtonManager::Function::RemoteBackupToHelpScreen:
        case DisplayButtonManager::Function::RemoteBackupSwitchToRPMControl:
        case DisplayButtonManager::Function::RemoteBackupSwitchToRevControl:
            ProcessButtonPress( MenuScreen::ButtonPress::Softkey4 );
            break;
        case DisplayButtonManager::Function::RemoteBackupExitToHomeScreen:
            ProcessButtonPress( MenuScreen::ButtonPress::Softkey0 );
            break;
        case DisplayButtonManager::Function::RemoteBackupExitGearboxSelect:
        case DisplayButtonManager::Function::RemoteBackupToGearboxSelect:
        case DisplayButtonManager::Function::RemoteBackupToGearboxNVISSelect:
            ProcessButtonPress( _remoteBackupFeedbackScreen.GearboxControlSoftkey() );
            break;
        case DisplayButtonManager::Function::RemoteBackupToConfirmationScreen:
            _remoteBackupConfirmationScreen.EnterFromTop();
            _mainAreaStateMachine.RemoteBackupControlPressed();
            break;
        case DisplayButtonManager::Function::Back:
            _mainAreaStateMachine.BackPressed();
            break;
        case DisplayButtonManager::Function::BackToHomeScreen:
            _backButtonDirectToHome = false;
            _mainAreaStateMachine.EnterHome();
            break;
        case DisplayButtonManager::Function::NavigateUp:
            ProcessButtonPress( MenuScreen::ButtonPress::NavUp );
            break;
        case DisplayButtonManager::Function::NavigateDown:
            ProcessButtonPress( MenuScreen::ButtonPress::NavDown );
            break;
        default:
            break;
        }
    }
    else if ( buttonEvent == HJTypes::ButtonEvent::Held && function == DisplayButtonManager::Function::NavigateSelect )
    {
        _backButtonDirectToHome = false;

        // Stay home while the button is being held
        _mainAreaStateMachine.EnterHome();
    }
}


void MainAreaManager::SetExternalProgrammingIsInProgress( bool state )
{
    if ( !_externalProgrammingIsInProgress )
    {
        _wifiSettingsScreen.EnterFromTop();
    }
    _mainAreaStateMachine.SetExternalProgrammingIsInProgress( state );
    _externalProgrammingIsInProgress = state;
}

bool MainAreaManager::SoftButtonIsAvailable( DisplayButtonManager::Function softFunction )
{
    if ( _mainAreaStateMachine.GetState() == MainAreaSTM::State::HomeNotParticipating )
    {
        return false;
    }

    switch ( softFunction )
    {
    case DisplayButtonManager::Function::EngineIdleAdjustmentShortcut:
    case DisplayButtonManager::Function::ThreeAxisGainAdjustmentShortcut:
    case DisplayButtonManager::Function::NightVisionAdjustmentShortcut:
        return _allowAccessToAdjustments;
    case DisplayButtonManager::Function::ShoreChargingScreenShortcut:
        // Shorecharging shortcut is available when incontrol, shore charging is fitted and charging plug connected
        return ( _mainAreaStateMachine.InControl() && _shoreChargingIsFitted && _shoreChargingPlugIsConnected );
    default:
        return false;
    }
}

void MainAreaManager::HandleSystemModelUpdated()
{
    _shoreChargingIsFitted = ElectricalSystemLookup::ShoreChargingIsFitted();

    // If there is a bound Energy Storage System we assume that the battery is fitted and should be shown on the GUI
    const auto& remoteControllers = DisplayModelManager::Instance().SystemModel().RemoteControllers();
    _batteryFeedbackIsFitted = std::any_of( remoteControllers.begin(), remoteControllers.end(), []( const auto& iter )
                                            {
                                                return ( iter.Item().AggregatedElectricalSystem() != nullptr );
                                            } );

    UpdateAggregatedEnergyStorageSystemStatus( nullptr );
    UpdateAggregatedShoreChargingInletStatus( nullptr );
    // We ALWAYS use the "with battery" home in control screen for hybrids, even if there is no battery feedback.
    // This gives consistency within the "AVX With Hybrid Interface" variants, and makes e.g. writing manuals easier.
    // May change in the future!
    _mainAreaStateMachine.SetUseWithBatteryFeedbackScreen( _batteryFeedbackIsFitted ||
                                                           Utilities::VesselPowerModeControlIsFitted( SDUDisplayParameters::PropulsionType() ) );
    _vesselSettingsMenuScreen.OnSystemModelUpdated();
}


void MainAreaManager::UpdateMainArea()
{
    if ( _initialised )
    {
        bool change = false;
        for ( uint_fast8_t i = 0; i < static_cast<uint_fast8_t>( DisplayButtonManager::Button::TotalButtonCount ); i++ )
        {
            change = SetButtonFunction( static_cast<DisplayButtonManager::Button>( i ) ) || change;
        }

        if ( change )
        {
            DisplayButtonManager::ButtonAvailabilityChanged();
        }

        // Determine which screen to show
        MainAreaViewModel::Screen screen = MainAreaViewModel::Screen::HomeNotParticipating;
        switch ( _mainAreaStateMachine.GetState() )
        {
        case MainAreaSTM::State::HomeNotParticipating:
            screen = MainAreaViewModel::Screen::HomeNotParticipating;
            break;
        case MainAreaSTM::State::HomeWifiSettings:
            screen = MainAreaViewModel::Screen::WifiSettings;
            break;
        case MainAreaSTM::State::HomeNotInRemote:
            screen = MainAreaViewModel::Screen::HomeNotInRemote;
            break;
        case MainAreaSTM::State::HomeInControlFeedback:
            screen = MainAreaViewModel::Screen::HomeInControl;
            break;
        case MainAreaSTM::State::HomeInControlFeedbackWithBattery:
            screen = MainAreaViewModel::Screen::HomeInControlWithBattery;
            break;
        case MainAreaSTM::State::HomeNotInControl:
            screen = MainAreaViewModel::Screen::HomeNotInControl;
            break;
        case MainAreaSTM::State::RemoteBackupNotInControlFeedback:
            screen = MainAreaViewModel::Screen::RemoteBackupFeedback;
            break;
        case MainAreaSTM::State::MenuMain:
            screen = MainAreaViewModel::Screen::MenuMain;
            break;
        case MainAreaSTM::State::MenuAlarm:
            screen = MainAreaViewModel::Screen::MenuAlarm;
            break;
        case MainAreaSTM::State::MenuSystem:
            screen = MainAreaViewModel::Screen::MenuSystem;
            break;
        case MainAreaSTM::State::ActiveAlarmList:
            screen = MainAreaViewModel::Screen::ActiveAlarmList;
            break;
        case MainAreaSTM::State::AlarmDetails:
            screen = MainAreaViewModel::Screen::AlarmDetails;
            break;
        case MainAreaSTM::State::ActiveFaultList:
            screen = MainAreaViewModel::Screen::ActiveFaultList;
            break;
        case MainAreaSTM::State::UnitFaultList:
            screen = MainAreaViewModel::Screen::UnitFaultList;
            break;
        case MainAreaSTM::State::NodeFaultList:
            screen = MainAreaViewModel::Screen::NodeFaultList;
            break;
        case MainAreaSTM::State::SupportPasscodeForAutomaticSoftwareUpdate:
        case MainAreaSTM::State::SupportPasscodeForNTUCANTermination:
        case MainAreaSTM::State::SupportPasscodeForReplacementConfirmation:
        case MainAreaSTM::State::SupportPasscodeForSystemRecovery:
        case MainAreaSTM::State::SupportPasscodeForWiFiSettings:
            // All of the "Support Pass-code For X" States are implemented by the same Screen:
            screen = MainAreaViewModel::Screen::SupportPasscode;
            break;
        case MainAreaSTM::State::WifiSettings:
            screen = MainAreaViewModel::Screen::WifiSettings;
            break;
        case MainAreaSTM::State::LampTest:
            screen = MainAreaViewModel::Screen::LampTest;
            break;
        case MainAreaSTM::State::ThreeAxisHomeInControlFeedback:
            screen = MainAreaViewModel::Screen::HomeInControlThreeAxis;
            break;
        case MainAreaSTM::State::ThreeAxisHomeNotInControl:
            screen = MainAreaViewModel::Screen::HomeNotInControlThreeAxis;
            break;
        case MainAreaSTM::State::HomeVirtualAnchor:
            screen = MainAreaViewModel::Screen::HomeVirtualAnchor;
            break;
        case MainAreaSTM::State::HomeSetPointTracking:
            screen = MainAreaViewModel::Screen::HomeSetPointTracking;
            break;
        case MainAreaSTM::State::HomeHeadingAndVelocity:
            screen = MainAreaViewModel::Screen::HomeHeadingAndVelocity;
            break;
        case MainAreaSTM::State::HomeNotTracking:
            // The same as the normal Three Axis In Control Home Screen
            screen = MainAreaViewModel::Screen::HomeInControlThreeAxis;
            break;
        case MainAreaSTM::State::MenuAdjustments:
            screen = MainAreaViewModel::Screen::MenuAdjustments;
            break;
        case MainAreaSTM::State::AdjustmentList:
            screen = MainAreaViewModel::Screen::AdjustmentList;
            break;
        case MainAreaSTM::State::Adjustment:
            screen = GetCurrentSettingScreenID();
            break;
        case MainAreaSTM::State::MenuPropulsionSettings:
            screen = MainAreaViewModel::Screen::MenuPropulsionSettings;
            break;
        case MainAreaSTM::State::PropulsionAdjustmentList:
            screen = MainAreaViewModel::Screen::PropulsionAdjustmentList;
            break;
        case MainAreaSTM::State::PropulsionAdjustment:
            screen = MainAreaViewModel::Screen::PropulsionAdjustment;
            break;
        case MainAreaSTM::State::NTUCANTermination:
            screen = MainAreaViewModel::Screen::NTUCANTermination;
            break;
        case MainAreaSTM::State::NTUCANTerminationWarning:
            screen = MainAreaViewModel::Screen::NTUCANTerminationWarning;
            break;
        case MainAreaSTM::State::PropulsionSettingCategoryList:
            screen = MainAreaViewModel::Screen::PropulsionSettingCategoryList;
            break;
        case MainAreaSTM::State::RepairMenu:
            screen = MainAreaViewModel::Screen::MenuRepair;
            break;
        case MainAreaSTM::State::RegistrationStatus:
            screen = MainAreaViewModel::Screen::RegistrationStatus;
            break;
        case MainAreaSTM::State::AutomaticSoftwareUpdateWarning:
        case MainAreaSTM::State::ReplacementConfirmationWarning:
        case MainAreaSTM::State::RetryAutomaticSoftwareUpdateWarning:
        case MainAreaSTM::State::SystemRecoveryWarning:
        case MainAreaSTM::State::JetSetupWarning:
            // These Warning States are implemented by the same "EnterSetupWarning" screen as that's all they do.
            // Note the NTUCANTerminationWarning gets its own Screen as the text is different.
            screen = MainAreaViewModel::Screen::EnterSetupWarning;
            break;
        case MainAreaSTM::State::RemoteBackupInControlFeedback:
            screen = MainAreaViewModel::Screen::RemoteBackupFeedback;
            break;
        case MainAreaSTM::State::BackupControlConfirmation:
            screen = MainAreaViewModel::Screen::RemoteBackupConfirmation;
            break;
        case MainAreaSTM::State::BackupControlHelp:
            screen = MainAreaViewModel::Screen::RemoteBackupHelp;
            break;
        case MainAreaSTM::State::SystemRecovery:
            screen = MainAreaViewModel::Screen::SystemRecovery;
            break;
        case MainAreaSTM::State::UnitReplacement:
            screen = MainAreaViewModel::Screen::UnitReplacement;
            break;
        case MainAreaSTM::State::MissingUnitList:
            screen = MainAreaViewModel::Screen::MissingUnitList;
            break;
        case MainAreaSTM::State::UnexpectedUnitList:
            screen = MainAreaViewModel::Screen::UnexpectedUnitList;
            break;
        case MainAreaSTM::State::MovedUnitList:
            screen = MainAreaViewModel::Screen::MovedUnitList;
            break;
        case MainAreaSTM::State::ReplacementConfirmationList:
            screen = MainAreaViewModel::Screen::ReplacementConfirmationList;
            break;
        case MainAreaSTM::State::UpdateRegistration:
            screen = MainAreaViewModel::Screen::UpdateRegistration;
            break;
        case MainAreaSTM::State::ReplacementConfirmationProgress:
            screen = MainAreaViewModel::Screen::ReplacementConfirmationProgress;
            break;
        case MainAreaSTM::State::SoftwareCompatibility:
        case MainAreaSTM::State::RetrySoftwareCompatibility:
            screen = MainAreaViewModel::Screen::SoftwareCompatibility;
            break;
        case MainAreaSTM::State::AutomaticSoftwareUpdateProgress:
        case MainAreaSTM::State::FullSystemUpgradeProgress:
            screen = MainAreaViewModel::Screen::AutomaticSoftwareUpdateProgress;
            break;
        case MainAreaSTM::State::JetSetupProcedureList:
            screen = MainAreaViewModel::Screen::JetSetupProcedureList;
            break;
        case MainAreaSTM::State::JetSetup:
            screen = MainAreaViewModel::Screen::JetSetup;
            break;
        case MainAreaSTM::State::JetSetupSummary:
            screen = MainAreaViewModel::Screen::JetSetupSummary;
            break;
        case MainAreaSTM::State::MenuDiagnostic:
            screen = MainAreaViewModel::Screen::MenuDiagnostic;
            break;
        case MainAreaSTM::State::DiagnosticSubMenu:
            screen = MainAreaViewModel::Screen::DiagnosticSubMenu;
            break;
        case MainAreaSTM::State::DiagnosticList:
            screen = MainAreaViewModel::Screen::DiagnosticList;
            break;
        case MainAreaSTM::State::ClearElectricalSystemFaultsConfirmation:
            screen = MainAreaViewModel::Screen::ClearElectricalSystemFaultsConfirmation;
            break;
        case MainAreaSTM::State::UnitReplacementUnavailable:
            screen = MainAreaViewModel::Screen::UnitReplacementUnavailable;
            break;
        case MainAreaSTM::State::PropulsionLineDiagnosticMenu:
            screen = MainAreaViewModel::Screen::PropulsionLineDiagnosticMenu;
            break;
        case MainAreaSTM::State::PropulsionLineDiagnosticSubMenu:
            screen = MainAreaViewModel::Screen::PropulsionLineDiagnosticSubMenu;
            break;
        case MainAreaSTM::State::PropulsionLineDiagnosticList:
            screen = MainAreaViewModel::Screen::PropulsionLineDiagnosticList;
            break;
        case MainAreaSTM::State::ShoreCharging:
            screen = MainAreaViewModel::Screen::ShoreCharging;
            break;
        case MainAreaSTM::State::Invalid:
        default:
            _DEBUG_ASSERT_( false );
            screen = MainAreaViewModel::Screen::HomeNotParticipating;
            break;
        }

        if ( _mainAreaViewModel.SetScreen( screen ) )
        {
            MainAreaScreenChanged();
        }
    }
}

void MainAreaManager::UpdateCommonFeedback()
{
    if ( !_initialised )
    {
        // Do nothing.
        return;
    }

    // Ticket #8438 ( http://hamctl/trac/ticket/8438 ): SDUDisplay Jittery refresh of changing throttle, steering/reverse feedbacks
    // The jittery refresh is contributed largely by frequently changing RPM speed (UpdateCommonFeedback). Testing has shown that reducing the
    // frequency of commonFeedback update addresses the jittery refresh problem. A 1000ms interval appears to be reasonable.

    if ( !SDUDisplayParameters::ShowRPMFeedback() || !_commonFeedbackViewModel.SetPLineCount( Context::PropulsionLineCount() ) )
    {
        // Either it's turned OFF *OR* there are too many P-Lines (or NONE AT ALL!)
        _commonFeedbackViewModel.SetShowRPM( false );
    }
    else
    {
        for ( const auto& iterator : DisplayModelManager::Instance().SystemModel().PropulsionLines() )
        {
            const auto feedback = PropulsionLineModel::GetRPMFeedback( iterator.Item() );
            _commonFeedbackViewModel.SetRPM( feedback.RPM, iterator.Index() );
            _commonFeedbackViewModel.SetZeroThrustElectricStopIsActive( feedback.Context == RPMContext::ZeroThrustElectricStop, iterator.Index() );
            _commonFeedbackViewModel.SetPowerLimitIsActive( iterator.Item().PowerLimitIsActive().Value( false ), iterator.Index() );
            if ( SDUDisplayParameters::PropulsionType() == HJTypes::VesselPropulsionType::SeriesHybrid )
            {
                // For Series vessels, we show the PowerMode of the associated electrical system.
                auto powerMode = PropulsionLineModel::GetElectricalSystemPowerMode( iterator.Item() );
                _commonFeedbackViewModel.SetPlinePowerMode( powerMode, iterator.Index() );
            }
            else
            {
                _commonFeedbackViewModel.SetPlinePowerMode((iterator.Item().PowerMode().Value( PropulsionLinePowerMode::Invalid ) ), iterator.Index());
            }
        }

        _commonFeedbackViewModel.SetShowRPM( true );
    }

    // PowerMode will be displayed as an underline bar for hybrid vessels only
    _commonFeedbackViewModel.SetShowPowerMode( Utilities::VesselPowerModeControlIsFitted( SDUDisplayParameters::PropulsionType() ) );

    // Call Refresh()
    _commonFeedbackViewModel.Refresh();

}

void MainAreaManager::UpdateWifiIndicator()
{
    // PENDING: Check behaviour against UX requirements. The below will result in:
    // User turns WiFi on, ESSID and Passkey appear immediately
    // WiFi symbol appears once the WiFi is enabled - GUI remains responsive throughout
    // User turns WiFi off, ESSID and Passkey disappear immediately once the WiFi starts being turned off
    // WiFi symbol does not disappear until the WiFi is completely disabled
    // If the WiFi is Enabled here, it will show that instead of EnabledElsewhere, even if it is also enabled elsewhere.

    if ( WifiAccessPoint::DemandingEnabled() )
    {
        _wifiIndicatorViewModel.SetESSID( WifiAccessPoint::ESSID() );
        _wifiIndicatorViewModel.SetPasskey( WifiAccessPoint::AccessCode() );
    }
    else
    {
        _wifiIndicatorViewModel.SetESSID( "-" );
        _wifiIndicatorViewModel.SetPasskey( "-" );
    }

    WifiIndicatorViewModel::EnabledState state = WifiIndicatorViewModel::EnabledState::DisabledGlobally;

    if ( HJTypes::Discrete::On == WifiAccessPoint::State() )
    {
        state = WifiIndicatorViewModel::EnabledState::EnabledHere;
    }
    else
    {
        // See if it's enabled anywhere else. Using an IIFE for easy early-break-out via instant return.
        const bool enabledElsewhere = []() -> bool
        {
            SystemModels::AVX3::SystemModel& systemModel = DisplayModelManager::Instance().SystemModel();
            for ( const auto& areaIterator : systemModel.Areas() )
            {
                for ( const auto& controlStationIterator : areaIterator.Item().ControlStations() )
                {
                    for ( const auto& supportInterfaceIterator : controlStationIterator.Item().SupportInterfaces() )
                    {
                        auto& supportInterface = supportInterfaceIterator.Item();
                        if ( supportInterface.WifiAccessPoint().Equals( HJTypes::Discrete::On ) )
                        {
                            // As we're checking all Support Interfaces we may check our own state here.
                            // This can't cause a false EnabledElsewhere as a) We don't update our own state in our own System Model
                            // and b) we already checked our own state first before going into this loop.
                            return true;
                        }
                    }
                }

                for ( const auto& engineeringStationIterator : areaIterator.Item().EngineeringStations() )
                {
                    auto* psupportInterface = engineeringStationIterator.Item().SupportInterface();
                    if ( psupportInterface != nullptr &&
                         psupportInterface->WifiAccessPoint().Equals( HJTypes::Discrete::On ) )
                    {
                        // As we're checking all Support Interfaces we may check our own state here.
                        // This can't cause a false EnabledElsewhere as a) We don't update our own state in our own System Model
                        // and b) we already checked our own state first before going into this loop.
                        return true;
                    }
                }
            }

            // Didn't find a Support Interface with the WiFi turned on
            return false;
        }( );

        if ( enabledElsewhere )
        {
            state = WifiIndicatorViewModel::EnabledState::EnabledElsewhere;
        }
    }

    _wifiIndicatorViewModel.SetEnabled( state );
}

void MainAreaManager::UpdateAggregatedEnergyStorageSystemStatus( const EnergyStorageSystem* paggregatedESS )
{
    _aggregatedBatteryStatusViewModel.SetBatteryIsFitted( _batteryFeedbackIsFitted );
    if ( _batteryFeedbackIsFitted )
    {
        HJTypes::EnergyStorageSystemStatus batteryStatus = HJTypes::EnergyStorageSystemStatus::Unknown;
        HJTypes::ShoreChargingChargeState shoreChargingState = HJTypes::ShoreChargingChargeState::ChargingFault;
        HJTypes::PowerUltraHighBipolar batteryChargePower = HJTypes::PowerUltraHighBipolar::Error;
        HJTypes::TimeIntervalSuperHighShortisher timeToFullCharge = HJTypes::TimeIntervalSuperHighShortisher::Error;
        HJTypes::PercentageShorter userFacingStateOfCharge = HJTypes::PercentageShorter::Error;
        HJTypes::BatteryChargeLevel chargeLevel = HJTypes::BatteryChargeLevel::Unknown;
        bool energyStorageSystemHasFault = false;
        const auto propulsionType = SDUDisplayParameters::PropulsionType();

        if ( paggregatedESS != nullptr )
        {
            shoreChargingState = GetShoreChargingState( paggregatedESS->Parent() );
            batteryStatus = paggregatedESS->BatteryStatus().Value( HJTypes::EnergyStorageSystemStatus::Unknown );
            batteryChargePower = paggregatedESS->DischargePower().Value( HJTypes::PowerUltraHighBipolar::Error );
            timeToFullCharge = paggregatedESS->TimeToFullCharge().Value( HJTypes::TimeIntervalSuperHighShortisher::Error );
            userFacingStateOfCharge = paggregatedESS->StateOfCharge().Value( HJTypes::PercentageShorter::Error );
            chargeLevel = paggregatedESS->ChargeLevel().Value( HJTypes::BatteryChargeLevel::Unknown );
            energyStorageSystemHasFault = paggregatedESS->HasFault().Value( false );
        }
        // #10217 (http://hamctl/trac/ticket/10217). In indication area if a plug connected to the Inlet,
        // only shorecharging indicator icon will be shown,.need to ignore Engine and Genset icons
        auto powerSupplyStatus = GetPowerSupplyStatus( batteryStatus, propulsionType, true );
        _aggregatedBatteryStatusViewModel.SetDischargePower( batteryChargePower );
        _aggregatedBatteryStatusViewModel.SetChargeLevel( chargeLevel );
        _aggregatedBatteryStatusViewModel.SetChargePercentage( userFacingStateOfCharge );
        _aggregatedBatteryStatusViewModel.SetBatteryStatus( GetBatteryStatus( batteryStatus ) );
        _aggregatedBatteryStatusViewModel.SetPowerSupplyStatus( powerSupplyStatus );
        _aggregatedBatteryStatusViewModel.SetShoreChargingState( shoreChargingState );
        _aggregatedBatteryStatusViewModel.SetTimeToFullCharge( timeToFullCharge );
        _aggregatedBatteryStatusViewModel.SetHasFault( energyStorageSystemHasFault );
    }
}

void MainAreaManager::UpdateAggregatedShoreChargingInletStatus( const ElectricalSystem* paggregatedSystem )
{
    if ( !_batteryFeedbackIsFitted )
    {
        // Nothing to do
        return;
    }


    HJTypes::EnergyStorageSystemStatus batteryStatus = HJTypes::EnergyStorageSystemStatus::Unknown;
    InletStatusFlags inletStatus = GetInletStatusFlags( paggregatedSystem );

    if ( const auto* paggregatedESS = ( paggregatedSystem != nullptr ) ? paggregatedSystem->EnergyStorageSystem() : nullptr;
         paggregatedESS != nullptr )
    {
        batteryStatus = paggregatedESS->BatteryStatus().Value( HJTypes::EnergyStorageSystemStatus::Unknown );
    }

    if ( !OperatingConditionManager::IsOperational() || !_shoreChargingIsFitted )
    {
        _shoreChargingViewModel.SetPlugIsConnected( false );
        _shoreChargingViewModel.SetPlugIsFaulty( false );
        _shoreChargingViewModel.SetLockState( ShoreChargingLockState::NotFitted );
    }
    else if ( inletStatus.Count() == 0 )
    {
        // Shore Charging Inlet: This may be 'Not Fitted' (ie, 0), but we may still have shore charging (via a third party integrator)
        bool isCharging = batteryStatus == HJTypes::EnergyStorageSystemStatus::ShoreCharging;
        _shoreChargingViewModel.SetPlugIsConnected( isCharging );
        _shoreChargingViewModel.SetPlugIsFaulty( false );
        // We don't know the lock state in this case so just say NotFitted
        _shoreChargingViewModel.SetLockState( ShoreChargingLockState::NotFitted );
    }
    else
    {
        // Plug:
        {
            _shoreChargingPlugIsConnected = inletStatus.Contains( HJTypes::ShoreChargingInletStatusFlagID::PlugConnected );
            _shoreChargingViewModel.SetPlugIsConnected( _shoreChargingPlugIsConnected );
            _shoreChargingViewModel.SetPlugIsFaulty( inletStatus.ContainsAny( PlugFaultFlags ) );
        }

        // Lock:
        {
            auto lockState = ShoreChargingLockState::NotFitted;
            if ( inletStatus.ContainsAny( LockFaultFlags ) )
            {
                lockState = ShoreChargingLockState::Fault;
            }
            else if ( inletStatus.Contains( HJTypes::ShoreChargingInletStatusFlagID::PlugLocked ) )
            {
                lockState = ShoreChargingLockState::Locked;
            }
            else if ( inletStatus.Contains( HJTypes::ShoreChargingInletStatusFlagID::PlugLockInProgress ) )
            {
                lockState = ShoreChargingLockState::LockOrUnlockInProgress;
            }
            else
            {
                lockState = ShoreChargingLockState::Unlocked;
            }
            _shoreChargingViewModel.SetLockState( lockState );
        }
    }
}

void MainAreaManager::UpdateEnergyStorageSystemStatus()
{
    uint32_t essIndex = 0;
    uint32_t shoreChargingIndex = 0;
    const auto propulsionType = SDUDisplayParameters::PropulsionType();
    for ( auto scope : ElectricalSystemLookup::ElectricalSystemScopes() )
    {
        const auto energyStorageSystems = ElectricalSystemLookup::EnergyStorageSystems( scope );
        // If the range is empty, will set Battery Status to Error, instead of not setting it at all
        const auto stateOfCharge = FirstFunctionalValue<HJTypes::PercentageShorter>( energyStorageSystems, UserFacingStateOfChargeSource, HJTypes::PercentageShorter::Error );
        const auto chargeLevel = FirstFunctionalValue<HJTypes::BatteryChargeLevel>( energyStorageSystems, ChargeLevelSource, HJTypes::BatteryChargeLevel::Unknown );
        const auto timeToFullCharge = FirstFunctionalValue<HJTypes::TimeIntervalSuperHighShortisher>( energyStorageSystems, TimeToFullChargeSource, HJTypes::TimeIntervalSuperHighShortisher::Error );
        const auto dischargePower = FirstFunctionalValue<HJTypes::PowerUltraHighBipolar>( energyStorageSystems, DischargePowerSource, HJTypes::PowerUltraHighBipolar::Error );
        const auto batteryStatus = FirstFunctionalValue<HJTypes::EnergyStorageSystemStatus>( energyStorageSystems, BatteryStatusSource, HJTypes::EnergyStorageSystemStatus::Unknown );
        const auto powerSupplyStatus = GetPowerSupplyStatus( batteryStatus, propulsionType, false );
        const auto shoreChargingState = FirstFunctionalValue( energyStorageSystems, ShoreChargingStateSource, HJTypes::ShoreChargingChargeState::ChargingFault );
        const bool energyStorageSystemHasFault = AnyValueEquals( energyStorageSystems, EnergyStorageSystemHasFaultSource, true );
        auto& batteryViewModel = _batteryStatusViewModels[essIndex];
        batteryViewModel.SetChargeLevel( chargeLevel );
        batteryViewModel.SetChargePercentage( stateOfCharge );
        batteryViewModel.SetTimeToFullCharge( timeToFullCharge );
        batteryViewModel.SetDischargePower( dischargePower );
        batteryViewModel.SetBatteryIsFitted( true );
        batteryViewModel.SetBatteryStatus( GetBatteryStatus( batteryStatus ) );
        batteryViewModel.SetPowerSupplyStatus( powerSupplyStatus );
        batteryViewModel.SetShoreChargingState( shoreChargingState );
        batteryViewModel.SetHasFault( energyStorageSystemHasFault );

        // Shore Charging UI can still be fitted even if no ESS is fitted.
        if ( ElectricalSystemLookup::ShoreChargingIsFitted() )
        {
            const auto chargePower = FirstFunctionalValue<HJTypes::PowerUltraHighBipolar>( energyStorageSystems, ShoreChargingChargePowerSource, HJTypes::PowerUltraHighBipolar::Error );
            _shoreChargingViewModel.SetPower( shoreChargingIndex, chargePower );
            shoreChargingIndex++;
        }
        essIndex++;
        if ( essIndex >= _MaximumBatterySystems )
        {
            break;
        }
    }
    _shoreChargingViewModel.SetSystemCount( shoreChargingIndex );
    for ( uint32_t i = essIndex; i < _MaximumBatterySystems; i++ )
    {
        _batteryStatusViewModels[i].SetBatteryIsFitted( false );
    }
}


MenuScreen* MainAreaManager::GetCurrentMenuScreen()
{
    MenuScreen* pscreen = nullptr;
    switch ( _mainAreaStateMachine.GetState() )
    {
    case MainAreaSTM::State::HomeNotParticipating:
    case MainAreaSTM::State::HomeWifiSettings:
    case MainAreaSTM::State::HomeNotInRemote:
    case MainAreaSTM::State::HomeInControlFeedback:
    case MainAreaSTM::State::HomeInControlFeedbackWithBattery:
    case MainAreaSTM::State::HomeNotInControl:
    case MainAreaSTM::State::ThreeAxisHomeInControlFeedback:
    case MainAreaSTM::State::ThreeAxisHomeNotInControl:
    case MainAreaSTM::State::HomeVirtualAnchor:
    case MainAreaSTM::State::HomeSetPointTracking:
    case MainAreaSTM::State::HomeHeadingAndVelocity:
    case MainAreaSTM::State::HomeNotTracking:
        // Home Screens don't handle Nav Buttons
        pscreen = nullptr;
        break;
    case MainAreaSTM::State::MenuMain:
        pscreen = &_mainMenuScreen;
        break;
    case MainAreaSTM::State::MenuAlarm:
        pscreen = &_alarmMenuScreen;
        break;
    case MainAreaSTM::State::MenuSystem:
        pscreen = &_systemMenuScreen;
        break;
    case MainAreaSTM::State::ActiveAlarmList:
        pscreen = &_activeAlarmListScreen;
        break;
    case MainAreaSTM::State::AlarmDetails:
        // PENDING: Not implemented
        _DEBUG_ASSERT_( false );
        pscreen = nullptr;
        break;
    case MainAreaSTM::State::ActiveFaultList:
        pscreen = &_activeFaultListScreen;
        break;
    case MainAreaSTM::State::UnitFaultList:
        pscreen = &_unitFaultListScreen;
        break;
    case MainAreaSTM::State::NodeFaultList:
        pscreen = &_nodeFaultListScreen;
        break;
    case MainAreaSTM::State::SupportPasscodeForAutomaticSoftwareUpdate:
    case MainAreaSTM::State::SupportPasscodeForNTUCANTermination:
    case MainAreaSTM::State::SupportPasscodeForReplacementConfirmation:
    case MainAreaSTM::State::SupportPasscodeForSystemRecovery:
    case MainAreaSTM::State::SupportPasscodeForWiFiSettings:
        // All of the "Support Pass-code For X" States are implemented by the same Screen:
        pscreen = &_supportPasscodeScreen;
        break;
    case MainAreaSTM::State::WifiSettings:
        pscreen = &_wifiSettingsScreen;
        break;
    case MainAreaSTM::State::LampTest:
        pscreen = &_lampTestScreen;
        break;
    case MainAreaSTM::State::MenuAdjustments:
        pscreen = &_vesselSettingsMenuScreen;
        break;
    case MainAreaSTM::State::AdjustmentList:
        pscreen = &_adjustmentListScreen;
        break;
    case MainAreaSTM::State::Adjustment:
    case MainAreaSTM::State::PropulsionAdjustment:
        pscreen = GetCurrentSettingScreen();
        break;
    case MainAreaSTM::State::MenuPropulsionSettings:
        pscreen = &_propulsionSettingsMenuScreen;
        break;
    case MainAreaSTM::State::PropulsionAdjustmentList:
        pscreen = &_propulsionAdjustmentListScreen;
        break;
    case MainAreaSTM::State::NTUCANTerminationWarning:
        pscreen = &_ntuCANTerminationWarningScreen;
        break;
    case MainAreaSTM::State::NTUCANTermination:
        pscreen = &_ntuCANTerminationScreen;
        break;
    case MainAreaSTM::State::PropulsionSettingCategoryList:
        pscreen = &_propulsionSettingCategoryListScreen;
        break;
    case MainAreaSTM::State::RepairMenu:
        pscreen = &_repairMenuScreen;
        break;
    case MainAreaSTM::State::RegistrationStatus:
        pscreen = &_registrationStatusScreen;
        break;
    case MainAreaSTM::State::AutomaticSoftwareUpdateWarning:
    case MainAreaSTM::State::RetryAutomaticSoftwareUpdateWarning:
    case MainAreaSTM::State::ReplacementConfirmationWarning:
    case MainAreaSTM::State::SystemRecoveryWarning:
    case MainAreaSTM::State::JetSetupWarning:
        // These Warning States are implemented by the same "EnterSetupWarning" screen as that's all they do.
        // Note the NTUCANTerminationWarning gets its own Screen as the text is different.
        pscreen = &_enterSetupWarningScreen;
        break;
    case MainAreaSTM::State::BackupControlHelp:
        pscreen = &_remoteBackupHelpScreen;
        break;
    case MainAreaSTM::State::BackupControlConfirmation:
        pscreen = &_remoteBackupConfirmationScreen;
        break;
    case MainAreaSTM::State::RemoteBackupInControlFeedback:
        pscreen = &_remoteBackupFeedbackScreen;
        break;
    case MainAreaSTM::State::RemoteBackupNotInControlFeedback:
        pscreen = nullptr;
        break;
    case MainAreaSTM::State::SystemRecovery:
        pscreen = &_systemRecoveryScreen;
        break;
    case MainAreaSTM::State::UnitReplacement:
        pscreen = &_unitReplacementScreen;
        break;
    case MainAreaSTM::State::MissingUnitList:
        pscreen = &_missingUnitListScreen;
        break;
    case MainAreaSTM::State::UnexpectedUnitList:
        pscreen = &_unexpectedUnitListScreen;
        break;
    case MainAreaSTM::State::MovedUnitList:
        pscreen = &_movedUnitListScreen;
        break;
    case MainAreaSTM::State::ReplacementConfirmationList:
        pscreen = &_replacementConfirmationListScreen;
        break;
    case MainAreaSTM::State::UpdateRegistration:
        pscreen = &_updateRegistrationScreen;
        break;
    case MainAreaSTM::State::ReplacementConfirmationProgress:
        pscreen = &_replacementConfirmationProgressScreen;
        break;
    case MainAreaSTM::State::SoftwareCompatibility:
    case MainAreaSTM::State::RetrySoftwareCompatibility:
        pscreen = &_softwareCompatibilityScreen;
        break;
    case MainAreaSTM::State::AutomaticSoftwareUpdateProgress:
    case MainAreaSTM::State::FullSystemUpgradeProgress:
        pscreen = &_softwareUpdateProgressScreen;
        break;
    case MainAreaSTM::State::JetSetupProcedureList:
        pscreen = &_jetSetupProcedureListScreen;
        break;
    case MainAreaSTM::State::JetSetup:
        pscreen = &_jetSetupScreen;
        break;
    case MainAreaSTM::State::JetSetupSummary:
        pscreen = &_jetSetupSummaryScreen;
        break;
    case MainAreaSTM::State::MenuDiagnostic:
        pscreen = &_diagnosticMenuScreen;
        break;
    case MainAreaSTM::State::DiagnosticSubMenu:
        pscreen = &_diagnosticSubMenuScreen;
        break;
    case MainAreaSTM::State::DiagnosticList:
        pscreen = &_diagnosticListScreen;
        break;
    case MainAreaSTM::State::ClearElectricalSystemFaultsConfirmation:
        pscreen = &_clearElectricalSystemFaultsConfirmationScreen;
        break;
    case MainAreaSTM::State::UnitReplacementUnavailable:
        pscreen = &_unitReplacementUnavailableScreen;
        break;
    case MainAreaSTM::State::PropulsionLineDiagnosticMenu:
        pscreen = &_propulsionLineDiagnosticMenuScreen;
        break;
    case MainAreaSTM::State::PropulsionLineDiagnosticSubMenu:
        pscreen = &_propulsionLineDiagnosticSubMenuScreen;
        break;
    case MainAreaSTM::State::PropulsionLineDiagnosticList:
        pscreen = &_propulsionLineDiagnosticListScreen;
        break;
    case MainAreaSTM::State::ShoreCharging:
        pscreen = &_shoreChargingScreen;
        break;
    case MainAreaSTM::State::Invalid:
    default:
        _DEBUG_ASSERT_( false );
        pscreen = nullptr;
        break;
    }

    return pscreen;
}

SettingsModel::SettingCategory* MainAreaManager::GetAdjustmentCategory( DisplayButtonManager::Function shortcutFunction )
{
    switch ( shortcutFunction )
    {
    case DisplayButtonManager::Function::EngineIdleAdjustmentShortcut:
    case DisplayButtonManager::Function::ThreeAxisGainAdjustmentShortcut:
        return &_vesselSettingsMenuScreen.EngineAdjustmentCategory();
    case DisplayButtonManager::Function::NightVisionAdjustmentShortcut:
        return &_vesselSettingsMenuScreen.NightVisionCategory();
    default:
        _DEBUG_ASSERT_INFO_( false, "MainAreaManager: Unhandled Shortcut Category" );
        return nullptr;
    }
}

SettingsModel::BaseAdjustment* MainAreaManager::GetAdjustmentShortcut( DisplayButtonManager::Function shortcutFunction )
{
    switch ( shortcutFunction )
    {
    case DisplayButtonManager::Function::EngineIdleAdjustmentShortcut:
        return &_vesselSettingsMenuScreen.EngineIdleAdjustment();
    case DisplayButtonManager::Function::ThreeAxisGainAdjustmentShortcut:
        return &_vesselSettingsMenuScreen.ThreeAxisGainAdjustment();
    case DisplayButtonManager::Function::NightVisionAdjustmentShortcut:
        return &_vesselSettingsMenuScreen.NightVisionAdjustment();
    default:
        _DEBUG_ASSERT_INFO_( false, "MainAreaManager: Unhandled Shortcut" );
        return nullptr;
    }
}

MenuScreen* MainAreaManager::GetCurrentSettingScreen()
{
    switch ( _currentSettingScreen )
    {
    case SettingType::Adjustment:
    case SettingType::JetMeasurement:
        // JetMeasurement reuses the _adjustmentScreen
        return &_adjustmentScreen;
    case SettingType::SelectionList:
        return &_selectionScreen;
    default:
        return nullptr;
    }
}

MainAreaViewModel::Screen MainAreaManager::GetCurrentSettingScreenID()
{
    switch ( _currentSettingScreen )
    {
    case SettingType::Adjustment:
    case SettingType::JetMeasurement:
        return MainAreaViewModel::Screen::Adjustment;
    case SettingType::SelectionList:
        return MainAreaViewModel::Screen::SelectionList;
    default:
        _DEBUG_ASSERT_( false );
        return MainAreaViewModel::Screen::HomeNotParticipating;
    }
}

void MainAreaManager::ProcessButtonPress( MenuScreen::ButtonPress button, void ( *pfallbackHandler )() /* = nullptr */ )
{
    // Tell the current Menu Screen about it
    if ( MenuScreen* pscreen = GetCurrentMenuScreen(); pscreen != nullptr )
    {
        pscreen->HandleButtonPress( button );
    }
    else if ( pfallbackHandler != nullptr )
    {
        pfallbackHandler();
    }
    else
    {
        _DEBUG_ASSERT_( false );
    }
}


void MainAreaManager::ShowSystemSoftwareUpgrade()
{
    _softwareUpdateProgressScreen.SetForSystemSoftwareUpgrade( true );
    _softwareUpdateProgressScreen.EnterFromTop();
    _mainAreaStateMachine.EnterSystemSoftwareUpgrade();
}

bool MainAreaManager::InBackupControlFeedbackScreen()
{
    return ( _mainAreaStateMachine.GetState() == MainAreaSTM::State::RemoteBackupInControlFeedback );
}

bool MainAreaManager::InBackupControlConfirmationScreen()
{
    return ( _mainAreaStateMachine.GetState() == MainAreaSTM::State::BackupControlConfirmation );
}

bool MainAreaManager::InBackupControlHelpScreen()
{
    return ( _mainAreaStateMachine.GetState() == MainAreaSTM::State::BackupControlHelp );
}

BackupScreenBase* MainAreaManager::GetCurrentBackupScreen()
{
    BackupScreenBase* pscreen = nullptr;
    if ( SDUDisplayParameters::SDUBackupIsFitted() )
    {
        switch ( _mainAreaStateMachine.GetState() )
        {
        case MainAreaSTM::State::RemoteBackupInControlFeedback:
            pscreen = &_remoteBackupFeedbackScreen;
            break;
        case MainAreaSTM::State::BackupControlHelp:
            pscreen = &_remoteBackupHelpScreen;
            break;
        case MainAreaSTM::State::BackupControlConfirmation:
            pscreen = &_remoteBackupConfirmationScreen;
            break;
        default:
            break;
        }
    }

    return pscreen;
}


bool MainAreaManager::SetButtonFunction( DisplayButtonManager::Button button )
{
    using Function = DisplayButtonManager::Function;
    using Authority = DisplayButtonManager::Authority;

    auto releaseBackButtonAuthority = false;
    auto releaseRemoteBackupButtonAuthority = false;
    auto function = Function::None;
    auto authority = Authority::MainArea;

    switch ( button )
    {
    case DisplayButtonManager::Button::SoftButton0:
        if ( BackupScreenBase* pbackupScreen = GetCurrentBackupScreen(); pbackupScreen != nullptr )
        {
            // When in Backup screen, can either be a Back or Exit to home screen.
            function = pbackupScreen->ButtonFunction( button );
            authority = Authority::RemoteBackupControl;
        }
        else if ( SDUDisplayParameters::SDUBackupIsFitted() && !_mainAreaStateMachine.InRemoteBackupControl() )
        {
            // Show the Backup Button soft-key when all conditions are met:
            //  1. SDUDisplayParameters::SDUBackupIsFitted()
            //  2. Not in Backup Screen. Anywhere in Menu screen and HomeScreen (except Backup Control Feedback Screen).
            //     Backup screen refers to Warning and Help Screen.
            //  A different shade of image/icon is shown in NotInControl station (grayed out version of the one in InControl Station)
            function = _mainAreaStateMachine.InControl() ? Function::RemoteBackupToConfirmationScreen : Function::RemoteBackupUnavailable;
            authority = Authority::RemoteBackupControl;
        }
        else
        {
            //else this may be bound to a gearbox. so don't do anything.
            releaseRemoteBackupButtonAuthority = ( function == Function::None );
        }
        break;

    case DisplayButtonManager::Button::SoftButton1:
        // Check current screen if it has some button function.
        if ( BackupScreenBase* pbackupScreen = GetCurrentBackupScreen(); pbackupScreen != nullptr )
        {
            function = pbackupScreen->ButtonFunction( button );
            authority = ( function == Function::None && InBackupControlFeedbackScreen() ) ? Authority::MainArea : Authority::RemoteBackupControl;
        }
        releaseRemoteBackupButtonAuthority = ( function == Function::None );
        break;

    case DisplayButtonManager::Button::SoftButton2:
        // Check current screen if it has some button function.
        if ( BackupScreenBase* pbackupScreen = GetCurrentBackupScreen(); pbackupScreen != nullptr )
        {
            function = pbackupScreen->ButtonFunction( button );
            authority = ( function == Function::None && InBackupControlFeedbackScreen() ) ? Authority::MainArea : Authority::RemoteBackupControl;
        }
        releaseRemoteBackupButtonAuthority = ( function == Function::None );
        break;

    case DisplayButtonManager::Button::SoftButton3:
    {
        // By default we release the RemoteBackupButton Authority unless used as backup button, in which it sets the appropriate value based on function
        releaseRemoteBackupButtonAuthority = true;

        // Check current screen if it has some button function.
        if ( BackupScreenBase* pbackupScreen = GetCurrentBackupScreen(); pbackupScreen != nullptr )
        {
            function = pbackupScreen->ButtonFunction( button );
            authority = ( function == Function::None && InBackupControlFeedbackScreen() ) ? Authority::MainArea : Authority::RemoteBackupControl;
            releaseRemoteBackupButtonAuthority = ( function == Function::None );
        }
        else if ( _mainAreaStateMachine.InHome() && _mainAreaStateMachine.InControl() &&
                  _vesselSettingsMenuScreen.NightVisionAdjustment().IsFitted )
        {
            // PENDING:-NVIS: Currently NVIS is only available on Singles and Twins.
            // There will be work required here when we need to support Quads (or bigger)...
            function = Function::NightVisionAdjustmentShortcut;
        }
        else
        {
            // Nothing to do for Button 3...
        }
        break;
    }
    case DisplayButtonManager::Button::SoftButton4:
        // Functions: 1. Back Button
        //            2. Adjustments Shortcut ( EngineIdleAdjustmentShortcut or ThreeAxisGainAdjustmentShortcut )
        //            3. BackupControl. switching to Throttle/Reverse control
        //            4. it may be bound to a Gearbox
        //            5. Shore charging Shortcut

        if ( _mainAreaStateMachine.BackButtonAvailable() )
        {
            function = _backButtonDirectToHome ? Function::BackToHomeScreen : Function::Back;
            authority = Authority::BackButton;
        }
        else
        {
            // Its not Back-Button so release BackButton authority
            releaseBackButtonAuthority = true;

            // This condition must come first. RemoteBackupFeedback is in HomeScreen
            if ( BackupScreenBase* pbackupScreen = GetCurrentBackupScreen(); pbackupScreen != nullptr )
            {
                function = pbackupScreen->ButtonFunction( button );
                authority = Authority::RemoteBackupControl;
            }
            else
            {
                releaseRemoteBackupButtonAuthority = SDUDisplayParameters::SDUBackupIsFitted();

                if ( _mainAreaStateMachine.InHome() && _mainAreaStateMachine.InControl() )
                {
                    if ( _shoreChargingPlugIsConnected )
                    {
                        function = Function::ShoreChargingScreenShortcut;
                    }
                    else
                    {
                        function = _mainAreaStateMachine.ControlSetTypeIsStandard() ? Function::EngineIdleAdjustmentShortcut
                                                                                    : Function::ThreeAxisGainAdjustmentShortcut;
                    }
                }
            }
        }
        break;

    case DisplayButtonManager::Button::NavDownButton:
    case DisplayButtonManager::Button::NavUpButton:
        // Functions: 1. Illumination brightness increment/decrement
        //            2. Menu navigation navigate up and down
        //            3. BackupControl RemoteBackup Throttle/Reverse Increment/Decrement demand.

        if ( BackupScreenBase* pbackupScreen = GetCurrentBackupScreen(); pbackupScreen != nullptr )
        {
            function = pbackupScreen->ButtonFunction( button );
            authority = Authority::RemoteBackupControl;
        }
        else
        {
            // Non backup Control function, release Remote Backup authority if AVXExpress system.
            releaseRemoteBackupButtonAuthority = SDUDisplayParameters::SDUBackupIsFitted();
            if ( _mainAreaStateMachine.MenuNavigationAvailable() )
            {
                function = ( button == DisplayButtonManager::Button::NavUpButton ) ? Function::NavigateUp : Function::NavigateDown;
            }
            else if ( _mainAreaStateMachine.IlluminationControlAvailable() )
            {
                function = ( button == DisplayButtonManager::Button::NavUpButton ) ? Function::IlluminationUp : Function::IlluminationDown;
            }
            else
            {
            }
        }
        break;

    case DisplayButtonManager::Button::NavSelectButton:
        // Functions: 1. Navigation select
        //            2. BackupControl. Select button
        //                  a. Closed loop control use to reset throttle/reverse demands.
        //            Note: In BackupControlHelp this has no function.

        if ( BackupScreenBase* pbackupScreen = GetCurrentBackupScreen(); pbackupScreen != nullptr )
        {
            function = pbackupScreen->ButtonFunction( button );
            authority = Authority::RemoteBackupControl;
        }
        else
        {
            releaseRemoteBackupButtonAuthority = SDUDisplayParameters::SDUBackupIsFitted();
            function = Function::NavigateSelect;
        }
        break;

    case DisplayButtonManager::Button::AlarmButton:
    case DisplayButtonManager::Button::AssociatedAlarmButton:
        break;
    default:
        // should never be the case.
        _DEBUG_ASSERT_( false );
        break;
    }

    // If Softbutton4 is not used as BackButton, then release its Authority.
    bool change = releaseBackButtonAuthority ? DisplayButtonManager::ReleaseAuthority( button, Authority::BackButton ) : false;

    // Some buttons are also used in RemoteBackupControl, release its authority when not used as backup control
    change |= releaseRemoteBackupButtonAuthority ? DisplayButtonManager::ReleaseAuthority( button, Authority::RemoteBackupControl ) : false;

    // Lastly, set the button function.
    change |= DisplayButtonManager::SetButtonFunction( button, function, authority );

    return change;
}
