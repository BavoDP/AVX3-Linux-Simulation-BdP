
#include <algorithm>

#include "HamRTime/Math/Math.h"
#include "HJDataUtilities/Lookup.h"
#include "HJTypes/Utilities.h"

#include "OperatingConditionManager.h"

#include "DanfossSeriesHybridOutput.h"
#include "ChargeControllerDirector.h"

using namespace AVX3;
using namespace HamJet::Types;
using namespace HamJet::Data::Utilities;
using namespace HamJet::RTE::Collections;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::RTE::Math;

using AVX3Types::ElectricalSystemPowerMode;
using AVX3Types::GensetContributionStrategy;
using HJTypes::Discrete;

// A Genset Power Curve consists of points defining how much Genset Power should be requested, based on the Propulsion-Power
// requirements. There is one curve defined per Strategy, configured by Parameters.
using GensetPowerCurve = OneWayLookup<HJTypes::PowerUltraHigh, HJTypes::PowerUltraHigh,
    ESIUControlInterfaceParameters::GensetPowerCurvePointCapacity>;

namespace
{

    // PENDING: Consider making a Parameter. In the mean-time, hard-coded to match the VesselPowerMode::GensetMaximum strategy,
    // as defined in the SeriesHybridVesselPowerManager.
    static constexpr GensetContributionStrategy fallbackStrategy = GensetContributionStrategy::FromConstant( 1 );

    HJTypes::PowerUltraHigh MaximumPower( GensetContributionStrategy gensetContributionStrategy )
    {
        auto maximum = Zero<HJTypes::PowerUltraHigh>;
        auto points = ESIUControlInterfaceParameters::GensetContribution( gensetContributionStrategy );
        for ( const auto& point : points )
        {
            if ( point.IsInRange() )
            {
                maximum = Maximum( maximum, point.GensetContribution );
            }
        }
        return maximum;
    }

    DanfossECSTypes::Power GensetMinimumPower()
    {
        return Convert::TypeToWithFallback<DanfossECSTypes::Power>( ESIUControlInterfaceParameters::GensetMinimumPower(),
                                                                    Zero<DanfossECSTypes::Power> );
    }

    DanfossECSTypes::Power GensetStartPower()
    {
        return Convert::TypeToWithFallback<DanfossECSTypes::Power>( ESIUControlInterfaceParameters::GensetStartPower(),
                                                                    Zero<DanfossECSTypes::Power> );
    }

    DanfossECSTypes::Power GensetWarmUpPower()
    {
        return Convert::TypeToWithFallback<DanfossECSTypes::Power>( ESIUControlInterfaceParameters::GensetWarmUpPower(),
                                                                    Zero<DanfossECSTypes::Power> );
    }

    // Check if the genset curve for the given strategy contains a point where the Genset Power is 0.
    bool CurveMayResultInZeroPower( GensetContributionStrategy gensetContributionStrategy )
    {
        auto points = ESIUControlInterfaceParameters::GensetContribution( gensetContributionStrategy );
        return std::any_of( points.begin(), points.end(),
                            []( const auto& point ) { return point.GensetContribution == Zero<HJTypes::PowerUltraHigh>; } );
    }

    // This is just a type-safe wrapper around SubtractOnlyToZero, which as a HamRTime Math function only works in terms of BaseValue.
    HJTypes::PowerUltraHigh SubtractHysteresis( HJTypes::PowerUltraHigh value, HJTypes::PowerUltraHigh hysteresis )
    {
        return HJTypes::PowerUltraHigh{ SubtractOnlyToZero( value.BaseValue(), hysteresis.BaseValue() ) };
    }

    // Given an InRange, greater than Minimum PowerUltraHigh, returns the value immediately preceeding it (i.e. a value of BaseT{1} less).
    // If the value is OOR or equal to Minimum, the result will be the result of the raw mathematics (i.e. not correct).
    const HJTypes::PowerUltraHigh PrecedingValue( HJTypes::PowerUltraHigh value )
    {
        _DEBUG_ASSERT_( IsInRange( value ) );
        _DEBUG_ASSERT_( value != HJTypes::PowerUltraHigh::Minimum );
        return HJTypes::PowerUltraHigh{ static_cast<HJTypes::PowerUltraHigh::BaseT>( value.BaseValue() - 1 ) };
    }

