using System.Xml.Serialization;

using HamJet.Types.HJTypes;

using HamJet.Models.Support.VesselProjects;

namespace HamJet.Models.Support.Vessels
{
    public class GearboxDescription : ModelItem
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructors
        ////////////////////////////////////////////////////////////////////////
        public GearboxDescription()
        {
            this.IsFitted = new BooleanDataValue();
            this.Make = new TextDataValue();
            this.Model = new TextDataValue();
            this.Ratio = new NumericDataValue<RatioHigh, RatioHigh.Values>( 1.0 );
            this.Efficiency = new NumericDataValue<PercentageUnipolar, PercentageUnipolar.Values>( 100.0 );
        }

        /// <summary>
        /// Deep copy constructor, with optional override of isOwnedByPLSRepo
        /// </summary>
        /// <param name="isOwnedByPLSRepo">Optional. If present, the overridden value</param>
        public GearboxDescription( GearboxDescription source, bool? isOwnedByPLSRepo = null )
        {
            this.IsFitted = new BooleanDataValue( source.IsFitted, isOwnedByPLSRepo );
            this.Make = new TextDataValue( source.Make, isOwnedByPLSRepo );
            this.Model = new TextDataValue( source.Model, isOwnedByPLSRepo );
            this.Ratio = new NumericDataValue<RatioHigh, RatioHigh.Values>( source.Ratio, isOwnedByPLSRepo );
            this.Efficiency = new NumericDataValue<PercentageUnipolar, PercentageUnipolar.Values>( source.Efficiency, isOwnedByPLSRepo );
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlElement( "IsFitted" )]
        public BooleanDataValue IsFitted { get; set; }

        [XmlElement( "Make" )]
        public TextDataValue Make { get; set; }

        [XmlElement( "Model" )]
        public TextDataValue Model { get; set; }

        [XmlElement( "Ratio" )]
        //PENDING: Gearbox ratio to be limited to the range 1..5 (with 3 decimal places)
        // This represents 1:1 to 5:1 and is always a reduction (engine RPM > jet shaft RPM)
        // A reversal of rotation direction is _not_ represented
        public NumericDataValue<RatioHigh, RatioHigh.Values> Ratio { get; set; }

        [XmlElement( "Efficiency" )]
        public NumericDataValue<PercentageUnipolar, PercentageUnipolar.Values> Efficiency { get; set; }

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public void UpdateFrom( GearboxDescription source )
        {
            this.IsFitted.Value = source.IsFitted.Value;
            this.IsFitted.IsOwnedByPLSRepo = source.IsFitted.IsOwnedByPLSRepo;
            this.Make.Value = source.Make.Value;
            this.Make.IsOwnedByPLSRepo = source.Make.IsOwnedByPLSRepo;
            this.Model.Value = source.Model.Value;
            this.Model.IsOwnedByPLSRepo = source.Model.IsOwnedByPLSRepo;
            this.Ratio.Value = source.Ratio.Value;
            this.Ratio.IsOwnedByPLSRepo = source.Ratio.IsOwnedByPLSRepo;
            this.Efficiency.Value = source.Efficiency.Value;
            this.Efficiency.IsOwnedByPLSRepo = source.Efficiency.IsOwnedByPLSRepo;
        }

        public void SetOwnership( bool? isOwnedByPLSRepo )
        {
            this.IsFitted.IsOwnedByPLSRepo = isOwnedByPLSRepo;
            this.Make.IsOwnedByPLSRepo = isOwnedByPLSRepo;
            this.Model.IsOwnedByPLSRepo = isOwnedByPLSRepo;
            this.Ratio.IsOwnedByPLSRepo = isOwnedByPLSRepo;
            this.Efficiency.IsOwnedByPLSRepo = isOwnedByPLSRepo;
        }
    }
}