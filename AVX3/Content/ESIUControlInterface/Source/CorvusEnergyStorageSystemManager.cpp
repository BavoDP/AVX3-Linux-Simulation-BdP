#include "CorvusEnergyStorageSystemManager.h"
#include "CorvusESSModelManager.h"
#include "ChargeControllerDirector.h"
#include "ESIUControlInterfaceParameters.h"
#include "EthernetMuxManager.h"
#include "ESIUControlInterface.h"

using namespace AVX3;
using namespace HamJet::Models::System;
using namespace HamJet::Types;
using namespace HamJet::Data;
using namespace HamJet::Data::Utilities;
using namespace HamJet::RTE::Collections;
using namespace HamJet::RTE::Math;

using HamJet::Types::HJTypes::ElectricalSystemScope;
using HamJet::Types::HJTypes::ElectricalSystemComponent;
using CorvusESS::ConstBatteryStringVec;

namespace
{
    // PENDING: Currently we require that all strings have the same energy capacity.
    HamJet::Types::HJTypes::Energy _stringNominalEnergy;

    HJTypes::TimeIntervalSuperHighShortish TimeToChargeOrDischarge( float energyInKWh, uint32_t powerInW )
    {
        // Energy is reported in kWh, Power is in W. To determine seconds, first convert kWh to Joules (Watt-seconds):
        // 1000 W per kW, 60 minutes per hour, 60 seconds per minute, 3,600,000 W.s per kwH:
        float energyInJoules = energyInKWh * 3'600'000.0f;
        // Now a simple division gives seconds, which are the units for TimeIntervalSuperHighCoarse:
        float secondsRemaining = energyInJoules / powerInW;
        return Convert::FloatTo<HJTypes::TimeIntervalSuperHighShortish>( secondsRemaining );
    }

    /// Returns a Vector containing the set of "connectable" battery strings. If any string is connected to the bus,
    /// then all connected strings are returned. Otherwise, all the fault-free strings are returned.
    /// Note that the returned vector contains pointers to BatteryString(s), which are guaranteed to be non-null.
    const ConstBatteryStringVec ConnectableOrConnectedStrings( const CorvusESS::BatteryStringGroup& group )
    {
        ConstBatteryStringVec connectableStrings;
        for ( const auto& iter : group.BatteryStrings() )
        {
            auto& string = iter.Item();
            if ( string.OperationalStatus() == HJTypes::OperationalStatus::Online )
            {
                connectableStrings.Add( &string );
            }
        }

        // If any string is connected, then we return the collection of connected strings.
        if ( connectableStrings.Count() > 0 )
        {
            return connectableStrings;
        }

        // If none are connected, then return the collection of fault-free strings.
        for ( const auto& iter : group.BatteryStrings() )
        {
            auto& string = iter.Item();
            if ( !string.HasStringFault() && !string.HasDisconnectorFault()  )
            {
                connectableStrings.Add( &string );
            }
        }

        return connectableStrings;
    }

