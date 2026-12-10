
#include "CorvusEHDUUpdater.h"

#include "EnergyStorageSystemDirector.h"
#include "XCPTypeConvert.h"
#include "ESIUControlInterfaceParameters.h"
#include "CorvusESSModelManager.h"
#include "HJDataUtilities/Utilities.h"
#include "Utilities.h"
#include "BatteryStateOfCharge.h"
#include "ThresholdBasedMonitor.h"
#include "EHDUReporter.h"

using namespace HamJet::Protocols;
using namespace HamJet::Types;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Models;
using namespace HamJet::Models::System;
using namespace HamJet::RTE::Collections;
using namespace HamJet::RTE::Math;

namespace
{
    AVX3::BatteryStateOfCharge _batterySoC{ };

    uint8_t StringGroupToIndex( XCTypes::BatteryStringGroup stringGroup )
    {
        _DEBUG_ASSERT_( IsInRange( stringGroup ) );
        // BatteryStringGroup starts at 1, corresponding to index argument of 0.
        return Convert::ToInteger<uint8_t, XCTypes::BatteryStringGroup>( stringGroup ) - 1;
    }

    uint8_t StringToIndex( XCTypes::BatteryString string )
    {
        _DEBUG_ASSERT_( IsInRange( string ) );
        // BatteryString starts at 1, corresponding to index of 0.
        return Convert::ToInteger<uint8_t, XCTypes::BatteryString>( string ) - 1;
    }

    const CorvusESS::BatteryString* FindBatteryString( XCTypes::BatteryStringGroup stringGroup, XCTypes::BatteryString string )
    {
        const auto& corvusModel = AVX3::CorvusESSModelManager::Instance().SystemModel();

        if ( IsInRange( stringGroup ) && IsInRange( string ) )
        {
            uint8_t groupIndex = StringGroupToIndex( stringGroup );
            uint8_t stringIndex = StringToIndex( string );

            return corvusModel.FindBatteryStringInGroup( groupIndex, stringIndex );
        }

        return nullptr;
    }

    const CorvusESS::BatteryString* FindBatteryString( XCTypes::BatteryString string )
    {
        const auto& corvusModel = AVX3::CorvusESSModelManager::Instance().SystemModel();

        if ( IsInRange( string ) )
        {
            uint8_t stringIndex = StringToIndex( string );
            return corvusModel.AllBatteryStrings().ItemIfExists( stringIndex );
        }
        return nullptr;
    }

    const CorvusESS::BatteryStringGroup* FindBatteryStringGroup( XCTypes::BatteryStringGroup stringGroup )
    {
        const auto& corvusModel = AVX3::CorvusESSModelManager::Instance().SystemModel();

        if ( IsInRange( stringGroup ) )
        {
            uint8_t groupIndex = StringGroupToIndex( stringGroup );

            return corvusModel.FindBatteryStringGroup( groupIndex );
        }

        return nullptr;
    }

    const CorvusESS::BatteryStack* FindBatteryStack( XCTypes::BatteryStack stack )
    {
        if ( IsInRange( stack ) )
        {
            // BatteryStack starts at 1, corresponding to index argument of 0.
            uint8_t index = Convert::ToInteger<uint8_t, XCTypes::BatteryStack>( stack ) - 1;

            const auto& corvusModel = AVX3::CorvusESSModelManager::Instance().SystemModel();
            return corvusModel.FindBatteryStack( index );
        }

        return nullptr;
    }

    XCTypes::BatteryChargeLevel GetChargeLevel( HJTypes::Signal stateOfCharge )
    {
        using SoCLevel = AVX3::BatteryStateOfCharge::QualitativeLevel;

        switch ( _batterySoC.StateOfChargeToLevel( stateOfCharge ) )
        {
            case SoCLevel::Full:
            case SoCLevel::High:
                return XCTypes::BatteryChargeLevel::High;
            case SoCLevel::Medium:
                return XCTypes::BatteryChargeLevel::Medium;
            case SoCLevel::Low:
            case SoCLevel::Flat:
                return XCTypes::BatteryChargeLevel::Low;
            case SoCLevel::Unknown:
            default:
                return XCTypes::BatteryChargeLevel::Invalid;
        }
    }