    /// A helper class that automatically stops a timer and clears a bool on destruction, unless disarmed beforehand.
    ///
    class StopGensetWarmUpOnExit
    {
    public:
        explicit StopGensetWarmUpOnExit( HamJet::RTE::Timing::ExpiryTimer& timer,
                                         bool& indefinite ) :
            _ptimer( &timer ),
            _pindefinite(&indefinite)
        {}

        ~StopGensetWarmUpOnExit()
        {
            if ( _ptimer != nullptr )
            {
                _ptimer->Stop();
            }
            if ( _pindefinite != nullptr )
            {
                (*_pindefinite) = false;
            }
        }

        void Disarm()
        {
            _ptimer = nullptr;
            _pindefinite = nullptr;
        }

    private:
        HamJet::RTE::Timing::ExpiryTimer* _ptimer;
        bool* _pindefinite;
    };
}

void DanfossSeriesHybridOutput::Update( bool ecsIsOnline,
                                        HJTypes::OperationalStatus dcLinkStatus,
                                        HamJet::Models::System::DanfossECS::ModeStatusFlags availableModes,
                                        std::optional<StartStopType> startStop,
                                        Discrete batteryDischargeIsAllowed,
                                        GensetContributionStrategy gensetContributionStrategy,
                                        HJTypes::PowerUltraHigh propulsionPowerDemand,
                                        bool gensetWarmUpIsRequested,
                                        bool forceDieselElectric )
{
    // Refer to http://hamctl/svn/FutureProducts/Hybrid/Software%20Architecture/DanfossECSVesselModeControl.pdf

    // All code paths that don't result in Genset Warm-Up (all but one) *must* stop the Genset Warmup.
    // In this way, a fault condition, timer expiry, or mode that means we can't action genset warmup will have
    // the effect of cancelling it.
    StopGensetWarmUpOnExit stopGensetWarmUp( _gensetWarmUpTimer, _gensetWarmUpIsIndefinitelyActive );

    // Even when not Operational, if we have a Start/Stop currently active, keep at it.
    // Because the VCU won't generate these events while not Operational, this will only be the case when:
    // 1) The Start/Stop was begun while Operational, and we have since gone Non-Operational
    // 2) We have (not yet) added the ability to Start/Stop from a Field Support Command (although the DC-Link can be
    //    energised by commanding ElectricalSystemSeriesHybridOutput and setting the mode to Electric or hybrid).
    // Note: PlugIsLocked() does not interlock Genset Starts: If the System hasn't been started, Shore Charging can't proceed anyway.
    // In this case it's fine to do a Genset Start, we will just immediately stop the genset after the start has completed.
    if ( startStop.has_value() )
    {
        // Ignore everything else, perform the Start/Stop by setting the corresponding PowerMode
        switch ( startStop.value() )
        {
            case StartStopType::Stop:
                SetOff();
                return;
            case StartStopType::SwitchboardStart:
                SetElectric();
                return;
            case StartStopType::GensetStart:
                if ( availableModes.Contains( DanfossECSTypes::ModeStatusFlagID::Hybrid ) )
                {
                    SetHybrid( GensetStartPower() );
                }
                else
                {
                    SetDieselElectric( GensetStartPower() );
                }
                return;
        }
    }

    // As specified in http://hamctl/svn/FutureProducts/Hybrid/Software%20Architecture/EHX%20Start-Stop%20Software%20Design.docx
    // If the DC-Link is not energised, we ignore Series Hybrid demands, instead we go to and remain Off until a Start Operation is demanded.
    // If the DC-Link is Pending Offline, don't set Off just yet: it may come back Online as part of an automatic fault response from Danfoss.
    if ( ecsIsOnline && dcLinkStatus != HJTypes::OperationalStatus::Invalid )
    {
        if ( dcLinkStatus == HJTypes::OperationalStatus::Offline )
        {
            SetOff();
            return;
        }
        // else: continue on with the usual logic
    }
    else
    {
        // We don't know whether the DC-Link is On or Off because we've lost comms to the ECS. We'll transition to the ECSOffline
        // state and wait until we're fully functional again before commanding or transitioning to steady state.
        _outputs = {};
        return;
    }

    if ( forceDieselElectric )
    {
        // We don't expect Danfoss to follow the Genset Power Reference in Diesel-Electric
        // But it doesn't hurt to specify the genset-max value
        SetDieselElectric( fallbackStrategy, propulsionPowerDemand );
        return;
    }

    if ( ChargeControllerDirector::PlugIsLocked() )
    {
        // Interlock to Shore Charging Mode, which prepares the DC-DC Converters for Shore Charging, and turns off the Genset.
        // Genset is interlocked while the plug is locked.
        // We can't use it, so disregard the batteryDischargeIsAllowed, gensetContributionStrategy, and gensetWarmup entirely.
        // Once we are allowed to use it again, we will pick up back where we left off.
        SetShoreCharging();
        return;
    }

    if ( !OperatingConditionManager::IsOperational() )
    {
        // Not Operational
        // If the Electrical System has been started (by any means, either a Command or it was already on), keep it on.
        // If it hasn't been started, we will leave it off from the check above.
        // This effectively makes Starting or Stopping "sticky": Going to Stopped with Field Support only changes
        // whether the DC-Link is online if you explicitly command Danfoss to do so, and once the Command ends,
        // it stays where you've left it. This makes it possible to do Jet Setup without needing to simultaneously command
        // the Danfoss Series Mode (on another screen). The Commissioning Engineer can start the Electrical System however
        // they need to, and it will then stay online for them until they explicitly choose to stop it.
        // When not Operational, we can't depend on batteryDischargeIsAllowed, gensetContributionStrategy and propulsionPowerDemand being updated.
        // We could side-step this issue by forcing Electric, however there is a use case for having the Genset online while doing Setup.
        // So, while in Setup, maintain the current Mode output, but set the Genset Power Reference to the Maximum if in a mode that needs it.
        if ( _outputs.has_value() )
        {
            const auto maximumPower = GensetMaximumPower();
            switch ( _outputs.value().Mode() )
            {
                case DanfossECSTypes::SeriesMode::Hybrid:
                    SetHybrid( maximumPower );
                    break;
                case DanfossECSTypes::SeriesMode::DieselElectric:
                    SetDieselElectric( maximumPower );
                    break;
                case DanfossECSTypes::SeriesMode::Off:
                case DanfossECSTypes::SeriesMode::Electric:
                case DanfossECSTypes::SeriesMode::ShoreCharging:
                default:
                    // Leave the outputs frozen where they were
                    break;
            }
        }
        // else: just leave the Outputs empty
        return;
    }

    if ( !HJTypes::Utilities::IsOffOrOn( batteryDischargeIsAllowed ) ||
         !IsValid( gensetContributionStrategy ) )
    {
        // Demands are invalid. Fail to Genset-Max
        SetHybridOrElectric( fallbackStrategy, propulsionPowerDemand );
        return;
    }

    // Truth table as specified in http://hamctl/svn/FutureProducts/Hybrid/Software%20Architecture/Series%20Hybrid%20Software%20Design.pdf
    // Both batteryDischargeIsAllowed and gensetContributionStrategy are guaranteed to be valid by the checks above
    if ( batteryDischargeIsAllowed == Discrete::Off )
    {
        if ( IsInRange( gensetContributionStrategy ) )
        {
            // BatteryDischarge = NOT-ALLOWED && GensetContributionStrategy = IN-RANGE
            //                  => A fall-back mode = ECS Diesel-Electric with the requested strategy
            // PENDINg - Is this actually valid? Do Danfoss follow the genset limit in Diesel-Electric?
            //           When would we want to do this anyway?
            //           Might be better to always set the genset limit to maximum in Diesel-electric
            //           and simplify this code and SetDieselElectric
            SetDieselElectric( gensetContributionStrategy, propulsionPowerDemand );
            return;
        }
        else
        {
            // Battery Discharge Off with no Genset Contribution Strategy is invalid (unless we're Off,
            // or a Shutdown is in process - but then we should have returned already).
            // Default to DieselElectric, with max Genset Power
            _DEBUG_ASSERT_( false );
            // BatteryDischarge = NOT-ALLOWED && GensetContributionStrategy = NOT-FITTED
            //                  => A fall-back mode = ECS Diesel-Electric with GensetMax
            SetDieselElectric( fallbackStrategy, propulsionPowerDemand );
            return;
        }
    }

    _DEBUG_ASSERT_( batteryDischargeIsAllowed == Discrete::On );

    // "Normal" operation modes:

    if ( !IsInRange( gensetContributionStrategy ) )
    {
        // Genset warm-up: Only available in Electric (the same check conditions the remote button availability)
        if ( gensetWarmUpIsRequested )
        {
            stopGensetWarmUp.Disarm();
            if ( const auto warmUpTime = ESIUControlInterfaceParameters::GensetWarmUpTimeLimit();
                 IsInRange( warmUpTime ) )
            {
                _gensetWarmUpTimer.StartIfNotAlreadyRunning( Convert::ToInteger<uint32_t>( warmUpTime, 1000 ) );
                _gensetWarmUpIsIndefinitelyActive = false;
            }
            else
            {
                // We need an infinite timeout
                _gensetWarmUpTimer.Stop();
                _gensetWarmUpIsIndefinitelyActive = true;
            }
        }

        if ( GensetWarmUpIsActive() )
        {
            SetHybrid( GensetWarmUpPower() );
            return;
        }
        else
        {
            // BatteryDischarge = ALLOWED && GensetContributionStrategy = NOT-FITTED
            //                  => AVX Electric Mode = ECS Electric Mode
            SetElectric();
            return;
        }
    }

    // BatteryDischarge = ALLOWED && GensetContributionStrategy = IN-RANGE
    //                  => AVX Hybrid Mode = *Either* ECS Hybrid or ECS Electric mode
    SetHybridOrElectric( gensetContributionStrategy, propulsionPowerDemand );
    return;
}

