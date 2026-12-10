


# ElectricalSystem Notifications
## ElectricPropulsionLine
### AlarmElectricMachineControl
#### LostElectricMachineOutput (ElectricalSystem Error)

#### ElectricMachineRPMChangedUnexpectedly (ElectricalSystem Error)

#### ElectricMachineRPMUnknown (ElectricalSystem Error)

#### ElectricMachineRPMNotFollowingUp (ElectricalSystem Error)

#### ElectricMachinePowerChangedUnexpectedly (ElectricalSystem Error)

#### ElectricMachinePowerUnknown (ElectricalSystem Error)

#### ElectricMachinePowerNotFollowingUp (ElectricalSystem Error)

#### ElectricMachineTorqueChangedUnexpectedly (ElectricalSystem Error)

#### ElectricMachineTorqueUnknown (ElectricalSystem Error)

#### ElectricMachineTorqueNotFollowingUp (ElectricalSystem Error)

#### ElectricMachineFailedToEnterOff (ElectricalSystem Error)

#### ElectricMachineFailedToEnterRPM (ElectricalSystem Error)

#### ElectricMachineFailedToEnterPower (ElectricalSystem Error)

#### ElectricMachineFailedToEnterTorque (ElectricalSystem Error)

#### ElectricMachineModeUnknown (ElectricalSystem Error)

#### ElectricMachineEnteredOffUnexpectedly (ElectricalSystem Error)

#### ElectricMachineEnteredRPMUnexpectedly (ElectricalSystem Error)

#### ElectricMachineEnteredPowerUnexpectedly (ElectricalSystem Error)

#### ElectricMachineEnteredTorqueUnexpectedly (ElectricalSystem Error)

#### PropulsionControlModuleTripped (ElectricalSystem Error)
- Danfoss Faults:
  - Tripped (PropulsionModuleState)

***
### AlarmACIsolatorsOpen
#### ACIsolatorsOpen (ElectricalSystem Error)
- XCP Faults:
  - ElectricMachineACIsolatorOpen (ElectricPropulsionFault)
- Danfoss Faults:
  - ACIsolatorsOpen (VesselRequirements)

***
### AlarmElectricMachineFault
#### ElectricMachineFault (ElectricalSystem Error)
- XCP Faults:
  - ElectricMachineFault (ElectricPropulsionFault)

#### ElectricMachineInitialisation (ElectricalSystem Error)
- Danfoss Faults:
  - SubSystemInitializationFault (InverterFault1)
  - SubSystemGoToOnlineTimeoutFault (InverterFault1)

***
### AlarmElectricMachineTemperatureHigh
#### ElectricMachineTemperatureHigh (ElectricalSystem Error)
- XCP Faults:
  - ElectricMachineTemperature (ElectricPropulsionFault)

***
### WarnElectricMachineBearingTemperatureHigh
#### ElectricMachineDEndTemperatureWarning (ElectricalSystem Error)
- Danfoss Faults:
  - MotorDEndBearingOverTemperatureWarning (V1InverterWarning)
  - DEndBearingOverTemperatureWarning (MotorWarning)

#### ElectricMachineNEndTemperatureWarning (ElectricalSystem Error)
- Danfoss Faults:
  - MotorNEndBearingOverTemperatureWarning (V1InverterWarning)
  - NEndBearingOverTemperatureWarning (MotorWarning)

***
### AlarmElectricMachineBearingTemperatureHigh
#### ElectricMachineNEndTemperature (ElectricalSystem Error)
- Danfoss Faults:
  - MotorNEndBearingOverTemperatureFault (InverterFault1)
  - NEndBearingOverTemperatureFault (MotorFault)

#### ElectricMachineDEndTemperature (ElectricalSystem Error)
- Danfoss Faults:
  - MotorDEndBearingOverTemperatureFault (InverterFault1)
  - DEndBearingOverTemperatureFault (MotorFault)

***
### WarnElectricMachineWindingTemperatureHigh
#### ElectricMachineWindingTemperatureWarning (ElectricalSystem Error)
- Danfoss Faults:
  - MotorWindingOverTemperatureWarning (V1InverterWarning)

#### ElectricMachineUWindingTemperatureWarning (ElectricalSystem Error)
- Danfoss Faults:
  - UWindingOverTemperatureWarning (MotorWarning)

#### ElectricMachineVWindingTemperatureWarning (ElectricalSystem Error)
- Danfoss Faults:
  - VWindingOverTemperatureWarning (MotorWarning)

#### ElectricMachineWWindingTemperatureWarning (ElectricalSystem Error)
- Danfoss Faults:
  - WWindingOverTemperatureWarning (MotorWarning)

***
### AlarmElectricMachineWindingTemperatureHigh
#### ElectricMachineWindingTemperature (ElectricalSystem Error)
- Danfoss Faults:
  - MotorWindingOverTemperatureFault (InverterFault2)

#### ElectricMachineUWindingTemperature (ElectricalSystem Error)
- Danfoss Faults:
  - UWindingOverTemperatureFault (MotorFault)

#### ElectricMachineVWindingTemperature (ElectricalSystem Error)
- Danfoss Faults:
  - VWindingOverTemperatureFault (MotorFault)

#### ElectricMachineWWindingTemperature (ElectricalSystem Error)
- Danfoss Faults:
  - WWindingOverTemperatureFault (MotorFault)

***
### AlarmElectricMachineTemperatureSensor
#### ElectricMachineNBearingTemperatureSensor (ElectricalSystem Error)
- Danfoss Conditions:
  - NBearingTemperatureIsInvalid (ElectricPropulsionLine)

#### ElectricMachineDBearingTemperatureSensor (ElectricalSystem Error)
- Danfoss Conditions:
  - DBearingTemperatureIsInvalid (ElectricPropulsionLine)

#### ElectricMachineUWindingTemperatureSensor (ElectricalSystem Error)
- Danfoss Faults:
  - UWindingPt100Invalid (MotorWarning)

#### ElectricMachineVWindingTemperatureSensor (ElectricalSystem Error)
- Danfoss Faults:
  - VWindingPt100Invalid (MotorWarning)

#### ElectricMachineWWindingTemperatureSensor (ElectricalSystem Error)
- Danfoss Faults:
  - WWindingPt100Invalid (MotorWarning)

***
### AlarmElectricPropulsionCooling
#### ElectricPropulsionCooling (ElectricalSystem Error)
- XCP Faults:
  - ElectricPropulsionCooling (ElectricPropulsionFault)
- Danfoss Conditions:
  - CoolingIsNotOk (ElectricPropulsionLine)

***
### AlarmPropulsionInverterComms
#### PropulsionInverterComms (ElectricalSystem Error)
- XCP Faults:
  - PropulsionInverterCommunications (ElectricPropulsionFault)
- Danfoss Faults:
  - InverterCANCommunicationTimeoutWarning (V1InverterWarning)
  - CommunicationTimeout (V2InverterWarning1)

***
### AlarmPropulsionInverterCurrentHigh
#### PropulsionInverterCurrentHigh (ElectricalSystem Error)
- XCP Faults:
  - PropulsionInverterHighCurrent (ElectricPropulsionFault)
- Danfoss Faults:
  - InverterOverCurrentFaultSW (InverterFault2)
  - InverterOverCurrentFaultHW (InverterFault2)
  - ACOverCurrent (V2ElectricMachineInverterFault)

***
### AlarmPropulsionInverterEmergencyStop
#### PropulsionInverterEmergencyStop (ElectricalSystem Error)
- XCP Faults:
  - PropulsionInverterEmergencyStop (ElectricPropulsionFault)
- Danfoss Faults:
  - InverterEmergencyStop (InverterFault2)
  - EmergencyStop (V2ElectricMachineInverterFault)

***
### AlarmPropulsionInverterFault
#### PropulsionInverterFault (ElectricalSystem Error)
- XCP Faults:
  - PropulsionInverterFault (ElectricPropulsionFault)

#### PropulsionInverterFrequency (ElectricalSystem Error)
- Danfoss Faults:
  - InverterOverFrequencyFault (InverterFault2)
  - OverFrequency (V2ElectricMachineInverterFault)

#### PropulsionInverterIGBT (ElectricalSystem Error)
- Danfoss Faults:
  - InverterIGBTFault (InverterFault2)

#### PropulsionInverterInitialisation (ElectricalSystem Error)
- Danfoss Faults:
  - InverterStartTimeoutFault (InverterFault1)
  - StartTimeout (V2ElectricMachineInverterFault)

#### PropulsionInverterShortCircuit (ElectricalSystem Error)
- Danfoss Faults:
  - InverterShortCircuitFault (InverterFault2)
  - ShortCircuit (V2ElectricMachineInverterFault)

#### PropulsionInverterSoftware (ElectricalSystem Error)
- Danfoss Faults:
  - InverterSoftwareFault (InverterFault2)
  - FirmwareFault (V2ElectricMachineInverterFault)

#### PropulsionInverterSpeed (ElectricalSystem Error)
- Danfoss Faults:
  - InverterOverSpeedFault (InverterFault2)
  - OverSpeed (V2ElectricMachineInverterFault)

#### PropulsionInverterHardware (ElectricalSystem Error)
- Danfoss Faults:
  - HardwareFault (V2ElectricMachineInverterFault)

#### PropulsionInverterTripped (ElectricalSystem Error)
- Danfoss Faults:
  - Tripped (PropulsionInverterStatus)

#### PropulsionInverterPhaseLoss (ElectricalSystem Error)
- Danfoss Faults:
  - PhaseLoss (V2ElectricMachineInverterFault)

***
### AlarmPropulsionInverterFuse
#### PropulsionInverterFuse (ElectricalSystem Error)
- Danfoss Faults:
  - FuseNotOK (V2ElectricMachineInverterFault)
- Danfoss Conditions:
  - V1FuseIsNotOk (ElectricPropulsionLine)

