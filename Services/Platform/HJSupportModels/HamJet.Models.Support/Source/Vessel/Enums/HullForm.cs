
namespace HamJet.Models.Support.Vessels
{
    // HullForm must be kept in sync with the ProjectLog.tblHullType table (values 1..6)
    public enum HullForm
    {
        Unknown = 0,
        Barge = 1,
        Catamaran = 2,
        Monohull = 3,
        RIB = 4,
        Trihedral = 5,
        Trimaran = 6,
        Other = 100
    }
}
