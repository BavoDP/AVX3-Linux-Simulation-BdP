/// PGN definition for PLE Protocol.
/// Protocol Version = 0.0
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolGen.py
/// XML Model:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolCodeModel.py
/// Generator Command Line:
///     -t ../../Platform/BaseProtocol/Templates/PGN.cs.tmpl -o /mnt/c/Development/AVX3-Linux-Simulation-BdP3/AVX3HWEmulators/Platform/HJProtocolFramework/HamJet.Protocol//Source/Generated/PLEProtocol/PGN.cs -d ../../Platform/PLETypes/Definitions/Types.xml,../../Platform/HJTypes/Definitions/Types.xml Definitions/Protocol.xml
///


// Defines

// Types

namespace HamJet.Protocols.PLEProtocol
{

/// All of the parameter group numbers.
public enum PGNumber : uint
{
    //_________________________PERIODIC MESSAGES_________________________
    // Periodic "I'm alive" message sent by every node. Ported directly from bA2: 0xff81
    PGNHeartbeat = 65409,
    // : 0xff82
    PGNElectricMachineFeedback = 65410,
    // : 0xff83
    PGNElectricMachineDemand = 65411,
    // : 0xff84
    PGNEngineFeedback = 65412,
    // NOTE - The Battery is Emulated (or simulated) outside of the PLE (as of right now),
    //                 but the PLE does need to know so it can simulate the Electric Machine Feedback.: 0xff85
    PGNBatteryStatus = 65413,
    // : 0xff86
    PGNJetFeedback = 65414,
    // : 0xff87
    PGNJetSimAxisStatus = 65415,
    // : 0xff88
    PGNJetSimTransmissionStatus = 65416,
    // : 0xff89
    PGNJetSimEngineStatus = 65417,
    // : 0xff8a
    PGNJetSimEngineInputsStatus = 65418,
    // : 0xff8b
    PGNJetSimBearingStatus = 65419,
    // : 0xff8c
    PGNJetSimJHPUStatus = 65420,

    //_________________________SUPPORT MESSAGES_________________________
    // : 0xffb0
    PGNIdentifyUnit = 65456,

    //_________________________SIMULATOR_________________________
    // : 0x1ff68
    PGNECUSettings = 130920,
    // : 0x1ff69
    PGNEngineModel = 130921,
    // : 0x1ff6a
    PGNGearboxRatios = 130922,
    // : 0x1ff6b
    PGNGearboxOverrides = 130923,
    // : 0x1ff6c
    PGNGearboxDynamics = 130924,
    // : 0x1ff6d
    PGNAxisCylinderSettings = 130925,
    // : 0x1ff6e
    PGNAxisValveSettings = 130926,
    // : 0x1ff6f
    PGNAxisLoadingSettings = 130927,
    // : 0x1ff70
    PGNJetSimJHPUSettings = 130928,
    // : 0x1ff71
    PGNJHPUOverrides = 130929,
    // : 0x1ff72
    PGNJetSettings = 130930,
    // : 0x1ff73
    PGNJetOverrides = 130931,
    // : 0x1ff74
    PGNEngineDynamics = 130932,
    // : 0x1ff75
    PGNGearboxAuxiliary = 130933,
    // : 0x1ff76
    PGNPowertrainSettings = 130934,
    // : 0x1ff77
    PGNPowertrainOverrides = 130935,

    //_________________________SETTINGS_________________________
    // : 0x1ffca
    PGNJetSimSettings = 131018,
    // : 0x1ffcb
    PGNXCPToDanfossECSAdapter = 131019,
    // : 0x1ffcc
    PGNEthernetInterface = 131020,
    // : 0x1ffcd
    PGNElectricalControlSystem = 131021,
    // : 0x1ffce
    PGNEnergyStorageSystem = 131022,
    // : 0x1ffcf
    PGNBasicUnitConfiguration = 131023,
    // : 0x1ffd0
    PGNDigitalInputConfiguration = 131024,
    // : 0x1ffd1
    PGNDigitalOutputConfiguration = 131025,
    // : 0x1ffd2
    PGNAnalogInputConfiguration = 131026,
    // : 0x1ffd3
    PGNAnalogOutputConfiguration = 131027,

    //_________________________GENERAL_________________________
    // An invalid PGN for internal use: 0xffffff
    PGNumberInvalid = 16777215,
};

/// All of the parameter group number collection limits.
/// Must be in a separate enum 'cos C# reflection...
public enum PGNCollection : uint
{
    //_________________________PERIODIC MESSAGES_________________________
    PeriodicMessagesStart = 65409,
    PeriodicMessagesEnd = 65420,

    //_________________________SUPPORT MESSAGES_________________________
    SupportMessagesStart = 65456,
    SupportMessagesEnd = 65456,

    //_________________________SIMULATOR_________________________
    SimulatorStart = 130920,
    SimulatorEnd = 130935,

    //_________________________SETTINGS_________________________
    SettingsStart = 131018,
    SettingsEnd = 131027,

};

}
// namespace HamJet.Protocols.PLEProtocol