***
### AlarmPropulsionInverterPowerLimit
#### PropulsionInverterPowerLimit (ElectricalSystem Error)
- XCP Faults:
  - PropulsionInverterPowerLimit (ElectricPropulsionFault)

#### PropulsionInverterHighTemperaturePowerLimit (ElectricalSystem Error)
- Danfoss Faults:
  - ThermalCurrentLimitActive (PropulsionInverterStatus)

***
### AlarmPropulsionInverterTemperatureHigh
#### PropulsionInverterTemperatureHigh (ElectricalSystem Error)
- XCP Faults:
  - PropulsionInverterHighTemperature (ElectricPropulsionFault)
- Danfoss Faults:
  - InverterOverTemperatureFault (InverterFault2)
  - OverTemperature (V2ElectricMachineInverterFault)

***
### AlarmPropulsionInverterVoltageHigh
#### PropulsionInverterVoltageHigh (ElectricalSystem Error)
- XCP Faults:
  - PropulsionInverterHighVoltage (ElectricPropulsionFault)
- Danfoss Faults:
  - InverterOverVoltageFaultSW (InverterFault2)
  - InverterOverVoltageFaultHW (InverterFault2)
  - DCOverVoltage (V2ElectricMachineInverterFault)

***
### AlarmPropulsionInverterDCLinkVoltageLow
#### PropulsionInverterDCLinkVoltageLow (ElectricalSystem Error)
- XCP Faults:
  - PropulsionInverterLowInputVoltage (ElectricPropulsionFault)
- Danfoss Faults:
  - InverterDCLinkUnderVoltageFault (InverterFault2)
  - DCUnderVoltage (V2ElectricMachineInverterFault)

***
### WarnElectricMachineTemperatureHigh
#### ElectricMachineTemperatureHighWarning (ElectricalSystem Error)
- XCP Faults:
  - ElectricMachineTemperatureWarning (ElectricPropulsionFault)

***
### WarnPropulsionInverterTemperatureHigh
#### PropulsionInverterTemperatureHighWarning (ElectricalSystem Error)
- XCP Faults:
  - PropulsionInverterHighTemperatureWarning (ElectricPropulsionFault)
- Danfoss Faults:
  - InverterOverTemperatureWarning (V1InverterWarning)

#### PropulsionInverterBaseplateTemperatureHighWarning (ElectricalSystem Error)
- Danfoss Faults:
  - BasePlateOverTemperature (V2InverterWarning1)

#### PropulsionInverterJunctionTemperatureHighWarning (ElectricalSystem Error)
- Danfoss Faults:
  - JunctionOverTemperature (V2InverterWarning1)

***
### AlarmPropulsionInverterResolverFault
#### PropulsionInverterResolver (ElectricalSystem Error)
- Danfoss Faults:
  - ResolverError (V2ElectricMachineInverterFault)

***
### AlarmPropulsionInverterEarthFault
#### PropulsionInverterEarth (ElectricalSystem Error)
- Danfoss Faults:
  - EarthFault (V2ElectricMachineInverterFault)

***
### AlarmPropulsionInverterLocalControlComms
#### PropulsionInverterLocalControlCommunicationTimeout (ElectricalSystem Error)
- Danfoss Faults:
  - LocalPanelCommunicationTimeout (V2InverterWarning2)

***
### AlarmElectricPropulsion24VSupplyRedundancy
#### PropulsionInverter24VSupplyRedundancy (ElectricalSystem Error)
- Danfoss Conditions:
  - RedundantPowerSupplyFailure (ElectricPropulsionLine)

***
### AlarmPropulsionInverterEmergencyStopInput
#### PropulsionInverterEmergencyStopInput (ElectricalSystem Error)
- Danfoss Conditions:
  - EmergencyStopInputFailure (ElectricPropulsionLine)

***
## BatteryStringGroup
### AlarmBatteryCurrentHigh
#### BatteryCurrentHigh (ElectricalSystem Error)
- XCP Faults:
  - BatteryHighCurrent (ElectricalSystemFault)
- Corvus Faults:
  - xRedFlagHighCurrentSys (Faults1)

#### BatteryProtectionChargeOvercurrent (ElectricalSystem Error)
- Corvus Faults:
  - xProtFlagChrgOvercurrentSys (Faults1)

#### BatteryProtectionDischargeOvercurrent (ElectricalSystem Error)
- Corvus Faults:
  - xProtFlagDischrgOvercurrentSys (Faults1)

***
### AlarmBatteryCellTemperatureCriticallyHigh
#### BatteryCellTemperatureCriticallyHigh (ElectricalSystem Error)
- Corvus Faults:
  - AlarmCellOverheat (Faults2)
  - CellOverTemperatureFault (Gen4Faults)

#### BatteryCellTemperatureCriticallyHighString (ElectricalSystem Error)
- Corvus Faults:
  - CellOverTemperatureFault (Gen4StringFaults)

***
### AlarmBatteryCellTemperatureLow
#### BatteryCellTemperatureLow (ElectricalSystem Error)
- Corvus Faults:
  - WarningLowCellTemperatureSystem (Faults2)

***
### AlarmBatteryCellVoltageHigh
#### BatteryCellVoltageHigh (ElectricalSystem Error)
- Corvus Faults:
  - WarningHighCellVoltageSystem (Faults2)
  - SEOverVoltageFault (Gen4Faults)

#### BatteryCellVoltageHighString (ElectricalSystem Error)
- Corvus Faults:
  - SEOverVoltageFault (Gen4StringFaults)

***
### AlarmBatteryControllerFault
#### BatteryControlSystem (ElectricalSystem Error)
- XCP Faults:
  - BatteryControlSystemFault (ElectricalSystemFault)
- Danfoss Faults:
  - BatteryFault (EnergyStorageSystemFault)

#### BatteryInitialisation (ElectricalSystem Error)
- Danfoss Faults:
  - BatterySubsystemInitializationFault (EnergyStorageSystemFault)
  - BatteryGoToOnlineTimeoutFault (EnergyStorageSystemFault)

***
### AlarmBatteryConverterComms
#### BatteryConverterComms (ElectricalSystem Error)
- XCP Faults:
  - BatteryConverterCommunications (ElectricalSystemFault)
- Danfoss Faults:
  - BatteryConverterCANCommunicationTimeoutWarning (EnergyStorageSystemWarning)
  - CommunicationTimeout (V2DCDCConverterWarning)

***
### AlarmBatteryConverterCooling
#### BatteryConverterCooling (ElectricalSystem Error)
- XCP Faults:
  - BatteryConverterCooling (ElectricalSystemFault)
- Danfoss Conditions:
  - CoolingIsNotOk (BatteryStringGroup)

***
### AlarmBatteryConverterCurrentHigh
#### BatteryConverterCurrentHigh (ElectricalSystem Error)
- XCP Faults:
  - BatteryConverterHighCurrent (ElectricalSystemFault)
- Danfoss Faults:
  - ConverterOverCurrentFaultHW (V1ConverterFault)
  - ConverterOverCurrentFaultSW (V1ConverterFault)
  - ACOvercurrent (V2DCDCConverterFault)

***
### AlarmBatteryConverterEmergencyStop
#### BatteryConverterEmergencyStop (ElectricalSystem Error)
- XCP Faults:
  - BatteryConverterEmergencyStop (ElectricalSystemFault)
- Danfoss Faults:
  - ConverterEmergencyStop (V1ConverterFault)
  - EmergencyStop (V2DCDCConverterFault)

***
### AlarmBatteryConverterFault
#### BatteryConverterFault (ElectricalSystem Error)
- XCP Faults:
  - BatteryConverterFault (ElectricalSystemFault)

#### BatteryConverterTripped (ElectricalSystem Error)
- Danfoss Faults:
  - Tripped (V2DCDCConverterStatus)
  - Tripped (V2DCDCConverterFault)

#### BatteryConverterDCLinkVoltageLow (ElectricalSystem Error)
- Danfoss Faults:
  - DCUndervoltage (V2DCDCConverterFault)

#### BatteryConverterIGBT (ElectricalSystem Error)
- Danfoss Faults:
  - ConverterIGBTFault (V1ConverterFault)

#### BatteryConverterSoftware (ElectricalSystem Error)
- Danfoss Faults:
  - ConverterSoftwareFault (V1ConverterFault)
  - FirmwareFault (V2DCDCConverterFault)

#### BatteryConverterHardware (ElectricalSystem Error)
- Danfoss Faults:
  - HardwareFault (V2DCDCConverterFault)

#### BatteryConverterShortCircuit (ElectricalSystem Error)
- Danfoss Faults:
  - ConverterShortCircuitFault (V1ConverterFault)
  - ShortCircuit (V2DCDCConverterFault)

#### BatteryConverterUnexpectedStop (ElectricalSystem Error)
- Danfoss Faults:
  - ConverterUnexpectedStop (V2DCDCConverterFault)

#### BatteryConverterVoltageSensor (ElectricalSystem Error)
- Danfoss Conditions:
  - VoltageSignalIsInvalid (BatteryStringGroup)

***
### AlarmBatteryConverterLocalControl
#### BatteryConverterLocalControl (ElectricalSystem Error)
- XCP Faults:
  - BatteryConverterLocalControl (ElectricalSystemFault)

***
### AlarmBatteryConverterTemperatureHigh
#### BatteryConverterTemperatureHigh (ElectricalSystem Error)
- XCP Faults:
  - BatteryConverterHighTemperature (ElectricalSystemFault)
- Danfoss Faults:
  - ConverterOverTemperatureFault (V1ConverterFault)
  - OverTemperature (V2DCDCConverterFault)

***
### AlarmBatteryConverterVoltageHigh
#### BatteryConverterVoltageHigh (ElectricalSystem Error)
- XCP Faults:
  - BatteryConverterHighVoltage (ElectricalSystemFault)
