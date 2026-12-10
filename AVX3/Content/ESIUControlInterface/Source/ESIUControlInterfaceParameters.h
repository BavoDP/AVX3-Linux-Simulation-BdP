/// Manages the Parameters and Configuration from the Node Record for the other classes in this Node.
///

#pragma once

// Includes
#include "DataItem.h"
#include "DanfossECSTypes/Types.h"
#include "HJTypes/Types.h"
#include "XCTypes/Types.h"
#include "HamRTime/Collections/EnumMap.h"
#include "HJDataUtilities/Convert.h"
#include "HJDataUtilities/DataHelpers.h"
#include "ISO11783Protocol/ProtocolDefinitions.h"
#include "ISO11783Comms/AddressClaimSTM.h"
#include "SystemModelBase/PropulsionLineMap.h"
#include "AVX3NodeRecords/ESIUControlInterfaceNodeRecord.h"
#include "CorvusESSModel/SystemConstraints.h"

// Defines

// Types
namespace AVX3
{
    class ESIUControlInterfaceParameters
    {
    public:
        static void Init();

        static constexpr auto DefaultModbusTCPTargetCylceTime = HamJet::Types::HJTypes::TimeInterval::NotFitted;
        static constexpr auto DefaultModbusTCPMaximumRequestGap = HamJet::Data::Utilities::Zero<HamJet::Types::HJTypes::ValidatedUInt16>;
        static constexpr auto DefaultModbusTCPPort = HamJet::Types::HJTypes::InternetPort::NotFitted;
        static constexpr auto DefaultPeerNegotiationUDPPort = HamJet::Types::HJTypes::InternetPort::NotFitted;

        static constexpr auto DefaultEthernetAutoNegotiation = HamJet::Types::HJTypes::Discrete::On;
        static constexpr auto DefaultEthernetDuplexMode = HamJet::Types::HJTypes::DuplexMode::NotFitted;
        static constexpr auto DefaultEthernetSpeed = HamJet::Types::HJTypes::EthernetSpeed::NotFitted;

        static constexpr auto DefaultSOCFullLimit = HamJet::Data::Utilities::Convert::ConstantTo
                                                    <HamJet::Types::HJTypes::PercentageBipolar>( 80 );
        static constexpr auto DefaultSOCLowLimit = HamJet::Data::Utilities::Convert::ConstantTo
                                                   <HamJet::Types::HJTypes::PercentageBipolar>( 30 );
        static constexpr auto DefaultSOCLowLowLimit = HamJet::Data::Utilities::Convert::ConstantTo
                                                      <HamJet::Types::HJTypes::PercentageBipolar>( 20 );
        static constexpr auto DefaultBatteryConnectionMode = HamJet::Types::HJTypes::BatteryConnectionMode::Discharge;

        static constexpr auto DefaultBatteryAutoDisconnectTime = static_cast<HamJet::Types::HJTypes::TimeIntervalUltraHigh>( HamJet::Types::HJTypes::TimeIntervalUltraHigh::NotFitted );

        static HamJet::Types::HJTypes::IPv4Address IPAddress();
        static HamJet::Types::HJTypes::IPv4Address IPNetworkMask();
        static HamJet::Types::HJTypes::IPv4Address IPGateway();

        static HamJet::Types::HJTypes::ElectricalSystemInterfaceType ElectricalSystemInterfaceType();
        static HamJet::Types::HJTypes::EnergyStorageSystemInterfaceType EnergyStorageSystemInterfaceType();

        static HamJet::Types::HJTypes::TimeInterval ECSModbusTCPTargetCycleTime();
        static HamJet::Types::HJTypes::ValidatedUInt16 ECSModbusTCPMaximumRequestGap();

        static HamJet::Types::HJTypes::IPv4Address ECSIPAddress();
        static HamJet::Types::HJTypes::InternetPort ECSModbusTCPPort();

        static HamJet::Types::HJTypes::TimeInterval BSCModbusTCPTargetCycleTime();
        static HamJet::Types::HJTypes::ValidatedUInt16 BSCModbusTCPMaximumRequestGap();

