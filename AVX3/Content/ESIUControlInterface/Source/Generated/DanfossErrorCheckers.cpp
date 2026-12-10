


///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ErrorAndNotificationsGen/Source/ErrorAndNotificationsGen.py
/// XML Model:
///     BuildTools/CodeGen/ErrorAndNotificationsGen/Source/ErrorAndNotificationsCodeModel.py
/// Generator Command Line:
///     -t ../Common/Templates/OptionalErrorCheckers.cpp.tmpl -o Source/Generated/DanfossErrorCheckers.cpp -d ../../Platform/AVX3Types/Definitions/Types.xml,../../Platform/HJTypes/Definitions/Types.xml,../../Platform/XCTypes/Definitions/Types.xml -D origin=Danfoss ../../Platform/AVX3NotificationDefinitions/ElectricalSystemErrorsAndNotifications.xml
///
/// $generated
///

#include "DanfossErrors.h"
#include "Generated/ElectricalSystemErrorControllerData.h"

#include "DanfossECSTypes/Types.h"

using namespace HamJet::Types::DanfossECSTypes;
using namespace HamJet::Models::System::DanfossECS;

using namespace AVX3;
using namespace AVX3::DanfossErrors;
using namespace HamJet::Types;

using HamJet::Types::AVX3Types::ElectricalSystemErrorID;

// The full set of Danfoss faults checked by this implementation, partitioned by cycler.
// Required for masking Errors using the OtherCheckedFault method.
// Also useful for auditing.
namespace Checked
{
    namespace BatteryStringGroup
    {
        constexpr EnergyStorageSystemFaultFlags EnergyStorageSystemFaultFlagIDs(
        {
            EnergyStorageSystemFaultFlagID::BatteryFault,
            EnergyStorageSystemFaultFlagID::BatteryGoToOnlineTimeoutFault,
            EnergyStorageSystemFaultFlagID::BatterySubsystemInitializationFault,
        } );

        constexpr BatteryStringGroupFaultFlags BatteryStringGroupFaultFlagIDs(
        {
            BatteryStringGroupFaultFlagID::EmergencyStop,
            BatteryStringGroupFaultFlagID::Tripped,
            BatteryStringGroupFaultFlagID::UnexpectedStop,
        } );

        constexpr EnergyStorageSystemWarningFlags EnergyStorageSystemWarningFlagIDs(
        {
            EnergyStorageSystemWarningFlagID::BatteryConverterCANCommunicationTimeoutWarning,
            EnergyStorageSystemWarningFlagID::BatteryConverterOverTemperatureWarning,
            EnergyStorageSystemWarningFlagID::BatteryFilterCoilPackOverTemperatureWarning,
            EnergyStorageSystemWarningFlagID::BatteryOverCurrentWarning,
            EnergyStorageSystemWarningFlagID::BatteryOverVoltageWarning,
            EnergyStorageSystemWarningFlagID::BatteryTemperatureWarning,
        } );

        constexpr BatteryStringGroupWarningFlags BatteryStringGroupWarningFlagIDs(
        {
            BatteryStringGroupWarningFlagID::CommunicationTimeout,
        } );

        constexpr V2StoreModuleState V2StoreModuleStates
        {
            V2StoreModuleState::Tripped,
        };

        constexpr V2DCDCConverterWarningFlags V2DCDCConverterWarningFlagIDs(
        {
            V2DCDCConverterWarningFlagID::BaseplateTemperatureWarning,
            V2DCDCConverterWarningFlagID::CommunicationTimeout,
            V2DCDCConverterWarningFlagID::InductorUOverTemperature,
            V2DCDCConverterWarningFlagID::InductorUPt100Invalid,
            V2DCDCConverterWarningFlagID::InductorVOverTemperature,
            V2DCDCConverterWarningFlagID::InductorVPt100Invalid,
            V2DCDCConverterWarningFlagID::InductorWOverTemperature,
            V2DCDCConverterWarningFlagID::InductorWPt100Invalid,
            V2DCDCConverterWarningFlagID::JunctionTemperatureWarning,
        } );

        constexpr V1ConverterFaultFlags V1ConverterFaultFlagIDs(
        {
            V1ConverterFaultFlagID::ConverterEmergencyStop,
            V1ConverterFaultFlagID::ConverterIGBTFault,
            V1ConverterFaultFlagID::ConverterOverCurrentFaultHW,
            V1ConverterFaultFlagID::ConverterOverCurrentFaultSW,
            V1ConverterFaultFlagID::ConverterOverTemperatureFault,
            V1ConverterFaultFlagID::ConverterOverVoltageFaultHW,
            V1ConverterFaultFlagID::ConverterOverVoltageFaultSW,
            V1ConverterFaultFlagID::ConverterShortCircuitFault,
            V1ConverterFaultFlagID::ConverterSoftwareFault,
            V1ConverterFaultFlagID::FilterCoilPackOverTemperatureFault,
        } );

        constexpr V2DCDCConverterFaultFlags V2DCDCConverterFaultFlagIDs(
        {
            V2DCDCConverterFaultFlagID::ACOvercurrent,
            V2DCDCConverterFaultFlagID::ConverterUnexpectedStop,
            V2DCDCConverterFaultFlagID::DCOvervoltage,
            V2DCDCConverterFaultFlagID::DCUndervoltage,
            V2DCDCConverterFaultFlagID::EmergencyStop,
            V2DCDCConverterFaultFlagID::FirmwareFault,
            V2DCDCConverterFaultFlagID::FuseNotOK,
            V2DCDCConverterFaultFlagID::HardwareFault,
            V2DCDCConverterFaultFlagID::InductorUTemperatureFault,
            V2DCDCConverterFaultFlagID::InductorVTemperatureFault,
            V2DCDCConverterFaultFlagID::InductorWTemperatureFault,
            V2DCDCConverterFaultFlagID::OverTemperature,
            V2DCDCConverterFaultFlagID::ShortCircuit,
            V2DCDCConverterFaultFlagID::Tripped,
        } );

        constexpr V2DCDCConverterStatusFlags V2DCDCConverterStatusFlagIDs(
        {
            V2DCDCConverterStatusFlagID::Tripped,
        } );

    }

    namespace ElectricPropulsionLine
    {
        constexpr VesselRequirementsFlags VesselRequirementsFlagIDs(
        {
            VesselRequirementsFlagID::ACIsolatorsOpen,
        } );

        constexpr InverterFault1Flags InverterFault1FlagIDs(
        {
            InverterFault1FlagID::MotorDEndBearingOverTemperatureFault,
            InverterFault1FlagID::MotorNEndBearingOverTemperatureFault,
            InverterFault1FlagID::SubSystemGoToOnlineTimeoutFault,
            InverterFault1FlagID::SubSystemInitializationFault,
        } );

        constexpr MotorFaultFlags MotorFaultFlagIDs(
        {
            MotorFaultFlagID::DEndBearingOverTemperatureFault,
            MotorFaultFlagID::NEndBearingOverTemperatureFault,
            MotorFaultFlagID::UWindingOverTemperatureFault,
            MotorFaultFlagID::VWindingOverTemperatureFault,
            MotorFaultFlagID::WWindingOverTemperatureFault,
        } );

        constexpr V1InverterWarningFlags V1InverterWarningFlagIDs(
        {
            V1InverterWarningFlagID::MotorDEndBearingOverTemperatureWarning,
            V1InverterWarningFlagID::MotorNEndBearingOverTemperatureWarning,
            V1InverterWarningFlagID::MotorWindingOverTemperatureWarning,
        } );

        constexpr MotorWarningFlags MotorWarningFlagIDs(
        {
            MotorWarningFlagID::DEndBearingOverTemperatureWarning,
            MotorWarningFlagID::NEndBearingOverTemperatureWarning,
            MotorWarningFlagID::UWindingOverTemperatureWarning,
            MotorWarningFlagID::UWindingPt100Invalid,
            MotorWarningFlagID::VWindingOverTemperatureWarning,
            MotorWarningFlagID::VWindingPt100Invalid,
            MotorWarningFlagID::WWindingOverTemperatureWarning,
            MotorWarningFlagID::WWindingPt100Invalid,
        } );

        constexpr InverterFault2Flags InverterFault2FlagIDs(
        {
            InverterFault2FlagID::MotorWindingOverTemperatureFault,
        } );

        constexpr PropulsionModuleState PropulsionModuleStates
        {
            PropulsionModuleState::Tripped,
        };

    }

    namespace ElectricalControlSystem
    {
        constexpr VesselWarningsFlags VesselWarningsFlagIDs(
        {
            VesselWarningsFlagID::BatteryConverter24VSupplyRedundancyFailure,
            VesselWarningsFlagID::ECS24VSupplyRedundancyFailure,
        } );

        constexpr ECSWarningWord1Flags ECSWarningWord1FlagIDs(
        {
            ECSWarningWord1FlagID::BatteryConverterGroup0RedundantPowerSupplyFailure,
            ECSWarningWord1FlagID::BatteryConverterGroup1RedundantPowerSupplyFailure,
            ECSWarningWord1FlagID::ECS24VBreakerTripped,
            ECSWarningWord1FlagID::ECSEthernetRingFailure,
            ECSWarningWord1FlagID::ECSRedundantPowerSupplyFailure,
        } );

        constexpr ECSFaultFlags ECSFaultFlagIDs(
        {
            ECSFaultFlagID::BatterySpaceGasDetected,
        } );

        constexpr EnergyStorageSystemWarningFlags EnergyStorageSystemWarningFlagIDs(
        {
            EnergyStorageSystemWarningFlagID::BatteryCommunicationTimeoutWarning,
        } );

        constexpr IOWarningWord1Flags IOWarningWord1FlagIDs(
        {
            IOWarningWord1FlagID::IOTerminalError,
        } );

    }

    namespace ElectricalSystem
    {
        constexpr VesselWarningsFlags VesselWarningsFlagIDs(
        {
            VesselWarningsFlagID::DCLink24VSupplyRedundancyFailure,
            VesselWarningsFlagID::DCLinkCapacitorOverPressureAlarm,
            VesselWarningsFlagID::DCLinkInsulationAlarm,
            VesselWarningsFlagID::ECSDCVoltageMeasurementInvalid,
        } );

        constexpr ECSWarningWord1Flags ECSWarningWord1FlagIDs(
        {
            ECSWarningWord1FlagID::DCLinkCapacitorPressureAlarm,
            ECSWarningWord1FlagID::DCLinkInsulationMonitorAlarm,
            ECSWarningWord1FlagID::DCLinkRedundantPowerSupplyFailure,
            ECSWarningWord1FlagID::DCLinkTemperatureHigh,
            ECSWarningWord1FlagID::DCLinkTemperatureHighHigh,
        } );

        constexpr IOWarningWord1Flags IOWarningWord1FlagIDs(
        {
            IOWarningWord1FlagID::BusBarVoltageSignalInvalid,
        } );

    }

    namespace Genset
    {
        constexpr GensetModuleState GensetModuleStates
        {
            GensetModuleState::Tripped,
        };

        constexpr GensetFaultFlags GensetFaultFlagIDs(
        {
            GensetFaultFlagID::UWindingOverTemperatureFault,
            GensetFaultFlagID::VWindingOverTemperatureFault,
            GensetFaultFlagID::WWindingOverTemperatureFault,
        } );

        constexpr GensetWarningFlags GensetWarningFlagIDs(
        {
            GensetWarningFlagID::UWindingOverTemperatureWarning,
            GensetWarningFlagID::UWindingPt100Invalid,
            GensetWarningFlagID::VWindingOverTemperatureWarning,
            GensetWarningFlagID::VWindingPt100Invalid,
            GensetWarningFlagID::WWindingOverTemperatureWarning,
            GensetWarningFlagID::WWindingPt100Invalid,
        } );

        constexpr EngineFaultFlags EngineFaultFlagIDs(
        {
            EngineFaultFlagID::ECUTripped,
            EngineFaultFlagID::EmergencyStop,
            EngineFaultFlagID::NotFollowingReference,
            EngineFaultFlagID::ReadyToLoadLost,
            EngineFaultFlagID::StartTimeout,
        } );

        constexpr EngineWarningFlags EngineWarningFlagIDs(
        {
            EngineWarningFlagID::NotFollowingReference,
            EngineWarningFlagID::ReadyToLoadDropped,
        } );

    }

    namespace GensetInverter
    {
        constexpr V2ElectricMachineInverterFaultFlags V2ElectricMachineInverterFaultFlagIDs(
        {
            V2ElectricMachineInverterFaultFlagID::ACOverCurrent,
            V2ElectricMachineInverterFaultFlagID::DCOverVoltage,
            V2ElectricMachineInverterFaultFlagID::DCUnderVoltage,
            V2ElectricMachineInverterFaultFlagID::EarthFault,
            V2ElectricMachineInverterFaultFlagID::EmergencyStop,
            V2ElectricMachineInverterFaultFlagID::FirmwareFault,
            V2ElectricMachineInverterFaultFlagID::FuseNotOK,
            V2ElectricMachineInverterFaultFlagID::HardwareFault,
            V2ElectricMachineInverterFaultFlagID::OverFrequency,
            V2ElectricMachineInverterFaultFlagID::OverSpeed,
            V2ElectricMachineInverterFaultFlagID::OverTemperature,
            V2ElectricMachineInverterFaultFlagID::PhaseLoss,
            V2ElectricMachineInverterFaultFlagID::ResolverError,
            V2ElectricMachineInverterFaultFlagID::ShortCircuit,
            V2ElectricMachineInverterFaultFlagID::StartTimeout,
        } );

        constexpr GensetInverterStatusFlags GensetInverterStatusFlagIDs(
        {
            GensetInverterStatusFlagID::LocalControl,
            GensetInverterStatusFlagID::ThermalCurrentLimitActive,
            GensetInverterStatusFlagID::Tripped,
        } );

        constexpr V2InverterWarning1Flags V2InverterWarning1FlagIDs(
        {
            V2InverterWarning1FlagID::BasePlateOverTemperature,
            V2InverterWarning1FlagID::CommunicationTimeout,
            V2InverterWarning1FlagID::Derating,
            V2InverterWarning1FlagID::JunctionOverTemperature,
        } );

        constexpr V2InverterWarning2Flags V2InverterWarning2FlagIDs(
        {
            V2InverterWarning2FlagID::LocalPanelCommunicationTimeout,
        } );

    }

    namespace HouseLoad
    {
        constexpr HotelModuleState HotelModuleStates
        {
            HotelModuleState::Tripped,
        };

        constexpr TransformerWarningFlags TransformerWarningFlagIDs(
        {
            TransformerWarningFlagID::FilterOverTemperatureWarning,
            TransformerWarningFlagID::FilterPt100Invalid,
            TransformerWarningFlagID::UWindingOverTemperatureWarning,
            TransformerWarningFlagID::UWindingPt100Invalid,
            TransformerWarningFlagID::VWindingOverTemperatureWarning,
            TransformerWarningFlagID::VWindingPt100Invalid,
            TransformerWarningFlagID::WWindingOverTemperatureWarning,
            TransformerWarningFlagID::WWindingPt100Invalid,
        } );

