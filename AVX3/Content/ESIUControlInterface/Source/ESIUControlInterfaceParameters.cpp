/// Manages the Parameters and Configuration from the Node Record for the other classes in this Node.
///

#include "ESIUControlInterfaceParameters.h"
#include "ESIUControlInterface.h"

#include "HJDataUtilities/Convert.h"
#include "HJTypes/Convert.h"
#include "SystemModelBase/PropulsionLineMap.h"

#include "XCTypes/Types.h"

using namespace AVX3;
using namespace HamJet::Types;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Comms::ISO11783;
using namespace HamJet::Models::System;

using HamJet::Models::SystemModels::AVX3::SystemConstraints;
using HamJet::Protocols::ISO11783Protocol::Address;

constexpr HJTypes::Discrete ESIUControlInterfaceParameters::DefaultEthernetAutoNegotiation;
constexpr HJTypes::DuplexMode ESIUControlInterfaceParameters::DefaultEthernetDuplexMode;
constexpr HJTypes::EthernetSpeed ESIUControlInterfaceParameters::DefaultEthernetSpeed;

constexpr HJTypes::PercentageBipolar ESIUControlInterfaceParameters::DefaultSOCFullLimit;
constexpr HJTypes::PercentageBipolar ESIUControlInterfaceParameters::DefaultSOCLowLimit;
constexpr HJTypes::PercentageBipolar ESIUControlInterfaceParameters::DefaultSOCLowLowLimit;
constexpr HJTypes::BatteryConnectionMode ESIUControlInterfaceParameters::DefaultBatteryConnectionMode;

constexpr HJTypes::TimeIntervalUltraHigh ESIUControlInterfaceParameters::DefaultBatteryAutoDisconnectTime;

DataItem<HJTypes::ElectricalSystemInterfaceType> ESIUControlInterfaceParameters::_electricalSystemInterfaceType( HJTypes::ElectricalSystemInterfaceType::Error );
DataItem<HJTypes::EnergyStorageSystemInterfaceType> ESIUControlInterfaceParameters::_energyStorageSystemInterfaceType( HJTypes::EnergyStorageSystemInterfaceType::Error );

DataItem<HJTypes::IPv4Address> ESIUControlInterfaceParameters::_ipAddress( HJTypes::IPv4Address::Invalid );
DataItem<HJTypes::ValidatedUInt6> ESIUControlInterfaceParameters::_ipNetworkMaskLength( HJTypes::ValidatedUInt6::Error );
DataItem<HJTypes::IPv4Address> ESIUControlInterfaceParameters::_ipGateway( HJTypes::IPv4Address::Invalid );

DataItem<HJTypes::TimeInterval> ESIUControlInterfaceParameters::_ecsModbusTCPTargetCycleTime( ESIUControlInterfaceParameters::DefaultModbusTCPTargetCylceTime );
DataItem<HJTypes::ValidatedUInt16> ESIUControlInterfaceParameters::_ecsModbusTCPMaximumRequestGap( ESIUControlInterfaceParameters::DefaultModbusTCPMaximumRequestGap );
DataItem<HJTypes::IPv4Address> ESIUControlInterfaceParameters::_ecsIPAddress( HJTypes::IPv4Address::Invalid );
DataItem<HJTypes::InternetPort> ESIUControlInterfaceParameters::_ecsModbusTCPPort( ESIUControlInterfaceParameters::DefaultModbusTCPPort  );

DataItem<HJTypes::TimeInterval> ESIUControlInterfaceParameters::_bscModbusTCPTargetCycleTime( ESIUControlInterfaceParameters::DefaultModbusTCPTargetCylceTime );
DataItem<HJTypes::ValidatedUInt16> ESIUControlInterfaceParameters::_bscModbusTCPMaximumRequestGap( ESIUControlInterfaceParameters::DefaultModbusTCPMaximumRequestGap );

DataItem<HamJet::Types::HJTypes::IPv4Address> ESIUControlInterfaceParameters::_bscBaseIPAddress( HJTypes::IPv4Address::Invalid );
DataItem<HamJet::Types::HJTypes::InternetPort> ESIUControlInterfaceParameters::_bscBaseModbusTCPPort( ESIUControlInterfaceParameters::DefaultModbusTCPPort );
DataItem<HamJet::Types::HJTypes::IPv4Address> ESIUControlInterfaceParameters::_bscIncrementIPAddress( HJTypes::IPv4Address::Invalid );
DataItem<HamJet::Types::HJTypes::InternetPort> ESIUControlInterfaceParameters::_bscIncrementModbusTCPPort( ESIUControlInterfaceParameters::DefaultModbusTCPPort );
DataItem<HamJet::Types::HJTypes::IPv4Address> ESIUControlInterfaceParameters::_bscSecondaryBaseIPAddress( HJTypes::IPv4Address::Invalid );
DataItem<HamJet::Types::HJTypes::InternetPort> ESIUControlInterfaceParameters::_bscSecondaryBaseModbusTCPPort( ESIUControlInterfaceParameters::DefaultModbusTCPPort );

DataItem<HJTypes::Discrete> ESIUControlInterfaceParameters::_ethernetAutoNegotiation( ESIUControlInterfaceParameters::DefaultEthernetAutoNegotiation );
DataItem<HJTypes::DuplexMode> ESIUControlInterfaceParameters::_ethernetDuplexMode( ESIUControlInterfaceParameters::DefaultEthernetDuplexMode   );
DataItem<HJTypes::EthernetSpeed> ESIUControlInterfaceParameters::_ethernetSpeed( ESIUControlInterfaceParameters::DefaultEthernetSpeed );

DataItem<HJTypes::IPv4Address> ESIUControlInterfaceParameters::_redundantPeerIPAddress( HJTypes::IPv4Address::Invalid );
DataItem<HJTypes::InternetPort> ESIUControlInterfaceParameters::_redundantPeerNegotiationPort( ESIUControlInterfaceParameters::DefaultPeerNegotiationUDPPort );

DataItem<HJTypes::PercentageBipolar> ESIUControlInterfaceParameters::_socFullLimit( ESIUControlInterfaceParameters::DefaultSOCFullLimit );
DataItem<HJTypes::PercentageBipolar> ESIUControlInterfaceParameters::_socLowLimit( ESIUControlInterfaceParameters::DefaultSOCLowLimit );
DataItem<HJTypes::PercentageBipolar> ESIUControlInterfaceParameters::_socLowLowLimit( ESIUControlInterfaceParameters::DefaultSOCLowLowLimit );
DataItem<HJTypes::BatteryConnectionMode> ESIUControlInterfaceParameters::_batteryConnectionMode( ESIUControlInterfaceParameters::DefaultBatteryConnectionMode );

DataItem<HJTypes::TimeIntervalUltraHigh> ESIUControlInterfaceParameters::_batteryAutoDisconnectTime( ESIUControlInterfaceParameters::DefaultBatteryAutoDisconnectTime );
DataItem<bool> ESIUControlInterfaceParameters::_batteryAutoConnectIsFitted{ false };
DataItem<HJTypes::PowerUltraHigh> ESIUControlInterfaceParameters::_totalEnergyStorageSystemChargePowerLimit( HJTypes::PowerUltraHigh::NotFitted );