        static HamJet::Types::HJTypes::IPv4Address BSCBaseIPAddress();
        static HamJet::Types::HJTypes::InternetPort BSCBaseModbusTCPPort();
        static HamJet::Types::HJTypes::IPv4Address BSCIncrementIPAddress();
        static HamJet::Types::HJTypes::InternetPort BSCIncrementModbusTCPPort();
        static HamJet::Types::HJTypes::IPv4Address BSCSecondaryBaseIPAddress();
        static HamJet::Types::HJTypes::InternetPort BSCSecondaryBaseModbusTCPPort();

        static HamJet::Types::HJTypes::Discrete EthernetAutoNegotiation();
        static HamJet::Types::HJTypes::DuplexMode EthernetDuplexMode();
        static HamJet::Types::HJTypes::EthernetSpeed EthernetSpeed();

        static HamJet::Types::HJTypes::IPv4Address RedundantPeerIPAddress();
        static HamJet::Types::HJTypes::InternetPort RedundantPeerNegotiationPort();

        static HamJet::Types::HJTypes::PercentageBipolar SOCFullLimit();
        static HamJet::Types::HJTypes::PercentageBipolar SOCLowLimit();
        static HamJet::Types::HJTypes::PercentageBipolar SOCLowLowLimit();
        static HamJet::Types::HJTypes::BatteryConnectionMode BatteryConnectionMode();
        static HamJet::Types::HJTypes::TimeIntervalUltraHigh BatteryAutoDisconnectTime();
        static bool BatteryAutoConnectIsFitted();
        static HamJet::Types::HJTypes::PowerUltraHigh TotalEnergyStorageSystemChargePowerLimit();

        static HamJet::Types::HJTypes::VoltageVeryHigh DCLinkLowVoltageWarningLimit();
        static HamJet::Types::HJTypes::VoltageVeryHigh DCLinkLowVoltageLimit();
        static HamJet::Types::HJTypes::VoltageVeryHigh DCLinkHighVoltageWarningLimit();
        static HamJet::Types::HJTypes::VoltageVeryHigh DCLinkHighVoltageLimit();
        static HamJet::Types::HJTypes::TimeIntervalUltraHigh DCLinkVoltageRiseTime();

        static HamJet::Types::HJTypes::TimeIntervalUltraHigh ElectricMachineModeChangeWaitTime();
        static HamJet::Types::HJTypes::TimeIntervalUltraHigh ElectricMachineRPMFollowUpWaitTime();
        static bool ElectricMachineInvertRotationSense();

        static HamJet::Types::HJTypes::TimeIntervalHighShortFine ElectricalSystemModeCommandAcknowledgeWaitTime();
        static HamJet::Types::HJTypes::TimeIntervalVeryHighShortFine ElectricalSystemModeCommandCompletionWaitTime();
        static HamJet::Types::HJTypes::TimeIntervalVeryHighShortFine ElectricalSystemModeCommandAllowedTimeout();
        static HamJet::Types::HJTypes::TimeIntervalHighShortFine HouseLoadStartupWaitTime();

        // NOTE that all Function Instances are 1-based for XCP!
        static uint_fast8_t XCIInstance();
        static bool IsArbitraryAddressCapable();
        static HamJet::Protocols::ISO11783Protocol::Address LowestAddress();
        static HamJet::Protocols::ISO11783Protocol::Address HighestAddress();
        static HamJet::Protocols::ISO11783Protocol::Address PreferredAddress();

        static HamJet::Comms::ISO11783::AddressClaimSTM::Mode AddressClaimMode();

        /// CAN Termination of External Buses
        static HamJet::Types::HJTypes::Discrete CAN1Termination();
        static HamJet::Types::HJTypes::Discrete CAN2Termination();