    HJTypes::Energy BatteryStringGroupAvailableEnergy( const CorvusESS::BatteryStringGroup& group )
    {
        // The formulae used to calculate AvailableEnergy, SoC and RemainingTime are described in the document here
        // http://hamctl/svn/FutureProducts/Hybrid/F2569%20Fullers/Corvus/EHX%20SoC%20Calculations%20-%20Corvus.docx

        if ( !IsInRange( _stringNominalEnergy ) )
        {
            return HJTypes::Energy::Error;
        }

        auto strings = ConnectableOrConnectedStrings( group );
        if ( strings.Count() == 0 )
        {
            // If there are no connectable strings then we report zero available energy.
            return Zero<HJTypes::Energy>;
        }

        const auto socMinimum = ESIUControlInterfaceParameters::BatteryDeadFlatIfBelowReportedSOC();

        // The smallest "fraction of energy" remaining amongst strings in the group.
        std::optional<float> minEnergyFraction;
        for ( const auto* pstring : strings )
        {
            const auto soc = pstring->StateOfCharge();
            const auto sohValue = pstring->StateOfHealth();

            if ( soc.HasValue() )
            {
                auto socValue = soc.Value();
                if ( socValue.IsInRange() && sohValue.IsInRange() && socMinimum.IsInRange() )
                {
                    float energyFraction = ( socValue.ToFloat() - socMinimum.ToFloat() ) * sohValue.ToFloat() / 10000.f;
                    if ( !minEnergyFraction.has_value() ||
                         ( energyFraction < minEnergyFraction.value() ) )
                    {
                        minEnergyFraction = energyFraction;
                    }
                }
            }
        }

        if ( minEnergyFraction.has_value() )
        {
            float groupEnergy = minEnergyFraction.value() *
                                    _stringNominalEnergy.ToFloat() *
                                    static_cast<float>( strings.Count() );

            // We clamp the result to the range because the remaining energy in the lowest string might be negative if it's been over discharged.
            static constexpr bool clampToRange = true;
            // FloatTo applies "swedish" rounding, up/down to the nearest 0.1kWh
            return Convert::FloatTo<HJTypes::Energy>( groupEnergy, clampToRange );
        }

        return HJTypes::Energy::Error;
    }

    /// Returns the expected energy required to charge all strings in the group to Full. Strings are not charged
    /// individually, only as a group.
    HJTypes::Energy BatteryStringGroupRequiredChargeEnergy( const CorvusESS::BatteryStringGroup& group )
    {
        const auto socMaximum = ESIUControlInterfaceParameters::BatteryFullIfBelowReportedSOC();

        auto strings = ConnectableOrConnectedStrings( group );

        // The largest "fraction of energy" until charged to 100% user facing SoC amongst strings in the group.
        std::optional<float> maxEnergyFraction;
        for ( const auto* pstring : strings )
        {
            const auto soc = pstring->StateOfCharge();
            const auto sohValue = pstring->StateOfHealth();

            if ( soc.HasValue() )
            {
                auto socValue = soc.Value();
                if ( socValue.IsInRange() && sohValue.IsInRange() && socMaximum.IsInRange() )
                {
                    float energyFraction = ( socMaximum.ToFloat() - socValue.ToFloat() ) * sohValue.ToFloat() / 10000.f;
                    if ( !maxEnergyFraction.has_value() ||
                         ( energyFraction > maxEnergyFraction.value() ) )
                    {
                        maxEnergyFraction = energyFraction;
                    }
                }
            }
        }

        if ( maxEnergyFraction.has_value() )
        {
            float groupEnergy = maxEnergyFraction.value() *
                                    _stringNominalEnergy.ToFloat() *
                                    static_cast<float>( strings.Count() );

            // We clamp the result to the range because the required charge energy can be negative if it's been over charged.
            static constexpr bool clampToRange = true;
            // FloatTo applies "swedish" rounding, up/down to the nearest 0.1kWh
            return Convert::FloatTo<HJTypes::Energy>( groupEnergy, clampToRange );
        }

        return HJTypes::Energy::Error;
    }

