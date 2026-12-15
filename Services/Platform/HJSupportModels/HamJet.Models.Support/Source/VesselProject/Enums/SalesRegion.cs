using System.ComponentModel;

namespace HamJet.Models.Support.VesselProjects
{
    // Enum to describe the HamiltonJet sales regions
    // IMPORTANT: The values need to align with the Region table in ProjectLog
    public enum SalesRegion
    {
        Invalid = 0,

        [Description("Asia-Pacific")]
        AsiaPacific = 1,

        Europe = 2,
        Americas = 3,

        [Description( "Middle East Africa" )]
        MiddleEastAfrica = 4
    }
}