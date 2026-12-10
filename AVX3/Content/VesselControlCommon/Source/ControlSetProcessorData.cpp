/// The Data that is used by ControlSetProcessors to allocate Demands.
/// Performs pre-processing of inputs and Propulsion-Line Output/Feedbacks.
/// Made common rather than as members of the ControlSetProcessors themselves as some of this data
/// is shared.
///

// Includes
#include "ControlSetProcessorData.h"
#include "VesselControlParameters.h"
#include "VesselControlAdjustments.h"
#include "RemoteDemandTarget.h"
#include "Transfer.h"

#include "Utilities.h"

#include "AVX3SystemModel/Caster.h"
#include "AVX3SystemModel/Layout/PropulsionLine/PropulsionOutputController.h"

#include "HJDataUtilities/Convert.h"
#include "HJDataUtilities/BitArithmetic.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Math/Math.h"

using namespace AVX3;
using namespace AVX3::ControlSetProcessorData;

using namespace HamJet::Data::Utilities;
using namespace HamJet::Types;
using namespace HamJet::Models;
using namespace HamJet::RTE::Math;
using namespace HamJet::Types::HJTypes;
using HamJet::Models::SystemModels::AVX3::InputTargetedSignalBipolarSource;
using namespace HamJet::Models::SystemModels::AVX3::Caster;


// Defines & Macros

// Global Data

// Local Data


// Constant Data

// Local Functions

// Class Implementation

//================= Standard Control Set ======================================