    Discretionary<CorvusESSTypes::Power> GetGroupAvailablePower( const CorvusESS::BatterySystemController& bsc, bool getChargePower )
    {
        Discretionary<CorvusESSTypes::Power> availablePower { Error };

        if ( AVX3::CorvusESSModelManager::IsGen1Interface() )
        {
            availablePower = getChargePower ? bsc.AvailableChargePower() : bsc.AvailableDischargePower();
        }
        else if ( AVX3::CorvusESSModelManager::IsGen4Interface() )
        {
            // Don't have this information directly on Gen4, so we calculate the charge/discharge power from the current
            // limit * voltage.
            auto current = getChargePower ? bsc.ChargeCurrentLimit() : bsc.DischargeCurrentLimit();
            auto busVoltage = bsc.BusVoltage();

            // We don't check InRange here because Corvus don't define any out of range values.
            if ( current.HasValue() && busVoltage.HasValue() )
            {
                if ( const auto power = Convert::MultiplyTo<CorvusESSTypes::Power>( current.Value(), busVoltage.Value() );
                     power.has_value() )
                {
                    availablePower = power.value();
                }
                // else - leave at Error
            }
            // else - we don't have values, return ::Error
        }
        else
        {
            // Unexpected CorvusESS interface!
            _DEBUG_ASSERT_( false );
        }

        return availablePower;
    }

    template<typename TemperatureT>
    XCTypes::MonitoredTemperature ToMonitoredTemperature( Discretionary<TemperatureT> temperature, bool setAlarmStatus )
    {
        const auto value = temperature.template ValueAs<XCTypes::Temperature>();
        const auto status = setAlarmStatus ? XCTypes::MonitoredStatus::Alarm : XCTypes::MonitoredStatus::OK;

        return { value, status };
    }
}

namespace AVX3::CorvusEHDUUpdater
{
    void UpdateBatterySystemStatus( XCProtocol::BatterySystemStatus& message )
    {
        if ( !CorvusESSModelManager::Exists() )
        {
            return;
        }

        // the ESSDirector returns the aggregated StateOfCharge across all BSCs, scaled to *user-facing* units.
        auto soc = EnergyStorageSystemDirector::StateOfCharge();
        message.StateOfCharge = Convert::TypeTo<XCTypes::PercentageShort>( soc );
        message.ChargeLevel = GetChargeLevel( soc );

        const auto& model = CorvusESSModelManager::Instance().SystemModel();

        // We report the average voltage across all strings in the ESS.
        Average<XCTypes::Voltage, XCTypes::Voltage::BaseT, CorvusESS::SystemConstraints::MaximumBatteryStringGroups, uint32_t> packVoltageAverage( XCTypes::Voltage::Error );

        // We calculate the total current as the sum of the currents reported by each BSC
        Sum<XCTypes::CurrentBipolarUltraHigh> totalCurrent;

        message.HasFault = model.HasFault();
        message.Status = ToOperationalStatus( model.OperationalStatus() );

        for ( const auto& groupIter : model.BatteryStringGroups() )
        {
            const auto& bsc = groupIter.Item().BatterySystemController();

            // PENDING - Could move these methods into the model too.

            _DEBUG_ASSERT_( CorvusESSModelManager::IsGen1Interface() || CorvusESSModelManager::IsGen4Interface() );
            auto packVoltageSource = CorvusESSModelManager::IsGen1Interface() ?
                                        bsc.AverageActiveStringVoltage() :
                                        bsc.BusVoltage();

            if ( packVoltageSource.HasValue() )
            {
                XCTypes::Voltage packVoltage = packVoltageSource.ValueAs<XCTypes::Voltage>();
                if ( packVoltage.IsInRange() )
                {
                    packVoltageAverage.Add( packVoltage );
                }
            }

            // This is the total current into the Corvus DC-Bus, not the DC-Link. So the total will not be the real
            // current into the DC-Link. It'll just be a sum of all the string's individual currents on the string
            // side of the battery converters.

            const auto groupCurrent = bsc.TotalCurrent();
            if ( groupCurrent.HasValue() )
            {
                // Corvus convention is +ve *into* the battery for current/power. We're using the opposite.
                auto invertedCurrent = AdditiveInverse( groupCurrent.ValueAs<XCTypes::CurrentBipolarUltraHigh>() );
                if ( IsInRange( invertedCurrent ) )
                {
                    totalCurrent.Add( invertedCurrent );
                }
            }
        }

        auto availableEnergy = EnergyStorageSystemDirector::AvailableEnergy();
        message.AvailableEnergy = Convert::TypeToWithSpecialValues<XCTypes::EnergyShortish>( availableEnergy );

        message.PackVoltage = packVoltageAverage.Value();
        message.Current = totalCurrent.Value();
    }

