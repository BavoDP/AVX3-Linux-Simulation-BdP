


///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ErrorAndNotificationsGen/Source/ErrorAndNotificationsGen.py
/// XML Model:
///     BuildTools/CodeGen/ErrorAndNotificationsGen/Source/ErrorAndNotificationsCodeModel.py
/// Generator Command Line:
///     -t ../Common/Templates/OptionalErrorCheckers.cpp.tmpl -o Source/Generated/InTechErrorCheckers.cpp -d ../../Platform/AVX3Types/Definitions/Types.xml,../../Platform/HJTypes/Definitions/Types.xml,../../Platform/XCTypes/Definitions/Types.xml -D origin=InTech ../../Platform/AVX3NotificationDefinitions/ElectricalSystemErrorsAndNotifications.xml
///
/// $generated
///

#include "InTechErrors.h"
#include "Generated/ElectricalSystemErrorControllerData.h"

#include "InTechCCLTypes/Types.h"

using namespace HamJet::Types::InTechCCLTypes;
using namespace HamJet::Models::System::InTech;

using namespace AVX3;
using namespace AVX3::InTechErrors;
using namespace HamJet::Types;

using HamJet::Types::AVX3Types::ElectricalSystemErrorID;

// The full set of InTech faults checked by this implementation, partitioned by cycler.
// Required for masking Errors using the OtherCheckedFault method.
// Also useful for auditing.
namespace Checked
{
    namespace ShoreChargingInlet
    {
        constexpr CCLErrorNumber CCLErrorNumbers[]
        {
            CCLErrorNumber::ACUnintendedUnlockpermisson,
            CCLErrorNumber::BCBNotSucessful,
            CCLErrorNumber::CHARGINGCANComIntermitted,
            CCLErrorNumber::CMSCommunicationIntermitted,
            CCLErrorNumber::CPValueOutOfRange,
            CCLErrorNumber::CertificateIssue,
            CCLErrorNumber::CommnicationIncompatible,
            CCLErrorNumber::CommunicationIntermitted,
            CCLErrorNumber::DutyCycleStartUpIssue,
            CCLErrorNumber::EVSEIncompatible,
            CCLErrorNumber::EmergencyDisconnectReceived,
            CCLErrorNumber::ExternalSwitchFailure,
            CCLErrorNumber::HLCProtocolIssue,
            CCLErrorNumber::HVReadyTimeout,
            CCLErrorNumber::HVSWStartupError,
            CCLErrorNumber::HVSWTimeout,
            CCLErrorNumber::IsolationError,
            CCLErrorNumber::IsolationTimeout,
            CCLErrorNumber::LockError,
            CCLErrorNumber::LockLost,
            CCLErrorNumber::LockingNotPossible,
            CCLErrorNumber::LostOfHvReady,
            CCLErrorNumber::MaxVoltageIncompatible,
            CCLErrorNumber::MinCurrentIncompatible,
            CCLErrorNumber::MinVoltageIncompatible,
            CCLErrorNumber::MissingChargePermission,
            CCLErrorNumber::MissingCpSignal,
            CCLErrorNumber::MissingDCHighLevelCommunication,
            CCLErrorNumber::MissingEVMaxCurrent,
            CCLErrorNumber::MissingEVMaxVoltage,
            CCLErrorNumber::MissingEVSELimits,
            CCLErrorNumber::MissingLockPermission,
            CCLErrorNumber::NormalShutdownTimeout,
            CCLErrorNumber::PPMeasuringError,
            CCLErrorNumber::PaymentIncompatible,
            CCLErrorNumber::PlugNotDetected,
            CCLErrorNumber::PreChargeError,
            CCLErrorNumber::ReverseCurrentFlowOverLimit,
            CCLErrorNumber::S2OpenRequestReceived,
            CCLErrorNumber::SECCError,
            CCLErrorNumber::SLACCommunicationError,
            CCLErrorNumber::SafeStateApplStateError,
            CCLErrorNumber::SafeStateCPPlugCtrl,
            CCLErrorNumber::SafeStateE2EProtectionCRC,
            CCLErrorNumber::SafeStateE2EProtectionSEQ,
            CCLErrorNumber::SafeStateEmergencyDisconnect,
            CCLErrorNumber::SafeStateInletCtrl,
            CCLErrorNumber::SafeStateInterlockCtrl,
            CCLErrorNumber::SafeStateNegativeCurrentWhileCharging,
            CCLErrorNumber::SafeStateNoLockWhileHV,
            CCLErrorNumber::SafeStateNoPlugWhileCharging,
            CCLErrorNumber::SafeStateOutDatedBootloader,
            CCLErrorNumber::SafeStateOvercurrent,
            CCLErrorNumber::SafeStateOvertemp,
            CCLErrorNumber::SafeStateOvervoltage,
            CCLErrorNumber::SafeStateParamCheck,
            CCLErrorNumber::SafeStatePlatformOvertemperature,
            CCLErrorNumber::SafeStateSafetySupervisor,
            CCLErrorNumber::SafeStateSwitchCtrl,
            CCLErrorNumber::SafeStateTempCtrl,
            CCLErrorNumber::SafeStateUndervoltage,
            CCLErrorNumber::SignalNotAvailable,
            CCLErrorNumber::StopReceivedByCommunication,
            CCLErrorNumber::SwitchNotClosedWhileCharging,
            CCLErrorNumber::TemperatureToHigh,
            CCLErrorNumber::UnknownACTemperature,
            CCLErrorNumber::UnknownChargingCurrent,
            CCLErrorNumber::UnknownDCTemperature,
            CCLErrorNumber::UnknownEVSOC,
            CCLErrorNumber::UnknownInletVoltage,
            CCLErrorNumber::UnknownStatemachineState,
            CCLErrorNumber::UnknownSwitchState,
            CCLErrorNumber::UnknownVehicleVoltage,
            CCLErrorNumber::UnlockPermissionFailure,
            CCLErrorNumber::VCUCANComIntermitted,
            CCLErrorNumber::VDV261CommunicationIssue,
            CCLErrorNumber::WeldingSequenceError,
            CCLErrorNumber::WeldingTimeout,
        };

