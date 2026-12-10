/// MainAreaSTM state machine implementation.  Implements all
/// of the transitions and state changes for this state machine.


///


/// Automagically generated - Do not edit!


///


/// Generator:


///     BuildTools/CodeGen/FSMGen/Source/FSMGen.py


/// XML Model:


///     BuildTools/CodeGen/FSMGen/Source/FSMModel.py


/// Generator Command Line:


///     -m MainAreaSTM -o Source/Generated/BaseMainAreaSTM.cpp -t ../../BuildTools/CodeGen/FSMGen/Templates/FlatFSM.cpp.tmpl Source/MainAreaSTM.mdxml


///


/// $generated


///


//Includes


#include "BaseMainAreaSTM.h"
// Defines


namespace AVX3 {
    // Types


    // External data


    // Local data


    // Constant data


    // Global data


    // Macros


    // External Functions


    // Local Functions


    void BaseMainAreaSTM::EnterMenuAlarm()

    {
        if (_state == State::MenuMain)

        {
            SetState(State::MenuAlarm);
        }
        else
        {
            // In some other state


        }
    }
    void BaseMainAreaSTM::EnterMenuSystem()

    {
        if (_state == State::MenuMain)

        {
            SetState(State::MenuSystem);
        }
        else
        {
            // In some other state


        }
    }
    void BaseMainAreaSTM::EnterWifiSettings()

    {
        if (_state == State::MenuSystem)

        {
            SetState(State::WifiSettings);
        }
        else
        {
            // In some other state


        }
    }
    void BaseMainAreaSTM::BackPressed()

    {
        if (_state == State::PropulsionLineDiagnosticMenu)

        {
            SetState(State::MenuDiagnostic);
        }
        else if (_state == State::PropulsionLineDiagnosticSubMenu)

        {
            SetState(State::PropulsionLineDiagnosticMenu);
        }
        else if (_state == State::PropulsionLineDiagnosticList)

        {
            SetState(State::PropulsionLineDiagnosticSubMenu);
        }
        else if (_state == State::ShoreCharging)

        {
            SetState(State::MenuAdjustments);
        }
        else if (_state == State::UnitReplacementUnavailable)

        {
            SetState(State::RepairMenu);
        }
        else if (_state == State::BackupControlConfirmation)

        {
            if (!Participating())
            {
                if (InExternalProgramming())
                {
                    SetState(State::HomeWifiSettings);
                }
                else
                {
                    SetState(State::HomeNotParticipating);
                }
            }
            else
            {
                if (!OutOfInitialWait())
                {
                    SetState(State::HomeNotParticipating);
                }
                else
                {
                    if (RemoteBackupControllerIsActive())
                    {
                        if (InControl())
                        {
                            SetState(State::RemoteBackupInControlFeedback);
                        }
                        else
                        {
                            SetState(State::RemoteBackupNotInControlFeedback);
                        }
                    }
                    else
                    {
                        if (AnyNotInRemote())
                        {
                            SetState(State::HomeNotInRemote);
                        }
                        else
                        {
                            if (ControlMethodIsDirectSurface())
                            {
                                if (InControl())
                                {
                                    if (ControlSetTypeIsThreeAxis())
                                    {
                                        SetState(State::ThreeAxisHomeInControlFeedback);
                                    }
                                    else
                                    {
                                        if (UseWithBatteryScreen())
                                        {
                                            SetState(State::HomeInControlFeedbackWithBattery);
                                        }
                                        else
                                        {
                                            SetState(State::HomeInControlFeedback);
                                        }
                                    }
                                }
                                else
                                {
                                    if (ControlSetTypeIsThreeAxis())
                                    {
                                        SetState(State::ThreeAxisHomeNotInControl);
                                    }
                                    else
                                    {
                                        SetState(State::HomeNotInControl);
                                    }
                                }
                            }
                            else
                            {
                                if (IsTrackingSetPoint())
                                {
                                    if (ControlModeIsHeadingAndVelocity())
                                    {
                                        SetState(State::HomeHeadingAndVelocity);
                                    }
                                    else
                                    {
                                        if (ControlModeIsVirtualAnchor())
                                        {
                                            if (ControlActionIsHolding())
                                            {
                                                SetState(State::HomeVirtualAnchor);
                                            }
                                            else
                                            {
                                                SetState(State::HomeSetPointTracking);
                                            }
                                        }
                                        else
                                        {
                                            SetState(State::HomeSetPointTracking);
                                        }
                                    }
                                }
                                else
                                {
                                    SetState(State::HomeNotTracking);
                                }
                            }
                        }
                    }
                }
            }
        }
        else if (_state == State::BackupControlHelp)

        {
            SetState(State::BackupControlConfirmation);
        }
        else if (_state == State::ClearElectricalSystemFaultsConfirmation)

        {
            SetState(State::MenuAlarm);
        }
        else if (_state == State::Adjustment)

        {
            if (AdjustmentsMenuIsDisabled())
            {
                if (!Participating())
                {
                    if (InExternalProgramming())
                    {
                        SetState(State::HomeWifiSettings);
                    }
                    else
                    {
                        SetState(State::HomeNotParticipating);
                    }
                }
                else
                {
                    if (!OutOfInitialWait())
                    {
                        SetState(State::HomeNotParticipating);
                    }
                    else
                    {
                        if (RemoteBackupControllerIsActive())
                        {
                            if (InControl())
                            {
                                SetState(State::RemoteBackupInControlFeedback);
                            }
                            else
                            {
                                SetState(State::RemoteBackupNotInControlFeedback);
                            }
                        }
                        else
                        {
                            if (AnyNotInRemote())
                            {
                                SetState(State::HomeNotInRemote);
                            }
                            else
                            {
                                if (ControlMethodIsDirectSurface())
                                {
                                    if (InControl())
                                    {
                                        if (ControlSetTypeIsThreeAxis())
                                        {
                                            SetState(State::ThreeAxisHomeInControlFeedback);
                                        }
                                        else
                                        {
                                            if (UseWithBatteryScreen())
                                            {
                                                SetState(State::HomeInControlFeedbackWithBattery);
                                            }
                                            else
                                            {
                                                SetState(State::HomeInControlFeedback);
                                            }
                                        }
                                    }
                                    else
                                    {
                                        if (ControlSetTypeIsThreeAxis())
                                        {
                                            SetState(State::ThreeAxisHomeNotInControl);
                                        }
                                        else
                                        {
                                            SetState(State::HomeNotInControl);
                                        }
                                    }
                                }
                                else
                                {
                                    if (IsTrackingSetPoint())
                                    {
                                        if (ControlModeIsHeadingAndVelocity())
                                        {
                                            SetState(State::HomeHeadingAndVelocity);
                                        }
                                        else
                                        {
                                            if (ControlModeIsVirtualAnchor())
                                            {
                                                if (ControlActionIsHolding())
                                                {
                                                    SetState(State::HomeVirtualAnchor);
                                                }
                                                else
                                                {
                                                    SetState(State::HomeSetPointTracking);
                                                }
                                            }
                                            else
                                            {
                                                SetState(State::HomeSetPointTracking);
                                            }
                                        }
                                    }
                                    else
                                    {
                                        SetState(State::HomeNotTracking);
                                    }
                                }
                            }
                        }
                    }
                }
            }
            else
            {
                SetState(State::AdjustmentList);
            }
        }
        else if (_state == State::DiagnosticList)

        {
            SetState(State::DiagnosticSubMenu);
        }
        else if (_state == State::DiagnosticSubMenu)

        {
            SetState(State::MenuDiagnostic);
        }
        else if (_state == State::MenuDiagnostic)

        {
            SetState(State::MenuMain);
        }
        else if (_state == State::AutomaticSoftwareUpdateWarning)

        {
            FinishSupportOperation();
            SetState(State::SoftwareCompatibility);
        }
        else if (_state == State::RetrySoftwareCompatibility)

        {
            SetState(State::UnitReplacement);
        }
        else if (_state == State::RetryAutomaticSoftwareUpdateWarning)

        {
            FinishSupportOperation();
            SetState(State::RetrySoftwareCompatibility);
        }
        else if (_state == State::SupportPasscodeForSystemRecovery)

        {
            SetState(State::RepairMenu);
        }
        else if (_state == State::JetSetup)

        {
            SetState(State::JetSetupProcedureList);
        }
        else if (_state == State::JetSetupSummary)

        {
            SetState(State::JetSetupProcedureList);
        }
        else if (_state == State::JetSetupWarning)

        {
            SetState(State::JetSetupProcedureList);
        }
        else if (_state == State::JetSetupProcedureList)

        {
            SetState(State::PropulsionSettingCategoryList);
        }
        else if (_state == State::AutomaticSoftwareUpdateWarning)

        {
            SetState(State::SoftwareCompatibility);
        }
        else if (_state == State::SupportPasscodeForAutomaticSoftwareUpdate)

        {
            SetState(State::SoftwareCompatibility);
        }
        else if (_state == State::SoftwareCompatibility)

        {
            SetState(State::RepairMenu);
        }
        else if (_state == State::ReplacementConfirmationWarning)

        {
            FinishSupportOperation();
            SetState(State::ReplacementConfirmationList);
        }
        else if (_state == State::SupportPasscodeForReplacementConfirmation)

        {
            SetState(State::ReplacementConfirmationList);
        }
        else if (_state == State::SupportPasscodeForNTUCANTermination)

        {
            SetState(State::MenuSystem);
        }
        else if (_state == State::ReplacementConfirmationProgress)

        {
            SetState(State::ReplacementConfirmationList);
        }
        else if (_state == State::UpdateRegistration)

        {
            SetState(State::RepairMenu);
        }
        else if (_state == State::ReplacementConfirmationList)

        {
            SetState(State::UnitReplacement);
        }
        else if (_state == State::MovedUnitList)

        {
            SetState(State::UnitReplacement);
        }
        else if (_state == State::UnexpectedUnitList)

        {
            SetState(State::UnitReplacement);
        }
        else if (_state == State::MissingUnitList)

        {
            SetState(State::UnitReplacement);
        }
        else if (_state == State::UnitReplacement)

        {
            SetState(State::RepairMenu);
        }
        else if (_state == State::SystemRecoveryWarning)

        {
            FinishSupportOperation();
            SetState(State::RepairMenu);
        }
        else if (_state == State::SystemRecovery)

        {
            SetState(State::RepairMenu);
        }
        else if (_state == State::NTUCANTermination)

        {
            SetState(State::MenuSystem);
        }
        else if (_state == State::NTUCANTerminationWarning)

        {
            SetState(State::MenuSystem);
        }
        else if (_state == State::RegistrationStatus)

        {
            SetState(State::RepairMenu);
        }
        else if (_state == State::RepairMenu)

        {
            SetState(State::MenuSystem);
        }
        else if (_state == State::LampTest)

        {
            SetState(State::MenuSystem);
        }
        else if (_state == State::PropulsionSettingCategoryList)

        {
            SetState(State::MenuPropulsionSettings);
        }
        else if (_state == State::PropulsionAdjustmentList)

        {
            SetState(State::PropulsionSettingCategoryList);
        }
        else if (_state == State::PropulsionAdjustment)

        {
            SetState(State::PropulsionAdjustmentList);
        }
        else if (_state == State::MenuPropulsionSettings)

        {
            SetState(State::MenuMain);
        }
        else if (_state == State::AdjustmentList)

        {
            SetState(State::MenuAdjustments);
        }
        else if (_state == State::MenuAdjustments)

        {
            SetState(State::MenuMain);
        }
        else if (_state == State::SupportPasscodeForWiFiSettings)

        {
            SetState(State::MenuSystem);
        }
        else if (_state == State::AlarmDetails)

        {
            SetState(State::ActiveAlarmList);
        }
        else if (_state == State::ActiveAlarmList)

        {
            SetState(State::MenuAlarm);
        }
        else if (_state == State::MenuAlarm)

        {
            SetState(State::MenuMain);
        }
        else if (_state == State::ActiveFaultList)

        {
            SetState(State::MenuAlarm);
        }
        else if (_state == State::UnitFaultList)

        {
            SetState(State::ActiveFaultList);
        }
        else if (_state == State::NodeFaultList)

        {
            SetState(State::UnitFaultList);
        }
        else if (_state == State::MenuMain)

        {
            if (!Participating())
            {
                if (InExternalProgramming())
                {
                    SetState(State::HomeWifiSettings);
                }
                else
                {
                    SetState(State::HomeNotParticipating);
                }
            }
            else
            {
                if (!OutOfInitialWait())
                {
                    SetState(State::HomeNotParticipating);
                }
                else
                {
                    if (RemoteBackupControllerIsActive())
                    {
                        if (InControl())
                        {
                            SetState(State::RemoteBackupInControlFeedback);
                        }
                        else
                        {
                            SetState(State::RemoteBackupNotInControlFeedback);
                        }
                    }
                    else
                    {
                        if (AnyNotInRemote())
                        {
                            SetState(State::HomeNotInRemote);
                        }
                        else
                        {
                            if (ControlMethodIsDirectSurface())
                            {
                                if (InControl())
                                {
                                    if (ControlSetTypeIsThreeAxis())
                                    {
                                        SetState(State::ThreeAxisHomeInControlFeedback);
                                    }
                                    else
                                    {
                                        if (UseWithBatteryScreen())
                                        {
                                            SetState(State::HomeInControlFeedbackWithBattery);
                                        }
                                        else
                                        {
                                            SetState(State::HomeInControlFeedback);
                                        }
                                    }
                                }
                                else
                                {
                                    if (ControlSetTypeIsThreeAxis())
                                    {
                                        SetState(State::ThreeAxisHomeNotInControl);
                                    }
                                    else
                                    {
                                        SetState(State::HomeNotInControl);
                                    }
                                }
                            }
                            else
                            {
                                if (IsTrackingSetPoint())
                                {
                                    if (ControlModeIsHeadingAndVelocity())
                                    {
                                        SetState(State::HomeHeadingAndVelocity);
                                    }
                                    else
                                    {
                                        if (ControlModeIsVirtualAnchor())
                                        {
                                            if (ControlActionIsHolding())
                                            {
                                                SetState(State::HomeVirtualAnchor);
                                            }
                                            else
                                            {
                                                SetState(State::HomeSetPointTracking);
                                            }
                                        }
                                        else
                                        {
                                            SetState(State::HomeSetPointTracking);
                                        }
                                    }
                                }
                                else
                                {
                                    SetState(State::HomeNotTracking);
                                }
                            }
                        }
                    }
                }
            }
        }
        else if (_state == State::MenuSystem)

        {
            SetState(State::MenuMain);
        }
        else if (_state == State::WifiSettings)

        {
            SetState(State::MenuSystem);
        }
        else
        {
            // In some other state


        }
    }
    void BaseMainAreaSTM::EnterActiveAlarmList()