// NOTE that this constructor MUST be able to deal with `nullptr` for the argument
StandardControlSet::StandardControlSet( SystemModels::AVX3::RemoteControlSet* pinControlSet ) :
    IsInControl( false ),
    SteeringInput( SignalBipolar::Error ),
    SteeringDemand( PercentageBipolar::Error ),
    PortReverse( PercentageBipolar::Error ),
    PortThrottle( PercentageUnipolar::Error ),
    CentreReverse( PercentageBipolar::Error ),
    CentreThrottle( PercentageUnipolar::Error ),
    StbdReverse( PercentageBipolar::Error ),
    StbdThrottle( PercentageUnipolar::Error )
{
    auto* pstandardControlSet = Cast<SystemModels::AVX3::StandardControlSet>( pinControlSet );
    if ( pstandardControlSet == nullptr )
    {
        // Do nothing
    }
    else
    {
        SystemModels::AVX3::StandardControlSet& standardControlSet = *pstandardControlSet;

        IsInControl = true;

        // Determine the Steering Demand
        bool helmIsSupported = true;
        ValidatedUInt8 curveID = ValidatedUInt8::Error;
        SignalBipolar deadband = SignalBipolar::Error;
        if ( standardControlSet.BoundUnit() == nullptr )
        {
            // No Helm bound! This is not the end of the world - it just means we probably haven't
            // seen it yet (Helms get bound to the Source Owner once they get seen on the Bus).
            // No need to panic and ASSERT -just keep calm and carry on...
            // Steering will be left as PercentageBipolar::Error.
        }
        else
        {
            if ( standardControlSet.BoundUnit()->Type() == AVX3Types::UnitType::HJU )
            {
                curveID = DEPRECATEDVesselControlParameters::HelmJoystickCurveId();
                deadband = Utilities::JoystickDeadband;
            }
            else if ( standardControlSet.BoundUnit()->Type() == AVX3Types::UnitType::HWU )
            {
                curveID = DEPRECATEDVesselControlParameters::HelmWheelCurveId();
                deadband = Utilities::HelmDeadband;
            }
            else if ( standardControlSet.BoundUnit()->Type() == AVX3Types::UnitType::HTU )
            {
                curveID = DEPRECATEDVesselControlParameters::HelmTillerCurveId();
                deadband = Utilities::TillerDeadband;
            }
            else if ( standardControlSet.BoundUnit()->Type() == AVX3Types::UnitType::SJU )
            {
                curveID = DEPRECATEDVesselControlParameters::SteeringJoystickCurveId();
                deadband = Utilities::SteeringJoystickDeadband;
            }
            else if ( standardControlSet.BoundUnit()->Type() == AVX3Types::UnitType::XCIU )
            {
                curveID = 0;
                deadband = 0;
            }
            else
            {
                helmIsSupported = false;
                // Some new fangled kind of Helm we don't understand! That's gotta be bad...throw hands up in the air and give up!!
                _DEBUG_ASSERT_( false );
                // Steering will be left as PercentageBipolar::Error.
            }
        }

        if ( const auto steeringInput = standardControlSet.SteeringInput().Latched();
             helmIsSupported && steeringInput.has_value() )
        {
            SteeringInput = Utilities::ApplyDeadband<SignalBipolar>( steeringInput.value(), deadband );
            PercentageBipolar steeringPercentage = Convert::TypeTo<PercentageBipolar>( SteeringInput );
            SteeringDemand = Utilities::ApplyHelmCurve( steeringPercentage, curveID );
        }

        // Determine the Reverse and Throttle Demands
        PercentageUnipolar engineSyncThreshold = VesselControlAdjustments::EngineSyncAdjustment();
        if ( !standardControlSet.HasDualInputs() )
        {
            // Incomplete standard control set given, leave as default
        }
        else if ( standardControlSet.ReverseAndThrottleInputsAreCombined() )
        {
            PercentageUnipolar asternMaximumThrottle = DEPRECATEDVesselControlParameters::CombinedLeverMaximumAsternThrottle();
            SignalBipolar portInput = LatchedValueFromSource( standardControlSet.Input( InputTarget::Port,
                                                                                        ControlSurface::Combined ) );
            if ( IsInRange( portInput ) )
            {
                PortReverse = Utilities::ApplyCombinedLeverReverseCurve( portInput,
                                                                         Utilities::CombinedReverseDeadband,
                                                                         Utilities::CombinedReverseSaturation );
                PortThrottle = Utilities::ApplyCombinedLeverThrottleCurve( portInput,
                                                                           Utilities::CombinedThrottleDeadband,
                                                                           Utilities::CombinedThrottleSaturation,
                                                                           asternMaximumThrottle );
            }

            SignalBipolar centreInput = LatchedValueFromSource( standardControlSet.Input( InputTarget::Centre,
                                                                                          ControlSurface::Combined ) );
            if ( IsInRange( centreInput ) )
            {
                // This means we have a 'Centre' or 'All' Combined Lever??? Is there such a thing???
                CentreReverse = Utilities::ApplyCombinedLeverReverseCurve( centreInput,
                                                                           Utilities::CombinedReverseDeadband,
                                                                           Utilities::CombinedReverseSaturation );
                CentreThrottle = Utilities::ApplyCombinedLeverThrottleCurve( centreInput,
                                                                             Utilities::CombinedThrottleDeadband,
                                                                             Utilities::CombinedThrottleSaturation,
                                                                             asternMaximumThrottle );
            }

            SignalBipolar stbdInput = LatchedValueFromSource( standardControlSet.Input( InputTarget::Starboard,
                                                                                        ControlSurface::Combined ) );
            if ( IsInRange( stbdInput ) )
            {
                StbdReverse = Utilities::ApplyCombinedLeverReverseCurve( stbdInput,
                                                                         Utilities::CombinedReverseDeadband,
                                                                         Utilities::CombinedReverseSaturation );
                StbdThrottle = Utilities::ApplyCombinedLeverThrottleCurve( stbdInput,
                                                                           Utilities::CombinedThrottleDeadband,
                                                                           Utilities::CombinedThrottleSaturation,
                                                                           asternMaximumThrottle );
            }

            // Apply Engine Sync - But only if the levers are thrusting in the same direction,
            //                     don't want to sync with split levers.
            if ( Sign( portInput ) == Sign( stbdInput ) )
            {
                (void)Utilities::ApplyEngineSync( PortThrottle, StbdThrottle, engineSyncThreshold );
            }
        }
        else
        {
            {
                SignalBipolar portReverseInput = LatchedValueFromSource( standardControlSet.Input( InputTarget::Port,
                                                                                                   ControlSurface::Reverse ) );
                if ( IsInRange( portReverseInput ) )
                {
                    SignalBipolar reverseWithDeadband = Utilities::ApplyDeadband<SignalBipolar>( portReverseInput, Utilities::ReverseLeverDeadband );
                    PortReverse = Convert::TypeTo<PercentageBipolar>( reverseWithDeadband );
                }
            }

            {
                SignalBipolar portThrottleInput = LatchedValueFromSource( standardControlSet.Input( InputTarget::Port,
                                                                                                    ControlSurface::Throttle ) );
                if ( IsInRange( portThrottleInput ) )
                {
                    static_assert( Utilities::ThrottleLeverDeadband == Convert::ConstantTo<SignalBipolar>( 0 ),
                                   "No Throttle Dead-band support has been implemented." );

                    PortThrottle = Convert::Depolarise<PercentageUnipolar>( portThrottleInput );
                }
            }

            {
                SignalBipolar centreReverseInput = LatchedValueFromSource( standardControlSet.Input( InputTarget::Centre,
                                                                                                     ControlSurface::Reverse) );
                if ( IsInRange( centreReverseInput ) )
                {
                    // This means we have a 'Centre' or 'All' Reverse Lever...
                    SignalBipolar reverseWithDeadband = Utilities::ApplyDeadband<SignalBipolar>( centreReverseInput, Utilities::ReverseLeverDeadband );
                    CentreReverse = Convert::TypeTo<PercentageBipolar>( reverseWithDeadband );
                }
            }

            {
                SignalBipolar centreThrottleInput = LatchedValueFromSource( standardControlSet.Input( InputTarget::Centre,
                                                                                                      ControlSurface::Throttle ) );
                if ( IsInRange( centreThrottleInput ) )
                {
                    // This means we have a 'Centre' or 'All' Throttle Lever...
                    static_assert( Utilities::ThrottleLeverDeadband == Convert::ConstantTo<SignalBipolar>( 0 ),
                                   "No Throttle Dead-band support has been implemented." );

                    CentreThrottle = Convert::Depolarise<PercentageUnipolar>( centreThrottleInput );
                }
            }

            {

                SignalBipolar stbdReverseInput = LatchedValueFromSource( standardControlSet.Input( InputTarget::Starboard,
                                                                                                   ControlSurface::Reverse ) );
                if ( IsInRange( stbdReverseInput ) )
                {
                    SignalBipolar reverseWithDeadband = Utilities::ApplyDeadband<SignalBipolar>( stbdReverseInput, Utilities::ReverseLeverDeadband );
                    StbdReverse = Convert::TypeTo<PercentageBipolar>( reverseWithDeadband );
                }
            }

            {
                SignalBipolar stbdThrottleInput = LatchedValueFromSource( standardControlSet.Input( InputTarget::Starboard,
                                                                                                    ControlSurface::Throttle ) );
                if ( IsInRange( stbdThrottleInput ) )
                {
                    static_assert( Utilities::ThrottleLeverDeadband == Convert::ConstantTo<SignalBipolar>( 0 ),
                                   "No Throttle Deadband support has been implemented." );

                    StbdThrottle = Convert::Depolarise<PercentageUnipolar>( stbdThrottleInput );
                }
            }

            // Apply Engine Sync - This intentionally excludes Centre Throttle as Engine Sync is only applicable on multi targeted
            //                     throttles and dedicated centre throttles are only a thing for Boost jets...which are not supported yet.
            (void)Utilities::ApplyEngineSync( PortThrottle, StbdThrottle, engineSyncThreshold );
        }
    }
}

