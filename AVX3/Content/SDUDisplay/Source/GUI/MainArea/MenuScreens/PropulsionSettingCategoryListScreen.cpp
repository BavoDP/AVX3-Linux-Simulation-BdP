/// Class to manage the Propulsion Setting Category List Screen in the MainScreen area
///

// Includes
#include "PropulsionSettingCategoryListScreen.h"
#include "AVX3Types/Types.h"
#include "HJTypes/Utilities.h"

using namespace AVX3;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types;
using namespace AVX3::SettingsModel;


// Class Implementation
PropulsionSettingCategoryListScreen::PropulsionSettingCategoryListScreen( ExitToSettingListHandler* pexitToSettingList ) :
    _exitToSettingList( *pexitToSettingList ),
    _powerModeLock( "Power Mode Lock",
                    "Left", "Right",
                    AdjustmentItemID::PowerModeLock,
                    AdjustmentsRecordID::None,
                    true,
                    SettingsModel::SubType::Default ),
    _minimumThrottleOutput( "Minimum Throttle",
                            "Inc", "Dec",
                            AdjustmentItemID::MinimumThrottleOutput,
                            AdjustmentsRecordID::None,
                            false,
                            SettingsModel::SubType::Vertical ),

    _maximumThrottleOutput( "Maximum Throttle",
                            "Inc", "Dec",
                            AdjustmentItemID::MaximumThrottleOutput,
                            AdjustmentsRecordID::None,
                            false,
                            SettingsModel::SubType::Vertical ),
    _pengineAdjustments
    {
        // PENDING - Removed Power Mode Lock as this feature isn't ready yet
        &_minimumThrottleOutput,
        &_maximumThrottleOutput,
    },

    _steeringOpenLoopCurrent( "Steering Current",
                              "Inc", "Dec",
                              AdjustmentItemID::SteeringOpenLoopCurrent,
                              AdjustmentsRecordID::None,
                              false,
                              SettingsModel::SubType::Vertical ),

    _steeringOpenLoopPulseTime( "Steering Pulse Time",
                                "Inc", "Dec",
                                AdjustmentItemID::SteeringOpenLoopPulseTime,
                                AdjustmentsRecordID::None,
                                false,
                                SettingsModel::SubType::Vertical ),

    _reverseOpenLoopCurrent( "Reverse Current",
                             "Inc", "Dec",
                             AdjustmentItemID::ReverseOpenLoopCurrent,
                             AdjustmentsRecordID::None,
                             false,
                             SettingsModel::SubType::Vertical ),

    _reverseOpenLoopPulseTime( "Reverse Pulse Time",
                               "Inc", "Dec",
                               AdjustmentItemID::ReverseOpenLoopPulseTime,
                               AdjustmentsRecordID::None,
                               false,
                               SettingsModel::SubType::Vertical ),

    _forceOpenLoopBackup( "Open Loop Backup",
                          "On", "Off",
                          AdjustmentItemID::ForceOpenLoopBackup,
                          AdjustmentsRecordID::None,
                          false,
                          SettingsModel::SubType::Default ),
    _popenLoopAdjustments
    {
        &_forceOpenLoopBackup,
        &_steeringOpenLoopCurrent,
        &_steeringOpenLoopPulseTime,
        &_reverseOpenLoopCurrent,
        &_reverseOpenLoopPulseTime,
},

    // NOTE: Axis is an "Axis Count" in summary
    _summary( "Summary", (HJTypes::JetAxis)HamJet::Types::Count<HJTypes::JetAxis>(), SettingsModel::MeasurementViewType::SummaryPage ),
    _steering( "Steering Nozzle", HJTypes::JetAxis::Steering, SettingsModel::MeasurementViewType::MeasurementStage ),
    _reverse( "Reverse Duct", HJTypes::JetAxis::Reverse, SettingsModel::MeasurementViewType::MeasurementStage ),
    _pjetMeasurements
    {
        &_summary,
        &_steering,
        &_reverse,
    },

    _categories
    {
        { "Engine Settings", _pengineAdjustments, _EngineAdjustmentCount, SettingsModel::CategoryType::Adjustment },
        { "Open Loop Settings", _popenLoopAdjustments, _OpenLoopAdjustmentCount, SettingsModel::CategoryType::Adjustment },
        { "Jet Setup", _pjetMeasurements, _JetMeasurementCount, SettingsModel::CategoryType::JetMeasurement },
    },
    _viewModel( "propulsion_setting_cat", BaseListViewModel::Mode::FullControl, 0, false ),
    _selectedLocation( HJTypes::PropulsionLineLocation::Unknown ),
    _selectedRole( HJTypes::JetRole::Unknown )
{
    Populate();
}