- Danfoss Faults:
  - ConverterOverVoltageFaultHW (V1ConverterFault)
  - ConverterOverVoltageFaultSW (V1ConverterFault)
  - DCOvervoltage (V2DCDCConverterFault)

***
### AlarmBatteryCooling
#### BatteryCooling (ElectricalSystem Error)
- XCP Faults:
  - BatteryCooling (ElectricalSystemFault)

***
### AlarmBatteryFault
#### BatteryChargeCurrentDeviation (ElectricalSystem Error)
- Corvus Faults:
  - AlarmChargeCurrentDeviation (Faults2)

#### BatteryExtractorFanFailure (ElectricalSystem Error)
- Corvus Faults:
  - AlarmExtractorFanBatterySystem (Faults2)

#### BatteryFault (ElectricalSystem Error)
- XCP Faults:
  - BatteryFault (ElectricalSystemFault)

#### BatteryHVCabinetDoorOpen (ElectricalSystem Error)
- Corvus Faults:
  - WarningDoorSwitchHVCabinet (Faults1)

#### BatteryMissingStringCurrentSensor (ElectricalSystem Error)
- Corvus Faults:
  - AlarmMissingCurrentSensorSystem (Faults2)

#### BatteryNoDriveReadyFeedback (ElectricalSystem Error)
- Corvus Faults:
  - AlarmDriveReadySystem (Faults2)

#### BatteryCurrentDeviation (ElectricalSystem Error)
- Corvus Faults:
  - xStringCurrentDeviation (Faults1)

#### BatteryTripped (ElectricalSystem Error)
- Danfoss Faults:
  - Tripped (BatteryStringGroupFault)

#### BatteryUnexpectedStop (ElectricalSystem Error)
- Danfoss Faults:
  - UnexpectedStop (BatteryStringGroupFault)

#### BatteryControlModuleTripped (ElectricalSystem Error)
- Danfoss Faults:
  - Tripped (V2StoreModuleState)

***
### AlarmBatteryFilterCoilPackTemperatureHigh
#### BatteryFilterCoilPackTemperatureHigh (ElectricalSystem Error)
- Danfoss Faults:
  - FilterCoilPackOverTemperatureFault (V1ConverterFault)

#### BatteryConverterUWindingTemperatureHigh (ElectricalSystem Error)
- Danfoss Faults:
  - InductorUTemperatureFault (V2DCDCConverterFault)

#### BatteryConverterVWindingTemperatureHigh (ElectricalSystem Error)
- Danfoss Faults:
  - InductorVTemperatureFault (V2DCDCConverterFault)

#### BatteryConverterWWindingTemperatureHigh (ElectricalSystem Error)
- Danfoss Faults:
  - InductorWTemperatureFault (V2DCDCConverterFault)

***
### AlarmBatteryFuse
#### BatteryConverterFuse (ElectricalSystem Error)
- Danfoss Faults:
  - FuseNotOK (V2DCDCConverterFault)
- Danfoss Conditions:
  - V1ConverterFuseIsNotOk (BatteryStringGroup)

***
### AlarmBatteryInterlocked
#### BatteryInterlocked (ElectricalSystem Error)
- XCP Faults:
  - BatteryInterlocked (ElectricalSystemFault)

#### BatteryServiceSwitchActivated (ElectricalSystem Error)
- Corvus Faults:
  - AlarmStringServiceSwitchSystem (Faults2)

***
### AlarmBatteryLocalControl
#### BatteryLocalControlActivated (ElectricalSystem Error)
- XCP Faults:
  - BatteryLocalControl (ElectricalSystemFault)
- Corvus Faults:
  - LocalControlBatterySystemActivated (Faults3)

***
### AlarmBatteryTemperatureHigh
#### BatteryTemperatureHigh (ElectricalSystem Error)
- XCP Faults:
  - BatteryHighTemperature (ElectricalSystemFault)
- Corvus Faults:
  - xRedFlagHighTempSys (Faults1)

#### BatteryProtectionOverheat (ElectricalSystem Error)
- Corvus Faults:
  - xProtFlagOverheatSys (Faults1)

#### BatteryTemperatureHighString (ElectricalSystem Error)
- Corvus Faults:
  - PowerPathOverTemperatureFault (Gen4StringFaults)

***
### AlarmBatteryTemperatureLow
#### BatteryTemperatureLow (ElectricalSystem Error)
- XCP Faults:
  - BatteryLowTemperature (ElectricalSystemFault)

***
### AlarmBatteryVoltageHigh
#### BatteryVoltageHigh (ElectricalSystem Error)
- XCP Faults:
  - BatteryHighVoltage (ElectricalSystemFault)
- Danfoss Faults:
  - BatteryOverVoltageWarning (EnergyStorageSystemWarning)

#### BatteryProtectionOvervoltage (ElectricalSystem Error)
- Corvus Faults:
  - xProtFlagOvervoltageSys (Faults1)

***
### AlarmBatteryVoltageLow
#### BatteryVoltageLow (ElectricalSystem Error)
- XCP Faults:
  - BatteryLowVoltage (ElectricalSystemFault)
- Corvus Faults:
  - xRedFlagLowVoltageSys (Faults1)

#### BatteryProtectionUndervoltage (ElectricalSystem Error)
- Corvus Faults:
  - xProtFlagUndervoltageSys (Faults1)

***
### AlarmCoolerFuse
#### CoolerFuse (ElectricalSystem Error)
- Danfoss Conditions:
  - CoolerFuseIsNotOk (BatteryStringGroup)

***
### WarnBatteryConverterTemperatureHigh
#### BatteryConverterTemperatureHighWarning (ElectricalSystem Error)
- XCP Faults:
  - BatteryConverterHighTemperatureWarning (ElectricalSystemFault)
- Danfoss Faults:
  - BatteryConverterOverTemperatureWarning (EnergyStorageSystemWarning)

#### BatteryConverterBaseplateTemperatureHighWarning (ElectricalSystem Error)
- Danfoss Faults:
  - BaseplateTemperatureWarning (V2DCDCConverterWarning)

#### BatteryConverterJunctionTemperatureHighWarning (ElectricalSystem Error)
- Danfoss Faults:
  - JunctionTemperatureWarning (V2DCDCConverterWarning)

***
### WarnBatteryCurrentHigh
#### BatteryCurrentHighWarning (ElectricalSystem Error)
- XCP Faults:
  - BatteryHighCurrentWarning (ElectricalSystemFault)
- Corvus Faults:
  - OverCurrentWarning (Gen4Warnings)
- Danfoss Faults:
  - BatteryOverCurrentWarning (EnergyStorageSystemWarning)

#### BatteryCurrentHighWarningString (ElectricalSystem Error)
- Corvus Faults:
  - OverCurrentWarning (Gen4StringWarnings)

***
### WarnBatteryFilterCoilPackTemperatureHigh
#### BatteryFilterCoilPackTemperatureHighWarning (ElectricalSystem Error)
- Danfoss Faults:
  - BatteryFilterCoilPackOverTemperatureWarning (EnergyStorageSystemWarning)

#### BatteryConverterUWindingTemperatureHighWarning (ElectricalSystem Error)
- Danfoss Faults:
  - InductorUOverTemperature (V2DCDCConverterWarning)

#### BatteryConverterVWindingTemperatureHighWarning (ElectricalSystem Error)
- Danfoss Faults:
  - InductorVOverTemperature (V2DCDCConverterWarning)

#### BatteryConverterWWindingTemperatureHighWarning (ElectricalSystem Error)
- Danfoss Faults:
  - InductorWOverTemperature (V2DCDCConverterWarning)

***
### AlarmBatteryFilterCoilPackTemperatureSensor
#### BatteryConverterUWindingTemperatureSensor (ElectricalSystem Error)
- Danfoss Faults:
  - InductorUPt100Invalid (V2DCDCConverterWarning)

#### BatteryConverterVWindingTemperatureSensor (ElectricalSystem Error)
- Danfoss Faults:
  - InductorVPt100Invalid (V2DCDCConverterWarning)

#### BatteryConverterWWindingTemperatureSensor (ElectricalSystem Error)
- Danfoss Faults:
  - InductorWPt100Invalid (V2DCDCConverterWarning)

***
### WarnBatteryTemperatureHigh
#### BatteryTemperatureHighWarning (ElectricalSystem Error)
- XCP Faults:
  - BatteryHighTemperatureWarning (ElectricalSystemFault)
- Danfoss Faults:
  - BatteryTemperatureWarning (EnergyStorageSystemWarning)

#### BatteryTemperatureHighWarningString (ElectricalSystem Error)
- Corvus Faults:
  - PowerPathOverTemperatureWarning (Gen4StringWarnings)

***
### WarnBatteryVoltageLow
#### BatteryVoltageLowWarning (ElectricalSystem Error)
- XCP Faults:
  - BatteryLowVoltage (ElectricalSystemFault)

***
### AlarmBatteryCellTemperatureHigh
#### BatteryCellTemperatureHigh (ElectricalSystem Error)
- Corvus Faults:
  - CellOverTemperatureWarning (Gen4Warnings)

#### BatteryCellTemperatureHighString (ElectricalSystem Error)
- Corvus Faults:
  - CellOverTemperatureWarning (Gen4StringWarnings)

***
### WarnBatteryCellVoltageHigh
#### BatteryCellVoltageHighWarning (ElectricalSystem Error)
- Corvus Faults:
  - SEOverVoltageWarning (Gen4Warnings)

#### BatteryCellVoltageHighWarningString (ElectricalSystem Error)
- Corvus Faults:
  - SEOverVoltageWarning (Gen4StringWarnings)

***
### WarnBatteryCellVoltageLow
#### BatteryCellVoltageLowWarning (ElectricalSystem Error)
- Corvus Faults:
  - SEUnderVoltageWarning (Gen4Warnings)

