""" Protocol level AVX3Types formats definition, version 1.0, patch 
    
    Automagically generated - Do not edit!
    
    Generator:
        BuildTools/CodeGen/TypesGen/Source/TypesGen.py
    XML Model:
        BuildTools/CodeGen/Common/TypesCodeModel.py
    Generator Command Line:
        -t ../../BuildTools/CodeGen/TypesGen/Templates/Types.py.tmpl -o Source/Generated/AVX3Types/Types.py -s ../../BuildTools/CodeGen/TypesGen//Schema/Types.xsd -d ../../Platform/HJTypes/Definitions/Types.xml Definitions/Types.xml

    $generated
"""

from enum import Enum

# Enums 

''' State of an Alert. '''
class AlertState(Enum):
    # 0x0
    Inactive = 0
    Active = 1
    ActiveSilenced = 2

''' The Identity Number of a Notification '''
class DEPRECATEDNotificationID(Enum):
    # 0x0
    _None = 0
    DynamicAutopilotAlign = 1
    DynamicControlSetAlign = 2
    DynamicZeroSpeedIdleAlign = 3
    DynamicReduceThrottles = 4
    DynamicThrottleShutdown = 5
    ConfirmAndInstructToDeactivateBackup = 6
    ConfirmAndInstructToEngageAutopilot = 7
    ConfirmTransferSuccess = 8
    ConfirmAutopilotEngaged = 9
    ConfirmBackflushEngaged = 10
    WarnTransferDenied = 11
    WarnGearShiftInhibited = 12
    WarnThrottleShutdown = 13
    WarnAutopilotEngaged = 14
    WarnAutopilotDisengaged = 15
    WarnAutopilotEngagementDenied = 16
    WarnAutopilotEngagementDeniedAlignment = 17
    WarnBackflushThrottleTooHigh = 18
    WarnBackflushEngagedTooLong = 19
    WarnSystemRedundancyLost = 20
    WarnPropulsionSystemRedundancyLost = 21
    WarnControlStationRedundancyLost = 22
    WarnDisplayAcknowledgeInputFault = 23
    WarnEmergencyAllJetsDisengaged = 24
    WarnNetworkError = 25
    AlarmBackupOnOffInputFault = 26
    AlarmBackupThrottleInputFault = 27
    AlarmBackupGearboxInputFault = 28
    AlarmBackupSteeringInputFault = 29
    AlarmBackupReverseInputFault = 30
    AlarmBackupInputSomeLost = 31
    AlarmBackupInputAllLost = 32
    AlarmBackupLampControlFault = 33
    AlarmRemoteTakeControlInputFault = 34
    AlarmRemoteThrottleInputFault = 35
    AlarmRemoteGearboxInputFault = 36
    AlarmRemoteSteeringInputFault = 37
    AlarmRemoteReverseInputFault = 38
    AlarmRemoteThrottleDemandLost = 39
    AlarmRemoteGearboxDemandLost = 40
    AlarmRemoteSteeringDemandLost = 41
    AlarmRemoteReverseDemandLost = 42
    AlarmRemoteLampControlFault = 43
    AlarmDisplayNavigationInputFault = 44
    AlarmDisplayLampControlFault = 45
    AlarmDisplaySounderControlFault = 46
    AlarmJetSteeringControlFault = 47
    AlarmJetReverseControlFault = 48
    AlarmThrottleFeedbackFault = 49
    AlarmGearboxFeedbackFault = 50
    AlarmJetSteeringFeedbackFault = 51
    AlarmJetReverseFeedbackFault = 52
    AlarmThrottleControl = 53
    AlarmGearboxControl = 54
    AlarmGearboxUncommandedChange = 55
    AlarmRemoteHelmLost = 56
    AlarmRemoteReverseLeverLost = 57
    AlarmRemoteThrottleLeverLost = 58
    AlarmRemoteControlStationLost = 59
    AlarmJetControlLost = 60
    AlarmPropulsionSystemLost = 61
    AlarmDisplayLeaderLost = 62
    DEPRECATEDAlarmRemotePowerFaultAtStation = 63
    DEPRECATEDAlarmRemotePowerFault = 64
    DEPRECATEDAlarmPropulsionSystemPowerFault = 65
    AlarmControlSystemPowerFault = 66
    AlarmHydraulicOilLevelLow = 67
    AlarmHydraulicOilTempHigh = 68
    AlarmHydraulicSensorLost = 69
    AlarmJetFreewheeling = 70
    AlarmShaftRPMSensorLost = 71
    AlarmEngineRPMSensorLost = 72
    AlarmEngineTempHigh = 73
    AlarmBackupActivated = 74
    AlarmAutopilotControlError = 75
    AlarmSystemBindingError = 76
    AlarmPropulsionBindingError = 77
    AlarmSystemRedundancyLost = 78
    # This is required for compatibility with Release 1 systems
    DEPRECATEDRelease1NotificationIDCount = 79
    # This is the ID of a special Notification to show when the NotificationID is unrecognised
    AlarmUnknownNotification = 80
    TooManyNotifications = 81
    WarnNoRemoteControlSetInControl = 82
    AlarmJetShaftNotRotating = 83
    GuideToRecentreController = 84
    AlarmRemoteVirtualAnchorInputFault = 85
    AlarmRemoteStationKeepingInputFault = 86
    AlarmRemoteMouseBoatButtonError = 87
    WarnControlModeAndActionActivated = 88
    WarnControlModeAndActionDeactivated = 89
    WarnControlModeAndActionChangeDenied = 90
    DEPRECATEDWarnJETanchorSetPointApplied = 91
    AlarmJETanchorFault = 92
    AlarmJETanchorPoorGPSQuality = 93
    WarnJETanchorNoDifferentialGPS = 94
    AlarmJETanchorMaximumThrust = 95
    WarnJETanchorMaximumThrust = 96
    AlarmJETanchorCannotHoldPosition = 97
    WarnJETanchorCannotHoldPosition = 98
    AlarmJETanchorCannotHoldHeading = 99
    WarnJETanchorCannotHoldHeading = 100
    WarnVirtualAnchorSwing = 101
    WarnJETanchorFunctionNotAvailable = 102
    WarnTransferDeniedNeedsUnlock = 103
    WarnControlTransferLocked = 104
    WarnControlTransferUnlocked = 105
    AlarmHydraulicOilPressureLow = 106
    AlarmHydraulicOilPressureHigh = 107
    AlarmBearingOilLevelLow = 108
    AlarmBearingOilTempHigh = 109
    AlarmBearingOilPressureCritical = 110
    AlarmBearingOilSensorLost = 111
    AlarmRemoteCombinedInputFault = 112
    ConfirmCheckBackupControl = 113
    WarnEngineStartInhibited = 114
    AlarmDisallowedGPSSoftwareVersion = 115
    AlarmLocalActivated = 116
    AlarmDisplayLost = 117
    AlarmLocalOnOffInputFault = 118
    AlarmLocalThrottleInputFault = 119
    AlarmLocalGearboxInputFault = 120
    AlarmLocalSteeringInputFault = 121
    AlarmLocalReverseInputFault = 122
    AlarmLocalNavigationInputFault = 123
    AlarmLocalAlarmSilenceInputFault = 124
    AlarmLocalDisplayControlFault = 125
    AlarmLocalInputLost = 126
    AlarmInterlocksOverridden = 127
    WarnSystemTimeNotSet = 128
    AlarmVoyageDataRecorderInterfaceFault = 129
    ConfirmRegistrationRequired = 130
    ConfirmAndInstructToDeactivateLocal = 131
    ConfirmAndInstructPropulsionLinesNotRemoteControllable = 132
    ConfirmAndInstructBackupPrecludedByLocal = 133
    AlarmJETanchorPrecludedFault = 134
    AlarmHandHeldRemoteDisconnected = 135
    AlarmSystemConstraintsExceeded = 136
    AlarmFailsafeDisconnected = 137
    AlarmEngineLocalControlActive = 138
    WarnPropulsionLineNetworkError = 139
    AlarmJETlinkAddressClaimFailure = 140
    AlarmJETlinkDemandTimeout = 141
    AlarmRemoteBackupActivated = 142
    AlarmCannotControlHeadingAndVelocity = 143
    AlarmElectricMachineControl = 144
    AlarmElectricMachineFeedback = 145
    AlarmBatteryStatusLost = 146
    WarnElectricMachineForcedNeutral = 147
    AlarmBatteryControllerComms = 148
    AlarmElectricalControlSystemComms = 149
    AlarmACIsolatorsOpen = 150
    AlarmBatteryCellTemperatureCriticallyHigh = 151
    AlarmBatteryCellTemperatureLow = 152
    AlarmBatteryCellVoltageHigh = 153
    AlarmBatteryControllerFault = 154
    AlarmBatteryConverterComms = 155
    AlarmBatteryConverterCooling = 156
    AlarmBatteryConverterCurrentHigh = 157
    AlarmBatteryConverterEmergencyStop = 158
    AlarmBatteryConverterFault = 159
    AlarmBatteryConverterLocalControl = 160
    AlarmBatteryConverterTemperatureHigh = 161
    AlarmBatteryConverterVoltageHigh = 162
    AlarmBatteryCooling = 163
    AlarmBatteryCurrentHigh = 164
    AlarmBatteryEmergencyStop = 165
    AlarmBatteryFault = 166
    AlarmBatteryFilterCoilPackTemperatureHigh = 167
    AlarmBatteryFuse = 168
    AlarmBatteryInterlocked = 169
    AlarmBatteryLocalControl = 170
    AlarmBatteryLowStateOfCharge = 171
    AlarmBatteryMaintenanceChargeNeeded = 172
    AlarmBatterySpaceDoorOpen = 173
    AlarmBatterySpaceFireDetected = 174
    AlarmBatterySpaceFireDetection = 175
    AlarmBatterySpaceGasDetected = 176
    AlarmBatterySpaceGasDetection = 177
    AlarmBatterySpaceAmbientTemperatureHigh = 178
    AlarmBatteryTemperatureHigh = 179
    AlarmBatteryTemperatureLow = 180
    AlarmBatteryVoltageHigh = 181
    AlarmBatteryVoltageLow = 182
    AlarmCoolerFuse = 183
    AlarmDCLinkFault = 184
    AlarmDCLinkVoltageHigh = 185
    AlarmDCLinkVoltageLow = 186
    AlarmDCLinkVoltageMeasurement = 187
    AlarmElectricMachineFault = 188
    AlarmElectricMachineTemperatureHigh = 189
    AlarmElectricMachineTemperatureSensor = 190
    AlarmElectricPropulsionCooling = 191
    AlarmElectricalControlSystemFault = 192
    AlarmElectricalSystem24VSupplyRedundancy = 193
    AlarmPropulsionInverterComms = 194
    AlarmPropulsionInverterCurrentHigh = 195
    AlarmPropulsionInverterEmergencyStop = 196
    AlarmPropulsionInverterFault = 197
    AlarmPropulsionInverterFuse = 198
    AlarmPropulsionInverterLocalControl = 199
    AlarmPropulsionInverterPowerLimit = 200
    AlarmPropulsionInverterTemperatureHigh = 201
    AlarmPropulsionInverterVoltageHigh = 202
    AlarmPropulsionInverterDCLinkVoltageLow = 203
    WarnBatteryConverterTemperatureHigh = 204
    WarnBatteryCurrentHigh = 205
    WarnBatteryFilterCoilPackTemperatureHigh = 206
    WarnBatteryTemperatureHigh = 207
    WarnBatteryVoltageLow = 208
    WarnDCLinkVoltageHigh = 209
    WarnDCLinkVoltageLow = 210
    WarnElectricMachineTemperatureHigh = 211
    WarnPropulsionInverterTemperatureHigh = 212
    WarnHybridTransitionFailedToEngageGearbox = 213
    WarnHybridTransitionFailedToDisengageGearbox = 214
    WarnBackflushUnavailable = 215
    WarnTransferDeniedNeedsNeutralIdle = 216
    WarnTransferDeniedNeedsNeutralCentredController = 217
    WarnGearboxControlUnavailableNotInRemote = 218
    WarnGearboxControlUnavailableEngineInLocal = 219
    WarnGearboxControlUnavailableNotInDiesel = 220
    WarnHybridTransitionFailedToEngageAuxiliaryClutch = 221
    WarnHybridTransitionFailedToDisengageAuxiliaryClutch = 222
    AlarmAuxiliaryClutchUncommandedChange = 223
    AlarmInternalCombustionAndElectricMachineRPMControlConflict = 224
    AlarmExternalHybridFeedbackLost = 225
    WarnBowThrusterActivated = 226
    WarnBowThrusterDeactivated = 227
    WarnBowThrusterActivationDenied = 228
    WarnBowThrusterOperationPausedForRecovery = 229
    AlarmBowThrusterHydraulicOilPressureTooLow = 230
    AlarmBowThrusterHydraulicOilPressureTooHigh = 231
    AlarmBowThrusterHydraulicOilLevelTooLow = 232
    AlarmBowThrusterHydraulicSensorLost = 233
    AlarmBowThrusterHydraulicOilTemperatureTooHigh = 234
    AlarmBowThrusterFaultInputActive = 235
    AlarmBowThrusterNotDeployed = 236
    AlarmBowThrusterDeployed = 237
    AlarmBowThrusterActive = 238
    AlarmBowThrusterPortSolenoidCurrentFault = 239
    AlarmBowThrusterStarboardSolenoidCurrentFault = 240
    AlarmBowThrusterRPMFollowUpFault = 241
    AlarmBowThrusterRPMSensorLost = 242
    WarnBowThrusterRecoveryCompleted = 243
    AlarmElectricMachineLocalControlActive = 244
    WarnGearboxControlUnavailableElectricMachineInLocal = 245
    WarnDriveEngagementInhibited = 246
    WarnDriveDisengagementInhibited = 247
    WarnShaftBrakeActivated = 248
    WarnShaftBrakeInhibited = 249
    AlarmShaftBrakeEngagedFault = 250
    AlarmShaftBrakeFollowupFault = 251
    AlarmShaftBrakeFailure = 252
    AlarmShaftBrakeOutputFault = 253
    # This includes None and DEPRECATED, so the count of real Notifications is 2 fewer than this
    NotificationIDCount = 254

''' The Identity Number of a Notification '''
class NotificationID(Enum):
    # 0x0
    _None = 0
    DynamicAutopilotAlign = 1
    DynamicControlSetAlign = 2
    DynamicZeroSpeedIdleAlign = 3
    DynamicReduceThrottles = 4
    DynamicThrottleShutdown = 5
    ConfirmAndInstructToDeactivateBackup = 6
    ConfirmAndInstructToEngageAutopilot = 7
    ConfirmTransferSuccess = 8
    ConfirmAutopilotEngaged = 9
    ConfirmBackflushEngaged = 10
    WarnTransferDenied = 11
    WarnGearShiftInhibited = 12
    WarnThrottleShutdown = 13
    WarnAutopilotEngaged = 14
    WarnAutopilotDisengaged = 15
    WarnAutopilotEngagementDenied = 16
    WarnAutopilotEngagementDeniedAlignment = 17
    WarnBackflushThrottleTooHigh = 18
    WarnBackflushEngagedTooLong = 19
    WarnSystemRedundancyLost = 20
    WarnPropulsionSystemRedundancyLost = 21
    WarnControlStationRedundancyLost = 22
    WarnDisplayAcknowledgeInputFault = 23
    WarnEmergencyAllJetsDisengaged = 24
    WarnNetworkError = 25
    AlarmBackupOnOffInputFault = 26
    AlarmBackupThrottleInputFault = 27
    AlarmBackupGearboxInputFault = 28
    AlarmBackupSteeringInputFault = 29
    AlarmBackupReverseInputFault = 30
    AlarmBackupInputSomeLost = 31
    AlarmBackupInputAllLost = 32
    AlarmBackupLampControlFault = 33
    AlarmRemoteTakeControlInputFault = 34
    AlarmRemoteThrottleInputFault = 35
    AlarmRemoteGearboxInputFault = 36
    AlarmRemoteSteeringInputFault = 37
    AlarmRemoteReverseInputFault = 38
    AlarmRemoteThrottleDemandLost = 39
    AlarmRemoteGearboxDemandLost = 40
    AlarmRemoteSteeringDemandLost = 41
    AlarmRemoteReverseDemandLost = 42
    AlarmRemoteLampControlFault = 43
    AlarmDisplayNavigationInputFault = 44
    AlarmDisplayLampControlFault = 45
    AlarmDisplaySounderControlFault = 46
    AlarmJetSteeringControlFault = 47
    AlarmJetReverseControlFault = 48
    AlarmThrottleFeedbackFault = 49
    AlarmGearboxFeedbackFault = 50
    AlarmJetSteeringFeedbackFault = 51
    AlarmJetReverseFeedbackFault = 52
    AlarmThrottleControl = 53
    AlarmGearboxControl = 54
    AlarmGearboxUncommandedChange = 55
    AlarmRemoteHelmLost = 56
    AlarmRemoteReverseLeverLost = 57
    AlarmRemoteThrottleLeverLost = 58
    AlarmRemoteControlStationLost = 59
    AlarmJetControlLost = 60
    AlarmPropulsionSystemLost = 61
    AlarmDisplayLeaderLost = 62
    DEPRECATEDAlarmRemotePowerFaultAtStation = 63
    DEPRECATEDAlarmRemotePowerFault = 64
    DEPRECATEDAlarmPropulsionSystemPowerFault = 65
    AlarmControlSystemPowerFault = 66
    AlarmHydraulicOilLevelLow = 67
    AlarmHydraulicOilTempHigh = 68
    AlarmHydraulicSensorLost = 69
    AlarmJetFreewheeling = 70
    AlarmShaftRPMSensorLost = 71
    AlarmEngineRPMSensorLost = 72
    AlarmEngineTempHigh = 73
    AlarmBackupActivated = 74
    AlarmAutopilotControlError = 75
    AlarmSystemBindingError = 76
    AlarmPropulsionBindingError = 77
    AlarmSystemRedundancyLost = 78
    # This is required for compatibility with Release 1 systems
    DEPRECATEDRelease1NotificationIDCount = 79
    # This is the ID of a special Notification to show when the NotificationID is unrecognised
    AlarmUnknownNotification = 80
    TooManyNotifications = 81
    WarnNoRemoteControlSetInControl = 82
    AlarmJetShaftNotRotating = 83
    GuideToRecentreController = 84
    AlarmRemoteVirtualAnchorInputFault = 85
    AlarmRemoteStationKeepingInputFault = 86
    AlarmRemoteMouseBoatButtonError = 87
    WarnControlModeAndActionActivated = 88
    WarnControlModeAndActionDeactivated = 89
    WarnControlModeAndActionChangeDenied = 90
    DEPRECATEDWarnJETanchorSetPointApplied = 91
    AlarmJETanchorFault = 92
    AlarmJETanchorPoorGPSQuality = 93
    WarnJETanchorNoDifferentialGPS = 94
    AlarmJETanchorMaximumThrust = 95
    WarnJETanchorMaximumThrust = 96
    AlarmJETanchorCannotHoldPosition = 97
    WarnJETanchorCannotHoldPosition = 98
    AlarmJETanchorCannotHoldHeading = 99
    WarnJETanchorCannotHoldHeading = 100
    WarnVirtualAnchorSwing = 101
    WarnJETanchorFunctionNotAvailable = 102
    WarnTransferDeniedNeedsUnlock = 103
    WarnControlTransferLocked = 104
    WarnControlTransferUnlocked = 105
    AlarmHydraulicOilPressureLow = 106
    AlarmHydraulicOilPressureHigh = 107
    AlarmBearingOilLevelLow = 108
    AlarmBearingOilTempHigh = 109
    AlarmBearingOilPressureCritical = 110
    AlarmBearingOilSensorLost = 111
    AlarmRemoteCombinedInputFault = 112
    ConfirmCheckBackupControl = 113
    WarnEngineStartInhibited = 114
    AlarmDisallowedGPSSoftwareVersion = 115
    AlarmLocalActivated = 116
    AlarmDisplayLost = 117
    AlarmLocalOnOffInputFault = 118
    AlarmLocalThrottleInputFault = 119
    AlarmLocalGearboxInputFault = 120
    AlarmLocalSteeringInputFault = 121
    AlarmLocalReverseInputFault = 122
    AlarmLocalNavigationInputFault = 123
    AlarmLocalAlarmSilenceInputFault = 124
    AlarmLocalDisplayControlFault = 125
    AlarmLocalInputLost = 126
    AlarmInterlocksOverridden = 127
    WarnSystemTimeNotSet = 128
    AlarmVoyageDataRecorderInterfaceFault = 129
    ConfirmRegistrationRequired = 130
    ConfirmAndInstructToDeactivateLocal = 131
    ConfirmAndInstructPropulsionLinesNotRemoteControllable = 132
    ConfirmAndInstructBackupPrecludedByLocal = 133
    AlarmJETanchorPrecludedFault = 134
    AlarmHandHeldRemoteDisconnected = 135
    AlarmSystemConstraintsExceeded = 136
    AlarmFailsafeDisconnected = 137
    AlarmEngineLocalControlActive = 138
    WarnPropulsionLineNetworkError = 139
    AlarmJETlinkAddressClaimFailure = 140
    AlarmJETlinkDemandTimeout = 141
    AlarmRemoteBackupActivated = 142
    AlarmCannotControlHeadingAndVelocity = 143
    AlarmElectricMachineControl = 144
    AlarmElectricMachineFeedback = 145
    AlarmBatteryStatusLost = 146
    WarnElectricMachineForcedNeutral = 147
    AlarmBatteryControllerComms = 148
    AlarmElectricalControlSystemComms = 149
    AlarmACIsolatorsOpen = 150
    AlarmBatteryCellTemperatureCriticallyHigh = 151
    AlarmBatteryCellTemperatureLow = 152
    AlarmBatteryCellVoltageHigh = 153
    AlarmBatteryControllerFault = 154
    AlarmBatteryConverterComms = 155
    AlarmBatteryConverterCooling = 156
    AlarmBatteryConverterCurrentHigh = 157
    AlarmBatteryConverterEmergencyStop = 158
    AlarmBatteryConverterFault = 159
    AlarmBatteryConverterLocalControl = 160
    AlarmBatteryConverterTemperatureHigh = 161
    AlarmBatteryConverterVoltageHigh = 162
    AlarmBatteryCooling = 163
    AlarmBatteryCurrentHigh = 164
    AlarmBatteryEmergencyStop = 165
    AlarmBatteryFault = 166
    AlarmBatteryFilterCoilPackTemperatureHigh = 167
    AlarmBatteryFuse = 168
    AlarmBatteryInterlocked = 169
    AlarmBatteryLocalControl = 170
    AlarmBatteryLowStateOfCharge = 171
    AlarmBatteryMaintenanceChargeNeeded = 172
    AlarmBatterySpaceDoorOpen = 173
    AlarmBatterySpaceFireDetected = 174
    AlarmBatterySpaceFireDetection = 175
    AlarmBatterySpaceGasDetected = 176
    AlarmBatterySpaceGasDetection = 177
    AlarmBatterySpaceAmbientTemperatureHigh = 178
    AlarmBatteryTemperatureHigh = 179
    AlarmBatteryTemperatureLow = 180
    AlarmBatteryVoltageHigh = 181
    AlarmBatteryVoltageLow = 182
    AlarmCoolerFuse = 183
    AlarmDCLinkFault = 184
    AlarmDCLinkVoltageHigh = 185
    AlarmDCLinkVoltageLow = 186
    AlarmDCLinkVoltageMeasurement = 187
    AlarmElectricMachineFault = 188
    AlarmElectricMachineTemperatureHigh = 189
    AlarmElectricMachineTemperatureSensor = 190
    AlarmElectricPropulsionCooling = 191
    AlarmElectricalControlSystemFault = 192
    AlarmElectricalSystem24VSupplyRedundancy = 193
    AlarmPropulsionInverterComms = 194
    AlarmPropulsionInverterCurrentHigh = 195
    AlarmPropulsionInverterEmergencyStop = 196
    AlarmPropulsionInverterFault = 197
    AlarmPropulsionInverterFuse = 198
    AlarmPropulsionInverterLocalControl = 199
    AlarmPropulsionInverterPowerLimit = 200
    AlarmPropulsionInverterTemperatureHigh = 201
    AlarmPropulsionInverterVoltageHigh = 202
    AlarmPropulsionInverterDCLinkVoltageLow = 203
    WarnBatteryConverterTemperatureHigh = 204
    WarnBatteryCurrentHigh = 205
    WarnBatteryFilterCoilPackTemperatureHigh = 206
    WarnBatteryTemperatureHigh = 207
    WarnBatteryVoltageLow = 208
    WarnDCLinkVoltageHigh = 209
    WarnDCLinkVoltageLow = 210
    WarnElectricMachineTemperatureHigh = 211
    WarnPropulsionInverterTemperatureHigh = 212
    WarnHybridTransitionFailedToEngageGearbox = 213
    WarnHybridTransitionFailedToDisengageGearbox = 214
    WarnBackflushUnavailable = 215
    WarnTransferDeniedNeedsNeutralIdle = 216
    WarnTransferDeniedNeedsNeutralCentredController = 217
    WarnGearboxControlUnavailableNotInRemote = 218
    WarnGearboxControlUnavailableEngineInLocal = 219
    WarnGearboxControlUnavailableNotInDiesel = 220
    WarnHybridTransitionFailedToEngageAuxiliaryClutch = 221
    WarnHybridTransitionFailedToDisengageAuxiliaryClutch = 222
    AlarmAuxiliaryClutchUncommandedChange = 223
    AlarmInternalCombustionAndElectricMachineRPMControlConflict = 224
    AlarmExternalHybridFeedbackLost = 225
    WarnBowThrusterActivated = 226
    WarnBowThrusterDeactivated = 227
    WarnBowThrusterActivationDenied = 228
    WarnBowThrusterOperationPausedForRecovery = 229
    AlarmBowThrusterHydraulicOilPressureTooLow = 230
    AlarmBowThrusterHydraulicOilPressureTooHigh = 231
    AlarmBowThrusterHydraulicOilLevelTooLow = 232
    AlarmBowThrusterHydraulicSensorLost = 233
    AlarmBowThrusterHydraulicOilTemperatureTooHigh = 234
    AlarmBowThrusterFaultInputActive = 235
    AlarmBowThrusterNotDeployed = 236
    AlarmBowThrusterDeployed = 237
    AlarmBowThrusterActive = 238
    AlarmBowThrusterPortSolenoidCurrentFault = 239
    AlarmBowThrusterStarboardSolenoidCurrentFault = 240
    AlarmBowThrusterRPMFollowUpFault = 241
    AlarmBowThrusterRPMSensorLost = 242
    WarnBowThrusterRecoveryCompleted = 243
    AlarmElectricMachineLocalControlActive = 244
    WarnGearboxControlUnavailableElectricMachineInLocal = 245
    WarnDriveEngagementInhibited = 246
    WarnDriveDisengagementInhibited = 247
    WarnShaftBrakeActivated = 248
    WarnShaftBrakeInhibited = 249
    AlarmShaftBrakeEngagedFault = 250
    AlarmShaftBrakeFollowupFault = 251
    AlarmShaftBrakeFailure = 252
    AlarmShaftBrakeOutputFault = 253
    WarnAutomaticGearboxActivationDenied = 254
    WarnGearChangeDenied = 255
    AlarmJETfighterOnOffInputFault = 256
    AlarmJETfighterThrottleIdleInputFault = 257
    AlarmJETfighterThrottleInputFault = 258
    WarnJETfighterPriming = 259
    WarnJETfighterActive = 260
    WarnJETfighterPumpStationActive = 261
    WarnJETfighterDeactivated = 262
    WarnJETfighterDeniedOperatingPosition = 263
    WarnJETfighterDeniedThrottleTooHigh = 264
    WarnJETfighterDeniedGearboxEngaged = 265
    WarnJETfighterDeniedCriteriaNotMet = 266
    WarnJETfighterDeniedThreeAxisInControl = 267
    WarnJETfighterExternalFaultInput = 268
    AlarmJETfighterExternalThrottleDemandTooLow = 269
    AlarmJETfighterExternalThrottleDemandTooHigh = 270
    AlarmJETfighterPumpClutchActive = 271
    AlarmJETfighterGearboxRatioControlFault = 272
    AlarmPropulsionLineExtendedIOFault = 273
    AlarmElectricMachineInterfaceFaultPropulsionUnavailable = 274
    AlarmElectricMachineInterfaceFaultHybridUnavailable = 275
    AlarmElectricMachineControlCommsPropulsionUnavailable = 276
    AlarmElectricMachineControlCommsHybridUnavailable = 277
    WarnGearboxControlUnavailableShaftBrakeEngaged = 278
    WarnGearboxControlUnavailableNoElectricMachineControl = 279
    WarnDPxActivated = 280
    ConfirmDPDeactivated = 281
    ConfirmDPxDeniedByLocal = 282
    ConfirmDPxDeniedByBackup = 283
    ConfirmDPxDeniedByRemoteOverride = 284
    ConfirmDPxDeniedByDirect1 = 285
    ConfirmDPxDeniedByDirect2 = 286
    AlarmDPxDeniedEmergencyDisengage = 287
    AlarmDPxDeniedEngineLocal = 288
    AlarmDPxDeniedGearboxNotInDrive = 289
    AlarmDPxDeniedNoGearboxControl = 290
    AlarmDPxDeniedNoEngineControl = 291
    AlarmDPxDeniedNoJetControl = 292
    AlarmDPxDeniedInvalidDemand = 293
    AlarmNoDPxControl = 294
    AlarmExternalDisplayPowerRedundancyLost = 295
    AlarmEHDUCommunicationsFromAVXLost = 296
    AlarmEHDUPropulsionCommunicationsFromAVXLost = 297
    AlarmEHDUXCICommunicationsFromAVXLost = 298
    AlarmLostElectricalSystemInterface = 299
    AlarmLostElectricalSystemInterfaceRedundancy = 300
    AlarmBatteryControllerRedundancy = 301
    AlarmElectricalControlSystemRedundancy = 302
    AlarmGeneratorEngineFault = 303
    AlarmGeneratorEngineEmergencyStopActivated = 304
    WarnGeneratorElectricMachineTemperatureTooHigh = 305
    AlarmGeneratorElectricMachineTemperatureTooHigh = 306
    AlarmGeneratorElectricMachineTemperatureSensor = 307
    AlarmGeneratorInverterFault = 308
    AlarmGeneratorInverterEmergencyStopActivated = 309
    AlarmGeneratorInverterCommsFault = 310
    WarnGeneratorInverterTemperatureTooHigh = 311
    AlarmGeneratorInverterTemperatureTooHigh = 312
    AlarmGeneratorInverterPowerLimit = 313
    AlarmGeneratorInverterResolverFault = 314
    AlarmGeneratorInverterEarthFault = 315
    AlarmGeneratorInverterLocalControlComms = 316
    WarnElectricMachineBearingTemperatureHigh = 317
    AlarmElectricMachineBearingTemperatureHigh = 318
    WarnElectricMachineWindingTemperatureHigh = 319
    AlarmElectricMachineWindingTemperatureHigh = 320
    AlarmPropulsionInverterResolverFault = 321
    AlarmPropulsionInverterEarthFault = 322
    AlarmPropulsionInverterLocalControlComms = 323
    WarnHouseLoadFilterTemperatureHigh = 324
    WarnHouseLoadTransformerTemperatureHigh = 325
    AlarmHouseLoadTemperatureSensor = 326
    AlarmHouseLoadFilterTemperatureHigh = 327
    AlarmHouseLoadTransformerTemperatureHigh = 328
    AlarmHouseLoadInverterFault = 329
    AlarmHouseLoadInverterLocalControl = 330
    AlarmHouseLoadInverterDCLinkVoltageLow = 331
    AlarmHouseLoadInverterTemperatureHigh = 332
    AlarmHouseLoadInverterEmergencyStop = 333
    AlarmHouseLoadInverterComms = 334
    AlarmHouseLoadInverterPowerLimit = 335
    AlarmHouseLoadInverterLocalControlComms = 336
    WarnHouseLoadInverterTemperatureHigh = 337
    AlarmBatteryFilterCoilPackTemperatureSensor = 338
    AlarmElectricalControlSystemToBatteryStringControllerComms = 339
    AlarmElectricPropulsion24VSupplyRedundancy = 340
    AlarmBatteryConverter24VSupplyRedundancy = 341
    AlarmDCLink24VSupplyRedundancy = 342
    AlarmBatteryCellTemperatureHigh = 343
    WarnBatteryCellVoltageHigh = 344
    WarnBatteryCellVoltageLow = 345
    AlarmBatteryCellVoltageLow = 346
    AlarmBatterySafetyShutdown = 347
    AlarmBatteryGroundFault = 348
    AlarmBatteryContactorFault = 349
    AlarmBatteryLowTemperatureChargeCurrentHigh = 350
    WarnBatteryInternalComms = 351
    AlarmBatteryCoolantLeak = 352
    AlarmBatteryCoolantTemperatureHigh = 353
    AlarmBatteryCoolantTemperatureSensor = 354
    AlarmExternalElectricAndHybridInputFault = 355
    AlarmElectricalSystemModeControlFault = 356
    AlarmGeneratorStartedUnexpectedly = 357
    AlarmBatteryHVILFault = 358
    WarnBatteryInternalCommsRedundancy = 359
    WarnBatteryServiceRequired = 360
    WarnBatteryPreChargeFailed = 361
    AlarmBatteryControllerCommsRedundancy = 362
    WarnDCLinkTemperatureHigh = 363
    AlarmDCLinkTemperatureHigh = 364
    AlarmElectricalControlSystemHardwareFault = 365
    AlarmGeneratorInverter24VSupplyRedundancy = 366
    AlarmHouseLoadInverter24VSupplyRedundancy = 367
    AlarmPropulsionInverterEmergencyStopInput = 368
    WarnElectricalControlSystemHardwareFault = 369
    AlarmGeneratorEngineStartFailed = 370
    WarnGeneratorEngineNoLongerReady = 371
    AlarmGeneratorEngineNoLongerReady = 372
    AlarmGeneratorEmergencyStart = 373
    WarnGeneratorEngineFault = 374
    AlarmShoreChargingSequenceFailed = 375
    AlarmShoreChargingFault = 376
    AlarmShoreChargingChargerIncompatible = 377
    AlarmShoreChargingChargerFault = 378
    AlarmShoreChargingControllerFault = 379
    AlarmShoreChargingControllerComms = 380
    AlarmShoreChargingSafetyShutdown = 381
    AlarmShoreChargeController24VSupplyRedundancy = 382
    AlarmGeneratorStoppedUnexpectedly = 383
    AlarmBatteryCellsOutOfBalance = 384
    AlarmGeneratorInverterLocalControl = 385
    AlarmDCLinkInsulation = 386
    WarnBowThrusterAvailable = 387
    WarnBowThrusterUnavailable = 388
    WarnBatteryLowStateOfCharge = 389
    AlarmBatteryLowStateOfChargeAndGeneratorStarted = 390
    AlarmHouseLoadInverterBreakerOpen = 391
    WarnShoreChargingTemperatureHigh = 392
    AlarmShoreChargingTemperatureSensor = 393
    AlarmShoreChargingTemperatureHigh = 394
    AlarmBatteryConnectionFailed = 395
    AlarmGeneratorControlFault = 396
    AlarmDCLinkInsulationMonitorDisabledUnexpectedly = 397
    AlarmHouseLoadControlFault = 398
    # This includes None and DEPRECATED, so the count of real Notifications is 2 fewer than this
    NotificationIDCount = 399