    HJTypes::Energy BatteryStringGroupNominalEnergy( const CorvusESS::BatteryStringGroup& group )
    {
        const auto socMaximum = ESIUControlInterfaceParameters::BatteryFullIfBelowReportedSOC();
        const auto socMinimum = ESIUControlInterfaceParameters::BatteryDeadFlatIfBelowReportedSOC();

        if ( !socMaximum.IsInRange() || !socMinimum.IsInRange() || !_stringNominalEnergy.IsInRange() )
        {
            return HJTypes::Energy::Error;
        }

        // The "fraction of energy" when the group is fully charged relative to its nominal energy capactity at design-time.
        std::optional<float> availableEnergyFraction;

        for ( const auto& iter: group.BatteryStrings() )
        {
            const auto& string = iter.Item();
            const auto sohValue = string.StateOfHealth();
            // PENDING: If a string is not visible, we won't see its SoH value, so the string will be excluded from SoC
            // calculations. Should we instead assume worst-case of 100% SoH for dropped strings?
            if ( sohValue.IsInRange() )
            {
                if ( !availableEnergyFraction.has_value() )
                {
                    availableEnergyFraction = 0.f;
                }
                availableEnergyFraction = availableEnergyFraction.value() + ( sohValue.ToFloat() / 100.f );
            }
        }

        if ( availableEnergyFraction.has_value() )
        {
            float nominalEnergy = ( socMaximum.ToFloat() - socMinimum.ToFloat() ) / 100.f *
                                    _stringNominalEnergy.ToFloat() *
                                    availableEnergyFraction.value();

            // We clamp the result to the range because the remaining energy in the lowest string might be negative if it's been over discharged.
            static constexpr bool clampToRange = true;
            // FloatTo applies "swedish" rounding, up/down to the nearest 0.1kWh
            return Convert::FloatTo<HJTypes::Energy>( nominalEnergy, clampToRange );
        }

        return HJTypes::Energy::Error;
    }

    /// Returns the estimated available energy for discharge by the ESS as if each string were charged up to the upper
    /// battery SoC limit. The returned value depends on battery State of Health, but it independent of SoC.
    ///
    HJTypes::Energy NominalAvailableEnergy()
    {
        auto& model = CorvusESSModelManager::Instance().SystemModel();

        Sum<HJTypes::Energy> nominalEnergy;
        for ( const auto& groupIter : model.BatteryStringGroups() )
        {
            auto& group = groupIter.Item();
            auto groupNominal = BatteryStringGroupNominalEnergy( group );

            if ( IsInRange( groupNominal ) )
            {
                // Note: Sum<T> will set the result to ::Error if an overflow occurs.
                nominalEnergy.Add( groupNominal );
            }
        }
        return nominalEnergy.Value();
    }

    bool BatteryStringAtOrBelow( const HJTypes::PercentageShortish limit,
                                 const CorvusESS::BatteryString& string )
    {
        const auto soc = string.StateOfCharge().ValueAs<HJTypes::PercentageShortish>();
        return ( soc.IsInRange() && limit.IsInRange() &&
               ( soc <= limit ) );
    }

    bool BatteryStringAtOrAbove( const HJTypes::PercentageShortish limit,
                                 const CorvusESS::BatteryString& string )
    {
        const auto soc = string.StateOfCharge().ValueAs<HJTypes::PercentageShortish>();
        return ( soc.IsInRange() && limit.IsInRange() &&
               ( soc >= limit ) );
    }

    struct StringAtOrBelow
    {
        bool ConnectedOnly;
        HJTypes::PercentageShortish Limit;

        bool operator()( const ConstVectorIterator<CorvusESS::BatteryString>& iter ) const
        {
            return ( !ConnectedOnly || ( iter.Item().OperationalStatus() == HJTypes::OperationalStatus::Online ) ) &&
                BatteryStringAtOrBelow( Limit, iter.Item() );
        }
    };
}

CorvusEnergyStorageSystemManager::CorvusEnergyStorageSystemManager() :
    _currentPower( HJTypes::PowerUltraHighBipolar::Error ),
    _averagedPower( 0 )
{
    static_assert( EnergyStorageSystemManager::ExpectedTickRate == 100 );

    // PENDING: We should be handling NewParametersLoaded to support CAP. This wasn't done because this class isn't instantiated
    // until the NodeRecord is loaded. EHXSW-266 https://hamiltonjet.atlassian.net/browse/EHXSW-266?atlOrigin=eyJpIjoiZjYxOWZjMTcwYzU1NDI2ZDhkMWZlNTM1YmI2NTliOTUiLCJwIjoiaiJ9

    // Configure the filter's time constant
    auto timeConst = ESIUControlInterfaceParameters::RangeFeedbackTimeConstant();
    if ( IsInRange( timeConst ) )
    {
        auto timeConstMillis = Convert::ToInteger<uint32_t, HJTypes::TimeIntervalShorter>( timeConst, 1000 );
        // TimerInterval max is ~65s, should not be possible for this to overflow UINT16_MAX
        uint16_t averageCount = static_cast<uint16_t>( timeConstMillis / EnergyStorageSystemManager::ExpectedTickRate );
        _averagedPower.SetNumberOfSamples( averageCount );
    }

    // If we've got here then we already know a Corvus ESS is fitted.
    _stringNominalEnergy = ESIUControlInterface::Binding().CorvusESS.BatteryStringConfiguration.Capacity;
}