void StandardControlSet::OverrideSteeringInput( SignalBipolar steeringInput )
{
    SteeringInput = steeringInput;
    PercentageBipolar steeringDemand = Convert::TypeTo<PercentageBipolar>( SteeringInput );
    SteeringDemand = steeringDemand;
}

SignalBipolar StandardControlSet::LatchedValueFromSource( InputTargetedSignalBipolarSource* psource )
{
    SignalBipolar signal = SignalBipolar::Error;
    if ( psource != nullptr )
    {
        signal = psource->Value( SignalBipolar::Error );
    }
    return signal;
}

//================= Three Axis Control Set ======================================

ThreeAxisControlSet::ThreeAxisControlSet( bool isExternal /*=false*/ ) :
    IsInControl( false ),
    Surge( PercentageBipolar::Error ),
    Sway( PercentageBipolar::Error ),
    Yaw( PercentageBipolar::Error ),
    IsExternal( isExternal )
{ }

// NOTE that this constructor MUST be able to deal with `nullptr` for the argument
ThreeAxisControlSet::ThreeAxisControlSet( SystemModels::AVX3::RemoteControlSet* pinControlSet ) :
    ThreeAxisControlSet( nullptr == pinControlSet ? false : pinControlSet->IsExternal() )
{
    auto* pthreeAxisControlSet = Cast<SystemModels::AVX3::ThreeAxisControlSet>( pinControlSet );
    if ( pthreeAxisControlSet == nullptr )
    {
        // Do nothing
    }
    else
    {
        IsInControl = true;
        SystemModels::AVX3::ThreeAxisControlSet& threeAxisControlSet = *pthreeAxisControlSet;
        SignalBipolar deadband = DEPRECATEDVesselControlParameters::ZeroInputDeadband();

        Surge = ProcessInput( threeAxisControlSet.SurgeInput(), deadband );
        Sway = ProcessInput( threeAxisControlSet.SwayInput(), deadband );
        Yaw = ProcessInput( threeAxisControlSet.YawInput(), deadband );
    }
}