DataItem<HJTypes::VoltageVeryHigh> ESIUControlInterfaceParameters::_dcLinkHighVoltageLimit( HJTypes::VoltageVeryHigh::NotFitted );
DataItem<HJTypes::VoltageVeryHigh> ESIUControlInterfaceParameters::_dcLinkHighVoltageWarningLimit( HJTypes::VoltageVeryHigh::NotFitted );
DataItem<HJTypes::VoltageVeryHigh> ESIUControlInterfaceParameters::_dcLinkLowVoltageLimit( HJTypes::VoltageVeryHigh::NotFitted );
DataItem<HJTypes::VoltageVeryHigh> ESIUControlInterfaceParameters::_dcLinkLowVoltageWarningLimit( HJTypes::VoltageVeryHigh::NotFitted );
DataItem<HJTypes::TimeIntervalUltraHigh> ESIUControlInterfaceParameters::_dcLinkVoltageRiseTime( HJTypes::TimeIntervalUltraHigh::NotFitted );

DataItem<HJTypes::TimeIntervalUltraHigh> ESIUControlInterfaceParameters::_electricMachineModeChangeWaitTime( HJTypes::TimeIntervalUltraHigh::NotFitted );
DataItem<HJTypes::TimeIntervalUltraHigh> ESIUControlInterfaceParameters::_electricMachineRPMFollowUpWaitTime( HJTypes::TimeIntervalUltraHigh::NotFitted );
DataItem<bool> ESIUControlInterfaceParameters::_electricMachineInvertRotationSense( false );

DataItem<HJTypes::TimeIntervalHighShortFine> ESIUControlInterfaceParameters::_electricalSystemModeCommandAcknowledgeWaitTime( HJTypes::TimeIntervalHighShortFine::NotFitted );
DataItem<HJTypes::TimeIntervalVeryHighShortFine> ESIUControlInterfaceParameters::_electricalSystemModeCommandCompletionWaitTime( HJTypes::TimeIntervalVeryHighShortFine::NotFitted );
DataItem<HJTypes::TimeIntervalVeryHighShortFine> ESIUControlInterfaceParameters::_electricalSystemModeCommandAllowedTimeout( HJTypes::TimeIntervalVeryHighShortFine::NotFitted );
DataItem<HJTypes::TimeIntervalHighShortFine> ESIUControlInterfaceParameters::_houseLoadStartupWaitTime( HJTypes::TimeIntervalHighShortFine::NotFitted );

DataItem<uint8_t> ESIUControlInterfaceParameters::_xciInstance( 1 );

DataItem<bool> ESIUControlInterfaceParameters::_isArbitraryAddressCapable( false );

constexpr auto DefaultLowestAddress = (Address)XCTypes::Address::First;
constexpr auto DefaultHighestAddress = (Address)XCTypes::Address::LastAssigned;
static_assert( AddressClaimSTM::IsValidAddressRange( DefaultLowestAddress, DefaultHighestAddress ),
               "The AddressClaimSTM will TRACE_ASSERT if given an invalid address range so defaults must avoid irrecoverable boot-loops" );
DataItem<Address> ESIUControlInterfaceParameters::_lowestAddress( DefaultLowestAddress );
DataItem<Address> ESIUControlInterfaceParameters::_highestAddress( DefaultHighestAddress );

DataItem<Address> ESIUControlInterfaceParameters::_preferredAddress( (Address)XCTypes::Address::XCI1 );
DataItem<HJTypes::Discrete> ESIUControlInterfaceParameters::_can1Termination( HJTypes::Discrete::NotFitted );
DataItem<HJTypes::Discrete> ESIUControlInterfaceParameters::_can2Termination( HJTypes::Discrete::NotFitted );

DataItem<Address> ESIUControlInterfaceParameters::_chargeControllerInterfaceSourceAddress( Address::AddressNull );
DataItem<HJTypes::VoltageVeryHigh> ESIUControlInterfaceParameters::_shoreChargingVoltageLimit( HJTypes::VoltageVeryHigh::NotFitted );
DataItem<HJTypes::CurrentBipolarUltraHigh> ESIUControlInterfaceParameters::_shoreChargingCurrentLimit( HJTypes::CurrentBipolarUltraHigh::NotFitted );
DataItem<HJTypes::PowerUltraHigh> ESIUControlInterfaceParameters::_shoreChargingPowerLimit( HJTypes::PowerUltraHigh::NotFitted );
DataItem<HJTypes::VoltageVeryHigh> ESIUControlInterfaceParameters::_shoreChargingVoltageTarget( HJTypes::VoltageVeryHigh::NotFitted );
DataItem<HJTypes::VoltageSlewRateVeryHighShort> ESIUControlInterfaceParameters::_shoreChargingVoltageSlewRateLimit( HJTypes::VoltageSlewRateVeryHighShort::NotFitted );
DataItem<HJTypes::CurrentSlewRateUltraHighShort> ESIUControlInterfaceParameters::_shoreChargingCurrentSlewRateLimit( HJTypes::CurrentSlewRateUltraHighShort::NotFitted );
DataItem<HJTypes::CurrentBipolarUltraHigh> ESIUControlInterfaceParameters::_shoreChargingInitialCurrent( HJTypes::CurrentBipolarUltraHigh::NotFitted );
DataItem<HJTypes::PercentageShorter> ESIUControlInterfaceParameters::_shoreChargingMaximumUnderconnectedCurrent( HJTypes::PercentageShorter::NotFitted );
DataItem<HJTypes::PowerUltraHigh> ESIUControlInterfaceParameters::_shoreChargingBatteryChargePowerControlMargin( HJTypes::PowerUltraHigh::NotFitted );
DataItem<HJTypes::TimeIntervalShorter> ESIUControlInterfaceParameters::_shoreChargingPlugLockDelayTime( HJTypes::TimeIntervalShorter::NotFitted );
DataItem<HJTypes::PercentageShortish> ESIUControlInterfaceParameters::_batteryDeadFlatIfBelowReportedSOC{ HJTypes::PercentageShortish::Error };
DataItem<HJTypes::PercentageShortish> ESIUControlInterfaceParameters::_batteryFlatIfBelowReportedSOC{ HJTypes::PercentageShortish::Error };
DataItem<HJTypes::PercentageShortish> ESIUControlInterfaceParameters::_batteryFullIfBelowReportedSOC{ HJTypes::PercentageShortish::Error };
DataItem<HJTypes::PercentageShortish> ESIUControlInterfaceParameters::_batteryLowIfBelowUserSOC{ HJTypes::PercentageShortish::Error };
DataItem<HJTypes::PercentageShortish> ESIUControlInterfaceParameters::_batteryMediumIfBelowUserSOC{ HJTypes::PercentageShortish::Error };

