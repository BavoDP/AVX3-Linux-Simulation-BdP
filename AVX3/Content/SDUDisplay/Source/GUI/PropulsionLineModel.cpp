/// Class that helps the GUI to model steering, dual/triple reverse and
/// dual/triple throttle feedback from the PropulsionLine
/// Gets the data we want for the ViewModel out of the System Model
/// PropulsionLine Layout element.
///

// Includes
#include "PropulsionLineModel.h"
#include "AVX3SystemModel/Layout/PropulsionLine/ElectricMachineInterface.h"
#include "AVX3SystemModel/Layout/PropulsionLine/Engine.h"
#include "AVX3SystemModel/Layout/PropulsionLine/Gearbox.h"
#include "AVX3SystemModel/Layout/PropulsionLine/FFSController.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HJTypes/Utilities.h"
#include "Utilities.h"
#include "HJDataUtilities/Convert.h"
#include "SDUDisplayParameters.h"
#include "DisplayModelManager.h"

// Defines & Macros

// Types

// External Functions & Data

// Global data

// Local data

// Constant data

// Local Functions

// Class Implementation

using namespace AVX3;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Data::Utilities;
using HamJet::Models::SystemModels::AVX3::PropulsionLine;
using HamJet::Models::SystemModels::AVX3::SystemConstraints;
using HamJet::Types::IsInRange;

static PropulsionLineViewModel::PropulsionLineMode ConvertToViewModelMode( AVX3Types::PropulsionLineMode mode, DirectPropulsionControlPriority dpPriority )
{
    switch (mode)
{
    case PropulsionLineMode::Initial:
        return PropulsionLineViewModel::PropulsionLineMode::Initial;
    case PropulsionLineMode::ThrottleShutdown:
        return PropulsionLineViewModel::PropulsionLineMode::ThrottleShutdown;
    case PropulsionLineMode::Local:
        return PropulsionLineViewModel::PropulsionLineMode::Local;
    case PropulsionLineMode::Backup:
        return PropulsionLineViewModel::PropulsionLineMode::Backup;
    case PropulsionLineMode::Remote:
        return PropulsionLineViewModel::PropulsionLineMode::Remote;
        case PropulsionLineMode::Direct:
            switch (dpPriority)
            {
                case DirectPropulsionControlPriority::One:
                    return PropulsionLineViewModel::PropulsionLineMode::Direct1;
                case DirectPropulsionControlPriority::Two:
                    return PropulsionLineViewModel::PropulsionLineMode::Direct2;
                case DirectPropulsionControlPriority::Three:
                    return PropulsionLineViewModel::PropulsionLineMode::Direct3;
                default:
                    // Should never happen - just pick DP1...
                    return PropulsionLineViewModel::PropulsionLineMode::Direct1;
            }
    case PropulsionLineMode::Unknown:
    default:
        break;
    }
    return PropulsionLineViewModel::PropulsionLineMode::Unknown;
}

PropulsionLineViewModel::PropulsionLineMode PropulsionLineModel::GetMode( const PropulsionLine& propulsionLine )
{
    return ConvertToViewModelMode( propulsionLine.Mode().Value( PropulsionLineMode::Unknown ),
                                   propulsionLine.DirectPropulsionInControlPriority().Value( DirectPropulsionControlPriority::None ) );
}

PropulsionLineViewModel::PropulsionLineMode PropulsionLineModel::GetNextMode( const PropulsionLine& propulsionLine )
{
    return ConvertToViewModelMode( propulsionLine.NextMode().Value( PropulsionLineMode::Unknown ),
                                   propulsionLine.NextDirectPropulsionPriority().Value( DirectPropulsionControlPriority::None ) );
}

PercentageBipolar PropulsionLineModel::GetReverseFeedback( const PropulsionLine& propulsionLine )
{
    return propulsionLine.ControlReverseFeedback().Value( PercentageBipolar::Error );
}

Signal PropulsionLineModel::GetThrottleFeedback( const PropulsionLine& propulsionLine )
{
    return propulsionLine.ControlThrottleFeedback().Value( Signal::Error );
}

