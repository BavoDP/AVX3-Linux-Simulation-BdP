///
///

#include "PowertrainOutput.h"

#include "OperatingConditionManager.h"
#include "PropulsionControlParameters.h"

#include "HJDataUtilities/Convert.h"
#include "HamRTime/Diagnostics/Debug.h"


using namespace AVX3;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Types;

using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::Models::SystemModels::AVX3;


PowertrainOutput::ControllerImplementation PowertrainOutput::_controller;


void PowertrainOutput::HandleNewParametersLoaded()
{
    // NOTE that this is ALWAYS called on ANY attempt to load a Node Record - REGARDLESS of the state or the usefulness of that Node Record.
    // If the Node Record is somehow unusable (including being completely absent) this is still called, but Parameters have been re-set to default.

    // Invalidate and clear-out any prior initialisation
    _controller.Destroy();

    // We assume that the ModelManager will only call this handler when Stopped or NonFunctional.
    _DEBUG_ASSERT_( ( OperatingConditionManager::OperatingConditionState() == OperatingConditionSTM::State::Stopped ) ||
                    ( OperatingConditionManager::OperatingConditionState() == OperatingConditionSTM::State::FunctionalInitialisation ) ||
                    ( OperatingConditionManager::OperatingConditionState() == OperatingConditionSTM::State::NonFunctionalWithCriticalFaults ) );

    if ( !( ( OperatingConditionManager::OperatingConditionState() == OperatingConditionSTM::State::Stopped ) ||
            ( OperatingConditionManager::OperatingConditionState() == OperatingConditionSTM::State::FunctionalInitialisation ) ||
            ( OperatingConditionManager::OperatingConditionState() == OperatingConditionSTM::State::NonFunctionalWithCriticalFaults ) ) )
    {
        // Shouldn't happen!
        _controller.Make<OutputController>();
        return;
    }

    ErrorNo status = ErrorNotInitialised;

    switch ( PropulsionControlParameters::PropulsionType() )
    {
    case HJTypes::VesselPropulsionType::ParallelHybrid:
        _controller.Make<ParallelHybridOutputController>();
        status = ErrorOK;
        break;
    case HJTypes::VesselPropulsionType::ExternalHybrid:
        _controller.Make<ExternalHybridOutputController>();
        status = ErrorOK;
        break;
    case HJTypes::VesselPropulsionType::InternalCombustion:
        _controller.Make<DieselOnlyOutputController>();
        status = ErrorOK;
        break;
    case HJTypes::VesselPropulsionType::Electric:
    case HJTypes::VesselPropulsionType::SeriesHybrid:
        // From the point of view of the Powertrain, Electric and Series Hybrid are equivalent
        _controller.Make<ElectricOnlyOutputController>();
        status = ErrorOK;
        break;
    case HJTypes::VesselPropulsionType::Invalid:
    default:
        _controller.Make<OutputController>();
        status = ErrorIllegal;
        break;
    }
    Debug::WriteLineIf( _Trace, "%s: Status = %d", __FUNCTION__, status );

    // All systems go (this may trigger PropulsionLinePowerModeSTMStateChanged):
    _controller.Get().Start();
}

void PowertrainOutput::HandleMeasurementsUpdated()
{
    // Note that this method may legitimately get called *before* the node has
    // initialised the PowertrainOutput if a change of Vessel Key is detected on startup,
    // which causes measurements to be wiped.
    // In that case it's fine to ignore this call - we rely on HandleMeasurementsUpdated being
    // called again once the node record has been loaded, after the controller has been built.
    if ( _controller.Exists() )
    {
        _controller.Get().HandleMeasurementsUpdated();
    }
}

void PowertrainOutput::HandleSystemModelUpdated()
{
    // We should ALWAYS have built one of these when this gets called - even if it's the base empty one...
    _TRACE_ASSERT_( _controller.Exists() );
    _controller.Get().HandleSystemModelUpdated();
}


void PowertrainOutput::HandlePropulsionLineModeUpdated( PropulsionLine& propulsionLine, const SourceEvents& eventFlags )
{
    // We should ALWAYS have built one of these when this gets called - even if it's the base empty one...
    _TRACE_ASSERT_( _controller.Exists() );
    _controller.Get().HandlePropulsionLineModeUpdated( propulsionLine, eventFlags );
}

void PowertrainOutput::HandleElectricMachineFeedbackUpdated( HamJet::Models::SystemModels::AVX3::ElectricMachineInterface& owner,
                                                             const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags )
{
    // We should ALWAYS have built one of these when this gets called - even if it's the base empty one...
    _TRACE_ASSERT_( _controller.Exists() );
    _controller.Get().HandleElectricMachineFeedbackUpdated( owner, eventFlags );
}


void PowertrainOutput::Update( Protected<LinearThrottle> throttleOutput,
                               Protected<JetShaftRPM> shaftSpeedOutput,
                               AVX3Types::PropulsionLineMode mode,
                               HJTypes::GearboxState shaftEngagementOutput,
                               ZeroThrustElectricStop::AtZeroThrust atZeroThrust,
                               bool isExpectedUpdate )
{
    Trace::WriteLineIf( _Trace, "%s: throttleOutput ideal: %f, limited: %f", __FUNCTION__,
                                Convert::ToFloat( throttleOutput.Ideal.Value ),
                                Convert::ToFloat( throttleOutput.Limited().Value ) );
    // We should ALWAYS have built one of these when this gets called - even if it's the base empty one...
    _TRACE_ASSERT_( _controller.Exists() );
    _controller.Get().Update( throttleOutput, shaftSpeedOutput, mode,
                              shaftEngagementOutput, atZeroThrust, isExpectedUpdate );
}


OutputController& PowertrainOutput::Controller()
{
    if ( !_controller.Exists() )
    {
        // We must be being called before Parameters have been loaded...
        // Quickly make a dummy Controller - we will throw it away as soon as Parameters get loaded anyway...
        _controller.Make<OutputController>();
    }
    return _controller.Get();
}
