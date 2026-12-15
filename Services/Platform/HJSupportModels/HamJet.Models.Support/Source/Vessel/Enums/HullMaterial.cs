using System.ComponentModel;

namespace HamJet.Models.Support.Vessels
{
    // HullMaterial must be kept in sync with the ProjectLog.tblHullMaterial table (values 1..5, as of May 2018)
    public enum HullMaterial
    {
        Unknown = 0,
        Aluminium = 1,
        GRP = 2,
        Steel = 3,
        Wood = 4,
        [Description("Carbon Fibre")]
        CarbonFibre = 5,
        Other = 100
    }
}