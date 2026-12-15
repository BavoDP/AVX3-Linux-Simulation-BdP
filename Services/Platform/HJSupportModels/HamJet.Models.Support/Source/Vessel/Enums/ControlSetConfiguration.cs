using System.ComponentModel;
using System.Reflection;

namespace HamJet.Models.Support.Vessels
{
    public enum ControlSetConfiguration
    {
        [Description( "3-Axis" )]
        ThreeAxis = 0,

        [Description( "Single Helm" )]
        SingleHelm = 1,

        [Description( "Dual Helm" )]
        DualHelm = 2,

        [Description( "Triple Helm" )]
        TripleHelm = 3,

        [Description( "Quad Helm" )]
        QuadHelm = 4
    }

    public static class ControlSetConfigurationHelper
    {
        public static string Description( this ControlSetConfiguration value )
        {
            FieldInfo field = value.GetType().GetField( value.ToString() );
            DescriptionAttribute[] attributes = (DescriptionAttribute[])field.GetCustomAttributes( typeof( DescriptionAttribute ), false );
            return attributes.Length > 0 ? attributes[0].Description : value.ToString();
        }

        public static int ExpectedStandardControlSetCount( ControlSetConfiguration controlSetConfiguration )
        {
            int expectedStandardControlSetCount = 0;

            switch ( controlSetConfiguration )
            {
                case ControlSetConfiguration.SingleHelm:
                    expectedStandardControlSetCount = 1;
                    break;

                case ControlSetConfiguration.DualHelm:
                    expectedStandardControlSetCount = 2;
                    break;

                case ControlSetConfiguration.TripleHelm:
                    expectedStandardControlSetCount = 3;
                    break;

                case ControlSetConfiguration.QuadHelm:
                    expectedStandardControlSetCount = 4;
                    break;

                case ControlSetConfiguration.ThreeAxis:
                default:
                    // Leave it at 0
                    break;

            }

            return expectedStandardControlSetCount;
        }
    }
}