PercentageBipolar ThreeAxisControlSet::ProcessInput( SystemModels::AVX3::Source<SignalBipolar>& source,
                                                     SignalBipolar deadband )
{
    SignalBipolar value = SignalBipolar::Error;
    if ( const auto input = source.Latched();
         input.has_value() )
    {
        value = Utilities::ApplyDeadband( input.value(), deadband );
    }
    return Convert::TypeTo<PercentageBipolar>( value );
}


//================= Targeted Control Set ======================================

// NOTE that this constructor MUST be able to deal with `nullptr` for the argument
TargetedControlSet::TargetedControlSet( SystemModels::AVX3::RemoteControlSet* pinControlSet ) :
    IsInControl( false ),
    SteeringInput( SignalBipolar::Error ),
    _steeringIsOverridden( false ),
    _pactualControlSet( Cast<SystemModels::AVX3::TargetedControlSet>( pinControlSet ) )
{
    if ( _pactualControlSet == nullptr )
    {
        // Do nothing
    }
    else
    {
        IsInControl = true;

        // Determine the Steering Input - an average of ALL of the Steering Positions
        using SteeringInputAverage =
            IntegerAverage<HJTypes::SignalBipolar, HJTypes::SignalBipolar::BaseT, SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines>;
        SteeringInputAverage steeringAverage( HJTypes::SignalBipolar::Error );

        uint_fast8_t i = 0;
        auto* psteering = _pactualControlSet->SteeringInput( i );
        while ( psteering != nullptr )
        {
            // Only add FUNCTIONAL values to the average...
            if ( const auto steering = psteering->Latched();
                 steering.has_value() )
            {
                steeringAverage.Add( steering.value() );
            }
            i++;
            psteering = _pactualControlSet->SteeringInput( i );
        }
        SteeringInput = steeringAverage.Value();
    }
}