ElectricalSystemScope CorvusEnergyStorageSystemManager::Scope() const
{
    if ( !CorvusESSModelManager::Exists() )
    {
        return ElectricalSystemScope::Unknown;
    }
    const auto& model = CorvusESSModelManager::Instance().SystemModel();
    return model.Scope();
}

HJTypes::Discrete CorvusEnergyStorageSystemManager::ConnectionState() const
{
    if ( !CorvusESSModelManager::Exists() )
    {
        return HJTypes::Discrete::Error;
    }

    const auto& model = CorvusESSModelManager::Instance().SystemModel();
    HJTypes::Discrete connectionState = HJTypes::Discrete::Error;

    for ( const auto& groupIter : model.BatteryStringGroups() )
    {
        const auto& bsc = groupIter.Item().BatterySystemController();
        if ( bsc.NumberOfConnectedStrings().HasValue() )
        {
            connectionState =
                ( bsc.NumberOfConnectedStrings().Value() > 0 ) ?
                HJTypes::Discrete::On :
                HJTypes::Discrete::Off;
        }

        // If any string is connected then the ESS is considered On.
        if ( connectionState == HJTypes::Discrete::On )
        {
            break;
        }
    }

    return connectionState;
}

HJTypes::Signal CorvusEnergyStorageSystemManager::StateOfCharge() const
{
    auto availableEnergy = AvailableEnergy();
    auto nominalEnergy = NominalAvailableEnergy();

    if ( availableEnergy.IsInRange() && nominalEnergy.IsInRange() )
    {
        // If battery strings have been overcharged, i.e., greater than the SoC Full Limit, then it's possible that the
        // available energy is greater than the nominal maximum. In this case we don't want to report ::Error, so the value
        // is clamped to the nominal range of [0, 100].
        return ClampToNominalLimits(
                    Convert::ScaleTo<HJTypes::Signal, HJTypes::Energy>( availableEnergy, Zero<HJTypes::Energy>, nominalEnergy ) );
    }

    return HJTypes::Signal::Error;
}

HJTypes::PowerUltraHighBipolar CorvusEnergyStorageSystemManager::Power() const
{
    if ( !CorvusESSModelManager::Exists() )
    {
        return HJTypes::PowerUltraHighBipolar::NotFitted;
    }

    const auto& model = CorvusESSModelManager::Instance().SystemModel();
    std::optional<float> totalPower;

    for ( const auto& groupIter : model.BatteryStringGroups() )
    {
        const auto bsc = groupIter.Item().BatterySystemController();
        auto groupPower = BatteryStringGroupPower( bsc );

        if ( groupPower.has_value() )
        {
            if ( !totalPower.has_value() )
            {
                totalPower = 0.f;
            }
            totalPower = totalPower.value() + groupPower.value();
        }
    }

    return totalPower.has_value() ?
        Convert::FloatTo<HJTypes::PowerUltraHighBipolar>( totalPower.value() ) :
        HJTypes::PowerUltraHighBipolar::Error;
}

