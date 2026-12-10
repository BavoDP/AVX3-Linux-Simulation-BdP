/// Filtered user input for Manoeuvring a Vessel that can be updated from a:
/// StandardControlSet; ThreeAxisControlSet; NavigationControlSet; OR an AdvancedControlSetupVelocityInput message.
///

// Includes
#include "ManoeuvringInput.h"
#include "ACUControlParameters.h"
#include "ACUControlMeasurements.h"
#include "Utilities.h"

#include "HJTypes/Types.h"
#include "HJDataUtilities/Convert.h"

using AVX3::ManoeuvringInput;
using namespace AVX3::Utilities;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::RTE;


// Class Implementation

ManoeuvringInput::ManoeuvringInput() :
    _surge( NAN ),
    _sway( NAN ),
    _yaw( NAN ),
    _heading( AngleDegrees::NotFitted ),
    _maxRateOfTurn( AngularVelocity::NotFitted ),
    _hold( false )
{ }

void ManoeuvringInput::InitialiseFilters( VesselAxisTimeIntervals timeConstants, float timeStep )
{
    _surgeFilter.Init( Convert::ToFloat( timeConstants.Surge ), timeStep );
    _swayFilter.Init( Convert::ToFloat( timeConstants.Sway ), timeStep );
    _yawFilter.Init( Convert::ToFloat( timeConstants.Yaw ), timeStep );
}

void ManoeuvringInput::Update( StandardControlSet* pcontrolSet )
{
    // Not implementing hold

    float surge, sway, yaw = 0.0f;
    if ( GetControlSetInput( pcontrolSet, surge, sway, yaw ) )
    {
        _surge = surge;
        _sway = sway;
        _yaw = yaw;
    }
    else
    {
        _surge = NAN;
        _sway = NAN;
        _yaw = NAN;
    }

    Step();
}

void ManoeuvringInput::Update( ThreeAxisControlSet* pcontrolSet )
{
    if ( _hold && IsValid() )
    {
        // Keep the existing values, we've already got good ones and have been told to hold
    }
    else
    {
        float surge, sway, yaw = 0.0f;
        if ( GetControlSetInput( pcontrolSet, surge, sway, yaw ) )
        {
            _surge = surge;
            _sway = sway;
            _yaw = yaw;
        }
        else
        {
            _surge = NAN;
            _sway = NAN;
            _yaw = NAN;
        }
    }

    Step();
}

void ManoeuvringInput::Update( NavigationControlSet* pcontrolSet, ControlMode currentMode )
{
    // Ignore Hold - it's not a valid thing for Navigation Control Modes (Heading and Velocity)

    float surge = 0.0f;
    // NOTE: If these sources go Out-Of-Range or expire we keep using the last valid value.
    // This is intentional as it is safer than barfing (especially for Rate-Of-Turn Limit that would then revert to the maximum allowed).
    AngleDegrees heading = _heading;
    AngularVelocity maxRateOfTurn = _maxRateOfTurn;
    if ( GetControlSetInput( pcontrolSet, currentMode, surge, heading, maxRateOfTurn ) )
    {
        _surge = surge;
        _sway = 0.0f;
        _yaw = 0.0f;
        _heading = heading;
        _maxRateOfTurn = maxRateOfTurn;
    }
    else
    {
        _surge = NAN;
        _sway = NAN;
        _yaw = NAN;
    }

    Step();
}


void ManoeuvringInput::Update( const HamJet::Protocols::AVX3Protocol::AdvancedControlSetupVelocityInputParameterPairs& input )
{
    // Don't apply any Deadband to the Setup Commanded values
    _surge = ExtractInput( input.SurgeVelocity.GetValue() );
    _sway = ExtractInput( input.SwayVelocity.GetValue() );
    _yaw = ExtractInput( input.YawVelocity.GetValue() );
}

bool ManoeuvringInput::IsValid() const
{
    return ( Math::IsFinite( _surge ) &&
             Math::IsFinite( _sway ) &&
             Math::IsFinite( _yaw ) );
}

float ManoeuvringInput::ExtractInput( PercentageBipolar input )
{
    float returnValue = 0.0f;
    if ( IsInRange( input ) )
    {
        float inputValue = Convert::ToFloat( input );
        returnValue = inputValue / 100.0f;
    }
    else
    {
        returnValue = 0.0f;
    }
    return returnValue;
}

