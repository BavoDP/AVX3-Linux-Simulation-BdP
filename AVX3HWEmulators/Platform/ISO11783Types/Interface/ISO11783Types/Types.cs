/// Protocol level ISO11783Types formats definition, version 5.0,
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/TypesGen/Source/TypesGen.py
/// XML Model:
///     BuildTools/CodeGen/Common/TypesCodeModel.py
/// Generator Command Line:
///     -t ../../BuildTools/CodeGen/TypesGen/Templates/Types.cs.tmpl -o ./Interface/ISO11783Types/Types.cs -s ../../BuildTools/CodeGen/TypesGen//Schema/Types.xsd Definitions/Types.xml
///
/// $generated
///

using System;
using System.ComponentModel;

using HamJet.Data.Utilities;

namespace HamJet.Types.ISO11783Types
{
    // Type Helpers
    public static class TypeHelpers
    {
        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public static bool IsValid( object value )
        {
            bool isValid = true;

            if ( value is HamJet.Types.ISO11783Types.IndustryGroup myIndustryGroup )
            {
                isValid = HamJet.Types.ISO11783Types.TypeHelpers.IsValid( myIndustryGroup );
            }
            else if ( value is HamJet.Types.ISO11783Types.DeviceClass myDeviceClass )
            {
                isValid = HamJet.Types.ISO11783Types.TypeHelpers.IsValid( myDeviceClass );
            }
            else if ( value is HamJet.Types.ISO11783Types.Function myFunction )
            {
                isValid = HamJet.Types.ISO11783Types.TypeHelpers.IsValid( myFunction );
            }
            else if ( value is HamJet.Types.ISO11783Types.ManufacturerCode myManufacturerCode )
            {
                isValid = HamJet.Types.ISO11783Types.TypeHelpers.IsValid( myManufacturerCode );
            }
            else if ( value is HamJet.Types.ISO11783Types.AcknowledgementType myAcknowledgementType )
            {
                isValid = HamJet.Types.ISO11783Types.TypeHelpers.IsValid( myAcknowledgementType );
            }
            else if ( value is HamJet.Types.ISO11783Types.GroupFunction myGroupFunction )
            {
                isValid = HamJet.Types.ISO11783Types.TypeHelpers.IsValid( myGroupFunction );
            }

            return isValid;
        }