        static HamJet::Protocols::ISO11783Protocol::Address ChargeControllerInterfaceSourceAddress();
        static HamJet::Types::HJTypes::VoltageVeryHigh ShoreChargingVoltageLimit();
        static HamJet::Types::HJTypes::CurrentBipolarUltraHigh ShoreChargingCurrentLimit();
        static HamJet::Types::HJTypes::PowerUltraHigh ShoreChargingPowerLimit();
        static HamJet::Types::HJTypes::VoltageVeryHigh ShoreChargingVoltageTarget();
        static HamJet::Types::HJTypes::VoltageSlewRateVeryHighShort ShoreChargingVoltageSlewRateLimit();
        static HamJet::Types::HJTypes::CurrentSlewRateUltraHighShort ShoreChargingCurrentSlewRateLimit();
        static HamJet::Types::HJTypes::CurrentBipolarUltraHigh ShoreChargingInitialCurrent();
        static HamJet::Types::HJTypes::PercentageShorter ShoreChargingMaximumUnderconnectedCurrent();
        static HamJet::Types::HJTypes::PowerUltraHigh ShoreChargingBatteryChargePowerControlMargin();
        static HamJet::Types::HJTypes::TimeIntervalShorter ShoreChargingPlugLockDelayTime();

        static HamJet::Types::HJTypes::RatioHigh GearboxDriveRatio( HamJet::Types::HJTypes::PropulsionLineLocation location );
        static HamJet::Types::HJTypes::RatioHigh GearboxBackflushRatio( HamJet::Types::HJTypes::PropulsionLineLocation location );

        /// Battery Charge Level Parameters: These are used when calculating the remaining energy and state of charge levels
        /// in the ESS. DeadFlat and Full parameters will fall-back to the SOCFullLimit and SOCLowLowLimit if NotFitted.
        ///
        static HamJet::Types::HJTypes::PercentageShortish BatteryDeadFlatIfBelowReportedSOC();
        static HamJet::Types::HJTypes::PercentageShortish BatteryFlatIfBelowReportedSOC();
        static HamJet::Types::HJTypes::PercentageShortish BatteryFullIfBelowReportedSOC();
        static HamJet::Types::HJTypes::PercentageShortish BatteryLowIfBelowUserSOC();
        static HamJet::Types::HJTypes::PercentageShortish BatteryMediumIfBelowUserSOC();

        static constexpr auto GensetContributionStrategyCount = 2;
        static_assert( GensetContributionStrategyCount - 1 == HamJet::Types::AVX3Types::GensetContributionStrategy::Maximum,
                       "Need to add handling for newly In-Range Strategies" );

        static constexpr uint32_t GensetPowerCurvePointCapacity = HamJet::Data::Utilities::Maximum(
            ESIUControlInterfaceNodeRecord::ParametersSection::SeriesHybridSection::GensetContributionStrategy0Section::MaximumPowerCurvePointCount,
            ESIUControlInterfaceNodeRecord::ParametersSection::SeriesHybridSection::GensetContributionStrategy1Section::MaximumPowerCurvePointCount );

        using GensetContributionSpan = HamJet::RTE::Collections::Span<const HamJet::Types::HJTypes::PropulsionPowerGensetContributionPair*>;
        static GensetContributionSpan GensetContribution( HamJet::Types::AVX3Types::GensetContributionStrategy strategy );

        static HamJet::Types::HJTypes::TimeIntervalHighShortFine HybridModeGensetStartDelayOnEntry();
        static HamJet::Types::HJTypes::TimeIntervalHighShortFine HybridModeGensetStartDelayOnPowerChange();
        static HamJet::Types::HJTypes::TimeIntervalHighShortFine HybridModeGensetStopDelayOnPowerChange();
        static HamJet::Types::HJTypes::PowerUltraHigh HybridModeGensetHysteresis();
        static HamJet::Types::HJTypes::PowerUltraHigh GensetWarmUpPower();
        static HamJet::Types::HJTypes::PowerUltraHigh GensetStartPower();
        static HamJet::Types::HJTypes::PowerUltraHigh GensetMinimumPower();
        static HamJet::Types::HJTypes::TimeIntervalVeryHighShortFine GensetWarmUpTimeLimit();

        static HamJet::Types::XCTypes::Address EHDUHVPowerSystemAddress( HamJet::Types::HJTypes::ElectricalSystemScope scope );
        static HamJet::Types::XCTypes::Address EHDUElectricPropulsionAddress( HamJet::Types::HJTypes::PropulsionLineLocation location );