DataItem<HJTypes::TimeIntervalHighShortFine> ESIUControlInterfaceParameters::_hybridModeGensetStartDelayOnEntry( HJTypes::TimeIntervalHighShortFine::NotFitted );
DataItem<HJTypes::TimeIntervalHighShortFine> ESIUControlInterfaceParameters::_hybridModeGensetStartDelayOnPowerChange( HJTypes::TimeIntervalHighShortFine::NotFitted );
DataItem<HJTypes::TimeIntervalHighShortFine> ESIUControlInterfaceParameters::_hybridModeGensetStopDelayOnPowerChange( HJTypes::TimeIntervalHighShortFine::NotFitted );
DataItem<HJTypes::PowerUltraHigh> ESIUControlInterfaceParameters::_hybridModeGensetHysteresis( HJTypes::PowerUltraHigh::NotFitted );
DataItem<HJTypes::PowerUltraHigh> ESIUControlInterfaceParameters::_gensetMinimumPower( HJTypes::PowerUltraHigh::NotFitted );
DataItem<HJTypes::PowerUltraHigh> ESIUControlInterfaceParameters::_gensetStartPower( HJTypes::PowerUltraHigh::NotFitted );
DataItem<HJTypes::PowerUltraHigh> ESIUControlInterfaceParameters::_gensetWarmUpPower( HJTypes::PowerUltraHigh::NotFitted );
DataItem<HJTypes::TimeIntervalVeryHighShortFine> ESIUControlInterfaceParameters::_gensetWarmUpTimeLimit( HJTypes::TimeIntervalVeryHighShortFine::NotFitted );

ElectricalSystemSpecificDataItem<XCTypes::Address> ESIUControlInterfaceParameters::_ehduHVPowerSystemAddress { XCTypes::Address::Null };
PropulsionLineSpecificDataItem<XCTypes::Address> ESIUControlInterfaceParameters::_ehduElectricPropulsionAddresses { XCTypes::Address::Null };

DataItem<HJTypes::VoltageLowShortish> ESIUControlInterfaceParameters::_batteryCellHighVoltageAlarmThreshold{ HJTypes::VoltageLowShortish::NotFitted };
DataItem<HJTypes::VoltageLowShortish> ESIUControlInterfaceParameters::_batteryCellHighVoltageWarningThreshold{ HJTypes::VoltageLowShortish::NotFitted };
DataItem<HJTypes::VoltageLowShortish> ESIUControlInterfaceParameters::_batteryCellLowVoltageWarningThreshold{ HJTypes::VoltageLowShortish::NotFitted };
DataItem<HJTypes::VoltageLowShortish> ESIUControlInterfaceParameters::_batteryCellLowVoltageAlarmThreshold{ HJTypes::VoltageLowShortish::NotFitted };

DataItem<HJTypes::TemperatureBipolarShortish> ESIUControlInterfaceParameters::_batteryCellHighTemperatureAlarmThreshold{ HJTypes::TemperatureBipolarShortish::NotFitted };
DataItem<HJTypes::TemperatureBipolarShortish> ESIUControlInterfaceParameters::_batteryCellHighTemperatureWarningThreshold{ HJTypes::TemperatureBipolarShortish::NotFitted };
DataItem<HJTypes::TemperatureBipolarShortish> ESIUControlInterfaceParameters::_batteryCellLowTemperatureWarningThreshold{ HJTypes::TemperatureBipolarShortish::NotFitted };
DataItem<HJTypes::TemperatureBipolarShortish> ESIUControlInterfaceParameters::_batteryCellLowTemperatureAlarmThreshold{ HJTypes::TemperatureBipolarShortish::NotFitted };

DataItem<bool> ESIUControlInterfaceParameters::_electricalSystemSwitchboardStartIsFitted{ false };
DataItem<bool> ESIUControlInterfaceParameters::_electricalSystemGensetStartIsFitted{ false };
DataItem<bool> ESIUControlInterfaceParameters::_electricalSystemStopIsFitted{ false };
DataItem<bool> ESIUControlInterfaceParameters::_gensetWarmUpIsFitted{ false };

DataItem<HJTypes::TimeIntervalShorter> ESIUControlInterfaceParameters::_rangeFeedbackTimeConstant { HJTypes::TimeIntervalShorter::NotFitted };