float ManoeuvringInput::ExtractInputAndApplyDeadband( SignalBipolar input, SignalBipolar deadband )
{
    float returnValue = 0.0f;
    if ( IsInRange( input ) )
    {
        // Use the same Deadband function as the VCU.
        SignalBipolar deadenedInput = Utilities::ApplyDeadband( input, deadband );
        returnValue = Convert::ToFloat( deadenedInput ) / 100.0f;
    }
    else
    {
        returnValue = 0.0f;
    }
    return returnValue;
}

void ManoeuvringInput::Step()
{
    if ( IsValid() )
    {
        _surge = _surgeFilter.Step( _surge );
        _sway = _swayFilter.Step( _sway );
        _yaw = _yawFilter.Step( _yaw );
    }
}

void ManoeuvringInput::Clear()
{
    _surge = 0;
    _sway = 0;
    _yaw = 0;
    _heading = AngleDegrees::NotFitted;
    _maxRateOfTurn = AngularVelocity::NotFitted;
}

bool ManoeuvringInput::GetControlSetInput( StandardControlSet* pcontrolSet,
                                           float& surge, float& sway, float& yaw )
{
    bool sourcesOK = false;

    SignalBipolar steeringInput = SignalBipolar::Error;
    SignalBipolar portInput = SignalBipolar::Error;
    SignalBipolar starboardInput = SignalBipolar::Error;

    if ( pcontrolSet != nullptr )
    {
        if ( const auto steeringSource = pcontrolSet->SteeringInput().Latched();
             steeringSource.has_value() )
        {
            // Not applying Helm curve
            // PENDING: Keep aligned with ControlModeManager helmInputIsZero!
            steeringInput = ApplyDeadband( steeringSource.value(), Convert::ConstantTo<SignalBipolar>( 8 ) );
        }

        if ( !pcontrolSet->HasDualInputs() )
        {
            // Incomplete standard control set given, leave as default
        }
        else if ( pcontrolSet->ReverseAndThrottleInputsAreCombined() )
        {
            // Not applying the CombinedLeverMaximumAsternThrottle limit,
            // nor any curves,
            // nor engine sync
            portInput = ClampToNominalLimits( LatchedValueFromSource( pcontrolSet->Input( InputTarget::Port, ControlSurface::Combined ) ) );
            starboardInput = ClampToNominalLimits( LatchedValueFromSource( pcontrolSet->Input( InputTarget::Starboard, ControlSurface::Combined ) ) );
        }
        else
        {
            // Not applying any curves,
            // nor engine sync
            {
                // Port
                SignalBipolar reverseInput = LatchedValueFromSource( pcontrolSet->Input( InputTarget::Port, ControlSurface::Reverse ) );
                SignalBipolar throttleInput = LatchedValueFromSource( pcontrolSet->Input( InputTarget::Port, ControlSurface::Throttle ) );

                if ( IsInRange( reverseInput ) &&
                     IsInRange( throttleInput ) )
                {
                    portInput = ( ClampToNominalLimits( reverseInput ) * Convert::Depolarise<Signal>( throttleInput ) ) / Signal::NominalMaximum;
                }
            }
            {
                // Starboard
                SignalBipolar reverseInput = LatchedValueFromSource( pcontrolSet->Input( InputTarget::Starboard, ControlSurface::Reverse ) );
                SignalBipolar throttleInput = LatchedValueFromSource( pcontrolSet->Input( InputTarget::Starboard, ControlSurface::Throttle ) );

                if ( IsInRange( reverseInput ) &&
                     IsInRange( throttleInput ) )
                {
                    starboardInput = ( ClampToNominalLimits( reverseInput ) * Convert::Depolarise<Signal>( throttleInput ) ) / Signal::NominalMaximum;
                }
            }
        }
    }

    if ( IsInRange( steeringInput ) &&
         IsInRange( portInput) &&
         IsInRange( starboardInput ) )
    {
        // Incredibly simple transformation from helms and levers to vessel vector:
        //  -> yaw is straight from the steering input
        //  -> surge is the average of the port and starboard inputs
        //  -> sway is the difference of the port and starboard inputs (note the sense here is important)

        surge = ( Convert::ToFloat( portInput ) + Convert::ToFloat( starboardInput ) ) / 200.0f;
        sway = ( Convert::ToFloat( portInput ) - Convert::ToFloat( starboardInput ) ) / 200.0f;
        yaw = Convert::ToFloat( steeringInput ) / 100.0f;
        sourcesOK = true;
    }
    else
    {
        // Can't do anything, don't have use-able standard in control set inputs
    }

    return sourcesOK;
}