''' Defined Sounds used for Notifications. '''
class NotificationSound(Enum):
    # 0x0
    Silence = 0
    ThreeVeryShortBeeps = 1
    OneShortBeep = 2
    TwoShortBeeps = 3
    OneLongBeep = 4
    TwoLongBeeps = 5
    Continuous = 6
    Count = 7
    Invalid = 8

''' Mode of a Propulsion-Line. Abbreviations should be at most 2 characters. These are from the Systems Team '''
class PropulsionLineMode(Enum):
    # 0x0
    Initial = 0
    ThrottleShutdown = 1
    Local = 2
    Backup = 3
    Remote = 4
    Direct = 5
    Unknown = 6

''' Operating condition of a Node '''
class OperatingCondition(Enum):
    # 0x0
    NonFunctional = 0
    NonParticipating = 1
    FullyOperational = 2
    OperationalWithNonCriticalFaults = 3

''' The function of a Bound Button. A subset of AVX3::Button::Function (see Button.h)
only containing functions that can be re-assigned by Binding. '''
class BoundButtonFunction(Enum):
    # 0x0
    NoFunction = 0
    PortOuterGearboxControl = 1
    PortInnerGearboxControl = 2
    CentrePortGearboxControl = 3
    CentreStarboardGearboxControl = 4
    CentreGearboxControl = 5
    StarboardInnerGearboxControl = 6
    StarboardOuterGearboxControl = 7
    DisplaySoftButton = 8
    VirtualAnchor = 9
    StationKeeping = 10
    HybridAutomatic = 11
    HybridElectric = 12
    HybridBoost = 13
    HybridDiesel = 14
    HybridGeneration = 15

''' The index of each ButtonState for the HardButtons in messages sent by SDUConsoles.
Not sent over the wire, but used to encode and decode HardButton arrays that are sent over the wire. '''
class SDUConsoleButtonIndex(Enum):
    # 0x0
    NavigateUp = 0
    NavigateSelect = 1
    NavigateDown = 2
    AlarmAckOrSilence = 3

''' The index of each ButtonState for the HardButtons in messages sent by PCUBackups.
Not sent over the wire, but used to encode and decode HardButton arrays that are sent over the wire. '''
class PCUBackupButtonIndex(Enum):
    # 0x0
    SharedGearbox = 0

''' The index of each ButtonState for the HardButtons in messages sent by MBUConsoles.
Not sent over the wire, but used to encode and decode HardButton arrays that are sent over the wire. '''
class MBUConsoleButtonIndex(Enum):
    # 0x0
    Hold = 0
    GainDecrement = 1
    GainIncrement = 2

''' The index of each ButtonState for the HardButtons in messages sent by XCIUControlInterfaces.
Not sent over the wire, but used to encode and decode HardButton arrays that are sent over the wire. '''
class XCIUControlInterfaceButtonIndex(Enum):
    # 0x0
    PortOuterGearboxControl = 0
    PortInnerGearboxControl = 1
    StbdInnerGearboxControl = 2
    StbdOuterGearboxControl = 3

''' Specifies a Node F/W type AND its current H/W-S/W interface for the AVX3
Product Family.
Whenever a H/W change is made that is incompatible with existing S/W a new
number is allocated.
There is no partitioning of this number space into Node types - you just
allocate the next available number. E.g.:-
H[n]_[UnitType][NodeType][MicroType]_v[Version] = n
Note that each Micro type also has a 'baseline' EnvironmentDescriptor used
as a fall-back when the Identity / Hardware Table is not available.
Apps that need to run even if the hardware table is invalid (e.g. HWV) must
use this value in their compatibility table.
Boot checks that this EnvironmentDescriptor OR the (valid) Hardware Table /
EnvironmentDescriptor appears in the application's compatibility table.
These names come from the SID. See:
"\\hamctl\Information Libraries\Activities Library\Asset Activities\Control Systems\AVX3\Development\Design\2015-01 Part Numbering\AVX3 Unit naming and Parts Numbering.xlsx"
: 'Unit Numbers'
"http://hamctl/svn/Systems/trunk/AVX/03%20System%20Design/02%20System%20Implementation/AVX3_R1_MISC_007_AVX%20System%20Implementation%20Document.xlsx"
: 'Unit Glossary'
"http://hamctl/svn/Systems/trunk/AVX/03%20System%20Design/01%20System%20Requirements/02%20Systems%20Models%20(SYSML)/AVX3_R1_PKG_010_SystemModel.xmind"
: 'System Model: Network Topology' - 'Network Nodes' Table '''
class EnvironmentDescriptor(Enum):
    # 0x0: An invalid value
    Invalid = 0
    # 0x1
    E1_CIUmainF303 = 1
    # 0x2
    E2_NTUmainF405 = 2
    # 0x3
    E3_VCUmainF405 = 3
    # 0x4
    E4_VCUgateF405 = 4
    # 0x5
    E5_SDUmainF405 = 5
    # 0x6
    E6_SDUapiF405 = 6
    # 0x7
    E7_SDUcomColibriiMX6 = 7
    # 0x8
    E8_CIUmainF303_v1 = 8
    # 0x9
    E9_NTUmainF405_v1 = 9
    # 0xa
    E10_VCUmainF405_v1 = 10
    # 0xb
    E11_VCUgateF405_v1 = 11
    # 0xc
    E12_SDUmainF405_v1 = 12
    # 0xd
    E13_SDUapiF405_v1 = 13
    # 0xe
    E14_SDUcomColibriiMX6_v1 = 14
    # 0xf
    E15_JCUmainF405_v1 = 15
    # 0x11
    E17_XIUmainF303 = 17
    # 0x12
    E18_XIUxiF303 = 18
    # 0x13
    E19_XIUmainF303_v1 = 19
    # 0x14
    E20_XIUxiF303_v1 = 20
    # 0x15
    E21_PCUmainF405 = 21
    # 0x16
    E22_PCUbackupF405 = 22
    # 0x17
    E23_PCUmainF405_v1 = 23
    # 0x18
    E24_PCUbackupF405_v1 = 24
    # 0x19
    E25_BIUmainF303 = 25
    # 0x1a
    E26_BIUmainF303_v1 = 26
    # 0x1b
    E27_JCUmainF405 = 27
    # 0x1c
    E28_MBUmainF405 = 28
    # 0x1d
    E29_MBUmainF405_v1 = 29
    # 0x1e
    E30_ACUmainF405 = 30
    # 0x20
    E32_ACUmainF405_v1 = 32
    # 0x21
    E33_ACUacF405 = 33
    # 0x22
    E34_ACUacF405_v1 = 34
    # 0x23
    E35_LCUmainF405 = 35
    # 0x24
    E36_LCUmainF405_v1 = 36
    # 0x25
    E37_SDUcomColibriiMX6_v2 = 37
    # 0x26
    E38_PCUmainF405_v2 = 38
    # 0x27
    E39_PCUbackupF405_v2 = 39
    # 0x28
    E40_GXIUmainF405_v1 = 40
    # 0x29
    E41_GXIUxiF405_v1 = 41
    # 0x2a
    E42_GPIUmainF405 = 42
    # 0x2b
    E43_GPIUmainF405_v1 = 43
    # 0x2c
    E44_xJUmainF405 = 44
    # 0x2d
    E45_xJUmainF405_v1 = 45
    # 0x2e
    E46_HRIUmainF405 = 46
    # 0x2f
    E47_HRIUmainF405_v1 = 47
    # 0x30
    E48_EIUmainF303 = 48
    # 0x31
    E49_EIUmainF303_v1 = 49
    # 0x32
    E50_EIUethF469 = 50
    # 0x33
    E51_EIUethF469_v1 = 51
    # 0x34
    E52_CCUmainF469 = 52
    # 0x35
    E53_CCUmainF469_v1 = 53
    # 0x36
    E54_LCUmainF405_v2 = 54
    # 0x10
    Reserved0 = 16
    # 0x1f
    Reserved1 = 31
    # 0x38
    Reserved2 = 56
    # 0xff: Probably unprogrammed Flash
    Unknown = 255

''' AVX3 Unit Types.
Associates a Unit Type name with an ID for the AVX3 Product Family.
These names come from the SID. See:
"\\hamctl\Information Libraries\Activities Library\Asset Activities\Control Systems\AVX3\Development\Design\2015-01 Part Numbering\AVX3 Unit naming and Parts Numbering.xlsx"
: 'Unit Numbers'
"http://hamctl/svn/Systems/trunk/AVX/03%20System%20Design/02%20System%20Implementation/AVX3_R1_MISC_007_AVX%20System%20Implementation%20Document.xlsx"
: 'Unit Glossary'
"http://hamctl/svn/Systems/trunk/AVX/03%20System%20Design/01%20System%20Requirements/02%20Systems%20Models%20(SYSML)/AVX3_R1_PKG_010_SystemModel.xmind"
: 'System Model: Network Topology' - 'Network Nodes' Table '''
class UnitType(Enum):
    # 0x0
    Invalid = 0
    # 0x1: Helm Wheel Unit
    HWU = 1
    # 0x2: Helm Joystick Unit
    HJU = 2
    # 0x3: Dual Lever Unit
    DLU = 3
    # 0x4: Backup Input Unit
    BIU = 4
    # 0x5: Station Display Unit
    SDU = 5
    # 0x6: Vessel Control Unit
    VCU = 6
    # 0x7: Network Tee Unit
    NTU = 7
    # 0x8: Jet Control Unit
    JCU = 8
    # 0x9: Propulsion Control Unit
    PCU = 9
    # 0xa: eXternal Interface Unit
    XIU = 10
    # 0xb: Support Tool Unit
    STU = 11
    # 0xc: MouseBoat Unit
    MBU = 12
    # 0xd: Advanced Control Unit
    ACU = 13
    # 0xe: Local Control Unit
    LCU = 14
    # 0xf: eXternal Control Interface Unit
    XCIU = 15
    # 0x10: Voyage Data Recorder Interface Unit
    VDRIU = 16
    # 0x11: Helm Tiller Unit
    HTU = 17
    # 0x12: Hand-held Remote Interface Unit
    HRIU = 18
    # 0x13: Hand-held Remote Joystick Unit
    HRJU = 19
    # 0x14: Manoeuvring Joystick Unit
    MJU = 20
    # 0x15: Steering Joystick Unit
    SJU = 21
    # 0x16: Dynamic Positioning Interface Unit
    DPIU = 22
    # 0x17: Electric System Interface Unit
    ESIU = 23
    # 0x18: Ethernet Interface Unit
    EIU = 24
    # 0x19: Combined Control Unit
    CCU = 25
    # 0x1a: 2-Axis Manoeuvring Joystick Unit
    SMJU = 26
    # 0x1b: Bow Thruster Control Unit
    BTCU = 27
    # 0x1c: Bow Thruster Interface Unit
    BTIU = 28
    # 0x1d: Bow Thruster Joystick Unit
    BTJU = 29
    # 0x1e: Fire Fighting Control Unit
    FFCU = 30
    # 0x1f: Propulsion Control eXpansion Unit
    PCXU = 31
    # 0xff: Probably unprogrammed Flash
    Unknown = 255

''' AVX3 Application Types.
Associates an application name with an ID for the AVX3 Product Family.
Applications are specific to a Unit Micro but can support multiple
EnvironmentDescriptors.
These names come from the SID. See:
"\\hamctl\Information Libraries\Activities Library\Asset Activities\Control Systems\AVX3\Development\Design\2015-01 Part Numbering\AVX3 Unit naming and Parts Numbering.xlsx"
: 'Unit Numbers'
"http://hamctl/svn/Systems/trunk/AVX/03%20System%20Design/02%20System%20Implementation/AVX3_R1_MISC_007_AVX%20System%20Implementation%20Document.xlsx"
: 'Unit Glossary'
"http://hamctl/svn/Systems/trunk/AVX/03%20System%20Design/01%20System%20Requirements/02%20Systems%20Models%20(SYSML)/AVX3_R1_PKG_010_SystemModel.xmind"
: 'System Model: Network Topology' - 'Network Nodes' Table '''
class AppType(Enum):
    # 0x1
    CIUmainBootloader = 1
    # 0x2
    NTUmainBootloader = 2
    # 0x3
    VCUmainBootloader = 3
    # 0x4
    VCUgateBootloader = 4
    # 0x5
    CIUmainHWV = 5
    # 0x6
    NTUmainHWV = 6
    # 0x7
    VCUmainHWV = 7
    # 0x8
    VCUgateHWV = 8
    # 0x9
    CIUConsoleNode = 9
    # 0xa
    NTUMonitorNode = 10
    # 0xb
    VCUControlNode = 11
    # 0xc
    VCUGateKeeperNode = 12
    # 0xd
    SDUmainBootloader = 13
    # 0xe
    SDUapiBootloader = 14
    # 0xf
    SDUmainHWV = 15
    # 0x10
    SDUapiHWV = 16
    # 0x11
    SDUConsoleNode = 17
    # 0x12
    SDUAPINode = 18
    # 0x13
    JCUControlNode = 19
    # 0x14
    JCUmainHWV = 20
    # 0x15
    JCUmainBootloader = 21
    # 0x16
    XIUmainBootloader = 22
    # 0x17
    XIUmainHWV = 23
    # 0x18
    XIUBusGuardianNode = 24
    # 0x19
    XIUxiBootloader = 25
    # 0x1a
    XIUxiHWV = 26
    # 0x1b
    XIUExternalInterfaceNode = 27
    # 0x1c
    PCUmainBootloader = 28
    # 0x1d
    PCUbackupBootloader = 29
    # 0x1e
    PCUmainHWV = 30
    # 0x1f
    PCUbackupHWV = 31
    # 0x20
    PCUPropulsionLineNode = 32
    # 0x21
    PCUBackupControlNode = 33
    # 0x22
    BIUConsoleNode = 34
    # 0x23
    BIUmainBootloader = 35
    # 0x24
    BIUmainHWV = 36
    # 0x25
    SDUDisplayNode = 37
    # 0x26
    SDUcomHWV = 38
    # 0x27
    ExternalSupportNode = 39
    # 0x28
    RemoteSupportNode = 40
    # 0x29
    MBUmainBootloader = 41
    # 0x2a
    MBUmainHWV = 42
    # 0x2b
    MBUConsoleNode = 43
    # 0x2c
    ACUmainBootloader = 44
    # 0x2d
    ACUacBootloader = 45
    # 0x2e
    ACUmainHWV = 46
    # 0x2f
    ACUacHWV = 47
    # 0x30
    ACUBusGuardianNode = 48
    # 0x31
    ACUControlNode = 49
    # 0x32
    LCUmainBootloader = 50
    # 0x33
    LCUmainHWV = 51
    # 0x34
    LCULocalControlNode = 52
    # 0x35
    XCIUBusGuardianNode = 53
    # 0x36
    XCIUControlInterfaceNode = 54
    # 0x37
    VDRIUBusGuardianNode = 55
    # 0x38
    VDRIUExternalInterfaceNode = 56
    # 0x39
    GPIUmainBootloader = 57
    # 0x3a
    GPIUmainHWV = 58
    # 0x3b
    xJUmainBootloader = 59
    # 0x3c
    xJUmainHWV = 60
    # 0x3d
    HRIUmainBootloader = 61
    # 0x3e
    HRIUmainHWV = 62
    # 0x3f
    HRIURemoteInterfaceNode = 63
    # 0x40
    HRJUConsoleNode = 64
    # 0x41
    DPIUExternalInterfaceNode = 65
    # 0x42
    ESIUBusGuardianNode = 66
    # 0x43
    ESIUControlInterfaceNode = 67
    # 0x44
    xJUConsoleNode = 68
    # 0x45
    EIUmainBootloader = 69
    # 0x46
    EIUethBootloader = 70
    # 0x47
    EIUmainHWV = 71
    # 0x48
    EIUethHWV = 72
    # 0x49
    CCUmainBootloader = 73
    # 0x4a
    CCUmainHWV = 74
    # 0x4b
    CCUControlNode = 75
    # 0x4c
    BTCUControlNode = 76
    # 0x4d
    BTIUExternalInterfaceNode = 77
    # 0x4e
    BTJUConsoleNode = 78
    # 0x4f
    FFCUConsoleNode = 79
    # 0x50
    PCXUInputOutputNode = 80
    # 0xfe
    Experiment = 254
    # 0xffff: Probably unprogrammed Flash
    Unknown = 65535