    void UpdateBatterySystemPowerStatus( XCProtocol::BatterySystemPowerStatus& message )
    {
        if ( !CorvusESSModelManager::Exists() )
        {
            return;
        }

        const auto& model = CorvusESSModelManager::Instance().SystemModel();
        const auto& essManager = EnergyStorageSystemDirector::Instance();

        // Total power is aggregated by the ESSManager, so we just use that value.
        auto totalPower = essManager.Power();

        Sum<CorvusESSTypes::Power> totalAvailableChargePower;
        Sum<CorvusESSTypes::Power> totalAvailableDischargePower;

        for ( const auto& groupIter : model.BatteryStringGroups() )
        {
            const auto& stringGroup = groupIter.Item();
            const auto& bsc = stringGroup.BatterySystemController();

            if ( IsInRange( totalPower ) )
            {
                auto availableChargePower = GetGroupAvailablePower( bsc, true );
                if ( availableChargePower.HasValue() && IsInRange( availableChargePower.Value() ) )
                {
                    totalAvailableChargePower.Add( availableChargePower.Value() );
                }

                auto availableDischargePower = GetGroupAvailablePower( bsc, false );
                if ( availableDischargePower.HasValue() && IsInRange( availableDischargePower.Value() ) )
                {
                    totalAvailableDischargePower.Add( availableDischargePower.Value() );
                }
            }
        }

        message.Power = Convert::TypeTo<XCTypes::PowerBipolar>( totalPower );

        if ( IsInRange( totalPower ) && IsInRange( totalAvailableDischargePower.Value() ) && IsInRange( totalAvailableChargePower.Value() ) )
        {
            // If total ESS power is *into* the DC-Bus then we're discharging, and vice-versa. We return a percentage
            // of the available power for either case.
            auto availablePower = ( totalPower > Zero<HJTypes::PowerUltraHighBipolar> ) ?
                                    totalAvailableDischargePower.Value() :
                                    totalAvailableChargePower.Value();

            auto powerPercentage = XCTypes::PercentageShort::FromConstant(
                                    std::abs( totalPower.ToFloat() ) / availablePower.ToFloat() * 100.0f );
            message.PowerPercentage = powerPercentage;
        }

        message.AvailableChargePower = Convert::TypeTo<XCTypes::PowerBipolar>( totalAvailableChargePower.Value() );
        message.AvailableDischargePower = Convert::TypeTo<XCTypes::PowerBipolar>( totalAvailableDischargePower.Value() );
    }

    void UpdateBatterySystemEnvironmentStatus( XCProtocol::BatterySystemEnvironmentStatus& message )
    {
        if ( !CorvusESSModelManager::Exists() )
        {
            return;
        }

        if ( CorvusESSModelManager::IsGen1Interface() )
        {
            // We only support a single BSC for Gen1 systems.
            const auto* pstringGroup = CorvusESSModelManager::Instance().SystemModel().BatteryStringGroups().ItemIfExists( 0 );
            if ( pstringGroup != nullptr )
            {
                const auto& bsc = pstringGroup->BatterySystemController();

                message.AmbientTemperature =
                {
                    bsc.AmbientBatteryTemperature1().ValueAs<XCTypes::Temperature>( XCTypes::Temperature::Error ),
                    // PENDING
                    XCTypes::MonitoredStatus::OK
                };


                // These fields aren't available on Corvus Modbus interface.
                message.AmbientHumidity = XCTypes::MonitoredPercentageShort::NotFitted;
            }
        }
        else if ( CorvusESSModelManager::IsGen4Interface() )
        {
            // Gen4 systems don't report ambient temperature or humidity values.
            message.AmbientTemperature = XCTypes::MonitoredTemperature::NotFitted;
            message.AmbientHumidity = XCTypes::MonitoredPercentageShort::NotFitted;
        }
    }