    {
        if (_state == State::MenuAlarm)

        {
            SetState(State::ActiveAlarmList);
        }
        else
        {
            // In some other state


        }
    }
    void BaseMainAreaSTM::EnterAlarmDetails()

    {
        if (_state == State::ActiveAlarmList)

        {
            SetState(State::AlarmDetails);
        }
        else
        {
            // In some other state


        }
    }
    void BaseMainAreaSTM::EnterActiveFaultList()

    {
        if (_state == State::MenuAlarm)

        {
            SetState(State::ActiveFaultList);
        }
        else
        {
            // In some other state


        }
    }
    void BaseMainAreaSTM::EnterUnitFaultList()

    {
        if (_state == State::ActiveFaultList)

        {
            SetState(State::UnitFaultList);
        }
        else
        {
            // In some other state


        }
    }
    void BaseMainAreaSTM::EnterNodeFaultList()

    {
        if (_state == State::UnitFaultList)

        {
            SetState(State::NodeFaultList);
        }
        else
        {
            // In some other state


        }
    }
    void BaseMainAreaSTM::EnterMenu()

    {
        if (InHome())

        {
            SetState(State::MenuMain);
        }
        else
        {
            // In some other state


        }
    }
    void BaseMainAreaSTM::CheckHome()

    {
        if (_state == State::HomeHeadingAndVelocity)

        {
            if (!Participating())
            {
                if (InExternalProgramming())
                {
                    SetState(State::HomeWifiSettings);
                }
                else
                {
                    SetState(State::HomeNotParticipating);
                }
            }
            else
            {
                if (!OutOfInitialWait())
                {
                    SetState(State::HomeNotParticipating);
                }
                else
                {
                    if (RemoteBackupControllerIsActive())
                    {
                        if (InControl())
                        {
                            SetState(State::RemoteBackupInControlFeedback);
                        }
                        else
                        {
                            SetState(State::RemoteBackupNotInControlFeedback);
                        }
                    }
                    else
                    {
                        if (AnyNotInRemote())
                        {
                            SetState(State::HomeNotInRemote);
                        }
                        else
                        {
                            if (ControlMethodIsDirectSurface())
                            {
                                if (InControl())
                                {
                                    if (ControlSetTypeIsThreeAxis())
                                    {
                                        SetState(State::ThreeAxisHomeInControlFeedback);
                                    }
                                    else
                                    {
                                        if (UseWithBatteryScreen())
                                        {
                                            SetState(State::HomeInControlFeedbackWithBattery);
                                        }
                                        else
                                        {
                                            SetState(State::HomeInControlFeedback);
                                        }
                                    }
                                }
                                else
                                {
                                    if (ControlSetTypeIsThreeAxis())
                                    {
                                        SetState(State::ThreeAxisHomeNotInControl);
                                    }
                                    else
                                    {
                                        SetState(State::HomeNotInControl);
                                    }
                                }
                            }
                            else
                            {
                                if (IsTrackingSetPoint())
                                {
                                    if (ControlModeIsHeadingAndVelocity())
                                    {
                                        SetState(State::HomeHeadingAndVelocity);
                                    }
                                    else
                                    {
                                        if (ControlModeIsVirtualAnchor())
                                        {
                                            if (ControlActionIsHolding())
                                            {
                                                SetState(State::HomeVirtualAnchor);
                                            }
                                            else
                                            {
                                                SetState(State::HomeSetPointTracking);
                                            }
                                        }
                                        else
                                        {
                                            SetState(State::HomeSetPointTracking);
                                        }
                                    }
                                }
                                else
                                {
                                    SetState(State::HomeNotTracking);
                                }
                            }
                        }
                    }
                }
            }
        }
        else if (_state == State::HomeWifiSettings)

        {
            if (!Participating())
            {
                if (InExternalProgramming())
                {
                    SetState(State::HomeWifiSettings);
                }
                else
                {
                    SetState(State::HomeNotParticipating);
                }
            }
            else
            {
                if (!OutOfInitialWait())
                {
                    SetState(State::HomeNotParticipating);
                }
                else
                {
                    if (RemoteBackupControllerIsActive())
                    {
                        if (InControl())
                        {
                            SetState(State::RemoteBackupInControlFeedback);
                        }
                        else
                        {
                            SetState(State::RemoteBackupNotInControlFeedback);
                        }
                    }
                    else
                    {
                        if (AnyNotInRemote())
                        {
                            SetState(State::HomeNotInRemote);
                        }
                        else
                        {
                            if (ControlMethodIsDirectSurface())
                            {
                                if (InControl())
                                {
                                    if (ControlSetTypeIsThreeAxis())
                                    {
                                        SetState(State::ThreeAxisHomeInControlFeedback);
                                    }
                                    else
                                    {
                                        if (UseWithBatteryScreen())
                                        {
                                            SetState(State::HomeInControlFeedbackWithBattery);
                                        }
                                        else
                                        {
                                            SetState(State::HomeInControlFeedback);
                                        }
                                    }
                                }
                                else
                                {
                                    if (ControlSetTypeIsThreeAxis())
                                    {
                                        SetState(State::ThreeAxisHomeNotInControl);
                                    }
                                    else
                                    {
                                        SetState(State::HomeNotInControl);
                                    }
                                }
                            }
                            else
                            {
                                if (IsTrackingSetPoint())
                                {
                                    if (ControlModeIsHeadingAndVelocity())
                                    {
                                        SetState(State::HomeHeadingAndVelocity);
                                    }
                                    else
                                    {
                                        if (ControlModeIsVirtualAnchor())
                                        {
                                            if (ControlActionIsHolding())
                                            {
                                                SetState(State::HomeVirtualAnchor);
                                            }
                                            else
                                            {
                                                SetState(State::HomeSetPointTracking);
                                            }
                                        }
                                        else
                                        {
                                            SetState(State::HomeSetPointTracking);
                                        }
                                    }
                                }
                                else
                                {
                                    SetState(State::HomeNotTracking);
                                }
                            }
                        }
                    }
                }
            }
        }
        else if (_state == State::RemoteBackupInControlFeedback)

        {
            if (!Participating())
            {
                if (InExternalProgramming())
                {
                    SetState(State::HomeWifiSettings);
                }
                else
                {
                    SetState(State::HomeNotParticipating);
                }
            }
            else
            {
                if (!OutOfInitialWait())
                {
                    SetState(State::HomeNotParticipating);
                }
                else
                {
                    if (RemoteBackupControllerIsActive())
                    {
                        if (InControl())
                        {
                            SetState(State::RemoteBackupInControlFeedback);
                        }
                        else
                        {
                            SetState(State::RemoteBackupNotInControlFeedback);
                        }
                    }
                    else
                    {
                        if (AnyNotInRemote())
                        {
                            SetState(State::HomeNotInRemote);
                        }
                        else
                        {
                            if (ControlMethodIsDirectSurface())
                            {
                                if (InControl())
                                {
                                    if (ControlSetTypeIsThreeAxis())
                                    {
                                        SetState(State::ThreeAxisHomeInControlFeedback);
                                    }
                                    else
                                    {
                                        if (UseWithBatteryScreen())
                                        {
                                            SetState(State::HomeInControlFeedbackWithBattery);
                                        }
                                        else
                                        {
                                            SetState(State::HomeInControlFeedback);
                                        }
                                    }
                                }
                                else
                                {
                                    if (ControlSetTypeIsThreeAxis())
                                    {
                                        SetState(State::ThreeAxisHomeNotInControl);
                                    }
                                    else
                                    {
                                        SetState(State::HomeNotInControl);
                                    }
                                }
                            }
                            else
                            {
                                if (IsTrackingSetPoint())
                                {
                                    if (ControlModeIsHeadingAndVelocity())
                                    {
                                        SetState(State::HomeHeadingAndVelocity);
                                    }
                                    else
                                    {
                                        if (ControlModeIsVirtualAnchor())
                                        {
                                            if (ControlActionIsHolding())
                                            {
                                                SetState(State::HomeVirtualAnchor);
                                            }
                                            else
                                            {
                                                SetState(State::HomeSetPointTracking);
                                            }
                                        }
                                        else
                                        {
                                            SetState(State::HomeSetPointTracking);
                                        }
                                    }
                                }
                                else
                                {
                                    SetState(State::HomeNotTracking);
                                }
                            }
                        }
                    }
                }
            }
        }
        else if (_state == State::RemoteBackupNotInControlFeedback)

        {
            if (!Participating())
            {
                if (InExternalProgramming())
                {
                    SetState(State::HomeWifiSettings);
                }
                else
                {
                    SetState(State::HomeNotParticipating);
                }
            }
            else
            {
                if (!OutOfInitialWait())
                {
                    SetState(State::HomeNotParticipating);
                }
                else
                {
                    if (RemoteBackupControllerIsActive())
                    {
                        if (InControl())
                        {
                            SetState(State::RemoteBackupInControlFeedback);
                        }
                        else
                        {
                            SetState(State::RemoteBackupNotInControlFeedback);
                        }
                    }
                    else
                    {
                        if (AnyNotInRemote())
                        {
                            SetState(State::HomeNotInRemote);
                        }
                        else
                        {
                            if (ControlMethodIsDirectSurface())
                            {
                                if (InControl())
                                {
                                    if (ControlSetTypeIsThreeAxis())
                                    {
                                        SetState(State::ThreeAxisHomeInControlFeedback);
                                    }
                                    else
                                    {
                                        if (UseWithBatteryScreen())
                                        {
                                            SetState(State::HomeInControlFeedbackWithBattery);
                                        }
                                        else
                                        {
                                            SetState(State::HomeInControlFeedback);
                                        }
                                    }
                                }
                                else
                                {
                                    if (ControlSetTypeIsThreeAxis())
                                    {
                                        SetState(State::ThreeAxisHomeNotInControl);
                                    }
                                    else
                                    {
                                        SetState(State::HomeNotInControl);
                                    }
                                }
                            }
                            else
                            {
                                if (IsTrackingSetPoint())
                                {
                                    if (ControlModeIsHeadingAndVelocity())
                                    {
                                        SetState(State::HomeHeadingAndVelocity);
                                    }
                                    else
                                    {
                                        if (ControlModeIsVirtualAnchor())
                                        {
                                            if (ControlActionIsHolding())
                                            {
                                                SetState(State::HomeVirtualAnchor);
                                            }
                                            else
                                            {
                                                SetState(State::HomeSetPointTracking);
                                            }
                                        }
                                        else
                                        {
                                            SetState(State::HomeSetPointTracking);
                                        }
                                    }
                                }
                                else
                                {
                                    SetState(State::HomeNotTracking);
                                }
                            }
                        }
                    }
                }
            }
        }
        else if (_state == State::HomeNotTracking)

        {
            if (!Participating())
            {
                if (InExternalProgramming())
                {
                    SetState(State::HomeWifiSettings);
                }
                else
                {
                    SetState(State::HomeNotParticipating);
                }
            }
            else
            {
                if (!OutOfInitialWait())
                {
                    SetState(State::HomeNotParticipating);
                }
                else
                {
                    if (RemoteBackupControllerIsActive())
                    {
                        if (InControl())
                        {
                            SetState(State::RemoteBackupInControlFeedback);
                        }
                        else
                        {
                            SetState(State::RemoteBackupNotInControlFeedback);
                        }
                    }
                    else
                    {
                        if (AnyNotInRemote())
                        {
                            SetState(State::HomeNotInRemote);
                        }
                        else
                        {
                            if (ControlMethodIsDirectSurface())
                            {
                                if (InControl())
                                {
                                    if (ControlSetTypeIsThreeAxis())
                                    {
                                        SetState(State::ThreeAxisHomeInControlFeedback);
                                    }
                                    else
                                    {
                                        if (UseWithBatteryScreen())
                                        {
                                            SetState(State::HomeInControlFeedbackWithBattery);
                                        }
                                        else
                                        {
                                            SetState(State::HomeInControlFeedback);
                                        }
                                    }
                                }
                                else
                                {
                                    if (ControlSetTypeIsThreeAxis())
                                    {
                                        SetState(State::ThreeAxisHomeNotInControl);
                                    }
                                    else
                                    {
                                        SetState(State::HomeNotInControl);
                                    }
                                }
                            }
                            else
                            {
                                if (IsTrackingSetPoint())
                                {
                                    if (ControlModeIsHeadingAndVelocity())
                                    {
                                        SetState(State::HomeHeadingAndVelocity);
                                    }
                                    else
                                    {
                                        if (ControlModeIsVirtualAnchor())
                                        {
                                            if (ControlActionIsHolding())
                                            {
                                                SetState(State::HomeVirtualAnchor);
                                            }
                                            else
                                            {
                                                SetState(State::HomeSetPointTracking);
                                            }
                                        }
                                        else
                                        {
                                            SetState(State::HomeSetPointTracking);
                                        }
                                    }
                                }
                                else
                                {
                                    SetState(State::HomeNotTracking);
                                }
                            }
                        }
                    }
                }
            }
        }
        else if (_state == State::HomeSetPointTracking)

        {
            if (!Participating())
            {
                if (InExternalProgramming())
                {
                    SetState(State::HomeWifiSettings);
                }
                else
                {
                    SetState(State::HomeNotParticipating);
                }
            }
            else
            {
                if (!OutOfInitialWait())
                {
                    SetState(State::HomeNotParticipating);
                }
                else
                {
                    if (RemoteBackupControllerIsActive())
                    {
                        if (InControl())
                        {
                            SetState(State::RemoteBackupInControlFeedback);
                        }
                        else
                        {
                            SetState(State::RemoteBackupNotInControlFeedback);
                        }
                    }
                    else
                    {
                        if (AnyNotInRemote())
                        {
                            SetState(State::HomeNotInRemote);
                        }
                        else
                        {
                            if (ControlMethodIsDirectSurface())
                            {
                                if (InControl())
                                {
                                    if (ControlSetTypeIsThreeAxis())
                                    {
                                        SetState(State::ThreeAxisHomeInControlFeedback);
                                    }
                                    else
                                    {
                                        if (UseWithBatteryScreen())
                                        {
                                            SetState(State::HomeInControlFeedbackWithBattery);
                                        }
                                        else
                                        {
                                            SetState(State::HomeInControlFeedback);
                                        }
                                    }
                                }
                                else
                                {
                                    if (ControlSetTypeIsThreeAxis())
                                    {
                                        SetState(State::ThreeAxisHomeNotInControl);
                                    }
                                    else
                                    {
                                        SetState(State::HomeNotInControl);
                                    }
                                }
                            }
                            else
                            {
                                if (IsTrackingSetPoint())
                                {
                                    if (ControlModeIsHeadingAndVelocity())
                                    {
                                        SetState(State::HomeHeadingAndVelocity);
                                    }
                                    else
                                    {
                                        if (ControlModeIsVirtualAnchor())
                                        {
                                            if (ControlActionIsHolding())
                                            {
                                                SetState(State::HomeVirtualAnchor);
                                            }
                                            else
                                            {
                                                SetState(State::HomeSetPointTracking);
                                            }
                                        }
                                        else
                                        {
                                            SetState(State::HomeSetPointTracking);
                                        }
                                    }
                                }
                                else
                                {
                                    SetState(State::HomeNotTracking);
                                }
                            }
                        }
                    }
                }
            }
        }
        else if (_state == State::HomeVirtualAnchor)

        {
            if (!Participating())
            {
                if (InExternalProgramming())
                {
                    SetState(State::HomeWifiSettings);
                }
                else
                {
                    SetState(State::HomeNotParticipating);
                }
            }
            else
            {
                if (!OutOfInitialWait())
                {
                    SetState(State::HomeNotParticipating);
                }
                else
                {
                    if (RemoteBackupControllerIsActive())
                    {
                        if (InControl())
                        {
                            SetState(State::RemoteBackupInControlFeedback);
                        }
                        else
                        {
                            SetState(State::RemoteBackupNotInControlFeedback);
                        }
                    }
                    else
                    {
                        if (AnyNotInRemote())
                        {
                            SetState(State::HomeNotInRemote);
                        }
                        else
                        {
                            if (ControlMethodIsDirectSurface())
                            {
                                if (InControl())
                                {
                                    if (ControlSetTypeIsThreeAxis())
                                    {
                                        SetState(State::ThreeAxisHomeInControlFeedback);
                                    }
                                    else
                                    {
                                        if (UseWithBatteryScreen())
                                        {
                                            SetState(State::HomeInControlFeedbackWithBattery);
                                        }
                                        else
                                        {
                                            SetState(State::HomeInControlFeedback);
                                        }
                                    }
                                }
                                else
                                {
                                    if (ControlSetTypeIsThreeAxis())
                                    {
                                        SetState(State::ThreeAxisHomeNotInControl);
                                    }
                                    else
                                    {
                                        SetState(State::HomeNotInControl);
                                    }
                                }
                            }
                            else
                            {
                                if (IsTrackingSetPoint())
                                {
                                    if (ControlModeIsHeadingAndVelocity())
                                    {
                                        SetState(State::HomeHeadingAndVelocity);
                                    }
                                    else
                                    {
                                        if (ControlModeIsVirtualAnchor())
                                        {
                                            if (ControlActionIsHolding())
                                            {
                                                SetState(State::HomeVirtualAnchor);
                                            }
                                            else
                                            {
                                                SetState(State::HomeSetPointTracking);
                                            }
                                        }
                                        else
                                        {
                                            SetState(State::HomeSetPointTracking);
                                        }
                                    }
                                }
                                else
                                {
                                    SetState(State::HomeNotTracking);
                                }
                            }
                        }
                    }
                }
            }
        }
        else if (_state == State::ThreeAxisHomeNotInControl)

        {
            if (!Participating())
            {
                if (InExternalProgramming())
                {
                    SetState(State::HomeWifiSettings);
                }
                else
                {
                    SetState(State::HomeNotParticipating);
                }
            }
            else
            {
                if (!OutOfInitialWait())
                {
                    SetState(State::HomeNotParticipating);
                }
                else
                {
                    if (RemoteBackupControllerIsActive())
                    {
                        if (InControl())
                        {
                            SetState(State::RemoteBackupInControlFeedback);
                        }
                        else
                        {
                            SetState(State::RemoteBackupNotInControlFeedback);
                        }
                    }
                    else
                    {
                        if (AnyNotInRemote())
                        {
                            SetState(State::HomeNotInRemote);
                        }
                        else
                        {
                            if (ControlMethodIsDirectSurface())
                            {
                                if (InControl())
                                {
                                    if (ControlSetTypeIsThreeAxis())
                                    {
                                        SetState(State::ThreeAxisHomeInControlFeedback);
                                    }
                                    else
                                    {
                                        if (UseWithBatteryScreen())
                                        {
                                            SetState(State::HomeInControlFeedbackWithBattery);
                                        }
                                        else
                                        {
                                            SetState(State::HomeInControlFeedback);
                                        }
                                    }
                                }
                                else
                                {
                                    if (ControlSetTypeIsThreeAxis())
                                    {
                                        SetState(State::ThreeAxisHomeNotInControl);
                                    }
                                    else
                                    {
                                        SetState(State::HomeNotInControl);
                                    }
                                }
                            }
                            else
                            {
                                if (IsTrackingSetPoint())
                                {
                                    if (ControlModeIsHeadingAndVelocity())
                                    {
                                        SetState(State::HomeHeadingAndVelocity);
                                    }
                                    else
                                    {
                                        if (ControlModeIsVirtualAnchor())
                                        {
                                            if (ControlActionIsHolding())
                                            {
                                                SetState(State::HomeVirtualAnchor);
                                            }
                                            else
                                            {
                                                SetState(State::HomeSetPointTracking);
                                            }
                                        }
                                        else
                                        {
                                            SetState(State::HomeSetPointTracking);
                                        }
                                    }
                                }
                                else
                                {
                                    SetState(State::HomeNotTracking);
                                }
                            }
                        }
                    }
                }
            }
        }
        else if (_state == State::HomeNotInControl)

        {
            if (!Participating())
            {
                if (InExternalProgramming())
                {
                    SetState(State::HomeWifiSettings);
                }
                else
                {
                    SetState(State::HomeNotParticipating);
                }
            }
            else
            {
                if (!OutOfInitialWait())
                {
                    SetState(State::HomeNotParticipating);
                }
                else
                {
                    if (RemoteBackupControllerIsActive())
                    {
                        if (InControl())
                        {
                            SetState(State::RemoteBackupInControlFeedback);
                        }
                        else
                        {
                            SetState(State::RemoteBackupNotInControlFeedback);
                        }
                    }
                    else
                    {
                        if (AnyNotInRemote())
                        {
                            SetState(State::HomeNotInRemote);
                        }
                        else
                        {
                            if (ControlMethodIsDirectSurface())
                            {
                                if (InControl())
                                {
                                    if (ControlSetTypeIsThreeAxis())
                                    {
                                        SetState(State::ThreeAxisHomeInControlFeedback);
                                    }
                                    else
                                    {
                                        if (UseWithBatteryScreen())
                                        {
                                            SetState(State::HomeInControlFeedbackWithBattery);
                                        }
                                        else
                                        {
                                            SetState(State::HomeInControlFeedback);
                                        }
                                    }
                                }
                                else
                                {
                                    if (ControlSetTypeIsThreeAxis())
                                    {
                                        SetState(State::ThreeAxisHomeNotInControl);
                                    }
                                    else
                                    {
                                        SetState(State::HomeNotInControl);
                                    }
                                }
                            }
                            else
                            {
                                if (IsTrackingSetPoint())
                                {
                                    if (ControlModeIsHeadingAndVelocity())
                                    {
                                        SetState(State::HomeHeadingAndVelocity);
                                    }
                                    else
                                    {
                                        if (ControlModeIsVirtualAnchor())
                                        {
                                            if (ControlActionIsHolding())
                                            {
                                                SetState(State::HomeVirtualAnchor);
                                            }
                                            else
                                            {
                                                SetState(State::HomeSetPointTracking);
                                            }
                                        }
                                        else
                                        {
                                            SetState(State::HomeSetPointTracking);
                                        }
                                    }
                                }
                                else
                                {
                                    SetState(State::HomeNotTracking);
                                }
                            }
                        }
                    }
                }
            }
        }
        else if (_state == State::ThreeAxisHomeInControlFeedback)

        {
            if (!Participating())
            {
                if (InExternalProgramming())
                {
                    SetState(State::HomeWifiSettings);
                }
                else
                {
                    SetState(State::HomeNotParticipating);
                }
            }
            else
            {
                if (!OutOfInitialWait())
                {
                    SetState(State::HomeNotParticipating);
                }
                else
                {
                    if (RemoteBackupControllerIsActive())
                    {
                        if (InControl())
                        {
                            SetState(State::RemoteBackupInControlFeedback);
                        }
                        else
                        {
                            SetState(State::RemoteBackupNotInControlFeedback);
                        }
                    }
                    else
                    {
                        if (AnyNotInRemote())
                        {
                            SetState(State::HomeNotInRemote);
                        }
                        else
                        {
                            if (ControlMethodIsDirectSurface())
                            {
                                if (InControl())
                                {
                                    if (ControlSetTypeIsThreeAxis())
                                    {
                                        SetState(State::ThreeAxisHomeInControlFeedback);
                                    }
                                    else
                                    {
                                        if (UseWithBatteryScreen())
                                        {
                                            SetState(State::HomeInControlFeedbackWithBattery);
                                        }
                                        else
                                        {
                                            SetState(State::HomeInControlFeedback);
                                        }
                                    }
                                }
                                else
                                {
                                    if (ControlSetTypeIsThreeAxis())
                                    {
                                        SetState(State::ThreeAxisHomeNotInControl);
                                    }
                                    else
                                    {
                                        SetState(State::HomeNotInControl);
                                    }
                                }
                            }
                            else
                            {
                                if (IsTrackingSetPoint())
                                {
                                    if (ControlModeIsHeadingAndVelocity())
                                    {
                                        SetState(State::HomeHeadingAndVelocity);
                                    }
                                    else
                                    {
                                        if (ControlModeIsVirtualAnchor())
                                        {
                                            if (ControlActionIsHolding())
                                            {
                                                SetState(State::HomeVirtualAnchor);
                                            }
                                            else
                                            {
                                                SetState(State::HomeSetPointTracking);
                                            }
                                        }
                                        else
                                        {
                                            SetState(State::HomeSetPointTracking);
                                        }
                                    }
                                }
                                else
                                {
                                    SetState(State::HomeNotTracking);
                                }
                            }
                        }
                    }
                }
            }
        }
        else if (_state == State::HomeInControlFeedback)

        {
            if (!Participating())
            {
                if (InExternalProgramming())
                {
                    SetState(State::HomeWifiSettings);
                }
                else
                {
                    SetState(State::HomeNotParticipating);
                }
            }
            else
            {
                if (!OutOfInitialWait())
                {
                    SetState(State::HomeNotParticipating);
                }
                else
                {
                    if (RemoteBackupControllerIsActive())
                    {
                        if (InControl())
                        {
                            SetState(State::RemoteBackupInControlFeedback);
                        }
                        else
                        {
                            SetState(State::RemoteBackupNotInControlFeedback);
                        }
                    }
                    else
                    {
                        if (AnyNotInRemote())
                        {
                            SetState(State::HomeNotInRemote);
                        }
                        else
                        {
                            if (ControlMethodIsDirectSurface())
                            {
                                if (InControl())
                                {
                                    if (ControlSetTypeIsThreeAxis())
                                    {
                                        SetState(State::ThreeAxisHomeInControlFeedback);
                                    }
                                    else
                                    {
                                        if (UseWithBatteryScreen())
                                        {
                                            SetState(State::HomeInControlFeedbackWithBattery);
                                        }
                                        else
                                        {
                                            SetState(State::HomeInControlFeedback);
                                        }
                                    }
                                }
                                else
                                {
                                    if (ControlSetTypeIsThreeAxis())
                                    {
                                        SetState(State::ThreeAxisHomeNotInControl);
                                    }
                                    else
                                    {
                                        SetState(State::HomeNotInControl);
                                    }
                                }
                            }
                            else
                            {
                                if (IsTrackingSetPoint())
                                {
                                    if (ControlModeIsHeadingAndVelocity())
                                    {
                                        SetState(State::HomeHeadingAndVelocity);
                                    }
                                    else
                                    {
                                        if (ControlModeIsVirtualAnchor())
                                        {
                                            if (ControlActionIsHolding())
                                            {
                                                SetState(State::HomeVirtualAnchor);
                                            }
                                            else
                                            {
                                                SetState(State::HomeSetPointTracking);
                                            }
                                        }
                                        else
                                        {
                                            SetState(State::HomeSetPointTracking);
                                        }
                                    }
                                }
                                else
                                {
                                    SetState(State::HomeNotTracking);
                                }
                            }
                        }
                    }
                }
            }
        }
        else if (_state == State::HomeInControlFeedbackWithBattery)

        {
            if (!Participating())
            {
                if (InExternalProgramming())
                {
                    SetState(State::HomeWifiSettings);
                }
                else
                {
                    SetState(State::HomeNotParticipating);
                }
            }
            else
            {
                if (!OutOfInitialWait())
                {
                    SetState(State::HomeNotParticipating);
                }
                else
                {
                    if (RemoteBackupControllerIsActive())
                    {
                        if (InControl())
                        {
                            SetState(State::RemoteBackupInControlFeedback);
                        }
                        else
                        {
                            SetState(State::RemoteBackupNotInControlFeedback);
                        }
                    }
                    else
                    {
                        if (AnyNotInRemote())
                        {
                            SetState(State::HomeNotInRemote);
                        }
                        else
                        {
                            if (ControlMethodIsDirectSurface())
                            {
                                if (InControl())
                                {
                                    if (ControlSetTypeIsThreeAxis())
                                    {
                                        SetState(State::ThreeAxisHomeInControlFeedback);
                                    }
                                    else
                                    {
                                        if (UseWithBatteryScreen())
                                        {
                                            SetState(State::HomeInControlFeedbackWithBattery);
                                        }
                                        else
                                        {
                                            SetState(State::HomeInControlFeedback);
                                        }
                                    }
                                }
                                else
                                {
                                    if (ControlSetTypeIsThreeAxis())
                                    {
                                        SetState(State::ThreeAxisHomeNotInControl);
                                    }
                                    else
                                    {
                                        SetState(State::HomeNotInControl);
                                    }
                                }
                            }
                            else
                            {
                                if (IsTrackingSetPoint())
                                {
                                    if (ControlModeIsHeadingAndVelocity())
                                    {
                                        SetState(State::HomeHeadingAndVelocity);
                                    }
                                    else
                                    {
                                        if (ControlModeIsVirtualAnchor())
                                        {
                                            if (ControlActionIsHolding())
                                            {
                                                SetState(State::HomeVirtualAnchor);
                                            }
                                            else
                                            {
                                                SetState(State::HomeSetPointTracking);
                                            }
                                        }
                                        else
                                        {
                                            SetState(State::HomeSetPointTracking);
                                        }
                                    }
                                }
                                else
                                {
                                    SetState(State::HomeNotTracking);
                                }
                            }
                        }
                    }
                }
            }
        }
        else if (_state == State::HomeNotInRemote)

        {
            if (!Participating())
            {
                if (InExternalProgramming())
                {
                    SetState(State::HomeWifiSettings);
                }
                else
                {
                    SetState(State::HomeNotParticipating);
                }
            }
            else
            {
                if (!OutOfInitialWait())
                {
                    SetState(State::HomeNotParticipating);
                }
                else
                {
                    if (RemoteBackupControllerIsActive())
                    {
                        if (InControl())
                        {
                            SetState(State::RemoteBackupInControlFeedback);
                        }
                        else
                        {
                            SetState(State::RemoteBackupNotInControlFeedback);
                        }
                    }
                    else
                    {
                        if (AnyNotInRemote())
                        {
                            SetState(State::HomeNotInRemote);
                        }
                        else
                        {
                            if (ControlMethodIsDirectSurface())
                            {
                                if (InControl())
                                {
                                    if (ControlSetTypeIsThreeAxis())
                                    {
                                        SetState(State::ThreeAxisHomeInControlFeedback);
                                    }
                                    else
                                    {
                                        if (UseWithBatteryScreen())
                                        {
                                            SetState(State::HomeInControlFeedbackWithBattery);
                                        }
                                        else
                                        {
                                            SetState(State::HomeInControlFeedback);
                                        }
                                    }
                                }
                                else
                                {
                                    if (ControlSetTypeIsThreeAxis())
                                    {
                                        SetState(State::ThreeAxisHomeNotInControl);
                                    }
                                    else
                                    {
                                        SetState(State::HomeNotInControl);
                                    }
                                }
                            }
                            else
                            {
                                if (IsTrackingSetPoint())
                                {
                                    if (ControlModeIsHeadingAndVelocity())
                                    {
                                        SetState(State::HomeHeadingAndVelocity);
                                    }
                                    else
                                    {
                                        if (ControlModeIsVirtualAnchor())
                                        {
                                            if (ControlActionIsHolding())
                                            {
                                                SetState(State::HomeVirtualAnchor);
                                            }
                                            else
                                            {
                                                SetState(State::HomeSetPointTracking);
                                            }
                                        }
                                        else
                                        {
                                            SetState(State::HomeSetPointTracking);
                                        }
                                    }
                                }
                                else
                                {
                                    SetState(State::HomeNotTracking);
                                }
                            }
                        }
                    }
                }
            }
        }
        else if (_state == State::HomeNotParticipating)

        {
            if (!Participating())
            {
                if (InExternalProgramming())
                {
                    SetState(State::HomeWifiSettings);
                }
                else
                {
                    SetState(State::HomeNotParticipating);
                }
            }
            else
            {
                if (!OutOfInitialWait())
                {
                    SetState(State::HomeNotParticipating);
                }
                else
                {
                    if (RemoteBackupControllerIsActive())
                    {
                        if (InControl())
                        {
                            SetState(State::RemoteBackupInControlFeedback);
                        }
                        else
                        {
                            SetState(State::RemoteBackupNotInControlFeedback);
                        }
                    }
                    else
                    {
                        if (AnyNotInRemote())
                        {
                            SetState(State::HomeNotInRemote);
                        }
                        else
                        {
                            if (ControlMethodIsDirectSurface())
                            {
                                if (InControl())
                                {
                                    if (ControlSetTypeIsThreeAxis())
                                    {
                                        SetState(State::ThreeAxisHomeInControlFeedback);
                                    }
                                    else
                                    {
                                        if (UseWithBatteryScreen())
                                        {
                                            SetState(State::HomeInControlFeedbackWithBattery);
                                        }
                                        else
                                        {
                                            SetState(State::HomeInControlFeedback);
                                        }
                                    }
                                }
                                else
                                {
                                    if (ControlSetTypeIsThreeAxis())
                                    {
                                        SetState(State::ThreeAxisHomeNotInControl);
                                    }
                                    else
                                    {
                                        SetState(State::HomeNotInControl);
                                    }
                                }
                            }
                            else
                            {
                                if (IsTrackingSetPoint())
                                {
                                    if (ControlModeIsHeadingAndVelocity())
                                    {
                                        SetState(State::HomeHeadingAndVelocity);
                                    }
                                    else
                                    {
                                        if (ControlModeIsVirtualAnchor())
                                        {
                                            if (ControlActionIsHolding())
                                            {
                                                SetState(State::HomeVirtualAnchor);
                                            }
                                            else
                                            {
                                                SetState(State::HomeSetPointTracking);
                                            }
                                        }
                                        else
                                        {
                                            SetState(State::HomeSetPointTracking);
                                        }
                                    }
                                }
                                else
                                {
                                    SetState(State::HomeNotTracking);
                                }
                            }
                        }
                    }
                }
            }
        }
        else
        {
            // In some other state


        }
    }
    void BaseMainAreaSTM::EnterHome()

