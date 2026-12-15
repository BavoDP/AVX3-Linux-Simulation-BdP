
using System.Reflection;
using System.ComponentModel;

namespace HamJet.Models.Support.Vessels
{
    public enum IterationPhase
    {
        [Description( "Design and Approval" )]
        DesignAndApproval = 0,

        [Description( "Vessel Integration" )]
        VesselIntegration = 1,

        [Description( "Manufacturing and Installation" )]
        ManufacturingAndInstallation = 2,

        Commissioning = 3,

        [Description( "In Service" )]
        InService = 4,

        Discarded = 5
    }

    public static class IterationPhaseHelper
    {
        public static string Description( this IterationPhase value )
        {
            FieldInfo field = value.GetType().GetField( value.ToString() );
            DescriptionAttribute[] attributes = (DescriptionAttribute[]) field.GetCustomAttributes( typeof( DescriptionAttribute ), false );
            return attributes.Length > 0 ? attributes[0].Description : value.ToString();
        }
    }

}
