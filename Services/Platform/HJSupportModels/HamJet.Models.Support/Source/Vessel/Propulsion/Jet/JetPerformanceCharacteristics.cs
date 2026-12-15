using System;
using System.Xml.Serialization;

using HamJet.Types.HJTypes;

using HamJet.Models.Support;

namespace HamJet.Models.Support.Vessels
{
    public class JetPerformanceCharacteristics
    {
        private const PercentageShortish.Values _DefaultPumpEfficiency = PercentageShortish.Values.Error;
        private const PercentageShortish.Values _DefaultInletEfficiency = PercentageShortish.Values.Error;
        private const Ratio.Values _DefaultWakeFactor = Ratio.Values.Error;
        private const PercentageShortish.Values _DefaultDuctEfficiency = PercentageShortish.Values.Error;
        private const RatioHighShort.Values _DefaultMaximumStreamToVesselVelocityRatio = RatioHighShort.Values.Error;
        private const Ratio.Values _DefaultStaticReductionFactor = Ratio.Values.Error;

        ////////////////////////////////////////////////////////////////////////
        // Constructors
        ////////////////////////////////////////////////////////////////////////
        public JetPerformanceCharacteristics()
        {
            this.PumpEfficiency = new NumericDataValue<PercentageShortish, PercentageShortish.Values>( _DefaultPumpEfficiency );
            this.InletEfficiency = new NumericDataValue<PercentageShortish, PercentageShortish.Values>( _DefaultInletEfficiency );
            this.WakeFactor = new NumericDataValue<Ratio, Ratio.Values>( _DefaultWakeFactor );
            this.DuctEfficiency = new NumericDataValue<PercentageShortish, PercentageShortish.Values>( _DefaultDuctEfficiency );
            this.MaximumStreamToVesselVelocityRatio = new NumericDataValue<RatioHighShort, RatioHighShort.Values>( _DefaultMaximumStreamToVesselVelocityRatio );
            this.StaticReductionFactor = new NumericDataValue<Ratio, Ratio.Values>( _DefaultStaticReductionFactor );
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlElement( "PumpEfficiency" )]
        public NumericDataValue<PercentageShortish, PercentageShortish.Values> PumpEfficiency { get; set; }

        [XmlElement( "InletEfficiency" )]
        public NumericDataValue<PercentageShortish, PercentageShortish.Values> InletEfficiency { get; set; }

        [XmlElement( "WakeFactor" )]
        public NumericDataValue<Ratio, Ratio.Values> WakeFactor { get; set; }

        [XmlElement( "DuctEfficiency" )]
        public NumericDataValue<PercentageShortish, PercentageShortish.Values> DuctEfficiency { get; set; }

        [XmlElement( "MaximumStreamToVesselVelocityRatio" )]
        public NumericDataValue<RatioHighShort, RatioHighShort.Values> MaximumStreamToVesselVelocityRatio { get; set; }

        [XmlElement( "StaticReductionFactor" )]
        public NumericDataValue<Ratio, Ratio.Values> StaticReductionFactor { get; set; }
    }
}
