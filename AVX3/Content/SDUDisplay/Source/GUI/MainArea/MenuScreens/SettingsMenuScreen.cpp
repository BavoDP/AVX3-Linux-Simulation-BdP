/// Class to manage the Adjustments Menu Screen in the MainScreen area
///

// Includes
#include "SettingsMenuScreen.h"
#include "SDUDisplayParameters.h"
#include "ElectricAndHybridButtonMonitor.h"
#include "AVX3SystemModel/ElectricalSystemLookup.h"

// Defines & Macros
using namespace AVX3;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types;
using namespace HamJet::Models::SystemModels::AVX3;


// Types

// External Functions & Data

// Global data

// Local data

// Constant data

// Local Functions

// Class Implementation
SettingsMenuScreen::SettingsMenuScreen( ExitToAdjustmentCategoryHandler* pexitToAdjustmentList ) :
    _exitToAdjustmentList( *pexitToAdjustmentList ),
    // Engine Adjustments:
    // For Text definitions, see Systems Spec: "\03 ... \04 HMI Design\AVX3_R1_HMI_027_SDU.pptx" - 'Vessel Setting Menu'
    _vesselIdleThrottle( "Idle Adjust",
                         "Inc", "Dec",
                         AdjustmentItemID::VesselIdleThrottle,
                         AdjustmentsRecordID::VesselAdjustments,
                         false,
                         SettingsModel::SubType::Vertical ),

    _engineSync( "Engine Sync",
                  "Inc", "Dec",
                  AdjustmentItemID::EngineSync,
                  AdjustmentsRecordID::VesselAdjustments,
                  false,
                  SettingsModel::SubType::Vertical ),

    _threeAxisGain( "3 Axis Gain",
                    "Inc", "Dec",
                    AdjustmentItemID::ThreeAxisGain,
                    AdjustmentsRecordID::VesselAdjustments,
                    false,
                    SettingsModel::SubType::Vertical ),

    _pengineAdjustments
    {
        &_vesselIdleThrottle,
        &_engineSync,
        &_threeAxisGain
    },

    // It is important to note that the sense of Port and Stbd is the opposite to the usual
    // handling in Software, that is, Port is on the '+' Button and Stbd is the '-' Button.
    // This is to mirror the behaviour of "stick steering" where steering to Stbd is achieved
    // by pulling backwards on the stick.
    // Note that the actual value is still +ve towards Stbd like normal.
    _vesselDeadAhead( "Dead Ahead",
                      "Port", "Stbd",
                      AdjustmentItemID::VesselDeadAhead,
                      AdjustmentsRecordID::VesselAdjustments,
                      true,
                      SettingsModel::SubType::Horizontal ),

    _vesselZeroSpeed( "Zero Speed",
                      "Ahead", "Astern",
                      AdjustmentItemID::VesselZeroSpeed,
                      AdjustmentsRecordID::VesselAdjustments,
                      false,
                      SettingsModel::SubType::Vertical ),

    _pjetAdjustments
    {
        &_vesselDeadAhead,
        &_vesselZeroSpeed
    },
    _nightVisionMode( "Night Vision Mode",
                      "On", "Off",
                      AdjustmentItemID::NightVisionMode,
                      AdjustmentsRecordID::VesselAdjustments,
                      false,
                      SettingsModel::SubType::Default ),
    _pnightVisionModeAdjustments
    {
        &_nightVisionMode
    },

    _vesselPowerMode(),
    _electricalSystemOperation
    {
        // The configuration will be dynamically populated later, by default these are just place-holders
    },
    _phybridSettings
    {
        &_electricalSystemOperation[0],
        &_electricalSystemOperation[1],
        &_vesselPowerMode
    },

    _shoreCharging
    {
        // The configuration will be dynamically populated later, by default this is just a place-holder
    },
    _pshoreChargingSettings
    {
        &_shoreCharging
    },

    // Adjustment Categories:
    // These are populated on system-model load.
    // For Text definitions, see Systems Spec: "\03 ... \04 HMI Design\AVX3_R1_HMI_027_SDU.pptx" - 'Vessel Setting Menu'
    _categories
    {
        { "Engine Settings", _pengineAdjustments, _EngineAdjustmentCount, SettingsModel::CategoryType::Adjustment },
        { "Jet Settings", _pjetAdjustments, _JetAdjustmentCount, SettingsModel::CategoryType::Adjustment },
        { "Night Vision Settings", _pnightVisionModeAdjustments, _NightVisionModeCount, SettingsModel::CategoryType::Adjustment },
        { "Hybrid Settings", _phybridSettings, _HybridSettingsCount, SettingsModel::CategoryType::SelectionList },
        { "Shore Charging", _pshoreChargingSettings, _ShoreChargingSettingsCount, SettingsModel::CategoryType::ShoreCharging }
    },
    _viewModel( "menu_adjustments", BaseListViewModel::Mode::TitleFixed, 0, false )
{
    static_assert( ElectricalSystemCount == 2, "The initialiser above assumes 2 Electrical Systems" );
    // Must be populated before first entry as the "preview" is shown on the MainMenu Screen.
    Populate();
}