bool PropulsionLineModel::FiFiIsActivated( const PropulsionLine& propulsionLine )
{
    bool activated( false );
    if ( const auto* pffsController = propulsionLine.FFSController();
         pffsController != nullptr )
    {
        const auto state = pffsController->State().Value( JETfighterState::Unknown );
        activated = HJTypes::Utilities::JETfighterIsActivated( state );
    }

    return activated;
}

PercentageShort PropulsionLineModel::GetElectricThrottleContributionFeedback( const PropulsionLine& propulsionLine, bool defaultToZero )
{
    PercentageShort contribution = PercentageShort::Error;
    contribution = propulsionLine.IndicationElectricThrottleContributionFeedback().Value( PercentageShort::Error );

    if ( defaultToZero && !IsInRange( contribution ) )
    {
        contribution = 0;
    }
    return contribution;
}


PercentageBipolar PropulsionLineModel::GetSteeringFeedback( const PropulsionLine& propulsionLine )
{
    return propulsionLine.ControlSteeringFeedback().Value( PercentageBipolar::Error );
}

RPMFeedback PropulsionLineModel::GetRPMFeedback( const PropulsionLine& propulsionLine )
{
    auto* pgearbox = propulsionLine.Gearbox();
    const auto physicalGearbox = ( pgearbox != nullptr ) ? pgearbox->ControlGearboxFeedback().Value( GearboxState::Unknown ) : GearboxState::Unknown;
    const auto shaftEngagement = propulsionLine.ControlShaftEngagementFeedback().Value( GearboxState::Unknown );
    // Feedback is used here. This way we may see a jump in the RPM, but we are presenting accurate information.
    const bool highRatioIsEngaged = shaftEngagement == GearboxState::Drive ? propulsionLine.GearboxHighRatioIsEngaged().Value( false )
                                                                           : false;

    // PENDING: We could, when in electric mode, use the EMI if available. In other modes, we can't rely on the EMI feedback being valid
    // (e.g. it may report 0 if the EM estimates RPM based on the drive frequency). This means when not in Electric mode
    // the value shown here may be different to what is shown on the Engineering Station, which only ever looks at the EMI.
    // For an Auxiliary Clutch Parallel Hybrid we could use the EMI and the Auxiliary Ratio, but for now, instead of doing this,
    // always simply use the Indication Shaft Speed from our own Shaft Speed sensor.
    // The Engine RPM feedback and Jet Shaft Speed feedback are always positive, but in Backflush we want to show a negative RPM value
    // so negate it. The EMI feedback would be bipolar and negative when in backflush.
    const auto jetShaftSpeedFeedback = Convert::TypeTo<RPMBipolar>( propulsionLine.IndicationJetShaftSpeedFeedback().Value( RPM::Error ) );
    const auto jetShaftRPM = ( shaftEngagement == GearboxState::Backflush ) ? AdditiveInverse( jetShaftSpeedFeedback ) : jetShaftSpeedFeedback;

    auto* pengine = propulsionLine.Engine();
    const auto engineRPMFeedback = ( pengine != nullptr ) ? Convert::TypeTo<RPMBipolar>( pengine->RPM().Value( RPM::Error ) ) : RPMBipolar::Error;
    const auto engineRPMFeedbackBipolar = ( shaftEngagement == GearboxState::Backflush ) ? AdditiveInverse( engineRPMFeedback ) : engineRPMFeedback;

    RatioHigh ratio = RatioHigh::NotFitted;
    if ( shaftEngagement == GearboxState::Backflush )
    {
        ratio = SDUDisplayParameters::GearboxBackflushRatio( propulsionLine.BoundLocation() );
    }
    else if ( ( shaftEngagement == GearboxState::Drive ) && highRatioIsEngaged )
    {
        ratio = SDUDisplayParameters::GearboxDriveHighRatio( propulsionLine.BoundLocation() );
    }
    else
    {
        // In 'D' or *any* gearbox state other than Backflush apply the Drive ratio. If we're in Neutral but the shaft is
        // turning (e.g. due to trailing) we still should display a non-zero number.
        ratio = SDUDisplayParameters::GearboxDriveRatio( propulsionLine.BoundLocation() );
    }

    const auto equivalentEngineRPM = Convert::MultiplyByRatio( jetShaftRPM, ratio, true );

    RPMFeedback feedback;

    // Show the actual engine RPM whenever the physical gearbox is engaged, otherwise show the Engine
    // Equivalent RPM. The rationale is that the SDU should always show what the jet-shaft is doing. As soon as the
    // engine is started the engine panel will show the engine RPM, so the skipper then has information about
    // both the engine and the jet - no need to duplicate it here.
    // Fail to Jet Shaft RPM. Rationale being that something has gone wrong and we want to be spinning down the shaft.
    // What the Engine is doing is not our concern, it will be at Idle or Off when in this state.
    // If Vessel is ExternalHbrid, always show engineRPMFeedback ( this is the RPM from external system ) regardless of physical gearbox.
    bool isExternalHybridVessel = ( SDUDisplayParameters::PropulsionType() == VesselPropulsionType::ExternalHybrid );

    bool preferActualEngineRPM = ( ( pengine != nullptr ) &&
                                   ( isExternalHybridVessel ||
                                   ( physicalGearbox == GearboxState::Drive ) ||
                                   ( physicalGearbox == GearboxState::Backflush ) ) );

    if ( preferActualEngineRPM && IsInRange( engineRPMFeedbackBipolar )  )
    {
        if ( pengine->State().Equals( Discrete::On ) )
        {
            feedback.Context = RPMContext::Engine;
        }
        else
        {
            feedback.Context = RPMContext::EngineStopped;
        }
        feedback.RPM = engineRPMFeedbackBipolar;
    }
    // If the Gearbox is engaged and the Engine RPM Sensor reads differently to the Effective Engine RPM,
    // something is probably wrong and we could show it here.
    // We could be smart here but I think it's better to be smarter in the Propulsion Controller instead.
    // So for now, just trust what's on the bus.
    else if ( IsInRange( jetShaftRPM ) && !IsInRange( equivalentEngineRPM ) )
    {
        // Fall back to Jet Shaft RPM if we don't know the Gearbox Ratio (especially on pure Electric or Series Hybrid).
        // If both are Out of Range just report the Engine Equivalent.
        feedback.Context = ( propulsionLine.ZeroThrustElectricStopIsActive().Equals( true ) ) ?
            RPMContext::ZeroThrustElectricStop : RPMContext::JetShaft;

        feedback.RPM = jetShaftRPM;
    }
    else
    {
        feedback.Context = ( propulsionLine.ZeroThrustElectricStopIsActive().Equals( true ) ) ?
            RPMContext::ZeroThrustElectricStop : RPMContext::EngineEquivalent;
        feedback.RPM = equivalentEngineRPM;
    }

    return feedback;
}