void ESIUControlInterfaceParameters::Init()
{
    if ( ESIUControlInterface::NodeRecordExists() )
    {
        // Load parameters
        _ipAddress.Set( ESIUControlInterface::Parameters().InternetProtocol.IPAddress );
        _ipNetworkMaskLength.Set( ESIUControlInterface::Parameters().InternetProtocol.NetworkMaskLength );
        _ipGateway.Set( ESIUControlInterface::Parameters().InternetProtocol.Gateway );

        _electricalSystemInterfaceType.Set( ESIUControlInterface::Configuration().ElectricalControlSystem.Interface.Type );
        _energyStorageSystemInterfaceType.Set( ESIUControlInterface::Configuration().EnergyStorageSystem.Interface.Type );

        _ecsModbusTCPTargetCycleTime.Set( ESIUControlInterface::Parameters().ElectricalControlSystem.ECSModbusTCPConfiguration.TargetCycleTime );
        _ecsModbusTCPMaximumRequestGap.Set( ESIUControlInterface::Parameters().ElectricalControlSystem.ECSModbusTCPConfiguration.MaximumRequestGap );
        if ( ESIUControlInterface::Parameters().ElectricalControlSystem.ECSModbusTCPSocketCount > 0 )
        {
            // PENDING - Support for multiple ECSes
            _ecsIPAddress.Set( ESIUControlInterface::Parameters().ElectricalControlSystem.ECSModbusTCPSocket[0].IPAddress );
            _ecsModbusTCPPort.Set( ESIUControlInterface::Parameters().ElectricalControlSystem.ECSModbusTCPSocket[0].Port );
        }
        else
        {
            _ecsIPAddress.ResetToDefault();
            _ecsModbusTCPPort.ResetToDefault();
        }

        _bscModbusTCPTargetCycleTime.Set( ESIUControlInterface::Parameters().ElectricalControlSystem.BSCModbusTCPConfiguration.TargetCycleTime );
        _bscModbusTCPMaximumRequestGap.Set( ESIUControlInterface::Parameters().ElectricalControlSystem.BSCModbusTCPConfiguration.MaximumRequestGap );
        _bscBaseIPAddress.Set( ESIUControlInterface::Parameters().ElectricalControlSystem.BSCModbusTCPSocketSequence.BaseIPAddress );
        _bscBaseModbusTCPPort.Set( ESIUControlInterface::Parameters().ElectricalControlSystem.BSCModbusTCPSocketSequence.BasePort );
        _bscIncrementIPAddress.Set( ESIUControlInterface::Parameters().ElectricalControlSystem.BSCModbusTCPSocketSequence.IncrementIPAddress );
        _bscIncrementModbusTCPPort.Set( ESIUControlInterface::Parameters().ElectricalControlSystem.BSCModbusTCPSocketSequence.IncrementPort );
        _bscSecondaryBaseIPAddress.Set( ESIUControlInterface::Parameters().ElectricalControlSystem.BSCModbusTCPSocketSequence.SecondaryBaseIPAddress );
        _bscSecondaryBaseModbusTCPPort.Set( ESIUControlInterface::Parameters().ElectricalControlSystem.BSCModbusTCPSocketSequence.SecondaryBasePort );

        // PENDING: Currently hard coded to save space, but Parameters are already defined, just disabled for this release by a lastPackage filter.
        _ethernetAutoNegotiation.Set( HJTypes::Discrete::On );
        _ethernetDuplexMode.Set( HJTypes::DuplexMode::Full );
        _ethernetSpeed.Set( HJTypes::EthernetSpeed::Speed100M );

        _redundantPeerIPAddress.Set( ESIUControlInterface::Parameters().ElectricalControlSystem.RedundantPeer.IPAddress );
        _redundantPeerNegotiationPort.Set( ESIUControlInterface::Parameters().ElectricalControlSystem.RedundantPeer.NegotiationUDPPort );

        {
            const auto& battery = ESIUControlInterface::Parameters().Battery;

            _socFullLimit.Set( battery.SOCFullLimit );
            _socLowLimit.Set( battery.SOCLowLimit );
            _socLowLowLimit.Set( battery.SOCLowLowLimit );
            _batteryConnectionMode.Set( battery.BatteryConnectionMode );

            _batteryAutoDisconnectTime.Set( battery.AutoDisconnectTime );
            _batteryAutoConnectIsFitted.Set( battery.AutoConnectIsFitted );
            _totalEnergyStorageSystemChargePowerLimit.Set( battery.TotalChargePowerLimit );
        }

        _dcLinkVoltageRiseTime.Set( ESIUControlInterface::Parameters().DCLink.RiseTime );
        _electricMachineModeChangeWaitTime.Set( ESIUControlInterface::Parameters().ElectricMachine.ModeChangeWaitTime );
        _electricMachineRPMFollowUpWaitTime.Set( ESIUControlInterface::Parameters().ElectricMachine.RPMFollowUpWaitTime );
        _electricMachineInvertRotationSense.Set( ESIUControlInterface::Parameters().ElectricMachine.InvertRotationSense );
        _electricalSystemModeCommandAcknowledgeWaitTime.Set( ESIUControlInterface::Parameters().ElectricalSystem.ModeCommandAcknowledgeWaitTime );
        _electricalSystemModeCommandCompletionWaitTime.Set( ESIUControlInterface::Parameters().ElectricalSystem.ModeCommandCompletionWaitTime );
        _electricalSystemModeCommandAllowedTimeout.Set( ESIUControlInterface::Parameters().ElectricalSystem.ModeCommandAllowedTimeout );
        _houseLoadStartupWaitTime.Set( ESIUControlInterface::Parameters().ElectricalSystem.HouseLoadStartupWaitTime );

        _dcLinkHighVoltageLimit.Set( ESIUControlInterface::Parameters().DCLink.HighVoltageLimit );
        _dcLinkHighVoltageWarningLimit.Set( ESIUControlInterface::Parameters().DCLink.HighVoltageWarningLimit );
        _dcLinkLowVoltageLimit.Set( ESIUControlInterface::Parameters().DCLink.LowVoltageLimit );
        _dcLinkLowVoltageWarningLimit.Set( ESIUControlInterface::Parameters().DCLink.LowVoltageWarningLimit );

        // NOTE that all Function Instances are 1-based for XCP!
        _xciInstance.Set( ESIUControlInterface::Context().Local.XCIInstance );

        {
            const auto& j1939Section = ESIUControlInterface::Parameters().J1939Interface;
            _preferredAddress.Set( (Address)j1939Section.Gateway.PreferredAddress.BaseValue() );
            _can1Termination.Set( j1939Section.Gateway.CAN1Termination );
            _can2Termination.Set( j1939Section.Gateway.CAN2Termination );
            // PENDING: Currently hard coded to save space, but Parameters are already defined, just disabled for this release by a lastPackage filter.
            _isArbitraryAddressCapable.Set( false );
            _lowestAddress.Set( Address::AddressFirst );
            _highestAddress.Set( Address::AddressLast );
        }

        {
            const auto& shoreChargingInterface = ESIUControlInterface::Parameters().ShoreChargingInterface;
            _chargeControllerInterfaceSourceAddress.Set( Address{ shoreChargingInterface.SourceAddress.BaseValue() } );
            _shoreChargingVoltageLimit.Set( shoreChargingInterface.VoltageLimit );
            _shoreChargingCurrentLimit.Set( shoreChargingInterface.CurrentLimit );
            _shoreChargingPowerLimit.Set( shoreChargingInterface.PowerLimit );
            _shoreChargingVoltageTarget.Set( shoreChargingInterface.VoltageTarget );
            _shoreChargingVoltageSlewRateLimit.Set( shoreChargingInterface.VoltageSlewRateLimit );
            _shoreChargingCurrentSlewRateLimit.Set( shoreChargingInterface.CurrentSlewRateLimit );
            _shoreChargingInitialCurrent.Set( shoreChargingInterface.InitialCurrent );
            _shoreChargingMaximumUnderconnectedCurrent.Set( shoreChargingInterface.MaximumUnderconnectedCurrent );
            _shoreChargingBatteryChargePowerControlMargin.Set( shoreChargingInterface.BatteryChargePowerControlMargin );
            _shoreChargingPlugLockDelayTime.Set( shoreChargingInterface.PlugLockDelayTime );
        }

        for ( uint8_t i = 0; i < ESIUControlInterface::Binding().AVX3.PropulsionLineCount; i++ )
        {
            const auto& propulsionLineData = ESIUControlInterface::Binding().AVX3.PropulsionLine[i];

            // FST assigns the P-Line addresses in layout (physical Port -> Stbd) order. So we need to find the
            // index of our bound propulsion lines using this lookup.
            std::optional<uint32_t> index = PropulsionLineMap::PortStarboardIndex( propulsionLineData.Location,
                                                                                   ESIUControlInterface::Parameters().GearboxRatiosCount );
            if ( index.has_value() )
            {
                _gearboxDriveRatio[propulsionLineData.Location].Set( ESIUControlInterface::Parameters().GearboxRatios[*index].DriveRatio );
                _gearboxBackflushRatio[propulsionLineData.Location].Set( ESIUControlInterface::Parameters().GearboxRatios[*index].BackflushRatio );
            }
            else
            {
                _gearboxDriveRatio[propulsionLineData.Location].ResetToDefault();
                _gearboxBackflushRatio[propulsionLineData.Location].ResetToDefault();
            }
        }

        _batteryDeadFlatIfBelowReportedSOC.Set( ESIUControlInterface::Parameters().BatteryChargeLevels.DeadFlatIfBelowReportedSOC );
        _batteryFlatIfBelowReportedSOC.Set( ESIUControlInterface::Parameters().BatteryChargeLevels.FlatIfBelowReportedSOC );
        _batteryFullIfBelowReportedSOC.Set( ESIUControlInterface::Parameters().BatteryChargeLevels.FullIfBelowReportedSOC );
        _batteryLowIfBelowUserSOC.Set( ESIUControlInterface::Parameters().BatteryChargeLevels.LowIfBelowUserSOC );
        _batteryMediumIfBelowUserSOC.Set( ESIUControlInterface::Parameters().BatteryChargeLevels.MediumIfBelowUserSOC );

        // Genset Contribution Strategies:
        {
            const auto populateStrategyFromParameters = []( AVX3Types::GensetContributionStrategy index, const auto& strategyParameters )
            {
                auto& strategy = _gensetContributionStrategies[index];
                strategy.Reset();

                for ( uint32_t i = 0; i < strategyParameters.PowerCurvePointCount; i++ )
                {
                    strategy.Add( strategyParameters.PowerCurvePoint[i].Pair );
                }
            };

            const auto& seriesHybridParameters = ESIUControlInterface::Parameters().SeriesHybrid;
            populateStrategyFromParameters( AVX3Types::GensetContributionStrategy{ 0 }, seriesHybridParameters.GensetContributionStrategy0 );
            populateStrategyFromParameters( AVX3Types::GensetContributionStrategy{ 1 }, seriesHybridParameters.GensetContributionStrategy1 );
        }
        _hybridModeGensetStartDelayOnEntry.Set( ESIUControlInterface::Parameters().SeriesHybrid.GensetControl.HybridModeGensetStartDelayOnEntry );
        _hybridModeGensetStartDelayOnPowerChange.Set( ESIUControlInterface::Parameters().SeriesHybrid.GensetControl.HybridModeGensetStartDelayOnPowerChange );
        _hybridModeGensetStopDelayOnPowerChange.Set( ESIUControlInterface::Parameters().SeriesHybrid.GensetControl.HybridModeGensetStopDelayOnPowerChange );
        _hybridModeGensetHysteresis.Set( ESIUControlInterface::Parameters().SeriesHybrid.GensetControl.HybridModeGensetHysteresis );
        _gensetMinimumPower.Set( ESIUControlInterface::Parameters().SeriesHybrid.GensetControl.GensetMinimumPower );
        _gensetStartPower.Set( ESIUControlInterface::Parameters().SeriesHybrid.GensetControl.GensetStartPower );
        _gensetWarmUpPower.Set( ESIUControlInterface::Parameters().SeriesHybrid.GensetControl.GensetWarmUpPower );
        _gensetWarmUpTimeLimit.Set( ESIUControlInterface::Parameters().SeriesHybrid.GensetControl.GensetWarmUpTimeLimit );

        // PENDING: EHDU Addressing has been FirstPackage'd out due to NodeRecord space constraints.
        // It can be re-introduced either with CAP2, or if a way to fit them in the NodeRecord is determined.
        // Check svn for the prior implementation.
        //
        // Note: Port aliases with Vessel, so this supports Vessel and Port/Starboard Layouts.
        // We don't have reserved default values for 3 and 4, so PO/PI/SI/SO Electrical System layouts are not supported.
        static_assert( HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumElectricalSystems == 2 );
        _ehduHVPowerSystemAddress[HJTypes::ElectricalSystemScope::Port].Set( XCTypes::Address::HighVoltagePowerSystem1 );
        _ehduHVPowerSystemAddress[HJTypes::ElectricalSystemScope::Starboard].Set( XCTypes::Address::HighVoltagePowerSystem2 );

        // This hard-coded addressing only supports Twins and Quads. Twins will see EP1 and EP4, not EP1 and EP2 as you may expect.
        static_assert( HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumElectricalSystemInterfaces == 4 );
        _ehduElectricPropulsionAddresses[HJTypes::PropulsionLineLocation::PortOuter].Set( XCTypes::Address::ElectricPowertrain1 );
        _ehduElectricPropulsionAddresses[HJTypes::PropulsionLineLocation::PortInner].Set( XCTypes::Address::ElectricPowertrain2 );
        _ehduElectricPropulsionAddresses[HJTypes::PropulsionLineLocation::StarboardInner].Set( XCTypes::Address::ElectricPowertrain3 );
        _ehduElectricPropulsionAddresses[HJTypes::PropulsionLineLocation::StarboardOuter].Set( XCTypes::Address::ElectricPowertrain4 );

        {
            const auto& essMonitoring = ESIUControlInterface::Parameters().EnergyStorageSystemMonitoring;
            _batteryCellHighVoltageAlarmThreshold.Set( essMonitoring.CellHighVoltageAlarmThreshold );
            _batteryCellHighVoltageWarningThreshold.Set( essMonitoring.CellHighVoltageWarningThreshold );
            _batteryCellLowVoltageWarningThreshold.Set( essMonitoring.CellLowVoltageWarningThreshold );
            _batteryCellLowVoltageAlarmThreshold.Set( essMonitoring.CellLowVoltageAlarmThreshold );

            _batteryCellHighTemperatureAlarmThreshold.Set( essMonitoring.CellHighTemperatureAlarmThreshold );
            _batteryCellHighTemperatureWarningThreshold.Set( essMonitoring.CellHighTemperatureWarningThreshold );
            _batteryCellLowTemperatureWarningThreshold.Set( essMonitoring.CellLowTemperatureWarningThreshold );
            _batteryCellLowTemperatureAlarmThreshold.Set( essMonitoring.CellLowTemperatureAlarmThreshold );
        }

        {
            const auto& electricalSystemControl = ESIUControlInterface::Configuration().ElectricalControlSystem.Control;
            _electricalSystemSwitchboardStartIsFitted.Set( electricalSystemControl.SwitchboardStartIsFitted );
            _electricalSystemGensetStartIsFitted.Set( electricalSystemControl.GensetStartIsFitted );
            _electricalSystemStopIsFitted.Set( electricalSystemControl.StopIsFitted );
            _gensetWarmUpIsFitted.Set( electricalSystemControl.GensetWarmUpIsFitted );
        }

        {
            _rangeFeedbackTimeConstant.Set( ESIUControlInterface::Parameters().ExternalInterface.RangeFeedback.TimeConstant );
        }
    }
    else
    {
        // Reset parameters to defaults
        _ipAddress.ResetToDefault();
        _ipNetworkMaskLength.ResetToDefault();
        _ipGateway.ResetToDefault();

        _electricalSystemInterfaceType.ResetToDefault();

        _ecsModbusTCPTargetCycleTime.ResetToDefault();
        _ecsModbusTCPMaximumRequestGap.ResetToDefault();
        _ecsIPAddress.ResetToDefault();
        _ecsModbusTCPPort.ResetToDefault();

        _bscModbusTCPTargetCycleTime.ResetToDefault();
        _bscModbusTCPMaximumRequestGap.ResetToDefault();
        _bscBaseIPAddress.ResetToDefault();
        _bscBaseModbusTCPPort.ResetToDefault();
        _bscIncrementIPAddress.ResetToDefault();
        _bscIncrementModbusTCPPort.ResetToDefault();
        _bscSecondaryBaseIPAddress.ResetToDefault();
        _bscSecondaryBaseModbusTCPPort.ResetToDefault();

        _ethernetAutoNegotiation.ResetToDefault();
        _ethernetDuplexMode.ResetToDefault();
        _ethernetSpeed.ResetToDefault();

        _redundantPeerIPAddress.ResetToDefault();
        _redundantPeerNegotiationPort.ResetToDefault();

        _socFullLimit.ResetToDefault();
        _socLowLimit.ResetToDefault();
        _socLowLowLimit.ResetToDefault();
        _batteryConnectionMode.ResetToDefault();

        _batteryAutoDisconnectTime.ResetToDefault();
        _batteryAutoConnectIsFitted.ResetToDefault();
        _totalEnergyStorageSystemChargePowerLimit.ResetToDefault();

        _dcLinkLowVoltageLimit.ResetToDefault();
        _dcLinkLowVoltageWarningLimit.ResetToDefault();
        _dcLinkHighVoltageLimit.ResetToDefault();
        _dcLinkHighVoltageWarningLimit.ResetToDefault();
        _dcLinkVoltageRiseTime.ResetToDefault();

        _electricMachineModeChangeWaitTime.ResetToDefault();
        _electricMachineRPMFollowUpWaitTime.ResetToDefault();
        _electricMachineInvertRotationSense.ResetToDefault();

        _electricalSystemModeCommandAcknowledgeWaitTime.ResetToDefault();
        _electricalSystemModeCommandCompletionWaitTime.ResetToDefault();
        _electricalSystemModeCommandAllowedTimeout.ResetToDefault();
        _houseLoadStartupWaitTime.ResetToDefault();

        _xciInstance.ResetToDefault();
        _isArbitraryAddressCapable.ResetToDefault();
        _lowestAddress.ResetToDefault();
        _highestAddress.ResetToDefault();

        _can1Termination.ResetToDefault();
        _can2Termination.ResetToDefault();

        _chargeControllerInterfaceSourceAddress.ResetToDefault();
        _shoreChargingVoltageLimit.ResetToDefault();
        _shoreChargingCurrentLimit.ResetToDefault();
        _shoreChargingPowerLimit.ResetToDefault();
        _shoreChargingVoltageTarget.ResetToDefault();
        _shoreChargingVoltageSlewRateLimit.ResetToDefault();
        _shoreChargingCurrentSlewRateLimit.ResetToDefault();
        _shoreChargingInitialCurrent.ResetToDefault();
        _shoreChargingMaximumUnderconnectedCurrent.ResetToDefault();
        _shoreChargingBatteryChargePowerControlMargin.ResetToDefault();
        _shoreChargingPlugLockDelayTime.ResetToDefault();

        _gearboxDriveRatio.ForAll( []( DataItem<HJTypes::RatioHigh>& ratio ) { ratio.ResetToDefault(); } );
        _gearboxBackflushRatio.ForAll( []( DataItem<HJTypes::RatioHigh>& ratio ) { ratio.ResetToDefault(); } );

        _batteryDeadFlatIfBelowReportedSOC.ResetToDefault();
        _batteryFlatIfBelowReportedSOC.ResetToDefault();
        _batteryFullIfBelowReportedSOC.ResetToDefault();
        _batteryLowIfBelowUserSOC.ResetToDefault();
        _batteryMediumIfBelowUserSOC.ResetToDefault();

        for ( auto& strategy : _gensetContributionStrategies )
        {
            strategy.Reset();
        }
        _hybridModeGensetStartDelayOnEntry.ResetToDefault();
        _hybridModeGensetStartDelayOnPowerChange.ResetToDefault();
        _hybridModeGensetStopDelayOnPowerChange.ResetToDefault();
        _hybridModeGensetHysteresis.ResetToDefault();
        _gensetMinimumPower.ResetToDefault();
        _gensetStartPower.ResetToDefault();
        _gensetWarmUpPower.ResetToDefault();
        _gensetWarmUpTimeLimit.ResetToDefault();

        _ehduHVPowerSystemAddress.ForAll( []( auto& item ) { item.ResetToDefault(); } );
        _ehduElectricPropulsionAddresses.ForAll( []( auto& item ) { item.ResetToDefault(); } );

        _batteryCellHighVoltageAlarmThreshold.ResetToDefault();
        _batteryCellHighVoltageWarningThreshold.ResetToDefault();
        _batteryCellLowVoltageWarningThreshold.ResetToDefault();
        _batteryCellLowVoltageAlarmThreshold.ResetToDefault();

        _batteryCellHighTemperatureAlarmThreshold.ResetToDefault();
        _batteryCellHighTemperatureWarningThreshold.ResetToDefault();
        _batteryCellLowTemperatureWarningThreshold.ResetToDefault();
        _batteryCellLowTemperatureAlarmThreshold.ResetToDefault();

        _electricalSystemSwitchboardStartIsFitted.ResetToDefault();
        _electricalSystemGensetStartIsFitted.ResetToDefault();
        _electricalSystemStopIsFitted.ResetToDefault();
        _gensetWarmUpIsFitted.ResetToDefault();

        _rangeFeedbackTimeConstant.ResetToDefault();
    }

    // NOTE: Dependent classes expect this to be called EVEN if
    // the parameters are all left at their default values.
    NewParametersLoaded();
}