class NodeType(Enum):
    # 0x0
    Invalid = 0
    # Support Node
    Support = 1
    # Helm Wheel Unit (CIU) Console Node
    HWUConsole = 2
    # Helm Joystick Unit (CIU) Console Node
    HJUConsole = 3
    # Dual Lever Unit (CIU) Console Node
    DLUConsole = 4
    # Station Display Unit Console Node
    SDUConsole = 5
    # Station Display Unit Display Node
    SDUDisplay = 6
    # Station Display Unit Autopilot Interface Node
    SDUAPI = 7
    # Backup Input Unit Console Node
    BIUConsole = 8
    # eXternal Interface Unit Bus Guardian Node
    XIUBusGuardian = 9
    # eXternal Interface Unit External Interface Node
    XIUExternalInterface = 10
    # Vessel Control Unit Control Node
    VCUControl = 11
    # Vessel Control Unit Gate-Keeper Node
    VCUGateKeeper = 12
    # Network Tee Unit Monitor Node
    NTUMonitor = 13
    # Propulsion Control Unit Propulsion-Line Node
    PCUPropulsionLine = 14
    # Propulsion Control Unit Backup Control Node
    PCUBackupControl = 15
    # Jet Control Unit Control Node
    JCUControl = 16
    # MouseBoat Unit Console Node
    MBUConsole = 17
    # Advanced Control Unit Bus Guardian Node
    ACUBusGuardian = 18
    # Advanced Control Unit Control Node
    ACUControl = 19
    # Local Control Unit Local Control Node
    LCULocalControl = 20
    # eXternal Control Interface Unit Control Interface Node
    XCIUControlInterface = 21
    # eXternal Control Interface Unit Bus Guardian Node
    XCIUBusGuardian = 22
    # Voyage Data Recorder Interface Unit External Interface Node
    VDRIUExternalInterface = 23
    # Voyage Data Recorder Interface Unit Bus Guardian Node
    VDRIUBusGuardian = 24
    # Helm Tiller Unit (CIU) Console Node
    HTUConsole = 25
    # Station Display Unit (SDU) Support Node
    SDUSupport = 26
    # Hand-held Remote Interface Unit (HRIU) Remote Interface Node
    HRIURemoteInterface = 27
    # Hand-held Remote Joystick Unit (xJU) Console Node
    HRJUConsole = 28
    # Manoeuvring Joystick Unit (xJU) Console Node
    MJUConsole = 29
    # Steering Joystick Unit (xJU) Console Node
    SJUConsole = 30
    # Dynamic Positioning Interface Unit (GPIU) External Interface Node
    DPIUExternalInterface = 31
    # Electric System Control Interface Unit Control Interface Node
    ESIUControlInterface = 32
    # Electric System Control Interface Unit Bus Guardian Node
    ESIUBusGuardian = 33
    # Combined Control Unit Control Node
    CCUControl = 34
    # 2-Axis Manoeuvring Joystick Unit (xJU) Console Node
    SMJUConsole = 35
    # Bow Thruster Control Unit (JCU) Control Node
    BTCUControl = 36
    # Bow Thruster Interface Unit (GPIU) External Interface Node
    BTIUExternalInterface = 37
    # Bow Thruster Joystick Unit (xJU) Console Node
    BTJUConsole = 38
    # Fire Fighting Control Unit (xJU) Console Node
    FFCUConsole = 39
    # Propulsion Control eXpansion Unit (GPIU) Input-Output Node
    PCXUInputOutput = 40
    Count = 41
    # 0x3f
    Unknown = 63

''' State of the leader. '''
class LeadershipState(Enum):
    # 0x0
    Uninitialised = 0
    LocalInitialised = 1
    Activating = 2
    StandDown = 3
    Standby = 4
    Active = 5
    StandDownReserve = 6
    Reserve = 7

''' The Group a Node belongs to or leads. '''
class Group(Enum):
    # 0x0
    _None = 0
    Backup = 1
    Vessel = 2
    PropulsionLine = 3
    Support = 4
    Private = 5
    VesselOrPropulsionLine = 6

''' Non-volatile file-system directory names. The names give a hint at their intended use, and
named directories should be considered reserved; storing data in an already named directory
will probably lead to bad things happening. '''
class DirectoryID(Enum):
    # 0x0
    Root = 0
    # 0x1
    NodeRecordStore0 = 1
    # 0x2
    MemberMapStore0 = 2
    # 0x3
    NodeRecordStore1 = 3
    # 0x4
    MemberMapStore1 = 4
    # 0x5
    PersistentVariables = 5
    # 0x6
    Adjustments = 6
    # 0x7
    RegistrationStore0 = 7
    # 0x8
    RegistrationStore1 = 8
    # 0x9
    Backup = 9
    # 0xa
    ParametersStore0 = 10
    # 0xb
    ParametersStore1 = 11
    # 0xf
    Last = 15

''' Non-volatile file-system file names for the Root Directory. This is (logically at least) derived from the HJTypes::FileID base
type. The intent is to prevent the same ID being used inadvertently by different areas of the code. This only covers the root directory,
as the other directories are typically allocated to a code function, and it is up the usage to prevent ID clash.
Allocations of file id's, such as here, and including macros and functions that calculate File id's based on PGN etc, are to be tagged
with FILEID (uppercase) to enable easy searching. '''
class RootFileID(Enum):
    # 0x0
    _None = 0
    # 0x1
    ActiveSetFlag = 1
    # 0x2
    VesselActiveParameterKey = 2
    # 0x3
    StoreParameterKey = 3
    # 0xffffffff
    Last = 4294967295

class AdjustmentsRecordID(Enum):
    # 0x0
    _None = 0
    # 0x10
    VesselAdjustments = 16
    # 0x20: Base value that has the Propulsion-Line Location added to make a specific instance
    PropulsionLineAdjustments = 32
    # 0x20
    PropulsionLineAdjustmentsPortOuter = 32
    # 0x21
    PropulsionLineAdjustmentsStarboardOuter = 33
    # 0x22
    PropulsionLineAdjustmentsPortInner = 34
    # 0x23
    PropulsionLineAdjustmentsStarboardInner = 35
    # 0x24
    PropulsionLineAdjustmentsCentre = 36
    # 0x25
    PropulsionLineAdjustmentsCentrePort = 37
    # 0x26
    PropulsionLineAdjustmentsCentreStarboard = 38
    # 0xff
    Cache = 255

class AdjustmentItemID(Enum):
    # 0x0
    _None = 0
    IlluminationLevelArea0 = 1
    IlluminationLevelArea1 = 2
    IlluminationLevelArea2 = 3
    IlluminationLevelArea3 = 4
    IlluminationLevelArea4 = 5
    IlluminationLevelArea5 = 6
    ThreeAxisGain = 7
    VesselIdleThrottle = 8
    VesselZeroSpeed = 9
    VesselDeadAhead = 10
    VesselSwayRotationCompensation = 11
    EngineSync = 12
    JetAnchorThrowLength = 13
    HelmCurve = 14
    VolumeControlArea0 = 15
    VolumeControlArea1 = 16
    VolumeControlArea2 = 17
    VolumeControlArea3 = 18
    VolumeControlArea4 = 19
    VolumeControlArea5 = 20
    Language = 21
    NightVisionMode = 22
    NightVisionIlluminationLevelArea0 = 23
    NightVisionIlluminationLevelArea1 = 24
    NightVisionIlluminationLevelArea2 = 25
    NightVisionIlluminationLevelArea3 = 26
    NightVisionIlluminationLevelArea4 = 27
    NightVisionIlluminationLevelArea5 = 28
    BowThrusterMode = 29
    VirtualAnchorMode = 30
    # 0x40
    MinimumThrottleOutput = 64
    MaximumThrottleOutput = 65
    SteeringOpenLoopCurrent = 66
    SteeringOpenLoopPulseTime = 67
    ReverseOpenLoopCurrent = 68
    ReverseOpenLoopPulseTime = 69
    ForceOpenLoopBackup = 70
    PowerModeLock = 71
    DPOverride = 72

''' Abbreviations must be used for a fault name greater than 29 characters. '''
class ACUBusGuardianFaultFlagID(Enum):
    # 0x0
    UnitMaturity = 0
    PowerInput48V = 1
    PowerInternal5V = 2
    PowerMonitorCalibration = 3
    LeaderCommunication = 4
    CANBus = 5
    ACUControlLink = 6
    ApplicationEnvironment = 7
    LoadedApplication = 8
    NodeRecordVersion = 9
    NodeRecordContent = 10
    NonVolatileFileSystem = 11
    PowerInternal3V3 = 12
    InvalidHardwareTable = 13
    SystemConstraintsExceeded = 14
    ParameterKey = 15
    NonVolatileStorageDevice = 16
    Number = 17

''' Generic id for use with Flags type. '''
class GenericFaultFlagID(Enum):
    # 0x80
    Count = 128

''' Abbreviations must be used for a fault name greater than 29 characters. '''
class ACUControlFaultFlagID(Enum):
    # 0x0
    UnitMaturity = 0
    PowerInput48V = 1
    PowerInternal5V = 2
    PowerMonitorCalibration = 3
    LeaderCommunication = 4
    CANExternalBus = 5
    ACUBusGuardian0Link = 6
    ACUBusGuardian1Link = 7
    ApplicationEnvironment = 8
    LoadedApplication = 9
    NodeRecordVersion = 10
    NodeRecordContent = 11
    SourceRedundancy = 12
    NonVolatileFileSystem = 13
    SourceFunctionality = 14
    PowerInternal3V3 = 15
    PowerOutputCAN = 16
    PowerOutputSerial = 17
    GPSInput = 18
    NoGPS = 19
    DegradedGPS = 20
    DifferentialGPSInput = 21
    NoDifferentialGPS = 22
    MaximumThrust = 23
    MotionSensorInput = 24
    DegradedMotionSensor = 25
    DisallowedGPSSoftwareVersion = 26
    AdvancedControlsSetup = 27
    AdvancedControlsMeasurements = 28
    InvalidHardwareTable = 29
    SystemConstraintsExceeded = 30
    ParameterKey = 31
    NonVolatileStorageDevice = 32
    Number = 33

''' Abbreviations must be used for a fault name greater than 29 characters '''
class BIUConsoleFaultFlagID(Enum):
    # 0x0
    UnitMaturity = 0
    PowerInput48V = 1
    PowerInternal5V = 2
    PowerInternal5VExternal = 3
    PowerInternal3V3 = 4
    PowerMonitorCalibration = 5
    LeaderCommunication = 6
    CANBackupBus = 7
    ApplicationEnvironment = 8
    LoadedApplication = 9
    NodeRecordVersion = 10
    NodeRecordContent = 11
    OnOffButton = 12
    RPMPlusButton = 13
    RPMMinusButton = 14
    GearboxButton = 15
    SteeringPlusButton = 16
    SteeringMinusButton = 17
    ReversePlusButton = 18
    ReverseMinusButton = 19
    NonVolatileFileSystem = 20
    InvalidHardwareTable = 21
    SystemConstraintsExceeded = 22
    ParameterKey = 23
    NonVolatileStorageDevice = 24
    Number = 25

''' Abbreviations must be used for a fault name greater than 29 characters '''
class BTCUControlFaultFlagID(Enum):
    # 0x0
    UnitMaturity = 0
    ApplicationEnvironment = 1
    LoadedApplication = 2
    InvalidHardwareTable = 3
    NodeRecordVersion = 4
    NodeRecordContent = 5
    NonVolatileFileSystem = 6
    SystemConstraintsExceeded = 7
    ParameterKey = 8
    PowerInput48V = 9
    PowerMonitorCalibration = 10
    PowerOutputSensor5V = 11
    PowerOutputJHPU5V = 12
    PowerOutputFlex12V = 13
    PowerOutputRPM12V = 14
    PowerInternal5V = 15
    PowerInternal13V6 = 16
    PowerInternal12V = 17
    PowerInternal3V3 = 18
    CANBus = 19
    SourceFunctionality = 20
    LeaderCommunication = 21
    CurrentController = 22
    ShaftSpeedSensor = 23
    HydraulicOilPumpTemperatureSensor = 24
    HydraulicOilPumpLevelSensor = 25
    HydraulicOilPumpTemperature = 26
    HydraulicOilPumpLevel = 27
    HydraulicOilPumpPressureSensor = 28
    HydraulicOilPumpPressureLow = 29
    HydraulicOilPumpPressureHigh = 30
    BowThrusterFaultInput = 31
    BowThrusterFaultInputSwitch = 32
    NonVolatileStorageDevice = 33
    Number = 34

''' Abbreviations must be used for a fault name greater than 29 characters '''
class BTIUExternalInterfaceFaultFlagID(Enum):
    # 0x0
    UnitMaturity = 0
    ApplicationEnvironment = 1
    LoadedApplication = 2
    InvalidHardwareTable = 3
    NodeRecordVersion = 4
    NodeRecordContent = 5
    NonVolatileFileSystem = 6
    SystemConstraintsExceeded = 7
    ParameterKey = 8
    PowerInput48V = 9
    PowerMonitorCalibration = 10
    CANBus = 11
    SourceFunctionality = 12
    NonVolatileStorageDevice = 13
    Number = 14

''' Abbreviations must be used for a fault name greater than 29 characters '''
class BTJUConsoleFaultFlagID(Enum):
    # 0x0
    UnitMaturity = 0
    ApplicationEnvironment = 1
    LoadedApplication = 2
    InvalidHardwareTable = 3
    NodeRecordVersion = 4
    NodeRecordContent = 5
    NonVolatileFileSystem = 6
    SystemConstraintsExceeded = 7
    ParameterKey = 8
    PowerInput48V = 9
    PowerMonitorCalibration = 10
    CANBus = 11
    SourceFunctionality = 12
    NonVolatileStorageDevice = 13
    Number = 14

''' Abbreviations must be used for a fault name greater than 29 characters '''
class CCUControlFaultFlagID(Enum):
    # 0x0
    UnitMaturity = 0
    PowerInputAV = 1
    PowerInputBV = 2
    PowerGearboxInputDrive3V8 = 3
    PowerGearboxInputNeutral3V8 = 4
    PowerGearboxInputBackflush3V8 = 5
    PowerInternal24V = 6
    PowerInternal5V = 7
    PowerInternal5VJ = 8
    PowerInternal3V3 = 9
    PowerInternal3V3EG = 10
    PowerInternal3V3J = 11
    PowerInternal13V2 = 12
    PowerStationA48V = 13
    PowerStationB48V = 14
    PowerOutputPosition = 15
    PowerOutputSteering9V = 16
    PowerOutputReverse9V = 17
    PowerOutputSensorA = 18
    PowerOutputSensorB = 19
    PowerOutputSensorC = 20
    PowerOutputSensorD = 21
    PowerMonitorCalibration = 22
    RemoteControllerPeer = 23
    PropulsionControllerPeer = 24
    CANRingCrossBus = 25
    CANStationBusEnd = 26
    PeerLink = 27
    ApplicationEnvironment = 28
    LoadedApplication = 29
    NodeRecordVersion = 30
    NodeRecordContent = 31
    InvalidHardwareTable = 32
    NonVolatileFileSystem = 33
    SourceRedundancy = 34
    SourceFunctionality = 35
    SystemConstraintsExceeded = 36
    SteeringAxisMeasurements = 37
    ReverseAxisMeasurements = 38
    CurrentController = 39
    SteeringPositionController = 40
    ReversePositionController = 41
    ShaftSpeedSensor = 42
    NoRemoteControlSetInControl = 43
    ThrustVectorControl = 44
    RegistrationRequired = 45
    ExpectedNodeMissing = 46
    UnexpectedUnitSeen = 47
    JetPositionSwitchMismatch = 48
    PrimaryThrottleActuator = 49
    SecondaryThrottleActuator = 50
    ThrottleControl = 51
    GearboxActuator = 52
    HydraulicOilPumpTemperatureSensor = 53
    HydraulicOilPumpLevelSensor = 54
    HydraulicOilPumpTemperature = 55
    HydraulicOilPumpLevel = 56
    HydraulicOilPumpPressureSensor = 57
    HydraulicOilPumpPressureLow = 58
    HydraulicOilPumpPressureHigh = 59
    BearingOilTemperatureSensor = 60
    BearingOilLevelSensor = 61
    BearingOilTemperature = 62
    BearingOilLevel = 63
    BearingOilPressureSensor = 64
    BearingOilPressureCritical = 65
    ShaftNotRotating = 66
    EngineStartInhibit = 67
    PrimaryThrottleRef = 68
    SecondaryThrottleRef = 69
    PrimaryThrottleBias = 70
    SecondaryThrottleBias = 71
    ParameterKey = 72
    NonVolatileStorageDevice = 73
    Number = 74

''' Abbreviations must be used for a fault name greater than 29 characters '''
class CIUConsoleFaultFlagID(Enum):
    # 0x0
    UnitMaturity = 0
    PowerInput48V = 1
    PowerInternal5V = 2
    PowerInternal5VS = 3
    PowerInternal3V3 = 4
    PowerMonitorCalibration = 5
    LeaderCommunication = 6
    CANBus = 7
    ApplicationEnvironment = 8
    LoadedApplication = 9
    NodeRecordVersion = 10
    NodeRecordContent = 11
    Axis0 = 12
    Axis1 = 13
    Axis2 = 14
    TakeControlButton = 15
    NonVolatileFileSystem = 16
    SourceFunctionality = 17
    InvalidHardwareTable = 18
    SystemConstraintsExceeded = 19
    NetworkIntegrity = 20
    ParameterKey = 21
    NonVolatileStorageDevice = 22
    Number = 23

''' Abbreviations must be used for a fault name greater than 29 characters '''
class DPIUExternalInterfaceFaultFlagID(Enum):
    # 0x0
    UnitMaturity = 0
    ApplicationEnvironment = 1
    LoadedApplication = 2
    InvalidHardwareTable = 3
    NodeRecordVersion = 4
    NodeRecordContent = 5
    NonVolatileFileSystem = 6
    SystemConstraintsExceeded = 7
    ParameterKey = 8
    SourceFunctionality = 9
    LeaderCommunication = 10
    PowerInput48V = 11
    PowerInternal5V = 12
    PowerInternal3V3 = 13
    PowerInternal3V3M = 14
    PowerMonitorCalibration = 15
    CANPropulsionLineBus = 16
    PowerAnalogue5VA = 17
    PowerAnalogue14V7A = 18
    PowerAnalogueVREFA = 19
    PowerAnalogue5VB = 20
    PowerAnalogue14V7B = 21
    PowerAnalogueVREFB = 22
    AnalogIOControlA = 23
    AnalogDeviceA = 24
    AnalogIOControlB = 25
    AnalogDeviceB = 26
    DigitalOutputDevice = 27
    DigitalInputDevice = 28
    NonVolatileStorageDevice = 29
    AzimuthDemandInput = 30
    MagnitudeDemandInput = 31
    Number = 32

''' Abbreviations must be used for a fault name greater than 29 characters '''
class ESIUBusGuardianFaultFlagID(Enum):
    # 0x0
    UnitMaturity = 0
    PowerInput48V = 1
    PowerInternal5V = 2
    PowerInternal3V3 = 3
    PowerInternal3V3E = 4
    PowerMonitorCalibration = 5
    LeaderCommunication = 6
    CANBus = 7
    ESIUControlInterfaceLink = 8
    ApplicationEnvironment = 9
    LoadedApplication = 10
    NodeRecordVersion = 11
    NodeRecordContent = 12
    NonVolatileFileSystem = 13
    InvalidHardwareTable = 14
    SystemConstraintsExceeded = 15
    ParameterKey = 16
    NonVolatileStorageDevice = 17
    Number = 18

''' Abbreviations must be used for a fault name greater than 29 characters '''
class ESIUControlInterfaceFaultFlagID(Enum):
    # 0x0
    UnitMaturity = 0
    PowerInternal5V = 1
    PowerInternal3V3 = 2
    PowerMonitorCalibration = 3
    LeaderCommunication = 4
    ControlInterfacePeer = 5
    CANNMEAABus = 6
    CANNMEABBus = 7
    ESIUBusGuardian0Link = 8
    ESIUBusGuardian1Link = 9
    ApplicationEnvironment = 10
    LoadedApplication = 11
    NodeRecordVersion = 12
    NodeRecordContent = 13
    SourceRedundancy = 14
    NonVolatileFileSystem = 15
    SourceFunctionality = 16
    InvalidHardwareTable = 17
    EthernetDevice = 18
    EthernetLink = 19
    EthernetCommunication = 20
    ECSModbusConnection = 21
    ECSModbusCommunication = 22
    ECSTimeout = 23
    BSCModbusConnection = 24
    BSCModbusCommunication = 25
    SystemConstraintsExceeded = 26
    DCLinkVoltageMeasurement = 27
    DCLinkVoltageLowWarning = 28
    DCLinkVoltageLow = 29
    DCLinkVoltageHighWarning = 30
    DCLinkVoltageHigh = 31
    ParameterKey = 32
    ECSDataConnection = 33
    BSCDataConnection = 34
    ECSEthernetCommunication = 35
    BSCEthernetCommunication = 36
    NonVolatileStorageDevice = 37
    BSCTimeout = 38
    BSCModbusConnectionRedundancy = 39
    BSCModbusCommunicationRedundancy = 40
    BSCRedundancyTimeout = 41
    ECSModbusConnectionIntermittent = 42
    BSCModbusConnectionIntermittent = 43
    BSCModbusConnectionRedundancyIntermittent = 44
    Number = 45

''' Abbreviations must be used for a fault name greater than 29 characters '''
class FFCUConsoleFaultFlagID(Enum):
    # 0x0
    UnitMaturity = 0
    ApplicationEnvironment = 1
    LoadedApplication = 2
    InvalidHardwareTable = 3
    NodeRecordVersion = 4
    NodeRecordContent = 5
    NonVolatileFileSystem = 6
    SystemConstraintsExceeded = 7
    ParameterKey = 8
    SourceFunctionality = 9
    LeaderCommunication = 10
    PowerInput48V = 11
    PowerInternal5V = 12
    PowerInternal3V3 = 13
    PowerMonitorCalibration = 14
    CANCrossBus = 15
    Axis0 = 16
    ActivateButton = 17
    IdleThrottleButton = 18
    NonVolatileStorageDevice = 19
    Number = 20

''' Abbreviations must be used for a fault name greater than 29 characters '''
class HRIURemoteInterfaceFaultFlagID(Enum):
    # 0x0
    UnitMaturity = 0
    PowerInput48V = 1
    PowerInternal5V = 2
    PowerMonitorCalibration = 3
    LeaderCommunication = 4
    CANCrossBus = 5
    CANHandheldRemoteBus = 6
    ApplicationEnvironment = 7
    LoadedApplication = 8
    NodeRecordVersion = 9
    NodeRecordContent = 10
    NonVolatileFileSystem = 11
    SourceFunctionality = 12
    Axis0 = 13
    Axis1 = 14
    Axis2 = 15
    TakeControlButton = 16
    VirtualAnchorButton = 17
    StationKeepingButton = 18
    InvalidHardwareTable = 19
    FailsafeDisconnected = 20
    InControlFailsafeDisconnected = 21
    RemoteJoystickComms = 22
    InControlRemoteJoystick = 23
    PowerInternal3V3 = 24
    SystemConstraintsExceeded = 25
    ParameterKey = 26
    NonVolatileStorageDevice = 27
    Number = 28

''' Abbreviations must be used for a fault name greater than 29 characters '''
class JCUControlFaultFlagID(Enum):
    # 0x0
    UnitMaturity = 0
    PowerInput48V = 1
    PowerOutputPosition5V = 2
    PowerOutputSensor5V = 3
    PowerOutputJHPU5V = 4
    PowerOutputFlex12V = 5
    PowerOutputRPM12V = 6
    PowerInternal5V = 7
    PowerInternal13V6 = 8
    PowerInternal12V = 9
    PowerInternal3V3 = 10
    PowerMonitorCalibration = 11
    LeaderCommunication = 12
    CANPropulsionLineBus = 13
    ApplicationEnvironment = 14
    LoadedApplication = 15
    NodeRecordVersion = 16
    NodeRecordContent = 17
    SteeringAxisMeasurements = 18
    ReverseAxisMeasurements = 19
    CurrentController = 20
    SteeringPositionController = 21
    ReversePositionController = 22
    ShaftSpeedSensor = 23
    HydraulicOilPumpTemperatureSensor = 24
    HydraulicOilPumpLevelSensor = 25
    HydraulicOilPumpTemperature = 26
    HydraulicOilPumpLevel = 27
    NonVolatileFileSystem = 28
    SourceFunctionality = 29
    HydraulicOilPumpPressureSensor = 30
    HydraulicOilPumpPressureLow = 31
    HydraulicOilPumpPressureHigh = 32
    BearingOilTemperatureSensor = 33
    BearingOilLevelSensor = 34
    BearingOilTemperature = 35
    BearingOilLevel = 36
    BearingOilPressureSensor = 37
    BearingOilPressureCritical = 38
    InvalidHardwareTable = 39
    SystemConstraintsExceeded = 40
    NetworkIntegrity = 41
    ParameterKey = 42
    NonVolatileStorageDevice = 43
    Number = 44

''' Abbreviations must be used for a fault name greater than 29 characters '''
class MBUConsoleFaultFlagID(Enum):
    # 0x0
    UnitMaturity = 0
    PowerInput48V = 1
    PowerInternal5V = 2
    PowerInternal5VHandle = 3
    PowerInternal5VSensor = 4
    PowerInternal5VBase = 5
    PowerInternal3V3 = 6
    PowerMonitorCalibration = 7
    LeaderCommunication = 8
    CANBus = 9
    MBUConsolePeerLink = 10
    ApplicationEnvironment = 11
    LoadedApplication = 12
    NodeRecordVersion = 13
    NodeRecordContent = 14
    NonVolatileFileSystem = 15
    Axis0 = 16
    Axis1 = 17
    Axis2 = 18
    TakeControlButton = 19
    VirtualAnchorButton = 20
    StationKeepingButton = 21
    HoldButton = 22
    GainMinusButton = 23
    GainPlusButton = 24
    HandleLEDI2CBus = 25
    SourceFunctionality = 26
    InvalidHardwareTable = 27
    SystemConstraintsExceeded = 28
    NetworkIntegrity = 29
    ParameterKey = 30
    NonVolatileStorageDevice = 31
    Number = 32

''' Abbreviations must be used for a fault name greater than 29 characters '''
class NTUMonitorFaultFlagID(Enum):
    # 0x0
    UnitMaturity = 0
    PowerInput48V = 1
    PowerInputCrossBus48V = 2
    PowerOutputCrossBus48V = 3
    PowerInternal5V = 4
    PowerInternal3V3 = 5
    PowerMonitorCalibration = 6
    LeaderCommunication = 7
    CANExtensionBus = 8
    CANCrossBus = 9
    ApplicationEnvironment = 10
    LoadedApplication = 11
    NodeRecordVersion = 12
    NodeRecordContent = 13
    CrossBusInputVoltageDevice = 14
    CrossBusOutputVoltageDevice = 15
    ExpectedNodeMissing = 16
    UnexpectedUnitSeen = 17
    NonVolatileFileSystem = 18
    InvalidHardwareTable = 19
    SystemConstraintsExceeded = 20
    ParameterKey = 21
    NonVolatileStorageDevice = 22
    Number = 23