        constexpr TransformerFaultFlags TransformerFaultFlagIDs(
        {
            TransformerFaultFlagID::FilterOverTemperatureFault,
            TransformerFaultFlagID::UWindingOverTemperatureFault,
            TransformerFaultFlagID::VWindingOverTemperatureFault,
            TransformerFaultFlagID::WWindingOverTemperatureFault,
        } );

    }

    namespace HouseLoadInverter
    {
        constexpr HouseInverterStatusFlags HouseInverterStatusFlagIDs(
        {
            HouseInverterStatusFlagID::LocalControl,
            HouseInverterStatusFlagID::Tripped,
        } );

        constexpr V2HouseLoadInverterFault1Flags V2HouseLoadInverterFault1FlagIDs(
        {
            V2HouseLoadInverterFault1FlagID::ACOverCurrent,
            V2HouseLoadInverterFault1FlagID::DCOverVoltage,
            V2HouseLoadInverterFault1FlagID::DCUnderVoltage,
            V2HouseLoadInverterFault1FlagID::EmergencyStop,
            V2HouseLoadInverterFault1FlagID::FirmwareFault,
            V2HouseLoadInverterFault1FlagID::FuseNotOK,
            V2HouseLoadInverterFault1FlagID::HardwareFault,
            V2HouseLoadInverterFault1FlagID::IGBTFault,
            V2HouseLoadInverterFault1FlagID::OverFrequency,
            V2HouseLoadInverterFault1FlagID::OverTemperature,
            V2HouseLoadInverterFault1FlagID::ShortCircuit,
            V2HouseLoadInverterFault1FlagID::StartTimeout,
            V2HouseLoadInverterFault1FlagID::UnderFrequency,
        } );

        constexpr V2HouseLoadInverterFault2Flags V2HouseLoadInverterFault2FlagIDs(
        {
            V2HouseLoadInverterFault2FlagID::SwitchTouGridControlFailed,
        } );

        constexpr V2InverterWarning1Flags V2InverterWarning1FlagIDs(
        {
            V2InverterWarning1FlagID::BasePlateOverTemperature,
            V2InverterWarning1FlagID::CommunicationTimeout,
            V2InverterWarning1FlagID::Derating,
            V2InverterWarning1FlagID::JunctionOverTemperature,
        } );

        constexpr V2InverterWarning2Flags V2InverterWarning2FlagIDs(
        {
            V2InverterWarning2FlagID::LocalPanelCommunicationTimeout,
        } );

    }

    namespace PropulsionInverter
    {
        constexpr V1InverterWarningFlags V1InverterWarningFlagIDs(
        {
            V1InverterWarningFlagID::InverterCANCommunicationTimeoutWarning,
            V1InverterWarningFlagID::InverterOverTemperatureWarning,
        } );

        constexpr V2InverterWarning1Flags V2InverterWarning1FlagIDs(
        {
            V2InverterWarning1FlagID::BasePlateOverTemperature,
            V2InverterWarning1FlagID::CommunicationTimeout,
            V2InverterWarning1FlagID::JunctionOverTemperature,
        } );

        constexpr InverterFault2Flags InverterFault2FlagIDs(
        {
            InverterFault2FlagID::InverterDCLinkUnderVoltageFault,
            InverterFault2FlagID::InverterEmergencyStop,
            InverterFault2FlagID::InverterIGBTFault,
            InverterFault2FlagID::InverterOverCurrentFaultHW,
            InverterFault2FlagID::InverterOverCurrentFaultSW,
            InverterFault2FlagID::InverterOverFrequencyFault,
            InverterFault2FlagID::InverterOverSpeedFault,
            InverterFault2FlagID::InverterOverTemperatureFault,
            InverterFault2FlagID::InverterOverVoltageFaultHW,
            InverterFault2FlagID::InverterOverVoltageFaultSW,
            InverterFault2FlagID::InverterShortCircuitFault,
            InverterFault2FlagID::InverterSoftwareFault,
        } );

        constexpr V2ElectricMachineInverterFaultFlags V2ElectricMachineInverterFaultFlagIDs(
        {
            V2ElectricMachineInverterFaultFlagID::ACOverCurrent,
            V2ElectricMachineInverterFaultFlagID::DCOverVoltage,
            V2ElectricMachineInverterFaultFlagID::DCUnderVoltage,
            V2ElectricMachineInverterFaultFlagID::EarthFault,
            V2ElectricMachineInverterFaultFlagID::EmergencyStop,
            V2ElectricMachineInverterFaultFlagID::FirmwareFault,
            V2ElectricMachineInverterFaultFlagID::FuseNotOK,
            V2ElectricMachineInverterFaultFlagID::HardwareFault,
            V2ElectricMachineInverterFaultFlagID::OverFrequency,
            V2ElectricMachineInverterFaultFlagID::OverSpeed,
            V2ElectricMachineInverterFaultFlagID::OverTemperature,
            V2ElectricMachineInverterFaultFlagID::PhaseLoss,
            V2ElectricMachineInverterFaultFlagID::ResolverError,
            V2ElectricMachineInverterFaultFlagID::ShortCircuit,
            V2ElectricMachineInverterFaultFlagID::StartTimeout,
        } );

        constexpr PropulsionInverterStatusFlags PropulsionInverterStatusFlagIDs(
        {
            PropulsionInverterStatusFlagID::LocalControl,
            PropulsionInverterStatusFlagID::ThermalCurrentLimitActive,
            PropulsionInverterStatusFlagID::Tripped,
        } );

        constexpr V1ConverterStatusFlags V1ConverterStatusFlagIDs(
        {
            V1ConverterStatusFlagID::LocalControl,
        } );

        constexpr InverterFault1Flags InverterFault1FlagIDs(
        {
            InverterFault1FlagID::InverterStartTimeoutFault,
        } );

        constexpr V2InverterWarning2Flags V2InverterWarning2FlagIDs(
        {
            V2InverterWarning2FlagID::LocalPanelCommunicationTimeout,
        } );

    }

    namespace ShoreChargingSystem
    {
        constexpr ECSWarningWord1Flags ECSWarningWord1FlagIDs(
        {
            ECSWarningWord1FlagID::DiodeOverTemperature,
            ECSWarningWord1FlagID::ECSShoreChargingRedundantPowerSupplyFailure,
        } );

        constexpr IOWarningWord1Flags IOWarningWord1FlagIDs(
        {
            IOWarningWord1FlagID::Diode0CoolingModuleSignalInvalid,
        } );

        constexpr IOWarningWord2Flags IOWarningWord2FlagIDs(
        {
            IOWarningWord2FlagID::Diode1CoolingModuleSignalInvalid,
            IOWarningWord2FlagID::Diode2CoolingModuleSignalInvalid,
            IOWarningWord2FlagID::Diode3CoolingModuleSignalInvalid,
        } );

        constexpr ECSFaultFlags ECSFaultFlagIDs(
        {
            ECSFaultFlagID::DiodeOverTemperature,
        } );

    }

}