    {
        if (InMenu())

        {
            if (!Participating())
            {
                if (InExternalProgramming())
                {
                    SetState(State::HomeWifiSettings);
                }
                else
                {
                    SetState(State::HomeNotParticipating);
                }
            }
            else
            {
                if (!OutOfInitialWait())
                {
                    SetState(State::HomeNotParticipating);
                }
                else
                {
                    if (RemoteBackupControllerIsActive())
                    {
                        if (InControl())
                        {
                            SetState(State::RemoteBackupInControlFeedback);
                        }
                        else
                        {
                            SetState(State::RemoteBackupNotInControlFeedback);
                        }
                    }
                    else
                    {
                        if (AnyNotInRemote())
                        {
                            SetState(State::HomeNotInRemote);
                        }
                        else
                        {
                            if (ControlMethodIsDirectSurface())
                            {
                                if (InControl())
                                {
                                    if (ControlSetTypeIsThreeAxis())
                                    {
                                        SetState(State::ThreeAxisHomeInControlFeedback);
                                    }
                                    else
                                    {
                                        if (UseWithBatteryScreen())
                                        {
                                            SetState(State::HomeInControlFeedbackWithBattery);
                                        }
                                        else
                                        {
                                            SetState(State::HomeInControlFeedback);
                                        }
                                    }
                                }
                                else
                                {
                                    if (ControlSetTypeIsThreeAxis())
                                    {
                                        SetState(State::ThreeAxisHomeNotInControl);
                                    }
                                    else
                                    {
                                        SetState(State::HomeNotInControl);
                                    }
                                }
                            }
                            else
                            {
                                if (IsTrackingSetPoint())
                                {
                                    if (ControlModeIsHeadingAndVelocity())
                                    {
                                        SetState(State::HomeHeadingAndVelocity);
                                    }
                                    else
                                    {
                                        if (ControlModeIsVirtualAnchor())
                                        {
                                            if (ControlActionIsHolding())
                                            {
                                                SetState(State::HomeVirtualAnchor);
                                            }
                                            else
                                            {
                                                SetState(State::HomeSetPointTracking);
                                            }
                                        }
                                        else
                                        {
                                            SetState(State::HomeSetPointTracking);
                                        }
                                    }
                                }
                                else
                                {
                                    SetState(State::HomeNotTracking);
                                }
                            }
                        }
                    }
                }
            }
        }
        else if (InRemoteBackupControl())

        {
            if (!Participating())
            {
                if (InExternalProgramming())
                {
                    SetState(State::HomeWifiSettings);
                }
                else
                {
                    SetState(State::HomeNotParticipating);
                }
            }
            else
            {
                if (!OutOfInitialWait())
                {
                    SetState(State::HomeNotParticipating);
                }
                else
                {
                    if (RemoteBackupControllerIsActive())
                    {
                        if (InControl())
                        {
                            SetState(State::RemoteBackupInControlFeedback);
                        }
                        else
                        {
                            SetState(State::RemoteBackupNotInControlFeedback);
                        }
                    }
                    else
                    {
                        if (AnyNotInRemote())
                        {
                            SetState(State::HomeNotInRemote);
                        }
                        else
                        {
                            if (ControlMethodIsDirectSurface())
                            {
                                if (InControl())
                                {
                                    if (ControlSetTypeIsThreeAxis())
                                    {
                                        SetState(State::ThreeAxisHomeInControlFeedback);
                                    }
                                    else
                                    {
                                        if (UseWithBatteryScreen())
                                        {
                                            SetState(State::HomeInControlFeedbackWithBattery);
                                        }
                                        else
                                        {
                                            SetState(State::HomeInControlFeedback);
                                        }
                                    }
                                }
                                else
                                {
                                    if (ControlSetTypeIsThreeAxis())
                                    {
                                        SetState(State::ThreeAxisHomeNotInControl);
                                    }
                                    else
                                    {
                                        SetState(State::HomeNotInControl);
                                    }
                                }
                            }
                            else
                            {
                                if (IsTrackingSetPoint())
                                {
                                    if (ControlModeIsHeadingAndVelocity())
                                    {
                                        SetState(State::HomeHeadingAndVelocity);
                                    }
                                    else
                                    {
                                        if (ControlModeIsVirtualAnchor())
                                        {
                                            if (ControlActionIsHolding())
                                            {
                                                SetState(State::HomeVirtualAnchor);
                                            }
                                            else
                                            {
                                                SetState(State::HomeSetPointTracking);
                                            }
                                        }
                                        else
                                        {
                                            SetState(State::HomeSetPointTracking);
                                        }
                                    }
                                }
                                else
                                {
                                    SetState(State::HomeNotTracking);
                                }
                            }
                        }
                    }
                }
            }
        }
        else
        {
            // In some other state


        }
    }
    void BaseMainAreaSTM::EnterMenuAdjustments()