    InstanceIterator<XCTypes::BatteryString> IterateBatteryStrings()
    {
        const auto& corvusModel = CorvusESSModelManager::Instance().SystemModel();
        // Battery strings are enumerated on the EHDU interface from 1..N *within* a high voltage electrical system.
        return MakeRangeCounted( XCTypes::BatteryString::FromConstant( 1 ), corvusModel.AllBatteryStrings().Count() );
    }

    void UpdateBatteryStringStatus( XCProtocol::BatteryStringStatus& message,
                                    XCTypes::BatteryString string )
    {
        message.BatteryString = string;
        const auto* pbatteryString = FindBatteryString( string );
        if ( pbatteryString != nullptr )
        {
            message.Status = ToOperationalStatus( pbatteryString->OperationalStatus() );

            // We explititly indicate a loss of redundancy as a fault on the battery string because we don't have a
            // visual representation of redundancy status on the EHDU for the controller.
            message.StringHasFault = pbatteryString->HasStringFault() ||
                                     ( pbatteryString->HasCellsOutOfBalance() == HJTypes::Discrete::On ) ||
                                     pbatteryString->ControllerHasLossOfRedundancy();

            message.DisconnectorHasFault = pbatteryString->HasDisconnectorFault();

            switch ( message.Status )
            {
            case XCTypes::OperationalStatus::Online:
                message.DisconnectorState = XCTypes::Discrete::On;
                break;
            case XCTypes::OperationalStatus::PendingOnline:
            case XCTypes::OperationalStatus::Offline:
                message.DisconnectorState = XCTypes::Discrete::Off;
                break;
            default:
                message.DisconnectorState = XCTypes::Discrete::Error;
                break;
            }

            const auto& socSource = pbatteryString->StateOfCharge();
            message.AbsoluteStateOfCharge = socSource.ValueAs<XCTypes::PercentageShort>();

            const auto userFacingSOC = _batterySoC.StateOfChargeToUserFacing( socSource.ValueAs<HJTypes::Signal>() );
            message.StateOfCharge = Convert::TypeToWithSpecialValues<XCTypes::PercentageShort>( userFacingSOC );
            message.ChargeLevel = GetChargeLevel( userFacingSOC );

            _DEBUG_ASSERT_( CorvusESSModelManager::IsGen1Interface() || CorvusESSModelManager::IsGen4Interface() );
            message.StateOfHealth = CorvusESSModelManager::IsGen1Interface() ?
                                        pbatteryString->Gen1StateOfHealth().ValueAs<XCTypes::PercentageShort>() :
                                        pbatteryString->Gen4StateOfHealth().ValueAs<XCTypes::PercentageShort>();
        }
    }

    void UpdateBatteryStringElectricalStatus( XCProtocol::BatteryStringElectricalStatus& message,
                                              XCTypes::BatteryString string )
    {
        message.BatteryString = string;
        const auto* pbatteryString = FindBatteryString( string );
        if ( pbatteryString != nullptr )
        {
            const auto& voltage = pbatteryString->TotalVoltage();
            // PENDING: Battery String Voltage Errors:
            message.Voltage.Value = voltage.ValueAs<XCTypes::VoltageShortish>();

            const auto& current = pbatteryString->Current();
            // Corvus convention is that -ve current is out of the battery, and we're the opposite.
            message.Current = AdditiveInverse( current.ValueAs<XCTypes::CurrentBipolarUltraHigh>() );

            // Corvus doesn't report per-string Power, so this is calculated by us. But perhaps should just be removed
            // from the protocol?
            message.Power = Convert::MultiplyTo<XCTypes::PowerBipolar>( message.Voltage.Value, message.Current )
                            .value_or( XCTypes::PowerBipolar::Error );
        }
    }