HJTypes::EnergyStorageSystemStatus CorvusEnergyStorageSystemManager::Status() const
{
    switch ( ConnectionState() )
    {
    case HJTypes::Discrete::On:
    {
        if ( ChargeControllerDirector::Exists() &&
             ChargeControllerDirector::Instance().ChargingIsInProgress() )
        {
            return HJTypes::EnergyStorageSystemStatus::ShoreCharging;
        }
        const auto powerOutOfBattery = Power();
        if ( !IsInRange( powerOutOfBattery ) || powerOutOfBattery >= Zero<HJTypes::PowerUltraHighBipolar> )
        {
            // If we know the battery is connected, but not the power, default to discharging
            return HJTypes::EnergyStorageSystemStatus::Discharging;
        }
        // else:
        return HJTypes::EnergyStorageSystemStatus::VesselCharging;
    }
    case HJTypes::Discrete::Off:
        return HJTypes::EnergyStorageSystemStatus::Disconnected;
    case HJTypes::Discrete::NotFitted:
        return HJTypes::EnergyStorageSystemStatus::NotFitted;
    case HJTypes::Discrete::Error:
    default:
        return HJTypes::EnergyStorageSystemStatus::Unknown;
    }
}

/// Returns the expected time remaining until a string is discharged to SoCLowLow.
/// This is calculated as the shortest time remaining amongst string groups that are discharging.
/// If all groups are charging (or zero power), then ::OutOfRangeHigh is returned.
///
HJTypes::TimeIntervalSuperHighShortish CorvusEnergyStorageSystemManager::TimeRemainingAtCurrentDischargePower() const
{
    auto powerAveraged = AveragePower();
    if ( !powerAveraged.IsInRange() )
    {
        return HJTypes::TimeIntervalSuperHighShortish::Error;
    }
    else if ( powerAveraged <= 0 )
    {
        // Like for TimeToFullCharge, we return OutOfRange when the net power is discharging the battery.
        return HJTypes::TimeIntervalSuperHigh::OutOfRangeHigh;
    }
    // else - net power is out of the battery system, we can report time remaining.

    const auto& model = CorvusESSModelManager::Instance().SystemModel();
    HJTypes::TimeIntervalSuperHighShortish timeRemaining = HJTypes::TimeIntervalSuperHighShortish::Error;

    for ( const auto& groupIter : model.BatteryStringGroups() )
    {
        const auto& group = groupIter.Item();

        auto groupAvailable = BatteryStringGroupAvailableEnergy( group );
        auto groupPower = BatteryStringGroupPower( group.BatterySystemController() );

        HJTypes::TimeIntervalSuperHighShortish groupTimeToDischarge = HJTypes::TimeIntervalSuperHighShortish::Error;

        if ( IsInRange( groupAvailable ) && groupPower.has_value() )
        {
            // Only consider this group if it is not charging.
            groupTimeToDischarge = ( groupPower >= 0 ) ?
                TimeToChargeOrDischarge( groupAvailable.ToFloat(),
                                         static_cast<uint32_t>( Abs( groupPower.value() ) ) ) :
                HJTypes::TimeIntervalSuperHighShortish::OutOfRangeHigh;
        }

        if ( IsValid( groupTimeToDischarge ) )
        {
            if ( IsInRange( timeRemaining ) )
            {
                if ( IsInRange( groupTimeToDischarge ) )
                {
                    // take the minimum time remaining amongst discharging string groups
                    timeRemaining = Minimum( timeRemaining, groupTimeToDischarge );
                }
                // else - groupTimeToDischarge is OutOfRangeHigh, i.e., it's not discharging, leave timeRemaining where it is.
            }
            else
            {
                // assign the valid value, either InRange or OutOfRangeHigh
                timeRemaining = groupTimeToDischarge;
            }
        }
    }

    return timeRemaining;
}