        public static bool IsInRange( object value )
        {
            bool isInRange = true;

            if ( value is HamJet.Types.ISO11783Types.IndustryGroup myIndustryGroup )
            {
                isInRange = HamJet.Types.ISO11783Types.TypeHelpers.IsInRange( myIndustryGroup );
            }
            else if ( value is HamJet.Types.ISO11783Types.DeviceClass myDeviceClass )
            {
                isInRange = HamJet.Types.ISO11783Types.TypeHelpers.IsInRange( myDeviceClass );
            }
            else if ( value is HamJet.Types.ISO11783Types.Function myFunction )
            {
                isInRange = HamJet.Types.ISO11783Types.TypeHelpers.IsInRange( myFunction );
            }
            else if ( value is HamJet.Types.ISO11783Types.ManufacturerCode myManufacturerCode )
            {
                isInRange = HamJet.Types.ISO11783Types.TypeHelpers.IsInRange( myManufacturerCode );
            }
            else if ( value is HamJet.Types.ISO11783Types.AcknowledgementType myAcknowledgementType )
            {
                isInRange = HamJet.Types.ISO11783Types.TypeHelpers.IsInRange( myAcknowledgementType );
            }
            else if ( value is HamJet.Types.ISO11783Types.GroupFunction myGroupFunction )
            {
                isInRange = HamJet.Types.ISO11783Types.TypeHelpers.IsInRange( myGroupFunction );
            }
            return isInRange;
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        private static bool IsValid( HamJet.Types.ISO11783Types.IndustryGroup myIndustryGroup )
        {
            switch ( myIndustryGroup )
            {
                case IndustryGroup.Global:
                case IndustryGroup.OnHighway:
                case IndustryGroup.AgricultureForestry:
                case IndustryGroup.Construction:
                case IndustryGroup.Marine:
                case IndustryGroup.IndustrialProcessControl:
                case IndustryGroup.Reserved0:
                case IndustryGroup.Reserved1:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.ISO11783Types.IndustryGroup myIndustryGroup )
        {
            switch ( myIndustryGroup )
            {
                case IndustryGroup.Global:
                case IndustryGroup.OnHighway:
                case IndustryGroup.AgricultureForestry:
                case IndustryGroup.Construction:
                case IndustryGroup.Marine:
                case IndustryGroup.IndustrialProcessControl:
                case IndustryGroup.Reserved0:
                case IndustryGroup.Reserved1:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.ISO11783Types.DeviceClass myDeviceClass )
        {
            switch ( myDeviceClass )
            {
                case DeviceClass.Reserved2000:
                case DeviceClass.SystemTools:
                case DeviceClass.SafetySystems:
                case DeviceClass.InternetworkDevice:
                case DeviceClass.PowerManagementLighting:
                case DeviceClass.Steering:
                case DeviceClass.Propulsion:
                case DeviceClass.Navigation:
                case DeviceClass.Communications:
                case DeviceClass.InstrumentationGeneral:
                case DeviceClass.HVAC:
                case DeviceClass.DeckCargoFishing:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.ISO11783Types.DeviceClass myDeviceClass )
        {
            switch ( myDeviceClass )
            {
                case DeviceClass.Reserved2000:
                case DeviceClass.SystemTools:
                case DeviceClass.SafetySystems:
                case DeviceClass.InternetworkDevice:
                case DeviceClass.PowerManagementLighting:
                case DeviceClass.Steering:
                case DeviceClass.Propulsion:
                case DeviceClass.Navigation:
                case DeviceClass.Communications:
                case DeviceClass.InstrumentationGeneral:
                case DeviceClass.HVAC:
                case DeviceClass.DeckCargoFishing:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.ISO11783Types.Function myFunction )
        {
            switch ( myFunction )
            {
                case Function.InternetworkGateway:
                case Function.InternetworkRouter:
                case Function.InternetworkBridge:
                case Function.InternetworkRepeater:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.ISO11783Types.Function myFunction )
        {
            switch ( myFunction )
            {
                case Function.InternetworkGateway:
                case Function.InternetworkRouter:
                case Function.InternetworkBridge:
                case Function.InternetworkRepeater:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.ISO11783Types.ManufacturerCode myManufacturerCode )
        {
            switch ( myManufacturerCode )
            {
                case ManufacturerCode.FWMurphy:
                case ManufacturerCode.HemisphereGPS:
                case ManufacturerCode.Airmar:
                case ManufacturerCode.Maretron:
                case ManufacturerCode.LowranceElectronics:
                case ManufacturerCode.MercuryMarine:
                case ManufacturerCode.NautibusElectronic:
                case ManufacturerCode.BlueWaterData:
                case ManufacturerCode.Westerbeke:
                case ManufacturerCode.OffshoreSystemsUK:
                case ManufacturerCode.Bombardier:
                case ManufacturerCode.CPacSystemsAB:
                case ManufacturerCode.XantrexTechnology:
                case ManufacturerCode.Yanmar:
                case ManufacturerCode.ABVolvoVolvoPenta:
                case ManufacturerCode.MoritzAerospace:
                case ManufacturerCode.BeedeElectrical:
                case ManufacturerCode.FloscanInstrument:
                case ManufacturerCode.JeppesenMarine:
                case ManufacturerCode.MysticValleyCommunications:
                case ManufacturerCode.ActiaCorporation:
                case ManufacturerCode.DisenosYTechnologia:
                case ManufacturerCode.DNAGroup:
                case ManufacturerCode.AetnaEngineering:
                case ManufacturerCode.EMMINetwork:
                case ManufacturerCode.ZFMarineElectronics:
                case ManufacturerCode.Garmin:
                case ManufacturerCode.YachtMonitoringSolutions:
                case ManufacturerCode.EvinrudeBRP:
                case ManufacturerCode.ERide:
                case ManufacturerCode.HondaMotor:
                case ManufacturerCode.HamiltonJet:
                case ManufacturerCode.Teleflex:
                case ManufacturerCode.Raymarine:
                case ManufacturerCode.Navionics:
                case ManufacturerCode.JapanRadionCo:
                case ManufacturerCode.NorthstarTechnologies:
                case ManufacturerCode.FurunoUSA:
                case ManufacturerCode.Trimble:
                case ManufacturerCode.Simrad:
                case ManufacturerCode.LITTON:
                case ManufacturerCode.KvasarAB:
                case ManufacturerCode.MMP:
                case ManufacturerCode.VectorCantech:
                case ManufacturerCode.SanshinIndustries:
                case ManufacturerCode.FariaInstruments:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.ISO11783Types.ManufacturerCode myManufacturerCode )
        {
            switch ( myManufacturerCode )
            {
                case ManufacturerCode.FWMurphy:
                case ManufacturerCode.HemisphereGPS:
                case ManufacturerCode.Airmar:
                case ManufacturerCode.Maretron:
                case ManufacturerCode.LowranceElectronics:
                case ManufacturerCode.MercuryMarine:
                case ManufacturerCode.NautibusElectronic:
                case ManufacturerCode.BlueWaterData:
                case ManufacturerCode.Westerbeke:
                case ManufacturerCode.OffshoreSystemsUK:
                case ManufacturerCode.Bombardier:
                case ManufacturerCode.CPacSystemsAB:
                case ManufacturerCode.XantrexTechnology:
                case ManufacturerCode.Yanmar:
                case ManufacturerCode.ABVolvoVolvoPenta:
                case ManufacturerCode.MoritzAerospace:
                case ManufacturerCode.BeedeElectrical:
                case ManufacturerCode.FloscanInstrument:
                case ManufacturerCode.JeppesenMarine:
                case ManufacturerCode.MysticValleyCommunications:
                case ManufacturerCode.ActiaCorporation:
                case ManufacturerCode.DisenosYTechnologia:
                case ManufacturerCode.DNAGroup:
                case ManufacturerCode.AetnaEngineering:
                case ManufacturerCode.EMMINetwork:
                case ManufacturerCode.ZFMarineElectronics:
                case ManufacturerCode.Garmin:
                case ManufacturerCode.YachtMonitoringSolutions:
                case ManufacturerCode.EvinrudeBRP:
                case ManufacturerCode.ERide:
                case ManufacturerCode.HondaMotor:
                case ManufacturerCode.HamiltonJet:
                case ManufacturerCode.Teleflex:
                case ManufacturerCode.Raymarine:
                case ManufacturerCode.Navionics:
                case ManufacturerCode.JapanRadionCo:
                case ManufacturerCode.NorthstarTechnologies:
                case ManufacturerCode.FurunoUSA:
                case ManufacturerCode.Trimble:
                case ManufacturerCode.Simrad:
                case ManufacturerCode.LITTON:
                case ManufacturerCode.KvasarAB:
                case ManufacturerCode.MMP:
                case ManufacturerCode.VectorCantech:
                case ManufacturerCode.SanshinIndustries:
                case ManufacturerCode.FariaInstruments:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.ISO11783Types.AcknowledgementType myAcknowledgementType )
        {
            switch ( myAcknowledgementType )
            {
                case AcknowledgementType.ACK:
                case AcknowledgementType.NACK:
                case AcknowledgementType.NACK_AD:
                case AcknowledgementType.NACK_Busy:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.ISO11783Types.AcknowledgementType myAcknowledgementType )
        {
            switch ( myAcknowledgementType )
            {
                case AcknowledgementType.ACK:
                case AcknowledgementType.NACK:
                case AcknowledgementType.NACK_AD:
                case AcknowledgementType.NACK_Busy:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.ISO11783Types.GroupFunction myGroupFunction )
        {
            switch ( myGroupFunction )
            {
                case GroupFunction.ConnectionModeRequestToSend:
                case GroupFunction.ConnectionModeClearToSend:
                case GroupFunction.EndOfMessageAcknowledgement:
                case GroupFunction.BroadcastAnnounceMessage:
                case GroupFunction.ConnectionAbort:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.ISO11783Types.GroupFunction myGroupFunction )
        {
            switch ( myGroupFunction )
            {
                case GroupFunction.ConnectionModeRequestToSend:
                case GroupFunction.ConnectionModeClearToSend:
                case GroupFunction.EndOfMessageAcknowledgement:
                case GroupFunction.BroadcastAnnounceMessage:
                case GroupFunction.ConnectionAbort:
                    return true;
                default:
                    return false;
            }
        }

    }

    // Enums

    // Unique identifier for use in the NAME field in IOS11783
    public enum IndustryGroup : uint
    {
        [Description("Global")]
        // 0x0
        Global = 0,
        [Description("On Highway")]
        OnHighway = 1,
        [Description("Agriculture Forestry")]
        AgricultureForestry = 2,
        [Description("Construction")]
        Construction = 3,
        [Description("Marine")]
        Marine = 4,
        [Description("Industrial Process Control")]
        IndustrialProcessControl = 5,
        [Description("Reserved0")]
        // 0x6
        Reserved0 = 6,
        [Description("Reserved1")]
        // 0x7
        Reserved1 = 7,
    };

    public static class IndustryGroupExtensions
    {
        public static string ToString(this IndustryGroup entry)
        {
            switch (entry)
            {
                case IndustryGroup.Global:
                    return "Global";
                case IndustryGroup.OnHighway:
                    return "On Highway";
                case IndustryGroup.AgricultureForestry:
                    return "Agriculture Forestry";
                case IndustryGroup.Construction:
                    return "Construction";
                case IndustryGroup.Marine:
                    return "Marine";
                case IndustryGroup.IndustrialProcessControl:
                    return "Industrial Process Control";
                case IndustryGroup.Reserved0:
                    return "Reserved0";
                case IndustryGroup.Reserved1:
                    return "Reserved1";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    // Provide a common NAME for a group of functions within a
    // connected network; when combined with an industry group can be correlated
    // to a common NAME, e.g. "planter" with "agricultural equipment"
    public enum DeviceClass : uint
    {
        [Description("Reserved 2000")]
        // 0x0
        Reserved2000 = 0,
        [Description("System Tools")]
        // 0xa
        SystemTools = 10,
        [Description("Safety Systems")]
        // 0x14
        SafetySystems = 20,
        [Description("Internetwork Device")]
        // 0x19
        InternetworkDevice = 25,
        [Description("Power Management Lighting")]
        // 0x1e
        PowerManagementLighting = 30,
        [Description("Steering")]
        // 0x28
        Steering = 40,
        [Description("Propulsion")]
        // 0x32
        Propulsion = 50,
        [Description("Navigation")]
        // 0x3c
        Navigation = 60,
        [Description("Communications")]
        // 0x46
        Communications = 70,
        [Description("Instrumentation General")]
        // 0x50
        InstrumentationGeneral = 80,
        [Description("HVAC")]
        // 0x5a
        HVAC = 90,
        [Description("Deck Cargo Fishing")]
        // 0x64
        DeckCargoFishing = 100,
    };

    public static class DeviceClassExtensions
    {
        public static string ToString(this DeviceClass entry)
        {
            switch (entry)
            {
                case DeviceClass.Reserved2000:
                    return "Reserved 2000";
                case DeviceClass.SystemTools:
                    return "System Tools";
                case DeviceClass.SafetySystems:
                    return "Safety Systems";
                case DeviceClass.InternetworkDevice:
                    return "Internetwork Device";
                case DeviceClass.PowerManagementLighting:
                    return "Power Management Lighting";
                case DeviceClass.Steering:
                    return "Steering";
                case DeviceClass.Propulsion:
                    return "Propulsion";
                case DeviceClass.Navigation:
                    return "Navigation";
                case DeviceClass.Communications:
                    return "Communications";
                case DeviceClass.InstrumentationGeneral:
                    return "Instrumentation General";
                case DeviceClass.HVAC:
                    return "HVAC";
                case DeviceClass.DeckCargoFishing:
                    return "Deck Cargo Fishing";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    // When value is 0-127, it is independent of any other field.
    // When value is 128-253, definition depends on device class.
    // When combined with industry group and device class, can be
    // correlated to a common NAME for specific hardware.
    public enum Function : uint
    {
        [Description("Internetwork Gateway")]
        // 0x82
        InternetworkGateway = 130,
        [Description("Internetwork Router")]
        // 0x8c
        InternetworkRouter = 140,
        [Description("Internetwork Bridge")]
        // 0x96
        InternetworkBridge = 150,
        [Description("Internetwork Repeater")]
        // 0xa0
        InternetworkRepeater = 160,
    };

    public static class FunctionExtensions
    {
        public static string ToString(this Function entry)
        {
            switch (entry)
            {
                case Function.InternetworkGateway:
                    return "Internetwork Gateway";
                case Function.InternetworkRouter:
                    return "Internetwork Router";
                case Function.InternetworkBridge:
                    return "Internetwork Bridge";
                case Function.InternetworkRepeater:
                    return "Internetwork Repeater";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    // Indicates manufacturer of ECU for which the NAME is being
    // referenced; independent of any other NAME field
    public enum ManufacturerCode : uint
    {
        [Description("HamiltonJet")]
        // 0x11b
        HamiltonJet = 283,
        [Description("ABVolvoVolvoPenta")]
        // 0xae
        ABVolvoVolvoPenta = 174,
        [Description("ActiaCorporation")]
        // 0xc7
        ActiaCorporation = 199,
        [Description("AetnaEngineering")]
        // 0xd7
        AetnaEngineering = 215,
        [Description("Airmar")]
        // 0x87
        Airmar = 135,
        [Description("BeedeElectrical")]
        // 0xb9
        BeedeElectrical = 185,
        [Description("BlueWaterData")]
        // 0x94
        BlueWaterData = 148,
        [Description("Bombardier")]
        // 0xa3
        Bombardier = 163,
        [Description("CPacSystemsAB")]
        // 0xa5
        CPacSystemsAB = 165,
        [Description("DNAGroup")]
        // 0xd3
        DNAGroup = 211,
        [Description("DisenosYTechnologia")]
        // 0xc9
        DisenosYTechnologia = 201,
        [Description("EMMINetwork")]
        // 0xe0
        EMMINetwork = 224,
        [Description("ERide")]
        // 0xf3
        ERide = 243,
        [Description("EvinrudeBRP")]
        // 0xeb
        EvinrudeBRP = 235,
        [Description("FWMurphy")]
        // 0x4e
        FWMurphy = 78,
        [Description("FariaInstruments")]
        // 0x747
        FariaInstruments = 1863,
        [Description("FloscanInstrument")]
        // 0xc0
        FloscanInstrument = 192,
        [Description("FurunoUSA")]
        // 0x73f
        FurunoUSA = 1855,
        [Description("Garmin")]
        // 0xe5
        Garmin = 229,
        [Description("HemisphereGPS")]
        // 0x58
        HemisphereGPS = 88,
        [Description("HondaMotor")]
        // 0x101
        HondaMotor = 257,
        [Description("JapanRadionCo")]
        // 0x73d
        JapanRadionCo = 1853,
        [Description("JeppesenMarine")]
        // 0xc1
        JeppesenMarine = 193,
        [Description("KvasarAB")]
        // 0x743
        KvasarAB = 1859,
        [Description("LITTON")]
        // 0x742
        LITTON = 1858,
        [Description("LowranceElectronics")]
        // 0x8c
        LowranceElectronics = 140,
        [Description("MMP")]
        // 0x744
        MMP = 1860,
        [Description("Maretron")]
        // 0x89
        Maretron = 137,
        [Description("MercuryMarine")]
        // 0x90
        MercuryMarine = 144,
        [Description("MoritzAerospace")]
        // 0xb0
        MoritzAerospace = 176,
        [Description("MysticValleyCommunications")]
        // 0xc6
        MysticValleyCommunications = 198,
        [Description("NautibusElectronic")]
        // 0x93
        NautibusElectronic = 147,
        [Description("Navionics")]
        // 0x73c
        Navionics = 1852,
        [Description("NorthstarTechnologies")]
        // 0x73e
        NorthstarTechnologies = 1854,
        [Description("OffshoreSystemsUK")]
        // 0xa1
        OffshoreSystemsUK = 161,
        [Description("Raymarine")]
        // 0x73b
        Raymarine = 1851,
        [Description("SanshinIndustries")]
        // 0x746
        SanshinIndustries = 1862,
        [Description("Simrad")]
        // 0x741
        Simrad = 1857,
        [Description("Teleflex")]
        // 0x73a
        Teleflex = 1850,
        [Description("Trimble")]
        // 0x740
        Trimble = 1856,
        [Description("VectorCantech")]
        // 0x745
        VectorCantech = 1861,
        [Description("Westerbeke")]
        // 0x9a
        Westerbeke = 154,
        [Description("XantrexTechnology")]
        // 0xa8
        XantrexTechnology = 168,
        [Description("YachtMonitoringSolutions")]
        // 0xe9
        YachtMonitoringSolutions = 233,
        [Description("Yanmar")]
        // 0xac
        Yanmar = 172,
        [Description("ZFMarineElectronics")]
        // 0xe4
        ZFMarineElectronics = 228,
    };

    public static class ManufacturerCodeExtensions
    {
        public static string ToString(this ManufacturerCode entry)
        {
            switch (entry)
            {
                case ManufacturerCode.FWMurphy:
                    return "FWMurphy";
                case ManufacturerCode.HemisphereGPS:
                    return "HemisphereGPS";
                case ManufacturerCode.Airmar:
                    return "Airmar";
                case ManufacturerCode.Maretron:
                    return "Maretron";
                case ManufacturerCode.LowranceElectronics:
                    return "LowranceElectronics";
                case ManufacturerCode.MercuryMarine:
                    return "MercuryMarine";
                case ManufacturerCode.NautibusElectronic:
                    return "NautibusElectronic";
                case ManufacturerCode.BlueWaterData:
                    return "BlueWaterData";
                case ManufacturerCode.Westerbeke:
                    return "Westerbeke";
                case ManufacturerCode.OffshoreSystemsUK:
                    return "OffshoreSystemsUK";
                case ManufacturerCode.Bombardier:
                    return "Bombardier";
                case ManufacturerCode.CPacSystemsAB:
                    return "CPacSystemsAB";
                case ManufacturerCode.XantrexTechnology:
                    return "XantrexTechnology";
                case ManufacturerCode.Yanmar:
                    return "Yanmar";
                case ManufacturerCode.ABVolvoVolvoPenta:
                    return "ABVolvoVolvoPenta";
                case ManufacturerCode.MoritzAerospace:
                    return "MoritzAerospace";
                case ManufacturerCode.BeedeElectrical:
                    return "BeedeElectrical";
                case ManufacturerCode.FloscanInstrument:
                    return "FloscanInstrument";
                case ManufacturerCode.JeppesenMarine:
                    return "JeppesenMarine";
                case ManufacturerCode.MysticValleyCommunications:
                    return "MysticValleyCommunications";
                case ManufacturerCode.ActiaCorporation:
                    return "ActiaCorporation";
                case ManufacturerCode.DisenosYTechnologia:
                    return "DisenosYTechnologia";
                case ManufacturerCode.DNAGroup:
                    return "DNAGroup";
                case ManufacturerCode.AetnaEngineering:
                    return "AetnaEngineering";
                case ManufacturerCode.EMMINetwork:
                    return "EMMINetwork";
                case ManufacturerCode.ZFMarineElectronics:
                    return "ZFMarineElectronics";
                case ManufacturerCode.Garmin:
                    return "Garmin";
                case ManufacturerCode.YachtMonitoringSolutions:
                    return "YachtMonitoringSolutions";
                case ManufacturerCode.EvinrudeBRP:
                    return "EvinrudeBRP";
                case ManufacturerCode.ERide:
                    return "ERide";
                case ManufacturerCode.HondaMotor:
                    return "HondaMotor";
                case ManufacturerCode.HamiltonJet:
                    return "HamiltonJet";
                case ManufacturerCode.Teleflex:
                    return "Teleflex";
                case ManufacturerCode.Raymarine:
                    return "Raymarine";
                case ManufacturerCode.Navionics:
                    return "Navionics";
                case ManufacturerCode.JapanRadionCo:
                    return "JapanRadionCo";
                case ManufacturerCode.NorthstarTechnologies:
                    return "NorthstarTechnologies";
                case ManufacturerCode.FurunoUSA:
                    return "FurunoUSA";
                case ManufacturerCode.Trimble:
                    return "Trimble";
                case ManufacturerCode.Simrad:
                    return "Simrad";
                case ManufacturerCode.LITTON:
                    return "LITTON";
                case ManufacturerCode.KvasarAB:
                    return "KvasarAB";
                case ManufacturerCode.MMP:
                    return "MMP";
                case ManufacturerCode.VectorCantech:
                    return "VectorCantech";
                case ManufacturerCode.SanshinIndustries:
                    return "SanshinIndustries";
                case ManufacturerCode.FariaInstruments:
                    return "FariaInstruments";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    // Type of acknowledgement
    public enum AcknowledgementType : uint
    {
        [Description("ACK")]
        // 0x0: Positive Acknowledge.
        ACK = 0,
        [Description("NACK")]
        // 0x1: Negative Acknowledge.
        NACK = 1,
        [Description("NACK_AD")]
        // 0x2: Access denied (PGN supported but access denied)
        NACK_AD = 2,
        [Description("NACK_Busy")]
        // 0x3: Cannot respond (PGN supported but ECU cannot respond now). Re-request the data at a later time.
        NACK_Busy = 3,
    };

    public static class AcknowledgementTypeExtensions
    {
        public static string ToString(this AcknowledgementType entry)
        {
            switch (entry)
            {
                case AcknowledgementType.ACK:
                    return "ACK";
                case AcknowledgementType.NACK:
                    return "NACK";
                case AcknowledgementType.NACK_AD:
                    return "NACK_AD";
                case AcknowledgementType.NACK_Busy:
                    return "NACK_Busy";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum GroupFunction : uint
    {
        [Description("Connection Mode Request To Send")]
        // 0x10
        ConnectionModeRequestToSend = 16,
        [Description("Connection Mode Clear To Send")]
        // 0x11
        ConnectionModeClearToSend = 17,
        [Description("End Of Message Acknowledgement")]
        // 0x13
        EndOfMessageAcknowledgement = 19,
        [Description("Broadcast Announce Message")]
        // 0x20
        BroadcastAnnounceMessage = 32,
        [Description("Connection Abort")]
        // 0xff
        ConnectionAbort = 255,
    };

    public static class GroupFunctionExtensions
    {
        public static string ToString(this GroupFunction entry)
        {
            switch (entry)
            {
                case GroupFunction.ConnectionModeRequestToSend:
                    return "Connection Mode Request To Send";
                case GroupFunction.ConnectionModeClearToSend:
                    return "Connection Mode Clear To Send";
                case GroupFunction.EndOfMessageAcknowledgement:
                    return "End Of Message Acknowledgement";
                case GroupFunction.BroadcastAnnounceMessage:
                    return "Broadcast Announce Message";
                case GroupFunction.ConnectionAbort:
                    return "Connection Abort";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }


    //////////////////////////////////////////////////////////////////////////
    // ADDRESS
    //////////////////////////////////////////////////////////////////////////
    public class Address : BaseNumericType
    {
        /* ISO11783 CAN device address. Values 0-251 identify devices; 252-255 are reserved for system use. */
        public enum Values : byte
        {
            // 0xfd: Invalid address for internal use only
            Invalid = 253,
            // 0xfe: Null address, not a usable device identity
            Null = 254,
            // 0xff: Broadcast destination, not a usable device identity
            Global = 255,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)251 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const byte _BaseMinimum = 0;
        private const byte _BaseMaximum = 251;
        public const byte _DefaultBaseValue = 255;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public Address()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public Address( double initialValue )
        {
            this.Value = initialValue;
        }

        public Address( Values initialValue )
        {
            this.BaseValue = (long)initialValue;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public override string State
        {
            get
            {
                string state = null;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState )
                {
                    state = this.SerialisedValue;
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;

        public override double NominalMaximum => ( ( (double)251 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => "";

        public override double Resolution => ( (double)1 / (double)1 );

        public override uint BaseWidth => 8;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                byte baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (byte)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = _DefaultBaseValue;
                    }
                    else
                    {
                        baseValue = (byte)( Math.Round( scaledValue ) );
                    }
                }

                return (long)baseValue;
            }

            set
            {
                byte baseValue = (byte)value;
                if ( ( _BaseMinimum <= baseValue ) &&
                     ( baseValue <= _BaseMaximum ) )
                {
                    // Convert to numeric value
                    double numericValue = ( ( (double)baseValue + _BaseOffset ) * _ScaleDivisor ) / _ScaleMultiplier;

                    this.SerialisedValue = numericValue.ToString();
                }
                else
                {
                    // Convert to state value
                    switch ( baseValue )
                    {
                        case (byte)Values.Invalid:
                        case (byte)Values.Null:
                        case (byte)Values.Global:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = String.Empty;
                            break;
                    }
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override bool IsInRange()
        {
            return ( ( _BaseMinimum <= (byte)this.BaseValue ) &&
                     ( (byte)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

            if ( isState )
            {
                return this.State;
            }
            else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
            {
                if ( includeUnits && !string.IsNullOrEmpty( this.Units ) )
                {
                    return $"{numericValue.ToString( this.Resolution )}{this.Units}";
                }
                else
                {
                    return numericValue.ToString( this.Resolution );
                }
            }
            else
            {
                return this.DefaultBaseValue.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            Address t = obj as Address;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( Address t )
        {
            if ( t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public override int GetHashCode()
        {
            return (int) this.BaseValue;
        }

        public static bool IsInRange( Address myAddress )
        {
            return ( ( _BaseMinimum <= (byte)myAddress.BaseValue ) &&
                     ( (byte)myAddress.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( Address myAddress )
        {
            return Address.IsInRange( myAddress );
        }

        public static implicit operator Address( UInt64 baseValue )
        {
            if ( baseValue > byte.MaxValue )
            {
                throw new InvalidCastException( $"Address instantiated with baseValue ({baseValue}) > byte.MaxValue ({byte.MaxValue})" );
            }
            else
            {
                var instance = new Address();
                instance.BaseValue = (long)(byte)baseValue;
                return instance;
            }
        }

        public static implicit operator Address( byte baseValue )
        {
            var instance = new Address();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class Address

    //////////////////////////////////////////////////////////////////////////
    // DEVICE CLASS INSTANCE
    //////////////////////////////////////////////////////////////////////////
    public class DeviceClassInstance : BaseNumericType
    {
        public enum Values : byte
        {
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)15 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const byte _BaseMinimum = 0;
        private const byte _BaseMaximum = 15;
        public const byte _DefaultBaseValue = 15;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public DeviceClassInstance()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public DeviceClassInstance( double initialValue )
        {
            this.Value = initialValue;
        }

        public DeviceClassInstance( Values initialValue )
        {
            this.BaseValue = (long)initialValue;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public override string State
        {
            get
            {
                string state = null;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState )
                {
                    state = this.SerialisedValue;
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;

        public override double NominalMaximum => ( ( (double)15 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => "";

        public override double Resolution => ( (double)1 / (double)1 );

        public override uint BaseWidth => 4;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                byte baseValue = _DefaultBaseValue;

                bool isState = false;

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (byte)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = _DefaultBaseValue;
                    }
                    else
                    {
                        baseValue = (byte)( Math.Round( scaledValue ) );
                    }
                }

                return (long)baseValue;
            }

            set
            {
                byte baseValue = (byte)value;
                if ( ( _BaseMinimum <= baseValue ) &&
                     ( baseValue <= _BaseMaximum ) )
                {
                    // Convert to numeric value
                    double numericValue = ( ( (double)baseValue + _BaseOffset ) * _ScaleDivisor ) / _ScaleMultiplier;

                    this.SerialisedValue = numericValue.ToString();
                }
                else
                {
                    // Convert to state value
                    switch ( baseValue )
                    {
                        default:
                            this.SerialisedValue = String.Empty;
                            break;
                    }
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override bool IsInRange()
        {
            return ( ( _BaseMinimum <= (byte)this.BaseValue ) &&
                     ( (byte)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = false;

            if ( isState )
            {
                return this.State;
            }
            else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
            {
                if ( includeUnits && !string.IsNullOrEmpty( this.Units ) )
                {
                    return $"{numericValue.ToString( this.Resolution )}{this.Units}";
                }
                else
                {
                    return numericValue.ToString( this.Resolution );
                }
            }
            else
            {
                return this.DefaultBaseValue.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            DeviceClassInstance t = obj as DeviceClassInstance;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( DeviceClassInstance t )
        {
            if ( t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public override int GetHashCode()
        {
            return (int) this.BaseValue;
        }

        public static bool IsInRange( DeviceClassInstance myDeviceClassInstance )
        {
            return ( ( _BaseMinimum <= (byte)myDeviceClassInstance.BaseValue ) &&
                     ( (byte)myDeviceClassInstance.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( DeviceClassInstance myDeviceClassInstance )
        {
            return DeviceClassInstance.IsInRange( myDeviceClassInstance );
        }

        public static implicit operator DeviceClassInstance( UInt64 baseValue )
        {
            if ( baseValue > byte.MaxValue )
            {
                throw new InvalidCastException( $"DeviceClassInstance instantiated with baseValue ({baseValue}) > byte.MaxValue ({byte.MaxValue})" );
            }
            else
            {
                var instance = new DeviceClassInstance();
                instance.BaseValue = (long)(byte)baseValue;
                return instance;
            }
        }

        public static implicit operator DeviceClassInstance( byte baseValue )
        {
            var instance = new DeviceClassInstance();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class DeviceClassInstance

    //////////////////////////////////////////////////////////////////////////
    // FUNCTION INSTANCE
    //////////////////////////////////////////////////////////////////////////
    public class FunctionInstance : BaseNumericType
    {
        /* Indicates specific occurrence of a function on a particular
device system of a network */
        public enum Values : byte
        {
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)31 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const byte _BaseMinimum = 0;
        private const byte _BaseMaximum = 31;
        public const byte _DefaultBaseValue = 31;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public FunctionInstance()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public FunctionInstance( double initialValue )
        {
            this.Value = initialValue;
        }

        public FunctionInstance( Values initialValue )
        {
            this.BaseValue = (long)initialValue;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public override string State
        {
            get
            {
                string state = null;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState )
                {
                    state = this.SerialisedValue;
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;

        public override double NominalMaximum => ( ( (double)31 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => "";

        public override double Resolution => ( (double)1 / (double)1 );

        public override uint BaseWidth => 5;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                byte baseValue = _DefaultBaseValue;

                bool isState = false;

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (byte)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = _DefaultBaseValue;
                    }
                    else
                    {
                        baseValue = (byte)( Math.Round( scaledValue ) );
                    }
                }

                return (long)baseValue;
            }

            set
            {
                byte baseValue = (byte)value;
                if ( ( _BaseMinimum <= baseValue ) &&
                     ( baseValue <= _BaseMaximum ) )
                {
                    // Convert to numeric value
                    double numericValue = ( ( (double)baseValue + _BaseOffset ) * _ScaleDivisor ) / _ScaleMultiplier;

                    this.SerialisedValue = numericValue.ToString();
                }
                else
                {
                    // Convert to state value
                    switch ( baseValue )
                    {
                        default:
                            this.SerialisedValue = String.Empty;
                            break;
                    }
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override bool IsInRange()
        {
            return ( ( _BaseMinimum <= (byte)this.BaseValue ) &&
                     ( (byte)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = false;

            if ( isState )
            {
                return this.State;
            }
            else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
            {
                if ( includeUnits && !string.IsNullOrEmpty( this.Units ) )
                {
                    return $"{numericValue.ToString( this.Resolution )}{this.Units}";
                }
                else
                {
                    return numericValue.ToString( this.Resolution );
                }
            }
            else
            {
                return this.DefaultBaseValue.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            FunctionInstance t = obj as FunctionInstance;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( FunctionInstance t )
        {
            if ( t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public override int GetHashCode()
        {
            return (int) this.BaseValue;
        }

        public static bool IsInRange( FunctionInstance myFunctionInstance )
        {
            return ( ( _BaseMinimum <= (byte)myFunctionInstance.BaseValue ) &&
                     ( (byte)myFunctionInstance.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( FunctionInstance myFunctionInstance )
        {
            return FunctionInstance.IsInRange( myFunctionInstance );
        }

        public static implicit operator FunctionInstance( UInt64 baseValue )
        {
            if ( baseValue > byte.MaxValue )
            {
                throw new InvalidCastException( $"FunctionInstance instantiated with baseValue ({baseValue}) > byte.MaxValue ({byte.MaxValue})" );
            }
            else
            {
                var instance = new FunctionInstance();
                instance.BaseValue = (long)(byte)baseValue;
                return instance;
            }
        }

        public static implicit operator FunctionInstance( byte baseValue )
        {
            var instance = new FunctionInstance();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class FunctionInstance

    //////////////////////////////////////////////////////////////////////////
    // ECU INSTANCE
    //////////////////////////////////////////////////////////////////////////
    public class ECUInstance : BaseNumericType
    {
        /* Indicates which of a group of ECUs associated with a given
function is referenced */
        public enum Values : byte
        {
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)7 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const byte _BaseMinimum = 0;
        private const byte _BaseMaximum = 7;
        public const byte _DefaultBaseValue = 7;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public ECUInstance()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public ECUInstance( double initialValue )
        {
            this.Value = initialValue;
        }

        public ECUInstance( Values initialValue )
        {
            this.BaseValue = (long)initialValue;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public override string State
        {
            get
            {
                string state = null;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState )
                {
                    state = this.SerialisedValue;
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;

        public override double NominalMaximum => ( ( (double)7 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => "";

        public override double Resolution => ( (double)1 / (double)1 );

        public override uint BaseWidth => 3;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                byte baseValue = _DefaultBaseValue;

                bool isState = false;

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (byte)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = _DefaultBaseValue;
                    }
                    else
                    {
                        baseValue = (byte)( Math.Round( scaledValue ) );
                    }
                }

                return (long)baseValue;
            }

            set
            {
                byte baseValue = (byte)value;
                if ( ( _BaseMinimum <= baseValue ) &&
                     ( baseValue <= _BaseMaximum ) )
                {
                    // Convert to numeric value
                    double numericValue = ( ( (double)baseValue + _BaseOffset ) * _ScaleDivisor ) / _ScaleMultiplier;

                    this.SerialisedValue = numericValue.ToString();
                }
                else
                {
                    // Convert to state value
                    switch ( baseValue )
                    {
                        default:
                            this.SerialisedValue = String.Empty;
                            break;
                    }
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override bool IsInRange()
        {
            return ( ( _BaseMinimum <= (byte)this.BaseValue ) &&
                     ( (byte)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = false;

            if ( isState )
            {
                return this.State;
            }
            else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
            {
                if ( includeUnits && !string.IsNullOrEmpty( this.Units ) )
                {
                    return $"{numericValue.ToString( this.Resolution )}{this.Units}";
                }
                else
                {
                    return numericValue.ToString( this.Resolution );
                }
            }
            else
            {
                return this.DefaultBaseValue.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            ECUInstance t = obj as ECUInstance;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( ECUInstance t )
        {
            if ( t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public override int GetHashCode()
        {
            return (int) this.BaseValue;
        }

        public static bool IsInRange( ECUInstance myECUInstance )
        {
            return ( ( _BaseMinimum <= (byte)myECUInstance.BaseValue ) &&
                     ( (byte)myECUInstance.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( ECUInstance myECUInstance )
        {
            return ECUInstance.IsInRange( myECUInstance );
        }

        public static implicit operator ECUInstance( UInt64 baseValue )
        {
            if ( baseValue > byte.MaxValue )
            {
                throw new InvalidCastException( $"ECUInstance instantiated with baseValue ({baseValue}) > byte.MaxValue ({byte.MaxValue})" );
            }
            else
            {
                var instance = new ECUInstance();
                instance.BaseValue = (long)(byte)baseValue;
                return instance;
            }
        }

        public static implicit operator ECUInstance( byte baseValue )
        {
            var instance = new ECUInstance();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class ECUInstance

    //////////////////////////////////////////////////////////////////////////
    // SECONDS
    //////////////////////////////////////////////////////////////////////////
    public class Seconds : BaseNumericType
    {
        /* SPN 959: Seconds
The seconds component of the current time of day. This should be reported as the seconds component of the current
time at UTC (Universal Time Coordinate), a.k.a. GMT; however, it may be reported as the seconds component of the
current time at a local time zone. The Local Hour Offset parameter (SPN 1602) is used to indicate if the time of day
(SPNs 959, 960, and 961) is the current UTC time or a local time zone time. Refer to SPN 1602 for details.
Data Range: 0 to 62.5 s (0 to 250).
Reserved Special Value Range: 251 to 255.
Operational Range: 0 to 59.75 s (0 to 239), which determines the range of this type. */
        public enum Values : byte
        {
            // 0xfe
            Error = 254,
            // 0xff
            NotFitted = 255,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)4 ) + 0.0;
        public const double MaximumValue = ( ( (double)239 * (double)1 ) / (double)4 ) + 0.0;

        private const int _BaseOffset = 0;
        private const byte _BaseMinimum = 0;
        private const byte _BaseMaximum = 239;
        private const byte _DefaultBaseValue = (byte)Values.NotFitted;

        private const long _ScaleMultiplier = 4;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public Seconds()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public Seconds( double initialValue )
        {
            this.Value = initialValue;
        }

        public Seconds( Values initialValue )
        {
            this.BaseValue = (long)initialValue;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public override string State
        {
            get
            {
                string state = null;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState )
                {
                    state = this.SerialisedValue;
                }
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)0 * (double)1 ) / (double)4 ) + 0.0;

        public override double NominalMaximum => ( ( (double)239 * (double)1 ) / (double)4 ) + 0.0;

        public override string Units => " s";

        public override double Resolution => ( (double)1 / (double)4 );

        public override uint BaseWidth => 8;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                byte baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (byte)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (byte)( Values.Error );
                    }
                    else
                    {
                        baseValue = (byte)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (byte)Values.Error;
                }

                return (long)baseValue;
            }

            set
            {
                byte baseValue = (byte)value;
                if ( ( _BaseMinimum <= baseValue ) &&
                     ( baseValue <= _BaseMaximum ) )
                {
                    // Convert to numeric value
                    double numericValue = ( ( (double)baseValue + _BaseOffset ) * _ScaleDivisor ) / _ScaleMultiplier;

                    this.SerialisedValue = numericValue.ToString();
                }
                else
                {
                    // Convert to state value
                    switch ( baseValue )
                    {
                        case (byte)Values.Error:
                        case (byte)Values.NotFitted:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
                            break;
                    }
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override bool IsInRange()
        {
            return ( ( _BaseMinimum <= (byte)this.BaseValue ) &&
                     ( (byte)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Return true for any type entries marked as valid
            switch ( (byte)this.BaseValue )
            {
            case (byte)Values.NotFitted:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

            if ( isState )
            {
                return this.State;
            }
            else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
            {
                if ( includeUnits && !string.IsNullOrEmpty( this.Units ) )
                {
                    return $"{numericValue.ToString( this.Resolution )}{this.Units}";
                }
                else
                {
                    return numericValue.ToString( this.Resolution );
                }
            }
            else
            {
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            Seconds t = obj as Seconds;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( Seconds t )
        {
            if ( t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public override int GetHashCode()
        {
            return (int) this.BaseValue;
        }

        public static bool IsInRange( Seconds mySeconds )
        {
            return ( ( _BaseMinimum <= (byte)mySeconds.BaseValue ) &&
                     ( (byte)mySeconds.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( Seconds mySeconds )
        {
            // return true for any type entries marked as valid
            switch ((byte)mySeconds.BaseValue)
            {
            case (byte)Values.NotFitted:
                return true;
            default:
                break;
            }

            return Seconds.IsInRange( mySeconds );
        }

        public static implicit operator Seconds( UInt64 baseValue )
        {
            if ( baseValue > byte.MaxValue )
            {
                throw new InvalidCastException( $"Seconds instantiated with baseValue ({baseValue}) > byte.MaxValue ({byte.MaxValue})" );
            }
            else
            {
                var instance = new Seconds();
                instance.BaseValue = (long)(byte)baseValue;
                return instance;
            }
        }

        public static implicit operator Seconds( byte baseValue )
        {
            var instance = new Seconds();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class Seconds

    //////////////////////////////////////////////////////////////////////////
    // MINUTES
    //////////////////////////////////////////////////////////////////////////
    public class Minutes : BaseNumericType
    {
        /* SPN 960: Minutes
The minutes component of the current time of day. This should be reported as the minutes component of the current time
at UTC (Universal Time Coordinate), a.k.a. GMT; however, it may be reported as the minutes component of the current
time at a local time zone. The Local Hour Offset parameter (SPN 1602) is used to indicate if the time of day (SPNs 959,
960, and 961) is the current UTC time or a local time zone time. Refer to SPN 1602 for details.
Data Range: 0 to 250 min.
Reserved Special Value Range: 251 to 255.
Operational Range: 0 to 59 min, which determines the range of this type. */
        public enum Values : byte
        {
            // 0xfe
            Error = 254,
            // 0xff
            NotFitted = 255,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)59 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const byte _BaseMinimum = 0;
        private const byte _BaseMaximum = 59;
        private const byte _DefaultBaseValue = (byte)Values.NotFitted;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public Minutes()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public Minutes( double initialValue )
        {
            this.Value = initialValue;
        }

        public Minutes( Values initialValue )
        {
            this.BaseValue = (long)initialValue;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public override string State
        {
            get
            {
                string state = null;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState )
                {
                    state = this.SerialisedValue;
                }
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;

        public override double NominalMaximum => ( ( (double)59 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => " min";

        public override double Resolution => ( (double)1 / (double)1 );

        public override uint BaseWidth => 8;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                byte baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (byte)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (byte)( Values.Error );
                    }
                    else
                    {
                        baseValue = (byte)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (byte)Values.Error;
                }

                return (long)baseValue;
            }

            set
            {
                byte baseValue = (byte)value;
                if ( ( _BaseMinimum <= baseValue ) &&
                     ( baseValue <= _BaseMaximum ) )
                {
                    // Convert to numeric value
                    double numericValue = ( ( (double)baseValue + _BaseOffset ) * _ScaleDivisor ) / _ScaleMultiplier;

                    this.SerialisedValue = numericValue.ToString();
                }
                else
                {
                    // Convert to state value
                    switch ( baseValue )
                    {
                        case (byte)Values.Error:
                        case (byte)Values.NotFitted:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
                            break;
                    }
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override bool IsInRange()
        {
            return ( ( _BaseMinimum <= (byte)this.BaseValue ) &&
                     ( (byte)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Return true for any type entries marked as valid
            switch ( (byte)this.BaseValue )
            {
            case (byte)Values.NotFitted:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

            if ( isState )
            {
                return this.State;
            }
            else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
            {
                if ( includeUnits && !string.IsNullOrEmpty( this.Units ) )
                {
                    return $"{numericValue.ToString( this.Resolution )}{this.Units}";
                }
                else
                {
                    return numericValue.ToString( this.Resolution );
                }
            }
            else
            {
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            Minutes t = obj as Minutes;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( Minutes t )
        {
            if ( t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public override int GetHashCode()
        {
            return (int) this.BaseValue;
        }

        public static bool IsInRange( Minutes myMinutes )
        {
            return ( ( _BaseMinimum <= (byte)myMinutes.BaseValue ) &&
                     ( (byte)myMinutes.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( Minutes myMinutes )
        {
            // return true for any type entries marked as valid
            switch ((byte)myMinutes.BaseValue)
            {
            case (byte)Values.NotFitted:
                return true;
            default:
                break;
            }

            return Minutes.IsInRange( myMinutes );
        }

        public static implicit operator Minutes( UInt64 baseValue )
        {
            if ( baseValue > byte.MaxValue )
            {
                throw new InvalidCastException( $"Minutes instantiated with baseValue ({baseValue}) > byte.MaxValue ({byte.MaxValue})" );
            }
            else
            {
                var instance = new Minutes();
                instance.BaseValue = (long)(byte)baseValue;
                return instance;
            }
        }

        public static implicit operator Minutes( byte baseValue )
        {
            var instance = new Minutes();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class Minutes

    //////////////////////////////////////////////////////////////////////////
    // HOURS
    //////////////////////////////////////////////////////////////////////////
    public class Hours : BaseNumericType
    {
        /* SPN 961: Hours
The hour component of the current time of day. This should be reported as the hour component of the current time at
UTC (Universal Time Coordinate), a.k.a. GMT; however, it may be reported as the hour component of the current time at
a local time zone. The Local Hour Offset parameter (SPN 1602) is used to indicate if time of day (SPNs 959, 960, and
961) is the current UTC time or a local time zone time. Refer to SPN 1602 for details.
Data Range: 0 to 250 h.
Reserved Special Value Range: 251 to 255.
Operational Range: 0 to 23 h, i.e. a 24-hour clock, which determines the range of this type. */
        public enum Values : byte
        {
            // 0xfe
            Error = 254,
            // 0xff
            NotFitted = 255,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)23 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const byte _BaseMinimum = 0;
        private const byte _BaseMaximum = 23;
        private const byte _DefaultBaseValue = (byte)Values.NotFitted;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public Hours()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public Hours( double initialValue )
        {
            this.Value = initialValue;
        }

        public Hours( Values initialValue )
        {
            this.BaseValue = (long)initialValue;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public override string State
        {
            get
            {
                string state = null;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState )
                {
                    state = this.SerialisedValue;
                }
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;

        public override double NominalMaximum => ( ( (double)23 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => " h";

        public override double Resolution => ( (double)1 / (double)1 );

        public override uint BaseWidth => 8;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                byte baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (byte)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (byte)( Values.Error );
                    }
                    else
                    {
                        baseValue = (byte)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (byte)Values.Error;
                }

                return (long)baseValue;
            }

            set
            {
                byte baseValue = (byte)value;
                if ( ( _BaseMinimum <= baseValue ) &&
                     ( baseValue <= _BaseMaximum ) )
                {
                    // Convert to numeric value
                    double numericValue = ( ( (double)baseValue + _BaseOffset ) * _ScaleDivisor ) / _ScaleMultiplier;

                    this.SerialisedValue = numericValue.ToString();
                }
                else
                {
                    // Convert to state value
                    switch ( baseValue )
                    {
                        case (byte)Values.Error:
                        case (byte)Values.NotFitted:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
                            break;
                    }
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override bool IsInRange()
        {
            return ( ( _BaseMinimum <= (byte)this.BaseValue ) &&
                     ( (byte)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Return true for any type entries marked as valid
            switch ( (byte)this.BaseValue )
            {
            case (byte)Values.NotFitted:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

            if ( isState )
            {
                return this.State;
            }
            else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
            {
                if ( includeUnits && !string.IsNullOrEmpty( this.Units ) )
                {
                    return $"{numericValue.ToString( this.Resolution )}{this.Units}";
                }
                else
                {
                    return numericValue.ToString( this.Resolution );
                }
            }
            else
            {
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            Hours t = obj as Hours;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( Hours t )
        {
            if ( t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public override int GetHashCode()
        {
            return (int) this.BaseValue;
        }

        public static bool IsInRange( Hours myHours )
        {
            return ( ( _BaseMinimum <= (byte)myHours.BaseValue ) &&
                     ( (byte)myHours.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( Hours myHours )
        {
            // return true for any type entries marked as valid
            switch ((byte)myHours.BaseValue)
            {
            case (byte)Values.NotFitted:
                return true;
            default:
                break;
            }

            return Hours.IsInRange( myHours );
        }

        public static implicit operator Hours( UInt64 baseValue )
        {
            if ( baseValue > byte.MaxValue )
            {
                throw new InvalidCastException( $"Hours instantiated with baseValue ({baseValue}) > byte.MaxValue ({byte.MaxValue})" );
            }
            else
            {
                var instance = new Hours();
                instance.BaseValue = (long)(byte)baseValue;
                return instance;
            }
        }

        public static implicit operator Hours( byte baseValue )
        {
            var instance = new Hours();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class Hours

    //////////////////////////////////////////////////////////////////////////
    // MONTH
    //////////////////////////////////////////////////////////////////////////
    public class Month : BaseNumericType
    {
        /* SPN 963: Month
The month component of the current calendar date. This should be reported as the month component of the current date
at UTC (Universal Time Coordinate), a.k.a. GMT; however, it may be reported as the month component of the current
date at a local time zone. The Local Hour Offset parameter (SPN 1602) is used to indicate if the calendar date (SPNs
962, 963, and 964) is the current UTC date or a local time zone date. Refer to SPN 1602 for details.
NOTE - A value of 0 for the month is null. The value 1 identifies January; 2 identifies February; etc
Data Range: 0 to 250 months.
Reserved Special Value Range: 251 to 255.
Operational Range: 1 to 12 (January to December), which determines the range of this type. */
        public enum Values : byte
        {
            // 0x0
            Null = 0,
            // 0xfe
            Error = 254,
            // 0xff
            NotFitted = 255,
        };

        public const double MinimumValue = ( ( (double)1 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)12 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const byte _BaseMinimum = 1;
        private const byte _BaseMaximum = 12;
        private const byte _DefaultBaseValue = (byte)Values.NotFitted;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public Month()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public Month( double initialValue )
        {
            this.Value = initialValue;
        }

        public Month( Values initialValue )
        {
            this.BaseValue = (long)initialValue;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public override string State
        {
            get
            {
                string state = null;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState )
                {
                    state = this.SerialisedValue;
                }
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)1 * (double)1 ) / (double)1 ) + 0.0;

        public override double NominalMaximum => ( ( (double)12 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => "";

        public override double Resolution => ( (double)1 / (double)1 );

        public override uint BaseWidth => 8;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                byte baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (byte)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (byte)( Values.Error );
                    }
                    else
                    {
                        baseValue = (byte)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (byte)Values.Error;
                }

                return (long)baseValue;
            }

            set
            {
                byte baseValue = (byte)value;
                if ( ( _BaseMinimum <= baseValue ) &&
                     ( baseValue <= _BaseMaximum ) )
                {
                    // Convert to numeric value
                    double numericValue = ( ( (double)baseValue + _BaseOffset ) * _ScaleDivisor ) / _ScaleMultiplier;

                    this.SerialisedValue = numericValue.ToString();
                }
                else
                {
                    // Convert to state value
                    switch ( baseValue )
                    {
                        case (byte)Values.Null:
                        case (byte)Values.Error:
                        case (byte)Values.NotFitted:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
                            break;
                    }
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override bool IsInRange()
        {
            return ( ( _BaseMinimum <= (byte)this.BaseValue ) &&
                     ( (byte)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Return true for any type entries marked as valid
            switch ( (byte)this.BaseValue )
            {
            case (byte)Values.NotFitted:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

            if ( isState )
            {
                return this.State;
            }
            else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
            {
                if ( includeUnits && !string.IsNullOrEmpty( this.Units ) )
                {
                    return $"{numericValue.ToString( this.Resolution )}{this.Units}";
                }
                else
                {
                    return numericValue.ToString( this.Resolution );
                }
            }
            else
            {
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            Month t = obj as Month;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( Month t )
        {
            if ( t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public override int GetHashCode()
        {
            return (int) this.BaseValue;
        }

        public static bool IsInRange( Month myMonth )
        {
            return ( ( _BaseMinimum <= (byte)myMonth.BaseValue ) &&
                     ( (byte)myMonth.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( Month myMonth )
        {
            // return true for any type entries marked as valid
            switch ((byte)myMonth.BaseValue)
            {
            case (byte)Values.NotFitted:
                return true;
            default:
                break;
            }

            return Month.IsInRange( myMonth );
        }

        public static implicit operator Month( UInt64 baseValue )
        {
            if ( baseValue > byte.MaxValue )
            {
                throw new InvalidCastException( $"Month instantiated with baseValue ({baseValue}) > byte.MaxValue ({byte.MaxValue})" );
            }
            else
            {
                var instance = new Month();
                instance.BaseValue = (long)(byte)baseValue;
                return instance;
            }
        }

        public static implicit operator Month( byte baseValue )
        {
            var instance = new Month();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class Month

    //////////////////////////////////////////////////////////////////////////
    // DAY OF MONTH
    //////////////////////////////////////////////////////////////////////////
    public class DayOfMonth : BaseNumericType
    {
        /* SPN 962: Day (renamed here to Day Of Month for additional clarity).
The day component of the current calendar date. This should be reported as the day component of the current date at
UTC (Universal Time Coordinate), a.k.a. GMT; however, it may be reported as the day component of the current date at a
local time zone. The Local Hour Offset parameter (SPN 1602) is used to indicate if the calendar date (SPNs 962, 963,
and 964) is the current UTC date or a local time zone date. Refer to SPN 1602 for details.
NOTE - A value of 0 for the date is null. The values 1, 2, 3, and 4 are used to identify the first day of the month; 5, 6, 7,
and 8 identify the second day of the month; etc.
Data Range: 0 to 62.5 days (0 to 250).
Reserved Special Value Range: 251 to 255.
Operational Range: 0.25 to 31.75 (1 to 127), which determines the range of this type.
If converting from integer days, 1 to 31 (BaseT: 4 to 124).

Editors Note:
There are two ways to deal with this strange seeming resolution at the application level:
1) Deal in whole integer days
The usual type conversion functions handle this correctly, but take care if using the base value directly.
A source that is converting from integer days will send BaseT: 4, 8, 12... which will be correctly converted back to 1, 2, 3...
2) Deal in fractional days
The usual type conversions can also handle this correctly, but only if the source value is first modified to correctly represent fractional days.
For the first of the month: 0.25 => 00:00 to 05:59, 0.50 => 06:00 to 11:59, 0.75 => 12:00 to 17:59, 1.00 => 18:00 to 23:59.
e.g., given integer hour and day values:
int quarter_of_day = (hour / 6) + 1; // 1 to 4
float day_of_month = (day - 1) + (0.25f * quarter_of_day)
The motivation to deal in fractional days is to allow simplified handling for constrained devices, and for redundancy that allows cross-validation,
particularly in the case where fields are updated/cached individually and non-atomically, especially around midnight.
For example, seeing time=00:00 (midnight) with day=1.00 means that it's likely that a race has happened and the time and day values are not synchronised yet.
The application can then decide whether to discard/reconcile/retry, etc.
If this race condition happened where the source and/or client only dealt in integer days, it would cause the client to jump back in time by a day.

I couldn't find anything in the spec that says which approach should be taken, so I think this is just up to the application to decide.
A robust consumer would tolerate either type of sender. A source that is sending fractional days (e.g. BaseT: 5, day: 1.25) will correctly be decoded to 1.25,
but the usual techniques of rounding or flooring (via a conversion function or native type conversion) to integer would result in an incorrect value of 1.
The correct way to find the integer day from this type, regardless of the sender, is therefore to always round up. */
        public enum Values : byte
        {
            // 0x0
            Null = 0,
            // 0xfe
            Error = 254,
            // 0xff
            NotFitted = 255,
        };

        public const double MinimumValue = ( ( (double)1 * (double)1 ) / (double)4 ) + 0.0;
        public const double MaximumValue = ( ( (double)127 * (double)1 ) / (double)4 ) + 0.0;

        private const int _BaseOffset = 0;
        private const byte _BaseMinimum = 1;
        private const byte _BaseMaximum = 127;
        private const byte _DefaultBaseValue = (byte)Values.NotFitted;

        private const long _ScaleMultiplier = 4;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public DayOfMonth()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public DayOfMonth( double initialValue )
        {
            this.Value = initialValue;
        }

        public DayOfMonth( Values initialValue )
        {
            this.BaseValue = (long)initialValue;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public override string State
        {
            get
            {
                string state = null;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState )
                {
                    state = this.SerialisedValue;
                }
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)1 * (double)1 ) / (double)4 ) + 0.0;

        public override double NominalMaximum => ( ( (double)127 * (double)1 ) / (double)4 ) + 0.0;

        public override string Units => "";

        public override double Resolution => ( (double)1 / (double)4 );

        public override uint BaseWidth => 8;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                byte baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (byte)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (byte)( Values.Error );
                    }
                    else
                    {
                        baseValue = (byte)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (byte)Values.Error;
                }

                return (long)baseValue;
            }

            set
            {
                byte baseValue = (byte)value;
                if ( ( _BaseMinimum <= baseValue ) &&
                     ( baseValue <= _BaseMaximum ) )
                {
                    // Convert to numeric value
                    double numericValue = ( ( (double)baseValue + _BaseOffset ) * _ScaleDivisor ) / _ScaleMultiplier;

                    this.SerialisedValue = numericValue.ToString();
                }
                else
                {
                    // Convert to state value
                    switch ( baseValue )
                    {
                        case (byte)Values.Null:
                        case (byte)Values.Error:
                        case (byte)Values.NotFitted:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
                            break;
                    }
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override bool IsInRange()
        {
            return ( ( _BaseMinimum <= (byte)this.BaseValue ) &&
                     ( (byte)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Return true for any type entries marked as valid
            switch ( (byte)this.BaseValue )
            {
            case (byte)Values.NotFitted:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

            if ( isState )
            {
                return this.State;
            }
            else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
            {
                if ( includeUnits && !string.IsNullOrEmpty( this.Units ) )
                {
                    return $"{numericValue.ToString( this.Resolution )}{this.Units}";
                }
                else
                {
                    return numericValue.ToString( this.Resolution );
                }
            }
            else
            {
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            DayOfMonth t = obj as DayOfMonth;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( DayOfMonth t )
        {
            if ( t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public override int GetHashCode()
        {
            return (int) this.BaseValue;
        }

        public static bool IsInRange( DayOfMonth myDayOfMonth )
        {
            return ( ( _BaseMinimum <= (byte)myDayOfMonth.BaseValue ) &&
                     ( (byte)myDayOfMonth.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( DayOfMonth myDayOfMonth )
        {
            // return true for any type entries marked as valid
            switch ((byte)myDayOfMonth.BaseValue)
            {
            case (byte)Values.NotFitted:
                return true;
            default:
                break;
            }

            return DayOfMonth.IsInRange( myDayOfMonth );
        }

        public static implicit operator DayOfMonth( UInt64 baseValue )
        {
            if ( baseValue > byte.MaxValue )
            {
                throw new InvalidCastException( $"DayOfMonth instantiated with baseValue ({baseValue}) > byte.MaxValue ({byte.MaxValue})" );
            }
            else
            {
                var instance = new DayOfMonth();
                instance.BaseValue = (long)(byte)baseValue;
                return instance;
            }
        }

        public static implicit operator DayOfMonth( byte baseValue )
        {
            var instance = new DayOfMonth();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class DayOfMonth

    //////////////////////////////////////////////////////////////////////////
    // YEAR
    //////////////////////////////////////////////////////////////////////////
    public class Year : BaseNumericType
    {
        /* SPN 964: Year
The year component of the current calendar date. This should be reported as the year component of the current date at
UTC (Universal Time Coordinate), a.k.a. GMT; however, it may be reported as the year component of the current date at
a local time zone. The Local Hour Offset parameter (SPN 1602) is used to indicate if the calendar date (SPNs 962, 963,
and 964) is the current UTC date or a local time zone date. Refer to SPN 1602 for details.
NOTE - A value of 0 for the year identifies the year 1985; a value of 1 identifies 1986; etc.
Data Range: 1985 to 2235 (0 to 250).
Reserved Special Value Range: 251 to 255.
Operational Range: 1985 to 2235 (same as Data Range), which determines the range of this type. */
        public enum Values : byte
        {
            // 0xfe
            Error = 254,
            // 0xff
            NotFitted = 255,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)1 ) + 1985.0;
        public const double MaximumValue = ( ( (double)250 * (double)1 ) / (double)1 ) + 1985.0;

        private const int _BaseOffset = 1985;
        private const byte _BaseMinimum = 0;
        private const byte _BaseMaximum = 250;
        private const byte _DefaultBaseValue = (byte)Values.NotFitted;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public Year()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public Year( double initialValue )
        {
            this.Value = initialValue;
        }

        public Year( Values initialValue )
        {
            this.BaseValue = (long)initialValue;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public override string State
        {
            get
            {
                string state = null;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState )
                {
                    state = this.SerialisedValue;
                }
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)0 * (double)1 ) / (double)1 ) + 1985.0;

        public override double NominalMaximum => ( ( (double)250 * (double)1 ) / (double)1 ) + 1985.0;

        public override string Units => "";

        public override double Resolution => ( (double)1 / (double)1 );

        public override uint BaseWidth => 8;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                byte baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (byte)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (byte)( Values.Error );
                    }
                    else
                    {
                        baseValue = (byte)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (byte)Values.Error;
                }

                return (long)baseValue;
            }

            set
            {
                byte baseValue = (byte)value;
                if ( ( _BaseMinimum <= baseValue ) &&
                     ( baseValue <= _BaseMaximum ) )
                {
                    // Convert to numeric value
                    double numericValue = ( ( (double)baseValue + _BaseOffset ) * _ScaleDivisor ) / _ScaleMultiplier;

                    this.SerialisedValue = numericValue.ToString();
                }
                else
                {
                    // Convert to state value
                    switch ( baseValue )
                    {
                        case (byte)Values.Error:
                        case (byte)Values.NotFitted:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
                            break;
                    }
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override bool IsInRange()
        {
            return ( ( _BaseMinimum <= (byte)this.BaseValue ) &&
                     ( (byte)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Return true for any type entries marked as valid
            switch ( (byte)this.BaseValue )
            {
            case (byte)Values.NotFitted:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

            if ( isState )
            {
                return this.State;
            }
            else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
            {
                if ( includeUnits && !string.IsNullOrEmpty( this.Units ) )
                {
                    return $"{numericValue.ToString( this.Resolution )}{this.Units}";
                }
                else
                {
                    return numericValue.ToString( this.Resolution );
                }
            }
            else
            {
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            Year t = obj as Year;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( Year t )
        {
            if ( t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public override int GetHashCode()
        {
            return (int) this.BaseValue;
        }

        public static bool IsInRange( Year myYear )
        {
            return ( ( _BaseMinimum <= (byte)myYear.BaseValue ) &&
                     ( (byte)myYear.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( Year myYear )
        {
            // return true for any type entries marked as valid
            switch ((byte)myYear.BaseValue)
            {
            case (byte)Values.NotFitted:
                return true;
            default:
                break;
            }

            return Year.IsInRange( myYear );
        }

        public static implicit operator Year( UInt64 baseValue )
        {
            if ( baseValue > byte.MaxValue )
            {
                throw new InvalidCastException( $"Year instantiated with baseValue ({baseValue}) > byte.MaxValue ({byte.MaxValue})" );
            }
            else
            {
                var instance = new Year();
                instance.BaseValue = (long)(byte)baseValue;
                return instance;
            }
        }

        public static implicit operator Year( byte baseValue )
        {
            var instance = new Year();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class Year

    //////////////////////////////////////////////////////////////////////////
    // LOCAL MINUTE OFFSET
    //////////////////////////////////////////////////////////////////////////
    public class LocalMinuteOffset : BaseNumericType
    {
        /* SPN 1601: Local minute offset
The minute component of the offset between the UTC time and date and a local time zone time and date. This is the
number of minutes to add to UTC (Universal Time Coordinate) time and date to convert to the time and date in the local
time zone. The Local Offset is a positive value for time zones East of the Prime Meridian to the International Date Line.
The Local Offset is a negative value for time zones West of the Prime Meridian to the International Date Line.
The Local Minute Offset is only applicable when the Time and Date parameters are reported as UTC time and date.
Refer to SPN 1602 for details.
Data Range: -125 to 125 min (0 to 250).
Reserved Special Value Range: 251 to 255.
Operational Range: -59 to +59 min (66 to 184), which determines the range of this type. */
        public enum Values : byte
        {
            // 0xfe
            Error = 254,
            // 0xff
            NotFitted = 255,
        };

        public const double MinimumValue = ( ( (double)66 * (double)1 ) / (double)1 ) + -125.0;
        public const double MaximumValue = ( ( (double)184 * (double)1 ) / (double)1 ) + -125.0;

        private const int _BaseOffset = -125;
        private const byte _BaseMinimum = 66;
        private const byte _BaseMaximum = 184;
        private const byte _DefaultBaseValue = (byte)Values.NotFitted;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public LocalMinuteOffset()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public LocalMinuteOffset( double initialValue )
        {
            this.Value = initialValue;
        }

        public LocalMinuteOffset( Values initialValue )
        {
            this.BaseValue = (long)initialValue;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public override string State
        {
            get
            {
                string state = null;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState )
                {
                    state = this.SerialisedValue;
                }
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)66 * (double)1 ) / (double)1 ) + -125.0;

        public override double NominalMaximum => ( ( (double)184 * (double)1 ) / (double)1 ) + -125.0;

        public override string Units => " min";

        public override double Resolution => ( (double)1 / (double)1 );

        public override uint BaseWidth => 8;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                byte baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (byte)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (byte)( Values.Error );
                    }
                    else
                    {
                        baseValue = (byte)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (byte)Values.Error;
                }

                return (long)baseValue;
            }

            set
            {
                byte baseValue = (byte)value;
                if ( ( _BaseMinimum <= baseValue ) &&
                     ( baseValue <= _BaseMaximum ) )
                {
                    // Convert to numeric value
                    double numericValue = ( ( (double)baseValue + _BaseOffset ) * _ScaleDivisor ) / _ScaleMultiplier;

                    this.SerialisedValue = numericValue.ToString();
                }
                else
                {
                    // Convert to state value
                    switch ( baseValue )
                    {
                        case (byte)Values.Error:
                        case (byte)Values.NotFitted:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
                            break;
                    }
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override bool IsInRange()
        {
            return ( ( _BaseMinimum <= (byte)this.BaseValue ) &&
                     ( (byte)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Return true for any type entries marked as valid
            switch ( (byte)this.BaseValue )
            {
            case (byte)Values.NotFitted:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

            if ( isState )
            {
                return this.State;
            }
            else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
            {
                if ( includeUnits && !string.IsNullOrEmpty( this.Units ) )
                {
                    return $"{numericValue.ToString( this.Resolution )}{this.Units}";
                }
                else
                {
                    return numericValue.ToString( this.Resolution );
                }
            }
            else
            {
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            LocalMinuteOffset t = obj as LocalMinuteOffset;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( LocalMinuteOffset t )
        {
            if ( t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public override int GetHashCode()
        {
            return (int) this.BaseValue;
        }

        public static bool IsInRange( LocalMinuteOffset myLocalMinuteOffset )
        {
            return ( ( _BaseMinimum <= (byte)myLocalMinuteOffset.BaseValue ) &&
                     ( (byte)myLocalMinuteOffset.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( LocalMinuteOffset myLocalMinuteOffset )
        {
            // return true for any type entries marked as valid
            switch ((byte)myLocalMinuteOffset.BaseValue)
            {
            case (byte)Values.NotFitted:
                return true;
            default:
                break;
            }

            return LocalMinuteOffset.IsInRange( myLocalMinuteOffset );
        }

        public static implicit operator LocalMinuteOffset( UInt64 baseValue )
        {
            if ( baseValue > byte.MaxValue )
            {
                throw new InvalidCastException( $"LocalMinuteOffset instantiated with baseValue ({baseValue}) > byte.MaxValue ({byte.MaxValue})" );
            }
            else
            {
                var instance = new LocalMinuteOffset();
                instance.BaseValue = (long)(byte)baseValue;
                return instance;
            }
        }

        public static implicit operator LocalMinuteOffset( byte baseValue )
        {
            var instance = new LocalMinuteOffset();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class LocalMinuteOffset

    //////////////////////////////////////////////////////////////////////////
    // LOCAL HOUR OFFSET
    //////////////////////////////////////////////////////////////////////////
    public class LocalHourOffset : BaseNumericType
    {
        /* SPN 1602: Local hour offset
The hour component of the offset between the UTC (Universal Time Coordinate) time and date and a local time zone time
and date. This is the number of hours to add to UTC, a.k.a. GMT, time and date to convert to the time and date in the
local time zone. This parameter indicates the time reference of the data reported in the Time and Date SPNs 959, 960.
961, 962, 963, and 964. The Local Offset is a positive value for time zones East of the Prime Meridian to the International
Date Line. The Local Offset is a negative value for time zones West of the Prime Meridian to the International Date Line.
The Local Hour Offset is only applicable when the Time and Date parameters are reported as UTC time and date.
Recommended Settings:
Applications should not use the "Not Fitted" (0xFF) if using the Time and Date parameters due to some ambiguity of the
time standard for the reported time and date values. The recommended settings for the Local Hour Offset settings are:
If reporting the Time and Date as Local time, then Local Hour Offset must be reported as "Report Is Local Time" (0xFA).
If reporting the Time and Date as UTC time and Local Hour Offset is not supported or not known, then Local Hour Offset
must be reported as "Report Is UTC, Local Time Unknown" (0xF9).
If reporting the Time and Date as UTC time and Local Hour Offset is known, then Local Hour Offset must be reported as an In-Range value.
Data Range: -125 to 125 h (0 to 250)
Reserved Special Value Range: 251 to 255.
Operational Range: -23 to +23 h (102 to 148), which determines the range of this type. */
        public enum Values : byte
        {
            // 0xf9
            ReportIsUTCLocalTimeUnknown = 249,
            // 0xfa
            ReportIsLocalTime = 250,
            // 0xfe
            Error = 254,
            // 0xff
            NotFitted = 255,
        };

        public const double MinimumValue = ( ( (double)102 * (double)1 ) / (double)1 ) + -125.0;
        public const double MaximumValue = ( ( (double)148 * (double)1 ) / (double)1 ) + -125.0;

        private const int _BaseOffset = -125;
        private const byte _BaseMinimum = 102;
        private const byte _BaseMaximum = 148;
        private const byte _DefaultBaseValue = (byte)Values.NotFitted;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public LocalHourOffset()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public LocalHourOffset( double initialValue )
        {
            this.Value = initialValue;
        }

        public LocalHourOffset( Values initialValue )
        {
            this.BaseValue = (long)initialValue;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public override string State
        {
            get
            {
                string state = null;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState )
                {
                    state = this.SerialisedValue;
                }
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)102 * (double)1 ) / (double)1 ) + -125.0;

        public override double NominalMaximum => ( ( (double)148 * (double)1 ) / (double)1 ) + -125.0;

        public override string Units => " h";

        public override double Resolution => ( (double)1 / (double)1 );

        public override uint BaseWidth => 8;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                byte baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (byte)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (byte)( Values.Error );
                    }
                    else
                    {
                        baseValue = (byte)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (byte)Values.Error;
                }

                return (long)baseValue;
            }

            set
            {
                byte baseValue = (byte)value;
                if ( ( _BaseMinimum <= baseValue ) &&
                     ( baseValue <= _BaseMaximum ) )
                {
                    // Convert to numeric value
                    double numericValue = ( ( (double)baseValue + _BaseOffset ) * _ScaleDivisor ) / _ScaleMultiplier;

                    this.SerialisedValue = numericValue.ToString();
                }
                else
                {
                    // Convert to state value
                    switch ( baseValue )
                    {
                        case (byte)Values.ReportIsUTCLocalTimeUnknown:
                        case (byte)Values.ReportIsLocalTime:
                        case (byte)Values.Error:
                        case (byte)Values.NotFitted:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
                            break;
                    }
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override bool IsInRange()
        {
            return ( ( _BaseMinimum <= (byte)this.BaseValue ) &&
                     ( (byte)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Return true for any type entries marked as valid
            switch ( (byte)this.BaseValue )
            {
            case (byte)Values.ReportIsUTCLocalTimeUnknown:
            case (byte)Values.ReportIsLocalTime:
            case (byte)Values.NotFitted:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

            if ( isState )
            {
                return this.State;
            }
            else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
            {
                if ( includeUnits && !string.IsNullOrEmpty( this.Units ) )
                {
                    return $"{numericValue.ToString( this.Resolution )}{this.Units}";
                }
                else
                {
                    return numericValue.ToString( this.Resolution );
                }
            }
            else
            {
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            LocalHourOffset t = obj as LocalHourOffset;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( LocalHourOffset t )
        {
            if ( t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public override int GetHashCode()
        {
            return (int) this.BaseValue;
        }

        public static bool IsInRange( LocalHourOffset myLocalHourOffset )
        {
            return ( ( _BaseMinimum <= (byte)myLocalHourOffset.BaseValue ) &&
                     ( (byte)myLocalHourOffset.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( LocalHourOffset myLocalHourOffset )
        {
            // return true for any type entries marked as valid
            switch ((byte)myLocalHourOffset.BaseValue)
            {
            case (byte)Values.ReportIsUTCLocalTimeUnknown:
            case (byte)Values.ReportIsLocalTime:
            case (byte)Values.NotFitted:
                return true;
            default:
                break;
            }

            return LocalHourOffset.IsInRange( myLocalHourOffset );
        }

        public static implicit operator LocalHourOffset( UInt64 baseValue )
        {
            if ( baseValue > byte.MaxValue )
            {
                throw new InvalidCastException( $"LocalHourOffset instantiated with baseValue ({baseValue}) > byte.MaxValue ({byte.MaxValue})" );
            }
            else
            {
                var instance = new LocalHourOffset();
                instance.BaseValue = (long)(byte)baseValue;
                return instance;
            }
        }

        public static implicit operator LocalHourOffset( byte baseValue )
        {
            var instance = new LocalHourOffset();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class LocalHourOffset

    //////////////////////////////////////////////////////////////////////////
    // IDENTITY NUMBER
    //////////////////////////////////////////////////////////////////////////
    public class IdentityNumber : BaseNumericType
    {
        /* Necessary where the NAME is not unique (i.e. two identical
NAMEs on the same network) */
        public enum Values : uint
        {
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)2097152 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const uint _BaseMinimum = 0;
        private const uint _BaseMaximum = 2097152;
        public const uint _DefaultBaseValue = 2097151;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public IdentityNumber()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public IdentityNumber( double initialValue )
        {
            this.Value = initialValue;
        }

        public IdentityNumber( Values initialValue )
        {
            this.BaseValue = (long)initialValue;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public override string State
        {
            get
            {
                string state = null;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState )
                {
                    state = this.SerialisedValue;
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;

        public override double NominalMaximum => ( ( (double)2097152 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => "";

        public override double Resolution => ( (double)1 / (double)1 );

        public override uint BaseWidth => 21;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                uint baseValue = _DefaultBaseValue;

                bool isState = false;

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (uint)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = _DefaultBaseValue;
                    }
                    else
                    {
                        baseValue = (uint)( Math.Round( scaledValue ) );
                    }
                }

                return (long)baseValue;
            }

            set
            {
                uint baseValue = (uint)value;
                if ( ( _BaseMinimum <= baseValue ) &&
                     ( baseValue <= _BaseMaximum ) )
                {
                    // Convert to numeric value
                    double numericValue = ( ( (double)baseValue + _BaseOffset ) * _ScaleDivisor ) / _ScaleMultiplier;

                    this.SerialisedValue = numericValue.ToString();
                }
                else
                {
                    // Convert to state value
                    switch ( baseValue )
                    {
                        default:
                            this.SerialisedValue = String.Empty;
                            break;
                    }
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override bool IsInRange()
        {
            return ( ( _BaseMinimum <= (uint)this.BaseValue ) &&
                     ( (uint)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = false;

            if ( isState )
            {
                return this.State;
            }
            else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
            {
                if ( includeUnits && !string.IsNullOrEmpty( this.Units ) )
                {
                    return $"{numericValue.ToString( this.Resolution )}{this.Units}";
                }
                else
                {
                    return numericValue.ToString( this.Resolution );
                }
            }
            else
            {
                return this.DefaultBaseValue.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            IdentityNumber t = obj as IdentityNumber;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( IdentityNumber t )
        {
            if ( t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public override int GetHashCode()
        {
            return (int) this.BaseValue;
        }

        public static bool IsInRange( IdentityNumber myIdentityNumber )
        {
            return ( ( _BaseMinimum <= (uint)myIdentityNumber.BaseValue ) &&
                     ( (uint)myIdentityNumber.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( IdentityNumber myIdentityNumber )
        {
            return IdentityNumber.IsInRange( myIdentityNumber );
        }

        public static implicit operator IdentityNumber( UInt64 baseValue )
        {
            if ( baseValue > uint.MaxValue )
            {
                throw new InvalidCastException( $"IdentityNumber instantiated with baseValue ({baseValue}) > uint.MaxValue ({uint.MaxValue})" );
            }
            else
            {
                var instance = new IdentityNumber();
                instance.BaseValue = (long)(uint)baseValue;
                return instance;
            }
        }

        public static implicit operator IdentityNumber( uint baseValue )
        {
            var instance = new IdentityNumber();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class IdentityNumber


// Structs


    // Type Metadata:
    public static class IndustryGroupMetadata
    {
        public const uint Width = 3;
    }

    public static class DeviceClassMetadata
    {
        public const uint Width = 7;
    }

    public static class FunctionMetadata
    {
        public const uint Width = 8;
    }

    public static class ManufacturerCodeMetadata
    {
        public const uint Width = 11;
    }

    public static class AcknowledgementTypeMetadata
    {
        public const uint Width = 8;
    }

    public static class GroupFunctionMetadata
    {
        public const uint Width = 8;
    }

    public static class AddressMetadata
    {
        public const uint Width = 8;
    }

    public static class DeviceClassInstanceMetadata
    {
        public const uint Width = 4;
    }

    public static class FunctionInstanceMetadata
    {
        public const uint Width = 5;
    }

    public static class ECUInstanceMetadata
    {
        public const uint Width = 3;
    }

    public static class SecondsMetadata
    {
        public const uint Width = 8;
    }

    public static class MinutesMetadata
    {
        public const uint Width = 8;
    }

    public static class HoursMetadata
    {
        public const uint Width = 8;
    }

    public static class MonthMetadata
    {
        public const uint Width = 8;
    }

    public static class DayOfMonthMetadata
    {
        public const uint Width = 8;
    }

    public static class YearMetadata
    {
        public const uint Width = 8;
    }

    public static class LocalMinuteOffsetMetadata
    {
        public const uint Width = 8;
    }

    public static class LocalHourOffsetMetadata
    {
        public const uint Width = 8;
    }

    public static class IdentityNumberMetadata
    {
        public const uint Width = 21;
    }

}

// Serialisation (Pack and Unpack) Extensions:
namespace HamJet.Data.Utilities
{
    public static class ISO11783TypesSerialisationExtensions
    {
        public static void PackInto( this HamJet.Types.ISO11783Types.IndustryGroup value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 3u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.ISO11783Types.IndustryGroup value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 3u, unpacker );
            value = (HamJet.Types.ISO11783Types.IndustryGroup)( newValue );
        }

        public static void PackInto( this HamJet.Types.ISO11783Types.DeviceClass value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 7u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.ISO11783Types.DeviceClass value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 7u, unpacker );
            value = (HamJet.Types.ISO11783Types.DeviceClass)( newValue );
        }

        public static void PackInto( this HamJet.Types.ISO11783Types.Function value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 8u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.ISO11783Types.Function value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 8u, unpacker );
            value = (HamJet.Types.ISO11783Types.Function)( newValue );
        }

        public static void PackInto( this HamJet.Types.ISO11783Types.ManufacturerCode value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 11u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.ISO11783Types.ManufacturerCode value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 11u, unpacker );
            value = (HamJet.Types.ISO11783Types.ManufacturerCode)( newValue );
        }

        public static void PackInto( this HamJet.Types.ISO11783Types.AcknowledgementType value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 8u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.ISO11783Types.AcknowledgementType value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 8u, unpacker );
            value = (HamJet.Types.ISO11783Types.AcknowledgementType)( newValue );
        }

        public static void PackInto( this HamJet.Types.ISO11783Types.GroupFunction value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 8u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.ISO11783Types.GroupFunction value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 8u, unpacker );
            value = (HamJet.Types.ISO11783Types.GroupFunction)( newValue );
        }

     }
}

