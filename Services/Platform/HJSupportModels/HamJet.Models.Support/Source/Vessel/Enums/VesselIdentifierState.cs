namespace HamJet.Models.Support.Vessels
{
    public enum VesselIdentifierState
    {
        Null = 0,                  // VCU0-ID NOT retrieved, VCU1-ID NOT retrieved
        Blank = 1,                 // VCU0-ID is retrieved and blank, VCU1-ID is retrieved and blank
        BlankSingle = 2,           // VCU0-ID is retrieved and blank, VCU1-ID is NOT retrieved OR VCU0-ID is NOT retrieved, VCU1-ID is retrieved and blank
        AssignedAndMismatched = 3, // VCU0-ID is retrieved, VCU1-ID is retrieved, VCU0-ID != VCU1-ID
        AssignedSingle = 4,        // VCU0-ID is retrieved, VCU1-ID NOT retrieved OR VCU0-ID is NOT retrieved, VCU1-ID is retrieved
        AssignedAndMatched = 5,    // VCU0-ID is retrieved, VCU1-ID is retrieved, VCU0-ID == VCU1-ID
    }
}