        static HamJet::Types::HJTypes::VoltageLowShortish BatteryCellHighVoltageAlarmThreshold();
        static HamJet::Types::HJTypes::VoltageLowShortish BatteryCellHighVoltageWarningThreshold();
        static HamJet::Types::HJTypes::VoltageLowShortish BatteryCellLowVoltageWarningThreshold();
        static HamJet::Types::HJTypes::VoltageLowShortish BatteryCellLowVoltageAlarmThreshold();

        static HamJet::Types::HJTypes::TemperatureBipolarShortish BatteryCellHighTemperatureAlarmThreshold();
        static HamJet::Types::HJTypes::TemperatureBipolarShortish BatteryCellHighTemperatureWarningThreshold();
        static HamJet::Types::HJTypes::TemperatureBipolarShortish BatteryCellLowTemperatureWarningThreshold();
        static HamJet::Types::HJTypes::TemperatureBipolarShortish BatteryCellLowTemperatureAlarmThreshold();

        static bool ElectricalSystemSwitchboardStartIsFitted();
        static bool ElectricalSystemGensetStartIsFitted();
        static bool ElectricalSystemStopIsFitted();
        static bool GensetWarmUpIsFitted();

        static HamJet::Types::HJTypes::TimeIntervalShorter RangeFeedbackTimeConstant();

    private:
        // Private constructor as this is a static class
        ESIUControlInterfaceParameters() = delete;

        /// @attribute Trigger(NewParametersLoaded, Function)
        ///
        static void NewParametersLoaded();

        static DataItem<HamJet::Types::HJTypes::IPv4Address> _ipAddress;
        static DataItem<HamJet::Types::HJTypes::ValidatedUInt6> _ipNetworkMaskLength;
        static DataItem<HamJet::Types::HJTypes::IPv4Address> _ipGateway;

        static DataItem<HamJet::Types::HJTypes::ElectricalSystemInterfaceType> _electricalSystemInterfaceType;
        static DataItem<HamJet::Types::HJTypes::EnergyStorageSystemInterfaceType> _energyStorageSystemInterfaceType;

        static DataItem<HamJet::Types::HJTypes::TimeInterval> _ecsModbusTCPTargetCycleTime;
        static DataItem<HamJet::Types::HJTypes::ValidatedUInt16> _ecsModbusTCPMaximumRequestGap;
        static DataItem<HamJet::Types::HJTypes::IPv4Address> _ecsIPAddress;
        static DataItem<HamJet::Types::HJTypes::InternetPort> _ecsModbusTCPPort;

        static DataItem<HamJet::Types::HJTypes::TimeInterval> _bscModbusTCPTargetCycleTime;
        static DataItem<HamJet::Types::HJTypes::ValidatedUInt16> _bscModbusTCPMaximumRequestGap;
        static DataItem<HamJet::Types::HJTypes::IPv4Address> _bscBaseIPAddress;
        static DataItem<HamJet::Types::HJTypes::InternetPort> _bscBaseModbusTCPPort;
        static DataItem<HamJet::Types::HJTypes::IPv4Address> _bscIncrementIPAddress;
        static DataItem<HamJet::Types::HJTypes::InternetPort> _bscIncrementModbusTCPPort;
        static DataItem<HamJet::Types::HJTypes::IPv4Address> _bscSecondaryBaseIPAddress;
        static DataItem<HamJet::Types::HJTypes::InternetPort> _bscSecondaryBaseModbusTCPPort;

        static DataItem<HamJet::Types::HJTypes::Discrete> _ethernetAutoNegotiation;
        static DataItem<HamJet::Types::HJTypes::DuplexMode> _ethernetDuplexMode;
        static DataItem<HamJet::Types::HJTypes::EthernetSpeed> _ethernetSpeed;

        static DataItem<HamJet::Types::HJTypes::IPv4Address> _redundantPeerIPAddress;
        static DataItem<HamJet::Types::HJTypes::InternetPort> _redundantPeerNegotiationPort;

        static DataItem<HamJet::Types::HJTypes::PercentageBipolar> _socFullLimit;
        static DataItem<HamJet::Types::HJTypes::PercentageBipolar> _socLowLimit;
        static DataItem<HamJet::Types::HJTypes::PercentageBipolar> _socLowLowLimit;
        static DataItem<HamJet::Types::HJTypes::BatteryConnectionMode> _batteryConnectionMode;

