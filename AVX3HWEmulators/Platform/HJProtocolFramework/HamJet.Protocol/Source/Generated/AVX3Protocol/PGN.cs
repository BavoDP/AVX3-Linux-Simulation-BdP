/// PGN definition for AVX3 Protocol.
/// Protocol Version = 0.0
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolGen.py
/// XML Model:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolCodeModel.py
/// Generator Command Line:
///     -t ../../Platform/BaseProtocol/Templates/PGN.cs.tmpl -o /mnt/c/Development/AVX3-Linux-Simulation-BdP3/AVX3HWEmulators/Platform/HJProtocolFramework/HamJet.Protocol//Source/Generated/AVX3Protocol/PGN.cs -d ../../Platform/AVX3Types/Definitions/Types.xml,../../Platform/HJTypes/Definitions/Types.xml,../../Platform/XCTypes/Definitions/Types.xml,../../Platform/NMEA0183Types/Definitions/Types.xml Definitions/Protocol.xml
///


// Defines

// Types

namespace HamJet.Protocols.AVX3Protocol
{

/// All of the parameter group numbers.
public enum PGNumber : uint
{
    //_________________________VESSEL CONTROL_________________________
    // Control-Related Analogue Parameter messages (0xFF00 - 0xFF1F)
    // DEPRECATED ControlSync
    //                 The original Control Sync last used by Package 13
    //                 Sent by a VCU at a certain rate to synchronise all vital control messages.
    //                 Functions as a request to immediately send all vital control messages:
    //                 Inputs, Demands, Outputs and Feedbacks.
    //                 Will cause messages sent at a lower rate to be sent at a faster one
    //                 determined by the VCU.
    //                 Will cause messages already sent at the faster rate to send at the same rate, but in
    //                 a burst immediately following this message.
    //                 Parameter Pairs allow commanding of selected fields when overridden - e.g. 'Control Mode': 0xff00
    PGNDEPRECATEDControlSync = 65280,
    // Propulsion-Line outputs.
    //                 Sets the output for the Steering and Reverse, Throttle, and Gearbox for a single Propulsion-Line.: 0xff01
    PGNDEPRECATEDPropulsionLineOutput = 65281,
    // Backup System Propulsion demands.
    //                 When Backup system is in control, sets the demand for the Gearbox,
    //                 Steering, Reverse and Throttle for a single Propulsion-Line specified
    //                 by Position.
    //                 Throttle Inc-Dec is used to drive the Primary/Secondary throttles,
    //                 while Throttle Increment and Throttle Decrement are used to drive the
    //                 Throttle Inc/Dec hardware directly.: 0xff02
    PGNBackupPropulsionDemand = 65282,
    // Remote System Propulsion demands.
    //                 When Remote system is in control, sets the demand for the Gearbox,
    //                 Steering, Reverse and Throttle for a single Propulsion-Line specified
    //                 by Location.: 0xff03
    PGNRemotePropulsionDemand = 65283,
    // The propulsion feedback used for control.
    //                 Broadcasts the feedback from the Gearbox, Steering, Reverse and Throttle that was
    //                 used for control for a single propulsion-line specified by location.: 0xff04
    PGNDEPRECATEDPropulsionControlFeedback = 65284,
    // DEPRECATED propulsion feedback used for indication used before package 17
    //                 Broadcasts the feedback from the Gearbox, Steering, Reverse and Shaft Speed that is
    //                 to be used for indication for a single propulsion-line specified by location.: 0xff05
    PGNDEPRECATEDPropulsionIndicationFeedback = 65285,
    // Jet feedback.
    //                 Broadcasts the feedback from the Steering and Reverse sensors for a single jet.: 0xff06
    PGNDEPRECATEDJetFeedback = 65286,
    // The inputs used to control the motion of the vessel: 0xff07
    PGNControlInput = 65287,
    // Remote System button state message. Designed to be sent by different units, with room for up to
    //                 4 Buttons with hard-coded functions depending on Unit Type, and an optional 5 Bound Buttons with Function specified individually.
    //                 Bound Buttons with the "SDU Soft Button" Function are indexed left to right.: 0xff08
    PGNDEPRECATEDRemoteButtonInput = 65288,
    // Activation and Steering input from the Autopilot: 0xff09
    PGNAutopilotInput = 65289,
    // Steering feedback from the VCUControl.
    //                 Note that the Steering Input is not the Demand.
    //                 Adjustments and Parameters are not applied to it.
    //                 It is set to NotFitted if the In Control Set is not a Standard Helm.
    //                 When the Autopilot is Engaged, it will reflect the Autopilot
    //                 Steering Input rather than the Helm.: 0xff0a
    PGNAutopilotFeedback = 65290,
    // Remote System Propulsion demands.
    //                 When Remote system is in control, sets the demand for the Gearbox and
    //                 required, X and Y thrusts for a single Propulsion-Line specified
    //                 by Position.
    //                 X and Y thrusts expressed as +/-100 %, scaled to the jet thrust
    //                 allocation envelope. Positive X scaled by AheadMax, Negative X scaled
    //                 by AsternMax and Y scaled by SwayMax: 0xff0b
    PGNDEPRECATEDRemotePropulsionVectorDemand = 65291,
    // The propulsion feedback used for control.
    //                 Broadcasts the feedback from the Gearbox and the X and Y thrusts derived from the Jet
    //                 Model that was used for control for a single propulsion-line specified by location.
    //                 X and Y thrusts expressed as +/-100 %, scaled to the jet thrust
    //                 allocation envelope. Positive X scaled by AheadMax, Negative X scaled
    //                 by AsternMax and Y scaled by SwayMax: 0xff0c
    PGNDEPRECATEDPropulsionVectorControlFeedback = 65292,
    // The current capability for vessel vector control.
    //                 Currently gives the thrust scaling-factor, which is the scaling
    //                 factor applied to the last vessel vector input to keep the demanded
    //                 jet thrusts within the jet thrust envelopes.
    //                 PENDING: May wish to send the vessel thrust allocation envelope too.: 0xff0d
    PGNVesselVectorControlCapability = 65293,
    // The vessel thrust vector feedback in terms of Surge, Sway and Yaw,
    //                 expressed as +/-100 %, relative to the current vessel thrust allocation envelope.: 0xff0e
    PGNVesselVectorFeedback = 65294,
    // The inputs used to control the motion of the vessel
    //                 in terms of Surge, Sway and Yaw, expressed as +/-100 %, relative to the
    //                 vessel thrust allocation envelope.: 0xff0f
    PGNVesselControlInput = 65295,
    // The current velocity in the vessel-axis at the given frame reference in absolute terms.: 0xff10
    PGNVesselVelocityFeedback = 65296,
    // The current acceleration of the vessel in absolute terms.: 0xff11
    PGNVesselAccelerationFeedback = 65297,
    // Local Propulsion demands.
    //                 When Local is in control, sets the demand for the Gearbox,
    //                 Steering, Reverse and Throttle for a single Propulsion-Line specified
    //                 by Location.
    //                 Throttle Inc-Dec is used to drive the Primary/Secondary throttles,
    //                 while Throttle Increment and Throttle Decrement are used to drive the
    //                 Throttle Inc/Dec hardware directly.: 0xff12
    PGNLocalPropulsionDemand = 65298,
    // This PG is commanded to the leading Vessel Controller to attempt to start a lamp test on the specified Control Station for the specified Duration.
    //                 A zero Duration may be commanded to cancel a Lamp Test that is currently in progress.
    //                 A maximum of three lamp tests can be conducted concurrently - the 4th will be denied with a 'CurrentlyUnavailable': 0xff13
    PGNLampTest = 65299,
    // ControlSync 2
    //                 Sent by a Vessel Controller at a certain rate to synchronise all vital control messages.
    //                 Functions as a request to immediately send all vital control messages:
    //                 Inputs, Demands, Outputs and Feedbacks.
    //                 Will cause messages sent at a lower rate to be sent at a faster one determined by the Vessel Controller.
    //                 Will cause messages already sent at the faster rate to send at the same rate, but in a burst immediately following this message.
    //                 Parameter Pairs allow commanding of selected fields when overridden - e.g. 'Control Mode': 0xff14
    PGNControlSync = 65300,
    // Remote System button state message. Designed to be sent by different units, with room for up to
    //                 4 Buttons with hard-coded functions depending on Unit Type, and an optional 5 Bound Buttons with Function specified individually.
    //                 Bound Buttons with the "SDU Soft Button" Function are indexed left to right.: 0xff15
    PGNRemoteButtonInput = 65301,
    // : 0xff16
    PGNNorthEastVelocity = 65302,
    // : 0xff17
    PGNRollPitchYawAngles = 65303,
    // : 0xff18
    PGNRollPitchYawVelocities = 65304,
    // : 0xff19
    PGNGeographicCoordinates = 65305,
    // Reports the Remote Backup Button Input state when the function is available.: 0xff1a
    PGNRemoteBackupButtonInput = 65306,
    // Sets the Mode, RPM, Power, and Torque for a single Electric Machine.
    //                 Note only ONE of RPM, Power, and Torque should be set to a non-NotFitted
    //                 value at a time, depending on the Mode.
    //                 May also be used by the Support Tool to command the output.: 0xff1b
    PGNElectricMachineOutput = 65307,
    // Reports the current Mode, Power, Torque and RPM of a single Electric Machine.: 0xff1c
    PGNElectricMachineFeedback = 65308,
    // The propulsion feedback used for indication.
    //                 Broadcasts the feedback from the Steering, Reverse, Jet Shaft Speed and Engine Speed to be used for indication
    //                 for a single propulsion-line corresponding to the bound location of the sender.: 0xff1d
    PGNPropulsionIndicationFeedback = 65309,
    // The propulsion feedback used for control.
    //                 Broadcasts the feedback from the Gearbox, Steering, Reverse and Throttle that is used for control
    //                 for a single propulsion-line corresponding to the bound location of the sender.: 0xff1e
    PGNPropulsionControlFeedback = 65310,
    // The propulsion feedback used for control.
    //                 Broadcasts the feedback from the Gearbox and the X and Y thrusts derived from the Jet
    //                 Model that was used for control for a single propulsion-line specified by location.
    //                 X and Y thrusts expressed as +/-100 %, scaled to the jet thrust
    //                 allocation envelope. Positive X scaled by AheadMax, Negative X scaled
    //                 by AsternMax and Y scaled by SwayMax: 0xff1f
    PGNPropulsionVectorControlFeedback = 65311,
    // The last PGN in VESSEL CONTROL collection should never exceed 65311.

