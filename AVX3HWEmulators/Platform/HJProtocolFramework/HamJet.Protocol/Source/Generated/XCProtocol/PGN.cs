/// PGN definition for XC Protocol.
/// Protocol Version = 1.5
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolGen.py
/// XML Model:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolCodeModel.py
/// Generator Command Line:
///     -t ../../Platform/BaseProtocol/Templates/PGN.cs.tmpl -o /mnt/c/Development/AVX3-Linux-Simulation-BdP3/AVX3HWEmulators/Platform/HJProtocolFramework/HamJet.Protocol//Source/Generated/XCProtocol/PGN.cs -d ../../Platform/XCTypes/Definitions/Types.xml Definitions/Protocol.xml
///


// Defines

// Types

namespace HamJet.Protocols.XCProtocol
{

/// All of the parameter group numbers.
public enum PGNumber : uint
{
    //_________________________CONTROL_________________________
    // PGNs that describe the state of control in the system.
    // : 0xff00
    PGNSystemStatus = 65280,
    // This message represents the state of an External Control Interface.
    //                 This message is used by an external controller to detect the current control state and to help during transfer.: 0xff01
    PGNExternalControlInterface = 65281,
    // Describes the state of the autopilot. Does not describe if the autopilot is currently in control.: 0xff02
    PGNAutopilotStatus = 65282,

    //_________________________WATERJET_________________________
    // PGNs that describe the state of the waterjet steering, reverse, and other units fitted to the waterjet.
    // : 0xff03
    PGNWaterjetSteeringStatus = 65283,
    // : 0xff04
    PGNWaterjetReverseStatus = 65284,
    // Represents the state of the thrust bearing on the waterjet.: 0xff05
    PGNThrustBearing = 65285,
    // : 0xff06
    PGNHydraulicPowerUnit = 65286,
    // Represents the state of the module controlling the waterjet.: 0xff07
    PGNWaterjetControllerStatus = 65287,

    //_________________________TRANSMISSION_________________________
    // PGNs that describe the state of the transmission, including the transmission gear and shaft.
    // : 0xff08
    PGNTransmissionStatus = 65288,
    // : 0xff09
    PGNShaftStatus = 65289,

    //_________________________ENGINE_________________________
    // PGNs that describe the state of the engine, including the speed and any interlocks.
    // Describes the state of an engine.: 0xff0a
    PGNEngineStatus = 65290,
    // Describes the state of the module controlling the engine.: 0xff0b
    PGNEngineControllerStatus = 65291,
    // Describes the state of a power supply into one module.: 0xff0c
    PGNSupplyStatus = 65292,

    //_________________________ALARMS_________________________
    // PGNs that describe the alarms in the system including states, severities, and visible text.
    // The alarm message represents one alarm on one module. An alarm is uniquely identified by the combination
    //                 of source module, code, sub-code, and origin.
    //                 Only one alarm with that combination may exist at any one time.: 0xff0d
    PGNAlarm = 65293,
    // The text of the alarm in an appropriate form to show the operator.
    //                 The text may be different for a different code, sub-code, source address, or origin.
    //                 The module will provide text in only one language. It is the responsibility of the external
    //                 controller to translate this into the appropriate language for the operator.: 0xff0e
    PGNAlarmText = 65294,