PercentageBipolar TargetedControlSet::SteeringDemand( PropulsionLineLocation location ) const
{
    PercentageBipolar result = PercentageBipolar::NotFitted;
    auto* pinput = _pactualControlSet->SteeringInput( location );
    if ( pinput != nullptr )
    {
        SignalBipolar value = _steeringIsOverridden ? SteeringInput
                                                    : pinput->Value( SignalBipolar::Error );
        // No dead-bands or nothing - goes straight through...
        // NOTE: XCP Demand Types are all -100<=>+100 % - there is no over-range - so this will never go outside Nominal limits
        result = Convert::TypeTo<PercentageBipolar>( value );
    }
    return result;
}

PercentageBipolar TargetedControlSet::ReverseDemand( PropulsionLineLocation location ) const
{
    PercentageBipolar result = PercentageBipolar::NotFitted;
    auto* pinput = _pactualControlSet->ReverseInput( location );
    if ( pinput != nullptr )
    {
        SignalBipolar value = pinput->Value( SignalBipolar::Error );
        // No dead-bands or nothing - goes straight through...
        // NOTE: XCP Demand Types are all -100<=>+100 % - there is no over-range - so this will never go outside Nominal limits
        result = Convert::TypeTo<PercentageBipolar>( value );
    }
    return result;
}

PercentageUnipolar TargetedControlSet::ThrottleDemand( PropulsionLineLocation location ) const
{
    PercentageUnipolar result = PercentageUnipolar::NotFitted;
    auto* pinput = _pactualControlSet->ThrottleInput( location );
    if ( pinput != nullptr )
    {
        SignalBipolar value = pinput->Value( SignalBipolar::Error );
        // No dead-bands or nothing - goes straight through...
        // NOTE: XCP Throttle Demand Type is 0<=>+100 % - there is no over-range - so this will never go outside Nominal limits
        result = Convert::Depolarise<PercentageUnipolar>( value );
    }
    return result;
}

void TargetedControlSet::OverrideSteeringInput( SignalBipolar steeringInput )
{
    SteeringInput = steeringInput;
    _steeringIsOverridden = true;
}


//================= Propulsion Lines ======================================