HJTypes::IPv4Address ESIUControlInterfaceParameters::IPAddress()
{
    return _ipAddress.Value();
}

HJTypes::IPv4Address ESIUControlInterfaceParameters::IPNetworkMask()
{
    HJTypes::IPv4Address networkMask = HJTypes::IPv4Address::Invalid;
    auto ipNetworkMaskLength = _ipNetworkMaskLength.Value();
    if ( ipNetworkMaskLength.IsInRange() && ipNetworkMaskLength <= 32 )
    {
        // UInt32ToIPv4Address treats the LSB as Address0 - but really Address0 is
        // the most significant byte of the address (e.g. 192) so we need to shift right not left here
        uint32_t networkMaskU32 = ( ipNetworkMaskLength == 32 ) ? 0 : (  0xFFFFFFFF >> ( 32 - ipNetworkMaskLength ) );
        networkMask = HJTypes::Convert::UInt32ToIPv4Address( networkMaskU32 );
    }
    return networkMask;
}

HJTypes::IPv4Address ESIUControlInterfaceParameters::IPGateway()
{
    return _ipGateway.Value();
}

HJTypes::ElectricalSystemInterfaceType ESIUControlInterfaceParameters::ElectricalSystemInterfaceType()
{
    return _electricalSystemInterfaceType.Value();
}

