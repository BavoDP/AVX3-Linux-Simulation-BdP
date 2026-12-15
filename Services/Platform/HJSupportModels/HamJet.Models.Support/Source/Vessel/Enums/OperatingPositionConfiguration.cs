
using System.ComponentModel;
using System.Reflection;

namespace HamJet.Models.Support.Vessels
{
    public enum OperatingPositionConfiguration
    {
        [Description( "No Helm" )]
        NoHelm = 0,

        [Description( "Single Helm" )]
        SingleHelm = 1,

        [Description( "Dual Helm" )]
        DualHelm = 2,

        [Description( "External" )]
        External = 3
    }

    public static class OperatingPositionConfigurationHelper
    {
        public static string Description( this OperatingPositionConfiguration value )
        {
            FieldInfo field = value.GetType().GetField( value.ToString() );
            DescriptionAttribute[] attributes = (DescriptionAttribute[])field.GetCustomAttributes( typeof( DescriptionAttribute ), false );
            return attributes.Length > 0 ? attributes[0].Description : value.ToString();
        }
    }
}