    //_________________________DEMAND_________________________
    // Controls the steering nozzle position.: 0xff0f
    PGNWaterjetSteeringDemand = 65295,
    // Controls the reverse duct position.: 0xff10
    PGNWaterjetReverseDemand = 65296,
    // Controls the engine throttle.: 0xff11
    PGNEngineDemand = 65297,
    // Controls the Idle RPM for all Engines.: 0xff1c
    PGNIdleRPMDemand = 65308,
    // Controls the overall thrust on the boat by appropriately setting the
    //                 steering, reverse, and throttle positions on all engines and waterjets.
    // 
    //                 The vessel thrust demand is limited to the manoeuvring thrust envelope intended
    //                 for low speed manoeuvring of the vessel.
    // 
    //                 This thrust may be an approximation, may be non-linear, and may require
    //                 calibration of the vessel at commissioning time. Contact your HamiltonJet
    //                 representative for details on the implementation and your vessel.: 0xff12
    PGNVesselThrustDemand = 65298,
    // Controls the gear on a transmission. The gear may not change if the interlocks are present.: 0xff13
    PGNTransmissionDemand = 65299,
    // Represents the requested state of transfer and the intended control
    //                 location. Sent by the external controller to take control, lock, and to engage and
    //                 disengage the autopilot.
    // 
    //                 An interlock may stop control from transferring. The external system should monitor
    //                 the `Transfer detail` field in the External Control Interface message for the deny
    //                 reason.: 0xff14
    PGNTransferDemand = 65300,

    //_________________________OTHER_________________________
    // Acknowledges an alarm. Sent by the external controller.
    //                 If sent to the global address, acknowledges all alarms of this code and sub code.: 0xff15
    PGNAlarmAcknowledge = 65301,
    // Represents the current state of a control set from a defined operating position.: 0xff3c
    PGNControlSetFeedback = 65340,

    //_________________________ADVANCED CONTROLS_________________________
    // This message describes the state of the Advanced Control.: 0xff17
    PGNAdvancedControlStatus = 65303,
    // This message outputs the errors in the internal control loop.: 0xff18
    PGNAdvancedControlErrors = 65304,
    // This message outputs the dynamic information from the GPS.: 0xff19
    PGNAdvancedControlGPSDynamics = 65305,
    // This message outputs the information from the GPS.: 0xff1a
    PGNAdvancedControlGPSPositionAndAccuracy = 65306,
    // Enable Advanced Control modes.: 0xff1b
    PGNAdvancedControlDemand = 65307,
    // This message outputs the information from the vessel controller.: 0xff25
    PGNVesselHeadingAndVelocityStatus = 65317,
    // Controls the vessel heading and velocity demand.: 0xff39
    PGNVesselHeadingAndVelocityDemand = 65337,
    // Controls the vessel heading and surge thrust demand.: 0xff3a
    PGNVesselHeadingAndSurgeThrustDemand = 65338,
    // Controls the vessel velocity and yaw thrust demand.: 0xff3b
    PGNVesselYawThrustAndVelocityDemand = 65339,

