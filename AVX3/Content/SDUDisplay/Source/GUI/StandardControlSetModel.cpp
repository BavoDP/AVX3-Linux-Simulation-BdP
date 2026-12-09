/// Class that helps the GUI to model steering, dual reverse and dual throttle state (input/demand/feedback/output)
/// Gets the data we want for the ViewModel out of the System Model StandardControlSet Layout element.
///

// Includes
#include "StandardControlSetModel.h"


// Class Implementation

using namespace AVX3;
using namespace HamJet::Types;
using namespace HamJet::Models::SystemModels::AVX3;


HJTypes::SignalBipolar StandardControlSetModel::GetSteeringInput( StandardControlSet* pstandardControlSet )
{
    HJTypes::SignalBipolar steering = HJTypes::SignalBipolar::Error;
    if ( pstandardControlSet != nullptr )
    {
        steering = pstandardControlSet->SteeringInput().Value( HJTypes::SignalBipolar::Error );
    }
    return steering;
}

HJTypes::SignalBipolar StandardControlSetModel::GetReverseInput( StandardControlSet* pstandardControlSet,
                                                                 HJTypes::InputTarget target )
{
    return GetInput( pstandardControlSet, target, HJTypes::ControlSurface::Reverse );
}

HJTypes::SignalBipolar StandardControlSetModel::GetThrottleInput( StandardControlSet* pstandardControlSet,
                                                                  HJTypes::InputTarget target )
{
    return GetInput( pstandardControlSet, target, HJTypes::ControlSurface::Throttle );
}

StandardControlSetViewModel::LeverType StandardControlSetModel::GetLeverType( StandardControlSet* pstandardControlSet )
{
    if ( ( pstandardControlSet == nullptr ) ||
         ( !pstandardControlSet->HasDualInputs() ) )
    {
        return StandardControlSetViewModel::LeverType::Unknown;
    }
    else if ( pstandardControlSet->ReverseAndThrottleInputsAreCombined() )
    {
        return StandardControlSetViewModel::LeverType::Combined;
    }
    else
    {
        return pstandardControlSet->HasMixedLevers() ?
               StandardControlSetViewModel::LeverType::Mixed :
               StandardControlSetViewModel::LeverType::Separate;
    }
}

StandardControlSetViewModel::MixedLeverOrientation StandardControlSetModel::GetMixedLeverOrientation( StandardControlSet* pstandardControlSet )
{
    if ( pstandardControlSet == nullptr || !pstandardControlSet->HasMixedLevers() )
    {
        return StandardControlSetViewModel::MixedLeverOrientation::Unknown;
    }

    // its a mixed lever, now determine the configuration
    switch ( pstandardControlSet->MixedLeverOrientation() )
    {
    case HJTypes::MixedLeverOrientation::ThrottleInner:
        return StandardControlSetViewModel::MixedLeverOrientation::ThrottleInner;
    case HJTypes::MixedLeverOrientation::ThrottleOuter:
        return StandardControlSetViewModel::MixedLeverOrientation::ThrottleOuter;
    case HJTypes::MixedLeverOrientation::ThrottleLeft:
        if ( pstandardControlSet->GetDualInput( 0 ) != nullptr &&
             pstandardControlSet->GetDualInput( 1 ) != nullptr )
        {
            return StandardControlSetViewModel::MixedLeverOrientation::DualThrottleLeft;
        }
        return StandardControlSetViewModel::MixedLeverOrientation::ThrottleLeft;
    case HJTypes::MixedLeverOrientation::ThrottleRight:
        if ( pstandardControlSet->GetDualInput( 0 ) != nullptr &&
             pstandardControlSet->GetDualInput( 1 ) != nullptr )
        {
            return StandardControlSetViewModel::MixedLeverOrientation::DualThrottleRight;
        }
        return StandardControlSetViewModel::MixedLeverOrientation::ThrottleRight;
    default:
        break;
    }

    return StandardControlSetViewModel::MixedLeverOrientation::Unknown;
}

HJTypes::SignalBipolar StandardControlSetModel::GetCombinedInput( StandardControlSet* pstandardControlSet,
                                                                        HJTypes::InputTarget target )
{
    return GetInput( pstandardControlSet, target, HJTypes::ControlSurface::Combined );
}


HJTypes::SignalBipolar StandardControlSetModel::GetInput( StandardControlSet* pstandardControlSet,
                                                                HJTypes::InputTarget target,
                                                                HJTypes::ControlSurface surface )
{
    HJTypes::SignalBipolar signal = HJTypes::Signal::Error;

    if ( ( pstandardControlSet != nullptr ) &&
         ( pstandardControlSet->HasDualInputs() ) )
    {
        InputTargetedSignalBipolarSource* pinput = pstandardControlSet->Input( target, surface );
        if ( pinput != nullptr )
        {
            signal = pinput->Value( HJTypes::Signal::Error );
        }
    }
    return signal;
}