    //_________________________INDICATION_________________________
    // Messages used for Indication only (0xFF20 - 0xFF2F)
    // The Illumination Level for all Areas: 0xff20
    PGNAreaIllumination = 65312,
    // Alert State message.
    //                 Sets the state of the Alerts on all Control Sets in all Operating Positions in a Control Station: 0xff21
    PGNDEPRECATEDAlertIndication = 65313,
    // An Input for a change in Illumination: 0xff22
    PGNIlluminationInput = 65314,
    // Indicates the availability state of the Inputs for Remote Control Set.: 0xff23
    PGNRemoteAvailabilityIndication = 65315,
    // Sent by the VCU to list currently running station Lamp Tests.
    //                 This PG is only sent when a Lamp Test is underway.
    //                 Currently the system is limited to 3 concurrent Lamp Tests (due to BIU current draw
    //                 on the backup buses), but this PG contains up to 4 for future expansion.: 0xff24
    PGNLampTestIndication = 65316,
    // Alert State message.
    //                 Sets the state of the Alerts on all Control Sets in all Operating Positions in a Control Station: 0xff25
    PGNAlertIndication = 65317,
    // Message used to broadcast, command and request the counters for each propulsion-line.: 0xff26
    PGNPropulsionLineCounters = 65318,
    // Message used to broadcast, command and request counters for a specific electrical system.: 0xff27
    PGNElectricalSystemCounters = 65319,
    // The last PGN in INDICATION collection should never exceed 65327.

    //_________________________VESSEL CONTROL 2_________________________
    // Even more Control-Related Analogue Parameter messages (0xFF30 - 0xFF3F)
    // Linear Propulsion-Line outputs.
    //                 Sets the linear output for the Steering and Reverse; Throttle output; and Gearbox for a single Propulsion-Line.
    //                 DEPRECATED (2023-BoostJet) - replaced with a version without some slow-rate fields (Gearbox, Shaft Engagement, Open-Loop, etc.).: 0xff30
    PGNDEPRECATEDLinearPropulsionLineOutput = 65328,
    // System-level Electrical System control demands from the remote system.: 0xff31
    PGNRemoteElectricalSystemDemand = 65329,
    // Linear Jet feedback.
    //                 Broadcasts the linear feedback from the Steering and Reverse sensors for a single jet.: 0xff32
    PGNLinearJetFeedback = 65330,
    // Message sent by the leading Vessel Controller.
    //                 This is sent 4 times at 50ms interval on change of the parameter key (i.e. parameter transaction commit)
    //                 and then at 10s intervals.: 0xff33
    PGNVesselParameterStatus = 65331,
    // : 0xff34
    PGNOperatorHMIButtonInput = 65332,
    // Gives the thrust scaling-factor, which is the scaling factor applied to the last propulsion vector input
    //                 to keep the demanded jet thrusts within the allowable restrictions.
    //                 Restrictions include (but not limited to) Reverse Duct Throttle Inhibit and Reverse Duct Throttle Protection.
    //                 Also includes Steering and Reverse Outputs in +/-100% Bipolar form.
    //                 Also includes the current linear throttle output (0-100%), after applying any limits.: 0xff35
    PGNPropulsionControlResponse = 65333,
    // Button input message sent by Primary Hybrid SDU Console nodes, which have buttons bound to hybrid modes: 0xff36
    PGNHybridButtonInput = 65334,
    // Sets the Mode and Throttle Output for a single Externally-controlled Hybrid Propulsion-Line.
    //                 Equivalent of 'Electric Machine Output' for externally-controlled Electric Machines.
    //                 NOTE that Shaft-Engagement state is available directly from 'Linear Propulsion-Line Output'.: 0xff37
    PGNExternalHybridOutput = 65335,
    // Reports the current Mode, Mode Availability, and RPM of a single Externally-controlled Hybrid Propulsion-Line.
    //                 Equivalent of 'Electric Machine Feedback' for externally-controlled Electric Machines.: 0xff38
    PGNExternalHybridFeedback = 65336,
    // (Remote System) Bow Thruster demands.
    //                 When Remote system is in control, sets the thrust demand for Bow Thruster(s).: 0xff39
    PGNBowThrusterDemand = 65337,
    // Reports the current Thrust, RPM, and State of a single Bow Thruster.: 0xff3a
    PGNBowThrusterFeedback = 65338,
    // Reports sensor status of the bow thruster.: 0xff3b
    PGNBowThrusterSensorStatus = 65339,
    // Vessel-level control of JETfighter Modes for ALL Propulsion-Lines.: 0xff3c
    PGNFiFiDemand = 65340,
    // The inputs used to control things other than the motion of the vessel (E.g. JETfighter): 0xff3d
    PGNSecondaryControlInput = 65341,
    // Linear Propulsion-Line outputs.
    //                 Sets the linear output for the Steering and Reverse; and Throttle output for a single Propulsion-Line.: 0xff3e
    PGNLinearPropulsionLineOutput = 65342,
    // Propulsion-Line outputs used for Powertrain control.
    //                 Reserved for control signals that do not change rapidly. The message is designed to be sent slow-rate-and-on-change.: 0xff3f
    PGNPowertrainOutput = 65343,
    // The last PGN in VESSEL CONTROL 2 collection should never exceed 65343.

