using System;
using System.Xml.Serialization;

using HamJet.Types.HJTypes;
using HamJet.Models.Support;
// PENDING CAP - Delete file - VolumeRange has been deprecated
namespace HamJet.Models.SystemModels.AVX3
{
    public class SounderParameters
    {
        private const double _DefaultVolumeRange = 100;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public SounderParameters()
        {
            this.VolumeRange = new NumericDataValue<PercentageShort, PercentageShort.Values>( _DefaultVolumeRange );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "VolumeRange" )]
        public NumericDataValue<PercentageShort, PercentageShort.Values> VolumeRange { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void UpdateDefaultedParameters()
        {
            if ( this.VolumeRange.IsNumericTypeDefault )
            {
                this.VolumeRange.AssignDefaultValue( _DefaultVolumeRange );
            }
        }
    }
}