HamJet::Types::HJTypes::EnergyStorageSystemInterfaceType AVX3::ESIUControlInterfaceParameters::EnergyStorageSystemInterfaceType()
{
    return _energyStorageSystemInterfaceType.Value();
}

HJTypes::TimeInterval ESIUControlInterfaceParameters::ECSModbusTCPTargetCycleTime()
{
    return _ecsModbusTCPTargetCycleTime.Value();
}

HJTypes::ValidatedUInt16 ESIUControlInterfaceParameters::ECSModbusTCPMaximumRequestGap()
{
    return _ecsModbusTCPMaximumRequestGap.Value();
}

HJTypes::IPv4Address ESIUControlInterfaceParameters::ECSIPAddress()
{
    return _ecsIPAddress.Value();
}

HJTypes::InternetPort ESIUControlInterfaceParameters::ECSModbusTCPPort()
{
    return _ecsModbusTCPPort.Value();
}

HJTypes::Discrete ESIUControlInterfaceParameters::EthernetAutoNegotiation()
{
    return _ethernetAutoNegotiation.Value();
}

HJTypes::TimeInterval ESIUControlInterfaceParameters::BSCModbusTCPTargetCycleTime()
{
    return _bscModbusTCPTargetCycleTime.Value();
}

HJTypes::ValidatedUInt16 ESIUControlInterfaceParameters::BSCModbusTCPMaximumRequestGap()
{
    return _bscModbusTCPMaximumRequestGap.Value();
}

HJTypes::IPv4Address ESIUControlInterfaceParameters::BSCBaseIPAddress()
{
    return _bscBaseIPAddress.Value();
}

HJTypes::InternetPort ESIUControlInterfaceParameters::BSCBaseModbusTCPPort()
{
    return _bscBaseModbusTCPPort.Value();
}

HJTypes::IPv4Address ESIUControlInterfaceParameters::BSCIncrementIPAddress()
{
    return _bscIncrementIPAddress.Value();
}

HJTypes::InternetPort ESIUControlInterfaceParameters::BSCIncrementModbusTCPPort()
{
    return _bscIncrementModbusTCPPort.Value();
}

HJTypes::IPv4Address ESIUControlInterfaceParameters::BSCSecondaryBaseIPAddress()
{
    return _bscSecondaryBaseIPAddress.Value();
}