    void UpdateBatteryCellVoltages( XCProtocol::BatteryCellVoltages& message,
                                    XCTypes::BatteryString string )
    {
        message.BatteryString = string;
        const auto* pbatteryString = FindBatteryString( string );
        if ( pbatteryString != nullptr )
        {
            const ThresholdBasedMonitor<XCTypes::MonitoredVoltageLow> cellVoltageMonitor
            {
                Convert::TypeTo<XCTypes::VoltageLow>( ESIUControlInterfaceParameters::BatteryCellHighVoltageAlarmThreshold() ),
                Convert::TypeTo<XCTypes::VoltageLow>( ESIUControlInterfaceParameters::BatteryCellHighVoltageWarningThreshold() ),
                Convert::TypeTo<XCTypes::VoltageLow>( ESIUControlInterfaceParameters::BatteryCellLowVoltageWarningThreshold() ),
                Convert::TypeTo<XCTypes::VoltageLow>( ESIUControlInterfaceParameters::BatteryCellLowVoltageAlarmThreshold() ),
            };

            if ( AVX3::CorvusESSModelManager::IsGen1Interface() )
            {
                message.MinimumCellVoltage = cellVoltageMonitor.ConvertAndCheck( pbatteryString->CellMinimumVoltage() );
                message.MaximumCellVoltage = cellVoltageMonitor.ConvertAndCheck( pbatteryString->CellMaximumVoltage() );
                message.AverageCellVoltage = cellVoltageMonitor.ConvertAndCheck( pbatteryString->CellAverageVoltage() );
            }
            else if ( AVX3::CorvusESSModelManager::IsGen4Interface() )
            {
                message.MinimumCellVoltage = cellVoltageMonitor.ConvertAndCheck( pbatteryString->Gen4CellMinimumVoltage() );
                message.MaximumCellVoltage = cellVoltageMonitor.ConvertAndCheck( pbatteryString->Gen4CellMaximumVoltage() );
                message.AverageCellVoltage = cellVoltageMonitor.ConvertAndCheck( pbatteryString->Gen4CellAverageVoltage() );
            }
            else
            {
                // Unexpected CorvusESS interface!
                _DEBUG_ASSERT_( false );
            }
        }
    }

    void UpdateBatteryCellStatus( XCProtocol::BatteryCellStatus& message,
                                  XCTypes::BatteryString string )
    {
        message.BatteryString = string;
        const auto* pbatteryString = FindBatteryString( string );
        if ( pbatteryString != nullptr )
        {
            if ( AVX3::CorvusESSModelManager::IsGen1Interface() )
            {
                message.CellBalanceMinimum = pbatteryString->CellMinimumBalance()
                                                .ValueAs<XCTypes::PercentageShort>( XCTypes::PercentageShort::Error );
                message.CellBalanceMaximum = pbatteryString->CellMaximumBalance()
                                                .ValueAs<XCTypes::PercentageShort>( XCTypes::PercentageShort::Error );
                message.CellBalanceAverage = pbatteryString->CellAverageBalance()
                                                .ValueAs<XCTypes::PercentageShort>( XCTypes::PercentageShort::Error );
            }
            else if ( AVX3::CorvusESSModelManager::IsGen4Interface() )
            {
                // Cell balance percentage values are not available on Gen4 systems.
                message.CellBalanceMinimum = XCTypes::PercentageShort::NotFitted;
                message.CellBalanceMaximum = XCTypes::PercentageShort::NotFitted;
                message.CellBalanceAverage = XCTypes::PercentageShort::NotFitted;
            }
            else
            {
                // Unexpected CorvusESS interface!
                _DEBUG_ASSERT_( false );
            }

            message.CellBalancingIsActive = ToDiscrete( pbatteryString->CellBalancingIsActive() );
        }
    }