/// Returns the expected time remaining until the battery system's aggregated SoC is 100%.
/// This is calculated as the longest time remaining amongst string groups that are charging.
/// If all groups are discharging (or zero power), then ::OutOfRangeHigh is returned.
///
HJTypes::TimeIntervalSuperHighShortish CorvusEnergyStorageSystemManager::TimeToFullCharge() const
{
    if ( !CorvusESSModelManager::Exists() )
    {
        return HJTypes::TimeIntervalSuperHighShortish::NotFitted;
    }

    auto powerAveraged = AveragePower();
    if ( !powerAveraged.IsInRange() )
    {
        return HJTypes::TimeIntervalSuperHighShortish::Error;
    }
    else if ( powerAveraged >= 0 )
    {
        // We return OutOfRange when the net power is discharging the battery. This prevents us erroneously showing the
        // system as charging on the EHDU when strings are passively moving charge between each other. As the algorithm
        // implemented below uses the longest TTC amongst any group.
        return HJTypes::TimeIntervalSuperHighShortish::OutOfRangeHigh;
    }

    const auto& model = CorvusESSModelManager::Instance().SystemModel();
    HJTypes::TimeIntervalSuperHighShortish timeRemaining = HJTypes::TimeIntervalSuperHighShortish::Error;

    // We want the longest time it will take to charge any of the strings to full, which will be the string with the lowest SOC
    // PENDING - Depending on what SOC we're charging to, and the specifics of the battery chemistry, a linear charging rate
    //         may or may not be a good assumption. We could add a de-rating curve here to account for the fact the charge power
    //         will drop with SOC - the time remaining would then need to be based on the integral of this curve.
    //         Also, If the strings within a group are imbalanced, we probably won't actually be able to charge the lowest SOC string
    //         to full as charging will stop when the highest SOC string gets to full (unless we allow some overage when SOC limits are
    //         lower than what the battery can safely do).
    //         See http://hamctl/trac/ticket/9469

    for ( const auto& groupIter : model.BatteryStringGroups() )
    {
        const auto& group = groupIter.Item();

        auto chargeEnergy = BatteryStringGroupRequiredChargeEnergy( group );
        auto groupPower = BatteryStringGroupPower( group.BatterySystemController() );

        HJTypes::TimeIntervalSuperHighShortish groupTimeToCharge = HJTypes::TimeIntervalSuperHighShortish::Error;

        if ( IsInRange( chargeEnergy ) && groupPower.has_value() )
        {
            // Positive power indicates discharge. In this case we return ::OutOfRangeHigh, which will hide these fields on the HMI,
            // or be ignored when aggregating.
            // Note: Corvus only reports power consumption in integer kW, so the minimum generation is 1000 W.
            if ( groupPower >= 0 )
            {
                groupTimeToCharge = HJTypes::TimeIntervalSuperHighShortish::OutOfRangeHigh;
            }
            else
            {
                groupTimeToCharge = TimeToChargeOrDischarge( chargeEnergy.ToFloat(),
                                                             static_cast<uint32_t>( Abs( groupPower.value() ) ) );
            }
        }

        if ( IsValid( groupTimeToCharge ) )
        {
            if ( IsInRange( timeRemaining ) )
            {
                if ( IsInRange( groupTimeToCharge ) )
                {
                    // take the maximum time remaining amongst charging string groups
                    timeRemaining = Maximum( timeRemaining, groupTimeToCharge );
                }
                // else - groupTimeToCharge is OutOfRangeHigh, i.e., it's not charging, leave timeRemaining where it is.
            }
            else
            {
                // assign the valid value, either InRange or OutOfRangeHigh
                timeRemaining = groupTimeToCharge;
            }
        }
    }

    return timeRemaining;
}

HJTypes::Energy CorvusEnergyStorageSystemManager::AvailableEnergy() const
{
    auto& model = CorvusESSModelManager::Instance().SystemModel();

    Sum<HJTypes::Energy> availableEnergy;
    for ( const auto& groupIter : model.BatteryStringGroups() )
    {
        auto& group = groupIter.Item();
        auto groupAvailable = BatteryStringGroupAvailableEnergy( group );

        if ( IsInRange( groupAvailable ) )
        {
            // Note: Sum<T> will set the result to ::Error if an overflow occurs.
            availableEnergy.Add( groupAvailable );
        }
    }
    return availableEnergy.Value();
}