#### BatteryCellVoltageLowWarningString (ElectricalSystem Error)
- Corvus Faults:
  - SEUnderVoltageWarning (Gen4StringWarnings)

***
### AlarmBatteryCellVoltageLow
#### BatteryCellVoltageLow (ElectricalSystem Error)
- Corvus Faults:
  - SEUnderVoltageFault (Gen4Faults)

#### BatteryCellVoltageLowString (ElectricalSystem Error)
- Corvus Faults:
  - SEUnderVoltageFault (Gen4StringFaults)

***
### AlarmBatterySafetyShutdown
#### BatterySafetyShutdown (ElectricalSystem Error)
- Corvus Faults:
  - StringSafetyShutdownFault (Gen4Faults)

#### BatterySafetyShutdownString (ElectricalSystem Error)
- Corvus Faults:
  - StringSafetyShutdownFault (Gen4StringFaults)

***
### AlarmBatteryGroundFault
#### BatteryGroundFault (ElectricalSystem Error)
- Corvus Faults:
  - AlarmGroundFaultSystem (Faults1)
  - StringGroundFault (Gen4Faults)

#### BatteryGroundFaultString (ElectricalSystem Error)
- Corvus Faults:
  - StringGroundFault (Gen4StringFaults)

***
### AlarmBatteryContactorFault
#### BatteryContactorFault (ElectricalSystem Error)
- Corvus Faults:
  - AlarmStringContactorFaultSystem (Faults2)
  - StringContactorMalfunctionFault (Gen4Faults)

#### BatteryContactorFaultString (ElectricalSystem Error)
- Corvus Faults:
  - StringContactorMalfunctionFault (Gen4StringFaults)

***
### AlarmBatteryLowTemperatureChargeCurrentHigh
#### BatteryLowTemperatureChargeCurrentHigh (ElectricalSystem Error)
- Corvus Faults:
  - StringLowTemperatureOvercurrentFault (Gen4Faults)

#### BatteryLowTemperatureChargeCurrentHighString (ElectricalSystem Error)
- Corvus Faults:
  - StringLowTemperatureOvercurrentFault (Gen4StringFaults)

***
### WarnBatteryInternalComms
#### BatteryIOUnitModbusCommsLost (ElectricalSystem Error)
- Corvus Faults:
  - AlarmModbusCommunicationLostWithIOUnitSystem (Faults3)

#### BatteryProtectionNoComms (ElectricalSystem Error)
- Corvus Faults:
  - xProtFlagNoCommSys (Faults1)

#### BatteryInternalCommsLost (ElectricalSystem Error)
- Corvus Faults:
  - xCanRxMonitorAlarm (Faults2)
  - InternalCommsWarning (Gen4Warnings)

#### BatteryInternalCommsLostString (ElectricalSystem Error)
- Corvus Faults:
  - InternalCommsWarning (Gen4StringWarnings)

***
### AlarmBatteryHVILFault
#### BatteryHVILHVMainCabinet (ElectricalSystem Error)
- Corvus Faults:
  - AlarmHVILSystemHVCabinet (Faults2)

#### BatteryHVILStringConnector (ElectricalSystem Error)
- Corvus Faults:
  - AlarmStringHVILConnectorSystem (Faults2)
  - StringHighVoltageInterlockOpen (Gen4Faults)

#### BatteryProtectionHVIL (ElectricalSystem Error)
- Corvus Faults:
  - xProtFlagHVILSys (Faults1)

#### BatteryHVILOpenString (ElectricalSystem Error)
- Corvus Faults:
  - StringHighVoltageInterlockOpen (Gen4StringFaults)

***
### WarnBatteryInternalCommsRedundancy
#### BatteryStringRedundancyLost (ElectricalSystem Error)
- Corvus Faults:
  - LossOfRedundancyAtString (StringRedundancyStatus)

***
### WarnBatteryServiceRequired
#### BatteryServiceRequired (ElectricalSystem Error)
- Corvus Faults:
  - ServiceRequired (Gen4StringStatus)

***
### WarnBatteryPreChargeFailed
#### BatteryPreChargeTimedOut (ElectricalSystem Error)
- Corvus Faults:
  - TimedoutRetryReady (StringPreChargeStatus)

#### BatteryPreChargeFailedOverEnergyLimit (ElectricalSystem Error)
- Corvus Faults:
  - TimedoutOverEnergyLimitTriggered (StringPreChargeStatus)

#### BatteryPreChargeFailedOverTemperatureLimit (ElectricalSystem Error)
- Corvus Faults:
  - OverTemperatureCoolingDown (StringPreChargeStatus)

***
### AlarmBatteryCellsOutOfBalance
#### BatteryStringCellsOutOfBalance (ElectricalSystem Error)
- Corvus Faults:
  - CellsOutOfBalance (Gen4StringStatus)

***
## ElectricalSystem
### AlarmBatteryEmergencyStop
#### BatteryEmergencyStopActivated (ElectricalSystem Error)
- XCP Faults:
  - BatteryEmergencyStop (ElectricalSystemFault)
- Corvus Faults:
  - AlarmEmergencyStopActivated (Faults1)
  - EstopActiveFault (Gen4Faults)
- Danfoss Faults:
  - EmergencyStop (BatteryStringGroupFault)

#### BatteryEmergencyStopActivatedString (ElectricalSystem Error)
- Corvus Faults:
  - EstopActiveFault (Gen4StringFaults)

***
### AlarmElectricalControlSystemToBatteryStringControllerComms
#### ElectricalControlSystemBatteryComms (ElectricalSystem Error)
- XCP Faults:
  - BatteryCommunication (ElectricalSystemFault)
- Danfoss Faults:
  - BatteryCommunicationTimeoutWarning (EnergyStorageSystemWarning)

#### ElectricalControlSystemToBatteryControlSystemComms (ElectricalSystem Error)
- Danfoss Faults:
  - CommunicationTimeout (BatteryStringGroupWarning)

***
### AlarmBatteryLowStateOfCharge
#### BatteryLowStateOfCharge (ElectricalSystem Error)
- XCP Faults:
  - BatteryLowStateOfCharge (ElectricalSystemFault)

***
### AlarmBatteryMaintenanceChargeNeeded
#### BatteryMaintenanceChargeWarning (ElectricalSystem Error)
- Corvus Faults:
  - MaintChargeWarning (Faults1)

***
### AlarmBatterySpaceDoorOpen
#### BatterySpaceDoorOpen (ElectricalSystem Error)
- XCP Faults:
  - BatteryRoomDoorOpen (ElectricalSystemFault)
- Corvus Faults:
  - WarningDoorSwitchBatterySpace (Faults1)

***
### AlarmBatterySpaceFireDetected
#### BatterySpaceFireDetected (ElectricalSystem Error)
- XCP Faults:
  - BatteryFireDetected (ElectricalSystemFault)

***
### AlarmBatterySpaceFireDetection
#### BatterySpaceFireDetection (ElectricalSystem Error)
- XCP Faults:
  - BatteryFireDetectionFault (ElectricalSystemFault)
- Corvus Faults:
  - AlarmFireDetectionBatterySystem (Faults2)

***
### AlarmBatterySpaceGasDetected
#### BatterySpaceGasDetectedECS (ElectricalSystem Error)
- Danfoss Faults:
  - BatterySpaceGasDetected (ECSFault)

#### BatterySpaceGasDetectedStringGroup (ElectricalSystem Error)
- XCP Faults:
  - BatteryGasDetected (ElectricalSystemFault)
- Corvus Faults:
  - GasAlarmBatteryRoom (Faults2)

#### BatterySpaceCO2High (ElectricalSystem Error)
- Corvus Faults:
  - WarningCO2HighLimitBatteryRoom (Faults2)

***
### AlarmBatterySpaceGasDetection
#### BatterySpaceGasDetection (ElectricalSystem Error)
- XCP Faults:
  - BatteryGasDetectionFault (ElectricalSystemFault)

***
### AlarmBatterySpaceAmbientTemperatureHigh
#### BatterySpaceAmbientTemperatureHigh (ElectricalSystem Error)
- Corvus Faults:
  - AlarmHighAmbientTemperature (Faults2)

***
### AlarmDCLinkFault
#### DCLinkFault (ElectricalSystem Error)
- XCP Faults:
  - BusFault (ElectricalSystemFault)

#### DCLinkCapacitorOverpressure (ElectricalSystem Error)
- Danfoss Faults:
  - DCLinkCapacitorOverPressureAlarm (VesselWarnings)
  - DCLinkCapacitorPressureAlarm (ECSWarningWord1)

#### DCLinkFailedToGoOffline (ElectricalSystem Error)

***
### AlarmDCLinkInsulation
#### DCLinkInsulation (ElectricalSystem Error)
- Danfoss Faults:
  - DCLinkInsulationAlarm (VesselWarnings)
  - DCLinkInsulationMonitorAlarm (ECSWarningWord1)

***
### AlarmDCLinkInsulationMonitorDisabledUnexpectedly
#### DCLinkInsulationMonitorDisabledUnexpectedly (ElectricalSystem Error)

***
### AlarmDCLinkVoltageHigh
#### DCLinkVoltageHigh (ElectricalSystem Error)
- XCP Faults:
  - BusHighVoltage (ElectricalSystemFault)
- AVX3 Faults:
  - DCLinkVoltageHigh (ESIUControlInterfaceFault)

***
### AlarmDCLinkVoltageLow
#### DCLinkVoltageLow (ElectricalSystem Error)
- XCP Faults:
  - BusLowVoltage (ElectricalSystemFault)
- AVX3 Faults:
  - DCLinkVoltageLow (ESIUControlInterfaceFault)

***
### AlarmDCLinkVoltageMeasurement
#### DCLinkVoltageMeasurement (ElectricalSystem Error)
- AVX3 Faults:
  - DCLinkVoltageMeasurement (ESIUControlInterfaceFault)