HJTypes::InternetPort ESIUControlInterfaceParameters::BSCSecondaryBaseModbusTCPPort()
{
    return _bscSecondaryBaseModbusTCPPort.Value();
}

HJTypes::DuplexMode ESIUControlInterfaceParameters::EthernetDuplexMode()
{
    return _ethernetDuplexMode.Value();
}
HJTypes::EthernetSpeed ESIUControlInterfaceParameters::EthernetSpeed()
{
    return _ethernetSpeed.Value();
}

HJTypes::IPv4Address ESIUControlInterfaceParameters::RedundantPeerIPAddress()
{
    return _redundantPeerIPAddress.Value();
}

HJTypes::InternetPort ESIUControlInterfaceParameters::RedundantPeerNegotiationPort()
{
    return _redundantPeerNegotiationPort.Value();
}

HJTypes::PercentageBipolar ESIUControlInterfaceParameters::SOCFullLimit()
{
    return _socFullLimit.Value();
}

HJTypes::PercentageBipolar ESIUControlInterfaceParameters::SOCLowLimit()
{
    return _socLowLimit.Value();
}

HJTypes::PercentageBipolar ESIUControlInterfaceParameters::SOCLowLowLimit()
{
    return _socLowLowLimit.Value();
}

HJTypes::BatteryConnectionMode ESIUControlInterfaceParameters::BatteryConnectionMode()
{
    return _batteryConnectionMode.Value();
}

HJTypes::TimeIntervalUltraHigh ESIUControlInterfaceParameters::BatteryAutoDisconnectTime()
{
    return _batteryAutoDisconnectTime.Value();
}

bool ESIUControlInterfaceParameters::BatteryAutoConnectIsFitted()
{
    return _batteryAutoConnectIsFitted.Value();
}

HJTypes::PowerUltraHigh ESIUControlInterfaceParameters::TotalEnergyStorageSystemChargePowerLimit()
{
    return _totalEnergyStorageSystemChargePowerLimit.Value();
}

HJTypes::VoltageVeryHigh ESIUControlInterfaceParameters::DCLinkHighVoltageLimit()
{
    return _dcLinkHighVoltageLimit.Value();
}

HJTypes::VoltageVeryHigh ESIUControlInterfaceParameters::DCLinkHighVoltageWarningLimit()
{
    return _dcLinkHighVoltageWarningLimit.Value();
}

HJTypes::VoltageVeryHigh ESIUControlInterfaceParameters::DCLinkLowVoltageLimit()
{
    return _dcLinkLowVoltageLimit.Value();
}

HJTypes::VoltageVeryHigh ESIUControlInterfaceParameters::DCLinkLowVoltageWarningLimit()
{
    return _dcLinkLowVoltageWarningLimit.Value();
}

HJTypes::TimeIntervalUltraHigh ESIUControlInterfaceParameters::DCLinkVoltageRiseTime()
{
    return _dcLinkVoltageRiseTime.Value();
}

HJTypes::TimeIntervalUltraHigh ESIUControlInterfaceParameters::ElectricMachineModeChangeWaitTime()
{
    return _electricMachineModeChangeWaitTime.Value();
}

HJTypes::TimeIntervalUltraHigh ESIUControlInterfaceParameters::ElectricMachineRPMFollowUpWaitTime()
{
    return _electricMachineRPMFollowUpWaitTime.Value();
}

bool ESIUControlInterfaceParameters::ElectricMachineInvertRotationSense()
{
    return _electricMachineInvertRotationSense.Value();
}

HJTypes::TimeIntervalHighShortFine ESIUControlInterfaceParameters::ElectricalSystemModeCommandAcknowledgeWaitTime()
{
    return _electricalSystemModeCommandAcknowledgeWaitTime.Value();
}

HJTypes::TimeIntervalVeryHighShortFine ESIUControlInterfaceParameters::ElectricalSystemModeCommandCompletionWaitTime()
{
    return _electricalSystemModeCommandCompletionWaitTime.Value();
}

HJTypes::TimeIntervalVeryHighShortFine ESIUControlInterfaceParameters::ElectricalSystemModeCommandAllowedTimeout()
{
    return _electricalSystemModeCommandAllowedTimeout.Value();
}

HJTypes::TimeIntervalHighShortFine ESIUControlInterfaceParameters::HouseLoadStartupWaitTime()
{
    return _houseLoadStartupWaitTime.Value();
}

uint_fast8_t ESIUControlInterfaceParameters::XCIInstance()
{
    return _xciInstance.Value();
}

bool ESIUControlInterfaceParameters::IsArbitraryAddressCapable()
{
    return _isArbitraryAddressCapable.Value();
}

Address ESIUControlInterfaceParameters::LowestAddress()
{
    return _lowestAddress.Value();
}

Address ESIUControlInterfaceParameters::HighestAddress()
{
    return _highestAddress.Value();
}

Address ESIUControlInterfaceParameters::PreferredAddress()
{
    return _preferredAddress.Value();
}

AddressClaimSTM::Mode ESIUControlInterfaceParameters::AddressClaimMode()
{
    // Determine from Parameters
    return _isArbitraryAddressCapable.Value() ? AddressClaimSTM::Mode::SelfConfigurable : AddressClaimSTM::Mode::NonConfigurable;
}

HJTypes::Discrete ESIUControlInterfaceParameters::CAN1Termination()
{
    return _can1Termination.Value();
}

HJTypes::Discrete ESIUControlInterfaceParameters::CAN2Termination()
{
    return _can2Termination.Value();
}

Address ESIUControlInterfaceParameters::ChargeControllerInterfaceSourceAddress()
{
    return _chargeControllerInterfaceSourceAddress.Value();
}

HJTypes::VoltageVeryHigh ESIUControlInterfaceParameters::ShoreChargingVoltageLimit()
{
    return _shoreChargingVoltageLimit.Value();
}

HJTypes::CurrentBipolarUltraHigh ESIUControlInterfaceParameters::ShoreChargingCurrentLimit()
{
    return _shoreChargingCurrentLimit.Value();
}

HJTypes::PowerUltraHigh ESIUControlInterfaceParameters::ShoreChargingPowerLimit()
{
    return _shoreChargingPowerLimit.Value();
}

HJTypes::VoltageVeryHigh ESIUControlInterfaceParameters::ShoreChargingVoltageTarget()
{
    return _shoreChargingVoltageTarget.Value();
}

HJTypes::VoltageSlewRateVeryHighShort ESIUControlInterfaceParameters::ShoreChargingVoltageSlewRateLimit()
{
    return _shoreChargingVoltageSlewRateLimit.Value();
}

HJTypes::CurrentSlewRateUltraHighShort ESIUControlInterfaceParameters::ShoreChargingCurrentSlewRateLimit()
{
    return _shoreChargingCurrentSlewRateLimit.Value();
}

HJTypes::CurrentBipolarUltraHigh ESIUControlInterfaceParameters::ShoreChargingInitialCurrent()
{
    return _shoreChargingInitialCurrent.Value();
}

HJTypes::PercentageShorter ESIUControlInterfaceParameters::ShoreChargingMaximumUnderconnectedCurrent()
{
    return _shoreChargingMaximumUnderconnectedCurrent.Value();
}

HJTypes::PowerUltraHigh ESIUControlInterfaceParameters::ShoreChargingBatteryChargePowerControlMargin()
{
    return _shoreChargingBatteryChargePowerControlMargin.Value();
}