void DanfossSeriesHybridOutput::SetOff()
{
    _outputs =
    {
        DanfossECSTypes::SeriesMode::Off,
        Zero<DanfossECSTypes::Power>,
        GensetContributionStrategy::NotFitted
    };
}

void DanfossSeriesHybridOutput::SetElectric()
{
    _outputs =
    {
        DanfossECSTypes::SeriesMode::Electric,
        Zero<DanfossECSTypes::Power>,
        GensetContributionStrategy::NotFitted
    };
}

void DanfossSeriesHybridOutput::SetHybrid( DanfossECSTypes::Power gensetPower )
{
    // Fixed power - no hysteresis
    // Enforce the minimum genset power
    _outputs =
    {
        DanfossECSTypes::SeriesMode::Hybrid,
        Max( gensetPower, GensetMinimumPower() ),
        GensetContributionStrategy::NotFitted
    };
}

void DanfossSeriesHybridOutput::SetHybridOrElectric( GensetContributionStrategy gensetContributionStrategy,
                                                     HJTypes::PowerUltraHigh propulsionConsumption )
{
    // Don't apply hysteresis if the strategy changed (including if we don't have prior outputs)
    bool gensetStrategyChanged = true;
    bool wereDemandingGenset = false;
    if ( _outputs.has_value() )
    {
        const auto& prior = _outputs.value();
        gensetStrategyChanged = ( gensetContributionStrategy != prior.Strategy() );
        wereDemandingGenset = ( prior.Mode() == DanfossECSTypes::SeriesMode::Hybrid ||
                                prior.Mode() == DanfossECSTypes::SeriesMode::DieselElectric );
    }
    // else: leave at defaults

    auto gensetPower = DetermineGensetPower( gensetContributionStrategy, propulsionConsumption,
                                             gensetStrategyChanged, wereDemandingGenset );

    DanfossECSTypes::SeriesMode mode;
    // Stop the genset if the power is zero
    if ( gensetPower == Zero<DanfossECSTypes::Power> )
    {
        mode = DanfossECSTypes::SeriesMode::Electric;
    }
    else
    {
        mode = DanfossECSTypes::SeriesMode::Hybrid;
        // Enforce the minimum genset power
        // Need to do this _after_ the check for Zero above - otherwise we'd never
        // stop it. The minimum only applies if we're actually running the genset.
        gensetPower = Max( gensetPower, GensetMinimumPower() );
    }

    _outputs =
    {
        mode,
        gensetPower,
        gensetContributionStrategy
    };
}