    {
        if (_state == State::MenuMain)

        {
            SetState(State::MenuAdjustments);
        }
        else
        {
            // In some other state


        }
    }
    void BaseMainAreaSTM::EnterAdjustmentList()

    {
        if (_state == State::MenuAdjustments)

        {
            SetState(State::AdjustmentList);
        }
        else
        {
            // In some other state


        }
    }
    void BaseMainAreaSTM::EnterAdjustment()

    {
        if (_state == State::AdjustmentList)

        {
            SetState(State::Adjustment);
        }
        else
        {
            // In some other state


        }
    }
    void BaseMainAreaSTM::AdjustmentListShortcutPressed()

    {
        if (InHome())

        {
            SetState(State::Adjustment);
        }
        else
        {
            // In some other state


        }
    }
    void BaseMainAreaSTM::EnterMenuPropulsionSettings()

    {
        if (_state == State::MenuMain)

        {
            SetState(State::MenuPropulsionSettings);
        }
        else
        {
            // In some other state


        }
    }
    void BaseMainAreaSTM::EnterPropulsionAdjustmentList()

    {
        if (_state == State::PropulsionSettingCategoryList)

        {
            SetState(State::PropulsionAdjustmentList);
        }
        else
        {
            // In some other state


        }
    }
    void BaseMainAreaSTM::EnterPropulsionAdjustment()