    //_________________________STATUS_________________________
    // Messages used for Status-reporting only (0xFF40 - 0xFF5F)
    // Basic heartbeat message sent from ALL nodes.: 0xff40
    PGNHeartbeat = 65344,
    // Propulsion-Line status.
    //                 Broadcasts the mode of the propulsion-line: BACKUP, LOCAL, REMOTE, EXTERNAL, THROTTLE SHUTDOWN: 0xff41
    PGNPropulsionLineStatus = 65345,
    // SDUDisplay node-specific status.
    //                 Broadcasts the status of a SDUDisplay to a SDUConsole node, and other SDUDisplay nodes.
    //                 Note: Indicated Notification has been DEPRECATED here and moved to a new IndicatedNotification PG.
    //                 Note 2: Deprecating this PG will break button availability indication if the SDUConsole is updated
    //                 before the SDUDisplay, and vice-versa, but currently the buttons do still work.
    //                 If plans change towards deprecating this again, this interaction should be tested.: 0xff42
    PGNSDUDisplayStatus = 65346,
    // Jet Status Message: 0xff43
    PGNJetOilStatus = 65347,
    // Supply Status Message: 0xff44
    PGNSupplyStatus = 65348,
    // Now UN-USED!!! System credentials message: 0xff45
    PGNDEPRECATEDSystemCredentials = 65349,
    // Message sent by PCUPropulsionLine on its local
    //                 PropulsionLine bus only to advertise the identity of the local PCU.: 0xff46
    PGNLocalUnitIdentity = 65350,
    // Message sent by Dual-Redundant Leaders to their Peers.: 0xff47
    PGNLeadershipStatus = 65351,
    // Now UN-USED!!! Was used for Three Axis Gain - but that's now an Adjustment.
    //                 If we ever need a 'Vessel Control Status' message we should probably create a new one
    //                 to avoid any confusion with this obsolete PG.
    //                 OR we can re-use this one after a suitable mourning period has passed...: 0xff48
    PGNDEPRECATEDVesselControlStatus = 65352,
    // ACU reports the status of Vessel Position Set-point: 0xff49
    PGNAdvancedControlsSetpointStatus = 65353,
    // ACU reports the status of GPS: 0xff4a
    PGNGPSStatus = 65354,
    // : 0xff4b
    PGNAdvancedControlsLinearRateVesselControllerDetails = 65355,
    // : 0xff4c
    PGNAdvancedControlsAngularRateVesselControllerDetails = 65356,
    // : 0xff4d
    PGNSystemTime = 65357,
    // : 0xff4e
    PGNVesselStatus = 65358,
    // System credentials message: 0xff4f
    PGNSystemCredentials = 65359,
    // : 0xff50
    PGNVesselControlStatus = 65360,
    // Propulsion ESS Status. "Discharge Power" is defined as positive for power
    //                 flowing out of the ESS (discharging), and negative for energy flowing in (charging).
    //                 Used in AVX with Electric/Hybrid Interface and EHX.: 0xff51
    PGNDEPRECATEDEnergyStorageSystemStatus = 65361,
    // Electrical System Status. Used in AVX with Electric/Hybrid Interface and EHX.: 0xff52
    PGNElectricalSystemStatus = 65362,
    // Propulsion ESS Status. "Discharge Power" is defined as positive for power
    //                 flowing out of the ESS (discharging), and negative for energy flowing in (charging).
    //                 Used in AVX with Electric/Hybrid Interface and EHX.
    //                 This PG is sent by each ESIU for its own Scope. It is also sent by the vessel controller with
    //                 ElectricalSystemScope::Vessel, which contains the aggregated ESS System Status.: 0xff53
    PGNEnergyStorageSystemStatus = 65363,
    // Not used in Edison or AVX with Electric/Hybrid Interface or any released EHX variant
    //                 - may safely be modified or renamed.: 0xff54
    PGNPROVISIONALThrottleControllerDetails = 65364,
    // The last PGN in STATUS collection should never exceed 65366.

    //_________________________STATUS 2_________________________
    // : 0xff57
    PGNParametersBackupStatus = 65367,
    // Sent by a Notification Indicator (SDUDisplay), handled by SDUConsole, HRIUConsole, and XCIUControlInterface Nodes
    //                 in order to synchronise their Notification Indication with what's being displayed on the SDU Display.: 0xff58
    PGNIndicatedNotification = 65368,
    // JETfighter status and feedback for a single Propulsion-Line.: 0xff59
    PGNFFSStatus = 65369,
    // Summary of the current inputs being provided by DPIs connected to a Propulsion-Line.: 0xff5a
    PGNDirectPropulsionControlInputStatus = 65370,
    // Summary of the current outputs being provided by DPIs connected to a Propulsion-Line.: 0xff5b
    PGNDirectPropulsionControlOutputStatus = 65371,
    // The last PGN in STATUS 2 collection should never exceed 65375.