''' Abbreviations must be used for a fault name greater than 29 characters '''
class PCUBackupControlFaultFlagID(Enum):
    # 0x0
    UnitMaturity = 0
    PowerInput48V = 1
    PowerOutputBackupBus48V = 2
    PowerInternal5V = 3
    PowerInternal3V3 = 4
    PowerMonitorCalibration = 5
    LeaderCommunication = 6
    CANBackupBus = 7
    PCUPropulsionLine0Link = 8
    PCUPropulsionLine1Link = 9
    ApplicationEnvironment = 10
    LoadedApplication = 11
    NodeRecordVersion = 12
    NodeRecordContent = 13
    SourceRedundancy = 14
    SourceFunctionality = 15
    BackupBusVoltageDevice = 16
    ExpectedNodeMissing = 17
    UnexpectedUnitSeen = 18
    NonVolatileFileSystem = 19
    PowerInternal5VIA = 20
    PowerInternal5VIB = 21
    InvalidHardwareTable = 22
    SystemConstraintsExceeded = 23
    ParameterKey = 24
    NonVolatileStorageDevice = 25
    Number = 26

''' Abbreviations must be used for a fault name greater than 29 characters '''
class PCUPropulsionLineFaultFlagID(Enum):
    # 0x0
    UnitMaturity = 0
    PowerInputA24V = 1
    PowerInputB24V = 2
    PowerOutputPropulsionLineBusA24V = 3
    PowerOutputPropulsionLineBusB24V = 4
    PowerOutputPropulsionLineBusA48V = 5
    PowerOutputPropulsionLineBusB48V = 6
    PowerOutputSystemRingBus24V = 7
    PowerOutputSystemRingBus48V = 8
    PowerOutputGearboxExternal24V = 9
    PowerOutputGearboxInternal24V = 10
    PowerInternal5V = 11
    PowerInternal5VS = 12
    PowerInternal5VIA = 13
    PowerInternal5VIB = 14
    PowerInternal5VM = 15
    PowerInternal3V3M = 16
    PowerInternal3V3 = 17
    PowerMonitorCalibration = 18
    LeaderCommunication = 19
    PropulsionControllerPeer = 20
    CANPropulsionBus = 21
    CANSystemRingBus = 22
    PCUPropulsionLinePeerLink = 23
    PCUBackupLink = 24
    ApplicationEnvironment = 25
    LoadedApplication = 26
    NodeRecordVersion = 27
    NodeRecordContent = 28
    SourceRedundancy = 29
    SourceFunctionality = 30
    PowerInputAVoltageDevice = 31
    PowerInputBVoltageDevice = 32
    SystemRingBusVoltageDevice = 33
    PropulsionLineBusAVoltageDevice = 34
    PropulsionLineBusBVoltageDevice = 35
    GearboxOutputVoltageDevice = 36
    DriveOutputVoltageDevice = 37
    NeutralOutputVoltageDevice = 38
    BackflushOutputVoltageDevice = 39
    ExpectedNodeMissing = 40
    PropulsionLineLocation = 41
    PrimaryThrottleActuator = 42
    SecondaryThrottleActuator = 43
    InvalidHardwareTable = 44
    GearboxActuator = 45
    SystemConstraintsExceeded = 46
    UnexpectedUnitSeen = 47
    NonVolatileFileSystem = 48
    ShaftNotRotating = 49
    ThrustVectorControl = 50
    ThrottleControl = 51
    EngineStartInhibit = 52
    LCULocalControlLink = 53
    PowerCommonThrottle3V3 = 54
    PowerGearboxControl5V = 55
    PowerGearboxControl3V3 = 56
    PowerGearboxInputDrive3V8 = 57
    PowerGearboxInputNeutral3V8 = 58
    PowerGearboxInputBackflush3V8 = 59
    PowerOutputPropulsionLineBusA5V = 60
    PowerOutputPropulsionLineBusB5V = 61
    PowerInputA3V8 = 62
    PowerInputB3V8 = 63
    PrimaryThrottleBias = 64
    SecondaryThrottleBias = 65
    ParameterKey = 66
    GearboxFeedback = 67
    AuxiliaryClutchFeedback = 68
    HighRatioFeedback = 69
    ShaftBrakeOutput = 70
    NonVolatileStorageDevice = 71
    Number = 72

''' Abbreviations must be used for a fault name greater than 29 characters '''
class PCXUInputOutputFaultFlagID(Enum):
    # 0x0
    UnitMaturity = 0
    ApplicationEnvironment = 1
    LoadedApplication = 2
    InvalidHardwareTable = 3
    NodeRecordVersion = 4
    NodeRecordContent = 5
    NonVolatileFileSystem = 6
    SystemConstraintsExceeded = 7
    ParameterKey = 8
    SourceFunctionality = 9
    LeaderCommunication = 10
    PowerInput48V = 11
    PowerInternal5V = 12
    PowerInternal3V3 = 13
    PowerInternal3V3M = 14
    PowerAnalogue5VA = 15
    PowerAnalogue14V7A = 16
    PowerAnalogueVREFA = 17
    PowerAnalogue5VB = 18
    PowerAnalogue14V7B = 19
    PowerAnalogueVREFB = 20
    PowerMonitorCalibration = 21
    CANPropulsionLineBus = 22
    DigitalOutputDevice = 23
    DigitalInputDevice = 24
    AnalogIOControlA = 25
    AnalogDeviceA = 26
    AnalogIOControlB = 27
    AnalogDeviceB = 28
    NonVolatileStorageDevice = 29
    Number = 30

''' Abbreviations must be used for a fault name greater than 29 characters '''
class SDUAPIFaultFlagID(Enum):
    # 0x0
    UnitMaturity = 0
    PowerInput48V = 1
    PowerInternal5V = 2
    PowerInternal3V3 = 3
    PowerMonitorCalibration = 4
    LeaderCommunication = 5
    SDUConsole0Link = 6
    SDUConsole1Link = 7
    ApplicationEnvironment = 8
    LoadedApplication = 9
    NodeRecordVersion = 10
    NodeRecordContent = 11
    SourceRedundancy = 12
    SourceFunctionality = 13
    AutopilotInterface = 14
    AutopilotFeedbackOutput = 15
    NonVolatileFileSystem = 16
    InvalidHardwareTable = 17
    SystemConstraintsExceeded = 18
    ParameterKey = 19
    NonVolatileStorageDevice = 20
    Number = 21

''' Abbreviations must be used for a fault name greater than 29 characters '''
class SDUConsoleFaultFlagID(Enum):
    # 0x0
    UnitMaturity = 0
    PowerInput48V = 1
    PowerInternal5V = 2
    PowerInternal5VS = 3
    PowerInternal3V3 = 4
    PowerMonitorCalibration = 5
    LeaderCommunication = 6
    CANBus = 7
    SDUAPILink = 8
    SDUCOMLink = 9
    ApplicationEnvironment = 10
    LoadedApplication = 11
    NodeRecordVersion = 12
    NodeRecordContent = 13
    SoftButton0 = 14
    SoftButton1 = 15
    SoftButton2 = 16
    SoftButton3 = 17
    SoftButton4 = 18
    UpButton = 19
    SelectButton = 20
    DownButton = 21
    AlarmAckOrSilenceButton = 22
    NonVolatileFileSystem = 23
    SourceFunctionality = 24
    DisplayLost = 25
    InvalidHardwareTable = 26
    SystemConstraintsExceeded = 27
    NetworkIntegrity = 28
    ParameterKey = 29
    NonVolatileStorageDevice = 30
    Number = 31

''' Abbreviations must be used for a fault name greater than 29 characters '''
class SDUDisplayFaultFlagID(Enum):
    # 0x0
    UnitMaturity = 0
    LeaderCommunication = 1
    SDUConsole0Link = 2
    SDUConsole1Link = 3
    ApplicationEnvironment = 4
    LoadedApplication = 5
    NodeRecordVersion = 6
    NodeRecordContent = 7
    SourceRedundancy = 8
    SourceFunctionality = 9
    NonVolatileFileSystem = 10
    PowerInput48V = 11
    PowerBacklight24V = 12
    PowerInternal3V3 = 13
    TimeNotSet = 14
    SystemConstraintsExceeded = 15
    InvalidUnitReplacementData = 16
    ParameterKey = 17
    NonVolatileStorageDevice = 18
    Number = 19

''' Abbreviations must be used for a fault name greater than 29 characters '''
class VCUControlFaultFlagID(Enum):
    # 0x0
    UnitMaturity = 0
    PowerInput48V = 1
    PowerOutputSystemRingBus48V = 2
    PowerOutputExtensionBus48V = 3
    PowerInternal5V = 4
    # VCU Rev. C boards and newer do not raise this fault as the monitoring has been removed
    PowerInternalSystemRingBus5V = 5
    PowerInternal3V3 = 6
    PowerMonitorCalibration = 7
    RemoteControllerPeer = 8
    CANExtensionBus = 9
    CANSystemRingBus = 10
    VCUGateKeeperLink = 11
    ApplicationEnvironment = 12
    LoadedApplication = 13
    NodeRecordVersion = 14
    NodeRecordContent = 15
    SourceRedundancy = 16
    SourceFunctionality = 17
    ExtensionBusOutputVoltageDevice = 18
    SystemRingBusOutputVoltageDevice = 19
    ExpectedNodeMissing = 20
    UnexpectedUnitSeen = 21
    NonVolatileFileSystem = 22
    NoRemoteControlSetInControl = 23
    ThrustVectorControl = 24
    RegistrationRequired = 25
    InvalidHardwareTable = 26
    SystemConstraintsExceeded = 27
    ParameterKey = 28
    NonVolatileStorageDevice = 29
    Number = 30

''' Abbreviations must be used for a fault name greater than 29 characters '''
class VCUGateKeeperFaultFlagID(Enum):
    # 0x0
    UnitMaturity = 0
    PowerInput48V = 1
    PowerInternal5V = 2
    PowerInternal3V3 = 3
    PowerMonitorCalibration = 4
    LeaderCommunication = 5
    CANSystemRingBus = 6
    VCUControlLink = 7
    ApplicationEnvironment = 8
    LoadedApplication = 9
    NodeRecordVersion = 10
    NodeRecordContent = 11
    NonVolatileFileSystem = 12
    SystemRingBusBroken = 13
    InvalidHardwareTable = 14
    SystemConstraintsExceeded = 15
    ParameterKey = 16
    NonVolatileStorageDevice = 17
    Number = 18

''' Abbreviations must be used for a fault name greater than 29 characters '''
class XCIUBusGuardianFaultFlagID(Enum):
    # 0x0
    UnitMaturity = 0
    PowerInput48V = 1
    PowerInternal5V = 2
    PowerInternal3V3 = 3
    PowerInternal3V3E = 4
    PowerMonitorCalibration = 5
    LeaderCommunication = 6
    CANBus = 7
    XCIUControlInterfaceLink = 8
    ApplicationEnvironment = 9
    LoadedApplication = 10
    NodeRecordVersion = 11
    NodeRecordContent = 12
    NonVolatileFileSystem = 13
    InvalidHardwareTable = 14
    SystemConstraintsExceeded = 15
    ParameterKey = 16
    NonVolatileStorageDevice = 17
    Number = 18

''' Abbreviations must be used for a fault name greater than 29 characters '''
class XCIUControlInterfaceFaultFlagID(Enum):
    # 0x0
    UnitMaturity = 0
    PowerInternal5V = 1
    PowerInternal3V3 = 2
    PowerMonitorCalibration = 3
    LeaderCommunication = 4
    CAN1ExternalBus = 5
    XCIUBusGuardian0Link = 6
    XCIUBusGuardian1Link = 7
    ApplicationEnvironment = 8
    LoadedApplication = 9
    NodeRecordVersion = 10
    NodeRecordContent = 11
    SourceRedundancy = 12
    NonVolatileFileSystem = 13
    SourceFunctionality = 14
    InvalidHardwareTable = 15
    SystemConstraintsExceeded = 16
    ExternalAddressClaimFailed = 17
    ExternalDemandTimeout = 18
    ParameterKey = 19
    TransfluidSourceFunctionality = 20
    CAN2ExternalBus = 21
    NonVolatileStorageDevice = 22
    TimeNotSet = 23
    Number = 24

''' Abbreviations must be used for a fault name greater than 29 characters '''
class XIUBusGuardianFaultFlagID(Enum):
    # 0x0
    UnitMaturity = 0
    PowerInput48V = 1
    PowerInternal5V = 2
    PowerInternal5VX = 3
    PowerInternal3V3 = 4
    PowerMonitorCalibration = 5
    LeaderCommunication = 6
    CANBus = 7
    XIUExternalInterfaceLink = 8
    ApplicationEnvironment = 9
    LoadedApplication = 10
    NodeRecordVersion = 11
    NodeRecordContent = 12
    NonVolatileFileSystem = 13
    InvalidHardwareTable = 14
    SystemConstraintsExceeded = 15
    ParameterKey = 16
    NonVolatileStorageDevice = 17
    Number = 18

''' Abbreviations must be used for a fault name greater than 29 characters '''
class XIUExternalInterfaceFaultFlagID(Enum):
    # 0x0
    UnitMaturity = 0
    PowerInternal5VX = 1
    PowerInternal5VA = 2
    PowerInternal5VB = 3
    PowerInternal3V3 = 4
    PowerMonitorCalibration = 5
    LeaderCommunication = 6
    CANExternalBus = 7
    XIUBusGuardian0Link = 8
    XIUBusGuardian1Link = 9
    ApplicationEnvironment = 10
    LoadedApplication = 11
    NodeRecordVersion = 12
    NodeRecordContent = 13
    SourceRedundancy = 14
    SourceFunctionality = 15
    IlluminationControlInterface = 16
    IlluminationControlVoltageDevice = 17
    NonVolatileFileSystem = 18
    InvalidHardwareTable = 19
    SystemConstraintsExceeded = 20
    ParameterKey = 21
    NonVolatileStorageDevice = 22
    Number = 23

''' Abbreviations must be used for a fault name greater than 29 characters '''
class LCULocalControlFaultFlagID(Enum):
    # 0x0
    UnitMaturity = 0
    PowerInternal3V3 = 1
    PowerInternal5V = 2
    PowerInput24V = 3
    PowerBacklight20V = 4
    PowerMonitorCalibration = 5
    LeaderCommunication = 6
    ApplicationEnvironment = 7
    LoadedApplication = 8
    NodeRecordVersion = 9
    NodeRecordContent = 10
    SourceRedundancy = 11
    SourceFunctionality = 12
    NonVolatileFileSystem = 13
    PCUPropulsionLine0Link = 14
    PCUPropulsionLine1Link = 15
    OnOffButton = 16
    RPMPlusButton = 17
    RPMMinusButton = 18
    GearboxButton = 19
    SteeringPlusButton = 20
    SteeringMinusButton = 21
    ReversePlusButton = 22
    ReverseMinusButton = 23
    AlarmSilenceButton = 24
    UpButton = 25
    DownButton = 26
    EnterButton = 27
    EscButton = 28
    DisplayControl = 29
    InvalidHardwareTable = 30
    SystemConstraintsExceeded = 31
    ParameterKey = 32
    NonVolatileStorageDevice = 33
    Number = 34

''' Abbreviations must be used for a fault name greater than 29 characters '''
class VDRIUBusGuardianFaultFlagID(Enum):
    # 0x0
    UnitMaturity = 0
    PowerInput48V = 1
    PowerInternal5V = 2
    PowerInternal3V3 = 3
    PowerMonitorCalibration = 4
    LeaderCommunication = 5
    CANBus = 6
    VDRIUExternalInterfaceLink = 7
    ApplicationEnvironment = 8
    LoadedApplication = 9
    NodeRecordVersion = 10
    NodeRecordContent = 11
    NonVolatileFileSystem = 12
    InvalidHardwareTable = 13
    SystemConstraintsExceeded = 14
    ParameterKey = 15
    NonVolatileStorageDevice = 16
    Number = 17

''' Abbreviations must be used for a fault name greater than 29 characters '''
class VDRIUExternalInterfaceFaultFlagID(Enum):
    # 0x0
    UnitMaturity = 0
    PowerInternal5V = 1
    PowerInternal3V3 = 2
    PowerMonitorCalibration = 3
    LeaderCommunication = 4
    VDRIUBusGuardian0Link = 5
    VDRIUBusGuardian1Link = 6
    ApplicationEnvironment = 7
    LoadedApplication = 8
    NodeRecordVersion = 9
    NodeRecordContent = 10
    SourceRedundancy = 11
    NonVolatileFileSystem = 12
    SourceFunctionality = 13
    PowerOutputSerial = 14
    TimeNotSet = 15
    InvalidHardwareTable = 16
    SystemConstraintsExceeded = 17
    ParameterKey = 18
    NonVolatileStorageDevice = 19
    Number = 20

''' Abbreviations must be used for a fault name greater than 29 characters '''
class xJUConsoleFaultFlagID(Enum):
    # 0x0
    UnitMaturity = 0
    PowerInput48V = 1
    PowerInternal5V = 2
    PowerMonitorCalibration = 3
    LeaderCommunication = 4
    CANCrossBus = 5
    ApplicationEnvironment = 6
    LoadedApplication = 7
    NodeRecordVersion = 8
    NodeRecordContent = 9
    NonVolatileFileSystem = 10
    Axis0 = 11
    Axis1 = 12
    Axis2 = 13
    TakeControlButton = 14
    VirtualAnchorButton = 15
    StationKeepingButton = 16
    InvalidHardwareTable = 17
    FailsafeDisconnected = 18
    SourceFunctionality = 19
    PowerInternal3V3 = 20
    SystemConstraintsExceeded = 21
    ParameterKey = 22
    NonVolatileStorageDevice = 23
    Number = 24

class ErrorState(Enum):
    # 0x0
    _None = 0
    Active = 1
    Healed = 2
    Reactivated = 3
    Error = 4

class RemoteErrorID(Enum):
    # 0x0
    _None = 0
    TooManyErrors = 1
    SourceRedundancy = 2
    Power = 3
    DisplayNavigationInput = 4
    AlarmAcknowledgeInput = 5
    ForeignNodes = 6
    PropulsionLineLocation = 7
    LeaderRedundancy = 8
    MissingNodes = 9
    NoRemoteControlSetInControl = 10
    LostPropulsionSystemFunctionality = 11
    ThrustVectorControl = 12
    AdvancedControlsGPSLossOfComms = 13
    AdvancedControlsGPSPowerFault = 14
    AdvancedControlsGPSDegraded = 15
    AdvancedControlsDifferentialGPS = 16
    AdvancedControlsMaximumThrust = 17
    AdvancedControlsMotionSensorFault = 18
    DisallowedGPSSoftwareVersion = 19
    AdvancedControlsMeasurements = 20
    DisplayLost = 21
    TimeNotSet = 22
    RegistrationRequired = 23
    VoyageDataRecorderInterfacePower = 24
    VoyageDataRecorderInterfaceMissing = 25
    AdvancedControlsPrecluded = 26
    HandHeldRemoteDisconnected = 27
    SystemConstraintsExceeded = 28
    FailsafeDisconnected = 29
    DEPRECATEDEnergyStorageSystemStatusLost = 30
    NetworkIntegrity = 31
    JETlinkAddressClaimFailure = 32
    JETlinkDemandTimeout = 33
    BowThrusterRPMSensorLost = 34
    BowThrusterFaultInput = 35
    BowThrusterFaultInputSwitch = 36
    BowThrusterHydraulicOilLevelLow = 37
    BowThrusterHydraulicOilTemperatureHigh = 38
    BowThrusterHydraulicOilLevelSensor = 39
    BowThrusterHydraulicOilTemperatureSensor = 40
    BowThrusterHydraulicOilPressureLow = 41
    BowThrusterHydraulicOilPressureHigh = 42
    BowThrusterHydraulicOilPressureSensor = 43
    ParameterKey = 44
    AdvancedControlsControlInput = 45
    LostElectricalSystemInterfaceRedundancy = 46
    LostElectricalSystemInterfaceFunctionality = 47
    LostElectricControlSystemRedundancy = 48
    LostElectricControlSystem = 49
    LostBatterySystemControllerRedundancy = 50
    LostBatterySystemController = 51
    Count = 52

class DEPRECATEDPropulsionLineErrorID(Enum):
    # 0x0
    _None = 0
    TooManyErrors = 1
    SourceRedundancy = 2
    ExternalPower = 3
    RemoteSupplyPower = 4
    InternalPower = 5
    HydraulicOilLevelLow = 6
    HydraulicOilTemperatureHigh = 7
    HydraulicOilLevelSensor = 8
    HydraulicOilTemperatureSensor = 9
    JetSteeringPosition = 10
    JetReverseDuctPosition = 11
    JetSteeringFeedback = 12
    JetReverseDuctFeedback = 13
    BackflushThrottleExceeded = 14
    BackflushTimeExceeded = 15
    LostJetFunctionality = 16
    RemoteGearboxDemand = 17
    RemoteThrottleDemand = 18
    LostBackupControlFunctionality = 19
    LostRemoteControl = 20
    LostShaftRPM = 21
    ForeignNodes = 22
    NodeRecord = 23
    LeaderRedundancy = 24
    MissingNodes = 25
    ShaftNotRotating = 26
    ThrottleControl = 27
    PowerRedundancy = 28
    ThrustVectorControl = 29
    RemoteSteeringDemand = 30
    RemoteReverseDemand = 31
    ThrottleActuatorRedundancy = 32
    HydraulicOilPressureLow = 33
    HydraulicOilPressureHigh = 34
    HydraulicOilPressureSensor = 35
    BearingOilLevelLow = 36
    BearingOilTemperatureHigh = 37
    BearingOilPressureCritical = 38
    BearingOilLevelSensor = 39
    BearingOilTemperatureSensor = 40
    BearingOilPressureSensor = 41
    GearboxControl = 42
    SolenoidControlRedundancy = 43
    LocalOnOffInput = 44
    LocalThrottleInput = 45
    LocalGearboxInput = 46
    LocalSteeringInput = 47
    LocalReverseInput = 48
    LocalNavigationInput = 49
    LocalAlarmSilenceInput = 50
    LocalDisplayControl = 51
    LocalInputLost = 52
    BackupPrecludedByLocal = 53
    SystemConstraintsExceeded = 54
    ElectricMachineFeedback = 55
    NetworkIntegrity = 56
    InternalCombustionAndElectricMachineRPMControlConflict = 57
    HybridTransitionFailedToEngageGearbox = 58
    HybridTransitionFailedToDisengageGearbox = 59
    HybridTransitionFailedToEngageAuxiliaryClutch = 60
    HybridTransitionFailedToDisengageAuxiliaryClutch = 61
    UncommandedGearChange = 62
    UncommandedAuxiliaryClutchChange = 63
    Count = 64

class PropulsionLineErrorID(Enum):
    # 0x0
    _None = 0
    TooManyErrors = 1
    SourceRedundancy = 2
    ExternalPower = 3
    RemoteSupplyPower = 4
    InternalPower = 5
    HydraulicOilLevelLow = 6
    HydraulicOilTemperatureHigh = 7
    HydraulicOilLevelSensor = 8
    HydraulicOilTemperatureSensor = 9
    JetSteeringPosition = 10
    JetReverseDuctPosition = 11
    JetSteeringFeedback = 12
    JetReverseDuctFeedback = 13
    BackflushThrottleExceeded = 14
    BackflushTimeExceeded = 15
    LostJetFunctionality = 16
    RemoteGearboxDemand = 17
    RemoteThrottleDemand = 18
    LostBackupControlFunctionality = 19
    LostRemoteControl = 20
    LostShaftRPM = 21
    ForeignNodes = 22
    NodeRecord = 23
    LeaderRedundancy = 24
    MissingNodes = 25
    ShaftNotRotating = 26
    ThrottleControl = 27
    PowerRedundancy = 28
    ThrustVectorControl = 29
    RemoteSteeringDemand = 30
    RemoteReverseDemand = 31
    ThrottleActuatorRedundancy = 32
    HydraulicOilPressureLow = 33
    HydraulicOilPressureHigh = 34
    HydraulicOilPressureSensor = 35
    BearingOilLevelLow = 36
    BearingOilTemperatureHigh = 37
    BearingOilPressureCritical = 38
    BearingOilLevelSensor = 39
    BearingOilTemperatureSensor = 40
    BearingOilPressureSensor = 41
    GearboxControl = 42
    SolenoidControlRedundancy = 43
    LocalOnOffInput = 44
    LocalThrottleInput = 45
    LocalGearboxInput = 46
    LocalSteeringInput = 47
    LocalReverseInput = 48
    LocalNavigationInput = 49
    LocalAlarmSilenceInput = 50
    LocalDisplayControl = 51
    LocalInputLost = 52
    BackupPrecludedByLocal = 53
    SystemConstraintsExceeded = 54
    ElectricMachineFeedback = 55
    NetworkIntegrity = 56
    InternalCombustionAndElectricMachineRPMControlConflict = 57
    HybridTransitionFailedToEngageGearbox = 58
    HybridTransitionFailedToDisengageGearbox = 59
    HybridTransitionFailedToEngageAuxiliaryClutch = 60
    HybridTransitionFailedToDisengageAuxiliaryClutch = 61
    UncommandedGearChange = 62
    UncommandedAuxiliaryClutchChange = 63
    UncommandedHighRatioChange = 64
    HighRatioControlFailure = 65
    JETFighterExternalThrottleDemandTooHigh = 66
    JETFighterExternalThrottleDemandTooLow = 67
    JETFighterPumpClutchActive = 68
    JETFighterExternalFaultInput = 69
    ExtendedIO = 70
    JetShaftFreewheeling = 71
    ShaftBrakeActivated = 72
    ShaftBrakeInhibited = 73
    ShaftBrakeEngaged = 74
    ShaftBrakeFollowup = 75
    ShaftBrakeFailure = 76
    ShaftBrakeOutput = 77
    ElectricMachineInterface = 78
    ElectricMachineControlComms = 79
    DPxDeniedByLocal = 80
    DPxDeniedByBackup = 81
    DPxDeniedByRemoteOverride = 82
    DPxDeniedByDirect1 = 83
    DPxDeniedByDirect2 = 84
    DPxDeniedEmergencyDisengage = 85
    DPxDeniedEngineLocal = 86
    DPxDeniedGearboxNotInDrive = 87
    DPxDeniedNoGearboxControl = 88
    DPxDeniedNoEngineControl = 89
    DPxDeniedNoJetControl = 90
    DPxDeniedInvalidDemand = 91
    NoDPxControl = 92
    DPRedundancy = 93
    Count = 94

class BackupErrorID(Enum):
    # 0x0
    _None = 0
    TooManyErrors = 1
    SourceRedundancy = 2
    Power = 3
    OnOffInput = 4
    ThrottleInput = 5
    GearboxInput = 6
    SteeringInput = 7
    ReverseInput = 8
    MissingSomeBackup = 9
    MissingAllBackup = 10
    ForeignNodes = 11
    SystemConstraintsExceeded = 12
    ParameterKey = 13
    Count = 14

