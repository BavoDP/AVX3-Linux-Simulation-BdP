using System;
using System.Xml.Serialization;

using HamJet.Types.HJTypes;
using HamJet.Models.Support;
using HamJet.Diagnostics.App;
// PENDING CAP - Delete file, these are now PG parameters
namespace HamJet.Models.SystemModels.AVX3
{
    public class PhysicalPropertiesParameters
    {
        private const bool _Trace = true;

        private static Density _defaultWaterDensity;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public PhysicalPropertiesParameters()
        {
            SetDefaultValues();
            this.WaterDensity = new NumericDataValue<Density, Density.Values>( _defaultWaterDensity );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "WaterDensity" )]
        public NumericDataValue<Density, Density.Values> WaterDensity { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void UpdateDefaultedParameters()
        {
            if ( this.WaterDensity.IsNumericTypeDefault )
            {
                this.WaterDensity.AssignDefaultValue( _defaultWaterDensity );
            }
        }

        private static void SetDefaultValues( )
        {
            _defaultWaterDensity = (Density)ParameterDefaults.NumericDefault<Density, Density.Values>( "VesselWidePropulsionLineControl", "WaterDensity" );
        }
    }
}
