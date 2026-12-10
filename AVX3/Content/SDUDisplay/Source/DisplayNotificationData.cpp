/// Notification Data for the SDUDisplay
///

// Includes
#include "DisplayNotificationData.h"
#include "DisplayModelManager.h"
#include "ElectricalSystemSubCode.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HJTypes/Types.h"

using namespace AVX3;
using AVX3::NotificationData;
using namespace HamJet::Types;

void DisplayNotificationData::ProcessSubcode( const HamJet::Models::SystemModels::AVX3::NotificationSubCode& subCode )
{
    // Call the base implementation first (to give us the Summary)
    SummaryNotificationData::ProcessSubcode( subCode );

    // Find the other values we need
    HamJet::Models::SystemModels::AVX3::SystemModel& systemModel = DisplayModelManager::Instance().SystemModel();
    HJTypes::ControlStationName station = systemModel.ControlStationName( subCode.AreaIndex, subCode.ControlStationIndex );
    HJTypes::PropulsionLineLocation location = subCode.Location;
    HJTypes::ControlMode mode = subCode.Mode;
    HJTypes::ControlAction action = subCode.Action;

    const auto electricalSystemSubCodeVariant = subCode.ElectricalSystemSubCodeIsSystemAndSubSystemBased ?
        ElectricalSystemSubCode::SubCodeVariant::ScopeAndSystemAndInstance :
        ElectricalSystemSubCode::SubCodeVariant::ScopeAndInstance;
    ElectricalSystemSubCode electricalSystemSubCode{ subCode.ElectricalSystemSubCode, electricalSystemSubCodeVariant };
    // PENDING: Only Instance support, System Instance is not yet supported (but fortunately also not yet needed)
    HJTypes::InstanceLonger instance = subCode.Instance.IsInRange() ? HJTypes::InstanceLonger( subCode.Instance.BaseValue() )
                                                                    : electricalSystemSubCode.Instance();
    HJTypes::ElectricalSystemScope electricalSystemScope = electricalSystemSubCode.Scope();

    // Process the values into text and icons
    SummaryNotificationData::ReplaceTokens( _ptokenizedTitle, _title, MaximumTitleText0Length,
                                            station, location, mode, action, instance, electricalSystemScope, false );
    SummaryNotificationData::ReplaceTokens( _ptokenizedSecondTitle, _secondTitle, MaximumTitleText1Length,
                                            station, location, mode, action, instance, electricalSystemScope, false );
    SummaryNotificationData::ReplaceTokens( _ptokenizedIconText, _iconText, MaximumIconTextLength,
                                            station, location, mode, action, instance, electricalSystemScope, false );
    SummaryNotificationData::ReplaceTokens( _ptokenizedSecondIconText, _secondIconText, MaximumIconTextLength,
                                            station, location, mode, action, instance, electricalSystemScope, false );
    ReplaceTokens( _tokenizedIcon, _icon, mode, action );
    ReplaceTokens( _tokenizedSecondIcon, _secondIcon, mode, action );
}

void DisplayNotificationData::ReplaceTokens( const NotificationIcon input, NotificationIcon& output,
                                             HJTypes::ControlMode mode, HJTypes::ControlAction action )
{
    output = input;

    if ( output == NotificationIcon::ControlModeAndActionDependent )
    {
        switch ( mode )
        {
        case HJTypes::ControlMode::Thrust:
            output = ( action == HJTypes::ControlAction::Holding ) ? NotificationIcon::BoatWithPulse : NotificationIcon::None;
            break;
        case HJTypes::ControlMode::Velocity:
            output = ( action == HJTypes::ControlAction::Holding ) ? NotificationIcon::BoatWithPulse : NotificationIcon::None;
            break;
        case HJTypes::ControlMode::VirtualAnchor:
            output = NotificationIcon::BoatWithAnchor;
            break;
        case HJTypes::ControlMode::StationKeeping:
            output = NotificationIcon::BoatWithArrow;
            break;
        case HJTypes::ControlMode::HeadingAndVelocity:
            output = NotificationIcon::BoatWithForwardArrow;
            break;
        default:
            output = NotificationIcon::None;
            break;
        }
    }
    else
    {
        // Do nothing
    }
}