        static DataItem<HamJet::Types::HJTypes::TimeIntervalUltraHigh> _batteryAutoDisconnectTime;
        static DataItem<bool> _batteryAutoConnectIsFitted;
        static DataItem<HamJet::Types::HJTypes::PowerUltraHigh> _totalEnergyStorageSystemChargePowerLimit;

        static DataItem<HamJet::Types::HJTypes::VoltageVeryHigh> _dcLinkLowVoltageWarningLimit;
        static DataItem<HamJet::Types::HJTypes::VoltageVeryHigh> _dcLinkLowVoltageLimit;
        static DataItem<HamJet::Types::HJTypes::VoltageVeryHigh> _dcLinkHighVoltageWarningLimit;
        static DataItem<HamJet::Types::HJTypes::VoltageVeryHigh> _dcLinkHighVoltageLimit;
        static DataItem<HamJet::Types::HJTypes::TimeIntervalUltraHigh> _dcLinkVoltageRiseTime;

        static DataItem<HamJet::Types::HJTypes::TimeIntervalUltraHigh> _electricMachineModeChangeWaitTime;
        static DataItem<HamJet::Types::HJTypes::TimeIntervalUltraHigh> _electricMachineRPMFollowUpWaitTime;
        static DataItem<bool> _electricMachineInvertRotationSense;

        static DataItem<HamJet::Types::HJTypes::TimeIntervalHighShortFine> _electricalSystemModeCommandAcknowledgeWaitTime;
        static DataItem<HamJet::Types::HJTypes::TimeIntervalVeryHighShortFine> _electricalSystemModeCommandCompletionWaitTime;
        static DataItem<HamJet::Types::HJTypes::TimeIntervalVeryHighShortFine> _electricalSystemModeCommandAllowedTimeout;
        static DataItem<HamJet::Types::HJTypes::TimeIntervalHighShortFine> _houseLoadStartupWaitTime;

        // NOTE that all Function Instances are 1-based for XCP!
        static DataItem<uint8_t> _xciInstance;

        static DataItem<bool> _isArbitraryAddressCapable;
        static DataItem<HamJet::Protocols::ISO11783Protocol::Address> _lowestAddress;
        static DataItem<HamJet::Protocols::ISO11783Protocol::Address> _highestAddress;
        static DataItem<HamJet::Protocols::ISO11783Protocol::Address> _preferredAddress;
        static DataItem<HamJet::Types::HJTypes::Discrete> _can1Termination;
        static DataItem<HamJet::Types::HJTypes::Discrete> _can2Termination;

        static DataItem<HamJet::Protocols::ISO11783Protocol::Address> _chargeControllerInterfaceSourceAddress;
        static DataItem<HamJet::Types::HJTypes::VoltageVeryHigh> _shoreChargingVoltageLimit;
        static DataItem<HamJet::Types::HJTypes::CurrentBipolarUltraHigh> _shoreChargingCurrentLimit;
        static DataItem<HamJet::Types::HJTypes::PowerUltraHigh> _shoreChargingPowerLimit;
        static DataItem<HamJet::Types::HJTypes::VoltageVeryHigh> _shoreChargingVoltageTarget;
        static DataItem<HamJet::Types::HJTypes::VoltageSlewRateVeryHighShort> _shoreChargingVoltageSlewRateLimit;
        static DataItem<HamJet::Types::HJTypes::CurrentSlewRateUltraHighShort> _shoreChargingCurrentSlewRateLimit;
        static DataItem<HamJet::Types::HJTypes::CurrentBipolarUltraHigh> _shoreChargingInitialCurrent;
        static DataItem<HamJet::Types::HJTypes::PercentageShorter> _shoreChargingMaximumUnderconnectedCurrent;
        static DataItem<HamJet::Types::HJTypes::PowerUltraHigh> _shoreChargingBatteryChargePowerControlMargin;
        static DataItem<HamJet::Types::HJTypes::TimeIntervalShorter> _shoreChargingPlugLockDelayTime;