bool CorvusEnergyStorageSystemManager::EnergyStorageSystemHasFault() const
{
    auto& model = CorvusESSModelManager::Instance().SystemModel();

    return model.HasFault();
}

bool CorvusEnergyStorageSystemManager::HandleResetRequest( const ResetRequest& request )
{
    if ( !CorvusESSModelManager::Exists() )
    {
        return false;
    }

    bool haveMux = EthernetMuxManager::HasMux();

    const auto& model = CorvusESSModelManager::Instance().SystemModel();

    bool handled = false;

    switch ( request.Component )
    {
    case ElectricalSystemComponent::ElectricalSystem:
    case ElectricalSystemComponent::ElectricalControlSystem:
    case ElectricalSystemComponent::ElectricalSystemInterface:
    case ElectricalSystemComponent::DCHouseLoad:
    case ElectricalSystemComponent::DCHouseLoadConverter:
    case ElectricalSystemComponent::PropulsionInverter:
    case ElectricalSystemComponent::ElectricPropulsionLine:
    case ElectricalSystemComponent::BatteryConverter:
    case ElectricalSystemComponent::ACHouseLoad:
    case ElectricalSystemComponent::ACHouseLoadInverter:
    case ElectricalSystemComponent::Genset:
    case ElectricalSystemComponent::GensetInverter:
    case ElectricalSystemComponent::ShoreChargingSystem:
    case ElectricalSystemComponent::ShoreChargingInlet:
    case ElectricalSystemComponent::ElectricMachine:
    case ElectricalSystemComponent::Invalid:
    case ElectricalSystemComponent::None:
        // Not supported
        break;
    case ElectricalSystemComponent::EnergyStorageSystem:
    case ElectricalSystemComponent::BatteryString:
    case ElectricalSystemComponent::BatteryStringArray:
    case ElectricalSystemComponent::BatteryStringGroup:
    case ElectricalSystemComponent::BatteryStack:
        // Note - for F2569 Fullers we leave all ESS resets up to Danfoss.
        // This means that when the user presses the reset button for an alarm related to one of
        // these components, we need to tell Danfoss to reset the "Store", i.e. the Battery String Group.
        // This is handled in the ElecticalSystemResetManager, but this class has been left in place unless
        // we need to change this approach in a hurry.
        // If we do ever need to actually reset the Corvus ESS directly, note that:
        //   - We can reset each array (i.e. battery string group), however the "Array Connection" command
        //     is disabled while the Reset command is held high, so we need to check with Danfoss that they are happy
        //     for us to do Resets.
        //   - We need to monitor the two-register "Command Acknowledge" to determine when to write
        //     0 back to the Reset register. The two-register "Command Acknowledge" is little-endian
        //     (i.e. register 2 is the most significant half-word), but our implementation
        //     assumes big-endian for two-register integers - see DataItem.h in ModbusComms.
        _DEBUG_ASSERT_INFO_( false, "Resetting the Corvus ESS is not supported" );
        break;
    }

    return handled;
}

void CorvusEnergyStorageSystemManager::Tick()
{
    _currentPower = Power();

    if ( _currentPower.IsInRange() )
    {
        // Filter the calculated power value.
        _averagedPower.Add( _currentPower.BaseValue() );
    }
    else
    {
        // If it's an error value then decay the result to zero
        _averagedPower.Add( 0 );
    }
}

bool CorvusEnergyStorageSystemManager::HasCommsToAnyBatterySystemController() const
{
    if ( !CorvusESSModelManager::Exists() )
    {
        return false;
    }
    return CorvusESSModelManager::Instance().AnyInterfaceHasBSCCommunications();
}

