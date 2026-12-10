/// Class that helps the GUI to model steering, dual reverse and dual throttle state (input/demand/feedback/output) from a Targeted Control Set.
/// Gets the data we want for the ViewModel out of the System Model TargetedControlSet Layout element (makes it look much like a Standard Control Set).
///

// Includes
#include "TargetedControlSetModel.h"

#include "HamRTime/Math/Average.h"

using namespace AVX3;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Models::SystemModels::AVX3;

using InputAverager = HamJet::RTE::Math::Average<SignalBipolar, SignalBipolar::BaseT, SystemConstraints::MaximumPropulsionLines, int32_t>;


// Class Implementation

SignalBipolar TargetedControlSetModel::GetSteeringInput( TargetedControlSet* pcontrolSet )
{
    return AverageInputs( pcontrolSet, ControlSurface::Steering );
}

SignalBipolar TargetedControlSetModel::GetReverseInput( TargetedControlSet* pcontrolSet,
                                                                 InputTarget target )
{
    SignalBipolar result = SignalBipolar::Error;
    switch ( target )
    {
    case InputTarget::Port:
        result = AverageInputs( pcontrolSet, ControlSurface::Reverse,
                                { PropulsionLineLocation::PortOuter, PropulsionLineLocation::PortInner,
                                  PropulsionLineLocation::Unknown }  );
        break;
    case InputTarget::Starboard:
        result = AverageInputs( pcontrolSet, ControlSurface::Reverse,
                                { PropulsionLineLocation::StarboardOuter, PropulsionLineLocation::StarboardInner,
                                  PropulsionLineLocation::Unknown }  );
        break;
    case InputTarget::Centre:
        result = AverageInputs( pcontrolSet, ControlSurface::Reverse,
                                { PropulsionLineLocation::CentrePort, PropulsionLineLocation::Centre,
                                  PropulsionLineLocation::CentreStarboard }  );
        break;
    case InputTarget::All:
        result = AverageInputs( pcontrolSet, ControlSurface::Reverse );
        break;
    case InputTarget::None:
    default:
        break;
    }
    return result;
}

SignalBipolar TargetedControlSetModel::GetThrottleInput( TargetedControlSet* pcontrolSet,
                                                                  InputTarget target )
{
    SignalBipolar result = SignalBipolar::Error;
    switch ( target )
    {
    case InputTarget::Port:
        result = AverageInputs( pcontrolSet, ControlSurface::Throttle,
                                { PropulsionLineLocation::PortOuter, PropulsionLineLocation::PortInner,
                                  PropulsionLineLocation::Unknown }  );
        break;
    case InputTarget::Starboard:
        result = AverageInputs( pcontrolSet, ControlSurface::Throttle,
                                { PropulsionLineLocation::StarboardOuter, PropulsionLineLocation::StarboardInner,
                                  PropulsionLineLocation::Unknown }  );
        break;
    case InputTarget::Centre:
        result = AverageInputs( pcontrolSet, ControlSurface::Throttle,
                                { PropulsionLineLocation::CentrePort, PropulsionLineLocation::Centre,
                                  PropulsionLineLocation::CentreStarboard }  );
        break;
    case InputTarget::All:
        result = AverageInputs( pcontrolSet, ControlSurface::Throttle );
        break;
    case InputTarget::None:
    default:
        break;
    }
    return result;
}


StandardControlSetViewModel::LeverType TargetedControlSetModel::GetLeverType( TargetedControlSet* pcontrolSet )
{
    if ( pcontrolSet == nullptr )
    {
        return StandardControlSetViewModel::LeverType::Unknown;
    }
    else if ( pcontrolSet->Inputs().Count() == 1 )
    {
        return StandardControlSetViewModel::LeverType::Mixed;
    }
    else
    {
        return StandardControlSetViewModel::LeverType::Separate;
    }
}

StandardControlSetViewModel::MixedLeverOrientation TargetedControlSetModel::GetMixedLeverOrientation( TargetedControlSet* pcontrolSet )
{
    if ( pcontrolSet == nullptr  )
    {
        return StandardControlSetViewModel::MixedLeverOrientation::Unknown;
    }
    else if ( pcontrolSet->Inputs().Count() == 1 )
    {
        return StandardControlSetViewModel::MixedLeverOrientation::ThrottleInner;
    }
    else
    {
        return StandardControlSetViewModel::MixedLeverOrientation::Unknown;
    }
}


SignalBipolar TargetedControlSetModel::AverageInputs( TargetedControlSet* pcontrolSet, ControlSurface surface )
{
    SignalBipolar result = SignalBipolar::Error;
    if ( pcontrolSet != nullptr )
    {
        InputAverager average( result );

        for ( auto& inputSet : pcontrolSet->Inputs() )
        {
            auto value = ExtractSignal( inputSet.Item(), surface );
            average.Add( value, IsInRange );
        }
        result = average.Value();
    }
    return result;
}

SignalBipolar TargetedControlSetModel::AverageInputs( TargetedControlSet* pcontrolSet, ControlSurface surface,
                                                               const PropulsionLineLocation (&locations)[3] )
{
    SignalBipolar result = SignalBipolar::Error;
    if ( pcontrolSet != nullptr )
    {
        InputAverager average( result );

        for ( auto location : locations )
        {
            if ( auto* pinput = pcontrolSet->Input( location );
                 pinput != nullptr )
            {
                auto value = ExtractSignal( *pinput, surface );
                average.Add( value, IsInRange );
            }
        }
        result = average.Value();
    }
    return result;
}


SignalBipolar TargetedControlSetModel::ExtractSignal( TargetedControlSetInputs& inputSignals, ControlSurface surface )
{
    SignalBipolar value = SignalBipolar::Error;
    switch ( surface )
    {
    case ControlSurface::Steering:
        value = inputSignals.Steering.Value( SignalBipolar::Error );
        break;
    case ControlSurface::Reverse:
        value = inputSignals.Reverse.Value( SignalBipolar::Error );
        break;
    case ControlSurface::Throttle:
        value = inputSignals.Throttle.Value( SignalBipolar::Error );
        break;
    case ControlSurface::Combined:
        // Not applicable to Targeted Control Sets
    default:
        break;
    }
    return value;
}