    //_________________________ELECTRICAL SYSTEM_________________________
    // Demands for the mode and RPM specific electric machine.: 0xff3d
    PGNElectricMachineDemand = 65341,
    // Feedback for a specific electric machine.: 0xff3e
    PGNElectricMachineFeedback = 65342,
    // : 0xff3f
    PGNElectricalSystemFaults = 65343,
    // : 0xff40
    PGNElectricPropulsionFaults = 65344,
    // : 0xff41
    PGNEnergyStorageSystemStatus = 65345,
    // Demands for the mode and RPM specific electric machine.: 0xff42
    PGNElectricMachineDemandFlagBased = 65346,
    // Feedback for a specific electric machine.: 0xff43
    PGNElectricMachineFeedbackFlagBased = 65347,
    // Reports the status of an electrical system's DC-Link. This is reported for each DC-Link on the vessel,
    //                 which can be maximum of one per electrical system.: 0xff44
    PGNDCLinkStatus = 65348,
    // Reports the overall operational status of a Genset (Generator Set), output loading, and faults.
    //                 The Genset instance within the electrical system is specified in the "Genset" field.: 0xff45
    PGNGensetStatus = 65349,
    // Reports the operational status of a Genset's engine, its speed, and faults.: 0xff46
    PGNGensetEngineStatus = 65350,
    // Reports the operational status of a Genset's electric machine, its fault status, and temperatures.: 0xff47
    PGNGensetElectricMachineStatus = 65351,
    // Reports the operational status of an electrical system's Battery System, its fault status, and state of charge.: 0xff48
    PGNBatterySystemStatus = 65352,
    // Reports the power of a Battery System, and also its available charge and discharge powers.: 0xff49
    PGNBatterySystemPowerStatus = 65353,
    // Reports the temperature and humidity of a Battery System's environment, i.e., the battery space.: 0xff4a
    PGNBatterySystemEnvironmentStatus = 65354,
    // Reports a Battery String Group's operational status, fault status, and electrical status.
    //                 A Battery String Group is a collection of battery strings connected in parallel, with a DC/DC converter
    //                 to connect to the DC-Link.: 0xff4b
    PGNBatteryStringGroupStatus = 65355,
    // Reports the status of the filter attached to the Battery String Group's DC/DC converter.
    //                 A Battery String Group's filter typically contains 3 physical windings, named U, V, and W. These are
    //                 reported in the associated fields.
    //                 A Battery String Group is a collection of battery strings connected in parallel, with a DC/DC converter
    //                 to connect to the DC-Link.: 0xff4c
    PGNBatteryStringGroupFilterStatus = 65356,
    // Reports the status of a Battery String including: operational status, disconnector state, fault status,
    //                 local control status, state of charge, and cell balancing state.: 0xff4d
    PGNBatteryStringStatus = 65357,
    // Reports the electrical status of a Battery String including: Voltage, Current, and Power.: 0xff4e
    PGNBatteryStringElectricalStatus = 65358,
    // Reports the Battery String's Cell Voltage status.: 0xff4f
    PGNBatteryCellVoltages = 65359,
    // Reports the Battery String's Cell status.: 0xff50
    PGNBatteryCellStatus = 65360,
    // Reports the operational status of a House Load attached to an electrical system.
    //                 Also reports its fault status, local control status, and its input (DC-Link) Voltage.: 0xff51
    PGNHouseLoadStatus = 65361,
    // Reports a House Load's electrical status including: AC Voltage, Output Power, Output Current, and Frequency.: 0xff52
    PGNHouseLoadFeedback = 65362,
    // Reports the status of a House Load's transformer and filter, including: fault status, winding temperatures, and filter temperature.
    //                 A House transformer typically has 3 windings, named U, V, and W.: 0xff53
    PGNHouseLoadTransformerStatus = 65363,
    // Reports the overall status of all Shore Charging systems within the electrical system.: 0xff54
    PGNShoreChargingSystemStatus = 65364,
    // Reports the status of a Shore Charging Inlet within an electrical system. Includes the plug state,
    //                 charge state, disconnector state, and fuse state.: 0xff55
    PGNShoreChargingInletStatus = 65365,
    // Reports the electrical state of a Shore Charging Inlet within an electrical system.: 0xff56
    PGNShoreChargingInletElectricalStatus = 65366,
    // Reports the temperature state of a Shore Charging Inlet within an electrical system.: 0xff57
    PGNShoreChargingInletTemperatureStatus = 65367,
    // Reports the operational status of an Electric Converter within an electrical system.
    //                 An Electric Converter generically refers to a variety of devices.
    //                 The specific function is identified in the Function field.: 0xff58
    PGNElectricConverterStatus = 65368,
    // Reports the overall status of the Electrical System.: 0xff59
    PGNHighVoltagePowerSystemStatus = 65369,
    // Reports the Demand (control set point) values provided to the powertrain's control system.: 0xff5a
    PGNHybridPowertrainDemand = 65370,
    // Reports the state of a Hybrid Powertrain.: 0xff5b
    PGNHybridPowertrainStatus = 65371,
    // Reports the maximum available RPM value for each Propulsion-Line mode.
    //                 Modes that are not available will be set to NotFitted.: 0xff5c
    PGNHybridPowertrainModeLimits = 65372,
    // Reports the overall RPM limits of the Propulsion-Line.: 0xff5d
    PGNHybridPowertrainLimits = 65373,
    // Reports the operational status of a Propulsion-Line's Electric Machine. Also reports its fault status and load percentage.: 0xff5e
    PGNElectricMachineStatus = 65374,
    // Reports the temperature of a Propulsion-Line's Electric Machine. Includes winding and bearing temperatures.
    //                 An Electric Machine typically contains 3 physical windings, named U, V, and W. And it typically
    //                 has two bearings, named D (drive) and N (neutral).: 0xff5f
    PGNElectricMachineTemperatures = 65375,
    // Reports the vessel's estimated remaining range in distance and time.: 0xff60
    PGNElectricRangeFeedback = 65376,
    // Vessel power mode and mode availability information for Electric and Hybrid vessels.: 0xff61
    PGNElectricAndHybridVesselStatus = 65377,
    // Electric and hybrid-specific button input for associated input to an Operator Position.: 0xff62
    PGNElectricAndHybridButtonInput = 65378,
    // Button input for associated input to an Operator Position.: 0xff63
    PGNOperatorPositionButtonInput = 65379,
    // Operator Position Alarm Status: 0xff64
    PGNOperatorPositionStatus = 65380,
    // Attempt to reset the sub-system related to an alarm.
    //                 Not supported on all systems, and may not be supported for all alarm codes.: 0xff65
    PGNSubSystemReset = 65381,
    // Reports the fault status and coolant temperature values of a stack of battery modules.: 0xff66
    PGNBatteryStackStatus = 65382,
    // Reports the Battery String's Cell Temperature status.: 0xff67
    PGNBatteryCellTemperatures = 65383,