- Danfoss Faults:
  - ECSDCVoltageMeasurementInvalid (VesselWarnings)

***
### WarnDCLinkVoltageHigh
#### DCLinkVoltageHighWarning (ElectricalSystem Error)
- AVX3 Faults:
  - DCLinkVoltageHighWarning (ESIUControlInterfaceFault)

***
### WarnDCLinkVoltageLow
#### DCLinkVoltageLowWarning (ElectricalSystem Error)
- AVX3 Faults:
  - DCLinkVoltageLowWarning (ESIUControlInterfaceFault)

***
### AlarmDCLink24VSupplyRedundancy
#### DCLink24VSupplyRedundancy (ElectricalSystem Error)
- Danfoss Faults:
  - DCLink24VSupplyRedundancyFailure (VesselWarnings)
  - DCLinkRedundantPowerSupplyFailure (ECSWarningWord1)

***
### AlarmElectricalSystemModeControlFault
#### VesselModeCommandToOffNotAccepted (ElectricalSystem Error)

#### VesselModeCommandToOffTimedOut (ElectricalSystem Error)

#### VesselModeResetToOffNotAccepted (ElectricalSystem Error)

#### VesselModeResetToOffTimedOut (ElectricalSystem Error)

#### VesselModeUnexpectedlyChangedToOff (ElectricalSystem Error)

#### VesselModeCommandToElectricNotAccepted (ElectricalSystem Error)

#### VesselModeCommandToElectricTimedOut (ElectricalSystem Error)

#### VesselModeResetToElectricNotAccepted (ElectricalSystem Error)

#### VesselModeResetToElectricTimedOut (ElectricalSystem Error)

#### VesselModeUnexpectedlyChangedToElectric (ElectricalSystem Error)

#### VesselModeCommandToHybridNotAccepted (ElectricalSystem Error)

#### VesselModeCommandToHybridTimedOut (ElectricalSystem Error)

#### VesselModeResetToHybridNotAccepted (ElectricalSystem Error)

#### VesselModeResetToHybridTimedOut (ElectricalSystem Error)

#### VesselModeUnexpectedlyChangedToHybrid (ElectricalSystem Error)

#### VesselModeCommandToDieselElectricNotAccepted (ElectricalSystem Error)

#### VesselModeCommandToDieselElectricTimedOut (ElectricalSystem Error)

#### VesselModeResetToDieselElectricNotAccepted (ElectricalSystem Error)

#### VesselModeResetToDieselElectricTimedOut (ElectricalSystem Error)

#### VesselModeUnexpectedlyChangedToDieselElectric (ElectricalSystem Error)

#### VesselModeCommandToShoreChargingNotAccepted (ElectricalSystem Error)

#### VesselModeCommandToShoreChargingTimedOut (ElectricalSystem Error)

#### VesselModeResetToShoreChargingNotAccepted (ElectricalSystem Error)

#### VesselModeResetToShoreChargingTimedOut (ElectricalSystem Error)

#### VesselModeUnexpectedlyChangedToShoreCharging (ElectricalSystem Error)

***
### AlarmGeneratorStartedUnexpectedly
#### GeneratorStartedUnexpectedly (ElectricalSystem Error)

***
### AlarmBatteryControllerCommsRedundancy
#### BatteryControllerRedundancyLost (ElectricalSystem Error)
- Corvus Faults:
  - PackControllerRedundancyLost (PackControllerStatus)

#### BatteryControlSystemCommsRedundancy (ElectricalSystem Error)
- Danfoss Faults:
  - ECSEthernetRingFailure (ECSWarningWord1)

***
### WarnDCLinkTemperatureHigh
#### DCLinkTemperatureHighWarning (ElectricalSystem Error)
- Danfoss Faults:
  - DCLinkTemperatureHigh (ECSWarningWord1)

***
### AlarmDCLinkTemperatureHigh
#### DCLinkTemperatureHigh (ElectricalSystem Error)
- Danfoss Faults:
  - DCLinkTemperatureHighHigh (ECSWarningWord1)

***
### WarnElectricalControlSystemHardwareFault
#### DCLinkVoltageSensor (ElectricalSystem Error)
- Danfoss Faults:
  - BusBarVoltageSignalInvalid (IOWarningWord1)

***
### AlarmGeneratorEmergencyStart
#### GeneratorStartedDueToBatteryFault (ElectricalSystem Error)

***
### AlarmBatteryStatusLost
#### BatteryStatusLost (ElectricalSystem Error)

***
### AlarmGeneratorStoppedUnexpectedly
#### GeneratorStoppedUnexpectedly (ElectricalSystem Error)

***
### WarnBatteryLowStateOfCharge
#### BatteryLowStateOfChargeWarning (ElectricalSystem Error)

***
### AlarmBatteryLowStateOfChargeAndGeneratorStarted
#### BatteryLowStateOfChargeAndGeneratorStarted (ElectricalSystem Error)

***
### AlarmBatteryConnectionFailed
#### BatteryFailedToConnect (ElectricalSystem Error)

#### BatteryFailedToFullyConnect (ElectricalSystem Error)

***
## ElectricalControlSystem
### AlarmElectricalControlSystemFault
#### ElectricalControlSystemFault (ElectricalSystem Error)
- XCP Faults:
  - ElectricControlSystemFault (ElectricalSystemFault)

***
### AlarmElectricalSystem24VSupplyRedundancy
#### ElectricalControlSystem24VSupplyRedundancy (ElectricalSystem Error)
- Danfoss Faults:
  - ECS24VSupplyRedundancyFailure (VesselWarnings)
  - ECSRedundantPowerSupplyFailure (ECSWarningWord1)

***
### AlarmBatteryConverter24VSupplyRedundancy
#### BatteryConverter24VSupplyRedundancy (ElectricalSystem Error)
- Danfoss Faults:
  - BatteryConverter24VSupplyRedundancyFailure (VesselWarnings)
  - BatteryConverterGroup0RedundantPowerSupplyFailure (ECSWarningWord1)
  - BatteryConverterGroup1RedundantPowerSupplyFailure (ECSWarningWord1)

***
### AlarmElectricalControlSystemHardwareFault
#### ElectricalControlSystemIOTerminal (ElectricalSystem Error)
- Danfoss Faults:
  - IOTerminalError (IOWarningWord1)

#### ElectricalControlSystem24VSupply (ElectricalSystem Error)
- Danfoss Faults:
  - ECS24VBreakerTripped (ECSWarningWord1)

***
## Genset
### AlarmGeneratorEngineFault
#### GeneratorEngineControllerTripped (ElectricalSystem Error)
- Danfoss Faults:
  - ECUTripped (EngineFault)

#### GeneratorEngineRPMFeedbackSensor (ElectricalSystem Error)
- Danfoss Conditions:
  - EngineRPMFeedbackSignalIsInvalid (Genset)

#### GeneratorEngineNotFollowingReference (ElectricalSystem Error)
- Danfoss Faults:
  - NotFollowingReference (EngineFault)

***
### WarnGeneratorEngineFault
#### GeneratorEngineNotFollowingReferenceWarning (ElectricalSystem Error)
- Danfoss Faults:
  - NotFollowingReference (EngineWarning)

***
### AlarmGeneratorEngineEmergencyStopActivated
#### GeneratorEngineEmergencyStop (ElectricalSystem Error)
- Danfoss Faults:
  - EmergencyStop (EngineFault)

***
### WarnGeneratorElectricMachineTemperatureTooHigh
#### GeneratorElectricMachineUWindingTemperatureWarning (ElectricalSystem Error)
- Danfoss Faults:
  - UWindingOverTemperatureWarning (GensetWarning)

#### GeneratorElectricMachineVWindingTemperatureWarning (ElectricalSystem Error)
- Danfoss Faults:
  - VWindingOverTemperatureWarning (GensetWarning)

#### GeneratorElectricMachineWWindingTemperatureWarning (ElectricalSystem Error)
- Danfoss Faults:
  - WWindingOverTemperatureWarning (GensetWarning)

***
### AlarmGeneratorElectricMachineTemperatureTooHigh
#### GeneratorElectricMachineUWindingTemperature (ElectricalSystem Error)
- Danfoss Faults:
  - UWindingOverTemperatureFault (GensetFault)

#### GeneratorElectricMachineVWindingTemperature (ElectricalSystem Error)
- Danfoss Faults:
  - VWindingOverTemperatureFault (GensetFault)

#### GeneratorElectricMachineWWindingTemperature (ElectricalSystem Error)
- Danfoss Faults:
  - WWindingOverTemperatureFault (GensetFault)

***
### AlarmGeneratorElectricMachineTemperatureSensor
#### GeneratorElectricMachineUWindingTemperatureSensor (ElectricalSystem Error)
- Danfoss Faults:
  - UWindingPt100Invalid (GensetWarning)

#### GeneratorElectricMachineVWindingTemperatureSensor (ElectricalSystem Error)
- Danfoss Faults:
  - VWindingPt100Invalid (GensetWarning)

#### GeneratorElectricMachineWWindingTemperatureSensor (ElectricalSystem Error)
- Danfoss Faults:
  - WWindingPt100Invalid (GensetWarning)

***
### AlarmGeneratorInverterFault
#### GeneratorDCCurrentSensor (ElectricalSystem Error)
- Danfoss Conditions:
  - DCCurrentSensorSignalIsInvalid (Genset)

#### GeneratorInverterFuse (ElectricalSystem Error)
- Danfoss Faults:
  - FuseNotOK (V2ElectricMachineInverterFault)

#### GeneratorInverterStartTimeout (ElectricalSystem Error)
- Danfoss Faults:
  - StartTimeout (V2ElectricMachineInverterFault)