    {
        if (_state == State::PropulsionAdjustmentList)

        {
            SetState(State::PropulsionAdjustment);
        }
        else
        {
            // In some other state


        }
    }
    void BaseMainAreaSTM::EnterPropulsionSettingCategoryList()

    {
        if (_state == State::MenuPropulsionSettings)

        {
            SetState(State::PropulsionSettingCategoryList);
        }
        else
        {
            // In some other state


        }
    }
    void BaseMainAreaSTM::EnterLampTest()

    {
        if (_state == State::MenuSystem)

        {
            SetState(State::LampTest);
        }
        else
        {
            // In some other state


        }
    }
    void BaseMainAreaSTM::EnterRegistrationStatus()

    {
        if (_state == State::UpdateRegistration)

        {
            SetState(State::RegistrationStatus);
        }
        else if (_state == State::RepairMenu)

        {
            SetState(State::RegistrationStatus);
        }
        else
        {
            // In some other state


        }
    }
    void BaseMainAreaSTM::EnterNTUCANTerminationWarning()

    {
        if (_state == State::MenuSystem)

        {
            SetState(State::NTUCANTerminationWarning);
        }
        else
        {
            // In some other state


        }
    }
    void BaseMainAreaSTM::EnterRepairMenu()

    {
        if (_state == State::MenuSystem)

        {
            SetState(State::RepairMenu);
        }
        else
        {
            // In some other state


        }
    }
    void BaseMainAreaSTM::ConfirmOrExit()