    //_________________________VESSEL CONTROL 3_________________________
    // Remote System Propulsion demands.
    //                 When Remote system is in control, sets the demand for the Gearbox and
    //                 required, X and Y thrusts for a single Propulsion-Line specified
    //                 by Position.
    //                 X and Y thrusts expressed as +/-100 %, scaled to the jet thrust
    //                 allocation envelope. Positive X scaled by AheadMax, Negative X scaled
    //                 by AsternMax and Y scaled by SwayMax: 0xff60
    PGNRemotePropulsionVectorDemand = 65376,
    // Button input message sent by SDUDisplay and XCIUExternalControlInterface nodes.
    //                 Not intended for use by SDUConsole - for Primary Hybrid SDUs, the SDUConsole sends "HybridButtonInput": 0xff61
    PGNElectricAndHybridButtonInput = 65377,
    // Indicates the available RPM range for each hybrid mode.: 0xff62
    PGNHybridModeLimits = 65378,
    // Indicates the minimum (idle) and maximum available RPM on a propulsion line.: 0xff63
    PGNPowertrainLimits = 65379,
    // Alarm Reset message. This is used to trigger a reset of the underlying fault condition,
    //                 and is different from acknowledge which is simply the operator saying they have seen the notification.
    //                 Not all notifications support resetting; Currently only Electrical System alarms do.: 0xff64
    PGNAlarmReset = 65380,
    // : 0xff65
    PGNElectricalSystemOperation = 65381,
    // Sent by Vessel Extended IO providers to the Vessel Controller.
    //             For now, this only handles a single input, which has a hard-coded function.
    //             When more Functions are added, and/or more Inputs, there is an outstanding design
    //             decision on whether to make this just an array of Input States, or to also include the
    //             Function assigned to each Input. This PG will either be deprecated or extended when that time comes.: 0xff66
    PGNVesselExtendedDigitalInput = 65382,
    // The last PGN in VESSEL CONTROL 3 collection should never exceed 65407.

    //_________________________PRIVATE BUS_________________________
    // Private-Bus ONLY (Jet-Bus; Backup; and HRIU-HRJU) messages (0xFF80 - 0xFF8F)
    // Backup System button state message: 0xff80
    PGNBackupButtonInput = 65408,
    // Propulsion-Line State message.
    //                 Broadcasts the state of a Propulsion-Line
    //                 Backup Network only message.: 0xff81
    PGNPropulsionLineIndication = 65409,
    // Backup Availability State message.
    //                 Indicates the availability state of the Backup Inputs for a Control Station.
    //                 Backup Network only message.: 0xff82
    PGNDEPRECATEDBackupAvailabilityIndication = 65410,
    // Jet Axes State
    //                 Broadcasts the state of the jet axes to BIUs so that the
    //                 state can be displayed.
    //                 Backup Network ONLY message!: 0xff83
    PGNJetAxesIndication = 65411,
    // Gearbox State message.
    //                 Sent by the PCUBackupControl node to control the state of the Gearbox State and
    //                 Availability Lamps in each BIUConsole node.: 0xff84
    PGNDEPRECATEDGearboxIndication = 65412,
    // Backup Availability State message.
    //                 Indicates the availability state of the Backup Inputs for a Control Station.
    //                 NOTE that Gearbox Input Availability is in another message.
    //                 Backup Network only message.: 0xff85
    PGNBackupAvailabilityIndication = 65413,
    // Gearbox State message.
    //                 Sent by the PCUBackupControl node to control the state of the Gearbox State and
    //                 Availability Lamps in each BIUConsole node.: 0xff86
    PGNGearboxIndication = 65414,
    // Sent by the HRIURemoteInterface node to control the indication state of a connected Joystick.: 0xff87
    PGNRemoteJoystickIndication = 65415,
    // Sent by Propulsion-Line Controllers to Extended IO providers privately on the Jet Bus: 0xff88
    PGNPropulsionLineExtendedOutput = 65416,
    // Sent by Propulsion-Line Extended IO providers to their Controllers on the Jet Bus: 0xff89
    PGNPropulsionLineExtendedDigitalInput = 65417,
    // Sent by Propulsion-Line Extended IO providers to their Controllers on the Jet Bus: 0xff8a
    PGNPropulsionLineExtendedAnalogInput = 65418,
    // Sent by Direct Propulsion Controller interfaces to their Propulsion Controllers on the Jet Bus: 0xff8b
    PGNDirectPropulsionControlDemand = 65419,
    // Sent by Propulsion Controllers to their Direct Propulsion Controller interfaces on the Jet Bus: 0xff8c
    PGNDirectPropulsionControlFeedback = 65420,
    // ControlSync for the Propulsion-Line.
    //                 Sent by a Propulsion Controller at a certain rate to synchronise all vital control messages on the Jet Bus.
    //                 Functions as a request to immediately send vital control messages: Inputs, Demands, Outputs and Feedbacks.
    //                 Will cause fast rate messages to be sent in a burst immediately following this message.
    //                 Will synchronise to the Vessel Control Sync when available; but NOTE that this currently only sends at
    //                 half the rate of that (100 ms) as that is all that is necessary.: 0xff8d
    PGNPropulsionControlSync = 65421,
    // The last PGN in PRIVATE BUS collection should never exceed 65423.

    //_________________________RUN-TIME CONFIGURATION_________________________
    // Messages used for Run-Time configuration of the System (independent of a Support Tool) (0xFF90 - 0xFF9F)
    // : 0xff90
    PGNAdjustmentsRecordStatus = 65424,
    // : 0xff91
    PGNAdjustmentsRecordPage = 65425,
    // Sent in response to request for a single Adjustment, or a request for
    //                 a change to that Adjustment. NOTE: MUST FIT IN 7 BYTES - so it can be directly
    //                 addressed back to the Requestor.: 0xff92
    PGNAdjustmentItem = 65426,
    // : 0xff93
    PGNMeasurementsStatus = 65427,
    // Sent by selected Units to describe their context within the System.
    //                 Only sent when 'Non-Operational'.: 0xff94
    PGNUnitContext = 65428,
    // Allows temporary override of certain System Attributes while a particular Station is In-Control. Sent slow-rate by Operator HMIs.: 0xff95
    PGNStationOverrides = 65429,
    // The last PGN in RUN-TIME CONFIGURATION collection should never exceed 65439.