#### GeneratorInverterHardware (ElectricalSystem Error)
- Danfoss Faults:
  - HardwareFault (V2ElectricMachineInverterFault)

#### GeneratorInverterCurrentHigh (ElectricalSystem Error)
- Danfoss Faults:
  - ACOverCurrent (V2ElectricMachineInverterFault)

#### GeneratorInverterVoltageHigh (ElectricalSystem Error)
- Danfoss Faults:
  - DCOverVoltage (V2ElectricMachineInverterFault)

#### GeneratorInverterOverSpeed (ElectricalSystem Error)
- Danfoss Faults:
  - OverSpeed (V2ElectricMachineInverterFault)

#### GeneratorInverterOverFrequency (ElectricalSystem Error)
- Danfoss Faults:
  - OverFrequency (V2ElectricMachineInverterFault)

#### GeneratorInverterShortCircuit (ElectricalSystem Error)
- Danfoss Faults:
  - ShortCircuit (V2ElectricMachineInverterFault)

#### GeneratorInverterTripped (ElectricalSystem Error)
- Danfoss Faults:
  - Tripped (GensetInverterStatus)

#### GeneratorInverterDCVoltageLow (ElectricalSystem Error)
- Danfoss Faults:
  - DCUnderVoltage (V2ElectricMachineInverterFault)

#### GeneratorInverterSoftware (ElectricalSystem Error)
- Danfoss Faults:
  - FirmwareFault (V2ElectricMachineInverterFault)

#### GeneratorInverterPhaseLoss (ElectricalSystem Error)
- Danfoss Faults:
  - PhaseLoss (V2ElectricMachineInverterFault)

***
### AlarmGeneratorInverterLocalControl
#### GeneratorInverterInLocalControl (ElectricalSystem Error)
- Danfoss Faults:
  - LocalControl (GensetInverterStatus)

***
### AlarmGeneratorInverterEmergencyStopActivated
#### GeneratorInverterEmergencyStop (ElectricalSystem Error)
- Danfoss Faults:
  - EmergencyStop (V2ElectricMachineInverterFault)

***
### AlarmGeneratorInverterCommsFault
#### GeneratorInverterCommunicationTimeout (ElectricalSystem Error)
- Danfoss Faults:
  - CommunicationTimeout (V2InverterWarning1)

***
### WarnGeneratorInverterTemperatureTooHigh
#### GeneratorInverterBaseplateTemperatureHighWarning (ElectricalSystem Error)
- Danfoss Faults:
  - BasePlateOverTemperature (V2InverterWarning1)

#### GeneratorInverterJunctionTemperatureHighWarning (ElectricalSystem Error)
- Danfoss Faults:
  - JunctionOverTemperature (V2InverterWarning1)

***
### AlarmGeneratorInverterTemperatureTooHigh
#### GeneratorInverterTemperatureHigh (ElectricalSystem Error)
- Danfoss Faults:
  - OverTemperature (V2ElectricMachineInverterFault)

***
### AlarmGeneratorInverterPowerLimit
#### GeneratorInverterPowerLimit (ElectricalSystem Error)
- Danfoss Faults:
  - Derating (V2InverterWarning1)

#### GeneratorInverterHighTemperaturePowerLimit (ElectricalSystem Error)
- Danfoss Faults:
  - ThermalCurrentLimitActive (GensetInverterStatus)

***
### AlarmGeneratorInverterResolverFault
#### GeneratorInverterResolver (ElectricalSystem Error)
- Danfoss Faults:
  - ResolverError (V2ElectricMachineInverterFault)

***
### AlarmGeneratorInverterEarthFault
#### GeneratorInverterEarth (ElectricalSystem Error)
- Danfoss Faults:
  - EarthFault (V2ElectricMachineInverterFault)

***
### AlarmGeneratorInverterLocalControlComms
#### GeneratorInverterLocalControlCommunicationTimeout (ElectricalSystem Error)
- Danfoss Faults:
  - LocalPanelCommunicationTimeout (V2InverterWarning2)

***
### AlarmGeneratorInverter24VSupplyRedundancy
#### GeneratorInverter24VSupplyRedundancy (ElectricalSystem Error)
- Danfoss Conditions:
  - RedundantPowerSupplyFailure (Genset)

***
### AlarmGeneratorEngineStartFailed
#### GeneratorEngineStartFailed (ElectricalSystem Error)
- Danfoss Faults:
  - StartTimeout (EngineFault)

***
### WarnGeneratorEngineNoLongerReady
#### GeneratorEngineNoLongerReadyWarning (ElectricalSystem Error)
- Danfoss Faults:
  - ReadyToLoadDropped (EngineWarning)

***
### AlarmGeneratorEngineNoLongerReady
#### GeneratorEngineNoLongerReady (ElectricalSystem Error)
- Danfoss Faults:
  - ReadyToLoadLost (EngineFault)

***
### AlarmGeneratorControlFault
#### GeneratorStartFailed (ElectricalSystem Error)

#### GeneratorControlModuleTripped (ElectricalSystem Error)
- Danfoss Faults:
  - Tripped (GensetModuleState)

***
## ACHouseLoad
### WarnHouseLoadFilterTemperatureHigh
#### HouseLoadFilterTemperatureHighWarning (ElectricalSystem Error)
- Danfoss Faults:
  - FilterOverTemperatureWarning (TransformerWarning)

***
### WarnHouseLoadTransformerTemperatureHigh
#### HouseLoadTransformerUWindingTemperatureHighWarning (ElectricalSystem Error)
- Danfoss Faults:
  - UWindingOverTemperatureWarning (TransformerWarning)

#### HouseLoadTransformerVWindingTemperatureHighWarning (ElectricalSystem Error)
- Danfoss Faults:
  - VWindingOverTemperatureWarning (TransformerWarning)

#### HouseLoadTransformerWWindingTemperatureHighWarning (ElectricalSystem Error)
- Danfoss Faults:
  - WWindingOverTemperatureWarning (TransformerWarning)

***
### AlarmHouseLoadTemperatureSensor
#### HouseLoadFilterTemperatureSensor (ElectricalSystem Error)
- Danfoss Faults:
  - FilterPt100Invalid (TransformerWarning)

#### HouseLoadTransformerUWindingTemperatureSensor (ElectricalSystem Error)
- Danfoss Faults:
  - UWindingPt100Invalid (TransformerWarning)

#### HouseLoadTransformerVWindingTemperatureSensor (ElectricalSystem Error)
- Danfoss Faults:
  - VWindingPt100Invalid (TransformerWarning)

#### HouseLoadTransformerWWindingTemperatureSensor (ElectricalSystem Error)
- Danfoss Faults:
  - WWindingPt100Invalid (TransformerWarning)

***
### AlarmHouseLoadFilterTemperatureHigh
#### HouseLoadFilterTemperatureHigh (ElectricalSystem Error)
- Danfoss Faults:
  - FilterOverTemperatureFault (TransformerFault)

***
### AlarmHouseLoadTransformerTemperatureHigh
#### HouseLoadTransformerUWindingTemperatureHigh (ElectricalSystem Error)
- Danfoss Faults:
  - UWindingOverTemperatureFault (TransformerFault)

#### HouseLoadTransformerVWindingTemperatureHigh (ElectricalSystem Error)
- Danfoss Faults:
  - VWindingOverTemperatureFault (TransformerFault)

#### HouseLoadTransformerWWindingTemperatureHigh (ElectricalSystem Error)
- Danfoss Faults:
  - WWindingOverTemperatureFault (TransformerFault)

***
### AlarmHouseLoadInverterFault
#### HouseLoadInverterTripped (ElectricalSystem Error)
- Danfoss Faults:
  - Tripped (HouseInverterStatus)

#### HouseLoadInverterCurrentHigh (ElectricalSystem Error)
- Danfoss Faults:
  - ACOverCurrent (V2HouseLoadInverterFault1)

#### HouseLoadInverterVoltageHigh (ElectricalSystem Error)
- Danfoss Faults:
  - DCOverVoltage (V2HouseLoadInverterFault1)

#### HouseLoadInverterFrequencyLow (ElectricalSystem Error)
- Danfoss Faults:
  - UnderFrequency (V2HouseLoadInverterFault1)

#### HouseLoadInverterFrequencyHigh (ElectricalSystem Error)
- Danfoss Faults:
  - OverFrequency (V2HouseLoadInverterFault1)

#### HouseLoadInverterShortCircuitFault (ElectricalSystem Error)
- Danfoss Faults:
  - ShortCircuit (V2HouseLoadInverterFault1)

#### HouseLoadInverterHardware (ElectricalSystem Error)
- Danfoss Faults:
  - HardwareFault (V2HouseLoadInverterFault1)

#### HouseLoadInverterSoftware (ElectricalSystem Error)
- Danfoss Faults:
  - FirmwareFault (V2HouseLoadInverterFault1)

#### HouseLoadInverterIGBT (ElectricalSystem Error)
- Danfoss Faults:
  - IGBTFault (V2HouseLoadInverterFault1)

#### HouseLoadInverterInitialisation (ElectricalSystem Error)
- Danfoss Faults:
  - StartTimeout (V2HouseLoadInverterFault1)

#### HouseLoadInverterFuse (ElectricalSystem Error)
- Danfoss Faults:
  - FuseNotOK (V2HouseLoadInverterFault1)

#### HouseLoadInverterFailedToEstablishLocalGrid (ElectricalSystem Error)
- Danfoss Faults:
  - SwitchTouGridControlFailed (V2HouseLoadInverterFault2)

***
### AlarmHouseLoadInverterLocalControl
#### HouseLoadInverterInLocalControl (ElectricalSystem Error)
- Danfoss Faults:
  - LocalControl (HouseInverterStatus)

***
### AlarmHouseLoadInverterDCLinkVoltageLow
#### HouseLoadInverterDCLinkVoltageLow (ElectricalSystem Error)
- Danfoss Faults:
  - DCUnderVoltage (V2HouseLoadInverterFault1)