''' Where the same underlying Error condition, usually mapped to the same Notification, can be detected at multiple levels of components,
(i.e. may be subcoded differently) the convention is to append the Error name with something to disambiguate the component in parentheses.
E.G. (String), (String Group), (ECS). This makes the enum codename a little harder to read, but increases consistency
and reduces confusion when dealing with these sorts of Errors at the xml level.
This is not done where components just so happen to have the same types of Errors, only when the underlying Error condition is actually the same or similar enough.
It is also not done where the same underlying Error condition is detected by multiple systems, but refer to the same component.
Otherwise, a single condition can cause multiple Errors without actually adding any extra information, which can saturate the limited number of Errors able to be reported. '''
class ElectricalSystemErrorID(Enum):
    # 0x0
    _None = 0
    TooManyErrors = 1
    InternalPower = 2
    LeaderRedundancy = 3
    SourceRedundancy = 4
    DEPRECATEDElectricalControlSystemConnection = 5
    DEPRECATEDElectricalControlSystemComms = 6
    DEPRECATEDElectricalControlSystemTimeout = 7
    DEPRECATEDBatterySystemControllerConnection = 8
    DEPRECATEDBatterySystemControllerComms = 9
    LostElectricMachineOutput = 10
    ElectricMachineRPMChangedUnexpectedly = 11
    ElectricMachineRPMNotFollowingUp = 12
    ElectricMachineRPMUnknown = 13
    ElectricMachinePowerChangedUnexpectedly = 14
    ElectricMachinePowerNotFollowingUp = 15
    ElectricMachinePowerUnknown = 16
    ElectricMachineTorqueChangedUnexpectedly = 17
    ElectricMachineTorqueNotFollowingUp = 18
    ElectricMachineTorqueUnknown = 19
    ElectricMachineModeUnknown = 20
    ElectricMachineEnteredOffUnexpectedly = 21
    ElectricMachineEnteredRPMUnexpectedly = 22
    ElectricMachineEnteredPowerUnexpectedly = 23
    ElectricMachineEnteredTorqueUnexpectedly = 24
    ElectricMachineFailedToEnterOff = 25
    ElectricMachineFailedToEnterRPM = 26
    ElectricMachineFailedToEnterPower = 27
    ElectricMachineFailedToEnterTorque = 28
    ACIsolatorsOpen = 29
    BatteryCellTemperatureCriticallyHigh = 30
    BatteryCellTemperatureLow = 31
    BatteryCellVoltageHigh = 32
    BatteryChargeCurrentDeviation = 33
    BatteryControlSystem = 34
    BatteryConverter24VSupplyRedundancy = 35
    BatteryConverterComms = 36
    BatteryConverterCooling = 37
    BatteryConverterCurrentHigh = 38
    BatteryConverterEmergencyStop = 39
    BatteryConverterFault = 40
    BatteryConverterIGBT = 41
    BatteryConverterLocalControl = 42
    BatteryConverterShortCircuit = 43
    BatteryConverterSoftware = 44
    BatteryConverterTemperatureHigh = 45
    BatteryConverterTemperatureHighWarning = 46
    BatteryConverterVoltageHigh = 47
    BatteryCooling = 48
    BatteryCurrentHigh = 49
    BatteryCurrentHighWarning = 50
    BatteryEmergencyStopActivated = 51
    BatteryExtractorFanFailure = 52
    BatteryFault = 53
    BatteryFilterCoilPackTemperatureHigh = 54
    BatteryFilterCoilPackTemperatureHighWarning = 55
    BatteryConverterFuse = 56
    BatteryGroundFault = 57
    BatteryHVCabinetDoorOpen = 58
    BatteryHVILHVMainCabinet = 59
    BatteryHVILStringConnector = 60
    BatteryInitialisation = 61
    BatteryInterlocked = 62
    BatteryIOUnitModbusCommsLost = 63
    BatteryLocalControlActivated = 64
    BatteryLowStateOfCharge = 65
    BatteryMaintenanceChargeWarning = 66
    BatteryMissingStringCurrentSensor = 67
    BatteryNoDriveReadyFeedback = 68
    BatteryProtectionChargeOvercurrent = 69
    BatteryProtectionDischargeOvercurrent = 70
    BatteryProtectionHVIL = 71
    BatteryProtectionNoComms = 72
    BatteryProtectionOverheat = 73
    BatteryProtectionOvervoltage = 74
    BatteryProtectionUndervoltage = 75
    BatterySpaceDoorOpen = 76
    BatterySpaceFireDetected = 77
    BatterySpaceFireDetection = 78
    BatterySpaceGasDetectedStringGroup = 79
    BatterySpaceGasDetection = 80
    BatterySpaceAmbientTemperatureHigh = 81
    BatterySpaceCO2High = 82
    BatteryContactorFault = 83
    BatteryCurrentDeviation = 84
    BatteryServiceSwitchActivated = 85
    BatteryInternalCommsLost = 86
    BatteryTemperatureHigh = 87
    BatteryTemperatureHighWarning = 88
    BatteryTemperatureLow = 89
    BatteryVoltageHigh = 90
    BatteryVoltageLow = 91
    BatteryVoltageLowWarning = 92
    CoolerFuse = 93
    DCLink24VSupplyRedundancy = 94
    DCLinkCapacitorOverpressure = 95
    DCLinkFault = 96
    DCLinkInsulation = 97
    DCLinkVoltageHigh = 98
    DCLinkVoltageHighWarning = 99
    DCLinkVoltageLow = 100
    DCLinkVoltageLowWarning = 101
    DCLinkVoltageMeasurement = 102
    ElectricMachineDBearingTemperatureSensor = 103
    ElectricMachineDEndTemperature = 104
    ElectricMachineDEndTemperatureWarning = 105
    ElectricMachineFault = 106
    ElectricMachineInitialisation = 107
    ElectricMachineNBearingTemperatureSensor = 108
    ElectricMachineNEndTemperature = 109
    ElectricMachineNEndTemperatureWarning = 110
    ElectricMachineTemperatureHigh = 111
    ElectricMachineTemperatureHighWarning = 112
    ElectricMachineWindingTemperature = 113
    ElectricMachineWindingTemperatureWarning = 114
    ElectricPropulsionCooling = 115
    ElectricalControlSystem24VSupplyRedundancy = 116
    ElectricalControlSystemBatteryComms = 117
    ElectricalControlSystemFault = 118
    PropulsionInverter24VSupplyRedundancy = 119
    PropulsionInverterComms = 120
    PropulsionInverterCurrentHigh = 121
    PropulsionInverterDCLinkVoltageLow = 122
    PropulsionInverterEmergencyStop = 123
    PropulsionInverterFault = 124
    PropulsionInverterFrequency = 125
    PropulsionInverterFuse = 126
    PropulsionInverterIGBT = 127
    PropulsionInverterInLocalControl = 128
    PropulsionInverterInitialisation = 129
    PropulsionInverterPowerLimit = 130
    PropulsionInverterShortCircuit = 131
    PropulsionInverterSoftware = 132
    PropulsionInverterSpeed = 133
    PropulsionInverterTemperatureHigh = 134
    PropulsionInverterTemperatureHighWarning = 135
    PropulsionInverterVoltageHigh = 136
    GeneratorEngineControllerTripped = 137
    GeneratorEngineEmergencyStop = 138
    GeneratorElectricMachineUWindingTemperatureWarning = 139
    GeneratorElectricMachineVWindingTemperatureWarning = 140
    GeneratorElectricMachineWWindingTemperatureWarning = 141
    GeneratorElectricMachineUWindingTemperature = 142
    GeneratorElectricMachineVWindingTemperature = 143
    GeneratorElectricMachineWWindingTemperature = 144
    GeneratorElectricMachineUWindingTemperatureSensor = 145
    GeneratorElectricMachineVWindingTemperatureSensor = 146
    GeneratorElectricMachineWWindingTemperatureSensor = 147
    GeneratorInverterFuse = 148
    GeneratorInverterStartTimeout = 149
    GeneratorInverterHardware = 150
    GeneratorInverterCurrentHigh = 151
    GeneratorInverterVoltageHigh = 152
    GeneratorInverterDCVoltageLow = 153
    GeneratorInverterShortCircuit = 154
    GeneratorInverterOverSpeed = 155
    GeneratorInverterOverFrequency = 156
    GeneratorInverterTripped = 157
    GeneratorInverterSoftware = 158
    GeneratorInverterPhaseLoss = 159
    GeneratorInverterCommunicationTimeout = 160
    GeneratorInverterEmergencyStop = 161
    GeneratorInverterBaseplateTemperatureHighWarning = 162
    GeneratorInverterJunctionTemperatureHighWarning = 163
    GeneratorInverterTemperatureHigh = 164
    GeneratorInverterPowerLimit = 165
    GeneratorInverterResolver = 166
    GeneratorInverterEarth = 167
    GeneratorInverterLocalControlCommunicationTimeout = 168
    PropulsionInverterHardware = 169
    PropulsionInverterTripped = 170
    PropulsionInverterPhaseLoss = 171
    PropulsionInverterResolver = 172
    PropulsionInverterEarth = 173
    PropulsionInverterBaseplateTemperatureHighWarning = 174
    PropulsionInverterJunctionTemperatureHighWarning = 175
    PropulsionInverterLocalControlCommunicationTimeout = 176
    ElectricMachineUWindingTemperatureWarning = 177
    ElectricMachineVWindingTemperatureWarning = 178
    ElectricMachineWWindingTemperatureWarning = 179
    ElectricMachineUWindingTemperature = 180
    ElectricMachineVWindingTemperature = 181
    ElectricMachineWWindingTemperature = 182
    ElectricMachineUWindingTemperatureSensor = 183
    ElectricMachineVWindingTemperatureSensor = 184
    ElectricMachineWWindingTemperatureSensor = 185
    HouseLoadFilterTemperatureHighWarning = 186
    HouseLoadTransformerUWindingTemperatureHighWarning = 187
    HouseLoadTransformerVWindingTemperatureHighWarning = 188
    HouseLoadTransformerWWindingTemperatureHighWarning = 189
    HouseLoadFilterTemperatureSensor = 190
    HouseLoadTransformerUWindingTemperatureSensor = 191
    HouseLoadTransformerVWindingTemperatureSensor = 192
    HouseLoadTransformerWWindingTemperatureSensor = 193
    HouseLoadFilterTemperatureHigh = 194
    HouseLoadTransformerUWindingTemperatureHigh = 195
    HouseLoadTransformerVWindingTemperatureHigh = 196
    HouseLoadTransformerWWindingTemperatureHigh = 197
    HouseLoadInverterTripped = 198
    HouseLoadInverterInLocalControl = 199
    HouseLoadInverterCurrentHigh = 200
    HouseLoadInverterVoltageHigh = 201
    HouseLoadInverterDCLinkVoltageLow = 202
    HouseLoadInverterTemperatureHigh = 203
    HouseLoadInverterEmergencyStop = 204
    HouseLoadInverterFrequencyLow = 205
    HouseLoadInverterFrequencyHigh = 206
    HouseLoadInverterShortCircuitFault = 207
    HouseLoadInverterHardware = 208
    HouseLoadInverterSoftware = 209
    HouseLoadInverterIGBT = 210
    HouseLoadInverterInitialisation = 211
    HouseLoadInverterFuse = 212
    HouseLoadInverterFailedToEstablishLocalGrid = 213
    HouseLoadInverterComms = 214
    HouseLoadInverterBaseplateTemperatureHighWarning = 215
    HouseLoadInverterJunctionTemperatureHighWarning = 216
    HouseLoadInverterPowerLimit = 217
    HouseLoadInverterLocalControlComms = 218
    BatteryConverterTripped = 219
    BatteryConverterDCLinkVoltageLow = 220
    BatteryConverterHardware = 221
    BatteryConverterUnexpectedStop = 222
    BatteryConverterUWindingTemperatureHigh = 223
    BatteryConverterVWindingTemperatureHigh = 224
    BatteryConverterWWindingTemperatureHigh = 225
    BatteryConverterBaseplateTemperatureHighWarning = 226
    BatteryConverterJunctionTemperatureHighWarning = 227
    BatteryConverterUWindingTemperatureHighWarning = 228
    BatteryConverterVWindingTemperatureHighWarning = 229
    BatteryConverterWWindingTemperatureHighWarning = 230
    BatteryConverterUWindingTemperatureSensor = 231
    BatteryConverterVWindingTemperatureSensor = 232
    BatteryConverterWWindingTemperatureSensor = 233
    ElectricalControlSystemToBatteryControlSystemComms = 234
    BatteryCellTemperatureHigh = 235
    BatteryCellVoltageHighWarning = 236
    BatteryCellVoltageLowWarning = 237
    BatteryCellVoltageLow = 238
    BatteryLowTemperatureChargeCurrentHigh = 239
    BatterySafetyShutdown = 240
    BatteryCellTemperatureCriticallyHighString = 241
    BatteryCellTemperatureHighString = 242
    BatteryCellVoltageHighString = 243
    BatteryCellVoltageHighWarningString = 244
    BatteryCellVoltageLowString = 245
    BatteryCellVoltageLowWarningString = 246
    BatteryContactorFaultString = 247
    BatteryCurrentHighWarningString = 248
    BatteryEmergencyStopActivatedString = 249
    BatteryGroundFaultString = 250
    BatteryInternalCommsLostString = 251
    BatteryLowTemperatureChargeCurrentHighString = 252
    BatteryStringCellsOutOfBalance = 253
    BatterySafetyShutdownString = 254
    BatteryTemperatureHighString = 255
    BatteryTemperatureHighWarningString = 256
    BatteryCoolantLeak = 257
    BatteryCoolantInletTemperatureHigh = 258
    BatteryCoolantOutletTemperatureHigh = 259
    BatteryCoolantTemperatureSensor = 260
    VesselModeCommandToOffNotAccepted = 261
    VesselModeCommandToOffTimedOut = 262
    DCLinkFailedToGoOffline = 263
    VesselModeResetToOffNotAccepted = 264
    VesselModeResetToOffTimedOut = 265
    DEPRECATEDVesselModeResetToOffFailed = 266
    VesselModeUnexpectedlyChangedToOff = 267
    VesselModeCommandToElectricNotAccepted = 268
    VesselModeCommandToElectricTimedOut = 269
    DEPRECATEDVesselModeCommandToElectricFailed = 270
    VesselModeResetToElectricNotAccepted = 271
    VesselModeResetToElectricTimedOut = 272
    DEPRECATEDVesselModeResetToElectricFailed = 273
    VesselModeUnexpectedlyChangedToElectric = 274
    VesselModeCommandToHybridNotAccepted = 275
    VesselModeCommandToHybridTimedOut = 276
    DEPRECATEDVesselModeCommandToHybridFailed = 277
    VesselModeResetToHybridNotAccepted = 278
    VesselModeResetToHybridTimedOut = 279
    DEPRECATEDVesselModeResetToHybridFailed = 280
    VesselModeUnexpectedlyChangedToHybrid = 281
    VesselModeCommandToDieselElectricNotAccepted = 282
    VesselModeCommandToDieselElectricTimedOut = 283
    DEPRECATEDVesselModeCommandToDieselElectricFailed = 284
    VesselModeResetToDieselElectricNotAccepted = 285
    VesselModeResetToDieselElectricTimedOut = 286
    DEPRECATEDVesselModeResetToDieselElectricFailed = 287
    VesselModeUnexpectedlyChangedToDieselElectric = 288
    GeneratorStartedUnexpectedly = 289
    BatteryHVILOpenString = 290
    BatteryControllerRedundancyLost = 291
    BatteryStringRedundancyLost = 292
    BatteryServiceRequired = 293
    BatteryPreChargeTimedOut = 294
    BatteryPreChargeFailedOverEnergyLimit = 295
    BatteryPreChargeFailedOverTemperatureLimit = 296
    BatteryControlSystemCommsRedundancy = 297
    BatteryConverterVoltageSensor = 298
    BatterySpaceGasDetectedECS = 299
    DCLinkShoreChargingDiodeTemperatureSensor = 300
    DCLinkTemperatureHighWarning = 301
    DCLinkTemperatureHigh = 302
    DCLinkVoltageSensor = 303
    ElectricalControlSystem24VSupply = 304
    ElectricalControlSystemIOTerminal = 305
    GeneratorDCCurrentSensor = 306
    GeneratorEngineRPMFeedbackSensor = 307
    GeneratorInverter24VSupplyRedundancy = 308
    HouseLoadInverter24VSupplyRedundancy = 309
    PropulsionInverterEmergencyStopInput = 310
    BatteryLowStateOfChargeAndGeneratorStarted = 311
    GeneratorStartedDueToBatteryFault = 312
    GeneratorEngineStartFailed = 313
    GeneratorEngineNoLongerReadyWarning = 314
    GeneratorEngineNoLongerReady = 315
    GeneratorEngineNotFollowingReferenceWarning = 316
    GeneratorEngineNotFollowingReference = 317
    GeneratorInverterHighTemperaturePowerLimit = 318
    DEPRECATEDPropulsionInverterLowVoltagePowerLimit = 319
    PropulsionInverterHighTemperaturePowerLimit = 320
    BatteryTripped = 321
    BatteryUnexpectedStop = 322
    BatteryStatusLost = 323
    ShoreChargeController24VSupplyRedundancy = 324
    ShoreChargeControllerSoftware = 325
    ShoreChargeControllerToVehicleCommunicationsLost = 326
    ShoreChargerCommunicationFault = 327
    ShoreChargerDeniedRestartRequest = 328
    ShoreChargerIncompatible = 329
    ShoreChargerIncompatibleMaximumVoltage = 330
    ShoreChargerIncompatibleMinimumCurrent = 331
    ShoreChargerIncompatibleMinimumVoltage = 332
    ShoreChargerInitiatedShutdown = 333
    ShoreChargerIsolationTimeout = 334
    ShoreChargerReportsFault = 335
    ShoreChargerReportsIsolationFault = 336
    ShoreChargingACTemperatureSensor = 337
    ShoreChargingCurrentSensor = 338
    ShoreChargingDCTemperatureSensor = 339
    ShoreChargingDCLinkVoltageSensor = 340
    ShoreChargingEmergencyStopActivated = 341
    ShoreChargingFailedToEstablishDCOnlyHighLevelCommunication = 342
    ShoreChargingHighVoltageContactorFault = 343
    ShoreChargingHighVoltageContactorFeedback = 344
    ShoreChargingHighVoltageContactorNotOpen = 345
    ShoreChargingHighVoltageContactorOpenedWhileCharging = 346
    ShoreChargingHighVoltageSystemNotReady = 347
    ShoreChargingHighLevelCommunicationFault = 348
    ShoreChargingHighLevelCommunicationIncompatible = 349
    ShoreChargingInappropriateACUnlockPermisson = 350
    ShoreChargingInletVoltageSensor = 351
    ShoreChargingLockFault = 352
    ShoreChargingLockFeedbackMeasurement = 353
    ShoreChargingLockOpenedWhileLocked = 354
    ShoreChargingLowLevelCommunicationFault = 355
    ShoreChargingMissingLockPermission = 356
    ShoreChargingMissingShoreChargerLimits = 357
    ShoreChargingMissingVehicleParameters = 358
    ShoreChargingNormalShutdownTimeout = 359
    ShoreChargingPermissionRevokedWhileClosingHighVoltageContactors = 360
    ShoreChargingPlugFault = 361
    ShoreChargingPlugRemovedWhileCharging = 362
    ShoreChargingPlugTemperatureHigh = 363
    ShoreChargingProximityPilotInvalid = 364
    ShoreChargingReverseCurrent = 365
    ShoreChargingSafetyShutdownUnspecified = 366
    ShoreChargingSafetyShutdownChargePilot = 367
    ShoreChargingSafetyShutdownControllerCurrentDraw = 368
    ShoreChargingSafetyShutdownControllerPowerSupplyVoltageHigh = 369
    ShoreChargingSafetyShutdownControllerPowerSupplyVoltageLow = 370
    ShoreChargingSafetyShutdownControllerSetup = 371
    ShoreChargingSafetyShutdownControllerSoftware = 372
    ShoreChargingSafetyShutdownControllerTemperatureHigh = 373
    ShoreChargingSafetyShutdownDCTemperatureSensor = 374
    ShoreChargingSafetyShutdownEmergencyStopActivated = 375
    ShoreChargingSafetyShutdownHardwareInterlock = 376
    ShoreChargingSafetyShutdownHighVoltageContactor = 377
    ShoreChargingSafetyShutdownLock = 378
    ShoreChargingSafetyShutdownPlugRemoved = 379
    ShoreChargingSafetyShutdownPotentiallyUnlockedPlugWithHighVoltageContactorsClosed = 380
    ShoreChargingSafetyShutdownReverseCurrent = 381
    ShoreChargingSafetyShutdownTemperatureHigh = 382
    ShoreChargingSafetyShutdownVesselControllerComms = 383
    ShoreChargingUnexpectedError = 384
    ShoreChargingWeldingDetectionSequenceFailed = 385
    ShoreChargingHighVoltageContactorsUnderconnected = 386
    GeneratorStoppedUnexpectedly = 387
    GeneratorInverterInLocalControl = 388
    BatteryLowStateOfChargeWarning = 389
    HouseLoadInverterBreakerOpen = 390
    VesselModeCommandToShoreChargingNotAccepted = 391
    VesselModeCommandToShoreChargingTimedOut = 392
    BatteryFailedToConnect = 393
    VesselModeResetToShoreChargingNotAccepted = 394
    VesselModeResetToShoreChargingTimedOut = 395
    BatteryFailedToFullyConnect = 396
    VesselModeUnexpectedlyChangedToShoreCharging = 397
    DCLinkShoreChargingDiodeTemperatureHighWarning = 398
    DCLinkShoreChargingDiodeTemperatureHigh = 399
    GeneratorStartFailed = 400
    DCLinkInsulationMonitorDisabledUnexpectedly = 401
    GeneratorControlModuleTripped = 402
    HouseLoadControlModuleTripped = 403
    BatteryControlModuleTripped = 404
    PropulsionControlModuleTripped = 405
    Count = 406

class NotificationState(Enum):
    # 0x0
    _None = 0
    Active = 1
    Healed = 2
    Reactivated = 3
    Error = 4