    {
        if (_state == State::JetSetup)

        {
            SetState(State::JetSetupProcedureList);
        }
        else if (_state == State::ReplacementConfirmationProgress)

        {
            SetState(State::ReplacementConfirmationList);
        }
        else if (_state == State::SystemRecovery)

        {
            SetState(State::RepairMenu);
        }
        else
        {
            // In some other state


        }
    }
    void BaseMainAreaSTM::Exit()

    {
        if (_state == State::UnitReplacementUnavailable)

        {
            SetState(State::RepairMenu);
        }
        else if (_state == State::AutomaticSoftwareUpdateWarning)

        {
            FinishSupportOperation();
            SetState(State::SoftwareCompatibility);
        }
        else if (_state == State::RetryAutomaticSoftwareUpdateWarning)

        {
            FinishSupportOperation();
            SetState(State::RetrySoftwareCompatibility);
        }
        else if (_state == State::SoftwareCompatibility)

        {
            SetState(State::RepairMenu);
        }
        else if (_state == State::AutomaticSoftwareUpdateWarning)

        {
            SetState(State::SoftwareCompatibility);
        }
        else if (_state == State::ReplacementConfirmationWarning)

        {
            FinishSupportOperation();
            SetState(State::ReplacementConfirmationList);
        }
        else if (_state == State::SystemRecoveryWarning)

        {
            FinishSupportOperation();
            SetState(State::RepairMenu);
        }
        else
        {
            // In some other state


        }
    }
    void BaseMainAreaSTM::EnterMissingUnitList()

    {
        if (_state == State::UnitReplacement)

        {
            SetState(State::MissingUnitList);
        }
        else
        {
            // In some other state


        }
    }
    void BaseMainAreaSTM::EnterUnexpectedUnitList()

    {
        if (_state == State::UnitReplacement)

        {
            SetState(State::UnexpectedUnitList);
        }
        else
        {
            // In some other state


        }
    }
    void BaseMainAreaSTM::EnterMovedUnitList()

    {
        if (_state == State::UnitReplacement)

        {
            SetState(State::MovedUnitList);
        }
        else
        {
            // In some other state


        }
    }
    void BaseMainAreaSTM::EnterReplacementConfirmationList()

    {
        if (_state == State::UnitReplacement)

        {
            SetState(State::ReplacementConfirmationList);
        }
        else
        {
            // In some other state


        }
    }
    void BaseMainAreaSTM::EnterUpdateRegistration()

    {
        if (_state == State::RepairMenu)

        {
            SetState(State::UpdateRegistration);
        }
        else
        {
            // In some other state


        }
    }
    void BaseMainAreaSTM::EnterUnitReplacement()

    {
        if (_state == State::AutomaticSoftwareUpdateProgress)

        {
            SetState(State::UnitReplacement);
        }
        else if (_state == State::SoftwareCompatibility)

        {
            SetState(State::UnitReplacement);
        }
        else if (_state == State::RepairMenu)

        {
            SetState(State::SoftwareCompatibility);
        }
        else
        {
            // In some other state


        }
    }
    void BaseMainAreaSTM::EnterSupportPasscodeForWiFiSettings()

    {
        if (_state == State::MenuSystem)

        {
            SetState(State::SupportPasscodeForWiFiSettings);
        }
        else
        {
            // In some other state


        }
    }
    void BaseMainAreaSTM::EnterSupportPasscodeForNTUCANTermination()

    {
        if (_state == State::MenuSystem)

        {
            SetState(State::SupportPasscodeForNTUCANTermination);
        }
        else
        {
            // In some other state


        }
    }
    void BaseMainAreaSTM::EnterSupportPasscodeForSystemRecovery()

    {
        if (_state == State::RepairMenu)

        {
            SetState(State::SupportPasscodeForSystemRecovery);
        }
        else
        {
            // In some other state


        }
    }
    void BaseMainAreaSTM::EnterSystemRecoveryWarning()

    {
        if (_state == State::RepairMenu)

        {
            SetState(State::SystemRecoveryWarning);
        }
        else
        {
            // In some other state


        }
    }
    void BaseMainAreaSTM::EnterSupportPasscodeForReplacementConfirmation()

    {
        if (_state == State::ReplacementConfirmationList)

        {
            SetState(State::SupportPasscodeForReplacementConfirmation);
        }
        else
        {
            // In some other state


        }
    }
    void BaseMainAreaSTM::EnterReplacementConfirmationWarning()

    {
        if (_state == State::ReplacementConfirmationList)

        {
            SetState(State::ReplacementConfirmationWarning);
        }
        else
        {
            // In some other state


        }
    }
    void BaseMainAreaSTM::SupportPasscodeConfirmed()

    {
        if (_state == State::SupportPasscodeForAutomaticSoftwareUpdate)

        {
            SetState(State::AutomaticSoftwareUpdateWarning);
        }
        else if (_state == State::SupportPasscodeForReplacementConfirmation)

        {
            SetState(State::ReplacementConfirmationWarning);
        }
        else if (_state == State::SupportPasscodeForSystemRecovery)

        {
            SetState(State::SystemRecoveryWarning);
        }
        else if (_state == State::SupportPasscodeForNTUCANTermination)

        {
            SetState(State::NTUCANTerminationWarning);
        }
        else if (_state == State::SupportPasscodeForWiFiSettings)

        {
            SetState(State::WifiSettings);
        }
        else
        {
            // In some other state


        }
    }
    void BaseMainAreaSTM::WarningAcknowledged()

    {
        if (_state == State::RetryAutomaticSoftwareUpdateWarning)

        {
            SetState(State::AutomaticSoftwareUpdateProgress);
        }
        else if (_state == State::JetSetupWarning)

        {
            SetState(State::JetSetup);
        }
        else if (_state == State::AutomaticSoftwareUpdateWarning)

        {
            SetState(State::AutomaticSoftwareUpdateProgress);
        }
        else if (_state == State::ReplacementConfirmationWarning)

        {
            SetState(State::ReplacementConfirmationProgress);
        }
        else if (_state == State::SystemRecoveryWarning)

        {
            SetState(State::SystemRecovery);
        }
        else if (_state == State::NTUCANTerminationWarning)

        {
            SetState(State::NTUCANTermination);
        }
        else
        {
            // In some other state


        }
    }
    void BaseMainAreaSTM::EnterSuportPasscodeForAutomaticSoftwareUpdate()

    {
        if (_state == State::SoftwareCompatibility)

        {
            SetState(State::SupportPasscodeForAutomaticSoftwareUpdate);
        }
        else
        {
            // In some other state


        }
    }
    void BaseMainAreaSTM::EnterAutomaticSoftwareUpdateWarning()

    {
        if (_state == State::RetrySoftwareCompatibility)

        {
            SetState(State::RetryAutomaticSoftwareUpdateWarning);
        }
        else if (_state == State::SoftwareCompatibility)

        {
            SetState(State::AutomaticSoftwareUpdateWarning);
        }
        else
        {
            // In some other state


        }
    }
    void BaseMainAreaSTM::EnterJetSetupProcedureList()

    {
        if (_state == State::PropulsionSettingCategoryList)

        {
            SetState(State::JetSetupProcedureList);
        }
        else
        {
            // In some other state


        }
    }
    void BaseMainAreaSTM::EnterJetSetupSummary()

    {
        if (_state == State::JetSetupProcedureList)

        {
            SetState(State::JetSetupSummary);
        }
        else
        {
            // In some other state


        }
    }
    void BaseMainAreaSTM::EnterJetSetup()

    {
        if (_state == State::JetSetupProcedureList)

        {
            SetState(State::JetSetupWarning);
        }
        else
        {
            // In some other state


        }
    }
    void BaseMainAreaSTM::EnterRetrySoftwareCompatibility()

    {
        if (_state == State::UnitReplacement)

        {
            SetState(State::RetrySoftwareCompatibility);
        }
        else
        {
            // In some other state


        }
    }
    void BaseMainAreaSTM::EnterSystemSoftwareUpgrade()

    {
        if (InMainArea())

        {
            SetState(State::FullSystemUpgradeProgress);
        }
        else
        {
            // In some other state


        }
    }
    void BaseMainAreaSTM::EnterMenuDiagnostic()

    {
        if (_state == State::MenuMain)

        {
            SetState(State::MenuDiagnostic);
        }
        else
        {
            // In some other state


        }
    }
    void BaseMainAreaSTM::EnterDiagnosticSubMenu()

    {
        if (_state == State::MenuDiagnostic)

        {
            SetState(State::DiagnosticSubMenu);
        }
        else
        {
            // In some other state


        }
    }
    void BaseMainAreaSTM::EnterDiagnosticList()

    {
        if (_state == State::DiagnosticSubMenu)

        {
            SetState(State::DiagnosticList);
        }
        else
        {
            // In some other state


        }
    }
    void BaseMainAreaSTM::EnterClearElectricalSystemFaultsConfirmation()

    {
        if (_state == State::MenuAlarm)

        {
            SetState(State::ClearElectricalSystemFaultsConfirmation);
        }
        else
        {
            // In some other state


        }
    }
    void BaseMainAreaSTM::ConfirmClearElectricalSystemFaults()

    {
        if (_state == State::ClearElectricalSystemFaultsConfirmation)

        {
            SetState(State::MenuAlarm);
        }
        else
        {
            // In some other state


        }
    }
    void BaseMainAreaSTM::RemoteBackupControlPressed()

    {
        if (InMainArea())

        {
            SetState(State::BackupControlConfirmation);
        }
        else
        {
            // In some other state


        }
    }
    void BaseMainAreaSTM::TimerExpired()