***
### AlarmHouseLoadInverterTemperatureHigh
#### HouseLoadInverterTemperatureHigh (ElectricalSystem Error)
- Danfoss Faults:
  - OverTemperature (V2HouseLoadInverterFault1)

***
### AlarmHouseLoadInverterEmergencyStop
#### HouseLoadInverterEmergencyStop (ElectricalSystem Error)
- Danfoss Faults:
  - EmergencyStop (V2HouseLoadInverterFault1)

***
### AlarmHouseLoadInverterComms
#### HouseLoadInverterComms (ElectricalSystem Error)
- Danfoss Faults:
  - CommunicationTimeout (V2InverterWarning1)

***
### AlarmHouseLoadInverterPowerLimit
#### HouseLoadInverterPowerLimit (ElectricalSystem Error)
- Danfoss Faults:
  - Derating (V2InverterWarning1)

***
### AlarmHouseLoadInverterLocalControlComms
#### HouseLoadInverterLocalControlComms (ElectricalSystem Error)
- Danfoss Faults:
  - LocalPanelCommunicationTimeout (V2InverterWarning2)

***
### WarnHouseLoadInverterTemperatureHigh
#### HouseLoadInverterBaseplateTemperatureHighWarning (ElectricalSystem Error)
- Danfoss Faults:
  - BasePlateOverTemperature (V2InverterWarning1)

#### HouseLoadInverterJunctionTemperatureHighWarning (ElectricalSystem Error)
- Danfoss Faults:
  - JunctionOverTemperature (V2InverterWarning1)

***
### AlarmHouseLoadInverter24VSupplyRedundancy
#### HouseLoadInverter24VSupplyRedundancy (ElectricalSystem Error)
- Danfoss Conditions:
  - RedundantPowerSupplyFailure (ACHouseLoad)

***
### AlarmHouseLoadInverterBreakerOpen
#### HouseLoadInverterBreakerOpen (ElectricalSystem Error)
- Danfoss Conditions:
  - BreakerIsOpen (ACHouseLoad)

***
### AlarmHouseLoadControlFault
#### HouseLoadControlModuleTripped (ElectricalSystem Error)
- Danfoss Faults:
  - Tripped (HotelModuleState)

***
## BatteryStack
### AlarmBatteryCoolantLeak
#### BatteryCoolantLeak (ElectricalSystem Error)
- Corvus Faults:
  - PotentialCoolingLeakDetected (StackAlarmStatus)

***
### AlarmBatteryCoolantTemperatureHigh
#### BatteryCoolantInletTemperatureHigh (ElectricalSystem Error)
- Corvus Faults:
  - InletTemperatureHigh (StackAlarmStatus)

#### BatteryCoolantOutletTemperatureHigh (ElectricalSystem Error)
- Corvus Faults:
  - OutletTemperatureHigh (StackAlarmStatus)

***
### AlarmBatteryCoolantTemperatureSensor
#### BatteryCoolantTemperatureSensor (ElectricalSystem Error)
- Corvus Faults:
  - CoolantSensorFailure (StackAlarmStatus)

***
## ShoreChargingSystem
### AlarmShoreChargingSequenceFailed
#### ShoreChargingHighVoltageSystemNotReady (ElectricalSystem Error)
- InTech Faults:
  - HVReadyTimeout (CCLErrorNumber)
  - LostOfHvReady (CCLErrorNumber)

#### ShoreChargingInappropriateACUnlockPermisson (ElectricalSystem Error)
- InTech Faults:
  - UnlockPermissionFailure (CCLErrorNumber)
  - ACUnintendedUnlockpermisson (CCLErrorNumber)

#### ShoreChargingMissingLockPermission (ElectricalSystem Error)
- InTech Faults:
  - MissingLockPermission (CCLErrorNumber)

#### ShoreChargingMissingVehicleParameters (ElectricalSystem Error)
- InTech Faults:
  - MissingEVMaxCurrent (CCLErrorNumber)
  - MissingEVMaxVoltage (CCLErrorNumber)
  - UnknownEVSOC (CCLErrorNumber)

#### ShoreChargingNormalShutdownTimeout (ElectricalSystem Error)
- InTech Faults:
  - NormalShutdownTimeout (CCLErrorNumber)

#### ShoreChargingPermissionRevokedWhileClosingHighVoltageContactors (ElectricalSystem Error)
- InTech Faults:
  - MissingChargePermission (CCLErrorNumber)

#### ShoreChargingPlugRemovedWhileCharging (ElectricalSystem Error)
- InTech Faults:
  - PlugNotDetected (CCLErrorNumber)

***
### AlarmShoreChargingFault
#### ShoreChargingCurrentSensor (ElectricalSystem Error)
- InTech Faults:
  - UnknownChargingCurrent (CCLErrorNumber)

#### ShoreChargingDCLinkVoltageSensor (ElectricalSystem Error)
- InTech Faults:
  - UnknownVehicleVoltage (CCLErrorNumber)

#### ShoreChargingEmergencyStopActivated (ElectricalSystem Error)
- InTech Faults:
  - EmergencyDisconnectReceived (CCLErrorNumber)

#### ShoreChargingHighVoltageContactorFault (ElectricalSystem Error)
- InTech Faults:
  - HVSWTimeout (CCLErrorNumber)

#### ShoreChargingHighVoltageContactorFeedback (ElectricalSystem Error)
- InTech Faults:
  - UnknownSwitchState (CCLErrorNumber)
  - ExternalSwitchFailure (CCLErrorNumber)

#### ShoreChargingHighVoltageContactorNotOpen (ElectricalSystem Error)
- InTech Faults:
  - HVSWStartupError (CCLErrorNumber)

#### ShoreChargingHighVoltageContactorOpenedWhileCharging (ElectricalSystem Error)
- InTech Faults:
  - SwitchNotClosedWhileCharging (CCLErrorNumber)

#### ShoreChargingHighLevelCommunicationFault (ElectricalSystem Error)
- InTech Faults:
  - CommunicationIntermitted (CCLErrorNumber)
  - CMSCommunicationIntermitted (CCLErrorNumber)
  - HLCProtocolIssue (CCLErrorNumber)
  - SLACCommunicationError (CCLErrorNumber)
  - VDV261CommunicationIssue (CCLErrorNumber)
  - DutyCycleStartUpIssue (CCLErrorNumber)
  - CertificateIssue (CCLErrorNumber)

#### ShoreChargingInletVoltageSensor (ElectricalSystem Error)
- InTech Faults:
  - UnknownInletVoltage (CCLErrorNumber)

#### ShoreChargingLockFault (ElectricalSystem Error)
- InTech Faults:
  - LockingNotPossible (CCLErrorNumber)
- InTech Conditions:
  - LockFault (ShoreChargingSystem)

#### ShoreChargingLockFeedbackMeasurement (ElectricalSystem Error)
- InTech Faults:
  - LockError (CCLErrorNumber)

#### ShoreChargingLockOpenedWhileLocked (ElectricalSystem Error)
- InTech Faults:
  - LockLost (CCLErrorNumber)

#### ShoreChargingLowLevelCommunicationFault (ElectricalSystem Error)
- InTech Faults:
  - CPValueOutOfRange (CCLErrorNumber)

#### ShoreChargingPlugFault (ElectricalSystem Error)
- InTech Conditions:
  - PlugFault (ShoreChargingSystem)

#### ShoreChargingProximityPilotInvalid (ElectricalSystem Error)
- InTech Faults:
  - PPMeasuringError (CCLErrorNumber)

#### ShoreChargingReverseCurrent (ElectricalSystem Error)
- InTech Faults:
  - ReverseCurrentFlowOverLimit (CCLErrorNumber)

#### ShoreChargingWeldingDetectionSequenceFailed (ElectricalSystem Error)
- InTech Faults:
  - WeldingSequenceError (CCLErrorNumber)
  - WeldingTimeout (CCLErrorNumber)

#### ShoreChargingHighVoltageContactorsUnderconnected (ElectricalSystem Error)

***
### AlarmShoreChargingChargerIncompatible
#### ShoreChargerIncompatible (ElectricalSystem Error)
- InTech Faults:
  - EVSEIncompatible (CCLErrorNumber)

#### ShoreChargerIncompatibleMaximumVoltage (ElectricalSystem Error)
- InTech Faults:
  - MaxVoltageIncompatible (CCLErrorNumber)

#### ShoreChargerIncompatibleMinimumCurrent (ElectricalSystem Error)
- InTech Faults:
  - MinCurrentIncompatible (CCLErrorNumber)

#### ShoreChargerIncompatibleMinimumVoltage (ElectricalSystem Error)
- InTech Faults:
  - MinVoltageIncompatible (CCLErrorNumber)

#### ShoreChargingFailedToEstablishDCOnlyHighLevelCommunication (ElectricalSystem Error)
- InTech Faults:
  - MissingDCHighLevelCommunication (CCLErrorNumber)

#### ShoreChargingHighLevelCommunicationIncompatible (ElectricalSystem Error)
- InTech Faults:
  - CommnicationIncompatible (CCLErrorNumber)

***
### AlarmShoreChargingChargerFault
#### ShoreChargerCommunicationFault (ElectricalSystem Error)
- InTech Faults:
  - StopReceivedByCommunication (CCLErrorNumber)

#### ShoreChargerDeniedRestartRequest (ElectricalSystem Error)
- InTech Faults:
  - BCBNotSucessful (CCLErrorNumber)

#### ShoreChargerInitiatedShutdown (ElectricalSystem Error)
- InTech Faults:
  - S2OpenRequestReceived (CCLErrorNumber)
  - EVSEEmergencyShutdown (EVSEStatus)

#### ShoreChargerIsolationTimeout (ElectricalSystem Error)
- InTech Faults:
  - IsolationTimeout (CCLErrorNumber)