void PropulsionSettingCategoryListScreen::Populate()
{
    uint_fast8_t count = 0;
    for ( uint32_t i = 0; i < _CategoryCount; i++ )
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

void PropulsionSettingCategoryListScreen::Refresh()
{
    // Refresh the ViewModels in this Screen
    _viewModel.Refresh();
}

void PropulsionSettingCategoryListScreen::EnterFromTop()
{
    _viewModel.SetCursor( 0 );
    Refresh();
}

void PropulsionSettingCategoryListScreen::Configure( HJTypes::PropulsionLineLocation location, HJTypes::JetRole role, HJTypes::VesselPropulsionType propulsionType )
{
    // RecordIDs are set once the propulsion line location is known
    // ( i.e. once the use has selected their desired propulsion line, and entered this screen )
    _selectedLocation = location;
    _selectedRole = role;
    _viewModel.SetTitleText( HJTypes::Utilities::ToString( location, role ) );

    AVX3Types::AdjustmentsRecordID recordId = PropulsionLineRecordId( _selectedLocation );

    // The Minimum and Maximum Throttle Output Adjustments affect the Engine interface only:
    // http://hamctl/trac/ticket/10432
    {
        const bool engineIsFitted = !Utilities::PropulsionIsElectricOnly( propulsionType );
        _minimumThrottleOutput.IsFitted = engineIsFitted;
        _maximumThrottleOutput.IsFitted = engineIsFitted;
    }

    for ( uint32_t i = 0; i < _EngineAdjustmentCount; i++ )
    {
        static_cast< BaseAdjustment* >( _pengineAdjustments[i] )->SetRecordID( recordId );
    }

    const bool hasSteering = HJTypes::Utilities::RoleHasSteering( role );
    const bool hasReverse = HJTypes::Utilities::RoleHasReverse( role );

    _forceOpenLoopBackup.IsFitted = hasSteering || hasReverse;
    _steeringOpenLoopCurrent.IsFitted = _steeringOpenLoopPulseTime.IsFitted = hasSteering;
    _reverseOpenLoopCurrent.IsFitted = _reverseOpenLoopPulseTime.IsFitted = hasReverse;
    for ( uint32_t i = 0; i < _OpenLoopAdjustmentCount; i++ )
    {
        static_cast< BaseAdjustment* >( _popenLoopAdjustments[i] )->SetRecordID( recordId );
    }

    _summary.IsFitted = hasSteering || hasReverse;
    // NOTE: Axis is an "Axis Count" in summary
    // PENDING BstJ:(WLF:) This 'Axis Count' thing only works 'cos Boost Jets have Steering but no Reverse, and "Steering" is first in the list...
    // If we ever need to support Jets with Reverse but no Steering this will need considerable re-factoring... So let's hope we never do...
    _summary.Axis = hasSteering && hasReverse ? (HJTypes::JetAxis)( 2 )
                                              : hasSteering ? (HJTypes::JetAxis)( 1 )
                                                            : (HJTypes::JetAxis)( 0 );
    _steering.IsFitted = hasSteering;
    _reverse.IsFitted = hasReverse;
    for ( uint32_t i = 0; i < _JetMeasurementCount; i++ )
    {
        static_cast< JetMeasurement* >( _pjetMeasurements[i] )->Location = _selectedLocation;
    }

    Populate();
}

void PropulsionSettingCategoryListScreen::HandleNavUp()
{
    _viewModel.CursorUp();
}

void PropulsionSettingCategoryListScreen::HandleNavSelect()
{
    // Tell the MainArea to configure and show the Adjustment Screen for the adjustment displayed at the current cursor
    if ( _viewModel.IsEmpty() )
    {
        // No items in the List, Select does nothing
    }
    else
    {
        uint_fast8_t index = _viewModel.Cursor();
        _exitToSettingList( _selectedLocation, _selectedRole, _categories[ _populatedCategories[index] ] );
    }
}

void PropulsionSettingCategoryListScreen::HandleNavDown()
{
    _viewModel.CursorDown();
}