HJTypes::TimeIntervalShorter ESIUControlInterfaceParameters::ShoreChargingPlugLockDelayTime()
{
    return _shoreChargingPlugLockDelayTime.Value();
}

HJTypes::RatioHigh ESIUControlInterfaceParameters::GearboxDriveRatio( HJTypes::PropulsionLineLocation location )
{
    return _gearboxDriveRatio[location].Value();
}

HJTypes::RatioHigh ESIUControlInterfaceParameters::GearboxBackflushRatio( HJTypes::PropulsionLineLocation location )
{
    return _gearboxBackflushRatio[location].Value();
}

HJTypes::PercentageShortish ESIUControlInterfaceParameters::BatteryDeadFlatIfBelowReportedSOC()
{
    // Fall back to the ECS parameter SoCLowLowLimit if not available. This will be the case for Series vessels.
    return _batteryDeadFlatIfBelowReportedSOC.Value().IsInRange() ?
            _batteryDeadFlatIfBelowReportedSOC.Value() :
            Convert::TypeTo<HJTypes::PercentageShortish>( SOCLowLowLimit() );
}

HJTypes::PercentageShortish ESIUControlInterfaceParameters::BatteryFlatIfBelowReportedSOC()
{
    // Fall back to the ECS parameter SoCLowLimit if not available. This will be the case for Series vessels.
    return _batteryFlatIfBelowReportedSOC.Value().IsInRange() ?
           _batteryFlatIfBelowReportedSOC.Value() :
           Convert::TypeTo<HJTypes::PercentageShortish>( SOCLowLimit() );
}

HJTypes::PercentageShortish ESIUControlInterfaceParameters::BatteryFullIfBelowReportedSOC()
{
    // Fall back to the ECS parameter SoCFullLimit if not available. This will be the case for Series vessels.
    return _batteryFullIfBelowReportedSOC.Value().IsInRange() ?
            _batteryFullIfBelowReportedSOC.Value() :
            Convert::TypeTo<HJTypes::PercentageShortish>( SOCFullLimit() );
}

HJTypes::PercentageShortish ESIUControlInterfaceParameters::BatteryLowIfBelowUserSOC()
{
    return _batteryLowIfBelowUserSOC.Value();
}

HJTypes::PercentageShortish ESIUControlInterfaceParameters::BatteryMediumIfBelowUserSOC()
{
    return _batteryMediumIfBelowUserSOC.Value();
}

HamJet::RTE::Collections::Span<const HJTypes::PropulsionPowerGensetContributionPair*> ESIUControlInterfaceParameters::GensetContribution( AVX3Types::GensetContributionStrategy strategy )
{
    if ( _gensetContributionStrategies.Contains( strategy ) )
    {
        return _gensetContributionStrategies[strategy].Values();
    }
    else
    {
        // Empty span
        return HamJet::RTE::Collections::Span{ nullptr, nullptr };
    }
}

HJTypes::TimeIntervalHighShortFine ESIUControlInterfaceParameters::HybridModeGensetStartDelayOnEntry()
{
    return _hybridModeGensetStartDelayOnEntry.Value();
}

HJTypes::TimeIntervalHighShortFine ESIUControlInterfaceParameters::HybridModeGensetStartDelayOnPowerChange()
{
    return _hybridModeGensetStartDelayOnPowerChange.Value();
}

HJTypes::TimeIntervalHighShortFine ESIUControlInterfaceParameters::HybridModeGensetStopDelayOnPowerChange()
{
    return _hybridModeGensetStopDelayOnPowerChange.Value();
}

HJTypes::PowerUltraHigh ESIUControlInterfaceParameters::HybridModeGensetHysteresis()
{
    return _hybridModeGensetHysteresis.Value();
}

HJTypes::PowerUltraHigh ESIUControlInterfaceParameters::GensetMinimumPower()
{
    return _gensetMinimumPower.Value();
}

HJTypes::TimeIntervalVeryHighShortFine ESIUControlInterfaceParameters::GensetWarmUpTimeLimit()
{
    return _gensetWarmUpTimeLimit.Value();
}

HJTypes::PowerUltraHigh ESIUControlInterfaceParameters::GensetStartPower()
{
    return _gensetStartPower.Value();
}

HJTypes::PowerUltraHigh ESIUControlInterfaceParameters::GensetWarmUpPower()
{
    return _gensetWarmUpPower.Value();
}

XCTypes::Address AVX3::ESIUControlInterfaceParameters::EHDUHVPowerSystemAddress( HJTypes::ElectricalSystemScope scope )
{
    return _ehduHVPowerSystemAddress[scope].Value();
}

XCTypes::Address AVX3::ESIUControlInterfaceParameters::EHDUElectricPropulsionAddress( HJTypes::PropulsionLineLocation location )
{
    return _ehduElectricPropulsionAddresses[location].Value();
}

HJTypes::VoltageLowShortish ESIUControlInterfaceParameters::BatteryCellHighVoltageAlarmThreshold()
{
    return _batteryCellHighVoltageAlarmThreshold.Value();
}

HJTypes::VoltageLowShortish ESIUControlInterfaceParameters::BatteryCellHighVoltageWarningThreshold()
{
    return _batteryCellHighVoltageWarningThreshold.Value();
}

HJTypes::VoltageLowShortish ESIUControlInterfaceParameters::BatteryCellLowVoltageWarningThreshold()
{
    return _batteryCellLowVoltageWarningThreshold.Value();
}

HJTypes::VoltageLowShortish ESIUControlInterfaceParameters::BatteryCellLowVoltageAlarmThreshold()
{
    return _batteryCellLowVoltageAlarmThreshold.Value();
}

HJTypes::TemperatureBipolarShortish ESIUControlInterfaceParameters::BatteryCellHighTemperatureAlarmThreshold()
{
    return _batteryCellHighTemperatureAlarmThreshold.Value();
}

HJTypes::TemperatureBipolarShortish ESIUControlInterfaceParameters::BatteryCellHighTemperatureWarningThreshold()
{
    return _batteryCellHighTemperatureWarningThreshold.Value();
}

HJTypes::TemperatureBipolarShortish ESIUControlInterfaceParameters::BatteryCellLowTemperatureWarningThreshold()
{
    return _batteryCellLowTemperatureWarningThreshold.Value();
}

HJTypes::TemperatureBipolarShortish ESIUControlInterfaceParameters::BatteryCellLowTemperatureAlarmThreshold()
{
    return _batteryCellLowTemperatureAlarmThreshold.Value();
}

bool ESIUControlInterfaceParameters::ElectricalSystemSwitchboardStartIsFitted()
{
    return _electricalSystemSwitchboardStartIsFitted.Value();
}

bool ESIUControlInterfaceParameters::ElectricalSystemGensetStartIsFitted()
{
    return _electricalSystemGensetStartIsFitted.Value();
}

bool ESIUControlInterfaceParameters::ElectricalSystemStopIsFitted()
{
    return _electricalSystemStopIsFitted.Value();
}

bool ESIUControlInterfaceParameters::GensetWarmUpIsFitted()
{
    return _gensetWarmUpIsFitted.Value();
}

HamJet::Types::HJTypes::TimeIntervalShorter AVX3::ESIUControlInterfaceParameters::RangeFeedbackTimeConstant()
{
    return _rangeFeedbackTimeConstant.Value();
}