void SettingsMenuScreen::Populate()
{
    uint_fast8_t count = 0;
    for ( uint_fast8_t i = 0; i < _CategoryCount; i++ )
    {
        // Don't add no 'Empty' categories (that are bereft of Settings)
        if ( !_categories[i].IsEmpty() )
        {
            _viewModel.SetText( count, _categories[i].Name );
            _populatedCategories[count++] = i;
        }
    }
    _viewModel.SetItemCount( count );
}

SettingsModel::SettingCategory& SettingsMenuScreen::EngineAdjustmentCategory()
{
    // Must be kept aligned with the placement in the constructor:
    return _categories[0];
}

SettingsModel::SettingCategory& SettingsMenuScreen::NightVisionCategory()
{
    // Must be kept aligned with the placement in the constructor:
    return _categories[2];
}

SettingsModel::BaseAdjustment& SettingsMenuScreen::EngineIdleAdjustment()
{
    return _vesselIdleThrottle;
}

SettingsModel::BaseAdjustment& SettingsMenuScreen::EngineSyncAdjustment()
{
    return _engineSync;
}

SettingsModel::BaseAdjustment& SettingsMenuScreen::ThreeAxisGainAdjustment()
{
    return _threeAxisGain;
}

SettingsModel::BaseAdjustment& SettingsMenuScreen::NightVisionAdjustment()
{
    return _nightVisionMode;
}

void SettingsMenuScreen::Refresh()
{
    // Refresh the ViewModels in this Screen
    _viewModel.Refresh();
}

void SettingsMenuScreen::EnterFromTop()
{
    _viewModel.SetCursor( 0 );
    Refresh();
}

void SettingsMenuScreen::HandleNavUp()
{
    _viewModel.CursorUp();
}

void SettingsMenuScreen::HandleNavSelect()
{
    // Tell the MainArea to configure and show the Adjustment Screen for the adjustment displayed at the current cursor
    if ( _viewModel.IsEmpty() )
    {
        // No items in the List, Select does nothing
    }
    else
    {
        uint_fast8_t index = _viewModel.Cursor();
        _exitToAdjustmentList( _categories[ _populatedCategories[index] ] );
    }
}

void SettingsMenuScreen::HandleNavDown()
{
    _viewModel.CursorDown();
}

void AVX3::SettingsMenuScreen::OnSystemModelUpdated()
{
    _vesselPowerMode.OnSystemModelUpdated();

    _shoreCharging.IsFitted = ElectricalSystemLookup::ShoreChargingIsFitted();

    ElectricAndHybridButtonMonitor::ConfigureShoreChargingButtons( _shoreCharging.IsFitted );

    uint32_t electricalSystemCount = 0;
    for ( const auto scope : ElectricalSystemLookup::ElectricalSystemScopes() )
    {
        if ( electricalSystemCount >= ElectricalSystemCount )
        {
            _DEBUG_ASSERT_( false );
            break;
        }

        auto& setting = _electricalSystemOperation[electricalSystemCount++];

        // Both Begin and Cancel Genset Warm-Up buttons share the same Parameter:
        const bool gensetWarmUpBeginAndCancelAreFitted = SDUDisplayParameters::GensetWarmUpIsFitted();
        // Each instance supports being configured for individual Switchboard/Genset Start and Stop fitment,
        // even though currently the binding data is Vessel wide.
        setting.Configure( scope,
                           // Construction must match the order of the ElectricalSystemOperationSelection enum:
                           SettingsModel::ElectricalSystemOperationSelectionList::SelectionToBoolMap
                           {
                               SDUDisplayParameters::ElectricalSystemSwitchboardStartIsFitted(),
                               SDUDisplayParameters::ElectricalSystemGensetStartIsFitted(),
                               SDUDisplayParameters::ElectricalSystemStopIsFitted(),
                               gensetWarmUpBeginAndCancelAreFitted,
                               gensetWarmUpBeginAndCancelAreFitted
                           } );
    }

    // Unfit any that were not fitted by the code above:
    for ( uint32_t i = electricalSystemCount; i < ElectricalSystemCount; i++ )
    {
        _electricalSystemOperation[i].IsFitted = false;
    }
}

void SettingsMenuScreen::HandleRemoteElectricalSystemControlAvailabilityUpdated( const HamJet::Models::SystemModels::AVX3::RemoteController& remoteController )
{
    // We don't bother checking whether a Setting is actually fitted.
    // Just pass through the availability to all possible Electrical Systems.
    static_assert( ElectricalSystemCount == HamJet::Models::SystemModels::AVX3::RemoteElectricalSystemControlAvailabilitySources::ElectricalSystemCount );
    uint32_t index = 0;
    for ( auto& electricalSystem : _electricalSystemOperation )
    {
        // Construction must match the order of the ElectricalSystemOperationSelection enum:
        electricalSystem.UpdateAvailability( SettingsModel::ElectricalSystemOperationSelectionList::SelectionToBoolMap
                                             {
                                                 remoteController.ElectricalSystemSwitchboardStartIsAvailable( index ).Value( false ),
                                                 remoteController.ElectricalSystemGensetStartIsAvailable( index ).Value( false ),
                                                 remoteController.ElectricalSystemStopIsAvailable( index ).Value( false ),
                                                 remoteController.BeginGensetWarmUpIsAvailable( index ).Value( false ),
                                                 remoteController.CancelGensetWarmUpIsAvailable( index ).Value( false ),
                                             } );
        index++;
    }
}