        static inline PropulsionLineSpecificDataItem<HamJet::Types::HJTypes::RatioHigh> _gearboxDriveRatio { HamJet::Types::HJTypes::RatioHigh::NotFitted };
        static inline PropulsionLineSpecificDataItem<HamJet::Types::HJTypes::RatioHigh> _gearboxBackflushRatio { HamJet::Types::HJTypes::RatioHigh::NotFitted };

        static DataItem<HamJet::Types::HJTypes::PercentageShortish> _batteryDeadFlatIfBelowReportedSOC;
        static DataItem<HamJet::Types::HJTypes::PercentageShortish> _batteryFlatIfBelowReportedSOC;
        static DataItem<HamJet::Types::HJTypes::PercentageShortish> _batteryFullIfBelowReportedSOC;
        static DataItem<HamJet::Types::HJTypes::PercentageShortish> _batteryLowIfBelowUserSOC;
        static DataItem<HamJet::Types::HJTypes::PercentageShortish> _batteryMediumIfBelowUserSOC;

        using GensetPowerCurveDataItem = DataItemVector<HamJet::Types::HJTypes::PropulsionPowerGensetContributionPair, GensetPowerCurvePointCapacity>;
        using GensetContributionStrategies = HamJet::RTE::Collections::EnumMap<
            HamJet::Types::AVX3Types::GensetContributionStrategy,
            GensetPowerCurveDataItem,
            GensetContributionStrategyCount>;
        static inline GensetContributionStrategies _gensetContributionStrategies;

        static DataItem<HamJet::Types::HJTypes::TimeIntervalHighShortFine> _hybridModeGensetStartDelayOnEntry;
        static DataItem<HamJet::Types::HJTypes::TimeIntervalHighShortFine> _hybridModeGensetStartDelayOnPowerChange;
        static DataItem<HamJet::Types::HJTypes::TimeIntervalHighShortFine> _hybridModeGensetStopDelayOnPowerChange;
        static DataItem<HamJet::Types::HJTypes::PowerUltraHigh> _hybridModeGensetHysteresis;
        static DataItem<HamJet::Types::HJTypes::PowerUltraHigh> _gensetMinimumPower;
        static DataItem<HamJet::Types::HJTypes::PowerUltraHigh> _gensetStartPower;
        static DataItem<HamJet::Types::HJTypes::PowerUltraHigh> _gensetWarmUpPower;
        static DataItem<HamJet::Types::HJTypes::TimeIntervalVeryHighShortFine> _gensetWarmUpTimeLimit;

        static ElectricalSystemSpecificDataItem<HamJet::Types::XCTypes::Address> _ehduHVPowerSystemAddress;
        static PropulsionLineSpecificDataItem<HamJet::Types::XCTypes::Address> _ehduElectricPropulsionAddresses;

        static DataItem<HamJet::Types::HJTypes::VoltageLowShortish> _batteryCellHighVoltageAlarmThreshold;
        static DataItem<HamJet::Types::HJTypes::VoltageLowShortish> _batteryCellHighVoltageWarningThreshold;
        static DataItem<HamJet::Types::HJTypes::VoltageLowShortish> _batteryCellLowVoltageWarningThreshold;
        static DataItem<HamJet::Types::HJTypes::VoltageLowShortish> _batteryCellLowVoltageAlarmThreshold;

        static DataItem<HamJet::Types::HJTypes::TemperatureBipolarShortish> _batteryCellHighTemperatureAlarmThreshold;
        static DataItem<HamJet::Types::HJTypes::TemperatureBipolarShortish> _batteryCellHighTemperatureWarningThreshold;
        static DataItem<HamJet::Types::HJTypes::TemperatureBipolarShortish> _batteryCellLowTemperatureWarningThreshold;
        static DataItem<HamJet::Types::HJTypes::TemperatureBipolarShortish> _batteryCellLowTemperatureAlarmThreshold;

        static DataItem<bool> _electricalSystemSwitchboardStartIsFitted;
        static DataItem<bool> _electricalSystemGensetStartIsFitted;
        static DataItem<bool> _electricalSystemStopIsFitted;
        static DataItem<bool> _gensetWarmUpIsFitted;

        static DataItem<HamJet::Types::HJTypes::TimeIntervalShorter> _rangeFeedbackTimeConstant;
    };

}
// namespace AVX3