PropulsionLineSummary::PropulsionLineSummary( SystemModels::AVX3::SystemModel::PropulsionLineVector& propulsionLines ) :
    PortGearboxOutput( GearboxState::Unknown ),
    StbdGearboxOutput( GearboxState::Unknown ),
    NetReverseMoment( 0 )
{
    // PENDING: more work needed for boost, five or six jets
    // Note that the GearboxOutput is only actually used for allocating to a Centre jet,
    // so it's fine that we ignore PortInner/StarboardInner etc as we don't support 5 jets yet.

    // Clear the lowest bit of the propulsion line count to calculate the number of lateral (non-centre) propulsion lines.
    // Every time the propulsion line count is odd (therefore lowest bit is set) is because of the centre jet.
    uint32_t lateralPropulsionLineCount = WRITE_BITS( propulsionLines.Count(), 1, 0 );

    for ( const auto& iterator : propulsionLines )
    {
        auto& propulsionLine = iterator.Item();
        PropulsionLineLocation location = propulsionLine.BoundLocation();

        if ( !propulsionLine.ShaftEngagementControlIsFitted() )
        {
            // Cannot control shaft engagement (no gearbox and not an electric boat)
            switch ( location )
            {
            case PropulsionLineLocation::PortOuter:
                PortGearboxOutput = GearboxState::NotFitted;
                break;
            case PropulsionLineLocation::StarboardOuter:
                StbdGearboxOutput = GearboxState::NotFitted;
                break;
            default:
                // PENDING: Unhandled location
                break;
            }
        }
        else
        {
            // Use the shaft-engagement here - we care about whether thrust is
            // being delivered, not whether the physical gearbox (if it exists) is engaged
            if ( propulsionLine.PropulsionOutputController() != nullptr )
            {
                switch ( location )
                {
                case PropulsionLineLocation::PortOuter:
                    PortGearboxOutput = propulsionLine.PropulsionOutputController()->ShaftEngagementOutput().Value( GearboxState::Unknown );
                    break;
                case PropulsionLineLocation::StarboardOuter:
                    StbdGearboxOutput = propulsionLine.PropulsionOutputController()->ShaftEngagementOutput().Value( GearboxState::Unknown );
                    break;
                default:
                    // PENDING: Unhandled location
                    break;
                }
            }
        }

        // Determine the effect on the Net Reverse Moment (if any) - Rely only on Control Feedback
        auto reverseFeedback = propulsionLine.ControlReverseFeedback().Value( PercentageBipolar::Error );
        if ( HamJet::Types::IsInRange( reverseFeedback ) && ( lateralPropulsionLineCount != 0 ) )
        {
            InputTarget target = RemoteDemandTarget::GetInputTarget( propulsionLine );

            // As per the interface to ThreeAxisControlSetProcessor: the net reverse moment is positive for counter-clockwise rotation.
            // A high port reverse feedback means Port is thrusting ahead, contributing a clockwise moment.
            // A negative port reverse feedback contributes a counter-clockwise moment. The opposite is true for starboard.
            // By dividing the contribution of each Propulsion-Line by the total Propulsion-Line count contributing to the moment,
            // it ensures that the netReverseMoment stays within the scale of SignalBipolar and doesn't overflow.
            if ( target == InputTarget::Port )
            {
                NetReverseMoment = NetReverseMoment - ( reverseFeedback / (PercentageBipolar::BaseT)lateralPropulsionLineCount );
            }
            else if ( target == InputTarget::Starboard )
            {
                NetReverseMoment = NetReverseMoment + ( reverseFeedback / (PercentageBipolar::BaseT)lateralPropulsionLineCount );
            }
            else
            {
                // No contribution to the net reverse moment
            }
        }
        else
        {
            // Ignore this Propulsion-Line
        }
    }
}


PercentageShort ControlSetProcessorData::DetermineGain()
{
    PercentageShort override = PercentageShort::Error;

    if ( auto* pthreeAxisInControlSet = Cast<SystemModels::AVX3::ThreeAxisControlSet>( Transfer::ControlSetInControl() );
         pthreeAxisInControlSet != nullptr )
    {
        override = pthreeAxisInControlSet->ThreeAxisGainOverride().Value( PercentageShort::Error );
    }
    // 'Not-Fitted', 'OK', and 'Out-Of-Limit' are valid values for the override - calling code must handle these...
    return IsValid( override ) ? override
                               : VesselControlAdjustments::Gain();
}

PercentageShort ControlSetProcessorData::DetermineIdleThrottle()
{
    PercentageShort override = PercentageShort::NotFitted;

    if ( auto* pinControlSet = Transfer::ControlSetInControl();
         pinControlSet != nullptr )
    {
        // All of this `nullptr` defensiveness is actually just to prevent Exceptions during Unit Tests...
        // Only need to check the External OperatorHMIs as these are the only ones that ever provide Station Overrides (for now...)
        // PENDING: Dual SDU Support: Perhaps the OperatorHMI should be constrained by Role to enforce this
        if ( const auto* poperatingPosition = pinControlSet->ParentOperatingPosition();
             poperatingPosition != nullptr )
        {
            if ( const auto* poperatorHMI = poperatingPosition->OperatorHMIWithRole( AVX3Types::OperatorHMIRole::External );
                 poperatorHMI != nullptr )
            {
                override = poperatorHMI->IdleAdjustmentOverride().Value( PercentageShort::NotFitted );
                if ( IsInRange( override ) )
                {
                    override = Min( override, DEPRECATEDVesselControlParameters::MaximumIdleThrottleAdjustment() );
                }
            }
        }
    }
    return IsInRange( override ) ? override
                                 : VesselControlAdjustments::IdleThrottleAdjustment();
}