        constexpr EVSEStatus EVSEStatuss[]
        {
            EVSEStatus::EVSEEmergencyShutdown,
            EVSEStatus::EVSEMalfunction,
        };

    }

}

void ElectricalSystemErrorControllerData::CheckInTechErrors()
{
    // ShoreCharging:
    {
        ShoreChargingInletCycler cycler;
        do
        {
            const auto* pcomponent = Find( cycler );
            if ( pcomponent == nullptr )
            {
                continue;
            }
            const auto& component = *pcomponent;
            const auto subCode = cycler.ErrorSubCode().Key();
            // Shore Charge Controller Software
            {
                constexpr CCLErrorNumber CCLErrorNumbers
                {
                    CCLErrorNumber::UnknownStatemachineState,
                };

                {
                    if ( ContainsAny( component, CCLErrorNumbers ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ShoreChargeControllerSoftware, subCode );
                    }
                }
            }

            // Shore Charge Controller To Vehicle Communications Lost
            {
                constexpr CCLErrorNumber CCLErrorNumbers
                {
                    CCLErrorNumber::VCUCANComIntermitted,
                };

                {
                    bool isPresent = false;

                    isPresent = isPresent || ContainsAny( component, CCLErrorNumbers );
                    isPresent = isPresent || component.NoComms();

                    if ( isPresent )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ShoreChargeControllerToVehicleCommunicationsLost, subCode );
                    }
                }
            }

            // Shore Charger Communication Fault
            {
                constexpr CCLErrorNumber CCLErrorNumbers
                {
                    CCLErrorNumber::StopReceivedByCommunication,
                };

                {
                    if ( ContainsAny( component, CCLErrorNumbers ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ShoreChargerCommunicationFault, subCode );
                    }
                }
            }

            // Shore Charger Denied Restart Request
            {
                constexpr CCLErrorNumber CCLErrorNumbers
                {
                    CCLErrorNumber::BCBNotSucessful,
                };

                {
                    if ( ContainsAny( component, CCLErrorNumbers ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ShoreChargerDeniedRestartRequest, subCode );
                    }
                }
            }

            // Shore Charger Incompatible
            {
                constexpr CCLErrorNumber CCLErrorNumbers
                {
                    CCLErrorNumber::EVSEIncompatible,
                };

                {
                    if ( ContainsAny( component, CCLErrorNumbers ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ShoreChargerIncompatible, subCode );
                    }
                }
            }

            // Shore Charger Incompatible: Minimum Current
            {
                constexpr CCLErrorNumber CCLErrorNumbers
                {
                    CCLErrorNumber::MinCurrentIncompatible,
                };

                {
                    if ( ContainsAny( component, CCLErrorNumbers ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ShoreChargerIncompatibleMinimumCurrent, subCode );
                    }
                }
            }

            // Shore Charger Incompatible: Minimum Voltage
            {
                constexpr CCLErrorNumber CCLErrorNumbers
                {
                    CCLErrorNumber::MinVoltageIncompatible,
                };

                {
                    if ( ContainsAny( component, CCLErrorNumbers ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ShoreChargerIncompatibleMinimumVoltage, subCode );
                    }
                }
            }

            // Shore Charger Incompatible: Maximum Voltage
            {
                constexpr CCLErrorNumber CCLErrorNumbers
                {
                    CCLErrorNumber::MaxVoltageIncompatible,
                };

                {
                    if ( ContainsAny( component, CCLErrorNumbers ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ShoreChargerIncompatibleMaximumVoltage, subCode );
                    }
                }
            }

            // Shore Charger Initiated Shutdown
            {
                constexpr CCLErrorNumber CCLErrorNumbers
                {
                    CCLErrorNumber::S2OpenRequestReceived,
                };

                constexpr EVSEStatus EVSEStatuss
                {
                    EVSEStatus::EVSEEmergencyShutdown,
                };

                {
                    bool isPresent = false;

                    isPresent = isPresent || ContainsAny( component, CCLErrorNumbers );
                    isPresent = isPresent || ContainsAny( component, EVSEStatuss );

                    if ( isPresent )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ShoreChargerInitiatedShutdown, subCode );
                    }
                }
            }

            // Shore Charger Isolation Timeout
            {
                constexpr CCLErrorNumber CCLErrorNumbers
                {
                    CCLErrorNumber::IsolationTimeout,
                };

                {
                    if ( ContainsAny( component, CCLErrorNumbers ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ShoreChargerIsolationTimeout, subCode );
                    }
                }
            }

            // Shore Charger Reports Fault
            {
                constexpr CCLErrorNumber CCLErrorNumbers
                {
                    CCLErrorNumber::SECCError,
                };

                constexpr EVSEStatus EVSEStatuss
                {
                    EVSEStatus::EVSEMalfunction,
                };

                {
                    bool isPresent = false;

                    isPresent = isPresent || ContainsAny( component, CCLErrorNumbers );
                    isPresent = isPresent || ContainsAny( component, EVSEStatuss );

                    if ( isPresent )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ShoreChargerReportsFault, subCode );
                    }
                }
            }

            // Shore Charger Reports Isolation Fault
            {
                constexpr CCLErrorNumber CCLErrorNumbers
                {
                    CCLErrorNumber::IsolationError,
                };

                {
                    if ( ContainsAny( component, CCLErrorNumbers ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ShoreChargerReportsIsolationFault, subCode );
                    }
                }
            }

            // Shore Charging AC Temperature Sensor
            {
                constexpr CCLErrorNumber CCLErrorNumbers
                {
                    CCLErrorNumber::UnknownACTemperature,
                };

                {
                    if ( ContainsAny( component, CCLErrorNumbers ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ShoreChargingACTemperatureSensor, subCode );
                    }
                }
            }

            // Shore Charging Current Sensor
            {
                constexpr CCLErrorNumber CCLErrorNumbers
                {
                    CCLErrorNumber::UnknownChargingCurrent,
                };

                {
                    if ( ContainsAny( component, CCLErrorNumbers ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ShoreChargingCurrentSensor, subCode );
                    }
                }
            }

            // Shore Charging DC Temperature Sensor
            {
                constexpr CCLErrorNumber CCLErrorNumbers
                {
                    CCLErrorNumber::UnknownDCTemperature,
                };

                {
                    if ( ContainsAny( component, CCLErrorNumbers ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ShoreChargingDCTemperatureSensor, subCode );
                    }
                }
            }

            // Shore Charging DC-Link Voltage Sensor
            {
                constexpr CCLErrorNumber CCLErrorNumbers
                {
                    CCLErrorNumber::UnknownVehicleVoltage,
                };

                {
                    if ( ContainsAny( component, CCLErrorNumbers ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ShoreChargingDCLinkVoltageSensor, subCode );
                    }
                }
            }

            // Shore Charging Emergency Stop Activated
            {
                constexpr CCLErrorNumber CCLErrorNumbers
                {
                    CCLErrorNumber::EmergencyDisconnectReceived,
                };

                {
                    if ( ContainsAny( component, CCLErrorNumbers ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ShoreChargingEmergencyStopActivated, subCode );
                    }
                }
            }

            // Shore Charging Failed To Establish DC-Only High-Level Communication
            {
                constexpr CCLErrorNumber CCLErrorNumbers
                {
                    CCLErrorNumber::MissingDCHighLevelCommunication,
                };

                {
                    if ( ContainsAny( component, CCLErrorNumbers ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ShoreChargingFailedToEstablishDCOnlyHighLevelCommunication, subCode );
                    }
                }
            }

            // Shore Charging High Voltage Contactor Fault
            {
                constexpr CCLErrorNumber CCLErrorNumbers
                {
                    CCLErrorNumber::HVSWTimeout,
                };

                {
                    if ( ContainsAny( component, CCLErrorNumbers ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ShoreChargingHighVoltageContactorFault, subCode );
                    }
                }
            }

            // Shore Charging High Voltage Contactor Feedback
            {
                constexpr CCLErrorNumber CCLErrorNumbers[]
                {
                    CCLErrorNumber::ExternalSwitchFailure,
                    CCLErrorNumber::UnknownSwitchState,
                };

                {
                    if ( ContainsAny( component, CCLErrorNumbers ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ShoreChargingHighVoltageContactorFeedback, subCode );
                    }
                }
            }

            // Shore Charging High Voltage Contactor Not Open
            {
                constexpr CCLErrorNumber CCLErrorNumbers
                {
                    CCLErrorNumber::HVSWStartupError,
                };

                {
                    if ( ContainsAny( component, CCLErrorNumbers ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ShoreChargingHighVoltageContactorNotOpen, subCode );
                    }
                }
            }

            // Shore Charging High Voltage Contactor Opened While Charging
            {
                constexpr CCLErrorNumber CCLErrorNumbers
                {
                    CCLErrorNumber::SwitchNotClosedWhileCharging,
                };

                {
                    if ( ContainsAny( component, CCLErrorNumbers ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ShoreChargingHighVoltageContactorOpenedWhileCharging, subCode );
                    }
                }
            }

            // Shore Charging High Voltage System Not Ready
            {
                constexpr CCLErrorNumber CCLErrorNumbers[]
                {
                    CCLErrorNumber::HVReadyTimeout,
                    CCLErrorNumber::LostOfHvReady,
                };

                {
                    if ( ContainsAny( component, CCLErrorNumbers ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ShoreChargingHighVoltageSystemNotReady, subCode );
                    }
                }
            }

            // Shore Charging High-Level Communication Fault
            {
                constexpr CCLErrorNumber CCLErrorNumbers[]
                {
                    CCLErrorNumber::CMSCommunicationIntermitted,
                    CCLErrorNumber::CertificateIssue,
                    CCLErrorNumber::CommunicationIntermitted,
                    CCLErrorNumber::DutyCycleStartUpIssue,
                    CCLErrorNumber::HLCProtocolIssue,
                    CCLErrorNumber::SLACCommunicationError,
                    CCLErrorNumber::VDV261CommunicationIssue,
                };

                {
                    if ( ContainsAny( component, CCLErrorNumbers ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ShoreChargingHighLevelCommunicationFault, subCode );
                    }
                }
            }

            // Shore Charging High-Level Communication Incompatible
            {
                constexpr CCLErrorNumber CCLErrorNumbers
                {
                    CCLErrorNumber::CommnicationIncompatible,
                };

                {
                    if ( ContainsAny( component, CCLErrorNumbers ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ShoreChargingHighLevelCommunicationIncompatible, subCode );
                    }
                }
            }

            // Shore Charging Inappropriate AC Unlock Permisson
            {
                constexpr CCLErrorNumber CCLErrorNumbers[]
                {
                    CCLErrorNumber::ACUnintendedUnlockpermisson,
                    CCLErrorNumber::UnlockPermissionFailure,
                };

                {
                    if ( ContainsAny( component, CCLErrorNumbers ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ShoreChargingInappropriateACUnlockPermisson, subCode );
                    }
                }
            }

            // Shore Charging Inlet Voltage Sensor
            {
                constexpr CCLErrorNumber CCLErrorNumbers
                {
                    CCLErrorNumber::UnknownInletVoltage,
                };

                {
                    if ( ContainsAny( component, CCLErrorNumbers ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ShoreChargingInletVoltageSensor, subCode );
                    }
                }
            }

            // Shore Charging Lock Feedback Measurement
            {
                constexpr CCLErrorNumber CCLErrorNumbers
                {
                    CCLErrorNumber::LockError,
                };

                {
                    if ( ContainsAny( component, CCLErrorNumbers ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ShoreChargingLockFeedbackMeasurement, subCode );
                    }
                }
            }

            // Shore Charging Lock Fault
            {
                constexpr CCLErrorNumber CCLErrorNumbers
                {
                    CCLErrorNumber::LockingNotPossible,
                };

                {
                    bool isPresent = false;

                    isPresent = isPresent || ContainsAny( component, CCLErrorNumbers );
                    isPresent = isPresent || component.LockFault();

                    if ( isPresent )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ShoreChargingLockFault, subCode );
                    }
                }
            }

            // Shore Charging Lock Opened While Locked
            {
                constexpr CCLErrorNumber CCLErrorNumbers
                {
                    CCLErrorNumber::LockLost,
                };

                {
                    if ( ContainsAny( component, CCLErrorNumbers ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ShoreChargingLockOpenedWhileLocked, subCode );
                    }
                }
            }

            // Shore Charging Low-Level Communication Fault
            {
                constexpr CCLErrorNumber CCLErrorNumbers
                {
                    CCLErrorNumber::CPValueOutOfRange,
                };

                {
                    if ( ContainsAny( component, CCLErrorNumbers ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ShoreChargingLowLevelCommunicationFault, subCode );
                    }
                }
            }

            // Shore Charging Missing Lock Permission
            {
                constexpr CCLErrorNumber CCLErrorNumbers
                {
                    CCLErrorNumber::MissingLockPermission,
                };

                {
                    if ( ContainsAny( component, CCLErrorNumbers ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ShoreChargingMissingLockPermission, subCode );
                    }
                }
            }

            // Shore Charging Missing Shore Charger Limits
            {
                constexpr CCLErrorNumber CCLErrorNumbers
                {
                    CCLErrorNumber::MissingEVSELimits,
                };

                {
                    if ( ContainsAny( component, CCLErrorNumbers ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ShoreChargingMissingShoreChargerLimits, subCode );
                    }
                }
            }

            // Shore Charging Missing Vehicle Parameters
            {
                constexpr CCLErrorNumber CCLErrorNumbers[]
                {
                    CCLErrorNumber::MissingEVMaxCurrent,
                    CCLErrorNumber::MissingEVMaxVoltage,
                    CCLErrorNumber::UnknownEVSOC,
                };

                {
                    if ( ContainsAny( component, CCLErrorNumbers ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ShoreChargingMissingVehicleParameters, subCode );
                    }
                }
            }

            // Shore Charging Normal Shutdown Timeout
            {
                constexpr CCLErrorNumber CCLErrorNumbers
                {
                    CCLErrorNumber::NormalShutdownTimeout,
                };

                {
                    if ( ContainsAny( component, CCLErrorNumbers ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ShoreChargingNormalShutdownTimeout, subCode );
                    }
                }
            }

            // Shore Charging Permission Revoked While Closing High Voltage Contactors
            {
                constexpr CCLErrorNumber CCLErrorNumbers
                {
                    CCLErrorNumber::MissingChargePermission,
                };

                {
                    if ( ContainsAny( component, CCLErrorNumbers ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ShoreChargingPermissionRevokedWhileClosingHighVoltageContactors, subCode );
                    }
                }
            }

            // Shore Charging Plug Fault
            {
                {
                    if ( component.PlugFault() )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ShoreChargingPlugFault, subCode );
                    }
                }
            }

            // Shore Charging Plug Removed While Charging
            {
                constexpr CCLErrorNumber CCLErrorNumbers
                {
                    CCLErrorNumber::PlugNotDetected,
                };

                {
                    if ( ContainsAny( component, CCLErrorNumbers ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ShoreChargingPlugRemovedWhileCharging, subCode );
                    }
                }
            }

            // Shore Charging Plug Temperature High
            {
                constexpr CCLErrorNumber CCLErrorNumbers
                {
                    CCLErrorNumber::TemperatureToHigh,
                };

                {
                    if ( ContainsAny( component, CCLErrorNumbers ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ShoreChargingPlugTemperatureHigh, subCode );
                    }
                }
            }

            // Shore Charging Proximity Pilot Invalid
            {
                constexpr CCLErrorNumber CCLErrorNumbers
                {
                    CCLErrorNumber::PPMeasuringError,
                };

                {
                    if ( ContainsAny( component, CCLErrorNumbers ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ShoreChargingProximityPilotInvalid, subCode );
                    }
                }
            }

            // Shore Charging Reverse Current
            {
                constexpr CCLErrorNumber CCLErrorNumbers
                {
                    CCLErrorNumber::ReverseCurrentFlowOverLimit,
                };

                {
                    if ( ContainsAny( component, CCLErrorNumbers ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ShoreChargingReverseCurrent, subCode );
                    }
                }
            }

            // Shore Charging Safety Shutdown: Unspecified
            {
                {
                    if ( component.InSafeStateWithNoRecognisedError() )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ShoreChargingSafetyShutdownUnspecified, subCode );
                    }
                }
            }

            // Shore Charging Safety Shutdown: Charge Pilot
            {
                constexpr CCLErrorNumber CCLErrorNumbers
                {
                    CCLErrorNumber::SafeStateCPPlugCtrl,
                };

                {
                    if ( ContainsAny( component, CCLErrorNumbers ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ShoreChargingSafetyShutdownChargePilot, subCode );
                    }
                }
            }

            // Shore Charging Safety Shutdown: Controller Current Draw
            {
                constexpr CCLErrorNumber CCLErrorNumbers
                {
                    CCLErrorNumber::SafeStateOvercurrent,
                };

                {
                    if ( ContainsAny( component, CCLErrorNumbers ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ShoreChargingSafetyShutdownControllerCurrentDraw, subCode );
                    }
                }
            }

            // Shore Charging Safety Shutdown: Controller Power Supply Voltage High
            {
                constexpr CCLErrorNumber CCLErrorNumbers
                {
                    CCLErrorNumber::SafeStateOvervoltage,
                };

                {
                    if ( ContainsAny( component, CCLErrorNumbers ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ShoreChargingSafetyShutdownControllerPowerSupplyVoltageHigh, subCode );
                    }
                }
            }

            // Shore Charging Safety Shutdown: Controller Power Supply Voltage Low
            {
                constexpr CCLErrorNumber CCLErrorNumbers
                {
                    CCLErrorNumber::SafeStateUndervoltage,
                };

                {
                    if ( ContainsAny( component, CCLErrorNumbers ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ShoreChargingSafetyShutdownControllerPowerSupplyVoltageLow, subCode );
                    }
                }
            }

            // Shore Charging Safety Shutdown: Controller Setup
            {
                constexpr CCLErrorNumber CCLErrorNumbers[]
                {
                    CCLErrorNumber::SafeStateOutDatedBootloader,
                    CCLErrorNumber::SafeStateParamCheck,
                };

                {
                    if ( ContainsAny( component, CCLErrorNumbers ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ShoreChargingSafetyShutdownControllerSetup, subCode );
                    }
                }
            }

            // Shore Charging Safety Shutdown: Controller Software
            {
                constexpr CCLErrorNumber CCLErrorNumbers[]
                {
                    CCLErrorNumber::SafeStateApplStateError,
                    CCLErrorNumber::SafeStateSafetySupervisor,
                };

                {
                    if ( ContainsAny( component, CCLErrorNumbers ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ShoreChargingSafetyShutdownControllerSoftware, subCode );
                    }
                }
            }

            // Shore Charging Safety Shutdown: Controller Temperature High
            {
                constexpr CCLErrorNumber CCLErrorNumbers
                {
                    CCLErrorNumber::SafeStatePlatformOvertemperature,
                };

                {
                    if ( ContainsAny( component, CCLErrorNumbers ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ShoreChargingSafetyShutdownControllerTemperatureHigh, subCode );
                    }
                }
            }

            // Shore Charging Safety Shutdown: DC Temperature Sensor
            {
                constexpr CCLErrorNumber CCLErrorNumbers
                {
                    CCLErrorNumber::SafeStateTempCtrl,
                };

                {
                    if ( ContainsAny( component, CCLErrorNumbers ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ShoreChargingSafetyShutdownDCTemperatureSensor, subCode );
                    }
                }
            }

            // Shore Charging Safety Shutdown: Emergency Stop Activated
            {
                constexpr CCLErrorNumber CCLErrorNumbers
                {
                    CCLErrorNumber::SafeStateEmergencyDisconnect,
                };

                {
                    if ( ContainsAny( component, CCLErrorNumbers ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ShoreChargingSafetyShutdownEmergencyStopActivated, subCode );
                    }
                }
            }

            // Shore Charging Safety Shutdown: Hardware Interlock
            {
                constexpr CCLErrorNumber CCLErrorNumbers
                {
                    CCLErrorNumber::SafeStateInterlockCtrl,
                };

                {
                    if ( ContainsAny( component, CCLErrorNumbers ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ShoreChargingSafetyShutdownHardwareInterlock, subCode );
                    }
                }
            }

            // Shore Charging Safety Shutdown: High Voltage Contactor
            {
                constexpr CCLErrorNumber CCLErrorNumbers
                {
                    CCLErrorNumber::SafeStateSwitchCtrl,
                };

                {
                    if ( ContainsAny( component, CCLErrorNumbers ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ShoreChargingSafetyShutdownHighVoltageContactor, subCode );
                    }
                }
            }

            // Shore Charging Safety Shutdown: Lock
            {
                constexpr CCLErrorNumber CCLErrorNumbers
                {
                    CCLErrorNumber::SafeStateInletCtrl,
                };

                {
                    if ( ContainsAny( component, CCLErrorNumbers ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ShoreChargingSafetyShutdownLock, subCode );
                    }
                }
            }

            // Shore Charging Safety Shutdown: Plug Removed
            {
                constexpr CCLErrorNumber CCLErrorNumbers
                {
                    CCLErrorNumber::SafeStateNoPlugWhileCharging,
                };

                {
                    if ( ContainsAny( component, CCLErrorNumbers ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ShoreChargingSafetyShutdownPlugRemoved, subCode );
                    }
                }
            }

            // Shore Charging Safety Shutdown: Potentially Unlocked Plug With High Voltage Contactors Closed
            {
                constexpr CCLErrorNumber CCLErrorNumbers
                {
                    CCLErrorNumber::SafeStateNoLockWhileHV,
                };

                {
                    if ( ContainsAny( component, CCLErrorNumbers ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ShoreChargingSafetyShutdownPotentiallyUnlockedPlugWithHighVoltageContactorsClosed, subCode );
                    }
                }
            }

            // Shore Charging Safety Shutdown: Reverse Current
            {
                constexpr CCLErrorNumber CCLErrorNumbers
                {
                    CCLErrorNumber::SafeStateNegativeCurrentWhileCharging,
                };

                {
                    if ( ContainsAny( component, CCLErrorNumbers ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ShoreChargingSafetyShutdownReverseCurrent, subCode );
                    }
                }
            }

            // Shore Charging Safety Shutdown: Temperature High
            {
                constexpr CCLErrorNumber CCLErrorNumbers
                {
                    CCLErrorNumber::SafeStateOvertemp,
                };

                {
                    if ( ContainsAny( component, CCLErrorNumbers ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ShoreChargingSafetyShutdownTemperatureHigh, subCode );
                    }
                }
            }

            // Shore Charging Safety Shutdown: Vessel Controller Comms
            {
                constexpr CCLErrorNumber CCLErrorNumbers[]
                {
                    CCLErrorNumber::SafeStateE2EProtectionCRC,
                    CCLErrorNumber::SafeStateE2EProtectionSEQ,
                };

                {
                    if ( ContainsAny( component, CCLErrorNumbers ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ShoreChargingSafetyShutdownVesselControllerComms, subCode );
                    }
                }
            }

            // Shore Charging Unexpected Error
            {
                constexpr CCLErrorNumber CCLErrorNumbers[]
                {
                    CCLErrorNumber::CHARGINGCANComIntermitted,
                    CCLErrorNumber::MissingCpSignal,
                    CCLErrorNumber::PaymentIncompatible,
                    CCLErrorNumber::PreChargeError,
                    CCLErrorNumber::SignalNotAvailable,
                };

                {
                    if ( ContainsAny( component, CCLErrorNumbers ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ShoreChargingUnexpectedError, subCode );
                    }
                }
            }

            // Shore Charging Welding Detection Sequence Failed
            {
                constexpr CCLErrorNumber CCLErrorNumbers[]
                {
                    CCLErrorNumber::WeldingSequenceError,
                    CCLErrorNumber::WeldingTimeout,
                };

                {
                    if ( ContainsAny( component, CCLErrorNumbers ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ShoreChargingWeldingDetectionSequenceFailed, subCode );
                    }
                }
            }

        } while ( cycler.Next() );

    }

}