    //_________________________ALARMS EXTENDED_________________________
    // An Error Page contains up to two (Error Code, Error Subcode) pairs. Each error is uniquely identified
    //                 by the combination of Error Code, Error Subcode, and sending address. The sending address identifies
    //                 the origin. Multiple Error Pages are sent to comprise an error list of active errors. Each unique error
    //                 only occurs once in the error list.
    //                 The encoding of the Error Code and Error Subcode depends on the sending address.
    //                 The encoding is implementation specific, and not documented here.: 0xff6e
    PGNErrorPage = 65390,

    //_________________________GENERAL_________________________
    // An invalid PGN for internal use: 0xffffff
    PGNumberInvalid = 16777215,
};

/// All of the parameter group number collection limits.
/// Must be in a separate enum 'cos C# reflection...
public enum PGNCollection : uint
{
    //_________________________CONTROL_________________________
    // PGNs that describe the state of control in the system.
    ControlStart = 65280,
    ControlEnd = 65282,

    //_________________________WATERJET_________________________
    // PGNs that describe the state of the waterjet steering, reverse, and other units fitted to the waterjet.
    WaterjetStart = 65283,
    WaterjetEnd = 65287,

    //_________________________TRANSMISSION_________________________
    // PGNs that describe the state of the transmission, including the transmission gear and shaft.
    TransmissionStart = 65288,
    TransmissionEnd = 65289,

    //_________________________ENGINE_________________________
    // PGNs that describe the state of the engine, including the speed and any interlocks.
    EngineStart = 65290,
    EngineEnd = 65292,

    //_________________________ALARMS_________________________
    // PGNs that describe the alarms in the system including states, severities, and visible text.
    AlarmsStart = 65293,
    AlarmsEnd = 65294,

    //_________________________DEMAND_________________________
    DemandStart = 65295,
    DemandEnd = 65300,

    //_________________________OTHER_________________________
    OtherStart = 65301,
    OtherEnd = 65340,

    //_________________________ADVANCED CONTROLS_________________________
    AdvancedControlsStart = 65303,
    AdvancedControlsEnd = 65339,

    //_________________________ELECTRICAL SYSTEM_________________________
    ElectricalSystemStart = 65341,
    ElectricalSystemEnd = 65383,

    //_________________________ALARMS EXTENDED_________________________
    AlarmsExtendedStart = 65390,
    AlarmsExtendedEnd = 65390,

};

}
// namespace HamJet.Protocols.XCProtocol
