using System.ComponentModel;

namespace HamJet.Models.Support.VesselProjects
{
    // Country must be kept in sync with the ProjectLog.tblCountry table (values 1..99, as of May 2018)
    public enum Country
    {
        Unknown = 0,
        Argentina = 1,
        Australia = 2,
        Austria = 3,
        Bahrain = 4,
        Belgium = 5,
        Bermuda = 6,
        Brazil = 7,
        Brunie = 8,
        Bulgaria = 9,
        Canada = 10,
        Chile = 11,
        China = 12,
        Croatia = 13,
        Cyprus = 14,
        Cyrpus = 15,
        Denmark = 16,
        Dubai = 17,
        Egypt = 18,
        Emirates = 19,
        England = 20,
        Finland = 21,
        France = 22,

        [Description( "French Polynesia" )]
        FrenchPolynesia = 23,

        Germany = 24,
        Ghana = 25,
        Greece = 26,
        Holland = 27,
        Honduras = 28,

        [Description( "Hong Kong" )]
        HongKong = 29,

        India = 30,
        Indonesia = 31,
        Iran = 32,
        Iraq = 33,
        Ireland = 34,
        Israel = 35,
        Italy = 36,
        Japan = 37,
        Korea = 38,
        KSA = 39,
        Kuwait = 40,
        Macau = 41,
        Malaysia = 42,
        Maldives = 43,

        [Description( "Marshal Islands" )]
        MarshalIslands = 44,

        Mexico = 45,
        Myanmar = 46,
        Netherlands = 47,

        [Description( "New Caledonia" )]
        NewCaledonia = 48,

        [Description( "New Zealand" )]
        NewZealand = 49,

        Nigeria = 50,
        Norway = 51,
        Oman = 52,
        Philippines = 54,
        Poland = 55,
        Portugal = 56,
        Romania = 57,
        Russia = 58,
        SA = 59,

        [Description( "Saudi Arabia" )]
        SaudiArabia = 60,

        Singapore = 61,

        [Description( "South Africa" )]
        SouthAfrica = 62,

        Spain = 63,

        [Description( "Sri Lanka" )]
        SriLanka = 64,

        Sweden = 65,
        Taiwan = 66,
        Thailand = 67,

        [Description( "The Netherlands" )]
        TheNetherlands = 68,

        Turkey = 69,
        UAE = 70,
        UK = 71,
        Ukraine = 72,
        USA = 73,
        Various = 74,
        Venezuela = 75,
        Vietnam = 76,
        Yemen = 77,
        Yugoslavia = 78,
        Switzerland = 80,
        Bahamas = 81,
        Panama = 82,
        Colombia = 83,
        Slovakia = 84,
        Slovenia = 85,
        Estonia = 86,
        Burma = 87,
        Equador = 88,
        Peru = 89,
        Ecuador = 90,
        Jordan = 91,
        Serbia = 92,
        Bangladesh = 93,
        Malta = 94,

        [Description( "Trinidad & Tobago" )]
        TrinidadAndTobago = 95,

        Congo = 96,
        Georgia = 97,
        Djibouti = 98,
        Gabon = 99,
    }
}