ElectricalSystemPowerMode PropulsionLineModel::GetElectricalSystemPowerMode( const PropulsionLine& propulsionLine )
{
    auto powerMode = ElectricalSystemPowerMode::Invalid;

    // Assume we're only getting the first machine for now
    static_assert( SystemConstraints::MaximumElectricMachineInterfacesPerPropulsionLine == 1 );
    const auto pmachineInterface = propulsionLine.ElectricMachineInterfaces().ItemIfExists( 0 );

    auto& systemModel = DisplayModelManager::Instance().SystemModel();

    for ( const auto& esiIter : systemModel.ElectricalSystemInterfaces() )
    {
        if ( ( pmachineInterface != nullptr ) &&
             ( esiIter.Item().ProviderReference() == pmachineInterface->ProviderReference() ) )
        {
            // We've found the ESIU for this PLine, now get the Electrical System's Power Mode.

            // Assume that each ESI only controls one Electrical System.
            static_assert( SystemConstraints::MaximumElectricalSystemsPerElectricalSystemInterface == 1 );
            auto* pelectricalSystem = esiIter.Item().ElectricalSystems().ItemIfExists( 0 );

            if ( pelectricalSystem != nullptr )
            {
                powerMode = pelectricalSystem->PowerMode().Value( ElectricalSystemPowerMode::Invalid );
                break;
            }
        }
    }

    return powerMode;
}