void ElectricalSystemErrorControllerData::CheckDanfossErrors()
{
    // BatteryStringGroup:
    {
        BatteryStringGroupCycler cycler;
        do
        {
            const auto* pcomponent = Find( cycler );
            if ( pcomponent == nullptr )
            {
                continue;
            }
            const auto& component = *pcomponent;
            const auto subCode = cycler.ErrorSubCode().Key();
            // Battery Control System
            {
                constexpr EnergyStorageSystemFaultFlags EnergyStorageSystemFaultFlagIDs(
                {
                    EnergyStorageSystemFaultFlagID::BatteryFault,
                } );

                {
                    if ( ContainsAny( component, EnergyStorageSystemFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryControlSystem, subCode );
                    }
                }
            }

            // Battery Converter Voltage Sensor
            {
                {
                    if ( component.VoltageSignalIsInvalid() )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryConverterVoltageSensor, subCode );
                    }
                }
            }

            // Battery Initialisation
            {
                constexpr EnergyStorageSystemFaultFlags EnergyStorageSystemFaultFlagIDs(
                {
                    EnergyStorageSystemFaultFlagID::BatteryGoToOnlineTimeoutFault,
                    EnergyStorageSystemFaultFlagID::BatterySubsystemInitializationFault,
                } );

                {
                    if ( ContainsAny( component, EnergyStorageSystemFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryInitialisation, subCode );
                    }
                }
            }

            // Battery Tripped
            {
                constexpr BatteryStringGroupFaultFlags BatteryStringGroupFaultFlagIDs(
                {
                    BatteryStringGroupFaultFlagID::Tripped,
                } );

                bool isMasked = false;

                // Mask on the related flags we are already checking in this file, excluding the flags we are going to check for this Error:
                constexpr auto MaskingBatteryStringGroupBatteryStringGroupFaultFlagIDs = Checked::BatteryStringGroup::BatteryStringGroupFaultFlagIDs - BatteryStringGroupFaultFlagIDs;
                isMasked = isMasked || ContainsAny( component, MaskingBatteryStringGroupBatteryStringGroupFaultFlagIDs );

                // Mask on the related flags we are already checking in this file:
                constexpr auto MaskingBatteryStringGroupV2DCDCConverterFaultFlagIDs = Checked::BatteryStringGroup::V2DCDCConverterFaultFlagIDs;
                isMasked = isMasked || ContainsAny( component, MaskingBatteryStringGroupV2DCDCConverterFaultFlagIDs );

                // Mask on the related flags we are already checking in this file:
                constexpr auto MaskingBatteryStringGroupV2DCDCConverterStatusFlagIDs = Checked::BatteryStringGroup::V2DCDCConverterStatusFlagIDs;
                isMasked = isMasked || ContainsAny( component, MaskingBatteryStringGroupV2DCDCConverterStatusFlagIDs );


                if ( isMasked )
                {
                    RecordErrorIsMasked( ElectricalSystemErrorID::BatteryTripped, subCode );
                }
                {
                    if ( ContainsAny( component, BatteryStringGroupFaultFlagIDs ) )
                    {
                        RecordPotentiallyMaskedErrorIsActive( ElectricalSystemErrorID::BatteryTripped, subCode );
                    }
                }
            }

            // Battery Unexpected Stop
            {
                constexpr BatteryStringGroupFaultFlags BatteryStringGroupFaultFlagIDs(
                {
                    BatteryStringGroupFaultFlagID::UnexpectedStop,
                } );

                {
                    if ( ContainsAny( component, BatteryStringGroupFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryUnexpectedStop, subCode );
                    }
                }
            }

            // Cooler Fuse
            {
                {
                    if ( component.CoolerFuseIsNotOk() )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::CoolerFuse, subCode );
                    }
                }
            }

            // Battery Voltage High
            {
                constexpr EnergyStorageSystemWarningFlags EnergyStorageSystemWarningFlagIDs(
                {
                    EnergyStorageSystemWarningFlagID::BatteryOverVoltageWarning,
                } );

                {
                    if ( ContainsAny( component, EnergyStorageSystemWarningFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryVoltageHigh, subCode );
                    }
                }
            }

            // Electrical Control System To Battery Control System Comms
            {
                constexpr BatteryStringGroupWarningFlags BatteryStringGroupWarningFlagIDs(
                {
                    BatteryStringGroupWarningFlagID::CommunicationTimeout,
                } );

                {
                    if ( ContainsAny( component, BatteryStringGroupWarningFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ElectricalControlSystemToBatteryControlSystemComms, subCode );
                    }
                }
            }

            // Battery Control Module Tripped
            {
                constexpr V2StoreModuleState V2StoreModuleStates
                {
                    V2StoreModuleState::Tripped,
                };

                bool isMasked = false;

                // Mask on the related flags we are already checking in this file:
                constexpr auto MaskingBatteryStringGroupBatteryStringGroupFaultFlagIDs = Checked::BatteryStringGroup::BatteryStringGroupFaultFlagIDs;
                isMasked = isMasked || ContainsAny( component, MaskingBatteryStringGroupBatteryStringGroupFaultFlagIDs );

                // Mask on the related flags we are already checking in this file:
                constexpr auto MaskingBatteryStringGroupV2DCDCConverterFaultFlagIDs = Checked::BatteryStringGroup::V2DCDCConverterFaultFlagIDs;
                isMasked = isMasked || ContainsAny( component, MaskingBatteryStringGroupV2DCDCConverterFaultFlagIDs );

                // Mask on the related flags we are already checking in this file:
                constexpr auto MaskingBatteryStringGroupV2DCDCConverterStatusFlagIDs = Checked::BatteryStringGroup::V2DCDCConverterStatusFlagIDs;
                isMasked = isMasked || ContainsAny( component, MaskingBatteryStringGroupV2DCDCConverterStatusFlagIDs );


                if ( isMasked )
                {
                    RecordErrorIsMasked( ElectricalSystemErrorID::BatteryControlModuleTripped, subCode );
                }
                {
                    if ( ContainsAny( component, V2StoreModuleStates ) )
                    {
                        RecordPotentiallyMaskedErrorIsActive( ElectricalSystemErrorID::BatteryControlModuleTripped, subCode );
                    }
                }
            }

            // Battery Current High Warning
            {
                constexpr EnergyStorageSystemWarningFlags EnergyStorageSystemWarningFlagIDs(
                {
                    EnergyStorageSystemWarningFlagID::BatteryOverCurrentWarning,
                } );

                {
                    if ( ContainsAny( component, EnergyStorageSystemWarningFlagIDs ) )
                    {
                        RecordPotentiallyMaskedErrorIsActive( ElectricalSystemErrorID::BatteryCurrentHighWarning, subCode );
                    }
                }
            }

            // Battery Emergency Stop Activated
            {
                constexpr BatteryStringGroupFaultFlags BatteryStringGroupFaultFlagIDs(
                {
                    BatteryStringGroupFaultFlagID::EmergencyStop,
                } );

                {
                    if ( ContainsAny( component, BatteryStringGroupFaultFlagIDs ) )
                    {
                        RecordPotentiallyMaskedErrorIsActive( ElectricalSystemErrorID::BatteryEmergencyStopActivated, subCode );
                    }
                }
            }

            // Battery Temperature High Warning
            {
                constexpr EnergyStorageSystemWarningFlags EnergyStorageSystemWarningFlagIDs(
                {
                    EnergyStorageSystemWarningFlagID::BatteryTemperatureWarning,
                } );

                {
                    if ( ContainsAny( component, EnergyStorageSystemWarningFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryTemperatureHighWarning, subCode );
                    }
                }
            }

        } while ( cycler.Next() );

        // Not supported for Danfoss:
        // - Battery Cooling
        // - Battery Voltage Low Warning
        // - Battery Cell Temperature High
        // - Battery Cell Temperature Critically High
        // - Battery Cell Temperature Low
        // - Battery Cell Voltage High Warning
        // - Battery Cell Voltage High
        // - Battery Cell Voltage Low Warning
        // - Battery Cell Voltage Low
        // - Battery Charge Current Deviation
        // - Battery Contactor Fault
        // - Battery Current Deviation
        // - Battery Current High
        // - Battery Extractor Fan Failure
        // - Battery Fault
        // - Battery Ground Fault
        // - Battery HV Cabinet Door Open
        // - Battery HVIL HV Main Cabinet
        // - Battery HVIL String Connector
        // - Battery Interlocked
        // - Battery Internal Comms Lost
        // - Battery IO Unit Modbus Comms Lost
        // - Battery Local Control Activated
        // - Battery Low Temperature Charge Current High
        // - Battery Maintenance Charge Warning
        // - Battery Missing String Current Sensor
        // - Battery No Drive Ready Feedback
        // - Battery Protection Charge Overcurrent
        // - Battery Protection Discharge Overcurrent
        // - Battery Protection HVIL
        // - Battery Protection No Comms
        // - Battery Protection Overheat
        // - Battery Protection Overvoltage
        // - Battery Protection Undervoltage
        // - Battery Safety Shutdown
        // - Battery Service Switch Activated
        // - Battery Space Ambient Temperature High
        // - Battery Space CO2 High
        // - Battery Space Door Open
        // - Battery Space Fire Detected
        // - Battery Space Fire Detection
        // - Battery Space Gas Detected (String Group)
        // - Battery Space Gas Detection
        // - Battery Temperature High
        // - Battery Temperature Low
        // - Battery Voltage Low
        // - Battery Controller Redundancy Lost
    }

    // BatteryConverter:
    {
        BatteryStringGroupCycler cycler;
        do
        {
            const auto* pcomponent = Find( cycler );
            if ( pcomponent == nullptr )
            {
                continue;
            }
            const auto& component = *pcomponent;
            const auto subCode = cycler.ErrorSubCode().Key();
            // Battery Converter Comms
            {
                constexpr EnergyStorageSystemWarningFlags EnergyStorageSystemWarningFlagIDs(
                {
                    EnergyStorageSystemWarningFlagID::BatteryConverterCANCommunicationTimeoutWarning,
                } );

                constexpr V2DCDCConverterWarningFlags V2DCDCConverterWarningFlagIDs(
                {
                    V2DCDCConverterWarningFlagID::CommunicationTimeout,
                } );

                {
                    bool isPresent = false;

                    isPresent = isPresent || ContainsAny( component, EnergyStorageSystemWarningFlagIDs );
                    isPresent = isPresent || ContainsAny( component, V2DCDCConverterWarningFlagIDs );

                    if ( isPresent )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryConverterComms, subCode );
                    }
                }
            }

            // Battery Converter Cooling
            {
                {
                    if ( component.CoolingIsNotOk() )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryConverterCooling, subCode );
                    }
                }
            }

            // Battery Converter Current High
            {
                constexpr V1ConverterFaultFlags V1ConverterFaultFlagIDs(
                {
                    V1ConverterFaultFlagID::ConverterOverCurrentFaultHW,
                    V1ConverterFaultFlagID::ConverterOverCurrentFaultSW,
                } );

                constexpr V2DCDCConverterFaultFlags V2DCDCConverterFaultFlagIDs(
                {
                    V2DCDCConverterFaultFlagID::ACOvercurrent,
                } );

                {
                    bool isPresent = false;

                    isPresent = isPresent || ContainsAny( component, V1ConverterFaultFlagIDs );
                    isPresent = isPresent || ContainsAny( component, V2DCDCConverterFaultFlagIDs );

                    if ( isPresent )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryConverterCurrentHigh, subCode );
                    }
                }
            }

            // Battery Converter Emergency Stop
            {
                constexpr V1ConverterFaultFlags V1ConverterFaultFlagIDs(
                {
                    V1ConverterFaultFlagID::ConverterEmergencyStop,
                } );

                constexpr V2DCDCConverterFaultFlags V2DCDCConverterFaultFlagIDs(
                {
                    V2DCDCConverterFaultFlagID::EmergencyStop,
                } );

                {
                    bool isPresent = false;

                    isPresent = isPresent || ContainsAny( component, V1ConverterFaultFlagIDs );
                    isPresent = isPresent || ContainsAny( component, V2DCDCConverterFaultFlagIDs );

                    if ( isPresent )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryConverterEmergencyStop, subCode );
                    }
                }
            }

            // Battery Converter IGBT
            {
                constexpr V1ConverterFaultFlags V1ConverterFaultFlagIDs(
                {
                    V1ConverterFaultFlagID::ConverterIGBTFault,
                } );

                {
                    if ( ContainsAny( component, V1ConverterFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryConverterIGBT, subCode );
                    }
                }
            }

            // Battery Converter Short Circuit
            {
                constexpr V1ConverterFaultFlags V1ConverterFaultFlagIDs(
                {
                    V1ConverterFaultFlagID::ConverterShortCircuitFault,
                } );

                constexpr V2DCDCConverterFaultFlags V2DCDCConverterFaultFlagIDs(
                {
                    V2DCDCConverterFaultFlagID::ShortCircuit,
                } );

                {
                    bool isPresent = false;

                    isPresent = isPresent || ContainsAny( component, V1ConverterFaultFlagIDs );
                    isPresent = isPresent || ContainsAny( component, V2DCDCConverterFaultFlagIDs );

                    if ( isPresent )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryConverterShortCircuit, subCode );
                    }
                }
            }

            // Battery Converter Software
            {
                constexpr V1ConverterFaultFlags V1ConverterFaultFlagIDs(
                {
                    V1ConverterFaultFlagID::ConverterSoftwareFault,
                } );

                constexpr V2DCDCConverterFaultFlags V2DCDCConverterFaultFlagIDs(
                {
                    V2DCDCConverterFaultFlagID::FirmwareFault,
                } );

                {
                    bool isPresent = false;

                    isPresent = isPresent || ContainsAny( component, V1ConverterFaultFlagIDs );
                    isPresent = isPresent || ContainsAny( component, V2DCDCConverterFaultFlagIDs );

                    if ( isPresent )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryConverterSoftware, subCode );
                    }
                }
            }

            // Battery Converter Temperature High
            {
                constexpr V1ConverterFaultFlags V1ConverterFaultFlagIDs(
                {
                    V1ConverterFaultFlagID::ConverterOverTemperatureFault,
                } );

                constexpr V2DCDCConverterFaultFlags V2DCDCConverterFaultFlagIDs(
                {
                    V2DCDCConverterFaultFlagID::OverTemperature,
                } );

                {
                    bool isPresent = false;

                    isPresent = isPresent || ContainsAny( component, V1ConverterFaultFlagIDs );
                    isPresent = isPresent || ContainsAny( component, V2DCDCConverterFaultFlagIDs );

                    if ( isPresent )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryConverterTemperatureHigh, subCode );
                    }
                }
            }

            // Battery Converter Temperature High Warning
            {
                constexpr EnergyStorageSystemWarningFlags EnergyStorageSystemWarningFlagIDs(
                {
                    EnergyStorageSystemWarningFlagID::BatteryConverterOverTemperatureWarning,
                } );

                {
                    if ( ContainsAny( component, EnergyStorageSystemWarningFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryConverterTemperatureHighWarning, subCode );
                    }
                }
            }

            // Battery Converter Voltage High
            {
                constexpr V1ConverterFaultFlags V1ConverterFaultFlagIDs(
                {
                    V1ConverterFaultFlagID::ConverterOverVoltageFaultHW,
                    V1ConverterFaultFlagID::ConverterOverVoltageFaultSW,
                } );

                constexpr V2DCDCConverterFaultFlags V2DCDCConverterFaultFlagIDs(
                {
                    V2DCDCConverterFaultFlagID::DCOvervoltage,
                } );

                {
                    bool isPresent = false;

                    isPresent = isPresent || ContainsAny( component, V1ConverterFaultFlagIDs );
                    isPresent = isPresent || ContainsAny( component, V2DCDCConverterFaultFlagIDs );

                    if ( isPresent )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryConverterVoltageHigh, subCode );
                    }
                }
            }

            // Battery Filter Coil Pack Temperature High
            {
                constexpr V1ConverterFaultFlags V1ConverterFaultFlagIDs(
                {
                    V1ConverterFaultFlagID::FilterCoilPackOverTemperatureFault,
                } );

                {
                    if ( ContainsAny( component, V1ConverterFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryFilterCoilPackTemperatureHigh, subCode );
                    }
                }
            }

            // Battery Filter Coil Pack Temperature High Warning
            {
                constexpr EnergyStorageSystemWarningFlags EnergyStorageSystemWarningFlagIDs(
                {
                    EnergyStorageSystemWarningFlagID::BatteryFilterCoilPackOverTemperatureWarning,
                } );

                {
                    if ( ContainsAny( component, EnergyStorageSystemWarningFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryFilterCoilPackTemperatureHighWarning, subCode );
                    }
                }
            }

            // Battery Converter Fuse
            {
                constexpr V2DCDCConverterFaultFlags V2DCDCConverterFaultFlagIDs(
                {
                    V2DCDCConverterFaultFlagID::FuseNotOK,
                } );

                {
                    bool isPresent = false;

                    isPresent = isPresent || ContainsAny( component, V2DCDCConverterFaultFlagIDs );
                    isPresent = isPresent || component.V1ConverterFuseIsNotOk();

                    if ( isPresent )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryConverterFuse, subCode );
                    }
                }
            }

            // Battery Converter Tripped
            {
                constexpr V2DCDCConverterStatusFlags V2DCDCConverterStatusFlagIDs(
                {
                    V2DCDCConverterStatusFlagID::Tripped,
                } );

                constexpr V2DCDCConverterFaultFlags V2DCDCConverterFaultFlagIDs(
                {
                    V2DCDCConverterFaultFlagID::Tripped,
                } );

                bool isMasked = false;

                // Mask on the related flags we are already checking in this file, excluding the flags we are going to check for this Error:
                constexpr auto MaskingBatteryStringGroupV2DCDCConverterFaultFlagIDs = Checked::BatteryStringGroup::V2DCDCConverterFaultFlagIDs - V2DCDCConverterFaultFlagIDs;
                isMasked = isMasked || ContainsAny( component, MaskingBatteryStringGroupV2DCDCConverterFaultFlagIDs );


                if ( isMasked )
                {
                    RecordErrorIsMasked( ElectricalSystemErrorID::BatteryConverterTripped, subCode );
                }
                {
                    bool isPresent = false;

                    isPresent = isPresent || ContainsAny( component, V2DCDCConverterStatusFlagIDs );
                    isPresent = isPresent || ContainsAny( component, V2DCDCConverterFaultFlagIDs );

                    if ( isPresent )
                    {
                        RecordPotentiallyMaskedErrorIsActive( ElectricalSystemErrorID::BatteryConverterTripped, subCode );
                    }
                }
            }

            // Battery Converter DC-Link Voltage Low
            {
                constexpr V2DCDCConverterFaultFlags V2DCDCConverterFaultFlagIDs(
                {
                    V2DCDCConverterFaultFlagID::DCUndervoltage,
                } );

                {
                    if ( ContainsAny( component, V2DCDCConverterFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryConverterDCLinkVoltageLow, subCode );
                    }
                }
            }

            // Battery Converter Hardware
            {
                constexpr V2DCDCConverterFaultFlags V2DCDCConverterFaultFlagIDs(
                {
                    V2DCDCConverterFaultFlagID::HardwareFault,
                } );

                {
                    if ( ContainsAny( component, V2DCDCConverterFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryConverterHardware, subCode );
                    }
                }
            }

            // Battery Converter Unexpected Stop
            {
                constexpr V2DCDCConverterFaultFlags V2DCDCConverterFaultFlagIDs(
                {
                    V2DCDCConverterFaultFlagID::ConverterUnexpectedStop,
                } );

                {
                    if ( ContainsAny( component, V2DCDCConverterFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryConverterUnexpectedStop, subCode );
                    }
                }
            }

            // Battery Converter U Winding Temperature High
            {
                constexpr V2DCDCConverterFaultFlags V2DCDCConverterFaultFlagIDs(
                {
                    V2DCDCConverterFaultFlagID::InductorUTemperatureFault,
                } );

                {
                    if ( ContainsAny( component, V2DCDCConverterFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryConverterUWindingTemperatureHigh, subCode );
                    }
                }
            }

            // Battery Converter V Winding Temperature High
            {
                constexpr V2DCDCConverterFaultFlags V2DCDCConverterFaultFlagIDs(
                {
                    V2DCDCConverterFaultFlagID::InductorVTemperatureFault,
                } );

                {
                    if ( ContainsAny( component, V2DCDCConverterFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryConverterVWindingTemperatureHigh, subCode );
                    }
                }
            }

            // Battery Converter W Winding Temperature High
            {
                constexpr V2DCDCConverterFaultFlags V2DCDCConverterFaultFlagIDs(
                {
                    V2DCDCConverterFaultFlagID::InductorWTemperatureFault,
                } );

                {
                    if ( ContainsAny( component, V2DCDCConverterFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryConverterWWindingTemperatureHigh, subCode );
                    }
                }
            }

            // Battery Converter Baseplate Temperature High Warning
            {
                constexpr V2DCDCConverterWarningFlags V2DCDCConverterWarningFlagIDs(
                {
                    V2DCDCConverterWarningFlagID::BaseplateTemperatureWarning,
                } );

                {
                    if ( ContainsAny( component, V2DCDCConverterWarningFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryConverterBaseplateTemperatureHighWarning, subCode );
                    }
                }
            }

            // Battery Converter Junction Temperature High Warning
            {
                constexpr V2DCDCConverterWarningFlags V2DCDCConverterWarningFlagIDs(
                {
                    V2DCDCConverterWarningFlagID::JunctionTemperatureWarning,
                } );

                {
                    if ( ContainsAny( component, V2DCDCConverterWarningFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryConverterJunctionTemperatureHighWarning, subCode );
                    }
                }
            }

            // Battery Converter U Winding Temperature High Warning
            {
                constexpr V2DCDCConverterWarningFlags V2DCDCConverterWarningFlagIDs(
                {
                    V2DCDCConverterWarningFlagID::InductorUOverTemperature,
                } );

                {
                    if ( ContainsAny( component, V2DCDCConverterWarningFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryConverterUWindingTemperatureHighWarning, subCode );
                    }
                }
            }

            // Battery Converter V Winding Temperature High Warning
            {
                constexpr V2DCDCConverterWarningFlags V2DCDCConverterWarningFlagIDs(
                {
                    V2DCDCConverterWarningFlagID::InductorVOverTemperature,
                } );

                {
                    if ( ContainsAny( component, V2DCDCConverterWarningFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryConverterVWindingTemperatureHighWarning, subCode );
                    }
                }
            }

            // Battery Converter W Winding Temperature High Warning
            {
                constexpr V2DCDCConverterWarningFlags V2DCDCConverterWarningFlagIDs(
                {
                    V2DCDCConverterWarningFlagID::InductorWOverTemperature,
                } );

                {
                    if ( ContainsAny( component, V2DCDCConverterWarningFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryConverterWWindingTemperatureHighWarning, subCode );
                    }
                }
            }

            // Battery Converter U Winding Temperature Sensor
            {
                constexpr V2DCDCConverterWarningFlags V2DCDCConverterWarningFlagIDs(
                {
                    V2DCDCConverterWarningFlagID::InductorUPt100Invalid,
                } );

                {
                    if ( ContainsAny( component, V2DCDCConverterWarningFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryConverterUWindingTemperatureSensor, subCode );
                    }
                }
            }

            // Battery Converter V Winding Temperature Sensor
            {
                constexpr V2DCDCConverterWarningFlags V2DCDCConverterWarningFlagIDs(
                {
                    V2DCDCConverterWarningFlagID::InductorVPt100Invalid,
                } );

                {
                    if ( ContainsAny( component, V2DCDCConverterWarningFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryConverterVWindingTemperatureSensor, subCode );
                    }
                }
            }

            // Battery Converter W Winding Temperature Sensor
            {
                constexpr V2DCDCConverterWarningFlags V2DCDCConverterWarningFlagIDs(
                {
                    V2DCDCConverterWarningFlagID::InductorWPt100Invalid,
                } );

                {
                    if ( ContainsAny( component, V2DCDCConverterWarningFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryConverterWWindingTemperatureSensor, subCode );
                    }
                }
            }

        } while ( cycler.Next() );

        // Not supported for Danfoss:
        // - Battery Converter Fault
        // - Battery Converter Local Control
    }

    // DCLink:
    {
        ElectricalSystemCycler cycler;
        do
        {
            const auto* pcomponent = Find( cycler );
            if ( pcomponent == nullptr )
            {
                continue;
            }
            const auto& component = *pcomponent;
            const auto subCode = cycler.ErrorSubCode().Key();
            // DC-Link 24V Supply Redundancy
            {
                constexpr VesselWarningsFlags VesselWarningsFlagIDs(
                {
                    VesselWarningsFlagID::DCLink24VSupplyRedundancyFailure,
                } );

                constexpr ECSWarningWord1Flags ECSWarningWord1FlagIDs(
                {
                    ECSWarningWord1FlagID::DCLinkRedundantPowerSupplyFailure,
                } );

                {
                    bool isPresent = false;

                    isPresent = isPresent || ContainsAny( component, VesselWarningsFlagIDs );
                    isPresent = isPresent || ContainsAny( component, ECSWarningWord1FlagIDs );

                    if ( isPresent )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::DCLink24VSupplyRedundancy, subCode );
                    }
                }
            }

            // DC-Link Capacitor Overpressure
            {
                constexpr VesselWarningsFlags VesselWarningsFlagIDs(
                {
                    VesselWarningsFlagID::DCLinkCapacitorOverPressureAlarm,
                } );

                constexpr ECSWarningWord1Flags ECSWarningWord1FlagIDs(
                {
                    ECSWarningWord1FlagID::DCLinkCapacitorPressureAlarm,
                } );

                {
                    bool isPresent = false;

                    isPresent = isPresent || ContainsAny( component, VesselWarningsFlagIDs );
                    isPresent = isPresent || ContainsAny( component, ECSWarningWord1FlagIDs );

                    if ( isPresent )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::DCLinkCapacitorOverpressure, subCode );
                    }
                }
            }

            // DC-Link Insulation
            {
                constexpr VesselWarningsFlags VesselWarningsFlagIDs(
                {
                    VesselWarningsFlagID::DCLinkInsulationAlarm,
                } );

                constexpr ECSWarningWord1Flags ECSWarningWord1FlagIDs(
                {
                    ECSWarningWord1FlagID::DCLinkInsulationMonitorAlarm,
                } );

                {
                    bool isPresent = false;

                    isPresent = isPresent || ContainsAny( component, VesselWarningsFlagIDs );
                    isPresent = isPresent || ContainsAny( component, ECSWarningWord1FlagIDs );

                    if ( isPresent )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::DCLinkInsulation, subCode );
                    }
                }
            }

            // DC-Link Temperature High Warning
            {
                constexpr ECSWarningWord1Flags ECSWarningWord1FlagIDs(
                {
                    ECSWarningWord1FlagID::DCLinkTemperatureHigh,
                } );

                {
                    if ( ContainsAny( component, ECSWarningWord1FlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::DCLinkTemperatureHighWarning, subCode );
                    }
                }
            }

            // DC-Link Temperature High
            {
                constexpr ECSWarningWord1Flags ECSWarningWord1FlagIDs(
                {
                    ECSWarningWord1FlagID::DCLinkTemperatureHighHigh,
                } );

                {
                    if ( ContainsAny( component, ECSWarningWord1FlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::DCLinkTemperatureHigh, subCode );
                    }
                }
            }

            // DC-Link Voltage Measurement
            {
                constexpr VesselWarningsFlags VesselWarningsFlagIDs(
                {
                    VesselWarningsFlagID::ECSDCVoltageMeasurementInvalid,
                } );

                {
                    if ( ContainsAny( component, VesselWarningsFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::DCLinkVoltageMeasurement, subCode );
                    }
                }
            }

            // DC-Link Voltage Sensor
            {
                constexpr IOWarningWord1Flags IOWarningWord1FlagIDs(
                {
                    IOWarningWord1FlagID::BusBarVoltageSignalInvalid,
                } );

                {
                    if ( ContainsAny( component, IOWarningWord1FlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::DCLinkVoltageSensor, subCode );
                    }
                }
            }

        } while ( cycler.Next() );

        // Not supported for Danfoss:
        // - DC-Link Failed To Go Offline
        // - DC-Link Fault
        // - DC-Link Insulation Monitor Disabled Unexpectedly
        // - DC-Link Voltage High
        // - DC-Link Voltage High Warning
        // - DC-Link Voltage Low
        // - DC-Link Voltage Low Warning
    }

    // ElectricPropulsion:
    {
        ElectricPropulsionLineCycler cycler;
        do
        {
            const auto* pcomponent = Find( cycler );
            if ( pcomponent == nullptr )
            {
                continue;
            }
            const auto& component = *pcomponent;
            const auto subCode = cycler.ErrorSubCode().Key();
            // AC Isolators Open
            {
                constexpr VesselRequirementsFlags VesselRequirementsFlagIDs(
                {
                    VesselRequirementsFlagID::ACIsolatorsOpen,
                } );

                {
                    if ( ContainsAny( component, VesselRequirementsFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ACIsolatorsOpen, subCode );
                    }
                }
            }

            // Electric Machine D-Bearing Temperature Sensor
            {
                {
                    if ( component.DBearingTemperatureIsInvalid() )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ElectricMachineDBearingTemperatureSensor, subCode );
                    }
                }
            }

            // Electric Machine D-End Temperature
            {
                constexpr InverterFault1Flags InverterFault1FlagIDs(
                {
                    InverterFault1FlagID::MotorDEndBearingOverTemperatureFault,
                } );

                constexpr MotorFaultFlags MotorFaultFlagIDs(
                {
                    MotorFaultFlagID::DEndBearingOverTemperatureFault,
                } );

                {
                    bool isPresent = false;

                    isPresent = isPresent || ContainsAny( component, InverterFault1FlagIDs );
                    isPresent = isPresent || ContainsAny( component, MotorFaultFlagIDs );

                    if ( isPresent )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ElectricMachineDEndTemperature, subCode );
                    }
                }
            }

            // Electric Machine D-End Temperature Warning
            {
                constexpr V1InverterWarningFlags V1InverterWarningFlagIDs(
                {
                    V1InverterWarningFlagID::MotorDEndBearingOverTemperatureWarning,
                } );

                constexpr MotorWarningFlags MotorWarningFlagIDs(
                {
                    MotorWarningFlagID::DEndBearingOverTemperatureWarning,
                } );

                {
                    bool isPresent = false;

                    isPresent = isPresent || ContainsAny( component, V1InverterWarningFlagIDs );
                    isPresent = isPresent || ContainsAny( component, MotorWarningFlagIDs );

                    if ( isPresent )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ElectricMachineDEndTemperatureWarning, subCode );
                    }
                }
            }

            // Electric Machine Initialisation
            {
                constexpr InverterFault1Flags InverterFault1FlagIDs(
                {
                    InverterFault1FlagID::SubSystemGoToOnlineTimeoutFault,
                    InverterFault1FlagID::SubSystemInitializationFault,
                } );

                {
                    if ( ContainsAny( component, InverterFault1FlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ElectricMachineInitialisation, subCode );
                    }
                }
            }

            // Electric Machine N-Bearing Temperature Sensor
            {
                {
                    if ( component.NBearingTemperatureIsInvalid() )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ElectricMachineNBearingTemperatureSensor, subCode );
                    }
                }
            }

            // Electric Machine N-End Temperature
            {
                constexpr InverterFault1Flags InverterFault1FlagIDs(
                {
                    InverterFault1FlagID::MotorNEndBearingOverTemperatureFault,
                } );

                constexpr MotorFaultFlags MotorFaultFlagIDs(
                {
                    MotorFaultFlagID::NEndBearingOverTemperatureFault,
                } );

                {
                    bool isPresent = false;

                    isPresent = isPresent || ContainsAny( component, InverterFault1FlagIDs );
                    isPresent = isPresent || ContainsAny( component, MotorFaultFlagIDs );

                    if ( isPresent )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ElectricMachineNEndTemperature, subCode );
                    }
                }
            }

            // Electric Machine N-End Temperature Warning
            {
                constexpr V1InverterWarningFlags V1InverterWarningFlagIDs(
                {
                    V1InverterWarningFlagID::MotorNEndBearingOverTemperatureWarning,
                } );

                constexpr MotorWarningFlags MotorWarningFlagIDs(
                {
                    MotorWarningFlagID::NEndBearingOverTemperatureWarning,
                } );

                {
                    bool isPresent = false;

                    isPresent = isPresent || ContainsAny( component, V1InverterWarningFlagIDs );
                    isPresent = isPresent || ContainsAny( component, MotorWarningFlagIDs );

                    if ( isPresent )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ElectricMachineNEndTemperatureWarning, subCode );
                    }
                }
            }

            // Electric Machine Winding Temperature
            {
                constexpr InverterFault2Flags InverterFault2FlagIDs(
                {
                    InverterFault2FlagID::MotorWindingOverTemperatureFault,
                } );

                {
                    if ( ContainsAny( component, InverterFault2FlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ElectricMachineWindingTemperature, subCode );
                    }
                }
            }

            // Electric Machine Winding Temperature Warning
            {
                constexpr V1InverterWarningFlags V1InverterWarningFlagIDs(
                {
                    V1InverterWarningFlagID::MotorWindingOverTemperatureWarning,
                } );

                {
                    if ( ContainsAny( component, V1InverterWarningFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ElectricMachineWindingTemperatureWarning, subCode );
                    }
                }
            }

            // Electric Propulsion Cooling
            {
                {
                    if ( component.CoolingIsNotOk() )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ElectricPropulsionCooling, subCode );
                    }
                }
            }

            // Electric Machine U Winding Temperature Warning
            {
                constexpr MotorWarningFlags MotorWarningFlagIDs(
                {
                    MotorWarningFlagID::UWindingOverTemperatureWarning,
                } );

                {
                    if ( ContainsAny( component, MotorWarningFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ElectricMachineUWindingTemperatureWarning, subCode );
                    }
                }
            }

            // Electric Machine V Winding Temperature Warning
            {
                constexpr MotorWarningFlags MotorWarningFlagIDs(
                {
                    MotorWarningFlagID::VWindingOverTemperatureWarning,
                } );

                {
                    if ( ContainsAny( component, MotorWarningFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ElectricMachineVWindingTemperatureWarning, subCode );
                    }
                }
            }

            // Electric Machine W Winding Temperature Warning
            {
                constexpr MotorWarningFlags MotorWarningFlagIDs(
                {
                    MotorWarningFlagID::WWindingOverTemperatureWarning,
                } );

                {
                    if ( ContainsAny( component, MotorWarningFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ElectricMachineWWindingTemperatureWarning, subCode );
                    }
                }
            }

            // Electric Machine U Winding Temperature
            {
                constexpr MotorFaultFlags MotorFaultFlagIDs(
                {
                    MotorFaultFlagID::UWindingOverTemperatureFault,
                } );

                {
                    if ( ContainsAny( component, MotorFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ElectricMachineUWindingTemperature, subCode );
                    }
                }
            }

            // Electric Machine V Winding Temperature
            {
                constexpr MotorFaultFlags MotorFaultFlagIDs(
                {
                    MotorFaultFlagID::VWindingOverTemperatureFault,
                } );

                {
                    if ( ContainsAny( component, MotorFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ElectricMachineVWindingTemperature, subCode );
                    }
                }
            }

            // Electric Machine W Winding Temperature
            {
                constexpr MotorFaultFlags MotorFaultFlagIDs(
                {
                    MotorFaultFlagID::WWindingOverTemperatureFault,
                } );

                {
                    if ( ContainsAny( component, MotorFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ElectricMachineWWindingTemperature, subCode );
                    }
                }
            }

            // Electric Machine U Winding Temperature Sensor
            {
                constexpr MotorWarningFlags MotorWarningFlagIDs(
                {
                    MotorWarningFlagID::UWindingPt100Invalid,
                } );

                {
                    if ( ContainsAny( component, MotorWarningFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ElectricMachineUWindingTemperatureSensor, subCode );
                    }
                }
            }

            // Electric Machine V Winding Temperature Sensor
            {
                constexpr MotorWarningFlags MotorWarningFlagIDs(
                {
                    MotorWarningFlagID::VWindingPt100Invalid,
                } );

                {
                    if ( ContainsAny( component, MotorWarningFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ElectricMachineVWindingTemperatureSensor, subCode );
                    }
                }
            }

            // Electric Machine W Winding Temperature Sensor
            {
                constexpr MotorWarningFlags MotorWarningFlagIDs(
                {
                    MotorWarningFlagID::WWindingPt100Invalid,
                } );

                {
                    if ( ContainsAny( component, MotorWarningFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ElectricMachineWWindingTemperatureSensor, subCode );
                    }
                }
            }

            // Propulsion Inverter 24V Supply Redundancy
            {
                {
                    if ( component.RedundantPowerSupplyFailure() )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::PropulsionInverter24VSupplyRedundancy, subCode );
                    }
                }
            }

            // Propulsion Inverter Emergency Stop Input
            {
                {
                    if ( component.EmergencyStopInputFailure() )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::PropulsionInverterEmergencyStopInput, subCode );
                    }
                }
            }

            // Propulsion Control Module Tripped
            {
                constexpr PropulsionModuleState PropulsionModuleStates
                {
                    PropulsionModuleState::Tripped,
                };

                bool isMasked = false;

                // Mask on the related flags we are already checking in this file:
                constexpr auto MaskingPropulsionInverterPropulsionInverterStatusFlagIDs = Checked::PropulsionInverter::PropulsionInverterStatusFlagIDs;
                isMasked = isMasked || ContainsAny( component, MaskingPropulsionInverterPropulsionInverterStatusFlagIDs );

                // Mask on the related flags we are already checking in this file:
                constexpr auto MaskingPropulsionInverterV2ElectricMachineInverterFaultFlagIDs = Checked::PropulsionInverter::V2ElectricMachineInverterFaultFlagIDs;
                isMasked = isMasked || ContainsAny( component, MaskingPropulsionInverterV2ElectricMachineInverterFaultFlagIDs );

                // Mask on the related flags we are already checking in this file:
                constexpr auto MaskingElectricPropulsionLineMotorFaultFlagIDs = Checked::ElectricPropulsionLine::MotorFaultFlagIDs;
                isMasked = isMasked || ContainsAny( component, MaskingElectricPropulsionLineMotorFaultFlagIDs );


                if ( isMasked )
                {
                    RecordErrorIsMasked( ElectricalSystemErrorID::PropulsionControlModuleTripped, subCode );
                }
                {
                    if ( ContainsAny( component, PropulsionModuleStates ) )
                    {
                        RecordPotentiallyMaskedErrorIsActive( ElectricalSystemErrorID::PropulsionControlModuleTripped, subCode );
                    }
                }
            }

        } while ( cycler.Next() );

        // Not supported for Danfoss:
        // - Electric Machine Fault
        // - Electric Machine Temperature High
        // - Electric Machine Temperature High Warning
    }

    // ElectricControlSystem:
    {
        ElectricalControlSystemCycler cycler;
        do
        {
            const auto* pcomponent = Find( cycler );
            if ( pcomponent == nullptr )
            {
                continue;
            }
            const auto& component = *pcomponent;
            const auto subCode = cycler.ErrorSubCode().Key();
            // Battery Converter 24V Supply Redundancy
            {
                constexpr VesselWarningsFlags VesselWarningsFlagIDs(
                {
                    VesselWarningsFlagID::BatteryConverter24VSupplyRedundancyFailure,
                } );

                constexpr ECSWarningWord1Flags ECSWarningWord1FlagIDs(
                {
                    ECSWarningWord1FlagID::BatteryConverterGroup0RedundantPowerSupplyFailure,
                    ECSWarningWord1FlagID::BatteryConverterGroup1RedundantPowerSupplyFailure,
                } );

                {
                    bool isPresent = false;

                    isPresent = isPresent || ContainsAny( component, VesselWarningsFlagIDs );
                    isPresent = isPresent || ContainsAny( component, ECSWarningWord1FlagIDs );

                    if ( isPresent )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryConverter24VSupplyRedundancy, subCode );
                    }
                }
            }

            // Battery Space Gas Detected (ECS)
            {
                constexpr ECSFaultFlags ECSFaultFlagIDs(
                {
                    ECSFaultFlagID::BatterySpaceGasDetected,
                } );

                {
                    if ( ContainsAny( component, ECSFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatterySpaceGasDetectedECS, subCode );
                    }
                }
            }

            // Electrical Control System 24V Supply Redundancy
            {
                constexpr VesselWarningsFlags VesselWarningsFlagIDs(
                {
                    VesselWarningsFlagID::ECS24VSupplyRedundancyFailure,
                } );

                constexpr ECSWarningWord1Flags ECSWarningWord1FlagIDs(
                {
                    ECSWarningWord1FlagID::ECSRedundantPowerSupplyFailure,
                } );

                {
                    bool isPresent = false;

                    isPresent = isPresent || ContainsAny( component, VesselWarningsFlagIDs );
                    isPresent = isPresent || ContainsAny( component, ECSWarningWord1FlagIDs );

                    if ( isPresent )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ElectricalControlSystem24VSupplyRedundancy, subCode );
                    }
                }
            }

            // Electrical Control System Battery Comms
            {
                constexpr EnergyStorageSystemWarningFlags EnergyStorageSystemWarningFlagIDs(
                {
                    EnergyStorageSystemWarningFlagID::BatteryCommunicationTimeoutWarning,
                } );

                {
                    if ( ContainsAny( component, EnergyStorageSystemWarningFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ElectricalControlSystemBatteryComms, subCode );
                    }
                }
            }

            // Battery Control System Comms Redundancy
            {
                constexpr ECSWarningWord1Flags ECSWarningWord1FlagIDs(
                {
                    ECSWarningWord1FlagID::ECSEthernetRingFailure,
                } );

                {
                    if ( ContainsAny( component, ECSWarningWord1FlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryControlSystemCommsRedundancy, subCode );
                    }
                }
            }

            // Electrical Control System 24V Supply
            {
                constexpr ECSWarningWord1Flags ECSWarningWord1FlagIDs(
                {
                    ECSWarningWord1FlagID::ECS24VBreakerTripped,
                } );

                {
                    if ( ContainsAny( component, ECSWarningWord1FlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ElectricalControlSystem24VSupply, subCode );
                    }
                }
            }

            // Electrical Control System IO Terminal
            {
                constexpr IOWarningWord1Flags IOWarningWord1FlagIDs(
                {
                    IOWarningWord1FlagID::IOTerminalError,
                } );

                {
                    if ( ContainsAny( component, IOWarningWord1FlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ElectricalControlSystemIOTerminal, subCode );
                    }
                }
            }

        } while ( cycler.Next() );

        // Not supported for Danfoss:
        // - Electrical Control System Fault
    }

    // PropulsionInverter:
    {
        PropulsionInverterCycler cycler;
        do
        {
            const auto* pcomponent = Find( cycler );
            if ( pcomponent == nullptr )
            {
                continue;
            }
            const auto& component = *pcomponent;
            const auto subCode = cycler.ErrorSubCode().Key();
            // Propulsion Inverter Comms
            {
                constexpr V1InverterWarningFlags V1InverterWarningFlagIDs(
                {
                    V1InverterWarningFlagID::InverterCANCommunicationTimeoutWarning,
                } );

                constexpr V2InverterWarning1Flags V2InverterWarning1FlagIDs(
                {
                    V2InverterWarning1FlagID::CommunicationTimeout,
                } );

                {
                    bool isPresent = false;

                    isPresent = isPresent || ContainsAny( component, V1InverterWarningFlagIDs );
                    isPresent = isPresent || ContainsAny( component, V2InverterWarning1FlagIDs );

                    if ( isPresent )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::PropulsionInverterComms, subCode );
                    }
                }
            }

            // Propulsion Inverter Current High
            {
                constexpr InverterFault2Flags InverterFault2FlagIDs(
                {
                    InverterFault2FlagID::InverterOverCurrentFaultHW,
                    InverterFault2FlagID::InverterOverCurrentFaultSW,
                } );

                constexpr V2ElectricMachineInverterFaultFlags V2ElectricMachineInverterFaultFlagIDs(
                {
                    V2ElectricMachineInverterFaultFlagID::ACOverCurrent,
                } );

                {
                    bool isPresent = false;

                    isPresent = isPresent || ContainsAny( component, InverterFault2FlagIDs );
                    isPresent = isPresent || ContainsAny( component, V2ElectricMachineInverterFaultFlagIDs );

                    if ( isPresent )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::PropulsionInverterCurrentHigh, subCode );
                    }
                }
            }

            // Propulsion Inverter DC-Link Voltage Low
            {
                constexpr InverterFault2Flags InverterFault2FlagIDs(
                {
                    InverterFault2FlagID::InverterDCLinkUnderVoltageFault,
                } );

                constexpr V2ElectricMachineInverterFaultFlags V2ElectricMachineInverterFaultFlagIDs(
                {
                    V2ElectricMachineInverterFaultFlagID::DCUnderVoltage,
                } );

                {
                    bool isPresent = false;

                    isPresent = isPresent || ContainsAny( component, InverterFault2FlagIDs );
                    isPresent = isPresent || ContainsAny( component, V2ElectricMachineInverterFaultFlagIDs );

                    if ( isPresent )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::PropulsionInverterDCLinkVoltageLow, subCode );
                    }
                }
            }

            // Propulsion Inverter Emergency Stop
            {
                constexpr InverterFault2Flags InverterFault2FlagIDs(
                {
                    InverterFault2FlagID::InverterEmergencyStop,
                } );

                constexpr V2ElectricMachineInverterFaultFlags V2ElectricMachineInverterFaultFlagIDs(
                {
                    V2ElectricMachineInverterFaultFlagID::EmergencyStop,
                } );

                {
                    bool isPresent = false;

                    isPresent = isPresent || ContainsAny( component, InverterFault2FlagIDs );
                    isPresent = isPresent || ContainsAny( component, V2ElectricMachineInverterFaultFlagIDs );

                    if ( isPresent )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::PropulsionInverterEmergencyStop, subCode );
                    }
                }
            }

            // Propulsion Inverter Frequency
            {
                constexpr InverterFault2Flags InverterFault2FlagIDs(
                {
                    InverterFault2FlagID::InverterOverFrequencyFault,
                } );

                constexpr V2ElectricMachineInverterFaultFlags V2ElectricMachineInverterFaultFlagIDs(
                {
                    V2ElectricMachineInverterFaultFlagID::OverFrequency,
                } );

                {
                    bool isPresent = false;

                    isPresent = isPresent || ContainsAny( component, InverterFault2FlagIDs );
                    isPresent = isPresent || ContainsAny( component, V2ElectricMachineInverterFaultFlagIDs );

                    if ( isPresent )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::PropulsionInverterFrequency, subCode );
                    }
                }
            }

            // Propulsion Inverter Fuse
            {
                constexpr V2ElectricMachineInverterFaultFlags V2ElectricMachineInverterFaultFlagIDs(
                {
                    V2ElectricMachineInverterFaultFlagID::FuseNotOK,
                } );

                {
                    bool isPresent = false;

                    isPresent = isPresent || ContainsAny( component, V2ElectricMachineInverterFaultFlagIDs );
                    isPresent = isPresent || component.V1FuseIsNotOk();

                    if ( isPresent )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::PropulsionInverterFuse, subCode );
                    }
                }
            }

            // Propulsion Inverter High Temperature Power Limit
            {
                constexpr PropulsionInverterStatusFlags PropulsionInverterStatusFlagIDs(
                {
                    PropulsionInverterStatusFlagID::ThermalCurrentLimitActive,
                } );

                {
                    if ( ContainsAny( component, PropulsionInverterStatusFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::PropulsionInverterHighTemperaturePowerLimit, subCode );
                    }
                }
            }

            // Propulsion Inverter IGBT
            {
                constexpr InverterFault2Flags InverterFault2FlagIDs(
                {
                    InverterFault2FlagID::InverterIGBTFault,
                } );

                {
                    if ( ContainsAny( component, InverterFault2FlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::PropulsionInverterIGBT, subCode );
                    }
                }
            }

            // Propulsion Inverter In Local Control
            {
                constexpr V1ConverterStatusFlags V1ConverterStatusFlagIDs(
                {
                    V1ConverterStatusFlagID::LocalControl,
                } );

                constexpr PropulsionInverterStatusFlags PropulsionInverterStatusFlagIDs(
                {
                    PropulsionInverterStatusFlagID::LocalControl,
                } );

                {
                    bool isPresent = false;

                    isPresent = isPresent || ContainsAny( component, V1ConverterStatusFlagIDs );
                    isPresent = isPresent || ContainsAny( component, PropulsionInverterStatusFlagIDs );

                    if ( isPresent )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::PropulsionInverterInLocalControl, subCode );
                    }
                }
            }

            // Propulsion Inverter Initialisation
            {
                constexpr InverterFault1Flags InverterFault1FlagIDs(
                {
                    InverterFault1FlagID::InverterStartTimeoutFault,
                } );

                constexpr V2ElectricMachineInverterFaultFlags V2ElectricMachineInverterFaultFlagIDs(
                {
                    V2ElectricMachineInverterFaultFlagID::StartTimeout,
                } );

                {
                    bool isPresent = false;

                    isPresent = isPresent || ContainsAny( component, InverterFault1FlagIDs );
                    isPresent = isPresent || ContainsAny( component, V2ElectricMachineInverterFaultFlagIDs );

                    if ( isPresent )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::PropulsionInverterInitialisation, subCode );
                    }
                }
            }

            // Propulsion Inverter Short Circuit
            {
                constexpr InverterFault2Flags InverterFault2FlagIDs(
                {
                    InverterFault2FlagID::InverterShortCircuitFault,
                } );

                constexpr V2ElectricMachineInverterFaultFlags V2ElectricMachineInverterFaultFlagIDs(
                {
                    V2ElectricMachineInverterFaultFlagID::ShortCircuit,
                } );

                {
                    bool isPresent = false;

                    isPresent = isPresent || ContainsAny( component, InverterFault2FlagIDs );
                    isPresent = isPresent || ContainsAny( component, V2ElectricMachineInverterFaultFlagIDs );

                    if ( isPresent )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::PropulsionInverterShortCircuit, subCode );
                    }
                }
            }

            // Propulsion Inverter Software
            {
                constexpr InverterFault2Flags InverterFault2FlagIDs(
                {
                    InverterFault2FlagID::InverterSoftwareFault,
                } );

                constexpr V2ElectricMachineInverterFaultFlags V2ElectricMachineInverterFaultFlagIDs(
                {
                    V2ElectricMachineInverterFaultFlagID::FirmwareFault,
                } );

                {
                    bool isPresent = false;

                    isPresent = isPresent || ContainsAny( component, InverterFault2FlagIDs );
                    isPresent = isPresent || ContainsAny( component, V2ElectricMachineInverterFaultFlagIDs );

                    if ( isPresent )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::PropulsionInverterSoftware, subCode );
                    }
                }
            }

            // Propulsion Inverter Speed
            {
                constexpr InverterFault2Flags InverterFault2FlagIDs(
                {
                    InverterFault2FlagID::InverterOverSpeedFault,
                } );

                constexpr V2ElectricMachineInverterFaultFlags V2ElectricMachineInverterFaultFlagIDs(
                {
                    V2ElectricMachineInverterFaultFlagID::OverSpeed,
                } );

                {
                    bool isPresent = false;

                    isPresent = isPresent || ContainsAny( component, InverterFault2FlagIDs );
                    isPresent = isPresent || ContainsAny( component, V2ElectricMachineInverterFaultFlagIDs );

                    if ( isPresent )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::PropulsionInverterSpeed, subCode );
                    }
                }
            }

            // Propulsion Inverter Temperature High
            {
                constexpr InverterFault2Flags InverterFault2FlagIDs(
                {
                    InverterFault2FlagID::InverterOverTemperatureFault,
                } );

                constexpr V2ElectricMachineInverterFaultFlags V2ElectricMachineInverterFaultFlagIDs(
                {
                    V2ElectricMachineInverterFaultFlagID::OverTemperature,
                } );

                {
                    bool isPresent = false;

                    isPresent = isPresent || ContainsAny( component, InverterFault2FlagIDs );
                    isPresent = isPresent || ContainsAny( component, V2ElectricMachineInverterFaultFlagIDs );

                    if ( isPresent )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::PropulsionInverterTemperatureHigh, subCode );
                    }
                }
            }

            // Propulsion Inverter Temperature High Warning
            {
                constexpr V1InverterWarningFlags V1InverterWarningFlagIDs(
                {
                    V1InverterWarningFlagID::InverterOverTemperatureWarning,
                } );

                {
                    if ( ContainsAny( component, V1InverterWarningFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::PropulsionInverterTemperatureHighWarning, subCode );
                    }
                }
            }

            // Propulsion Inverter Voltage High
            {
                constexpr InverterFault2Flags InverterFault2FlagIDs(
                {
                    InverterFault2FlagID::InverterOverVoltageFaultHW,
                    InverterFault2FlagID::InverterOverVoltageFaultSW,
                } );

                constexpr V2ElectricMachineInverterFaultFlags V2ElectricMachineInverterFaultFlagIDs(
                {
                    V2ElectricMachineInverterFaultFlagID::DCOverVoltage,
                } );

                {
                    bool isPresent = false;

                    isPresent = isPresent || ContainsAny( component, InverterFault2FlagIDs );
                    isPresent = isPresent || ContainsAny( component, V2ElectricMachineInverterFaultFlagIDs );

                    if ( isPresent )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::PropulsionInverterVoltageHigh, subCode );
                    }
                }
            }

            // Propulsion Inverter Hardware
            {
                constexpr V2ElectricMachineInverterFaultFlags V2ElectricMachineInverterFaultFlagIDs(
                {
                    V2ElectricMachineInverterFaultFlagID::HardwareFault,
                } );

                bool isMasked = false;

                constexpr V2ElectricMachineInverterFaultFlags MaskingV2ElectricMachineInverterFaultFlagIDs(
                {
                    V2ElectricMachineInverterFaultFlagID::EmergencyStop,
                } );

                isMasked = isMasked || ContainsAny( component, MaskingV2ElectricMachineInverterFaultFlagIDs );


                if ( isMasked )
                {
                    RecordErrorIsMasked( ElectricalSystemErrorID::PropulsionInverterHardware, subCode );
                }
                {
                    if ( ContainsAny( component, V2ElectricMachineInverterFaultFlagIDs ) )
                    {
                        RecordPotentiallyMaskedErrorIsActive( ElectricalSystemErrorID::PropulsionInverterHardware, subCode );
                    }
                }
            }

            // Propulsion Inverter Tripped
            {
                constexpr PropulsionInverterStatusFlags PropulsionInverterStatusFlagIDs(
                {
                    PropulsionInverterStatusFlagID::Tripped,
                } );

                bool isMasked = false;

                // Mask on the related flags we are already checking in this file:
                constexpr auto MaskingPropulsionInverterV2ElectricMachineInverterFaultFlagIDs = Checked::PropulsionInverter::V2ElectricMachineInverterFaultFlagIDs;
                isMasked = isMasked || ContainsAny( component, MaskingPropulsionInverterV2ElectricMachineInverterFaultFlagIDs );


                if ( isMasked )
                {
                    RecordErrorIsMasked( ElectricalSystemErrorID::PropulsionInverterTripped, subCode );
                }
                {
                    if ( ContainsAny( component, PropulsionInverterStatusFlagIDs ) )
                    {
                        RecordPotentiallyMaskedErrorIsActive( ElectricalSystemErrorID::PropulsionInverterTripped, subCode );
                    }
                }
            }

            // Propulsion Inverter Phase Loss
            {
                constexpr V2ElectricMachineInverterFaultFlags V2ElectricMachineInverterFaultFlagIDs(
                {
                    V2ElectricMachineInverterFaultFlagID::PhaseLoss,
                } );

                {
                    if ( ContainsAny( component, V2ElectricMachineInverterFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::PropulsionInverterPhaseLoss, subCode );
                    }
                }
            }

            // Propulsion Inverter Resolver
            {
                constexpr V2ElectricMachineInverterFaultFlags V2ElectricMachineInverterFaultFlagIDs(
                {
                    V2ElectricMachineInverterFaultFlagID::ResolverError,
                } );

                {
                    if ( ContainsAny( component, V2ElectricMachineInverterFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::PropulsionInverterResolver, subCode );
                    }
                }
            }

            // Propulsion Inverter Earth
            {
                constexpr V2ElectricMachineInverterFaultFlags V2ElectricMachineInverterFaultFlagIDs(
                {
                    V2ElectricMachineInverterFaultFlagID::EarthFault,
                } );

                {
                    if ( ContainsAny( component, V2ElectricMachineInverterFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::PropulsionInverterEarth, subCode );
                    }
                }
            }

            // Propulsion Inverter Baseplate Temperature High Warning
            {
                constexpr V2InverterWarning1Flags V2InverterWarning1FlagIDs(
                {
                    V2InverterWarning1FlagID::BasePlateOverTemperature,
                } );

                {
                    if ( ContainsAny( component, V2InverterWarning1FlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::PropulsionInverterBaseplateTemperatureHighWarning, subCode );
                    }
                }
            }

            // Propulsion Inverter Junction Temperature High Warning
            {
                constexpr V2InverterWarning1Flags V2InverterWarning1FlagIDs(
                {
                    V2InverterWarning1FlagID::JunctionOverTemperature,
                } );

                {
                    if ( ContainsAny( component, V2InverterWarning1FlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::PropulsionInverterJunctionTemperatureHighWarning, subCode );
                    }
                }
            }

            // Propulsion Inverter Local Control Communication Timeout
            {
                constexpr V2InverterWarning2Flags V2InverterWarning2FlagIDs(
                {
                    V2InverterWarning2FlagID::LocalPanelCommunicationTimeout,
                } );

                {
                    if ( ContainsAny( component, V2InverterWarning2FlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::PropulsionInverterLocalControlCommunicationTimeout, subCode );
                    }
                }
            }

        } while ( cycler.Next() );

        // Not supported for Danfoss:
        // - Propulsion Inverter Fault
        // - Propulsion Inverter Power Limit
    }

    // Genset:
    {
        GensetCycler cycler;
        do
        {
            const auto* pcomponent = Find( cycler );
            if ( pcomponent == nullptr )
            {
                continue;
            }
            const auto& component = *pcomponent;
            const auto subCode = cycler.ErrorSubCode().Key();
            // Generator Control Module Tripped
            {
                constexpr GensetModuleState GensetModuleStates
                {
                    GensetModuleState::Tripped,
                };

                bool isMasked = false;

                // Mask on the related flags we are already checking in this file:
                constexpr auto MaskingGensetInverterGensetInverterStatusFlagIDs = Checked::GensetInverter::GensetInverterStatusFlagIDs;
                isMasked = isMasked || ContainsAny( component, MaskingGensetInverterGensetInverterStatusFlagIDs );

                // Mask on the related flags we are already checking in this file:
                constexpr auto MaskingGensetInverterV2ElectricMachineInverterFaultFlagIDs = Checked::GensetInverter::V2ElectricMachineInverterFaultFlagIDs;
                isMasked = isMasked || ContainsAny( component, MaskingGensetInverterV2ElectricMachineInverterFaultFlagIDs );

                // Mask on the related flags we are already checking in this file:
                constexpr auto MaskingGensetGensetFaultFlagIDs = Checked::Genset::GensetFaultFlagIDs;
                isMasked = isMasked || ContainsAny( component, MaskingGensetGensetFaultFlagIDs );

                // Mask on the related flags we are already checking in this file:
                constexpr auto MaskingGensetEngineFaultFlagIDs = Checked::Genset::EngineFaultFlagIDs;
                isMasked = isMasked || ContainsAny( component, MaskingGensetEngineFaultFlagIDs );


                if ( isMasked )
                {
                    RecordErrorIsMasked( ElectricalSystemErrorID::GeneratorControlModuleTripped, subCode );
                }
                {
                    if ( ContainsAny( component, GensetModuleStates ) )
                    {
                        RecordPotentiallyMaskedErrorIsActive( ElectricalSystemErrorID::GeneratorControlModuleTripped, subCode );
                    }
                }
            }

            // Generator DC Current Sensor
            {
                {
                    if ( component.DCCurrentSensorSignalIsInvalid() )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::GeneratorDCCurrentSensor, subCode );
                    }
                }
            }

            // Generator Electric Machine U Winding Temperature
            {
                constexpr GensetFaultFlags GensetFaultFlagIDs(
                {
                    GensetFaultFlagID::UWindingOverTemperatureFault,
                } );

                {
                    if ( ContainsAny( component, GensetFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::GeneratorElectricMachineUWindingTemperature, subCode );
                    }
                }
            }

            // Generator Electric Machine V Winding Temperature
            {
                constexpr GensetFaultFlags GensetFaultFlagIDs(
                {
                    GensetFaultFlagID::VWindingOverTemperatureFault,
                } );

                {
                    if ( ContainsAny( component, GensetFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::GeneratorElectricMachineVWindingTemperature, subCode );
                    }
                }
            }

            // Generator Electric Machine W Winding Temperature
            {
                constexpr GensetFaultFlags GensetFaultFlagIDs(
                {
                    GensetFaultFlagID::WWindingOverTemperatureFault,
                } );

                {
                    if ( ContainsAny( component, GensetFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::GeneratorElectricMachineWWindingTemperature, subCode );
                    }
                }
            }

            // Generator Electric Machine U Winding Temperature Warning
            {
                constexpr GensetWarningFlags GensetWarningFlagIDs(
                {
                    GensetWarningFlagID::UWindingOverTemperatureWarning,
                } );

                {
                    if ( ContainsAny( component, GensetWarningFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::GeneratorElectricMachineUWindingTemperatureWarning, subCode );
                    }
                }
            }

            // Generator Electric Machine V Winding Temperature Warning
            {
                constexpr GensetWarningFlags GensetWarningFlagIDs(
                {
                    GensetWarningFlagID::VWindingOverTemperatureWarning,
                } );

                {
                    if ( ContainsAny( component, GensetWarningFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::GeneratorElectricMachineVWindingTemperatureWarning, subCode );
                    }
                }
            }

            // Generator Electric Machine W Winding Temperature Warning
            {
                constexpr GensetWarningFlags GensetWarningFlagIDs(
                {
                    GensetWarningFlagID::WWindingOverTemperatureWarning,
                } );

                {
                    if ( ContainsAny( component, GensetWarningFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::GeneratorElectricMachineWWindingTemperatureWarning, subCode );
                    }
                }
            }

            // Generator Electric Machine U Winding Temperature Sensor
            {
                constexpr GensetWarningFlags GensetWarningFlagIDs(
                {
                    GensetWarningFlagID::UWindingPt100Invalid,
                } );

                {
                    if ( ContainsAny( component, GensetWarningFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::GeneratorElectricMachineUWindingTemperatureSensor, subCode );
                    }
                }
            }

            // Generator Electric Machine V Winding Temperature Sensor
            {
                constexpr GensetWarningFlags GensetWarningFlagIDs(
                {
                    GensetWarningFlagID::VWindingPt100Invalid,
                } );

                {
                    if ( ContainsAny( component, GensetWarningFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::GeneratorElectricMachineVWindingTemperatureSensor, subCode );
                    }
                }
            }

            // Generator Electric Machine W Winding Temperature Sensor
            {
                constexpr GensetWarningFlags GensetWarningFlagIDs(
                {
                    GensetWarningFlagID::WWindingPt100Invalid,
                } );

                {
                    if ( ContainsAny( component, GensetWarningFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::GeneratorElectricMachineWWindingTemperatureSensor, subCode );
                    }
                }
            }

            // Generator Engine Controller Tripped
            {
                constexpr EngineFaultFlags EngineFaultFlagIDs(
                {
                    EngineFaultFlagID::ECUTripped,
                } );

                {
                    if ( ContainsAny( component, EngineFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::GeneratorEngineControllerTripped, subCode );
                    }
                }
            }

            // Generator Engine Emergency Stop
            {
                constexpr EngineFaultFlags EngineFaultFlagIDs(
                {
                    EngineFaultFlagID::EmergencyStop,
                } );

                {
                    if ( ContainsAny( component, EngineFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::GeneratorEngineEmergencyStop, subCode );
                    }
                }
            }

            // Generator Engine Start Failed
            {
                constexpr EngineFaultFlags EngineFaultFlagIDs(
                {
                    EngineFaultFlagID::StartTimeout,
                } );

                {
                    if ( ContainsAny( component, EngineFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::GeneratorEngineStartFailed, subCode );
                    }
                }
            }

            // Generator Engine No Longer Ready Warning
            {
                constexpr EngineWarningFlags EngineWarningFlagIDs(
                {
                    EngineWarningFlagID::ReadyToLoadDropped,
                } );

                bool isMasked = false;

                constexpr EngineFaultFlags MaskingEngineFaultFlagIDs(
                {
                    EngineFaultFlagID::ReadyToLoadLost,
                } );

                isMasked = isMasked || ContainsAny( component, MaskingEngineFaultFlagIDs );


                if ( isMasked )
                {
                    RecordErrorIsMasked( ElectricalSystemErrorID::GeneratorEngineNoLongerReadyWarning, subCode );
                }
                {
                    if ( ContainsAny( component, EngineWarningFlagIDs ) )
                    {
                        RecordPotentiallyMaskedErrorIsActive( ElectricalSystemErrorID::GeneratorEngineNoLongerReadyWarning, subCode );
                    }
                }
            }

            // Generator Engine No Longer Ready
            {
                constexpr EngineFaultFlags EngineFaultFlagIDs(
                {
                    EngineFaultFlagID::ReadyToLoadLost,
                } );

                {
                    if ( ContainsAny( component, EngineFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::GeneratorEngineNoLongerReady, subCode );
                    }
                }
            }

            // Generator Engine Not Following Reference Warning
            {
                constexpr EngineWarningFlags EngineWarningFlagIDs(
                {
                    EngineWarningFlagID::NotFollowingReference,
                } );

                {
                    if ( ContainsAny( component, EngineWarningFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::GeneratorEngineNotFollowingReferenceWarning, subCode );
                    }
                }
            }

            // Generator Engine Not Following Reference
            {
                constexpr EngineFaultFlags EngineFaultFlagIDs(
                {
                    EngineFaultFlagID::NotFollowingReference,
                } );

                {
                    if ( ContainsAny( component, EngineFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::GeneratorEngineNotFollowingReference, subCode );
                    }
                }
            }

            // Generator Engine RPM Feedback Sensor
            {
                {
                    if ( component.EngineRPMFeedbackSignalIsInvalid() )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::GeneratorEngineRPMFeedbackSensor, subCode );
                    }
                }
            }

            // Generator Inverter 24V Supply Redundancy
            {
                {
                    if ( component.RedundantPowerSupplyFailure() )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::GeneratorInverter24VSupplyRedundancy, subCode );
                    }
                }
            }

        } while ( cycler.Next() );

        // Not supported for Danfoss:
        // - Generator Start Failed
    }

    // GensetInverter:
    {
        GensetInverterCycler cycler;
        do
        {
            const auto* pcomponent = Find( cycler );
            if ( pcomponent == nullptr )
            {
                continue;
            }
            const auto& component = *pcomponent;
            const auto subCode = cycler.ErrorSubCode().Key();
            // Generator Inverter Fuse
            {
                constexpr V2ElectricMachineInverterFaultFlags V2ElectricMachineInverterFaultFlagIDs(
                {
                    V2ElectricMachineInverterFaultFlagID::FuseNotOK,
                } );

                {
                    if ( ContainsAny( component, V2ElectricMachineInverterFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::GeneratorInverterFuse, subCode );
                    }
                }
            }

            // Generator Inverter Start Timeout
            {
                constexpr V2ElectricMachineInverterFaultFlags V2ElectricMachineInverterFaultFlagIDs(
                {
                    V2ElectricMachineInverterFaultFlagID::StartTimeout,
                } );

                {
                    if ( ContainsAny( component, V2ElectricMachineInverterFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::GeneratorInverterStartTimeout, subCode );
                    }
                }
            }

            // Generator Inverter Hardware
            {
                constexpr V2ElectricMachineInverterFaultFlags V2ElectricMachineInverterFaultFlagIDs(
                {
                    V2ElectricMachineInverterFaultFlagID::HardwareFault,
                } );

                {
                    if ( ContainsAny( component, V2ElectricMachineInverterFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::GeneratorInverterHardware, subCode );
                    }
                }
            }

            // Generator Inverter Current High
            {
                constexpr V2ElectricMachineInverterFaultFlags V2ElectricMachineInverterFaultFlagIDs(
                {
                    V2ElectricMachineInverterFaultFlagID::ACOverCurrent,
                } );

                {
                    if ( ContainsAny( component, V2ElectricMachineInverterFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::GeneratorInverterCurrentHigh, subCode );
                    }
                }
            }

            // Generator Inverter Voltage High
            {
                constexpr V2ElectricMachineInverterFaultFlags V2ElectricMachineInverterFaultFlagIDs(
                {
                    V2ElectricMachineInverterFaultFlagID::DCOverVoltage,
                } );

                {
                    if ( ContainsAny( component, V2ElectricMachineInverterFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::GeneratorInverterVoltageHigh, subCode );
                    }
                }
            }

            // Generator Inverter DC Voltage Low
            {
                constexpr V2ElectricMachineInverterFaultFlags V2ElectricMachineInverterFaultFlagIDs(
                {
                    V2ElectricMachineInverterFaultFlagID::DCUnderVoltage,
                } );

                {
                    if ( ContainsAny( component, V2ElectricMachineInverterFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::GeneratorInverterDCVoltageLow, subCode );
                    }
                }
            }

            // Generator Inverter Short Circuit
            {
                constexpr V2ElectricMachineInverterFaultFlags V2ElectricMachineInverterFaultFlagIDs(
                {
                    V2ElectricMachineInverterFaultFlagID::ShortCircuit,
                } );

                {
                    if ( ContainsAny( component, V2ElectricMachineInverterFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::GeneratorInverterShortCircuit, subCode );
                    }
                }
            }

            // Generator Inverter Over-Speed
            {
                constexpr V2ElectricMachineInverterFaultFlags V2ElectricMachineInverterFaultFlagIDs(
                {
                    V2ElectricMachineInverterFaultFlagID::OverSpeed,
                } );

                {
                    if ( ContainsAny( component, V2ElectricMachineInverterFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::GeneratorInverterOverSpeed, subCode );
                    }
                }
            }

            // Generator Inverter Over-Frequency
            {
                constexpr V2ElectricMachineInverterFaultFlags V2ElectricMachineInverterFaultFlagIDs(
                {
                    V2ElectricMachineInverterFaultFlagID::OverFrequency,
                } );

                {
                    if ( ContainsAny( component, V2ElectricMachineInverterFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::GeneratorInverterOverFrequency, subCode );
                    }
                }
            }

            // Generator Inverter Tripped
            {
                constexpr GensetInverterStatusFlags GensetInverterStatusFlagIDs(
                {
                    GensetInverterStatusFlagID::Tripped,
                } );

                bool isMasked = false;

                // Mask on the related flags we are already checking in this file:
                constexpr auto MaskingGensetInverterV2ElectricMachineInverterFaultFlagIDs = Checked::GensetInverter::V2ElectricMachineInverterFaultFlagIDs;
                isMasked = isMasked || ContainsAny( component, MaskingGensetInverterV2ElectricMachineInverterFaultFlagIDs );


                if ( isMasked )
                {
                    RecordErrorIsMasked( ElectricalSystemErrorID::GeneratorInverterTripped, subCode );
                }
                {
                    if ( ContainsAny( component, GensetInverterStatusFlagIDs ) )
                    {
                        RecordPotentiallyMaskedErrorIsActive( ElectricalSystemErrorID::GeneratorInverterTripped, subCode );
                    }
                }
            }

            // Generator Inverter Baseplate Temperature High Warning
            {
                constexpr V2InverterWarning1Flags V2InverterWarning1FlagIDs(
                {
                    V2InverterWarning1FlagID::BasePlateOverTemperature,
                } );

                {
                    if ( ContainsAny( component, V2InverterWarning1FlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::GeneratorInverterBaseplateTemperatureHighWarning, subCode );
                    }
                }
            }

            // Generator Inverter Junction Temperature High Warning
            {
                constexpr V2InverterWarning1Flags V2InverterWarning1FlagIDs(
                {
                    V2InverterWarning1FlagID::JunctionOverTemperature,
                } );

                {
                    if ( ContainsAny( component, V2InverterWarning1FlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::GeneratorInverterJunctionTemperatureHighWarning, subCode );
                    }
                }
            }

            // Generator Inverter Temperature High
            {
                constexpr V2ElectricMachineInverterFaultFlags V2ElectricMachineInverterFaultFlagIDs(
                {
                    V2ElectricMachineInverterFaultFlagID::OverTemperature,
                } );

                {
                    if ( ContainsAny( component, V2ElectricMachineInverterFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::GeneratorInverterTemperatureHigh, subCode );
                    }
                }
            }

            // Generator Inverter Emergency Stop
            {
                constexpr V2ElectricMachineInverterFaultFlags V2ElectricMachineInverterFaultFlagIDs(
                {
                    V2ElectricMachineInverterFaultFlagID::EmergencyStop,
                } );

                {
                    if ( ContainsAny( component, V2ElectricMachineInverterFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::GeneratorInverterEmergencyStop, subCode );
                    }
                }
            }

            // Generator Inverter Software
            {
                constexpr V2ElectricMachineInverterFaultFlags V2ElectricMachineInverterFaultFlagIDs(
                {
                    V2ElectricMachineInverterFaultFlagID::FirmwareFault,
                } );

                {
                    if ( ContainsAny( component, V2ElectricMachineInverterFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::GeneratorInverterSoftware, subCode );
                    }
                }
            }

            // Generator Inverter Phase Loss
            {
                constexpr V2ElectricMachineInverterFaultFlags V2ElectricMachineInverterFaultFlagIDs(
                {
                    V2ElectricMachineInverterFaultFlagID::PhaseLoss,
                } );

                {
                    if ( ContainsAny( component, V2ElectricMachineInverterFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::GeneratorInverterPhaseLoss, subCode );
                    }
                }
            }

            // Generator Inverter Communication Timeout
            {
                constexpr V2InverterWarning1Flags V2InverterWarning1FlagIDs(
                {
                    V2InverterWarning1FlagID::CommunicationTimeout,
                } );

                {
                    if ( ContainsAny( component, V2InverterWarning1FlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::GeneratorInverterCommunicationTimeout, subCode );
                    }
                }
            }

            // Generator Inverter Power Limit
            {
                constexpr V2InverterWarning1Flags V2InverterWarning1FlagIDs(
                {
                    V2InverterWarning1FlagID::Derating,
                } );

                {
                    if ( ContainsAny( component, V2InverterWarning1FlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::GeneratorInverterPowerLimit, subCode );
                    }
                }
            }

            // Generator Inverter Resolver
            {
                constexpr V2ElectricMachineInverterFaultFlags V2ElectricMachineInverterFaultFlagIDs(
                {
                    V2ElectricMachineInverterFaultFlagID::ResolverError,
                } );

                {
                    if ( ContainsAny( component, V2ElectricMachineInverterFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::GeneratorInverterResolver, subCode );
                    }
                }
            }

            // Generator Inverter Earth
            {
                constexpr V2ElectricMachineInverterFaultFlags V2ElectricMachineInverterFaultFlagIDs(
                {
                    V2ElectricMachineInverterFaultFlagID::EarthFault,
                } );

                {
                    if ( ContainsAny( component, V2ElectricMachineInverterFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::GeneratorInverterEarth, subCode );
                    }
                }
            }

            // Generator Inverter Local Control Communication Timeout
            {
                constexpr V2InverterWarning2Flags V2InverterWarning2FlagIDs(
                {
                    V2InverterWarning2FlagID::LocalPanelCommunicationTimeout,
                } );

                {
                    if ( ContainsAny( component, V2InverterWarning2FlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::GeneratorInverterLocalControlCommunicationTimeout, subCode );
                    }
                }
            }

            // Generator Inverter High Temperature Power Limit
            {
                constexpr GensetInverterStatusFlags GensetInverterStatusFlagIDs(
                {
                    GensetInverterStatusFlagID::ThermalCurrentLimitActive,
                } );

                {
                    if ( ContainsAny( component, GensetInverterStatusFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::GeneratorInverterHighTemperaturePowerLimit, subCode );
                    }
                }
            }

            // Generator Inverter In Local Control
            {
                constexpr GensetInverterStatusFlags GensetInverterStatusFlagIDs(
                {
                    GensetInverterStatusFlagID::LocalControl,
                } );

                {
                    if ( ContainsAny( component, GensetInverterStatusFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::GeneratorInverterInLocalControl, subCode );
                    }
                }
            }

        } while ( cycler.Next() );

    }

    // HouseLoad:
    {
        HouseLoadCycler cycler;
        do
        {
            const auto* pcomponent = Find( cycler );
            if ( pcomponent == nullptr )
            {
                continue;
            }
            const auto& component = *pcomponent;
            const auto subCode = cycler.ErrorSubCode().Key();
            // House Load Control Module Tripped
            {
                constexpr HotelModuleState HotelModuleStates
                {
                    HotelModuleState::Tripped,
                };

                bool isMasked = false;

                // Mask on the related flags we are already checking in this file:
                constexpr auto MaskingHouseLoadInverterHouseInverterStatusFlagIDs = Checked::HouseLoadInverter::HouseInverterStatusFlagIDs;
                isMasked = isMasked || ContainsAny( component, MaskingHouseLoadInverterHouseInverterStatusFlagIDs );

                // Mask on the related flags we are already checking in this file:
                constexpr auto MaskingHouseLoadInverterV2HouseLoadInverterFault1FlagIDs = Checked::HouseLoadInverter::V2HouseLoadInverterFault1FlagIDs;
                isMasked = isMasked || ContainsAny( component, MaskingHouseLoadInverterV2HouseLoadInverterFault1FlagIDs );

                // Mask on the related flags we are already checking in this file:
                constexpr auto MaskingHouseLoadInverterV2HouseLoadInverterFault2FlagIDs = Checked::HouseLoadInverter::V2HouseLoadInverterFault2FlagIDs;
                isMasked = isMasked || ContainsAny( component, MaskingHouseLoadInverterV2HouseLoadInverterFault2FlagIDs );

                // Mask on the related flags we are already checking in this file:
                constexpr auto MaskingHouseLoadTransformerFaultFlagIDs = Checked::HouseLoad::TransformerFaultFlagIDs;
                isMasked = isMasked || ContainsAny( component, MaskingHouseLoadTransformerFaultFlagIDs );


                if ( isMasked )
                {
                    RecordErrorIsMasked( ElectricalSystemErrorID::HouseLoadControlModuleTripped, subCode );
                }
                {
                    if ( ContainsAny( component, HotelModuleStates ) )
                    {
                        RecordPotentiallyMaskedErrorIsActive( ElectricalSystemErrorID::HouseLoadControlModuleTripped, subCode );
                    }
                }
            }

            // House Load Filter Temperature High Warning
            {
                constexpr TransformerWarningFlags TransformerWarningFlagIDs(
                {
                    TransformerWarningFlagID::FilterOverTemperatureWarning,
                } );

                {
                    if ( ContainsAny( component, TransformerWarningFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::HouseLoadFilterTemperatureHighWarning, subCode );
                    }
                }
            }

            // House Load Transformer U Winding Temperature High Warning
            {
                constexpr TransformerWarningFlags TransformerWarningFlagIDs(
                {
                    TransformerWarningFlagID::UWindingOverTemperatureWarning,
                } );

                {
                    if ( ContainsAny( component, TransformerWarningFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::HouseLoadTransformerUWindingTemperatureHighWarning, subCode );
                    }
                }
            }

            // House Load Transformer V Winding Temperature High Warning
            {
                constexpr TransformerWarningFlags TransformerWarningFlagIDs(
                {
                    TransformerWarningFlagID::VWindingOverTemperatureWarning,
                } );

                {
                    if ( ContainsAny( component, TransformerWarningFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::HouseLoadTransformerVWindingTemperatureHighWarning, subCode );
                    }
                }
            }

            // House Load Transformer W Winding Temperature High Warning
            {
                constexpr TransformerWarningFlags TransformerWarningFlagIDs(
                {
                    TransformerWarningFlagID::WWindingOverTemperatureWarning,
                } );

                {
                    if ( ContainsAny( component, TransformerWarningFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::HouseLoadTransformerWWindingTemperatureHighWarning, subCode );
                    }
                }
            }

            // House Load Filter Temperature Sensor
            {
                constexpr TransformerWarningFlags TransformerWarningFlagIDs(
                {
                    TransformerWarningFlagID::FilterPt100Invalid,
                } );

                {
                    if ( ContainsAny( component, TransformerWarningFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::HouseLoadFilterTemperatureSensor, subCode );
                    }
                }
            }

            // House Load Transformer U Winding Temperature Sensor
            {
                constexpr TransformerWarningFlags TransformerWarningFlagIDs(
                {
                    TransformerWarningFlagID::UWindingPt100Invalid,
                } );

                {
                    if ( ContainsAny( component, TransformerWarningFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::HouseLoadTransformerUWindingTemperatureSensor, subCode );
                    }
                }
            }

            // House Load Transformer V Winding Temperature Sensor
            {
                constexpr TransformerWarningFlags TransformerWarningFlagIDs(
                {
                    TransformerWarningFlagID::VWindingPt100Invalid,
                } );

                {
                    if ( ContainsAny( component, TransformerWarningFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::HouseLoadTransformerVWindingTemperatureSensor, subCode );
                    }
                }
            }

            // House Load Transformer W Winding Temperature Sensor
            {
                constexpr TransformerWarningFlags TransformerWarningFlagIDs(
                {
                    TransformerWarningFlagID::WWindingPt100Invalid,
                } );

                {
                    if ( ContainsAny( component, TransformerWarningFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::HouseLoadTransformerWWindingTemperatureSensor, subCode );
                    }
                }
            }

            // House Load Filter Temperature High
            {
                constexpr TransformerFaultFlags TransformerFaultFlagIDs(
                {
                    TransformerFaultFlagID::FilterOverTemperatureFault,
                } );

                {
                    if ( ContainsAny( component, TransformerFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::HouseLoadFilterTemperatureHigh, subCode );
                    }
                }
            }

            // House Load Transformer U Winding Temperature High
            {
                constexpr TransformerFaultFlags TransformerFaultFlagIDs(
                {
                    TransformerFaultFlagID::UWindingOverTemperatureFault,
                } );

                {
                    if ( ContainsAny( component, TransformerFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::HouseLoadTransformerUWindingTemperatureHigh, subCode );
                    }
                }
            }

            // House Load Transformer V Winding Temperature High
            {
                constexpr TransformerFaultFlags TransformerFaultFlagIDs(
                {
                    TransformerFaultFlagID::VWindingOverTemperatureFault,
                } );

                {
                    if ( ContainsAny( component, TransformerFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::HouseLoadTransformerVWindingTemperatureHigh, subCode );
                    }
                }
            }

            // House Load Transformer W Winding Temperature High
            {
                constexpr TransformerFaultFlags TransformerFaultFlagIDs(
                {
                    TransformerFaultFlagID::WWindingOverTemperatureFault,
                } );

                {
                    if ( ContainsAny( component, TransformerFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::HouseLoadTransformerWWindingTemperatureHigh, subCode );
                    }
                }
            }

            // House Load Inverter 24V Supply Redundancy
            {
                {
                    if ( component.RedundantPowerSupplyFailure() )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::HouseLoadInverter24VSupplyRedundancy, subCode );
                    }
                }
            }

            // House Load Inverter Breaker Open
            {
                {
                    if ( component.BreakerIsOpen() )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::HouseLoadInverterBreakerOpen, subCode );
                    }
                }
            }

        } while ( cycler.Next() );

    }

    // HouseLoadInverter:
    {
        HouseLoadInverterCycler cycler;
        do
        {
            const auto* pcomponent = Find( cycler );
            if ( pcomponent == nullptr )
            {
                continue;
            }
            const auto& component = *pcomponent;
            const auto subCode = cycler.ErrorSubCode().Key();
            // House Load Inverter Tripped
            {
                constexpr HouseInverterStatusFlags HouseInverterStatusFlagIDs(
                {
                    HouseInverterStatusFlagID::Tripped,
                } );

                bool isMasked = false;

                // Mask on the related flags we are already checking in this file:
                constexpr auto MaskingHouseLoadInverterV2HouseLoadInverterFault1FlagIDs = Checked::HouseLoadInverter::V2HouseLoadInverterFault1FlagIDs;
                isMasked = isMasked || ContainsAny( component, MaskingHouseLoadInverterV2HouseLoadInverterFault1FlagIDs );

                // Mask on the related flags we are already checking in this file:
                constexpr auto MaskingHouseLoadInverterV2HouseLoadInverterFault2FlagIDs = Checked::HouseLoadInverter::V2HouseLoadInverterFault2FlagIDs;
                isMasked = isMasked || ContainsAny( component, MaskingHouseLoadInverterV2HouseLoadInverterFault2FlagIDs );


                if ( isMasked )
                {
                    RecordErrorIsMasked( ElectricalSystemErrorID::HouseLoadInverterTripped, subCode );
                }
                {
                    if ( ContainsAny( component, HouseInverterStatusFlagIDs ) )
                    {
                        RecordPotentiallyMaskedErrorIsActive( ElectricalSystemErrorID::HouseLoadInverterTripped, subCode );
                    }
                }
            }

            // House Load Inverter In Local Control
            {
                constexpr HouseInverterStatusFlags HouseInverterStatusFlagIDs(
                {
                    HouseInverterStatusFlagID::LocalControl,
                } );

                {
                    if ( ContainsAny( component, HouseInverterStatusFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::HouseLoadInverterInLocalControl, subCode );
                    }
                }
            }

            // House Load Inverter Current High
            {
                constexpr V2HouseLoadInverterFault1Flags V2HouseLoadInverterFault1FlagIDs(
                {
                    V2HouseLoadInverterFault1FlagID::ACOverCurrent,
                } );

                {
                    if ( ContainsAny( component, V2HouseLoadInverterFault1FlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::HouseLoadInverterCurrentHigh, subCode );
                    }
                }
            }

            // House Load Inverter Voltage High
            {
                constexpr V2HouseLoadInverterFault1Flags V2HouseLoadInverterFault1FlagIDs(
                {
                    V2HouseLoadInverterFault1FlagID::DCOverVoltage,
                } );

                {
                    if ( ContainsAny( component, V2HouseLoadInverterFault1FlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::HouseLoadInverterVoltageHigh, subCode );
                    }
                }
            }

            // House Load Inverter DC-Link Voltage Low
            {
                constexpr V2HouseLoadInverterFault1Flags V2HouseLoadInverterFault1FlagIDs(
                {
                    V2HouseLoadInverterFault1FlagID::DCUnderVoltage,
                } );

                {
                    if ( ContainsAny( component, V2HouseLoadInverterFault1FlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::HouseLoadInverterDCLinkVoltageLow, subCode );
                    }
                }
            }

            // House Load Inverter Temperature High
            {
                constexpr V2HouseLoadInverterFault1Flags V2HouseLoadInverterFault1FlagIDs(
                {
                    V2HouseLoadInverterFault1FlagID::OverTemperature,
                } );

                {
                    if ( ContainsAny( component, V2HouseLoadInverterFault1FlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::HouseLoadInverterTemperatureHigh, subCode );
                    }
                }
            }

            // House Load Inverter Emergency Stop
            {
                constexpr V2HouseLoadInverterFault1Flags V2HouseLoadInverterFault1FlagIDs(
                {
                    V2HouseLoadInverterFault1FlagID::EmergencyStop,
                } );

                {
                    if ( ContainsAny( component, V2HouseLoadInverterFault1FlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::HouseLoadInverterEmergencyStop, subCode );
                    }
                }
            }

            // House Load Inverter Frequency Low
            {
                constexpr V2HouseLoadInverterFault1Flags V2HouseLoadInverterFault1FlagIDs(
                {
                    V2HouseLoadInverterFault1FlagID::UnderFrequency,
                } );

                {
                    if ( ContainsAny( component, V2HouseLoadInverterFault1FlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::HouseLoadInverterFrequencyLow, subCode );
                    }
                }
            }

            // House Load Inverter Frequency High
            {
                constexpr V2HouseLoadInverterFault1Flags V2HouseLoadInverterFault1FlagIDs(
                {
                    V2HouseLoadInverterFault1FlagID::OverFrequency,
                } );

                {
                    if ( ContainsAny( component, V2HouseLoadInverterFault1FlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::HouseLoadInverterFrequencyHigh, subCode );
                    }
                }
            }

            // House Load Inverter Short Circuit Fault
            {
                constexpr V2HouseLoadInverterFault1Flags V2HouseLoadInverterFault1FlagIDs(
                {
                    V2HouseLoadInverterFault1FlagID::ShortCircuit,
                } );

                {
                    if ( ContainsAny( component, V2HouseLoadInverterFault1FlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::HouseLoadInverterShortCircuitFault, subCode );
                    }
                }
            }

            // House Load Inverter Hardware
            {
                constexpr V2HouseLoadInverterFault1Flags V2HouseLoadInverterFault1FlagIDs(
                {
                    V2HouseLoadInverterFault1FlagID::HardwareFault,
                } );

                {
                    if ( ContainsAny( component, V2HouseLoadInverterFault1FlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::HouseLoadInverterHardware, subCode );
                    }
                }
            }

            // House Load Inverter Software
            {
                constexpr V2HouseLoadInverterFault1Flags V2HouseLoadInverterFault1FlagIDs(
                {
                    V2HouseLoadInverterFault1FlagID::FirmwareFault,
                } );

                {
                    if ( ContainsAny( component, V2HouseLoadInverterFault1FlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::HouseLoadInverterSoftware, subCode );
                    }
                }
            }

            // House Load Inverter IGBT
            {
                constexpr V2HouseLoadInverterFault1Flags V2HouseLoadInverterFault1FlagIDs(
                {
                    V2HouseLoadInverterFault1FlagID::IGBTFault,
                } );

                {
                    if ( ContainsAny( component, V2HouseLoadInverterFault1FlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::HouseLoadInverterIGBT, subCode );
                    }
                }
            }

            // House Load Inverter Initialisation
            {
                constexpr V2HouseLoadInverterFault1Flags V2HouseLoadInverterFault1FlagIDs(
                {
                    V2HouseLoadInverterFault1FlagID::StartTimeout,
                } );

                {
                    if ( ContainsAny( component, V2HouseLoadInverterFault1FlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::HouseLoadInverterInitialisation, subCode );
                    }
                }
            }

            // House Load Inverter Fuse
            {
                constexpr V2HouseLoadInverterFault1Flags V2HouseLoadInverterFault1FlagIDs(
                {
                    V2HouseLoadInverterFault1FlagID::FuseNotOK,
                } );

                {
                    if ( ContainsAny( component, V2HouseLoadInverterFault1FlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::HouseLoadInverterFuse, subCode );
                    }
                }
            }

            // House Load Inverter Failed To Establish Local Grid
            {
                constexpr V2HouseLoadInverterFault2Flags V2HouseLoadInverterFault2FlagIDs(
                {
                    V2HouseLoadInverterFault2FlagID::SwitchTouGridControlFailed,
                } );

                {
                    if ( ContainsAny( component, V2HouseLoadInverterFault2FlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::HouseLoadInverterFailedToEstablishLocalGrid, subCode );
                    }
                }
            }

            // House Load Inverter Comms
            {
                constexpr V2InverterWarning1Flags V2InverterWarning1FlagIDs(
                {
                    V2InverterWarning1FlagID::CommunicationTimeout,
                } );

                {
                    if ( ContainsAny( component, V2InverterWarning1FlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::HouseLoadInverterComms, subCode );
                    }
                }
            }

            // House Load Inverter Baseplate Temperature High Warning
            {
                constexpr V2InverterWarning1Flags V2InverterWarning1FlagIDs(
                {
                    V2InverterWarning1FlagID::BasePlateOverTemperature,
                } );

                {
                    if ( ContainsAny( component, V2InverterWarning1FlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::HouseLoadInverterBaseplateTemperatureHighWarning, subCode );
                    }
                }
            }

            // House Load Inverter Junction Temperature High Warning
            {
                constexpr V2InverterWarning1Flags V2InverterWarning1FlagIDs(
                {
                    V2InverterWarning1FlagID::JunctionOverTemperature,
                } );

                {
                    if ( ContainsAny( component, V2InverterWarning1FlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::HouseLoadInverterJunctionTemperatureHighWarning, subCode );
                    }
                }
            }

            // House Load Inverter Power Limit
            {
                constexpr V2InverterWarning1Flags V2InverterWarning1FlagIDs(
                {
                    V2InverterWarning1FlagID::Derating,
                } );

                {
                    if ( ContainsAny( component, V2InverterWarning1FlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::HouseLoadInverterPowerLimit, subCode );
                    }
                }
            }

            // House Load Inverter Local Control Comms
            {
                constexpr V2InverterWarning2Flags V2InverterWarning2FlagIDs(
                {
                    V2InverterWarning2FlagID::LocalPanelCommunicationTimeout,
                } );

                {
                    if ( ContainsAny( component, V2InverterWarning2FlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::HouseLoadInverterLocalControlComms, subCode );
                    }
                }
            }

        } while ( cycler.Next() );

    }

    // ShoreChargingControl:
    {
        ShoreChargingSystemCycler cycler;
        do
        {
            const auto* pcomponent = Find( cycler );
            if ( pcomponent == nullptr )
            {
                continue;
            }
            const auto& component = *pcomponent;
            const auto subCode = cycler.ErrorSubCode().Key();
            // Shore Charge Controller 24V Supply Redundancy
            {
                constexpr ECSWarningWord1Flags ECSWarningWord1FlagIDs(
                {
                    ECSWarningWord1FlagID::ECSShoreChargingRedundantPowerSupplyFailure,
                } );

                {
                    if ( ContainsAny( component, ECSWarningWord1FlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ShoreChargeController24VSupplyRedundancy, subCode );
                    }
                }
            }

            // DC-Link Shore Charging Diode Temperature Sensor
            {
                constexpr IOWarningWord1Flags IOWarningWord1FlagIDs(
                {
                    IOWarningWord1FlagID::Diode0CoolingModuleSignalInvalid,
                } );

                constexpr IOWarningWord2Flags IOWarningWord2FlagIDs(
                {
                    IOWarningWord2FlagID::Diode1CoolingModuleSignalInvalid,
                    IOWarningWord2FlagID::Diode2CoolingModuleSignalInvalid,
                    IOWarningWord2FlagID::Diode3CoolingModuleSignalInvalid,
                } );

                {
                    bool isPresent = false;

                    isPresent = isPresent || ContainsAny( component, IOWarningWord1FlagIDs );
                    isPresent = isPresent || ContainsAny( component, IOWarningWord2FlagIDs );

                    if ( isPresent )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::DCLinkShoreChargingDiodeTemperatureSensor, subCode );
                    }
                }
            }

            // DC-Link Shore Charging Diode Temperature High Warning
            {
                constexpr ECSWarningWord1Flags ECSWarningWord1FlagIDs(
                {
                    ECSWarningWord1FlagID::DiodeOverTemperature,
                } );

                {
                    if ( ContainsAny( component, ECSWarningWord1FlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::DCLinkShoreChargingDiodeTemperatureHighWarning, subCode );
                    }
                }
            }

            // DC-Link Shore Charging Diode Temperature High
            {
                constexpr ECSFaultFlags ECSFaultFlagIDs(
                {
                    ECSFaultFlagID::DiodeOverTemperature,
                } );

                {
                    if ( ContainsAny( component, ECSFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::DCLinkShoreChargingDiodeTemperatureHigh, subCode );
                    }
                }
            }

        } while ( cycler.Next() );

        // Not supported for Danfoss:
        // - Shore Charging High Voltage Contactors Underconnected
    }

}
