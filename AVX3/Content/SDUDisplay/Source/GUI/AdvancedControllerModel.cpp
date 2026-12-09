/// Class that helps the GUI to model the Advanced Controller
/// Gets the data we want for the ViewModel out of the System Model.
///

#include "AdvancedControllerModel.h"
#include "MembershipManager.h"
#include "AVX3SystemModel/Caster.h"

using AVX3::AdvancedControllerModel;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Models::SystemModels::AVX3;


ThreeAxisControlSet* AdvancedControllerModel::_pthreeAxisInControlSet = nullptr;


PositionFixStatus AdvancedControllerModel::FixStatus( SystemModel& systemModel )
{
    PositionFixStatus status = PositionFixStatus::Error;
    AdvancedController* pcontroller = GetAdvancedController( systemModel );
    if ( pcontroller != nullptr )
    {
        status = pcontroller->PositionFixStatus().Value( PositionFixStatus::Error );
    }
    return status;
}

DistanceLowBipolar AdvancedControllerModel::SurgeError( SystemModel& systemModel )
{
    DistanceLowBipolar error = DistanceLowBipolar::Error;
    AdvancedController* pcontroller = GetAdvancedController( systemModel );
    if ( pcontroller != nullptr )
    {
        error = pcontroller->SetpointErrorSurge().Value( DistanceLowBipolar::Error );
    }
    return error;
}

DistanceLowBipolar AdvancedControllerModel::SwayError( SystemModel& systemModel )
{
    DistanceLowBipolar error = DistanceLowBipolar::Error;
    AdvancedController* pcontroller = GetAdvancedController( systemModel );
    if ( pcontroller != nullptr )
    {
        error = pcontroller->SetpointErrorSway().Value( DistanceLowBipolar::Error );
    }
    return error;
}

AngleDegreesBipolarShortish AdvancedControllerModel::YawError( SystemModel& systemModel )
{
    AngleDegreesBipolarShortish error = AngleDegreesBipolarShortish::Error;
    AdvancedController* pcontroller = GetAdvancedController( systemModel );
    if ( pcontroller != nullptr )
    {
        error = pcontroller->SetpointErrorYaw().Value( AngleDegreesBipolarShortish::Error );
    }
    return error;
}

AngleDegreesBipolarShortish AdvancedControllerModel::YawDelta( SystemModel& systemModel )
{
    AngleDegreesBipolarShortish delta = AngleDegreesBipolarShortish::Error;
    AdvancedController* pcontroller = GetAdvancedController( systemModel );
    if ( pcontroller != nullptr )
    {
        delta = pcontroller->SetpointDeltaYaw().Value( AngleDegreesBipolarShortish::Error );
    }
    return delta;
}

AngleDegreesShortish AdvancedControllerModel::Heading( SystemModel& systemModel )
{
    AngleDegreesShortish result = AngleDegreesShortish::Error;
    AdvancedController* pcontroller = GetAdvancedController( systemModel );
    if ( pcontroller != nullptr )
    {
        result = pcontroller->Heading().Value( AngleDegreesShortish::Error );
    }
    return result;
}

VelocityBipolar AdvancedControllerModel::Velocity( SystemModel& systemModel )
{
    VelocityBipolar result = VelocityBipolar::Error;
    AdvancedController* pcontroller = GetAdvancedController( systemModel );
    if ( pcontroller != nullptr )
    {
        result = pcontroller->SurgeVesselVelocityFeedback().Value( VelocityBipolar::Error );
    }
    return result;
}


PercentageShort AdvancedControllerModel::DetermineGain( PercentageShort fallback )
{
    PercentageShort override = PercentageShort::Error;
    if ( _pthreeAxisInControlSet != nullptr )
    {
        override = _pthreeAxisInControlSet->ThreeAxisGainOverride().Value( PercentageShort::Error );
    }
    // 'Not-Fitted', 'OK', and 'Out-Of-Limit' are valid values for the override
    // For the sake of this model, we interpret these as "Maximum Gain" (as we have the FULL range available)
    return HamJet::Types::IsInRange( override ) ? override
                                                : HamJet::Types::IsValid( override ) ? PercentageShort( PercentageShort::Maximum )
                                                                                     : fallback;
}

AdvancedController* AdvancedControllerModel::GetAdvancedController( SystemModel& systemModel )
{
    // PENDING: Figure out how to handle multiple Advanced Controllers
    // For now: take the first one
    return systemModel.FindAdvancedController( 0 );
}

void AdvancedControllerModel::HandleInControlSetUpdated( RemoteController& remoteController, const SourceEvents& eventFlags )
{
    // Only follow our current Leader...
    // Updates can only come from a Bound Unit - no need to check for BoundUnit() == nullptr
    if ( MembershipManager::IsLastSeenLeader( *remoteController.BoundUnit() ) )
    {
        _pthreeAxisInControlSet = Caster::Cast<ThreeAxisControlSet>( remoteController.RemoteControlSetInControl() );
    }
}