#### ShoreChargerReportsFault (ElectricalSystem Error)
- InTech Faults:
  - SECCError (CCLErrorNumber)
  - EVSEMalfunction (EVSEStatus)

#### ShoreChargerReportsIsolationFault (ElectricalSystem Error)
- InTech Faults:
  - IsolationError (CCLErrorNumber)

#### ShoreChargingMissingShoreChargerLimits (ElectricalSystem Error)
- InTech Faults:
  - MissingEVSELimits (CCLErrorNumber)

***
### AlarmShoreChargingControllerFault
#### ShoreChargeControllerSoftware (ElectricalSystem Error)
- InTech Faults:
  - UnknownStatemachineState (CCLErrorNumber)

#### ShoreChargingUnexpectedError (ElectricalSystem Error)
- InTech Faults:
  - PaymentIncompatible (CCLErrorNumber)
  - PreChargeError (CCLErrorNumber)
  - CHARGINGCANComIntermitted (CCLErrorNumber)
  - MissingCpSignal (CCLErrorNumber)
  - SignalNotAvailable (CCLErrorNumber)

#### ShoreChargingSafetyShutdownControllerCurrentDraw (ElectricalSystem Error)
- InTech Faults:
  - SafeStateOvercurrent (CCLErrorNumber)

#### ShoreChargingSafetyShutdownControllerPowerSupplyVoltageHigh (ElectricalSystem Error)
- InTech Faults:
  - SafeStateOvervoltage (CCLErrorNumber)

#### ShoreChargingSafetyShutdownControllerPowerSupplyVoltageLow (ElectricalSystem Error)
- InTech Faults:
  - SafeStateUndervoltage (CCLErrorNumber)

#### ShoreChargingSafetyShutdownControllerSetup (ElectricalSystem Error)
- InTech Faults:
  - SafeStateParamCheck (CCLErrorNumber)
  - SafeStateOutDatedBootloader (CCLErrorNumber)

#### ShoreChargingSafetyShutdownControllerSoftware (ElectricalSystem Error)
- InTech Faults:
  - SafeStateApplStateError (CCLErrorNumber)
  - SafeStateSafetySupervisor (CCLErrorNumber)

#### ShoreChargingSafetyShutdownControllerTemperatureHigh (ElectricalSystem Error)
- InTech Faults:
  - SafeStatePlatformOvertemperature (CCLErrorNumber)

#### ShoreChargingSafetyShutdownVesselControllerComms (ElectricalSystem Error)
- InTech Faults:
  - SafeStateE2EProtectionCRC (CCLErrorNumber)
  - SafeStateE2EProtectionSEQ (CCLErrorNumber)

***
### AlarmShoreChargingControllerComms
#### ShoreChargeControllerToVehicleCommunicationsLost (ElectricalSystem Error)
- InTech Faults:
  - VCUCANComIntermitted (CCLErrorNumber)
- InTech Conditions:
  - NoComms (ShoreChargingSystem)

***
### AlarmShoreChargingSafetyShutdown
#### ShoreChargingSafetyShutdownUnspecified (ElectricalSystem Error)
- InTech Conditions:
  - InSafeStateWithNoRecognisedError (ShoreChargingSystem)

#### ShoreChargingSafetyShutdownChargePilot (ElectricalSystem Error)
- InTech Faults:
  - SafeStateCPPlugCtrl (CCLErrorNumber)

#### ShoreChargingSafetyShutdownDCTemperatureSensor (ElectricalSystem Error)
- InTech Faults:
  - SafeStateTempCtrl (CCLErrorNumber)

#### ShoreChargingSafetyShutdownEmergencyStopActivated (ElectricalSystem Error)
- InTech Faults:
  - SafeStateEmergencyDisconnect (CCLErrorNumber)

#### ShoreChargingSafetyShutdownHardwareInterlock (ElectricalSystem Error)
- InTech Faults:
  - SafeStateInterlockCtrl (CCLErrorNumber)

#### ShoreChargingSafetyShutdownHighVoltageContactor (ElectricalSystem Error)
- InTech Faults:
  - SafeStateSwitchCtrl (CCLErrorNumber)

#### ShoreChargingSafetyShutdownLock (ElectricalSystem Error)
- InTech Faults:
  - SafeStateInletCtrl (CCLErrorNumber)

#### ShoreChargingSafetyShutdownPlugRemoved (ElectricalSystem Error)
- InTech Faults:
  - SafeStateNoPlugWhileCharging (CCLErrorNumber)

#### ShoreChargingSafetyShutdownPotentiallyUnlockedPlugWithHighVoltageContactorsClosed (ElectricalSystem Error)
- InTech Faults:
  - SafeStateNoLockWhileHV (CCLErrorNumber)

#### ShoreChargingSafetyShutdownReverseCurrent (ElectricalSystem Error)
- InTech Faults:
  - SafeStateNegativeCurrentWhileCharging (CCLErrorNumber)

#### ShoreChargingSafetyShutdownTemperatureHigh (ElectricalSystem Error)
- InTech Faults:
  - SafeStateOvertemp (CCLErrorNumber)

***
### AlarmShoreChargeController24VSupplyRedundancy
#### ShoreChargeController24VSupplyRedundancy (ElectricalSystem Error)
- Danfoss Faults:
  - ECSShoreChargingRedundantPowerSupplyFailure (ECSWarningWord1)

***
### AlarmShoreChargingTemperatureSensor
#### ShoreChargingACTemperatureSensor (ElectricalSystem Error)
- InTech Faults:
  - UnknownACTemperature (CCLErrorNumber)

#### ShoreChargingDCTemperatureSensor (ElectricalSystem Error)
- InTech Faults:
  - UnknownDCTemperature (CCLErrorNumber)

#### DCLinkShoreChargingDiodeTemperatureSensor (ElectricalSystem Error)
- Danfoss Faults:
  - Diode0CoolingModuleSignalInvalid (IOWarningWord1)
  - Diode1CoolingModuleSignalInvalid (IOWarningWord2)
  - Diode2CoolingModuleSignalInvalid (IOWarningWord2)
  - Diode3CoolingModuleSignalInvalid (IOWarningWord2)

***
### WarnShoreChargingTemperatureHigh
#### DCLinkShoreChargingDiodeTemperatureHighWarning (ElectricalSystem Error)
- Danfoss Faults:
  - DiodeOverTemperature (ECSWarningWord1)

***
### AlarmShoreChargingTemperatureHigh
#### ShoreChargingPlugTemperatureHigh (ElectricalSystem Error)
- InTech Faults:
  - TemperatureToHigh (CCLErrorNumber)

#### DCLinkShoreChargingDiodeTemperatureHigh (ElectricalSystem Error)
- Danfoss Faults:
  - DiodeOverTemperature (ECSFault)

***

# Errors without any Notification
Check hand-coded Notification Controller Data to confirm
#### DEPRECATEDElectricalControlSystemConnection (ElectricalSystem Error)

#### DEPRECATEDElectricalControlSystemComms (ElectricalSystem Error)

#### DEPRECATEDElectricalControlSystemTimeout (ElectricalSystem Error)

#### DEPRECATEDBatterySystemControllerConnection (ElectricalSystem Error)

#### DEPRECATEDBatterySystemControllerComms (ElectricalSystem Error)

#### DEPRECATEDPropulsionInverterLowVoltagePowerLimit (ElectricalSystem Error)

#### DEPRECATEDVesselModeResetToOffFailed (ElectricalSystem Error)

#### DEPRECATEDVesselModeCommandToElectricFailed (ElectricalSystem Error)

#### DEPRECATEDVesselModeResetToElectricFailed (ElectricalSystem Error)

#### DEPRECATEDVesselModeCommandToHybridFailed (ElectricalSystem Error)

#### DEPRECATEDVesselModeResetToHybridFailed (ElectricalSystem Error)

#### DEPRECATEDVesselModeCommandToDieselElectricFailed (ElectricalSystem Error)

#### DEPRECATEDVesselModeResetToDieselElectricFailed (ElectricalSystem Error)

#### InternalPower (ElectricalSystem Error)
- AVX3 Faults:
  - PowerInternal3V3 (ESIUControlInterfaceFault)
  - PowerInternal5V (ESIUControlInterfaceFault)
  - PowerInternal3V3 (ESIUBusGuardianFault)
  - PowerInternal3V3E (ESIUBusGuardianFault)
  - PowerInternal5V (ESIUBusGuardianFault)

#### LeaderRedundancy (ElectricalSystem Error)
- AVX3 Faults:
  - ControlInterfacePeer (ESIUControlInterfaceFault)

#### SourceRedundancy (ElectricalSystem Error)
- AVX3 Faults:
  - SourceRedundancy (ESIUControlInterfaceFault)

#### PropulsionInverterInLocalControl (ElectricalSystem Error)
- XCP Faults:
  - PropulsionInverterLocalControl (ElectricPropulsionFault)
- Danfoss Faults:
  - LocalControl (V1ConverterStatus)
  - LocalControl (PropulsionInverterStatus)


--------------------------------------
> Automagically generated
>
> Generator:
>     BuildTools/CodeGen/ErrorAndNotificationsGen/Source/ErrorAndNotificationsGen.py
> XML Model:
>     BuildTools/CodeGen/ErrorAndNotificationsGen/Source/ErrorAndNotificationsCodeModel.py
> Generator Command Line:
>     -t ../Common/Templates/ErrorsAndNotifications.md.tmpl -o Source/Generated/ErrorsAndNotifications.md -d ../../Platform/AVX3Types/Definitions/Types.xml,../../Platform/HJTypes/Definitions/Types.xml,../../Platform/XCTypes/Definitions/Types.xml ../../Platform/AVX3NotificationDefinitions/ElectricalSystemErrorsAndNotifications.xml