    //_________________________HEALTH_________________________
    // Messages used for System Health reporting - Faults, Errors, and Notifications (0xFFA0 - 0xFFAF)
    // Generic Node Faults: 0xffa0
    PGNNodeFaults = 65440,
    // Error Page for Remote Error Controller: 0xffa1
    PGNRemoteErrorPage = 65441,
    // Deprecated Error Page for Propulsion-Line Error Controller: 0xffa2
    PGNDEPRECATEDPropulsionLineErrorPage = 65442,
    // Error Page for Backup Error Controller: 0xffa3
    PGNBackupErrorPage = 65443,
    // Notification message: 0xffa4
    PGNDEPRECATEDNotification = 65444,
    // Alarm Acknowledge message (may become Notification Acknowledge later): 0xffa5
    PGNDEPRECATEDAlarmAcknowledge = 65445,
    // Notification message: 0xffa6
    PGNDEPRECATED2Notification = 65446,
    // Alarm Acknowledge message (may become Notification Acknowledge later): 0xffa7
    PGNDEPRECATED2AlarmAcknowledge = 65447,
    // A description of a Unit detected to have a not "OK" Unit Status by a Unit Monitor: 0xffa8
    PGNUnitStatus = 65448,
    // Error Page for Electrical System Error Controller. Note that the structure of this message
    //                 is different from other Error pages as we need longer Error Ids and SubCodes
    //                 a very limiting for the Error ID.: 0xffa9
    PGNDEPRECATEDElectricalSystemErrorPage = 65449,
    // Extended Node Faults to cover for more faults: 0xffaa
    PGNExtendedNodeFaults = 65450,
    // Error Page for Propulsion-Line Error Controller: 0xffab
    PGNPropulsionLineErrorPage = 65451,
    // Notification message: 0xffac
    PGNNotification = 65452,
    // Alarm Acknowledge message (may become Notification Acknowledge later): 0xffad
    PGNAlarmAcknowledge = 65453,
    // Error Page for Electrical System Error Controller. Note that the structure of this message
    //                 is different from other Error pages as we need longer Error Ids and SubCodes
    //                 a very limiting for the Error ID.: 0xffae
    PGNElectricalSystemErrorPage = 65454,
    // The last PGN in HEALTH collection should never exceed 65455.

    //_________________________SUPPORT MESSAGES_________________________
    // Messages used by, or in response to, support applications (0xFFB0 - 0xFFCF)
    // Used by Support Tool to directly control the JCUControl Solenoid
    //                 Current for Axis Measurements (Dead-band and End-Stop) determination.
    //                 Only obeyed by the JCUControl when'Stopped'.
    //                 Only used by Command so always addressed to a specific Node on a Network.: 0xffb0
    PGNJetSetupCurrentOutput = 65456,
    // Used by Support Tool to directly control the PCUPropulsionLine
    //             gearbox output. Only obeyed by the PCUPropulsionLine when 'Stopped'.
    //             Only commands for between Neutral and Drive are permitted (not Backflush).
    //             Shift inhibits are checked, so the system should be bound before use.
    //             Only used by Command so always addressed to a specific Node on a Network.: 0xffb1
    PGNJetSetupGearboxOutput = 65457,
    // Used by Support Tool to directly control the MuxManager
    //             Only obeyed by nodes with a Mux when 'Stopped'.
    //             Only used by Command so always addressed to a specific Node on a Network.: 0xffb2
    PGNSetupMuxRequest = 65458,
    // Used by Support Tool to directly control the PCUPropulsionLine
    //                 Throttle output. Only obeyed by the PCUPropulsionLine when 'Stopped'.
    //                 Only used by Command so always addressed to a specific Node on a Network.: 0xffb3
    PGNPropulsionLineSetupThrottleOutput = 65459,
    // Used by Support Tool to directly control the ACUControl
    //                 Velocity input. Only obeyed by the ACUControl when in 'External Input Mode'.
    //                 Only used by Command so always addressed to a specific Node on a Network.: 0xffb4
    PGNAdvancedControlSetupVelocityInput = 65460,
    // Used by Support Tool to directly control the ACUControl
    //                 Thrust input. Only obeyed by the ACUControl when in 'External Input Mode'.
    //                 Only used by Command so always addressed to a specific Node on a Network.: 0xffb5
    PGNAdvancedControlSetupThrustInput = 65461,
    // Used by Support Tool to directly set a set point in ACUControl by
    //                 providing the offsets to the current location.
    //                 Only obeyed by the ACUControl when in 'Advanced Control External Mode'.
    //                 Only used by Command so always addressed to a specific Node on a Network.: 0xffb6
    PGNAdvancedControlSetupPositionInput = 65462,
    // Used by Support Tool to directly control the ACUControl
    //                 Thrust input, while simultaneously maintaining a fixed Yaw Velocity.
    //                 Only obeyed by the ACUControl when in 'External Input Mode'.
    //                 Only used by Command so always addressed to a specific Node on a Network.: 0xffb7
    PGNAdvancedControlSetupThrustAndYawVelocityInput = 65463,
    // Used by Support Tool to directly control the Three Axis Control Input.
    //                 Only obeyed by the VCUControl when in ThreeAxisExternal control mode.
    //                 Only used by Command so always addressed to a specific Node on a Network.: 0xffb8
    PGNThreeAxisControlSetupControlInput = 65464,
    // Used by Support Tool or Support Node to set the current Registration, or to confirm it.
    //                 Only used as a response to a Request (for the Unit GUID Digest),
    //                 or as a Command (to deliver the Registration Code for Confirmation),
    //                 so is always addressed to a specific Registration Node on a Network.: 0xffb9
    PGNRegistration = 65465,
    // Message used to Request the overall summary of the status of the System with regards to
    //                 Unit Replacement. More detailed information can be provided by requesting each List.: 0xffba
    PGNUnitReplacementStatus = 65466,
    // Simplified description of a single unit replacement for the purposes of registration.: 0xffbb
    PGNRegistrationUpdateData = 65467,
    // Message used for controlling and reporting Jet Setup process.: 0xffbc
    PGNJetSetup = 65468,
    // Message used to command the Electrical System Module Manual Request, Vessel Reset Faults and IAS Status outputs
    //                 Note that the fields are intentionally untyped to allow maximum flexibility.: 0xffbd
    PGNElectricalSystemControlOutput = 65469,
    // Message used to command the Electrical System Parameters output.
    //                 Note that the fields are intentionally untyped to allow maximum flexibility.: 0xffbe
    PGNElectricalSystemParametersOutput = 65470,
    // A Diagnostic that reports the state of a 'Source'.
    //                 NOTE: MUST be limited to 7 bytes length to fit in a 'Destination Addressable Single Frame'.: 0xffbf
    PGNSourceDiagnostic = 65471,
    // Used by Support Tool to control the propulsion line's
    //             jet-shaft engagement state. Only obeyed by the propulsion control
    //             node when in the Stopped state.: 0xffc0
    PGNJetSetupShaftEngagementOutput = 65472,
    // This message is output continuously by DPIU Nodes that are non-Operational (i.e. in Setup) AND that currently have the Mux.
    //                 The Output values can be commanded to allow calibration and verification of operation.
    //                 NOTE that the Node must have been bound to allocate the I/O. Unbound Nodes will report 'NotFitted' (the default) for all fields.: 0xffc1
    PGNDirectPropulsionControlSetup = 65473,
    // Message used to command the Electrical System Series Hybrid Mode and Genset Power outputs
    //                 Note that the fields are intentionally untyped to allow maximum flexibility.: 0xffc2
    PGNElectricalSystemSeriesHybridOutput = 65474,
    // Message used to override (with a Command) the Electrical System Shore Charging interface.: 0xffc3
    PGNShoreChargingInterfaceOverrides = 65475,
    // Message used to command the "Module Reset Command" and "Module Manual Control Command" output
    //                 for a specific component.
    //                 Note that the fields are intentionally untyped to allow maximum flexibility.: 0xffc4
    PGNElectricalSystemModuleManualControlOutput = 65476,
    // Message used to override (with a Command) the Electrical System Error behaviour.
    //                 Each Error ID will be masked or unmasked individually as commanded.
    //                 If the Error ID is set to None (0), or the Parameter is marked as not relevant,
    //                 the Mask enable/disable will apply globally to all Error IDs.: 0xffc5
    PGNElectricalSystemErrorOverrides = 65477,
    // The last PGN in SUPPORT MESSAGES collection should never exceed 65487.