''' Diagnostic Code - Identifies a diagnostic entry. Analogous to SPN (Suspect
Parameter Number) in SAE-J1939. '''
class DiagnosticCode(Enum):
    # 0x0
    _None = 0
    # 0xffff
    Invalid = 65535
    # 0xb000
    FirstElectricalSystemDiagnosticCode = 45056
    # 0xb0ff
    LastElectricalSystemDiagnosticCode = 45311
    # 0xb100
    ReservedForTransfluidSystemDiagnosticCodes = 45312
    # 0xb1ff
    EndofTransfluidSystemDiagnosticCodes = 45567
    # 0xb300
    XCPElectricalSystemFaults = 45824
    XCPElectricPropulsionLineFaults = 45825
    XCPElectricMachineRPMFeedback = 45826
    XCPElectricMachineModeFeedback = 45827
    XCPElectricMachinePTIModeIsActive = 45828
    XCPElectricMachinePTOModeIsActive = 45829
    XCPElectricMachinePTIModeIsAvailable = 45830
    XCPElectricMachinePTOModeIsAvailable = 45831
    XCPElectricMachineGearboxInterlock = 45832
    XCPEnergyStorageSystemStatus = 45833
    XCPEnergyStorageSystemStateOfCharge = 45834
    XCPEnergyStorageSystemDischargePower = 45835
    # 0xc000
    BatteryStateOfCharge = 49152
    BatteryStateOfHealth = 49153
    BatteryNumberOfActiveStrings = 49154
    BatteryAvailableChargeEnergy = 49155
    BatteryAvailableDischargeEnergy = 49156
    ECSModbusTCPClientHasConnectionFault = 49157
    ECSModbusTCPClientHasInternalFault = 49158
    ECSModbusTCPClientLastCycleRequestErrors = 49159
    ECSModbusTCPClientUnexpectedADUs = 49160
    ECSModbusTCPClientExceptionCount = 49161
    ECSModbusTCPClientLastException = 49162
    ECSModbusTCPClientCycleTime = 49163
    ECSModbusTCPClientServerIPAddress = 49164
    ECSModbusTCPClientServerPort = 49165
    BSCModbusTCPClientHasConnectionFault = 49166
    BSCModbusTCPClientHasInternalFault = 49167
    BSCModbusTCPClientLastCycleRequestErrors = 49168
    BSCModbusTCPClientUnexpectedADUs = 49169
    BSCModbusTCPClientExceptionCount = 49170
    BSCModbusTCPClientLastException = 49171
    BSCModbusTCPClientCycleTime = 49172
    BSCModbusTCPClientServerIPAddress = 49173
    BSCModbusTCPClientServerPort = 49174
    ModuleManualEnableRequestCount = 49175
    ModuleManualDisableRequestCount = 49176
    EthernetMuxHolderUnitGUID = 49177
    EthernetMuxHolderIPAddress = 49178
    EthernetMuxIsFitted = 49179
    HasEthernetMux = 49180
    WantsEthernetMux = 49181
    TotalSeenRedundantPeerCount = 49182
    CurrentlySeenRedundantPeerCount = 49183
    ECSModbusTCPClientCycleReadCount = 49184
    ECSModbusTCPClientInterReadDelay = 49185
    BSCModbusTCPClientCycleReadCount = 49186
    BSCModbusTCPClientInterReadDelay = 49187
    TCPStatistics = 49188
    UDPStatistics = 49189
    ICMPStatistics = 49190
    IPStatistics = 49191
    IPFRAGStatistics = 49192
    ARPStatistics = 49193
    InternetLinkStatistics = 49194
    InternetHeapStatistics = 49195
    RawPCBMemoryStatistics = 49196
    UDPPCBMemoryStatistics = 49197
    TCPPCBMemoryStatistics = 49198
    TCPPCBListenMemoryStatistics = 49199
    TCPSegmentationMemoryStatistics = 49200
    TCPReassemblyMemoryStatistics = 49201
    FragmentedPBUFMemoryStatistics = 49202
    TimeoutMemoryStatistics = 49203
    PBUFMemoryStatistics = 49204
    PBUFPoolStatistics = 49205
    # 0xd000
    SystemNetworkFetchedPDUs = 53248
    SystemNetworkSentPDUs = 53249
    SystemNetworkUnfetchedPDUs = 53250
    SystemNetworkUnsentPDUs = 53251
    SystemNetwork0FetchedPDUs = 53252
    SystemNetwork0SentPDUs = 53253
    SystemNetwork0UnfetchedPDUs = 53254
    SystemNetwork0UnsentPDUs = 53255
    SystemNetwork1FetchedPDUs = 53256
    SystemNetwork1SentPDUs = 53257
    SystemNetwork1UnfetchedPDUs = 53258
    SystemNetwork1UnsentPDUs = 53259
    BackupNetworkFetchedPDUs = 53260
    BackupNetworkSentPDUs = 53261
    BackupNetworkUnfetchedPDUs = 53262
    BackupNetworkUnsentPDUs = 53263
    ExternalNetworkFetchedPDUs = 53264
    ExternalNetworkSentPDUs = 53265
    ExternalNetworkUnfetchedPDUs = 53266
    ExternalNetworkUnsentPDUs = 53267
    SystemRingBusFetchedFrames = 53268
    SystemRingBusSentFrames = 53269
    SystemRingBusUnfetchedFrames = 53270
    SystemRingBusUnsentFrames = 53271
    SystemRingBusSendQueueCount = 53272
    SystemRingBusSendQueueMax = 53273
    PropulsionLineBusFetchedFrames = 53274
    PropulsionLineBusSentFrames = 53275
    PropulsionLineBusUnfetchedFrames = 53276
    PropulsionLineBusUnsentFrames = 53277
    PropulsionLineBusSendQueueCount = 53278
    PropulsionLineBusSendQueueMax = 53279
    CrossBusFetchedFrames = 53280
    CrossBusSentFrames = 53281
    CrossBusUnfetchedFrames = 53282
    CrossBusUnsentFrames = 53283
    CrossBusSendQueueCount = 53284
    CrossBusSendQueueMax = 53285
    BackupBusFetchedFrames = 53286
    BackupBusSentFrames = 53287
    BackupBusUnfetchedFrames = 53288
    BackupBusUnsentFrames = 53289
    BackupBusSendQueueCount = 53290
    BackupBusSendQueueMax = 53291
    ExtensionBusFetchedFrames = 53292
    ExtensionBusSentFrames = 53293
    ExtensionBusUnfetchedFrames = 53294
    ExtensionBusUnsentFrames = 53295
    ExtensionBusSendQueueCount = 53296
    ExtensionBusSendQueueMax = 53297
    NMEA2000BusFetchedFrames = 53298
    NMEA2000BusSentFrames = 53299
    NMEA2000BusUnfetchedFrames = 53300
    NMEA2000BusUnsentFrames = 53301
    NMEA2000BusSendQueueCount = 53302
    NMEA2000BusSendQueueMax = 53303
    MainMicroBusFetchedFrames = 53304
    MainMicroBusSentFrames = 53305
    MainMicroBusUnfetchedFrames = 53306
    MainMicroBusUnsentFrames = 53307
    MainMicroBusSendQueueCount = 53308
    MainMicroBusSendQueueMax = 53309
    MainAMicroBusFetchedFrames = 53310
    MainAMicroBusSentFrames = 53311
    MainAMicroBusUnfetchedFrames = 53312
    MainAMicroBusUnsentFrames = 53313
    MainAMicroBusSendQueueCount = 53314
    MainAMicroBusSendQueueMax = 53315
    MainBMicroBusFetchedFrames = 53316
    MainBMicroBusSentFrames = 53317
    MainBMicroBusUnfetchedFrames = 53318
    MainBMicroBusUnsentFrames = 53319
    MainBMicroBusSendQueueCount = 53320
    MainBMicroBusSendQueueMax = 53321
    PeerMicroTunnel0BusFetchedFrames = 53322
    PeerMicroTunnel0BusSentFrames = 53323
    PeerMicroTunnel0BusUnfetchedFrames = 53324
    PeerMicroTunnel0BusUnsentFrames = 53325
    PeerMicroTunnel0BusSendQueueCount = 53326
    PeerMicroTunnel0BusSendQueueMax = 53327
    PeerMicroTunnel1BusFetchedFrames = 53328
    PeerMicroTunnel1BusSentFrames = 53329
    PeerMicroTunnel1BusUnfetchedFrames = 53330
    PeerMicroTunnel1BusUnsentFrames = 53331
    PeerMicroTunnel1BusSendQueueCount = 53332
    PeerMicroTunnel1BusSendQueueMax = 53333
    BackupMicroBusFetchedFrames = 53334
    BackupMicroBusSentFrames = 53335
    BackupMicroBusUnfetchedFrames = 53336
    BackupMicroBusUnsentFrames = 53337
    BackupMicroBusSendQueueCount = 53338
    BackupMicroBusSendQueueMax = 53339
    APIMicroBusFetchedFrames = 53340
    APIMicroBusSentFrames = 53341
    APIMicroBusUnfetchedFrames = 53342
    APIMicroBusUnsentFrames = 53343
    APIMicroBusSendQueueCount = 53344
    APIMicroBusSendQueueMax = 53345
    COMMicroBusFetchedFrames = 53346
    COMMicroBusSentFrames = 53347
    COMMicroBusUnfetchedFrames = 53348
    COMMicroBusUnsentFrames = 53349
    COMMicroBusSendQueueCount = 53350
    COMMicroBusSendQueueMax = 53351
    GateMicroBusFetchedFrames = 53352
    GateMicroBusSentFrames = 53353
    GateMicroBusUnfetchedFrames = 53354
    GateMicroBusUnsentFrames = 53355
    GateMicroBusSendQueueCount = 53356
    GateMicroBusSendQueueMax = 53357
    XIMicroBusFetchedFrames = 53358
    XIMicroBusSentFrames = 53359
    XIMicroBusUnfetchedFrames = 53360
    XIMicroBusUnsentFrames = 53361
    XIMicroBusSendQueueCount = 53362
    XIMicroBusSendQueueMax = 53363
    BusBridgeFetchedFrames = 53364
    BusBridgeSentFrames = 53365
    BusBridgeUnfetchedFrames = 53366
    BusBridgeUnsentFrames = 53367
    BusBridgeBridgedFrames = 53368
    BusBridgeUnbridgedFrames = 53369
    SystemRingCANReceivedFrameCount = 53370
    SystemRingCANTransmittedFrameCount = 53371
    SystemRingCANTransmitErrorCount = 53372
    SystemRingCANReceiveOverrunCount = 53373
    SystemRingCANBusOffCount = 53374
    SystemRingCANModeChangeCount = 53375
    SystemRingCANHasFault = 53376
    SystemRingCANDeviceReceiveErrorCount = 53377
    SystemRingCANDeviceTransmitErrorCount = 53378
    PropulsionLineCANReceivedFrameCount = 53379
    PropulsionLineCANTransmittedFrameCount = 53380
    PropulsionLineCANTransmitErrorCount = 53381
    PropulsionLineCANReceiveOverrunCount = 53382
    PropulsionLineCANBusOffCount = 53383
    PropulsionLineCANModeChangeCount = 53384
    PropulsionLineCANHasFault = 53385
    PropulsionLineCANDeviceReceiveErrorCount = 53386
    PropulsionLineCANDeviceTransmitErrorCount = 53387
    CrossCANReceivedFrameCount = 53388
    CrossCANTransmittedFrameCount = 53389
    CrossCANTransmitErrorCount = 53390
    CrossCANReceiveOverrunCount = 53391
    CrossCANBusOffCount = 53392
    CrossCANModeChangeCount = 53393
    CrossCANHasFault = 53394
    CrossCANDeviceReceiveErrorCount = 53395
    CrossCANDeviceTransmitErrorCount = 53396
    BackupCANReceivedFrameCount = 53397
    BackupCANTransmittedFrameCount = 53398
    BackupCANTransmitErrorCount = 53399
    BackupCANReceiveOverrunCount = 53400
    BackupCANBusOffCount = 53401
    BackupCANModeChangeCount = 53402
    BackupCANHasFault = 53403
    BackupCANDeviceReceiveErrorCount = 53404
    BackupCANDeviceTransmitErrorCount = 53405
    ExtensionCANReceivedFrameCount = 53406
    ExtensionCANTransmittedFrameCount = 53407
    ExtensionCANTransmitErrorCount = 53408
    ExtensionCANReceiveOverrunCount = 53409
    ExtensionCANBusOffCount = 53410
    ExtensionCANModeChangeCount = 53411
    ExtensionCANHasFault = 53412
    ExtensionCANDeviceReceiveErrorCount = 53413
    ExtensionCANDeviceTransmitErrorCount = 53414
    NMEA2000CANReceivedFrameCount = 53415
    NMEA2000CANTransmittedFrameCount = 53416
    NMEA2000CANTransmitErrorCount = 53417
    NMEA2000CANReceiveOverrunCount = 53418
    NMEA2000CANBusOffCount = 53419
    NMEA2000CANModeChangeCount = 53420
    NMEA2000CANHasFault = 53421
    NMEA2000CANDeviceReceiveErrorCount = 53422
    NMEA2000CANDeviceTransmitErrorCount = 53423
    MainMicroLinkCANReceivedFrameCount = 53424
    MainMicroLinkCANTransmittedFrameCount = 53425
    MainMicroLinkCANReceiveErrorCount = 53426
    MainMicroLinkCANTransmitErrorCount = 53427
    MainAMicroLinkCANReceivedFrameCount = 53428
    MainAMicroLinkCANTransmittedFrameCount = 53429
    MainAMicroLinkCANReceiveErrorCount = 53430
    MainAMicroLinkCANTransmitErrorCount = 53431
    MainBMicroLinkCANReceivedFrameCount = 53432
    MainBMicroLinkCANTransmittedFrameCount = 53433
    MainBMicroLinkCANReceiveErrorCount = 53434
    MainBMicroLinkCANTransmitErrorCount = 53435
    PeerMicroLinkTunnelACANReceivedFrameCount = 53436
    PeerMicroLinkTunnelACANTransmittedFrameCount = 53437
    PeerMicroLinkTunnelACANReceiveErrorCount = 53438
    PeerMicroLinkTunnelACANTransmitErrorCount = 53439
    PeerMicroLinkTunnelBCANReceivedFrameCount = 53440
    PeerMicroLinkTunnelBCANTransmittedFrameCount = 53441
    PeerMicroLinkTunnelBCANReceiveErrorCount = 53442
    PeerMicroLinkTunnelBCANTransmitErrorCount = 53443
    BackupMicroLinkCANReceivedFrameCount = 53444
    BackupMicroLinkCANTransmittedFrameCount = 53445
    BackupMicroLinkCANReceiveErrorCount = 53446
    BackupMicroLinkCANTransmitErrorCount = 53447
    COMMicroLinkCANReceivedFrameCount = 53448
    COMMicroLinkCANTransmittedFrameCount = 53449
    COMMicroLinkCANReceiveErrorCount = 53450
    COMMicroLinkCANTransmitErrorCount = 53451
    APIMicroLinkCANReceivedFrameCount = 53452
    APIMicroLinkCANTransmittedFrameCount = 53453
    APIMicroLinkCANReceiveErrorCount = 53454
    APIMicroLinkCANTransmitErrorCount = 53455
    GateMicroLinkCANReceivedFrameCount = 53456
    GateMicroLinkCANTransmittedFrameCount = 53457
    GateMicroLinkCANReceiveErrorCount = 53458
    GateMicroLinkCANTransmitErrorCount = 53459
    XIMicroLinkCANReceivedFrameCount = 53460
    XIMicroLinkCANTransmittedFrameCount = 53461
    XIMicroLinkCANReceiveErrorCount = 53462
    XIMicroLinkCANTransmitErrorCount = 53463
    MainMicroLinkNILReceivedFrameCount = 53464
    MainMicroLinkNILSentFrameCount = 53465
    MainMicroLinkNILReceiveErrorCount = 53466
    MainMicroLinkNILSendErrorCount = 53467
    MainAMicroLinkNILReceivedFrameCount = 53468
    MainAMicroLinkNILSentFrameCount = 53469
    MainAMicroLinkNILReceiveErrorCount = 53470
    MainAMicroLinkNILSendErrorCount = 53471
    MainBMicroLinkNILReceivedFrameCount = 53472
    MainBMicroLinkNILSentFrameCount = 53473
    MainBMicroLinkNILReceiveErrorCount = 53474
    MainBMicroLinkNILSendErrorCount = 53475
    PeerMicroLinkNILReceivedFrameCount = 53476
    PeerMicroLinkNILSentFrameCount = 53477
    PeerMicroLinkNILReceiveErrorCount = 53478
    PeerMicroLinkNILSendErrorCount = 53479
    BackupMicroLinkNILReceivedFrameCount = 53480
    BackupMicroLinkNILSentFrameCount = 53481
    BackupMicroLinkNILReceiveErrorCount = 53482
    BackupMicroLinkNILSendErrorCount = 53483
    APIMicroLinkNILReceivedFrameCount = 53484
    APIMicroLinkNILSentFrameCount = 53485
    APIMicroLinkNILReceiveErrorCount = 53486
    APIMicroLinkNILSendErrorCount = 53487
    COMMicroLinkNILReceivedFrameCount = 53488
    COMMicroLinkNILSentFrameCount = 53489
    COMMicroLinkNILReceiveErrorCount = 53490
    COMMicroLinkNILSendErrorCount = 53491
    GateMicroLinkNILReceivedFrameCount = 53492
    GateMicroLinkNILSentFrameCount = 53493
    GateMicroLinkNILReceiveErrorCount = 53494
    GateMicroLinkNILSendErrorCount = 53495
    XIMicroLinkNILReceivedFrameCount = 53496
    XIMicroLinkNILSentFrameCount = 53497
    XIMicroLinkNILReceiveErrorCount = 53498
    XIMicroLinkNILSendErrorCount = 53499
    MainMicroLinkUSARTSentByteCount = 53500
    MainMicroLinkUSARTReceivedByteCount = 53501
    MainMicroLinkUSARTReceiveErrorCount = 53502
    MainMicroLinkUSARTReceiveOverrunCount = 53503
    MainMicroLinkUSARTTransmitOverrunCount = 53504
    MainAMicroLinkUSARTSentByteCount = 53505
    MainAMicroLinkUSARTReceivedByteCount = 53506
    MainAMicroLinkUSARTReceiveErrorCount = 53507
    MainAMicroLinkUSARTReceiveOverrunCount = 53508
    MainAMicroLinkUSARTTransmitOverrunCount = 53509
    MainBMicroLinkUSARTSentByteCount = 53510
    MainBMicroLinkUSARTReceivedByteCount = 53511
    MainBMicroLinkUSARTReceiveErrorCount = 53512
    MainBMicroLinkUSARTReceiveOverrunCount = 53513
    MainBMicroLinkUSARTTransmitOverrunCount = 53514
    PeerMicroLinkUSARTSentByteCount = 53515
    PeerMicroLinkUSARTReceivedByteCount = 53516
    PeerMicroLinkUSARTReceiveErrorCount = 53517
    PeerMicroLinkUSARTReceiveOverrunCount = 53518
    PeerMicroLinkUSARTTransmitOverrunCount = 53519
    BackupMicroLinkUSARTSentByteCount = 53520
    BackupMicroLinkUSARTReceivedByteCount = 53521
    BackupMicroLinkUSARTReceiveErrorCount = 53522
    BackupMicroLinkUSARTReceiveOverrunCount = 53523
    BackupMicroLinkUSARTTransmitOverrunCount = 53524
    APIMicroLinkUSARTSentByteCount = 53525
    APIMicroLinkUSARTReceivedByteCount = 53526
    APIMicroLinkUSARTReceiveErrorCount = 53527
    APIMicroLinkUSARTReceiveOverrunCount = 53528
    APIMicroLinkUSARTTransmitOverrunCount = 53529
    COMMicroLinkUSARTSentByteCount = 53530
    COMMicroLinkUSARTReceivedByteCount = 53531
    COMMicroLinkUSARTReceiveErrorCount = 53532
    COMMicroLinkUSARTReceiveOverrunCount = 53533
    COMMicroLinkUSARTTransmitOverrunCount = 53534
    GateMicroLinkUSARTSentByteCount = 53535
    GateMicroLinkUSARTReceivedByteCount = 53536
    GateMicroLinkUSARTReceiveErrorCount = 53537
    GateMicroLinkUSARTReceiveOverrunCount = 53538
    GateMicroLinkUSARTTransmitOverrunCount = 53539
    XIMicroLinkUSARTSentByteCount = 53540
    XIMicroLinkUSARTReceivedByteCount = 53541
    XIMicroLinkUSARTReceiveErrorCount = 53542
    XIMicroLinkUSARTReceiveOverrunCount = 53543
    XIMicroLinkUSARTTransmitOverrunCount = 53544
    # 0xd129
    MaxClaimedRXCANFrames = 53545
    MaxClaimedTXCANFrames = 53546
    MaxClaimedPDUs = 53547
    MaxClaimedFastPacketDatablocks = 53548
    RejectedRXCANFrameClaims = 53549
    RejectedTXCANFrameClaims = 53550
    RejectedPDUClaims = 53551
    RejectedFastPacketDatablockClaims = 53552
    HeapMemoryFree = 53553
    MaxClaimedConnectedModeDatablocks = 53554
    RejectedConnectedModeDatablockClaims = 53555
    IdleThreadStackFree = 53556
    ProcessStackFree = 53557
    MainThreadStackFree = 53558
    CommandThreadStackFree = 53559
    PriorityTxMaxClaimedPDUs = 53560
    PriorityTxRejectedPDUClaims = 53561
    # 0xd1a0
    ACMicroBusFetchedFrames = 53664
    ACMicroBusSentFrames = 53665
    ACMicroBusUnfetchedFrames = 53666
    ACMicroBusUnsentFrames = 53667
    ACMicroBusSendQueueCount = 53668
    ACMicroBusSendQueueMax = 53669
    ACMicroLinkCANReceivedFrameCount = 53670
    ACMicroLinkCANTransmittedFrameCount = 53671
    ACMicroLinkCANReceiveErrorCount = 53672
    ACMicroLinkCANTransmitErrorCount = 53673
    ACMicroLinkNILReceivedFrameCount = 53674
    ACMicroLinkNILSentFrameCount = 53675
    ACMicroLinkNILReceiveErrorCount = 53676
    ACMicroLinkNILSendErrorCount = 53677
    ACMicroLinkUSARTSentByteCount = 53678
    ACMicroLinkUSARTReceivedByteCount = 53679
    ACMicroLinkUSARTReceiveErrorCount = 53680
    ACMicroLinkUSARTReceiveOverrunCount = 53681
    ACMicroLinkUSARTTransmitOverrunCount = 53682
    LocalMicroBusFetchedFrames = 53683
    LocalMicroBusSentFrames = 53684
    LocalMicroBusUnfetchedFrames = 53685
    LocalMicroBusUnsentFrames = 53686
    LocalMicroBusSendQueueCount = 53687
    LocalMicroBusSendQueueMax = 53688
    LocalMicroLinkCANReceivedFrameCount = 53689
    LocalMicroLinkCANTransmittedFrameCount = 53690
    LocalMicroLinkCANReceiveErrorCount = 53691
    LocalMicroLinkCANTransmitErrorCount = 53692
    LocalMicroLinkNILReceivedFrameCount = 53693
    LocalMicroLinkNILSentFrameCount = 53694
    LocalMicroLinkNILReceiveErrorCount = 53695
    LocalMicroLinkNILSendErrorCount = 53696
    LocalMicroLinkUSARTSentByteCount = 53697
    LocalMicroLinkUSARTReceivedByteCount = 53698
    LocalMicroLinkUSARTReceiveErrorCount = 53699
    LocalMicroLinkUSARTReceiveOverrunCount = 53700
    LocalMicroLinkUSARTTransmitOverrunCount = 53701
    ExternalSerial1USARTSentByteCount = 53702
    ExternalSerial1USARTReceivedByteCount = 53703
    ExternalSerial1USARTReceiveErrorCount = 53704
    ExternalSerial1USARTReceiveOverrunCount = 53705
    ExternalSerial1USARTTransmitOverrunCount = 53706
    ExternalSerial2USARTSentByteCount = 53707
    ExternalSerial2USARTReceivedByteCount = 53708
    ExternalSerial2USARTReceiveErrorCount = 53709
    ExternalSerial2USARTReceiveOverrunCount = 53710
    ExternalSerial2USARTTransmitOverrunCount = 53711
    HandheldRemoteNetworkFetchedPDUs = 53712
    HandheldRemoteNetworkSentPDUs = 53713
    HandheldRemoteNetworkUnfetchedPDUs = 53714
    HandheldRemoteNetworkUnsentPDUs = 53715
    HandheldRemoteBusFetchedFrames = 53716
    HandheldRemoteBusSentFrames = 53717
    HandheldRemoteBusUnfetchedFrames = 53718
    HandheldRemoteBusUnsentFrames = 53719
    HandheldRemoteBusSendQueueCount = 53720
    HandheldRemoteBusSendQueueMax = 53721
    EthMicroBusFetchedFrames = 53722
    EthMicroBusSentFrames = 53723
    EthMicroBusUnfetchedFrames = 53724
    EthMicroBusUnsentFrames = 53725
    EthMicroBusSendQueueCount = 53726
    EthMicroBusSendQueueMax = 53727
    EthMicroLinkCANReceivedFrameCount = 53728
    EthMicroLinkCANTransmittedFrameCount = 53729
    EthMicroLinkCANReceiveErrorCount = 53730
    EthMicroLinkCANTransmitErrorCount = 53731
    EthMicroLinkNILReceivedFrameCount = 53732
    EthMicroLinkNILSentFrameCount = 53733
    EthMicroLinkNILReceiveErrorCount = 53734
    EthMicroLinkNILSendErrorCount = 53735
    EthMicroLinkUSARTSentByteCount = 53736
    EthMicroLinkUSARTReceivedByteCount = 53737
    EthMicroLinkUSARTReceiveErrorCount = 53738
    EthMicroLinkUSARTReceiveOverrunCount = 53739
    EthMicroLinkUSARTTransmitOverrunCount = 53740
    NMEA2000ACANReceivedFrameCount = 53741
    NMEA2000ACANTransmittedFrameCount = 53742
    NMEA2000ACANTransmitErrorCount = 53743
    NMEA2000ACANReceiveOverrunCount = 53744
    NMEA2000ACANBusOffCount = 53745
    NMEA2000ACANModeChangeCount = 53746
    NMEA2000ACANHasFault = 53747
    NMEA2000ACANDeviceReceiveErrorCount = 53748
    NMEA2000ACANDeviceTransmitErrorCount = 53749
    NMEA2000BCANReceivedFrameCount = 53750
    NMEA2000BCANTransmittedFrameCount = 53751
    NMEA2000BCANTransmitErrorCount = 53752
    NMEA2000BCANReceiveOverrunCount = 53753
    NMEA2000BCANBusOffCount = 53754
    NMEA2000BCANModeChangeCount = 53755
    NMEA2000BCANHasFault = 53756
    NMEA2000BCANDeviceReceiveErrorCount = 53757
    NMEA2000BCANDeviceTransmitErrorCount = 53758
    ETHReceivedFrameCount = 53759
    ETHReceivedWithErrors = 53760
    ETHTransmittedFrameCount = 53761
    ETHTransmitErrorCount = 53762
    ETHReceiveOverrunCount = 53763
    ETHBusErrors = 53764
    ETHLinkUps = 53765
    ETHRemoteFaults = 53766
    ETHPHYCommsErrors = 53767
    ETHStatus = 53768
    ETHMACAddressHigh = 53769
    ETHMACAddressLow = 53770
    ETHAutoNegotiationAdvertismentRegister = 53771
    ETHAutoNegotiationLinkPartnerAbilityRegister = 53772
    EthernetInterfaceFetchedFrames = 53773
    EthernetInterfaceSentFrames = 53774
    EthernetInterfaceUnfetchedFrames = 53775
    EthernetInterfaceUnsentFrames = 53776
    EthernetInterfaceGatewayIPAddress = 53777
    EthernetInterfaceIPAddress = 53778
    EthernetInterfaceNetworkMask = 53779
    ExternalNetwork0FetchedPDUs = 53780
    ExternalNetwork0SentPDUs = 53781
    ExternalNetwork0UnfetchedPDUs = 53782
    ExternalNetwork0UnsentPDUs = 53783
    ExternalNetwork1FetchedPDUs = 53784
    ExternalNetwork1SentPDUs = 53785
    ExternalNetwork1UnfetchedPDUs = 53786
    ExternalNetwork1UnsentPDUs = 53787
    ExternalNetwork0CANTermination = 53788
    ExternalNetwork1CANTermination = 53789
    ACMicroBusSendQueueDiscarded = 53790
    APIMicroBusSendQueueDiscarded = 53791
    BackupBusSendQueueDiscarded = 53792
    BackupMicroBusSendQueueDiscarded = 53793
    COMMicroBusSendQueueDiscarded = 53794
    CrossBusSendQueueDiscarded = 53795
    EthMicroBusSendQueueDiscarded = 53796
    ExtensionBusSendQueueDiscarded = 53797
    GateMicroBusSendQueueDiscarded = 53798
    HandheldRemoteBusSendQueueDiscarded = 53799
    LocalMicroBusSendQueueDiscarded = 53800
    MainMicroBusSendQueueDiscarded = 53801
    MainAMicroBusSendQueueDiscarded = 53802
    MainBMicroBusSendQueueDiscarded = 53803
    NMEA2000BusSendQueueDiscarded = 53804
    PeerMicroTunnel0BusSendQueueDiscarded = 53805
    PeerMicroTunnel1BusSendQueueDiscarded = 53806
    PropulsionLineBusSendQueueDiscarded = 53807
    SystemRingBusSendQueueDiscarded = 53808
    XIMicroBusSendQueueDiscarded = 53809
    ExternalNetwork0SendQueueCount = 53810
    ExternalNetwork0SendQueueMax = 53811
    ExternalNetwork0SendQueueDiscarded = 53812
    ExternalNetwork1SendQueueCount = 53813
    ExternalNetwork1SendQueueMax = 53814
    ExternalNetwork1SendQueueDiscarded = 53815
    # 0xd300
    ADC1FSD = 54016
    ADC1Status = 54017
    ADC2FSD = 54018
    ADC2Status = 54019
    ADC3FSD = 54020
    ADC3Status = 54021
    MON_SERFSD = 54022
    MON_SERStatus = 54023
    MON_NMEA2KFSD = 54024
    MON_NMEA2KStatus = 54025
    MON_STN_BUSFSD = 54026
    MON_STN_BUSStatus = 54027
    MON_EXT_BUSFSD = 54028
    MON_EXT_BUSStatus = 54029
    MagADCFSD = 54030
    MagADCStatus = 54031
    PWRStationAFSD = 54032
    PWRStationAStatus = 54033
    PWRStationBFSD = 54034
    PWRStationBStatus = 54035
    SNSFSD = 54036
    SNSStatus = 54037
    AIO_A_ADCFSD = 54038
    AIO_A_ADCStatus = 54039
    AIO_B_ADCFSD = 54040
    AIO_B_ADCStatus = 54041
    # 0xd380
    ADC1_VTSLastReadValue = 54144
    ADC1_VREFINTLastReadValue = 54145
    ADC1_VBATLastReadValue = 54146
    ADCMON_48VLastReadValue = 54147
    ADCMON_5VLastReadValue = 54148
    # 0xd3a0
    ADCMON_48V_CLastReadValue = 54176
    ADCMON_5V_CLastReadValue = 54177
    ADCMON_NMEA2K_VBUS_12V_N2LastReadValue = 54178
    ADCMON_NMEA2K_VSENSE_12V_N2LastReadValue = 54179
    ADCMON_NMEA2K_VBUS_12V_NLastReadValue = 54180
    ADCMON_NMEA2K_VBUS_5V_NLastReadValue = 54181
    ADCMON_NMEA2K_TEMPLastReadValue = 54182
    ADCMON_SER_VBUS_12V_S2LastReadValue = 54183
    ADCMON_SER_VSENSE_12V_S2LastReadValue = 54184
    ADCMON_SER_VBUS_12V_SLastReadValue = 54185
    ADCMON_SER_VBUS_5V_SLastReadValue = 54186
    ADCMON_SER_TEMPLastReadValue = 54187
    # 0xd3c0
    ADCBTN_VALastReadValue = 54208
    ADCBTN_TCLastReadValue = 54209
    ADCBTN_SKLastReadValue = 54210
    ADCMON_5V_MBLastReadValue = 54211
    ADCMON_5V_MHLastReadValue = 54212
    ADCMAG_RLastReadValue = 54213
    ADCMAG_XLastReadValue = 54214
    ADCMAG_YLastReadValue = 54215
    ADCMON_5V_MSLastReadValue = 54216
    ADCMON_5V_MSFSDLastReadValue = 54217
    # 0xd3e0
    ADCMON_STN_BUS_VBUS_48V_SM2LastReadValue = 54240
    ADCMON_STN_BUS_VSENSE_48V_SM2LastReadValue = 54241
    ADCMON_STN_BUS_VBUS_MON_5V_SMLastReadValue = 54242
    ADCMON_STN_BUS_TEMPLastReadValue = 54243
    ADCMON_EXT_BUS_VBUS_48V_E2LastReadValue = 54244
    ADCMON_EXT_BUS_VSENSE_48V_E2LastReadValue = 54245
    ADCMON_EXT_BUS_TEMPLastReadValue = 54246
    # 0xd400
    ADCMON_13V6LastReadValue = 54272
    ADCMON_12VLastReadValue = 54273
    ADCMON_SNS_5VLastReadValue = 54274
    ADCMON_JHPU_5VLastReadValue = 54275
    ADCMON_FLEX_12VLastReadValue = 54276
    ADCMON_RPM_12VLastReadValue = 54277
    ADCFLEX_RESLastReadValue = 54278
    ADCJHPU_TEMPLastReadValue = 54279
    ADCJHPU_LVLLastReadValue = 54280
    ADCBRNG_LVLLastReadValue = 54281
    ADCFLEX_4TO20MALastReadValue = 54282
    ADCMON_POS_5VLastReadValue = 54283
    ADCSTRLastReadValue = 54284
    ADCREVLastReadValue = 54285
    # 0xd420
    ADCMON_BKLIGHTLastReadValue = 54304
    ADCMON_24VLastReadValue = 54305
    # 0xd440
    ADCMON_VOUTLastReadValue = 54336
    # 0xd460
    ADCDM_SWLastReadValue = 54368
    ADCBUF_RLastReadValue = 54369
    ADCBUF_XLastReadValue = 54370
    ADCBUF_YLastReadValue = 54371
    ADCBUF_5VCLastReadValue = 54372
    ADCMAG_0LastReadValue = 54373
    ADCMAG_1LastReadValue = 54374
    ADCMAG_2LastReadValue = 54375
    # 0xd480
    ADCMON_3V3_ELastReadValue = 54400
    ADCMON_5V_ELastReadValue = 54401
    # 0xd4a0
    ADCMON_3V3_MLastReadValue = 54432
    ADCMON_5V_MLastReadValue = 54433
    ADCAIO_A_MON_REFLastReadValue = 54434
    ADCAIO_A_MON_14V7LastReadValue = 54435
    ADCAIO_A_MON_5VLastReadValue = 54436
    ADCAIO_A_MON_OUT_LLastReadValue = 54437
    ADCAIO_A_MON_OUT_HLastReadValue = 54438
    ADCAIO_A_MON_IN1LastReadValue = 54439
    ADCAIO_A_MON_IN2LastReadValue = 54440
    ADCAIO_B_MON_REFLastReadValue = 54441
    ADCAIO_B_MON_14V7LastReadValue = 54442
    ADCAIO_B_MON_5VLastReadValue = 54443
    ADCAIO_B_MON_OUT_LLastReadValue = 54444
    ADCAIO_B_MON_OUT_HLastReadValue = 54445
    ADCAIO_B_MON_IN1LastReadValue = 54446
    ADCAIO_B_MON_IN2LastReadValue = 54447
    # 0xd500
    ADCMON_13V2_JLastReadValue = 54528
    ADCMON_9V_STRLastReadValue = 54529
    ADCMON_9V_REVLastReadValue = 54530
    ADCMON_5V_JLastReadValue = 54531
    ADCMON_3V3_JLastReadValue = 54532
    ADCMON_3V3_EGLastReadValue = 54533
    ADCSNS_VOUTLastReadValue = 54534
    ADCMON_POS_PWRLastReadValue = 54535
    ADCPWR_STATION_A_VBUS_48V_SSLastReadValue = 54536
    ADCPWR_STATION_A_VSENSE_48V_SSLastReadValue = 54537
    ADCPWR_STATION_A_VBUS_5V_SSLastReadValue = 54538
    ADCPWR_STATION_A_TEMPLastReadValue = 54539
    ADCPWR_STATION_B_VBUS_48V_SSLastReadValue = 54540
    ADCPWR_STATION_B_VSENSE_48V_SSLastReadValue = 54541
    ADCPWR_STATION_B_VBUS_5V_SSLastReadValue = 54542
    ADCPWR_STATION_B_TEMPLastReadValue = 54543
    ADCSNS_PWR_MON_ALastReadValue = 54544
    ADCSNS_FILT_ALastReadValue = 54545
    ADCSNS_PWR_MON_BLastReadValue = 54546
    ADCSNS_FILT_BLastReadValue = 54547
    ADCSNS_PWR_MON_CLastReadValue = 54548
    ADCSNS_FILT_CLastReadValue = 54549
    ADCSNS_PWR_MON_DLastReadValue = 54550
    ADCSNS_FILT_DLastReadValue = 54551
    ADCSNS_PT100_BLastReadValue = 54552
    ADCSNS_PT100_ALastReadValue = 54553
    ADCT_P_MON_REFLastReadValue = 54554
    ADCT_S_MON_REFLastReadValue = 54555
    # 0xe200
    ElectricMachineModeFeedback = 57856
    BatterySOC = 57857
    BatteryDischargePower = 57858
    BatteryTemperature = 57859
    ElectricalSystemErrorList = 57860
    ElectricMachineOffModeIsAvailable = 57861
    ElectricMachineRPMModeIsAvailable = 57862
    ElectricMachinePowerModeIsAvailable = 57863
    ElectricMachineTorqueModeIsAvailable = 57864
    ElectricMachineGearboxInterlock = 57865
    BatteryStatus = 57866
    BatteryVoltage = 57867
    BatteryDischargeCurrent = 57868
    ElectricMachineInLocal = 57869
    ElectricMachineRPMFeedback = 57870
    ElectricMachinePowerFeedback = 57871
    ElectricMachineTorqueFeedback = 57872
    TimeRemainingAtCurrentDischargePower = 57873
    TimeToFullCharge = 57874
    ShoreChargingChargePower = 57875
    UserFacingStateOfCharge = 57876
    ChargeLevel = 57877
    InletStatusFlags = 57878
    DCLinkStatus = 57879
    SwitchboardAvailability = 57880
    GensetAvailability = 57881
    ElectricalSystemStartStopStatus = 57882
    ElectricalSystemPowerMode = 57883
    LockPermission = 57884
    ChargePermission = 57885
    InletVoltageDemand = 57886
    ChargeCurrentDemand = 57887
    TotalChargePower = 57888
    ChargeState = 57889
    PreChargeState = 57890
    DisconnectorState = 57891
    ActualInletVoltage = 57892
    ActualChargeCurrent = 57893
    InletTemperatureHighSide = 57894
    InletTemperatureLowSide = 57895
    GensetWarmUpStatus = 57896
    EnergyStorageSystemHasFault = 57897
    ShoreChargingState = 57898
    ElectricMachinePowerLimitIsActive = 57899
    ShoreChargingPlugLockCount = 57900
    # 0xe300
    SetpointErrorSurge = 58112
    SetpointErrorSway = 58113
    SetpointErrorYaw = 58114
    SetpointDeltaYaw = 58115
    SetpointType = 58116
    PositionFixStatus = 58117
    SatelliteCount = 58118
    HDOP = 58119
    HeadingMode = 58120
    ControlInputAllocationMethod = 58121
    SwayAllocationMethod = 58122
    # 0xe400
    BackupOnOff = 58368
    BackupGearboxInput = 58369
    BackupRPMIncrement = 58370
    BackupRPMDecrement = 58371
    BackupSteeringIncrement = 58372
    BackupSteeringDecrement = 58373
    BackupReverseIncrement = 58374
    BackupReverseDecrement = 58375
    # 0xe480
    FiFiOnOff = 58496
    FiFiThrottleIdleInput = 58497
    FiFiThrottleInput = 58498
    # 0xe500
    TakeControlInput = 58624
    SteeringInput = 58625
    DEPRECATEDSteeringJoystickInput = 58626
    ThrottleInput = 58627
    ReverseInput = 58628
    CombinedInput = 58629
    MixedInput = 58630
    # 0xe600
    JetSteeringFeedback = 58880
    JetReverseFeedback = 58881
    JetShaftSpeed = 58882
    HydraulicOilLevel = 58883
    HydraulicOilPressure = 58884
    HydraulicOilTemperature = 58885
    HydraulicOilLevelOK = 58886
    HydraulicOilPressureOK = 58887
    HydraulicOilTemperatureOK = 58888
    BearingOilLevel = 58889
    BearingOilPressure = 58890
    BearingOilTemperature = 58891
    BearingOilLevelOK = 58892
    BearingOilPressureOK = 58893
    BearingOilTemperatureOK = 58894
    OpenLoopSteeringFeedback = 58895
    OpenLoopReverseFeedback = 58896
    LinearJetSteeringFeedback = 58897
    LinearJetReverseFeedback = 58898
    SteeringClosedLoopControlIsOK = 58899
    ReverseClosedLoopControlIsOK = 58900
    # 0xe700
    ReservedForFirstNTUSourceDiagnostic = 59136
    # 0xe800
    BackupSteeringIncDecDemand = 59392
    BackupReverseIncDecDemand = 59393
    BackupThrottleIncDecDemand = 59394
    BackupGearboxDemand = 59395
    RequestingBackup = 59396
    SteeringOutput = 59397
    ApplySteeringRamp = 59398
    ReverseOutput = 59399
    ApplyReverseRamp = 59400
    PhysicalGearboxOutput = 59401
    ThrottleOutput = 59402
    ApplyThrottleRamp = 59403
    PropulsionLineMode = 59404
    EmergencyDisengageActive = 59405
    ControlGearboxFeedback = 59406
    ControlSteeringFeedback = 59407
    ControlReverseFeedback = 59408
    ControlThrottleFeedback = 59409
    ControlGearShiftInhibited = 59410
    ControlForcedNeutral = 59411
    DEPRECATEDIndicationGearboxFeedback = 59412
    IndicationSteeringFeedback = 59413
    IndicationReverseFeedback = 59414
    IndicationShaftSpeedFeedback = 59415
    SupplyAVoltage = 59416
    SupplyBVoltage = 59417
    PropulsionLineErrorList = 59418
    BackupErrorList = 59419
    # This is not a valid Source anymore, so the Source ID is deprecated.
    DEPRECATEDGearboxFeedback = 59420
    ControlStationSharedGearboxInput = 59421
    SupplyAStatus = 59422
    SupplyBStatus = 59423
    ControlXFeedback = 59424
    ControlYFeedback = 59425
    SteeringIncDecOutput = 59426
    ReverseIncDecOutput = 59427
    ForceOpenLoop = 59428
    IndicationOpenLoopSteeringFeedback = 59429
    IndicationOpenLoopReverseFeedback = 59430
    BackupThrottleIncrementDemand = 59431
    BackupThrottleDecrementDemand = 59432
    LocalThrottleIncrementDemand = 59433
    LocalThrottleDecrementDemand = 59434
    ThrottleIncrementOutput = 59435
    ThrottleDecrementOutput = 59436
    InterlocksOverridden = 59437
    HydraulicPowerIsPresent = 59438
    JetSetupInProgress = 59439
    RemoteGearboxControlAvailable = 59440
    BackupGearboxControlAvailable = 59441
    LocalGearboxControlAvailable = 59442
    PropulsionLinePowerMode = 59443
    ElectricMachineModeOutput = 59444
    ElectricMachineRPMOutput = 59445
    ElectricMachinePowerOutput = 59446
    ElectricMachineTorqueOutput = 59447
    IndicationElectricThrottleContributionFeedback = 59448
    HybridElectricOutputIsAvailable = 59449
    HybridBoostOutputIsAvailable = 59450
    HybridDieselOutputIsAvailable = 59451
    HybridGenerationOutputIsAvailable = 59452
    PropulsionLinePowerModeIsLocked = 59453
    PropulsionLineRPM = 59454
    EngineState = 59455
    EngineStartIsAllowed = 59456
    ShiftInhibitPinState = 59457
    ShiftIsInhibited = 59458
    ShaftEngagementOutput = 59459
    ControlShaftEngagementFeedback = 59460
    LinearSteeringOutput = 59461
    LinearReverseOutput = 59462
    ForceOpenLoopSteeringInBackup = 59463
    ForceOpenLoopReverseInBackup = 59464
    ZeroThrustElectricStopIsActive = 59465
    UpcomingPropulsionLineEvent = 59466
    UpcomingPropulsionLineEventCountdown = 59467
    AuxiliaryClutchOutput = 59468
    DEPRECATEDRemoteGearboxControlStatus = 59469
    PropulsionLineIndicationIsEnabled = 59470
    VectorRampIsAtPosition = 59471
    KeySwitchState = 59472
    LinearThrottleOutput = 59473
    ExtendedDigitalOutputState = 59474
    ExtendedRelayOutputState = 59475
    ExtendedAnalogOutput = 59476
    GearboxHighRatioOutput = 59477
    GearboxHighRatioIsEngaged = 59478
    FiFiState = 59479
    FiFiRequestDenied = 59480
    ExternalFiFiRequestInput = 59481
    FFSClutchEngaged = 59482
    RequestingPumpStationMode = 59483
    PumpStationThrottleDemand = 59484
    DPInControlPriority = 59485
    DPControlAzimuthFeedback = 59486
    DPControlMagnitudeFeedback = 59487
    DPIsAvailable = 59488
    DPIsOverridden = 59489
    DPxIsAllowedFlags = 59490
    DPControlAvailableOutputIsOn = 59491
    DPControlReadyOutputIsOn = 59492
    DPControlAllowedOutputIsOn = 59493
    EmergencyDisengageIsInProgress = 59494
    ShaftBrakeStatus = 59495
    JetShaftSpeedOutput = 59496
    NextMode = 59497
    NextDirectPropulsionPriority = 59498
    RemoteGearboxControlStatus = 59499
    PropulsionPowerLimitIsActive = 59500
    JetOperatingTime = 59501
    # 0xe900
    NavigationUpInput = 59648
    NavigationSelectInput = 59649
    NavigationDownInput = 59650
    OperatingPositionGearboxInput = 59651
    SoftButtonInput = 59652
    IlluminationInput = 59653
    AlarmAcknowledgementOrSilenceInput = 59654
    NavigationUpAvailability = 59655
    NavigationDownAvailability = 59656
    NavigationSelectAvailability = 59657
    SoftButtonAvailability = 59658
    IndicatedNotification = 59659
    NotificationSequenceNumber = 59660
    AlarmAcknowledgement = 59661
    WifiAccessPoint = 59662
    AutopilotActivated = 59663
    AutopilotSteeringInput = 59664
    HybridAutomaticInput = 59665
    HybridElectricInput = 59666
    HybridBoostInput = 59667
    HybridDieselInput = 59668
    HybridGenerationInput = 59669
    ClearElectricalSystemFaultsSequence = 59670
    RemoteBackupOnOffPort = 59671
    RemoteBackupOnOffStarboard = 59672
    RemoteBackupOnOffAll = 59673
    RemoteBackupZeroSpeed = 59674
    RemoteBackupIdle = 59675
    RemoteBackupRPMIncrement = 59676
    RemoteBackupRPMDecrement = 59677
    RemoteBackupSteeringIncrement = 59678
    RemoteBackupSteeringDecrement = 59679
    RemoteBackupReverseIncrement = 59680
    RemoteBackupReverseDecrement = 59681
    ClearElectricalSystemFaultsInput1 = 59682
    ClearElectricalSystemFaultsInput2 = 59683
    IndicatedNotificationSubCode = 59684
    SeriesHybridGensetNominalInput = 59685
    SeriesHybridGensetMaximumInput = 59686
    ShoreChargingStartInput = 59687
    ShoreChargingStopInput = 59688
    ElectricalSystemStopInput1 = 59689
    ElectricalSystemStopInput2 = 59690
    ElectricalSystemSwitchboardStartInput1 = 59691
    ElectricalSystemSwitchboardStartInput2 = 59692
    ElectricalSystemGensetStartInput1 = 59693
    ElectricalSystemGensetStartInput2 = 59694
    VesselExtendedDigitalInputState = 59695
    BeginGensetWarmUpInput1 = 59696
    BeginGensetWarmUpInput2 = 59697
    CancelGensetWarmUpInput1 = 59698
    CancelGensetWarmUpInput2 = 59699
    RemoteBackupPortGearboxControl = 59700
    RemoteBackupCentreGearboxControl = 59701
    RemoteBackupStarboardGearboxControl = 59702
    # 0xea00
    RemoteSteeringDemand = 59904
    RemoteReverseDemand = 59905
    RemoteGearboxDemand = 59906
    RemoteThrottleDemand = 59907
    RemoteApplySteeringRamp = 59908
    RemoteApplyReverseRamp = 59909
    RemoteApplyThrottleRamp = 59910
    RemoteBackupControllerIsActive = 59911
    SyncCount = 59912
    AlarmPresent = 59913
    WarningPresent = 59914
    CautionPresent = 59915
    InControlSetContext = 59916
    TakeControlAvailable = 59917
    AreaIlluminationLevel = 59918
    ErrorList = 59919
    NotificationList = 59920
    AutopilotState = 59921
    AutopilotSteeringFeedback = 59922
    ControlMode = 59923
    ControlAction = 59924
    ControlMethod = 59925
    RemoteXDemand = 59926
    RemoteYDemand = 59927
    ThrustScalingFactor = 59928
    Gain = 59929
    RemoteMinimumThrottleDemand = 59930
    ControlTransferLocked = 59931
    StationKeepingIsAvailable = 59932
    VirtualAnchorIsAvailable = 59933
    RegistrationStatus = 59934
    RemoteSteeringInput = 59935
    ControlInputAtZeroSpeedPosition = 59936
    PowerMode = 59937
    InHybridAutomatic = 59938
    HybridAutomaticIsAvailable = 59939
    HybridElectricIsAvailable = 59940
    HybridBoostIsAvailable = 59941
    HybridDieselIsAvailable = 59942
    HybridGenerationIsAvailable = 59943
    RemoteBackupSteeringInOpenLoop = 59944
    RemoteBackupReverseInOpenLoop = 59945
    HeadingAndVelocityIsAvailable = 59946
    PropulsionLinesAreAvailable = 59947
    VesselIndicationIsEnabled = 59948
    NightVisionModeIsAvailable = 59949
    RemoteApplyVectorRamp = 59950
    BackupSteeringDemand = 59951
    BackupReverseDemand = 59952
    BackupThrottleDemand = 59953
    RemoteBackupApplySteeringRamp = 59954
    RemoteBackupApplyReverseRamp = 59955
    RemoteBackupApplyThrottleRamp = 59956
    BowThrustIsAllocatable = 59957
    RemoteMaximumThrottle = 59958
    SurgeAheadEnvelopeScalingFactor = 59959
    SurgeAsternEnvelopeScalingFactor = 59960
    SwayEnvelopeScalingFactor = 59961
    YawEnvelopeScalingFactor = 59962
    FiFiAllowed = 59963
    RequestingFiFi = 59964
    FiFiControlSetThrottleDemand = 59965
    AutomaticShaftEngagementEnabled = 59966
    ExtendedDigitalInputState = 59967
    ExtendedAnalogInput = 59968
    DPControlEnableInput = 59969
    DPControlAzimuthDemand = 59970
    DPControlMagnitudeDemand = 59971
    DigitalInput1 = 59972
    DigitalInput2 = 59973
    DigitalInput3 = 59974
    DigitalInput4 = 59975
    DigitalInput5 = 59976
    DigitalInput6 = 59977
    DigitalInput7 = 59978
    DigitalInput8 = 59979
    DigitalInput9 = 59980
    DigitalInput10 = 59981
    DigitalOutput1 = 59982
    DigitalOutput2 = 59983
    DigitalOutput3 = 59984
    DigitalOutput4 = 59985
    DigitalOutput5 = 59986
    DigitalOutput6 = 59987
    DigitalOutput7 = 59988
    DigitalOutput8 = 59989
    DigitalOutput9 = 59990
    DigitalOutput10 = 59991
    AnalogInput1 = 59992
    AnalogInput2 = 59993
    AnalogInput3 = 59994
    AnalogInput4 = 59995
    AnalogOutput1 = 59996
    AnalogOutput2 = 59997
    Relay1 = 59998
    Relay2 = 59999
    BatteryDischargeIsAllowed = 60000
    GensetContributionDemand = 60001
    ShoreChargingStartIsAvailable = 60002
    ShoreChargingStopIsAvailable = 60003
    ElectricalSystemResetComponent = 60004
    ElectricalSystemResetScope = 60005
    ElectricalSystemResetInstance = 60006
    ElectricalSystemResetSystemInstance = 60007
    ElectricalSystemResetSubSystemInstance = 60008
    ShoreChargingInletLockIsAllowed = 60009
    ElectricalSystemOperation = 60010
    ElectricalSystemOperationComponent = 60011
    ElectricalSystemOperationScope = 60012
    ElectricalSystemOperationInstance = 60013
    ElectricalSystemOperationSystemInstance = 60014
    ElectricalSystemOperationSubSystemInstance = 60015
    ElectricalSystemStopIsAvailable1 = 60016
    ElectricalSystemStopIsAvailable2 = 60017
    ElectricalSystemSwitchboardStartIsAvailable1 = 60018
    ElectricalSystemSwitchboardStartIsAvailable2 = 60019
    ElectricalSystemGensetStartIsAvailable1 = 60020
    ElectricalSystemGensetStartIsAvailable2 = 60021
    BeginGensetWarmUpIsAvailable1 = 60022
    BeginGensetWarmUpIsAvailable2 = 60023
    CancelGensetWarmUpIsAvailable1 = 60024
    CancelGensetWarmUpIsAvailable2 = 60025
    RemoteBackupGearboxDemand = 60026
    VectoredControlIsAvailable = 60027
    # 0xeb00
    ReservedForFirstXIUSourceDiagnostic = 60160
    # 0xec00
    SurgeInput = 60416
    SwayInput = 60417
    YawInput = 60418
    VirtualAnchorInput = 60419
    StationKeepingInput = 60420
    HoldInput = 60421
    GainDecrementInput = 60422
    GainIncrementInput = 60423
    SurgeInputAtMaximum = 60424
    SwayInputAtMaximum = 60425
    YawInputAtMaximum = 60426
    # 0xed00
    LocalSteeringIncDecDemand = 60672
    LocalReverseIncDecDemand = 60673
    LocalThrottleIncDecDemand = 60674
    LocalGearboxDemand = 60675
    RequestingLocal = 60676
    # 0xee00
    IdleAdjustmentOverride = 60928
    ThreeAxisGainOverride = 60929
    AutopilotIsAllowedOverride = 60930
    HeadingInput = 60931
    VelocityInput = 60932
    SurgeThrustInput = 60933
    YawThrustInput = 60934
    RateOfTurnLimitInput = 60935
    ControlModeInput = 60936
    ExternalHybridPowerModeOutput = 60937
    ExternalHybridPowerModeSequenceOutput = 60938
    ExternalHybridThrottleOutput = 60939
    ExternalHybridPowerModeFeedback = 60940
    ExternalHybridDieselModeAvailable = 60941
    ExternalHybridElectricModeAvailable = 60942
    ExternalHybridBoostModeAvailable = 60943
    ExternalHybridGenerationModeAvailable = 60944
    ExternalHybridPropulsionLineRPMFeedback = 60945
    ExternalHybridThrottleLimit = 60946
    ExternalHybridThrottleAttenuation = 60947
    AssociatedAlarmAcknowledgementOrSilenceInput = 60948
    # 0xef00
    BowThrusterThrustXDemand = 61184
    BowThrusterThrustYDemand = 61185
    BowThrusterActivateDemand = 61186
    # 0xf000
    MainTaskRunTime = 61440
    CommandTaskRunTime = 61441
    AssertionLine = 61442
    LastResetType = 61443
    AssertionReference = 61444
    # 0xf005
    PowerExternal5V = 61445
    PowerInput48V = 61446
    PowerInputA24V = 61447
    PowerInputB24V = 61448
    PowerInputCrossBus48V = 61449
    PowerInternal3V3 = 61450
    PowerInternal3V3M = 61451
    PowerInternal5V = 61452
    PowerInternal5VA = 61453
    PowerInternal5VB = 61454
    PowerInternal5VIA = 61455
    PowerInternal5VIB = 61456
    PowerInternal5VM = 61457
    PowerInternal5VS = 61458
    PowerInternal5VX = 61459
    PowerInternal12V = 61460
    PowerInternal13V6 = 61461
    # Not fitted for VCU Rev. C boards and newer
    PowerInternalSystemRingBus5V = 61462
    PowerOutputBackupBus48V = 61463
    PowerOutputCrossBus48V = 61464
    PowerOutputExtensionBus48V = 61465
    PowerOutputFlex12V = 61466
    PowerOutputGearboxExternal24V = 61467
    PowerOutputGearboxInternal24V = 61468
    PowerOutputJHPU5V = 61469
    PowerOutputPosition5V = 61470
    PowerOutputPropulsionLineBusA24V = 61471
    PowerOutputPropulsionLineBusB24V = 61472
    PowerOutputPropulsionLineBusA48V = 61473
    PowerOutputPropulsionLineBusB48V = 61474
    PowerOutputRPM12V = 61475
    PowerOutputSensor5V = 61476
    PowerOutputSystemRingBus24V = 61477
    PowerOutputSystemRingBus48V = 61478
    PowerInternal5VSensor = 61479
    PowerInternal5VHandle = 61480
    PowerInternal5VBase = 61481
    PowerExternalCAN12V = 61482
    PowerExternalCAN12VI = 61483
    PowerExternalCAN5V = 61484
    PowerExternalSerial12V = 61485
    PowerExternalSerial12VI = 61486
    PowerExternalSerial5V = 61487
    PowerBacklight20V = 61488
    PowerInput24V = 61489
    PowerCommonThrottle3V3 = 61490
    PowerGearboxControl5V = 61491
    PowerGearboxControl3V3 = 61492
    PowerGearboxInputDrive3V8 = 61493
    PowerGearboxInputNeutral3V8 = 61494
    PowerGearboxInputBackflush3V8 = 61495
    PowerOutputPropulsionLineBusA5V = 61496
    PowerOutputPropulsionLineBusB5V = 61497
    PowerInputA24VRaw = 61498
    PowerInputA3V8 = 61499
    PowerInputB24VRaw = 61500
    PowerInputB3V8 = 61501
    PowerBacklight24V = 61502
    MicroprocessorTemperature = 61503
    PowerInputAV = 61504
    PowerInputBV = 61505
    PowerInternal24V = 61506
    PowerInternal3V3E = 61507
    PowerOutputSensorA = 61508
    PowerOutputSensorB = 61509
    PowerOutputSensorC = 61510
    PowerOutputSensorD = 61511
    PowerStationA48V = 61512
    PowerStationB48V = 61513
    PowerPosition = 61514
    PowerSteering9V = 61515
    PowerReverse9V = 61516
    PowerPrimaryThrottleRef = 61517
    PowerSecondaryThrottleRef = 61518
    PowerAnalogue5VA = 61519
    PowerAnalogue14V7A = 61520
    PowerAnalogueVREFA = 61521
    PowerAnalogue5VB = 61522
    PowerAnalogue14V7B = 61523
    PowerAnalogueVREFB = 61524
    # 0xf100
    FileSaveTime = 61696
    NodeRecordContent = 61697
    CANTermination = 61698
    ConfigurableFaultStatusRegister = 61699
    MainJobSlowestRunTime = 61700
    MainJobSlowestDescription = 61701
    CommandJobSlowestRunTime = 61702
    CommandJobSlowestDescription = 61703
    PerformanceMonitor0Description = 61704
    PerformanceMonitor0 = 61705
    PerformanceMonitor1Description = 61706
    PerformanceMonitor1 = 61707
    PerformanceMonitor2Description = 61708
    PerformanceMonitor2 = 61709
    PerformanceMonitor3Description = 61710
    PerformanceMonitor3 = 61711
    PerformanceMonitor4Description = 61712
    PerformanceMonitor4 = 61713
    PerformanceMonitor5Description = 61714
    PerformanceMonitor5 = 61715
    PerformanceMonitor6Description = 61716
    PerformanceMonitor6 = 61717
    PerformanceMonitor7Description = 61718
    PerformanceMonitor7 = 61719
    PerformanceMonitor8Description = 61720
    PerformanceMonitor8 = 61721
    PerformanceMonitor9Description = 61722
    PerformanceMonitor9 = 61723
    ErrorPollTime = 61724
    FaultPollTime = 61725
    FileSystemBlockCapacity = 61726
    FileSystemUnallocatedBlocks = 61727
    FileSystemBlockByteSize = 61728
    FileSystemDeviceFailureCount = 61729
    AbortLinkReference = 61730
    # 0xf300
    GPSLatitude = 62208
    GPSLongitude = 62209
    GPSHeading = 62210
    Northings = 62211
    Eastings = 62212
    SurgeVelocity = 62213
    SwayVelocity = 62214
    HeaveVelocity = 62215
    NorthingsError = 62216
    EastingsError = 62217
    SurgeVelocityError = 62218
    SwayVelocityError = 62219
    HeaveVelocityError = 62220
    RollVelocity = 62221
    PitchVelocity = 62222
    YawVelocity = 62223
    AntennaOffsetX = 62224
    AntennaOffsetY = 62225
    AntennaOffsetZ = 62226
    PitchAngle = 62227
    RollAngle = 62228
    YawAngle = 62229
    SetPointHeadingDelta = 62230
    SetPointHeadingError = 62231
    SetPointSurgeError = 62232
    SetPointSwayError = 62233
    AdvancedControlMode = 62234
    PositionFixStatusTime = 62235
    SurgeAcceleration = 62236
    SwayAcceleration = 62237
    HeaveAcceleration = 62238
    VRUOrientationQw = 62239
    VRUOrientationQx = 62240
    VRUOrientationQy = 62241
    VRUOrientationQz = 62242
    IMUStatus = 62243
    GPSSoftwareVersion = 62244
    VRUSoftwareVersionMajor = 62245
    VRUSoftwareVersionMinor = 62246
    VRUSoftwareVersionRevision = 62247
    VRUSoftwareVersionBuildNumber = 62248
    VRUSoftwareVersionSvnRevision = 62249
    GPSNorthVelocity = 62250
    GPSEastVelocity = 62251
    IMUUpdatesPerSecond = 62252
    # 0xf400
    ReservedForFirstBIUDiagnostic = 62464
    # 0xf500
    ReservedForFirstCIUDiagnostic = 62720
    # 0xf600
    SteeringSensor = 62976
    ReverseSensor = 62977
    ReverseFailedFlags = 62978
    ReverseDegradedFlags = 62979
    SteeringFailedFlags = 62980
    SteeringDegradedFlags = 62981
    SteeringControllerOutput = 62982
    ReverseControllerOutput = 62983
    LinearSteeringControllerOutput = 62984
    LinearReverseControllerOutput = 62985
    # 0xf700
    UnexpectedCrossBusUnitGUID = 63232
    MissingExpectedCrossBusUnitGUID = 63233
    # 0xf800
    GearboxFeedback = 63488
    UnexpectedPropulsionLineBusUnitGUID = 63489
    MissingExpectedPropulsionLineBusUnitGUID = 63490
    UnexpectedBackupBusUnitGUID = 63491
    MissingExpectedBackupBusUnitGUID = 63492
    GearboxDriveOutputCurrent = 63493
    GearboxNeutralOutputCurrent = 63494
    GearboxBackflushOutputCurrent = 63495
    UnexpectedLocalBusUnitGUID = 63496
    MissingExpectedLocalBusUnitGUID = 63497
    ThrottleIdleSwitch = 63498
    SelectedThrottleSurface = 63499
    PrimaryThrottleVoltageInternal = 63500
    SecondaryThrottleVoltageInternal = 63501
    PrimaryThrottleCurrentInternal = 63502
    SecondaryThrottleCurrentInternal = 63503
    PrimaryThrottleFrequencyFeedback = 63504
    SecondaryThrottleFrequencyFeedback = 63505
    PrimaryThrottleDutyCycleFeedback = 63506
    SecondaryThrottleDutyCycleFeedback = 63507
    AuxiliaryRelay1 = 63508
    AuxiliaryRelay2 = 63509
    IdleSwitch1 = 63510
    IdleSwitch2 = 63511
    EngineInLocal = 63512
    BatteryAHasFault = 63513
    BatteryBHasFault = 63514
    BatteryAIsSelected = 63515
    BatteryAIsPreferred = 63516
    BatteryAFaultCount = 63517
    BatteryBFaultCount = 63518
    # 0xf81f
    AutopilotRudderInputVoltage = 63519
    # 0xf820
    AutopilotRudderOutputVoltage = 63520
    GearboxDriveFeedback = 63521
    GearboxNeutralFeedback = 63522
    GearboxBackflushFeedback = 63523
    ShiftInhibit1 = 63524
    ShiftInhibit2 = 63525
    JetSetupShaftEngagementState = 63526
    JetSetupShaftEngagementLastError = 63527
    HybridMaximumElectricRPM = 63528
    HybridMaximumDieselRPM = 63529
    HybridMaximumGenerationRPM = 63530
    HybridMaximumBoostRPM = 63531
    IdleRPM = 63532
    MaximumRPM = 63533
    MaximumGenerationPowerRPM = 63534
    ElectricMachineForcedNeutral = 63535
    # 0xf900
    ReservedForFirstSDUDiagnostic = 63744
    # 0xfa00
    RingBusBroken = 64000
    RingBusBrokenCount = 64001
    UnexpectedSystemRingBusUnitGUID = 64002
    MissingExpectedSystemRingBusUnitGUID = 64003
    UnexpectedExtensionBusUnitGUID = 64004
    MissingExpectedExtensionBusUnitGUID = 64005
    RingBusStatus = 64006
    RingBusMessageOrbitTime = 64007
    # 0xff00
    BowThrusterFaultInput = 65280
    BowThrusterFaultInputOK = 65281
    BowThrusterState = 65282
    BowThrusterThrustXFeedback = 65283
    BowThrusterThrustYFeedback = 65284
    BowThrusterRPM = 65285
    BowThrusterIsAvailableInput = 65286
    BowThrusterIsAvailableInputOK = 65287
    BowThrusterDeployOutput = 65288