    {
        if (_state == State::BackupControlConfirmation)

        {
            if (!Participating())
            {
                if (InExternalProgramming())
                {
                    SetState(State::HomeWifiSettings);
                }
                else
                {
                    SetState(State::HomeNotParticipating);
                }
            }
            else
            {
                if (!OutOfInitialWait())
                {
                    SetState(State::HomeNotParticipating);
                }
                else
                {
                    if (RemoteBackupControllerIsActive())
                    {
                        if (InControl())
                        {
                            SetState(State::RemoteBackupInControlFeedback);
                        }
                        else
                        {
                            SetState(State::RemoteBackupNotInControlFeedback);
                        }
                    }
                    else
                    {
                        if (AnyNotInRemote())
                        {
                            SetState(State::HomeNotInRemote);
                        }
                        else
                        {
                            if (ControlMethodIsDirectSurface())
                            {
                                if (InControl())
                                {
                                    if (ControlSetTypeIsThreeAxis())
                                    {
                                        SetState(State::ThreeAxisHomeInControlFeedback);
                                    }
                                    else
                                    {
                                        if (UseWithBatteryScreen())
                                        {
                                            SetState(State::HomeInControlFeedbackWithBattery);
                                        }
                                        else
                                        {
                                            SetState(State::HomeInControlFeedback);
                                        }
                                    }
                                }
                                else
                                {
                                    if (ControlSetTypeIsThreeAxis())
                                    {
                                        SetState(State::ThreeAxisHomeNotInControl);
                                    }
                                    else
                                    {
                                        SetState(State::HomeNotInControl);
                                    }
                                }
                            }
                            else
                            {
                                if (IsTrackingSetPoint())
                                {
                                    if (ControlModeIsHeadingAndVelocity())
                                    {
                                        SetState(State::HomeHeadingAndVelocity);
                                    }
                                    else
                                    {
                                        if (ControlModeIsVirtualAnchor())
                                        {
                                            if (ControlActionIsHolding())
                                            {
                                                SetState(State::HomeVirtualAnchor);
                                            }
                                            else
                                            {
                                                SetState(State::HomeSetPointTracking);
                                            }
                                        }
                                        else
                                        {
                                            SetState(State::HomeSetPointTracking);
                                        }
                                    }
                                }
                                else
                                {
                                    SetState(State::HomeNotTracking);
                                }
                            }
                        }
                    }
                }
            }
        }
        else
        {
            // In some other state


        }
    }
    void BaseMainAreaSTM::EnterRemoteBackupControlFeedback()

    {
        if (_state == State::BackupControlConfirmation)

        {
            if (!Participating())
            {
                if (InExternalProgramming())
                {
                    SetState(State::HomeWifiSettings);
                }
                else
                {
                    SetState(State::HomeNotParticipating);
                }
            }
            else
            {
                if (!OutOfInitialWait())
                {
                    SetState(State::HomeNotParticipating);
                }
                else
                {
                    if (RemoteBackupControllerIsActive())
                    {
                        if (InControl())
                        {
                            SetState(State::RemoteBackupInControlFeedback);
                        }
                        else
                        {
                            SetState(State::RemoteBackupNotInControlFeedback);
                        }
                    }
                    else
                    {
                        if (AnyNotInRemote())
                        {
                            SetState(State::HomeNotInRemote);
                        }
                        else
                        {
                            if (ControlMethodIsDirectSurface())
                            {
                                if (InControl())
                                {
                                    if (ControlSetTypeIsThreeAxis())
                                    {
                                        SetState(State::ThreeAxisHomeInControlFeedback);
                                    }
                                    else
                                    {
                                        if (UseWithBatteryScreen())
                                        {
                                            SetState(State::HomeInControlFeedbackWithBattery);
                                        }
                                        else
                                        {
                                            SetState(State::HomeInControlFeedback);
                                        }
                                    }
                                }
                                else
                                {
                                    if (ControlSetTypeIsThreeAxis())
                                    {
                                        SetState(State::ThreeAxisHomeNotInControl);
                                    }
                                    else
                                    {
                                        SetState(State::HomeNotInControl);
                                    }
                                }
                            }
                            else
                            {
                                if (IsTrackingSetPoint())
                                {
                                    if (ControlModeIsHeadingAndVelocity())
                                    {
                                        SetState(State::HomeHeadingAndVelocity);
                                    }
                                    else
                                    {
                                        if (ControlModeIsVirtualAnchor())
                                        {
                                            if (ControlActionIsHolding())
                                            {
                                                SetState(State::HomeVirtualAnchor);
                                            }
                                            else
                                            {
                                                SetState(State::HomeSetPointTracking);
                                            }
                                        }
                                        else
                                        {
                                            SetState(State::HomeSetPointTracking);
                                        }
                                    }
                                }
                                else
                                {
                                    SetState(State::HomeNotTracking);
                                }
                            }
                        }
                    }
                }
            }
        }
        else
        {
            // In some other state


        }
    }
    void BaseMainAreaSTM::EnterBackupControlHelp()

    {
        if (_state == State::BackupControlConfirmation)

        {
            SetState(State::BackupControlHelp);
        }
        else
        {
            // In some other state


        }
    }
    void BaseMainAreaSTM::EnterUnitReplacementUnavailable()

    {
        if (_state == State::RepairMenu)

        {
            SetState(State::UnitReplacementUnavailable);
        }
        else
        {
            // In some other state


        }
    }
    void BaseMainAreaSTM::EnterShoreCharging()

    {
        if (_state == State::MenuAdjustments)

        {
            SetState(State::ShoreCharging);
        }
        else
        {
            // In some other state


        }
    }
    void BaseMainAreaSTM::ShoreChargingShortcutPressed()

    {
        if (InHome())

        {
            SetState(State::ShoreCharging);
        }
        else
        {
            // In some other state


        }
    }
    void BaseMainAreaSTM::EnterPropulsionLineDiagnosticMenu()

    {
        if (_state == State::MenuDiagnostic)

        {
            SetState(State::PropulsionLineDiagnosticMenu);
        }
        else
        {
            // In some other state


        }
    }
    void BaseMainAreaSTM::EnterPropulsionLineDiagnosticSubMenu()

    {
        if (_state == State::PropulsionLineDiagnosticMenu)

        {
            SetState(State::PropulsionLineDiagnosticSubMenu);
        }
        else
        {
            // In some other state


        }
    }
    void BaseMainAreaSTM::EnterPropulsionLineDiagnosticList()

    {
        if (_state == State::PropulsionLineDiagnosticSubMenu)

        {
            SetState(State::PropulsionLineDiagnosticList);
        }
        else
        {
            // In some other state


        }
    }
    /// Returns true if the given state is a substate of the MainArea region


    bool BaseMainAreaSTM::SubstateOfMainArea(State state) const
    {     // remove compiler warning for potentially unused variable


        (void)state;
        return SubstateOfHome(state)
        || SubstateOfMenu(state)
        || SubstateOfRemoteBackupControl(state)
        ;
    }
    /// Returns true if the current state is part of the MainArea region


    bool BaseMainAreaSTM::InMainArea() const
    {
        return SubstateOfMainArea(_state);
    }
    /// Returns true if the given state is a substate of the Home region


    bool BaseMainAreaSTM::SubstateOfHome(State state) const
    {     // remove compiler warning for potentially unused variable


        (void)state;
        return state == State::HomeNotParticipating
        || state == State::HomeInControlFeedback
        || state == State::HomeNotInControl
        || state == State::HomeNotInRemote
        || state == State::ThreeAxisHomeInControlFeedback
        || state == State::ThreeAxisHomeNotInControl
        || state == State::HomeVirtualAnchor
        || state == State::HomeSetPointTracking
        || state == State::HomeNotTracking
        || state == State::HomeInControlFeedbackWithBattery
        || state == State::RemoteBackupNotInControlFeedback
        || state == State::RemoteBackupInControlFeedback
        || state == State::HomeWifiSettings
        || state == State::HomeHeadingAndVelocity
        ;
    }
    /// Returns true if the current state is part of the Home region


    bool BaseMainAreaSTM::InHome() const
    {
        return SubstateOfHome(_state);
    }
    /// Returns true if the given state is a substate of the Menu region


    bool BaseMainAreaSTM::SubstateOfMenu(State state) const
    {     // remove compiler warning for potentially unused variable


        (void)state;
        return state == State::WifiSettings
        || state == State::MenuMain
        || state == State::AlarmDetails
        || state == State::UnitFaultList
        || state == State::ActiveFaultList
        || state == State::SupportPasscodeForWiFiSettings
        || state == State::NodeFaultList
        || state == State::MenuSystem
        || state == State::ActiveAlarmList
        || state == State::MenuAlarm
        || state == State::MenuPropulsionSettings
        || state == State::PropulsionAdjustmentList
        || state == State::PropulsionAdjustment
        || state == State::PropulsionSettingCategoryList
        || state == State::LampTest
        || state == State::RepairMenu
        || state == State::RegistrationStatus
        || state == State::NTUCANTerminationWarning
        || state == State::NTUCANTermination
        || state == State::SystemRecovery
        || state == State::SystemRecoveryWarning
        || state == State::UnitReplacement
        || state == State::MissingUnitList
        || state == State::UnexpectedUnitList
        || state == State::MovedUnitList
        || state == State::ReplacementConfirmationList
        || state == State::UpdateRegistration
        || state == State::ReplacementConfirmationProgress
        || state == State::SupportPasscodeForSystemRecovery
        || state == State::SupportPasscodeForNTUCANTermination
        || state == State::SupportPasscodeForReplacementConfirmation
        || state == State::ReplacementConfirmationWarning
        || state == State::SoftwareCompatibility
        || state == State::SupportPasscodeForAutomaticSoftwareUpdate
        || state == State::AutomaticSoftwareUpdateWarning
        || state == State::AutomaticSoftwareUpdateProgress
        || state == State::JetSetupProcedureList
        || state == State::JetSetup
        || state == State::JetSetupSummary
        || state == State::JetSetupWarning
        || state == State::Adjustment
        || state == State::AdjustmentList
        || state == State::MenuAdjustments
        || state == State::RetrySoftwareCompatibility
        || state == State::RetryAutomaticSoftwareUpdateWarning
        || state == State::FullSystemUpgradeProgress
        || state == State::MenuDiagnostic
        || state == State::DiagnosticSubMenu
        || state == State::DiagnosticList
        || state == State::ClearElectricalSystemFaultsConfirmation
        || state == State::UnitReplacementUnavailable
        || state == State::ShoreCharging
        || state == State::PropulsionLineDiagnosticMenu
        || state == State::PropulsionLineDiagnosticSubMenu
        || state == State::PropulsionLineDiagnosticList
        ;
    }
    /// Returns true if the current state is part of the Menu region


    bool BaseMainAreaSTM::InMenu() const
    {
        return SubstateOfMenu(_state);
    }
    /// Returns true if the given state is a substate of the RemoteBackupControl region


