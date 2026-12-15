using System;
using System.Xml.Serialization;

using HamJet.Types.HJTypes;
using HamJet.Models.Support;

namespace HamJet.Models.Support.Vessels
{
    public class HullDisplacement : ModelItem
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructors
        ////////////////////////////////////////////////////////////////////////
        public HullDisplacement()
        {
            this.MaximumDisplacement = new NumericDataValue<DisplacementLow, DisplacementLow.Values>();
            this.LongitudinalCenterOfGravityAtMaximumDisplacement = new NumericDataValue<LengthHigh, LengthHigh.Values>();
            this.TrialsDisplacement = new NumericDataValue<DisplacementLow, DisplacementLow.Values>();
            this.LongitudinalCenterOfGravityAtTrialsDisplacement = new NumericDataValue<LengthHigh, LengthHigh.Values>();
            this.LightDisplacement = new NumericDataValue<DisplacementLow, DisplacementLow.Values>();
            this.LongitudinalCenterOfGravityAtLightDisplacement = new NumericDataValue<LengthHigh, LengthHigh.Values>();
        }

        /// <summary>
        /// Deep copy constructor, with optional override of isOwnedByPLSRepo
        /// </summary>
        /// <param name="isOwnedByPLSRepo">Optional. If present, the overridden value</param>
        public HullDisplacement( HullDisplacement source, bool? isOwnedByPLSRepo = null )
        {
            this.MaximumDisplacement = new NumericDataValue<DisplacementLow, DisplacementLow.Values>( source.MaximumDisplacement, isOwnedByPLSRepo );
            this.LongitudinalCenterOfGravityAtMaximumDisplacement = new NumericDataValue<LengthHigh, LengthHigh.Values>( source.LongitudinalCenterOfGravityAtMaximumDisplacement, isOwnedByPLSRepo );
            this.TrialsDisplacement = new NumericDataValue<DisplacementLow, DisplacementLow.Values>( source.TrialsDisplacement, isOwnedByPLSRepo );
            this.LongitudinalCenterOfGravityAtTrialsDisplacement = new NumericDataValue<LengthHigh, LengthHigh.Values>( source.LongitudinalCenterOfGravityAtTrialsDisplacement, isOwnedByPLSRepo );
            this.LightDisplacement = new NumericDataValue<DisplacementLow, DisplacementLow.Values>( source.LightDisplacement, isOwnedByPLSRepo );
            this.LongitudinalCenterOfGravityAtLightDisplacement = new NumericDataValue<LengthHigh, LengthHigh.Values>( source.LongitudinalCenterOfGravityAtLightDisplacement, isOwnedByPLSRepo );
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlElement( "MaximumDisplacement" )]
        public NumericDataValue<DisplacementLow, DisplacementLow.Values> MaximumDisplacement { get; set; }

        [XmlElement( "LongitudinalCenterOfGravityAtMaximumDisplacement" )]
        public NumericDataValue<LengthHigh, LengthHigh.Values> LongitudinalCenterOfGravityAtMaximumDisplacement { get; set; }

        [XmlElement( "TrialsDisplacement" )]
        public NumericDataValue<DisplacementLow, DisplacementLow.Values> TrialsDisplacement { get; set; }

        [XmlElement( "LongitudinalCenterOfGravityAtTrialsDisplacement" )]
        public NumericDataValue<LengthHigh, LengthHigh.Values> LongitudinalCenterOfGravityAtTrialsDisplacement { get; set; }

        [XmlElement( "LightDisplacement" )]
        public NumericDataValue<DisplacementLow, DisplacementLow.Values> LightDisplacement { get; set; }

        [XmlElement( "LongitudinalCenterOfGravityAtLightDisplacement" )]
        public NumericDataValue<LengthHigh, LengthHigh.Values> LongitudinalCenterOfGravityAtLightDisplacement { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void SetOwnership( bool? isOwnedByPLSRepo )
        {
            this.MaximumDisplacement.IsOwnedByPLSRepo = isOwnedByPLSRepo;
            this.LongitudinalCenterOfGravityAtMaximumDisplacement.IsOwnedByPLSRepo = isOwnedByPLSRepo;
            this.TrialsDisplacement.IsOwnedByPLSRepo = isOwnedByPLSRepo;
            this.LongitudinalCenterOfGravityAtTrialsDisplacement.IsOwnedByPLSRepo = isOwnedByPLSRepo;
            this.LightDisplacement.IsOwnedByPLSRepo = isOwnedByPLSRepo;
            this.LongitudinalCenterOfGravityAtLightDisplacement.IsOwnedByPLSRepo = isOwnedByPLSRepo;
        }
    }
}