void DanfossSeriesHybridOutput::SetDieselElectric( DanfossECSTypes::Power gensetPower )
{
    // Fixed power - no hysteresis
    _outputs =
    {
        DanfossECSTypes::SeriesMode::DieselElectric,
        gensetPower,
        GensetContributionStrategy::NotFitted
    };
}

void DanfossSeriesHybridOutput::SetDieselElectric( GensetContributionStrategy gensetContributionStrategy,
                                                   HJTypes::PowerUltraHigh propulsionConsumption )
{
    // We won't stop the genset in Diesel-Electric, so no hysteresis
    const bool applyStartHysteresis = false, applyStopHysteresis = false;
    auto gensetPower = DetermineGensetPower( gensetContributionStrategy, propulsionConsumption,
                                             applyStartHysteresis, applyStopHysteresis );
    _outputs =
    {
        DanfossECSTypes::SeriesMode::DieselElectric,
        gensetPower,
        gensetContributionStrategy
    };
}

void DanfossSeriesHybridOutput::SetShoreCharging()
{
    _outputs =
    {
        DanfossECSTypes::SeriesMode::ShoreCharging,
        Zero<DanfossECSTypes::Power>,
        GensetContributionStrategy::NotFitted
    };
}

// Returns an in-range value if a Power could be determined from the strategy and current total power consumption, otherwise Invalid
DanfossECSTypes::Power DanfossSeriesHybridOutput::DetermineGensetPower( GensetContributionStrategy gensetContributionStrategy,
                                                                        HJTypes::PowerUltraHigh propulsionPowerDemand,
                                                                        bool gensetStrategyChanged, bool wereDemandingGenset )
{
    // Should only call this when we have a valid strategy!
    _DEBUG_ASSERT_( IsInRange( gensetContributionStrategy ) );

    DanfossECSTypes::Power result = Zero<DanfossECSTypes::Power>;

    if ( const GensetPowerCurve curve{ ESIUControlInterfaceParameters::GensetContribution( gensetContributionStrategy ) };
         curve.IsValid() )
    {
        auto gensetPower = curve.Get( propulsionPowerDemand );

        if ( gensetPower == Zero<HJTypes::PowerUltraHigh> )
        {
            // Genset power demand is zero

            // Apply hysteresis when the strategy didn't change but the genset demand became zero
            if ( !gensetStrategyChanged && wereDemandingGenset )
            {
                // See if we can stop the Genset.
                // We apply both a power-based hysteresis and a time-based hysteresis
                auto gensetCurve = ESIUControlInterfaceParameters::GensetContribution( gensetContributionStrategy );
                // PENDING - building the stop-allowed lookup every time is a little inefficient, but avoids having to handle parameters changed.
                //           Given that we know the genset curve is at most 16 points, and usually much less, this is probably OK.
                std::optional<bool> canStopGenset = IsInRange( ESIUControlInterfaceParameters::HybridModeGensetHysteresis() ) ?
                    BuildGensetStopAllowedLookup( gensetCurve, ESIUControlInterfaceParameters::HybridModeGensetHysteresis() ).Get( propulsionPowerDemand ) :
                    true;
                if ( canStopGenset.value_or( true ) )
                {
                    // Out of the hysteresis band, or no hysteresis fitted, so we can stop the genset - once the delay has expired!
                    if ( const auto stopDelay = ESIUControlInterfaceParameters::HybridModeGensetStopDelayOnPowerChange();
                         IsInRange( stopDelay ) )
                    {
                        _gensetStopDelayTimer.StartIfNotAlreadyRunning( Convert::ToInteger( stopDelay, 1'000 ) );

                        if ( _gensetStopDelayTimer.IsActive() )
                        {
                            // Hold the genset power at minimum until the delay has expired
                            gensetPower = Convert::TypeTo<HJTypes::PowerUltraHigh>( GensetMinimumPower() );
                            Trace::WriteLineIf( _Trace, "%s: Applying stop delay", __FUNCTION__ );
                        }
                    }
                }
                else
                {
                    // else in the hysteresis band, set minimum power
                    gensetPower = Convert::TypeTo<HJTypes::PowerUltraHigh>( GensetMinimumPower() );
                }
            }
            // else already demanded the genset stopped, so leave it that way

            _gensetStopDelayTimer.StopIfExpired();
            _gensetStartDelayTimer.Stop();
        }
        else
        {
            if ( !wereDemandingGenset && !_gensetStartDelayTimer.IsRunning() )
            {
                // Genset power demand is non-zero, we weren't previously demanding genset, and we don't have an active start delay.
                // Check to see if we need to start a delay.
                if ( gensetStrategyChanged )
                {
                    // We apply a short delay before starting the genset when the strategy changed - this is to allow the Propulsion Power Demand
                    // to settle following a control mode change (because in Advanced Controls and Three-Axis modes we don't run the genset,
                    // and transfer back to Standard Control can occur when the throttle is high but it will be ramped down because we always
                    // enter Standard Control at idle).
                    // It only makes sense to apply this if we would actually ever stop the genset in the current strategy
                    if ( const auto initialStartDelay = ESIUControlInterfaceParameters::HybridModeGensetStartDelayOnEntry();
                         IsInRange( initialStartDelay ) &&
                         CurveMayResultInZeroPower( gensetContributionStrategy ) )
                    {
                        const auto startDelayMs = Convert::ToInteger( initialStartDelay, 1'000 );
                        Trace::WriteLineIf( _Trace, "%s: Applying strategy-change start delay of %u", __FUNCTION__, startDelayMs );
                        _gensetStartDelayTimer.Start( startDelayMs );
                    }
                }
                else
                {
                    // Start Delay on Power Change - applied whenever the strategy didn't change, and we've just started demanding genset
                    // This is designed to apply within Hybrid mode, where whether or not we demand the genset
                    // depends on the propulsion power demand.
                    // We don't need to check CurveMayResultInZeroPower as the other checks imply
                    // this will only happen in a mode where we may have not been demanding genset after entry to the mode
                    if ( const auto startDelay = ESIUControlInterfaceParameters::HybridModeGensetStartDelayOnPowerChange();
                         IsInRange( startDelay ) )
                    {
                        // See if we can start the Genset.
                        // If the parameter is set, we apply a start delay when the required power becomes non-zero while in Hybrid mode.
                        const auto startDelayMs = Convert::ToInteger( startDelay, 1'000 );
                        Trace::WriteLineIf( _Trace, "%s: Applying start delay of %u", __FUNCTION__, startDelayMs );
                        _gensetStartDelayTimer.StartIfNotAlreadyRunning( startDelayMs );
                    }

                }
            }
            // else: The genset is already running, or we're already in the middle of a delay
            if ( _gensetStartDelayTimer.IsActive() )
            {
                // Hold the genset power at zero until the delay has expired
                Trace::WriteLineIf( _Trace, "%s: Forcing zero for delay", __FUNCTION__ );
                gensetPower = Zero<HJTypes::PowerUltraHigh>;
            }

            _gensetStartDelayTimer.StopIfExpired();
            _gensetStopDelayTimer.Stop();
        }

        // DanfossECSTypes::Power is signed, so only has half the range of HJTypes::PowerUltraHigh.
        // In the unlikely event we do ever exceed 32.5MW of Generation, cap it there rather than bailing out to 0.
        if ( !Convert::TypeTo<DanfossECSTypes::Power>( gensetPower, result, true ) )
        {
            // Failed to look up a power from a valid curve: The consumption is likely OOR.
            result = DanfossECSTypes::Power::Invalid;
        }
    }
    // gensetContributionStrategy is OOR (shouldn't happen), or the curve is Invalid (most likely, empty).
    // So return 0 in these cases rather than erroring out.
    return result;
}

GensetStopAllowedLookup DanfossSeriesHybridOutput::BuildGensetStopAllowedLookup( Span<const HJTypes::PropulsionPowerGensetContributionPair*> gensetCurve,
                                                                                 HJTypes::PowerUltraHigh hysteresis )
{
    if ( gensetCurve.Count() == 0 )
    {
        // No points defined - return an invalid lookup
        return {};
    }

    const auto& gensetContributionIsZero = [] ( const auto& point ) -> bool
    {
        return point.GensetContribution == 0;
    };

    uint32_t count = 0;
    GensetStopAllowedLookup::Point stopAllowed[ESIUControlInterfaceParameters::GensetPowerCurvePointCapacity]{};

    // Special handling for a single point power curve: The actual Lookup1D interprets this as a step from 0 to Y, at the point X.
    // That's not how a BooleanLookup works, so we need to synthesise an extra point.
    // If that point is at 0 Power (RequiredPropulsionPower OR GensetContribution), then it's not a step, it's a flat line, and the normal logic works fine.
    auto& first = *gensetCurve.begin();
    if ( ( gensetCurve.Count() == 1 ) &&
         IsInRange( first.RequiredPropulsionPower ) &&
         ( first.RequiredPropulsionPower != HJTypes::PowerUltraHigh::Minimum ) &&
         !gensetContributionIsZero( first ) )
    {
        stopAllowed[count++] = { SubtractHysteresis( PrecedingValue( first.RequiredPropulsionPower ), hysteresis), true };
        stopAllowed[count++] = { SubtractHysteresis( first.RequiredPropulsionPower, hysteresis ), false };
        // allButFirst will be empty with only one point, so control flow will continue straight to the final return from here, with just these 2 points
    }
    else
    {
        // Populate the first item. If there is only one point (which is going to be Minimum or OOR), this will be it.
        stopAllowed[count++] = { first.RequiredPropulsionPower, gensetContributionIsZero( first ) };
    }

    auto allButFirst = Span( gensetCurve.begin() + 1, gensetCurve.end() );
    bool lastWasZeroPower = stopAllowed[0].Y;
    auto lastX = first.RequiredPropulsionPower;

    for ( const auto& point : allButFirst )
    {
        if ( point.RequiredPropulsionPower <= lastX )
        {
            // Not monotonic and increasing in X - break and force an invalid result
            count = 0;
            break;
        }
        lastX = point.RequiredPropulsionPower;

        bool isZeroPower = gensetContributionIsZero( point );
        if ( isZeroPower && !lastWasZeroPower )
        {
            // We have a transition from non-zero to zero power
            // Allow genset stop at the turn-on point plus the hysteresis.
            _DEBUG_ASSERT_( stopAllowed[count - 1].Y == false );
            HJTypes::PowerUltraHigh allowOffAt{ point.RequiredPropulsionPower + hysteresis };
            stopAllowed[count++] = { allowOffAt, true };
        }
        else if ( !isZeroPower && lastWasZeroPower )
        {
            // We have a transition from zero to non-zero power
            // Stop allowing stop at the turn-on point minus the hysteresis.
            // We need to check whether this is at or before the previous point - if it is we just cancel the last point
            // This will lead to the genset never turning off if the hysteresis is too large,
            // but it's up the integration and commissioning engineers to choose sensible values to prevent this.
            HJTypes::PowerUltraHigh stopAllowingOffAt{ SubtractHysteresis( point.RequiredPropulsionPower, hysteresis ) };
            _DEBUG_ASSERT_( stopAllowed[count - 1].Y == true );
            if ( stopAllowed[count - 1].X >= stopAllowingOffAt )
            {
                if ( count > 1 )
                {
                    // Remove the last point
                    count--;
                }
                else if ( stopAllowingOffAt > Zero<HJTypes::PowerUltraHigh> )
                {
                    // This is the first false point, and stopAllowingOffAt is greater than zero,
                    // so we need to push the first point back to a lower X value then add our point
                    stopAllowed[0].X = PrecedingValue( stopAllowingOffAt );
                    stopAllowed[count++] = { stopAllowingOffAt, false };
                }
                else
                {
                    // This is the first point, and stopAllowingOffAt is less than zero:
                    // stopping is not allowed between the current point and zero
                    stopAllowed[0].Y = false;
                }
            }
            else
            {
                stopAllowed[count++] = { stopAllowingOffAt, false };
            }
        }
        lastWasZeroPower = isZeroPower;
        // else no change - no need to add any points
    }
    return GensetStopAllowedLookup( stopAllowed, count );
}

DanfossECSTypes::Power AVX3::DanfossSeriesHybridOutput::GensetMaximumPower()
{
    // Result is left at Zero if failed to convert
    DanfossECSTypes::Power result = Zero<DanfossECSTypes::Power>;
    const auto power = MaximumPower( fallbackStrategy );
    // DanfossECSTypes::Power is signed, so only has half the range of HJTypes::PowerUltraHigh.
    // In the unlikely event we do ever exceed 32.5MW of Generation, cap it there rather than bailing out to 0.
    (void)Convert::TypeTo<DanfossECSTypes::Power>( power, result, true );

    return result;
}