bool ManoeuvringInput::GetControlSetInput( ThreeAxisControlSet* pcontrolSet,
                                           float& surge, float& sway, float& yaw )
{
    bool sourcesOK = false;

    const auto surgeInput = ( pcontrolSet != nullptr ) ? pcontrolSet->SurgeInput().Latched() : std::nullopt;
    const auto swayInput = ( pcontrolSet != nullptr ) ? pcontrolSet->SwayInput().Latched() : std::nullopt;
    const auto yawInput = ( pcontrolSet != nullptr ) ? pcontrolSet->YawInput().Latched() : std::nullopt;

    if ( surgeInput.has_value() && swayInput.has_value() && yawInput.has_value() )
    {
        SignalBipolar deadband = AVX3::ACUControlParameters::ZeroInputDeadband();

        surge = ExtractInputAndApplyDeadband( surgeInput.value(), deadband );
        sway = ExtractInputAndApplyDeadband( swayInput.value(), deadband );
        yaw = ExtractInputAndApplyDeadband( yawInput.value(), deadband );
        sourcesOK = true;
    }
    else
    {
        // Can't do anything, don't have usable three axis in control set inputs
    }

    return sourcesOK;
}

bool ManoeuvringInput::GetControlSetInput( NavigationControlSet* pcontrolSet, ControlMode currentMode,
                                           float& surge, AngleDegrees& heading, AngularVelocity& maxRateOfTurn )
{
    bool sourcesOK = false;

    auto maxAheadVelocity = ACUControlMeasurements::MaximumSurgeAheadVelocity();
    auto maxAsternVelocity = ACUControlMeasurements::MaximumSurgeAsternVelocity();

    if ( pcontrolSet != nullptr )
    {
        switch ( currentMode )
        {
        case ControlMode::HeadingAndVelocity:
            if ( const auto value = pcontrolSet->VelocityInput().Value( SignalBipolar::Error );
                 IsInRange( value ) )
            {
                // First, convert to an absolute Velocity - "Clamping to Nominal" *SHOULD* be superfluous - but let's be defensive...
                auto inputVelocity = Convert::TypeTo<Velocity>( Math::Abs( Convert::ScaleTo<VelocityBipolar>( ClampToNominalLimits( value ) ) ) );
                // Now re-scale as a % of the vessel max Ahead/Astern
                auto asPercentage = value >= 0 ? Convert::ScaleTo<PercentageUnipolar, Velocity>( inputVelocity, Velocity::NominalMinimum, maxAheadVelocity )
                                               : Convert::ScaleTo<PercentageUnipolar, Velocity>( inputVelocity, Velocity::NominalMinimum, maxAsternVelocity );
                if ( value >= 0 )
                {
                    surge = Convert::ToFloat( asPercentage ) / 100.0f;
                }
                else
                {
                    surge = Convert::ToFloat( asPercentage ) / -100.0f;
                }
                sourcesOK = true;
            }
            // NOTE: If these sources go Out-Of-Range or expire we keep using the last valid value.
            // This is intentional as it is safer than barfing (especially for Rate-Of-Turn Limit that would then revert to the maximum allowed).
            if ( const auto value = pcontrolSet->HeadingInput().Value( AngleDegrees::Error );
                 IsInRange( value ) )
            {
                heading = value;
            }
            if ( const auto value = pcontrolSet->RateOfTurnLimitInput().Value( AngularVelocity::Error );
                 IsInRange( value ) )
            {
                maxRateOfTurn = value;
            }
            break;

        case ControlMode::HeadingAndSurgeThrust:
            // PENDING:(WLF:) TO-DO!!!
        case ControlMode::YawThrustAndVelocity:
            // PENDING:(WLF:) TO-DO!!!
        default:
            // Not a Valid Control Mode for Navigation Control Set
            heading = AngleDegrees::NotFitted;
            maxRateOfTurn = AngularVelocity::NotFitted;
            break;
        }
    }
    else
    {
        // Can't do anything, don't have use-able navigation in control set inputs
        _heading = AngleDegrees::NotFitted;
    }
    return sourcesOK;
}


SignalBipolar ManoeuvringInput::LatchedValueFromSource( InputTargetedSignalBipolarSource* psource )
{
    SignalBipolar signal = SignalBipolar::Error;
    if ( ( psource != nullptr ) )
    {
        signal = psource->Value( SignalBipolar::Error );
    }
    return signal;
}