bool CorvusEnergyStorageSystemManager::BatteryStringIsFlat( uint32_t batteryStringIndex ) const
{
    if ( const auto* pstring = CorvusESSModelManager::Instance().SystemModel().AllBatteryStrings().ItemIfExists( batteryStringIndex );
         pstring != nullptr )
    {

        return BatteryStringAtOrBelow( ESIUControlInterfaceParameters::BatteryFlatIfBelowReportedSOC(), *pstring );
    }

    // Can't find string - return false
    return false;
}

bool CorvusEnergyStorageSystemManager::BatteryStringIsDeadFlat( uint32_t batteryStringIndex ) const
{
    if ( const auto* pstring = CorvusESSModelManager::Instance().SystemModel().AllBatteryStrings().ItemIfExists( batteryStringIndex );
         pstring != nullptr )
    {
        return BatteryStringAtOrBelow( ESIUControlInterfaceParameters::BatteryDeadFlatIfBelowReportedSOC(), *pstring );
    }

    // Can't find string - return false
    return false;
}

bool CorvusEnergyStorageSystemManager::AnyConnectedBatteryStringIsFlat() const
{
    if ( !CorvusESSModelManager::Exists() )
    {
        return false;
    }
    const auto& strings = CorvusESSModelManager::Instance().SystemModel().AllBatteryStrings();
    const auto limit = ESIUControlInterfaceParameters::BatteryFlatIfBelowReportedSOC();
    return std::any_of( strings.begin(), strings.end(), StringAtOrBelow{ true, limit } );
}

bool CorvusEnergyStorageSystemManager::AnyConnectedBatteryStringIsDeadFlat() const
{
    if ( !CorvusESSModelManager::Exists() )
    {
        return false;
    }
    const auto& strings = CorvusESSModelManager::Instance().SystemModel().AllBatteryStrings();
    const auto limit = ESIUControlInterfaceParameters::BatteryDeadFlatIfBelowReportedSOC();
    return std::any_of( strings.begin(), strings.end(), StringAtOrBelow{ true, limit } );
}

bool CorvusEnergyStorageSystemManager::AllConnectedBatteryStringsAreFull() const
{
    if ( !CorvusESSModelManager::Exists() )
    {
        return false;
    }
    const auto& strings = CorvusESSModelManager::Instance().SystemModel().AllBatteryStrings();
    const auto limit = ESIUControlInterfaceParameters::BatteryFullIfBelowReportedSOC();
    return std::all_of( strings.begin(), strings.end(),
                        [limit] ( const ConstVectorIterator<CorvusESS::BatteryString>& iter )
                        {
                            return iter.Item().OperationalStatus() != HJTypes::OperationalStatus::Online ||
                                   BatteryStringAtOrAbove( limit, iter.Item() );
                        } );
}

bool CorvusEnergyStorageSystemManager::AnyBatteryStringInGroupIsDeadFlat( uint32_t batteryStringGroupIndex ) const
{
    if ( !CorvusESSModelManager::Exists() )
    {
        return false;
    }
    if ( const auto* pbatteryStringGroup = CorvusESSModelManager::Instance().SystemModel().FindBatteryStringGroup( batteryStringGroupIndex );
         pbatteryStringGroup != nullptr )
    {
        const auto& strings = pbatteryStringGroup->BatteryStrings();
        const auto limit = ESIUControlInterfaceParameters::BatteryDeadFlatIfBelowReportedSOC();
        return std::any_of( strings.begin(), strings.end(), StringAtOrBelow{ false, limit } );
    }
    return false;
}

HJTypes::PowerUltraHighBipolar CorvusEnergyStorageSystemManager::AveragePower() const
{
    if ( auto powerAveraged = HJTypes::PowerUltraHighBipolar( _averagedPower.Value() );
         _currentPower.IsInRange() && powerAveraged.IsInRange() )
    {
        return powerAveraged;
    }
    return HJTypes::PowerUltraHighBipolar::Error;
}

