using System.ComponentModel;

namespace HamJet.Models.Support.Vessels
{
    public enum PositionSensorType
    {
        [Description( "Not Fitted" )]
        NotFitted = 0,

        [Description( "AB 91" )]
        AB91 = 1,

        [Description( "POSITEK P500" )]
        PositekP500 = 2,

        // SLT190 can be considered deprecated - These were used on MECS HT810 (and possibly other models of jet too) and,
        // as far as we know, no AVX jets have being fitted with them. As of July 2021, however, there exists production
        // vessel data that specifies 'SLT190', which is the reason we haven't deleted it.
        // FYI - The Position sensors are all electrically compatible, and if an 810 is to be used with a v6 or later
        // static data, that data must be updated to MTS400 and MTS450 for correct Jet Sensor Model behaviour
        // (even if they are actually SLT190s, as the stroke differs between steering and reverse).
        // To be deleted after all production data is updated to v6.
        [Description( "SLT190" )]
        SLT190 = 3,

        [Description( "MTS400" )]
        MTS400 = 4,

        [Description( "MTS450" )]
        MTS450 = 5,

        [Description( "MTS500" )]
        MTS500 = 6,
    }

    public enum TemperatureSensorType
    {
        [Description( "Not Fitted" )]
        NotFitted = 0,

        [Description( "Combined - LM60" )]
        CombinedLM60 = 1,

        [Description( "Wika TR40 PT100" )]
        WikaTR40PT100 = 2,

        [Description( "IFM Efector PT100" )]
        IFMEfectorPT100 = 3,

        [Description( "Kysor Switch" )]
        KysorSwitch = 4,

        [Description( "Stauff PT100" )]
        StauffPT100 = 5,

        [Description( "PT100" )]
        PT100 = 6,
    }

    public enum LevelSensorType
    {
        [Description( "Not Fitted" )]
        NotFitted = 0,

        [Description( "Combined - Honeywell Opto" )]
        CombinedHoneywellOpto = 1,

        [Description( "Honeywell Opto LLE105100" )]
        HoneywellOptoLLE105100 = 2,

        [Description( "Stauff SLTS A" )]
        StauffSLTSA = 3,

        [Description( "Stauff SLTS B" )]
        StauffSLTSB = 4,

        [Description( "Honeywell Opto A" )]
        HoneywellOptoA = 5,

        [Description( "Honeywell Opto B" )]
        HoneywellOptoB = 6,
    }

    public enum PressureSensorType
    {
        [Description( "Not Fitted" )]
        NotFitted = 0,

        [Description( "Danfoss MBS3000" )]
        DanfossMBS3000 = 1,

        [Description( "Suco Switch A" )]
        SucoSwitchA = 2,

        [Description( "Suco Switch B" )]
        SucoSwitchB = 3,

        [Description( "Suco Switch C" )]
        SucoSwitchC = 4,

        [Description( "IFM PT5401" )]
        IFMPT5401 = 5,

        [Description( "IFM PT5401 Fault Tolerant" )]
        IFMPT5401FaultTolerant = 6,

        [Description( "Suco Switch D" )]
        SucoSwitchD = 7,
    }

    public enum ShaftSpeedSensorType
    {
        [Description( "Not Fitted" )]
        NotFitted = 0,

        [Description( "Rechner IAS-20-A23-S" )]
        RechnerIAS20A23S = 1,

        [Description( "Omron E2A-SO8KN03-WP-C1" )]
        OmronE2ASO8KN03WPC1 = 2,

        [Description( "IFM Efector ME5015" )]
        IFMEfectorME5015 = 3,

        [Description( "Panasonic GX-MK18A" )]
        PanasonicGXMK18A = 4,

        [Description( "IFM MFS209" )]
        IFMMFS209 = 5,

        [Description( "Sick IMB18 12NNSVC0S" )]
        SickIMB1812NNSVC0S = 6
    }
}