class SupplyID(Enum):
    # 0x0
    Invalid = 0
    SupplyA = 1
    SupplyB = 2

class AxisSupervisorFailedFlagID(Enum):
    # 0x0: The controller is in the 'Error' state
    ControllerError = 0
    # PV is 'bad' through being lost or in error
    PVBad = 1
    # PV is in error
    PVError = 2
    # SP is 'bad' through being lost or in error
    SPBad = 3
    # SP is in error
    SPError = 4
    # Follow-up failure where the controller failed to move when it was expected to do so requested
    Stuck = 5
    Number = 6

class AxisSupervisorDegradedFlagID(Enum):
    # 0x0: Position was disturbed and couldn't be recovered
    Disturbed = 0
    # Gave up controlling after not reaching the SP
    GaveUp = 1
    # Valve supply is bad. PENDING:(NE) - Not currently checked or set
    Supply = 2
    # X valve current sense is bad. PENDING:(NE) - Not currently checked or set
    XCurrentSense = 3
    # Y valve current sense is bad. PENDING:(NE) - Not currently checked or set
    YCurrentSense = 4
    # X valve solenoid voltage is bad. PENDING:(NE) - Not currently checked or set
    XSolenoidV = 5
    # Y valve solenoid voltage is bad. PENDING:(NE) - Not currently checked or set
    YSolenoidV = 6
    Number = 7

