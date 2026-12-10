/// PGN definition for InTech CCL Protocol.
/// Protocol Version = 0.21
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolGen.py
/// XML Model:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolCodeModel.py
/// Generator Command Line:
///     -t ../../Platform/BaseProtocol/Templates/PGN.cs.tmpl -o ./Source/Generated/InTechCCLProtocol/PGN.cs -d ../../Platform/InTechCCLTypes/Definitions/Types.xml Definitions/Protocol.xml
///


// Defines

// Types

namespace HamJet.Protocols.InTechCCLProtocol
{

/// All of the parameter group numbers.
public enum PGNumber : uint
{
    //_________________________CCL_________________________
    // Sent by CCL Nodes: 0xff00
    PGNCCL_Shutdown = 65280,
    // Sent by CCL Nodes: 0xff01
    PGNCCL_ChargingState = 65281,
    // Sent by CCL Nodes: 0xff02
    PGNCCL_EVSEChargingValues_1 = 65282,
    // Sent by CCL Nodes: 0xff03
    PGNCCL_EVSEMaxLimits = 65283,
    // Sent by CCL Nodes: 0xff04
    PGNCCL_EVSEMinLimits = 65284,
    // Sent by CCL Nodes: 0xff05
    PGNCCL_VersionInformation = 65285,
    // Sent by CCL Nodes: 0xff06
    PGNCCL_SafePlugStates = 65286,
    // Sent by CCL Nodes: 0xff07
    PGNCCL_EVSEChargingValues_2 = 65287,
    // Sent by CCL Nodes
    // 
    //                 This is the base variant for the multiplexed PG 'CCL_EVSEID'.
    //                 All variants share the same PGN: 65288.
    //                 When received, the actual variant must be determined using the multiplex discriminant field 'EVSE_EVSEID_Mux'.
    //                 This PG should not be sent directly.: 0xff08
    PGNCCL_EVSEID = 65288,
    // Sent by CCL Nodes
    // 
    //                 This is the '1' variant for the multiplexed PG 'CCL_EVSEID'.
    //                 All variants share the same PGN: 65288.
    //                 This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'EVSE_EVSEID_Mux': 0xff08
    PGNCCL_EVSEID_1 = 65288,
    // Sent by CCL Nodes
    // 
    //                 This is the '2' variant for the multiplexed PG 'CCL_EVSEID'.
    //                 All variants share the same PGN: 65288.
    //                 This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'EVSE_EVSEID_Mux': 0xff08
    PGNCCL_EVSEID_2 = 65288,
    // Sent by CCL Nodes
    // 
    //                 This is the '3' variant for the multiplexed PG 'CCL_EVSEID'.
    //                 All variants share the same PGN: 65288.
    //                 This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'EVSE_EVSEID_Mux': 0xff08
    PGNCCL_EVSEID_3 = 65288,
    // Sent by CCL Nodes
    // 
    //                 This is the '4' variant for the multiplexed PG 'CCL_EVSEID'.
    //                 All variants share the same PGN: 65288.
    //                 This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'EVSE_EVSEID_Mux': 0xff08
    PGNCCL_EVSEID_4 = 65288,
    // Sent by CCL Nodes
    // 
    //                 This is the '5' variant for the multiplexed PG 'CCL_EVSEID'.
    //                 All variants share the same PGN: 65288.
    //                 This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'EVSE_EVSEID_Mux': 0xff08
    PGNCCL_EVSEID_5 = 65288,
    // Sent by CCL Nodes
    // 
    //                 This is the '6' variant for the multiplexed PG 'CCL_EVSEID'.
    //                 All variants share the same PGN: 65288.
    //                 This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'EVSE_EVSEID_Mux': 0xff08
    PGNCCL_EVSEID_6 = 65288,
    // Sent by CCL Nodes: 0xff09
    PGNCCL_Temperature = 65289,
    // Sent by CCL Nodes: 0xff0a
    PGNCCL_External_AC = 65290,
    // Sent by CCL Nodes
    // 
    //                 This is the base variant for the multiplexed PG 'CCL_EVSEAcDcPower'.
    //                 All variants share the same PGN: 65291.
    //                 When received, the actual variant must be determined using the multiplex discriminant field 'EVSE_ACDCPower_Mux'.
    //                 This PG should not be sent directly.: 0xff0b
    PGNCCL_EVSEAcDcPower = 65291,
    // Sent by CCL Nodes
    // 
    //                 This is the 'DC Max Discharge Values' variant for the multiplexed PG 'CCL_EVSEAcDcPower'.
    //                 All variants share the same PGN: 65291.
    //                 This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'EVSE_ACDCPower_Mux': 0xff0b
    PGNCCL_EVSEAcDcPower_DCMaxDischargeValues = 65291,
    // Sent by CCL Nodes
    // 
    //                 This is the 'DC Min Discharge Values' variant for the multiplexed PG 'CCL_EVSEAcDcPower'.
    //                 All variants share the same PGN: 65291.
    //                 This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'EVSE_ACDCPower_Mux': 0xff0b
    PGNCCL_EVSEAcDcPower_DCMinDischargeValues = 65291,
    // Sent by CCL Nodes
    // 
    //                 This is the 'AC/DC MinChargePower' variant for the multiplexed PG 'CCL_EVSEAcDcPower'.
    //                 All variants share the same PGN: 65291.
    //                 This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'EVSE_ACDCPower_Mux': 0xff0b
    PGNCCL_EVSEAcDcPower_ACDCMinChargePower = 65291,
    // Sent by CCL Nodes
    // 
    //                 This is the 'AC Max ChargePower' variant for the multiplexed PG 'CCL_EVSEAcDcPower'.
    //                 All variants share the same PGN: 65291.
    //                 This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'EVSE_ACDCPower_Mux': 0xff0b
    PGNCCL_EVSEAcDcPower_ACMaxChargePower = 65291,
    // Sent by CCL Nodes
    // 
    //                 This is the 'AC PresentActivePower' variant for the multiplexed PG 'CCL_EVSEAcDcPower'.
    //                 All variants share the same PGN: 65291.
    //                 This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'EVSE_ACDCPower_Mux': 0xff0b
    PGNCCL_EVSEAcDcPower_ACPresentActivePower = 65291,
    // Sent by CCL Nodes
    // 
    //                 This is the 'AC TargetActivePower' variant for the multiplexed PG 'CCL_EVSEAcDcPower'.
    //                 All variants share the same PGN: 65291.
    //                 This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'EVSE_ACDCPower_Mux': 0xff0b
    PGNCCL_EVSEAcDcPower_ACTargetActivePower = 65291,
    // Sent by CCL Nodes
    // 
    //                 This is the 'AC TargetReactivePower' variant for the multiplexed PG 'CCL_EVSEAcDcPower'.
    //                 All variants share the same PGN: 65291.
    //                 This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'EVSE_ACDCPower_Mux': 0xff0b
    PGNCCL_EVSEAcDcPower_ACTargetReactivePower = 65291,
    // Sent by CCL Nodes: 0xff0c
    PGNCCL_Vdv261 = 65292,
    // Sent by CCL Nodes: 0xff0d
    PGNCCL_TemperatureResistors = 65293,