    bool BaseMainAreaSTM::SubstateOfRemoteBackupControl(State state) const
    {     // remove compiler warning for potentially unused variable


        (void)state;
        return state == State::BackupControlHelp
        || state == State::BackupControlConfirmation
        ;
    }
    /// Returns true if the current state is part of the RemoteBackupControl region


    bool BaseMainAreaSTM::InRemoteBackupControl() const
    {
        return SubstateOfRemoteBackupControl(_state);
    }
    /// Performs a state change by moving from the current state to the


    /// new given state.


    ///


    void BaseMainAreaSTM::SetState(State state)
    {
        State previous = _state;
        ExitTo(state);
        _state = state;
        EnterFrom(previous);
        Changed(previous, state);
    }
    /// Performs any actions on exiting a state.


    void BaseMainAreaSTM::ExitTo(State next)
    {
        // remove compiler warning for potentially unused variable


        (void)next;
        // NOTE this switches on the CURRENT '_state'


        switch (_state)
        {
        case State::HomeNotParticipating:
            break;
        case State::HomeInControlFeedback:
            break;
        case State::HomeNotInControl:
            break;
        case State::HomeNotInRemote:
            break;
        case State::ThreeAxisHomeInControlFeedback:
            break;
        case State::ThreeAxisHomeNotInControl:
            break;
        case State::HomeVirtualAnchor:
            break;
        case State::HomeSetPointTracking:
            break;
        case State::HomeNotTracking:
            break;
        case State::HomeInControlFeedbackWithBattery:
            break;
        case State::RemoteBackupNotInControlFeedback:
            break;
        case State::RemoteBackupInControlFeedback:
            break;
        case State::HomeWifiSettings:
            break;
        case State::HomeHeadingAndVelocity:
            break;
        case State::WifiSettings:
            break;
        case State::MenuMain:
            break;
        case State::AlarmDetails:
            break;
        case State::UnitFaultList:
            break;
        case State::ActiveFaultList:
            break;
        case State::SupportPasscodeForWiFiSettings:
            break;
        case State::NodeFaultList:
            break;
        case State::MenuSystem:
            break;
        case State::ActiveAlarmList:
            break;
        case State::MenuAlarm:
            break;
        case State::MenuPropulsionSettings:
            break;
        case State::PropulsionAdjustmentList:
            break;
        case State::PropulsionAdjustment:
            break;
        case State::PropulsionSettingCategoryList:
            break;
        case State::LampTest:
            break;
        case State::RepairMenu:
            break;
        case State::RegistrationStatus:
            break;
        case State::NTUCANTerminationWarning:
            break;
        case State::NTUCANTermination:
            break;
        case State::SystemRecovery:
            FinishSupportOperation();
            break;
        case State::SystemRecoveryWarning:
            break;
        case State::UnitReplacement:
            break;
        case State::MissingUnitList:
            break;
        case State::UnexpectedUnitList:
            break;
        case State::MovedUnitList:
            break;
        case State::ReplacementConfirmationList:
            break;
        case State::UpdateRegistration:
            break;
        case State::ReplacementConfirmationProgress:
            FinishSupportOperation();
            break;
        case State::SupportPasscodeForSystemRecovery:
            break;
        case State::SupportPasscodeForNTUCANTermination:
            break;
        case State::SupportPasscodeForReplacementConfirmation:
            break;
        case State::ReplacementConfirmationWarning:
            break;
        case State::SoftwareCompatibility:
            break;
        case State::SupportPasscodeForAutomaticSoftwareUpdate:
            break;
        case State::AutomaticSoftwareUpdateWarning:
            break;
        case State::AutomaticSoftwareUpdateProgress:
            FinishSupportOperation();
            break;
        case State::JetSetupProcedureList:
            break;
        case State::JetSetup:
            FinishSupportOperation();
            break;
        case State::JetSetupSummary:
            break;
        case State::JetSetupWarning:
            break;
        case State::Adjustment:
            break;
        case State::AdjustmentList:
            break;
        case State::MenuAdjustments:
            break;
        case State::RetrySoftwareCompatibility:
            break;
        case State::RetryAutomaticSoftwareUpdateWarning:
            break;
        case State::FullSystemUpgradeProgress:
            FinishSupportOperation();
            break;
        case State::MenuDiagnostic:
            break;
        case State::DiagnosticSubMenu:
            break;
        case State::DiagnosticList:
            break;
        case State::ClearElectricalSystemFaultsConfirmation:
            break;
        case State::UnitReplacementUnavailable:
            break;
        case State::ShoreCharging:
            break;
        case State::PropulsionLineDiagnosticMenu:
            break;
        case State::PropulsionLineDiagnosticSubMenu:
            break;
        case State::PropulsionLineDiagnosticList:
            break;
        case State::BackupControlHelp:
            break;
        case State::BackupControlConfirmation:
            break;
        case State::Invalid:
        default:
            break;
        }
    }
    /// Performs any actions on entering a state


    void BaseMainAreaSTM::EnterFrom(State previous)
    {
        // remove compiler warning for potentially unused variable


        (void)previous;
        // NOTE this switches on the CURRENT '_state'


        switch (_state)
        {
        case State::HomeNotParticipating:
            break;
        case State::HomeInControlFeedback:
            break;
        case State::HomeNotInControl:
            break;
        case State::HomeNotInRemote:
            break;
        case State::ThreeAxisHomeInControlFeedback:
            break;
        case State::ThreeAxisHomeNotInControl:
            break;
        case State::HomeVirtualAnchor:
            break;
        case State::HomeSetPointTracking:
            break;
        case State::HomeNotTracking:
            break;
        case State::HomeInControlFeedbackWithBattery:
            break;
        case State::RemoteBackupNotInControlFeedback:
            break;
        case State::RemoteBackupInControlFeedback:
            break;
        case State::HomeWifiSettings:
            break;
        case State::HomeHeadingAndVelocity:
            break;
        case State::WifiSettings:
            break;
        case State::MenuMain:
            break;
        case State::AlarmDetails:
            break;
        case State::UnitFaultList:
            break;
        case State::ActiveFaultList:
            break;
        case State::SupportPasscodeForWiFiSettings:
            break;
        case State::NodeFaultList:
            break;
        case State::MenuSystem:
            break;
        case State::ActiveAlarmList:
            break;
        case State::MenuAlarm:
            break;
        case State::MenuPropulsionSettings:
            break;
        case State::PropulsionAdjustmentList:
            break;
        case State::PropulsionAdjustment:
            break;
        case State::PropulsionSettingCategoryList:
            break;
        case State::LampTest:
            break;
        case State::RepairMenu:
            break;
        case State::RegistrationStatus:
            break;
        case State::NTUCANTerminationWarning:
            break;
        case State::NTUCANTermination:
            break;
        case State::SystemRecovery:
            break;
        case State::SystemRecoveryWarning:
            break;
        case State::UnitReplacement:
            break;
        case State::MissingUnitList:
            break;
        case State::UnexpectedUnitList:
            break;
        case State::MovedUnitList:
            break;
        case State::ReplacementConfirmationList:
            break;
        case State::UpdateRegistration:
            break;
        case State::ReplacementConfirmationProgress:
            break;
        case State::SupportPasscodeForSystemRecovery:
            break;
        case State::SupportPasscodeForNTUCANTermination:
            break;
        case State::SupportPasscodeForReplacementConfirmation:
            break;
        case State::ReplacementConfirmationWarning:
            break;
        case State::SoftwareCompatibility:
            break;
        case State::SupportPasscodeForAutomaticSoftwareUpdate:
            break;
        case State::AutomaticSoftwareUpdateWarning:
            break;
        case State::AutomaticSoftwareUpdateProgress:
            break;
        case State::JetSetupProcedureList:
            break;
        case State::JetSetup:
            break;
        case State::JetSetupSummary:
            break;
        case State::JetSetupWarning:
            break;
        case State::Adjustment:
            break;
        case State::AdjustmentList:
            break;
        case State::MenuAdjustments:
            break;
        case State::RetrySoftwareCompatibility:
            break;
        case State::RetryAutomaticSoftwareUpdateWarning:
            break;
        case State::FullSystemUpgradeProgress:
            break;
        case State::MenuDiagnostic:
            break;
        case State::DiagnosticSubMenu:
            break;
        case State::DiagnosticList:
            break;
        case State::ClearElectricalSystemFaultsConfirmation:
            break;
        case State::UnitReplacementUnavailable:
            break;
        case State::ShoreCharging:
            break;
        case State::PropulsionLineDiagnosticMenu:
            break;
        case State::PropulsionLineDiagnosticSubMenu:
            break;
        case State::PropulsionLineDiagnosticList:
            break;
        case State::BackupControlHelp:
            break;
        case State::BackupControlConfirmation:
            break;
        case State::Invalid:
        default:
            break;
        }
    }
    /// Call to initialize the state machine including moving to the


    /// initial state.


    ///


    void BaseMainAreaSTM::StartMachine()
    {
        _state = State::Invalid;
        if (!Participating())
        {
            if (InExternalProgramming())
            {
                SetState(State::HomeWifiSettings);
            }
            else
            {
                SetState(State::HomeNotParticipating);
            }
        }
        else
        {
            if (!OutOfInitialWait())
            {
                SetState(State::HomeNotParticipating);
            }
            else
            {
                if (RemoteBackupControllerIsActive())
                {
                    if (InControl())
                    {
                        SetState(State::RemoteBackupInControlFeedback);
                    }
                    else
                    {
                        SetState(State::RemoteBackupNotInControlFeedback);
                    }
                }
                else
                {
                    if (AnyNotInRemote())
                    {
                        SetState(State::HomeNotInRemote);
                    }
                    else
                    {
                        if (ControlMethodIsDirectSurface())
                        {
                            if (InControl())
                            {
                                if (ControlSetTypeIsThreeAxis())
                                {
                                    SetState(State::ThreeAxisHomeInControlFeedback);
                                }
                                else
                                {
                                    if (UseWithBatteryScreen())
                                    {
                                        SetState(State::HomeInControlFeedbackWithBattery);
                                    }
                                    else
                                    {
                                        SetState(State::HomeInControlFeedback);
                                    }
                                }
                            }
                            else
                            {
                                if (ControlSetTypeIsThreeAxis())
                                {
                                    SetState(State::ThreeAxisHomeNotInControl);
                                }
                                else
                                {
                                    SetState(State::HomeNotInControl);
                                }
                            }
                        }
                        else
                        {
                            if (IsTrackingSetPoint())
                            {
                                if (ControlModeIsHeadingAndVelocity())
                                {
                                    SetState(State::HomeHeadingAndVelocity);
                                }
                                else
                                {
                                    if (ControlModeIsVirtualAnchor())
                                    {
                                        if (ControlActionIsHolding())
                                        {
                                            SetState(State::HomeVirtualAnchor);
                                        }
                                        else
                                        {
                                            SetState(State::HomeSetPointTracking);
                                        }
                                    }
                                    else
                                    {
                                        SetState(State::HomeSetPointTracking);
                                    }
                                }
                            }
                            else
                            {
                                SetState(State::HomeNotTracking);
                            }
                        }
                    }
                }
            }
        }
    }
}