    void UpdateBatteryCellTemperatures( XCProtocol::BatteryCellTemperatures& message,
                                       HamJet::Types::XCTypes::BatteryString string )
    {
        message.BatteryString = string;
        const auto* pbatteryString = FindBatteryString( string );
        if ( pbatteryString != nullptr )
        {
            const ThresholdBasedMonitor<XCTypes::MonitoredTemperatureFine> cellTemperatureMonitor
            {
                Convert::TypeTo<XCTypes::TemperatureFine>( ESIUControlInterfaceParameters::BatteryCellHighTemperatureAlarmThreshold() ),
                Convert::TypeTo<XCTypes::TemperatureFine>( ESIUControlInterfaceParameters::BatteryCellHighTemperatureWarningThreshold() ),
                Convert::TypeTo<XCTypes::TemperatureFine>( ESIUControlInterfaceParameters::BatteryCellLowTemperatureWarningThreshold() ),
                Convert::TypeTo<XCTypes::TemperatureFine>( ESIUControlInterfaceParameters::BatteryCellLowTemperatureAlarmThreshold() ),
            };

            if ( AVX3::CorvusESSModelManager::IsGen1Interface() )
            {
                message.MinimumCellTemperature = cellTemperatureMonitor.ConvertAndCheck( pbatteryString->CellMinimumTemperature() );
                message.MaximumCellTemperature = cellTemperatureMonitor.ConvertAndCheck( pbatteryString->CellMaximumTemperature() );
                message.AverageCellTemperature = cellTemperatureMonitor.ConvertAndCheck( pbatteryString->CellAverageTemperature() );
            }
            else if ( AVX3::CorvusESSModelManager::IsGen4Interface() )
            {
                message.MinimumCellTemperature = cellTemperatureMonitor.ConvertAndCheck( pbatteryString->Gen4CellMinimumTemperature() );
                message.MaximumCellTemperature = cellTemperatureMonitor.ConvertAndCheck( pbatteryString->Gen4CellMaximumTemperature() );
                message.AverageCellTemperature = cellTemperatureMonitor.ConvertAndCheck( pbatteryString->Gen4CellAverageTemperature() );

            }
            else
            {
                // Unexpected CorvusESS interface!
                _DEBUG_ASSERT_( false );
            }
        }
    }


    void UpdateBatteryStringGroupStatus( ESSBatteryStringGroupStatus& status, XCTypes::BatteryStringGroup batteryStringGroup )
    {
        const auto* pbatteryStringGroup = FindBatteryStringGroup( batteryStringGroup );

        if ( pbatteryStringGroup != nullptr )
        {
            status.HasFault = pbatteryStringGroup->HasFault();
            status.InLocal = pbatteryStringGroup->IsInLocal();
        }
    }

    InstanceIterator<XCTypes::BatteryStack> IterateBatteryStacks()
    {
        // This code assumes that there are no duplicate Stacks to consider in the flattened BatteryStacks vector.
        static_assert( CorvusESS::SystemConstraints::MaximumBatteryStringGroupsPerStack == 1 );
        if ( const auto& stacks = CorvusESSModelManager::Instance().SystemModel().AllBatteryStacks();
             stacks.Count() > 0 )
        {
            return MakeRangeCounted( XCTypes::BatteryStack::FromConstant( 1 ), stacks.Count() );
        }

        // Return empty range.
        return MakeRangeCounted( XCTypes::BatteryStack { XCTypes::BatteryStack::Unknown }, 0 );
    }

    void UpdateBatteryStackStatus( XCProtocol::BatteryStackStatus& message, XCTypes::BatteryStack stack )
    {
        message.Stack = stack;

        if ( const auto* pstack = FindBatteryStack( stack );
             pstack != nullptr )
        {
            const auto stackAlarmStatus = pstack->StackAlarmStatus();

            message.InletCoolantTemperature =
                ToMonitoredTemperature( pstack->InletTemperature(),
                                        stackAlarmStatus.Contains( CorvusESSTypes::StackAlarmStatusFlagID::InletTemperatureHigh ) );
            message.OutletCoolantTemperature =
                ToMonitoredTemperature( pstack->OutletTemperature(),
                                        stackAlarmStatus.Contains( CorvusESSTypes::StackAlarmStatusFlagID::OutletTemperatureHigh ) );
            message.MinimumRequiredCoolantFlow = pstack->MinimumRequiredCoolantFlow().ValueAs<XCTypes::PercentageShort>();
            message.HasFault = !stackAlarmStatus.IsEmpty();
        }
    }

    void HandleNewParametersLoaded()
    {
        _batterySoC.Init( ESIUControlInterfaceParameters::BatteryDeadFlatIfBelowReportedSOC(),
                          ESIUControlInterfaceParameters::BatteryFlatIfBelowReportedSOC(),
                          ESIUControlInterfaceParameters::BatteryFullIfBelowReportedSOC(),
                          ESIUControlInterfaceParameters::BatteryLowIfBelowUserSOC(),
                          ESIUControlInterfaceParameters::BatteryMediumIfBelowUserSOC() );
    }
}