    //_________________________VCU_________________________
    // Sent by VCU Nodes: 0xff10
    PGNVCU_ChargingValues = 65296,
    // Sent by VCU Nodes: 0xff11
    PGNVCU_LimitsSettings = 65297,
    // Sent by VCU Nodes: 0xff12
    PGNVCU_ChargingPermission = 65298,
    // Sent by VCU Nodes: 0xff13
    PGNVCU_EVEnergyOfferSchedule = 65299,
    // Sent by VCU Nodes: 0xff14
    PGNVCU_StateOfCharge = 65300,
    // Sent by VCU Nodes: 0xff15
    PGNVCU_SafeSignals = 65301,
    // Sent by VCU Nodes: 0xff16
    PGNVCU_LEDControl = 65302,
    // Sent by VCU Nodes: 0xff17
    PGNVCU_EVCCID = 65303,
    // Sent by VCU Nodes
    // 
    //                 This is the base variant for the multiplexed PG 'VCU_Vdv261'.
    //                 All variants share the same PGN: 65304.
    //                 When received, the actual variant must be determined using the multiplex discriminant field 'VCU_VDV261_Mux'.
    //                 This PG should not be sent directly.: 0xff18
    PGNVCU_Vdv261 = 65304,
    // Sent by VCU Nodes
    // 
    //                 This is the '0' variant for the multiplexed PG 'VCU_Vdv261'.
    //                 All variants share the same PGN: 65304.
    //                 This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'VCU_VDV261_Mux': 0xff18
    PGNVCU_Vdv261_0 = 65304,
    // Sent by VCU Nodes
    // 
    //                 This is the '1' variant for the multiplexed PG 'VCU_Vdv261'.
    //                 All variants share the same PGN: 65304.
    //                 This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'VCU_VDV261_Mux': 0xff18
    PGNVCU_Vdv261_1 = 65304,
    // Sent by VCU Nodes
    // 
    //                 This is the '2' variant for the multiplexed PG 'VCU_Vdv261'.
    //                 All variants share the same PGN: 65304.
    //                 This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'VCU_VDV261_Mux': 0xff18
    PGNVCU_Vdv261_2 = 65304,
    // Sent by VCU Nodes
    // 
    //                 This is the '3' variant for the multiplexed PG 'VCU_Vdv261'.
    //                 All variants share the same PGN: 65304.
    //                 This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'VCU_VDV261_Mux': 0xff18
    PGNVCU_Vdv261_3 = 65304,
    // Sent by VCU Nodes
    // 
    //                 This is the '4' variant for the multiplexed PG 'VCU_Vdv261'.
    //                 All variants share the same PGN: 65304.
    //                 This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'VCU_VDV261_Mux': 0xff18
    PGNVCU_Vdv261_4 = 65304,
    // Sent by VCU Nodes
    // 
    //                 This is the base variant for the multiplexed PG 'VCU_LimitSettings_ISO20'.
    //                 All variants share the same PGN: 65305.
    //                 When received, the actual variant must be determined using the multiplex discriminant field 'VCU_LimitSettings_ISO20_Mux'.
    //                 This PG should not be sent directly.: 0xff19
    PGNVCU_LimitSettings_ISO20 = 65305,
    // Sent by VCU Nodes
    // 
    //                 This is the '0' variant for the multiplexed PG 'VCU_LimitSettings_ISO20'.
    //                 All variants share the same PGN: 65305.
    //                 This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'VCU_LimitSettings_ISO20_Mux': 0xff19
    PGNVCU_LimitSettings_ISO20_0 = 65305,
    // Sent by VCU Nodes
    // 
    //                 This is the '1' variant for the multiplexed PG 'VCU_LimitSettings_ISO20'.
    //                 All variants share the same PGN: 65305.
    //                 This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'VCU_LimitSettings_ISO20_Mux': 0xff19
    PGNVCU_LimitSettings_ISO20_1 = 65305,
    // Sent by VCU Nodes
    // 
    //                 This is the '2' variant for the multiplexed PG 'VCU_LimitSettings_ISO20'.
    //                 All variants share the same PGN: 65305.
    //                 This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'VCU_LimitSettings_ISO20_Mux': 0xff19
    PGNVCU_LimitSettings_ISO20_2 = 65305,
    // Sent by VCU Nodes
    // 
    //                 This is the '3' variant for the multiplexed PG 'VCU_LimitSettings_ISO20'.
    //                 All variants share the same PGN: 65305.
    //                 This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'VCU_LimitSettings_ISO20_Mux': 0xff19
    PGNVCU_LimitSettings_ISO20_3 = 65305,
    // Sent by VCU Nodes
    // 
    //                 This is the '4' variant for the multiplexed PG 'VCU_LimitSettings_ISO20'.
    //                 All variants share the same PGN: 65305.
    //                 This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'VCU_LimitSettings_ISO20_Mux': 0xff19
    PGNVCU_LimitSettings_ISO20_4 = 65305,
    // Sent by VCU Nodes: 0xff1a
    PGNVCU_SecuritySettings = 65306,

    //_________________________EXTRA_________________________
    // Sent by CCL Nodes: 0xff1b
    PGNCCL_ParameterChecksums = 65307,

    //_________________________GENERAL_________________________
    // An invalid PGN for internal use: 0xffffff
    PGNumberInvalid = 16777215,
};

/// All of the parameter group number collection limits.
/// Must be in a separate enum 'cos C# reflection...
public enum PGNCollection : uint
{
    //_________________________CCL_________________________
    CCLStart = 65280,
    CCLEnd = 65293,

    //_________________________VCU_________________________
    VCUStart = 65296,
    VCUEnd = 65306,

    //_________________________EXTRA_________________________
    ExtraStart = 65307,
    ExtraEnd = 65307,

};

}
// namespace HamJet.Protocols.InTechCCLProtocol