    //_________________________SYSTEM PARAMETERS_________________________
    // AVX system settings messages (0x1FE00 - 0x1FEFF)
    // Steering Axis Position related Parameters: 0x1fe00
    PGNJetAxisPosition = 130560,
    // Jet Axis End Stops, measured from each position sensor on each Jet: 0x1fe01
    PGNJetAxisEndStops = 130561,
    // Jet Axis Setup, measured from each Jet: 0x1fe02
    PGNJetAxisIDeadband = 130562,
    // Physical characteristic Parameters of a jet: 0x1fe03
    PGNJetCharacteristics = 130563,
    // : 0x1fe04
    PGNJetAxisResponse = 130564,
    // Parameter for Steering and Reverse ramp timing: 0x1fe05
    PGNJetAxisRamp = 130565,
    // Parameter for Throttle ramp timing: 0x1fe06
    PGNThrottleRamp = 130566,
    // Vessel-Wide Propulsion-Line Control Parameters: 0x1fe07
    PGNVesselWidePropulsionLineControl = 130567,
    // Per Propulsion-Line Control Parameters: 0x1fe08
    PGNPropulsionLineControl = 130568,
    // : 0x1fe09
    PGNGearboxRatios = 130569,
    // Propulsion Line Engine Interface Throttle Output Parameters: 0x1fe0a
    PGNThrottleControl = 130570,
    // Propulsion Line Gearbox Interface Parameters: 0x1fe0b
    PGNGearboxInterface = 130571,
    // Gearbox Output Interlock Parameters: 0x1fe0c
    PGNGearboxInterlocks = 130572,
    // Throttle Interface Parameters: 0x1fe0d
    PGNThrottleInterface = 130573,
    // Hydraulic Oil Level Sensor Input Parameters: 0x1fe0e
    PGNHydraulicOilLevel = 130574,
    // Bearing Oil Level Sensor Input Parameters: 0x1fe0f
    PGNBearingOilLevel = 130575,
    // Hydraulic Oil Temperature Sensor Input Parameters: 0x1fe10
    PGNHydraulicOilTemperature = 130576,
    // Bearing Oil Temperature Sensor Input Parameters: 0x1fe11
    PGNBearingOilTemperature = 130577,
    // Hydraulic Oil Pressure Sensor Input Parameters: 0x1fe12
    PGNHydraulicOilPressure = 130578,
    // Bearing Oil Pressure Sensor Input Parameters: 0x1fe13
    PGNBearingOilPressure = 130579,
    // Additional Sensor Input Parameters for CCU: 0x1fe14
    PGNCombinedControlSensorInput = 130580,
    // Jet Interface (Shaft Speed and other Sensor) Parameters: 0x1fe15
    PGNJetInterface = 130581,
    // Propulsion Line State Detection Parameters: 0x1fe16
    PGNPropulsionLineStateDetection = 130582,
    // Standard Control Parameters: 0x1fe17
    PGNStandardControl = 130583,
    // Three Axis Control Parameters: 0x1fe18
    PGNThreeAxisControl = 130584,
    // Three Axis Input Configuration: 0x1fe19
    PGNThreeAxisInput = 130585,
    // Gearbox and Shaft-Engagement Control Parameters: 0x1fe1a
    PGNGearboxControl = 130586,
    // Vessel-wide Parameters: 0x1fe1b
    PGNVesselControl = 130587,
    // Jet Physical Location Offset Parameters. One per PLine.: 0x1fe1c
    PGNJetOffset = 130588,
    // Vessel wide Emergency Disengage Parameters: 0x1fe1d
    PGNEmergencyDisengage = 130589,
    // Vessel wide Sounder Parameters: 0x1fe1e
    PGNSounder = 130590,
    // Propulsion Line Relay Switch Parameters: 0x1fe1f
    PGNPropulsionLineRelay = 130591,
    // Autopilot Interface Parameters, note that the Autopilot Output is handled by the more generic Analogue Output: 0x1fe20
    PGNAutopilotInterface = 130592,
    // Analogue Output Parameters: 0x1fe21
    PGNAnalogueOutput = 130593,
    // Filtering of Logging specific values Parameters: 0x1fe22
    PGNLogFiltering = 130594,
    // Display Node Parameters: 0x1fe23
    PGNDisplayHMI = 130595,
    // VDRI Parameters: 0x1fe24
    PGNVoyageDataRecorderInterface = 130596,
    // External Control Address Parameters: 0x1fe25
    PGNExternalControlAddressing = 130597,
    // Advanced Control IMU Orientation and GPS Parameters: 0x1fe26
    PGNAdvancedControllerInterface = 130598,
    // Advanced Controller Control Parameters: 0x1fe27
    PGNAdvancedControl = 130599,
    // Vessel Thrust Allocation Envelope: 0x1fe28
    PGNAdvancedControlVesselThrustEnvelope = 130600,
    // Advanced Controls Gain Parameters Surge Sway Yaw: 0x1fe29
    PGNAdvancedControlGain = 130601,
    // Engine Calibration Throttle Response Parameters: 0x1fe2a
    PGNThrottleResponse = 130602,
    // Jet Thrust Envelope Parameters: 0x1fe2b
    PGNAdvancedControlJetThrustEnvelope = 130603,
    // Engine Interface Parameters: 0x1fe2c
    PGNEngineInterface = 130604,
    // Jet Axis Setup Parameters for the Propulsion Controller: 0x1fe2d
    PGNPropulsionControllerJetAxisSetup = 130605,
    // Hybrid Propulsion Parameters: 0x1fe2e
    PGNHybridPropulsion = 130606,
    // Engine Start Stop Parameters: 0x1fe2f
    PGNEngineStartStop = 130607,
    // Hybrid Power Curve Parameters: 0x1fe30
    PGNHybridPowerCurve = 130608,
    // Throttle Lever Curve Parameters: 0x1fe31
    PGNThrottleLeverCurve = 130609,
    // Ethernet Interface Parameters: 0x1fe32
    PGNEthernetInterface = 130610,
    // Electrical Control System Parameters: 0x1fe33
    PGNElectricalControlSystem = 130611,
    // Battery System Controller Parameters: 0x1fe34
    PGNBatterySystemController = 130612,
    // Battery Charge Level Parameters: 0x1fe35
    PGNBatteryChargeLevel = 130613,
    // DC-Link Parameters: 0x1fe36
    PGNDCLink = 130614,
    // Engine RPM Controller (Closed Loop) Parameters: 0x1fe37
    PGNEngineRPMController = 130615,
    // External Electric Control Address Parameters: 0x1fe38
    PGNExternalElectricControlAddressing = 130616,
    // Defines the static cavitation protection parameters that are used to limit the
    //                 throttle at low velocity to prevent problems with cavitation and aeration.: 0x1fe39
    PGNStaticCavitationProtection = 130617,
    // Auxiliary Clutch Parameters: 0x1fe3a
    PGNAuxiliaryClutch = 130618,
    // Internal Combustion Powertrain Parameters: 0x1fe3b
    PGNInternalCombustionPowertrain = 130619,
    // RPM Limits spanning *all* Propulsion Lines: 0x1fe3c
    PGNRPMLimits = 130620,
    // Bow Thruster Interface Parameters: 0x1fe3d
    PGNBowThrusterInterface = 130621,
    // Bow Thruster Current Parameters
    //                 PENDING: BT: There should be another PG for the measurements!!!: 0x1fe3e
    PGNBowThrusterCurrent = 130622,
    // Bow Thruster Control Parameters: 0x1fe3f
    PGNBowThrusterControl = 130623,
    // Bow Thruster Offset Parameters: 0x1fe40
    PGNBowThrusterOffset = 130624,
    // Bow Thruster Thrust Envelope Parameters: 0x1fe41
    PGNVectorControlBowThrusterThrustEnvelope = 130625,
    // xJU Input Parameters: 0x1fe42
    PGNxJUInput = 130626,
    // Shaft Brake Parameters: 0x1fe43
    PGNShaftBrake = 130627,
    // Shore Charging Parameters: 0x1fe44
    PGNShoreChargingInterface = 130628,
    // Automatic Gearbox Control Parameters: 0x1fe45
    PGNAutomaticGearboxControl = 130629,
    // Extended Input Output Parameters: 0x1fe46
    PGNExtendedInputOutput = 130630,
    // Configurations for the extended analog inputs and outputs: 0x1fe47
    PGNExtendedAnalogIOConfig = 130631,
    // Fire Fighting System Parameters: 0x1fe48
    PGNFFSInterface = 130632,
    // Vessel Wide Fire Fighting Control Parameters: 0x1fe49
    PGNVesselFiFiControl = 130633,
    // This is the parameter for when controlling FiFi throttle using fire fighting control set.
    //                 This is in a separate PG because both VCU and PCU need it.: 0x1fe4a
    PGNFiFiControlSetThrottleControl = 130634,
    // DP Interface Calibration Measurements: 0x1fe4b
    PGNDPInterfaceCalibration = 130635,
    // DPIU IO Configuration Parameters: 0x1fe4c
    PGNDPIUIOConfig = 130636,
    // Electrical System Interface Parameters: 0x1fe4d
    PGNElectricalSystemInterface = 130637,
    // Per Propulsion Line parameters for Direct Propulsion Control.: 0x1fe4e
    PGNDirectPropulsionControl = 130638,
    // Genset Control Parameters
    //                 Each Array corresponds to a Genset Contribution curve with the given Genset Contribution Strategy index.
    //                 The number of "sections" available (flat, linear slope, step) on the curve is the count - 1, with the exception
    //                 that flat sections are free if they are at the start or end (as the Lookup implementation saturates).
    //                 Polynomial sections can be approximated by piecewise-linear sections, but complex polynomials are not expected.
    //                 8 points results in 7 to 9 definable sections (depending on whether the start and/or end is flat).
    //                 Any unused points may be safely set to Not Fitted.: 0x1fe4f
    PGNGensetControl = 130639,
    // The XCProtocol addresses that AVX uses to send data to the Electric and Hybrid Display Units (EHDUs): 0x1fe50
    PGNEHDUAddressing = 130640,
    // Energy Storage System Monitoring Parameters: 0x1fe51
    PGNEnergyStorageSystemMonitoring = 130641,
    // Parameters pertaining to the configuration of outputs from the external (XCP) interface.: 0x1fe52
    PGNExternalInterface = 130642,
    // Properties describing the physical/environmental properties that may affect vessel performance: 0x1fe53
    PGNPhysicalProperties = 130643,
    // The last PGN in SYSTEM PARAMETERS collection should never exceed 130815.