class JetSetupMeasurement(Enum):
    Cancel = 0
    EndStops = 1
    IDeadband = 2

class JetSetupStep(Enum):
    Cancel = 0
    Finish = 1
    FindMovement = 2
    FindEndStop = 3
    CaptureEndStop = 4
    ReturnToMiddle = 5
    GoToPosition = 6

''' Has an SDUGUIType that must remain aligned with this type '''
class JetSetupResult(Enum):
    Measuring = 0
    Succeed = 1
    WrongDirection = 2
    InvalidMeasurement = 3
    TooFarFromMiddle = 4
    FailedCommanding = 5
    MaximumCurrentReached = 6

class JetSetupShaftEngagementState(Enum):
    Unknown = 0
    Neutral = 1
    Engaging = 2
    Drive = 3

class JetSetupShaftEngagementError(Enum):
    OK = 0
    ErrorGearChangeTimeout = 1
    ErrorElectricMachine = 2
    ErrorGearCommand = 3
    ErrorShiftInhibited = 4

class InstanceCode(Enum):
    # 0x1
    RemoteControllerMask = 1
    # 0x1
    DisplayControllerMask = 1
    # 0x3
    ControlSetMask = 3
    # 0xc
    ControlSetTypeMask = 12
    # 0x30
    OperatingPositionMask = 48
    # 0x40
    ControlStationMask = 64
    # 0x380
    LocationMask = 896
    # 0x380
    AreaMask = 896
    # 0xf000
    IndexMask = 61440

class XCPElectricalSystemInstanceCode(Enum):
    # 0xf000
    SystemFunctionMask = 61440
    # 0xe00
    SystemIndexMask = 3584
    # 0x1c0
    SubSystemIndexMask = 448
    # 0x38
    IndexMask = 56
    # 0x3
    SystemModelMask = 3

class ElectricalSystemInstanceCode(Enum):
    # 0xe000
    SystemModelMask = 57344
    # 0x1ff8
    IndexMask = 8184
    # 0x7
    SubSectionMask = 7

class NotificationLevel(Enum):
    Confirmation = 0
    Guidance = 1
    Warning = 2
    Alarm = 3

class JetSensorInput(Enum):
    JHPU_TEMP = 0
    JHPU_LVL = 1
    BRNG_LVL = 2
    FLEX_RES = 3
    FLEX_4TO20MA = 4
    RPM_PRSR = 5
    STR = 6
    REV = 7
    FILT_A = 8
    FILT_B = 9
    FILT_C = 10
    FILT_D = 11
    PT100_A = 12
    PT100_B = 13
    # 0xe
    Invalid = 14
    # 0xf
    NotFitted = 15

class VoyageDataReportMode(Enum):
    NMEA0 = 0
    NMEA1 = 1
    Both = 2
    Split = 3

class VoyageDataSentenceRate(Enum):
    Off = 0
    # 1Hz
    OneHertz = 1
    # 2Hz
    TwoHertz = 2
    # 4Hz
    FourHertz = 3
    Hourly = 4

class RegistrationStatus(Enum):
    Unknown = 0
    UpToDate = 1
    RegistrationRequired = 2
    UpdateRequired = 3
    Mismatch = 4
    # 0x7
    NotFitted = 7

class SupportOperation(Enum):
    _None = 0
    OverrideSystem = 1
    StopSystem = 2
    WaitForSystemCredentialSynchronisation = 3
    ReplaceUnit = 4
    CheckAndCorrectVesselIdentifier = 5
    ScanProgramImages = 6
    DoResetOnNetwork0 = 7
    DoResetOnNetwork1 = 8
    DoResetOnNetwork0ExceptLocalConsoleNode = 9
    DoResetOnNetwork1ExceptLocalConsoleNode = 10
    IdentifyAndProgramNodeOnNetwork0 = 11
    IdentifyAndProgramNodeOnNetwork1 = 12
    WaitForNetworkExitBoot = 13
    ReformatNVFileSystem = 14
    RetrieveNodeRecordsAndMemberMap = 15
    RetrieveVesselIdentifier = 16
    # Unit Replacement Data Backup and Parameters Restore
    WaitForBackupAndRestoreCompletion = 17
    # 0xfd: When demanded, keeps the Support Node in the current state. The Support Node does not go to None by itself, so that the User can decide when to complete the Operation
    ReportSuccess = 253
    # 0xfe: When demanded, keeps the Support Node in the current state. The Support Node does not go to None by itself, so that the User can decide when to cancel the Operation
    ReportFailure = 254
    # 0xff
    Error = 255

''' Describes the ordering of levers at an Operating Position on the console, as the
operator would view them, looking left to right. Only relevant for separate levers;
for any other lever type use "Not Fitted". '''
class LeverOrdering(Enum):
    ReverseThrottle = 0
    ThrottleReverse = 1
    # 0x6
    Unknown = 6
    # 0x7
    NotFitted = 7

class UnitStatus(Enum):
    OK = 0
    # A Node is Missing or Not Operational, but there is still evidence of this unit - it cannot have been replaced.
    NotOK = 1
    # There is no evidence at all of this unit - it may have been Moved or Replaced.
    Missing = 2
    # This unit is not Expected on this Bus. It may have been moved from another Bus, or have replaced a Missing Unit.
    Unexpected = 3
    # This unit type is not Expected on this Bus. It may have been moved from another Bus, but cannot possibly have replaced a Missing Unit.
    UnexpectedType = 4
    # 0xf
    Error = 15

class NetworkContext(Enum):
    Unknown = 0
    Cross0 = 1
    Cross1 = 2
    Cross2 = 3
    Cross3 = 4
    Cross4 = 5
    PortOuter = 6
    PortInner = 7
    CentrePort = 8
    Centre = 9
    CentreStarboard = 10
    StarboardInner = 11
    StarboardOuter = 12
    Extension = 13
    Ring = 14
    # 0x1f
    Error = 31

''' Note that a Propulsion-Line System Context may refer to a Propulsion-Line Location,
OR an Engineering Station Role, depending on the Unit Type. '''
class SystemContext(Enum):
    ControlStation0 = 0
    ControlStation1 = 1
    ControlStation2 = 2
    ControlStation3 = 3
    ControlStation4 = 4
    ControlStation5 = 5
    PortOuter = 6
    PortInner = 7
    CentrePort = 8
    Centre = 9
    CentreStarboard = 10
    StarboardInner = 11
    StarboardOuter = 12
    # 0xd
    _None = 13
    # 0xe
    Hybrid = 14
    Vessel = 15
    # 0x1e
    NotFitted = 30
    # 0x1f
    Error = 31

class MeasurementsFunction(Enum):
    _None = 0
    VCUControl = 1
    ACUControl = 2
    PCUPropulsionLine = 3
    JCUControl = 4
    JCUControlR = 5
    JCUControlS = 6
    CCUControl = 7
    # The DP Interface with Priority 1
    DPI1 = 8
    # The DP Interface with Priority 2
    DPI2 = 9
    # The DP Interface with Priority 3
    DPI3 = 10
    # 0xf
    Invalid = 15

''' The unit-type-specific Function of a Unit.
Not all Functions are applicable to all Units. '''
class UnitFunction(Enum):
    # 0x0
    _None = 0
    # 0x1
    Reverse = 1
    # 0x2
    Throttle = 2
    # 0x3
    Combined = 3
    # 0x4
    Mixed = 4
    # 0x5
    Steering = 5
    # 0xf
    Error = 15

class VesselPowerMode(Enum):
    # Diesel-Only/Parallel/Series Hybrid
    Diesel = 0
    # Electric-Only/Parallel/Series Hybrid
    Electric = 1
    # Parallel Hybrid
    Generation = 2
    # Parallel Hybrid
    Boost = 3
    # Parallel Hybrid (Automatic)
    ElectricOrDieselOrBoost = 4
    # Parallel Hybrid (Automatic)
    ElectricOrGenerationOrBoost = 5
    # Series Hybrid
    GensetNominal = 6
    # Series Hybrid
    GensetMaximum = 7
    # Series Hybrid (for now)
    Off = 8
    # 0xe: Parallel Hybrid
    Failsafe = 14
    # 0xf
    Invalid = 15

class PropulsionLinePowerMode(Enum):
    Diesel = 0
    Electric = 1
    Generation = 2
    Boost = 3
    EngagingDiesel = 4
    EngagingElectric = 5
    EngagingGeneration = 6
    EngagingBoost = 7
    # 0xd
    EngagingFailsafe = 13
    # 0xe
    Failsafe = 14
    # 0xf
    Invalid = 15

class ElectricalSystemPowerMode(Enum):
    Off = 0
    Electric = 1
    GensetNominal = 2
    GensetMaximum = 3
    DieselElectric = 4
    EngagingOff = 5
    EngagingElectric = 6
    EngagingGensetNominal = 7
    EngagingGensetMaximum = 8
    EngagingDieselElectric = 9
    # 0xe
    Invalid = 14
    # 0xf
    NotFitted = 15

class PropulsionLinePowerModeLock(Enum):
    _None = 0
    Diesel = 1
    Electric = 2
    Generation = 3
    Boost = 4
    # 0xf
    Error = 15

class VirtualAnchorMode(Enum):
    Standard = 0
    Chain = 1
    # 0xff
    Error = 255

class FrameReference(Enum):
    # 0x0
    _None = 0
    # 0x1
    ControlledVesselOrigin = 1
    # 0x2
    VesselOrigin = 2
    # 0x3
    GPS = 3
    # 0x4
    GPSToVesselOrigin = 4
    # 0xf
    Error = 15

''' Multiple SDUs at the same Operating Position must be assigned different Roles '''
class OperatorHMIRole(Enum):
    # The AVX Status Quo. Soft-keys are assigned to Gearbox Control.
    Primary = 0
    # via XCP. Provides Gearbox Control and Station Overrides.
    External = 1
    # The EHX replacement to the Primary Standard Operator HMI. Soft-keys are assigned to Hybrid Mode Control.  The main HMI is otherwise similar to the Primary HMI.
    PrimaryHybrid = 2
    # An Operator HMI external to AVX3, which is associated with an AVX Control Station
    ExternalAssociated = 3

class DEPRECATEDGearboxControlStatus(Enum):
    # 0x0
    Available = 0
    NotInRemote = 1
    EngineInLocal = 2
    NotInDieselMode = 3
    ElectricMachineInLocal = 4
    Unavailable = 5
    ShaftBrakeEngaged = 6
    # 0x7
    Error = 7

class GearboxControlStatus(Enum):
    # 0x0
    Available = 0
    NotInRemote = 1
    EngineInLocal = 2
    NotInDieselMode = 3
    ElectricMachineInLocal = 4
    ProhibitedByFiFi = 5
    AutoEngageDisabled = 6
    ShaftBrakeEngaged = 7
    NoElectricMachineControl = 8
    # 0x1e
    Error = 30
    # 0x1f
    NotFitted = 31

class PropulsionLineEvent(Enum):
    # 0x0
    _None = 0
    # 0x1
    EngineStop = 1
    # 0x2
    EngineStart = 2
    # 0x3
    ZeroThrustElectricStop = 3
    # 0xf
    Error = 15

class ElectricalSystemControlStrategy(Enum):
    ParallelHybrid = 0
    SeriesHybrid = 1
    ElectricMachineOnly = 2
    # 0xf
    Invalid = 15

class ElectricalSystemOperation(Enum):
    # 0x0
    _None = 0
    Reset = 1
    Stop = 2
    SwitchboardStart = 3
    GensetStart = 4
    BeginGensetWarmUp = 5
    CancelGensetWarmUp = 6
    # 0xf
    NotFitted = 15

class ElectricalSystemStartStopStatus(Enum):
    # 0x0
    _None = 0
    SwitchboardStartInitiated = 1
    GensetStartInitiated = 2
    GensetStartGensetWarmingUp = 3
    GensetStartGensetReadyToLoad = 4
    GensetStartGensetOnline = 5
    GensetStartHotelStarting = 6
    GensetStartHotelOnline = 7
    StopInProgress = 8
    SwitchboardStartBatteriesOnline = 9
    SwitchboardStartHotelStarting = 10
    SwitchboardStartHotelOnline = 11
    # 0xe
    Error = 14
    # 0xf
    NotFitted = 15


# Other stuff

'''*****************TRACKBAR AXIS FEEDBACK******************'''
class TrackbarAxisFeedback:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (-4 <= self.Value <= 4)

    class Values(Enum):
        # 0x7
        NotFitted = 7
        # 0x6
        Error = 6

    Minimum = -4
    Maximum = 4
    NominalMinimum = -4
    NominalMaximum = 4
    Span = 8
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************SOFTKEY INSTANCE******************'''
class SoftkeyInstance:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 4)

    class Values(Enum):
        # 0x7
        NotFitted = 7
        # 0x6
        Invalid = 6

    Minimum = 0
    Maximum = 4
    NominalMinimum = 0
    NominalMaximum = 4
    Span = 4
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************DESIGN REFERENCE******************'''
class DesignReference:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (1 <= self.Value <= 254)

    class Values(Enum):
        # 0x0
        _None = 0
        # 0xff
        Invalid = 255

    Minimum = 1
    Maximum = 254
    NominalMinimum = 1
    NominalMaximum = 254
    Span = 253
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************NOTIFICATION SUB-CODE KEY******************'''
""" Sub-code giving more information about a Notification. See AVX3SystemModel ListSourceItems.h for bit definitions """
class NotificationSubCodeKey:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (1 <= self.Value <= 4294967295)

    class Values(Enum):
        # 0x0
        _None = 0

    Minimum = 1
    Maximum = 4294967295
    NominalMinimum = 1
    NominalMaximum = 4294967295
    Span = 4294967294
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************ERROR SUB-CODE KEY******************'''
""" Generic Error Sub-code used in all Error messages apart from Electrical System Errors.
See AVX3SystemModel ListSource for bit definitions """
class ErrorSubCodeKey:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (1 <= self.Value <= 255)

    class Values(Enum):
        # 0x0
        Invalid = 0

    Minimum = 1
    Maximum = 255
    NominalMinimum = 1
    NominalMaximum = 255
    Span = 254
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************ELECTRICAL SYSTEM SUB-CODE KEY******************'''
""" Sub-code giving more information about an Electrical System related Error or Notification.
Bit definitions are defined by the "Electrical System Sub-Code Instance Based" and
"Electrical System Sub-Code System Based" structs """
class ElectricalSystemSubCodeKey:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 2046)

    class Values(Enum):
        # 0x7ff
        Invalid = 2047

    Minimum = 0
    Maximum = 2046
    NominalMinimum = 0
    NominalMaximum = 2046
    Span = 2046
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************GENSET CONTRIBUTION STRATEGY******************'''
""" An index into a set of pre-defined Genset Contribution Strategies.
Each Strategy determines when and how much Power will be demanded from Gensets.
Note that there are enough bits here for a range of 0 to 13, these bits are reserved to allow
future range extension in-place. For the current implementation, only two In Range Strategies are
able to be specified. It is up to the Application code to define the meaning of each value, to allow
flexibility of future implementations. """
class GensetContributionStrategy:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 1)

    class Values(Enum):
        # 0xe
        Error = 14
        # 0xf: Represents 'Off' as well as the no Genset case
        NotFitted = 15

    Minimum = 0
    Maximum = 1
    NominalMinimum = 0
    NominalMaximum = 1
    Span = 1
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