    //_________________________EXTENDED RUN-TIME CONFIGURATION_________________________
    // Fast-Packet Messages used for Run-Time configuration of the System (independent of a Support Tool) (0x1FF90 - 0x1FF9F)
    // : 0x1ff90
    PGNAdjustmentsRecord = 130960,
    // : 0x1ff91
    PGNParameterFile = 130961,
    // The last PGN in EXTENDED RUN-TIME CONFIGURATION collection should never exceed 130975.

    //_________________________EXTENDED SUPPORT MESSAGES_________________________
    // Fast-Packet Messages used by, or in response to, support applications (0x1FFB0 - 0x1FFCF)
    // List of recorded addresses seen on a particular port.: 0x1ffb0
    PGNRecordedAddresses = 130992,
    // Node record for an individual unit: 0x1ffb1
    PGNNodeRecord = 130993,
    // Member list for an individual Node: 0x1ffb2
    PGNMemberList = 130994,
    // Message used by Support Tool to Command and Request the JCUControl Jet
    //                 Set-Up persistent variables for an Axis (Jet Axis).
    //                 Always used by Command and Request so always addressed to a specific Node on a Network
    //                 (responses to Requests are addressed to the Requestor).: 0x1ffb3
    PGNJetSetupAxisMeasurements = 130995,
    // Software version information. This is a fast packet as it is 8 bytes and
    //             needs to be sent to a specific address (which uses up a byte).: 0x1ffb4
    PGNSoftwareVersion = 130996,
    // Information used to uniquely identify a vessel: 0x1ffb5
    PGNVesselIdentity = 130997,
    // Message used by Support Tool to Command and Request the PCUPropulsionLine Engine
    //                 Set-Up persistent variables for the Throttle response.
    //                 Only used by Command and Request so always addressed to a specific Node on a Network.: 0x1ffb6
    PGNEngineSetupThrottleResponseMeasurements = 130998,
    // Message used to Command and Request the Vessel Thrust Allocation Envelope for a given Allocation Method.
    //                 Only used by Command and Request so always addressed to a specific Node on a Network.: 0x1ffb7
    PGNVesselThrustAllocationEnvelope = 130999,
    // Message used by Support Tool to Command and Request the ACUControl to set the
    //                 measured maximum vessel velocities.
    //                 Only used by Command and Request so always addressed to a specific Node on a Network.: 0x1ffb8
    PGNMaximumVelocityMeasurements = 131000,
    // Message used to Command and Request the Jet Envelope for a given Propulsion Line.: 0x1ffb9
    PGNJetThrustEnvelope = 131001,
    // Message used to Command and Request the Three Axis Control sway measurements.: 0x1ffba
    PGNThreeAxisControlSwayMeasurements = 131002,
    // : 0x1ffbb
    PGNAxisControllerCoefficients = 131003,
    // Message used to Command and Request the Jet Axis Controller Position Parameters.
    //                 These parameters may only be commanded non-permanently, and the commanded values will NOT be stored -
    //                 permanent values are set as parameters in the Node Record.: 0x1ffbc
    PGNJetAxisControllerPositionParameters = 131004,
    // The characteristics of the connected GPS antenna.: 0x1ffbd
    PGNGPSCharacteristics = 131005,
    // Message used to Command and Request the Three Axis Control throttle measurements.: 0x1ffbe
    PGNThreeAxisControlThrottleMeasurements = 131006,
    // A Diagnostic that reports the range of a 'Source'.
    //                 Not supported by all Sources.: 0x1ffbf
    PGNSourceDiagnosticRange = 131007,
    // Message used to Request the List of Missing Units.: 0x1ffc0
    PGNMissingUnitList = 131008,
    // Message used to Request the List of Unexpected Units.: 0x1ffc1
    PGNUnexpectedUnitList = 131009,
    // Message used to Request the List of Moved Units.: 0x1ffc2
    PGNMovedUnitList = 131010,
    // Message used to Request the List of available Unit Replacement/Swap Confirmations.: 0x1ffc3
    PGNUnitReplacementConfirmationList = 131011,
    // Member Map (DesignReference:UnitGUID) for an individual Node.
    //                 Most Member Maps describe the Members for which the owning Node is
    //                 responsible (for gathering and distributing Node Data).
    //                 However some Nodes just use the Member Map for their own information,
    //                 and do not have this responsibility.: 0x1ffc4
    PGNMemberMap = 131012,
    // Cumulative account of all the Registration Update Data (hence Unit Replacements)
    //                 since the last valid registration.: 0x1ffc5
    PGNCumulativeRegistrationUpdateData = 131013,
    // This Parameter Group is only sent on the Local Support Network of the SDU.
    //                 It is sent by the SDUDisplay to Demand a Support Operation, and responded to by the SDUSupport
    //                 with the relevant Feedback, in a call/response pattern.
    //                 It can grow as large as it needs to without any extra overhead (up to the PDUMessage Limit),
    //                 and does not need to remain backwards compatible as it isn't logged and the SDUDisplay
    //                 and SDUSupport Applications are always delivered together.: 0x1ffc6
    PGNSupportOperationsSync = 131014,
    // Message used to Command and Request the Vessel Kinematics Measurements.: 0x1ffc7
    PGNVesselKinematicsMeasurements = 131015,
    // Message used to Command and Request the Propulsion Line Throttle Measurements.
    //                  (to/from the PCU): 0x1ffc8
    PGNPropulsionLineThrottleMeasurements = 131016,
    // Message used to Command and Request the Vessel Throttle Measurements.
    //                  (to/From the VCU): 0x1ffc9
    PGNVesselThrottleMeasurements = 131017,
    // : 0x1ffca
    PGNEngineSetupThrottleControllerCoefficients = 131018,
    // Message used by Support Tool to Command and Request the PCUPropulsionLine Jet Set-Up persistent variables for an Axis (Jet Axis).
    //                 Always used by Command and Request so always addressed to a specific Node on a Network (responses to Requests are addressed to the Requestor).: 0x1ffcb
    PGNPropulsionLineSetupAxisMeasurements = 131019,
    // Message used by Support Tool to Command and Request the static cavitation
    //                 protection values. Made as a measurement as it needs to be editable.
    //                 Only used by Command and Request so always addressed to a specific Node on a Network.: 0x1ffcc
    PGNStaticCavitationProtectionMeasurements = 131020,
    // Message used to Command and Request the Thrust Envelope for a given Bow Thruster.: 0x1ffcd
    PGNBowThrusterThrustEnvelope = 131021,
    // Message used by Support Tool to Command and Request the DPI Analog I/O calibration values.
    //                 Only used by Command and Request so always addressed to a specific Node on a Network.: 0x1ffce
    PGNDPInterfaceCalibrationMeasurements = 131022,
    // The last PGN in EXTENDED SUPPORT MESSAGES collection should never exceed 131023.

    //_________________________GENERAL_________________________
    // An invalid PGN for internal use: 0xffffff
    PGNumberInvalid = 16777215,
};

/// All of the parameter group number collection limits.
/// Must be in a separate enum 'cos C# reflection...
public enum PGNCollection : uint
{
    //_________________________VESSEL CONTROL_________________________
    // Control-Related Analogue Parameter messages (0xFF00 - 0xFF1F)
    VesselControlStart = 65280,
    VesselControlEnd = 65311,

    //_________________________INDICATION_________________________
    // Messages used for Indication only (0xFF20 - 0xFF2F)
    IndicationStart = 65312,
    IndicationEnd = 65327,

    //_________________________VESSEL CONTROL 2_________________________
    // Even more Control-Related Analogue Parameter messages (0xFF30 - 0xFF3F)
    VesselControl2Start = 65328,
    VesselControl2End = 65343,

    //_________________________STATUS_________________________
    // Messages used for Status-reporting only (0xFF40 - 0xFF5F)
    StatusStart = 65344,
    StatusEnd = 65366,

    //_________________________STATUS 2_________________________
    Status2Start = 65367,
    Status2End = 65375,

    //_________________________VESSEL CONTROL 3_________________________
    VesselControl3Start = 65376,
    VesselControl3End = 65407,

    //_________________________PRIVATE BUS_________________________
    // Private-Bus ONLY (Jet-Bus; Backup; and HRIU-HRJU) messages (0xFF80 - 0xFF8F)
    PrivateBusStart = 65408,
    PrivateBusEnd = 65423,

    //_________________________RUN-TIME CONFIGURATION_________________________
    // Messages used for Run-Time configuration of the System (independent of a Support Tool) (0xFF90 - 0xFF9F)
    RunTimeConfigurationStart = 65424,
    RunTimeConfigurationEnd = 65439,

    //_________________________HEALTH_________________________
    // Messages used for System Health reporting - Faults, Errors, and Notifications (0xFFA0 - 0xFFAF)
    HealthStart = 65440,
    HealthEnd = 65455,

    //_________________________SUPPORT MESSAGES_________________________
    // Messages used by, or in response to, support applications (0xFFB0 - 0xFFCF)
    SupportMessagesStart = 65456,
    SupportMessagesEnd = 65487,

    //_________________________SYSTEM PARAMETERS_________________________
    // AVX system settings messages (0x1FE00 - 0x1FEFF)
    SystemParametersStart = 130560,
    SystemParametersEnd = 130815,

    //_________________________EXTENDED RUN-TIME CONFIGURATION_________________________
    // Fast-Packet Messages used for Run-Time configuration of the System (independent of a Support Tool) (0x1FF90 - 0x1FF9F)
    ExtendedRunTimeConfigurationStart = 130960,
    ExtendedRunTimeConfigurationEnd = 130975,

    //_________________________EXTENDED SUPPORT MESSAGES_________________________
    // Fast-Packet Messages used by, or in response to, support applications (0x1FFB0 - 0x1FFCF)
    ExtendedSupportMessagesStart = 130992,
    ExtendedSupportMessagesEnd = 131023,

};

}
// namespace HamJet.Protocols.AVX3Protocol
