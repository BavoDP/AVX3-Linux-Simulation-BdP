using System.Xml.Serialization;

using HamJet.Types.HJTypes;

using HamJet.Models.Support.VesselProjects;

namespace HamJet.Models.Support.Vessels
{
    public class EngineDescription : ModelItem
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructors
        ////////////////////////////////////////////////////////////////////////
        public EngineDescription()
        {
            this.Make = new TextDataValue();
            this.Model = new TextDataValue();
            this.MaximumPower = new EnginePower();
            this.ContinuousPower = new EnginePower();
            this.IdleRPM = new NumericDataValue<RPM, RPM.Values>();
            this.RatingType = new EnumDataValue<RatingType>();
        }

        /// <summary>
        /// Deep copy constructor, with optional override of isOwnedByPLSRepo
        /// </summary>
        /// <param name="isOwnedByPLSRepo">Optional. If present, the overridden value</param>
        public EngineDescription( EngineDescription source, bool? isOwnedByPLSRepo = null )
        {
            this.Make = new TextDataValue( source.Make, isOwnedByPLSRepo );
            this.Model = new TextDataValue( source.Model, isOwnedByPLSRepo );
            this.MaximumPower = new EnginePower( source.MaximumPower, isOwnedByPLSRepo );
            this.ContinuousPower = new EnginePower( source.ContinuousPower, isOwnedByPLSRepo );
            this.IdleRPM = new NumericDataValue<RPM, RPM.Values>( source.IdleRPM, isOwnedByPLSRepo );
            this.RatingType = new EnumDataValue<RatingType>( source.RatingType, isOwnedByPLSRepo );
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlElement( "Make" )]
        public TextDataValue Make { get; set; }

        [XmlElement( "Model" )]
        public TextDataValue Model { get; set; }

        [XmlElement( "MaximumPower" )]
        public EnginePower MaximumPower { get; set; }

        [XmlElement( "ContinuousPower" )]
        public EnginePower ContinuousPower { get; set; }

        [XmlElement( "IdleRPM" )]
        public NumericDataValue<RPM, RPM.Values> IdleRPM { get; set; }

        [XmlElement( "RatingType" )]
        public EnumDataValue<RatingType> RatingType { get; set; }

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public void UpdateFrom( EngineDescription source )
        {
            this.Make.Value = source.Make.Value;
            this.Make.IsOwnedByPLSRepo = source.Make.IsOwnedByPLSRepo;
            this.Model.Value = source.Model.Value;
            this.Model.IsOwnedByPLSRepo = source.Model.IsOwnedByPLSRepo;
            this.MaximumPower.UpdateFrom( source.MaximumPower );
            this.ContinuousPower.UpdateFrom( source.ContinuousPower );
            this.IdleRPM.Value = source.IdleRPM.Value;
            this.IdleRPM.IsOwnedByPLSRepo = source.IdleRPM.IsOwnedByPLSRepo;
            this.RatingType.Value = source.RatingType.Value;
            this.RatingType.IsOwnedByPLSRepo = source.RatingType.IsOwnedByPLSRepo;
        }

        public void SetOwnership( bool? isOwnedByPLSRepo )
        {
            this.Make.IsOwnedByPLSRepo = isOwnedByPLSRepo;
            this.Model.IsOwnedByPLSRepo = isOwnedByPLSRepo;
            this.MaximumPower.SetOwnership( isOwnedByPLSRepo );
            this.ContinuousPower.SetOwnership( isOwnedByPLSRepo );
            this.IdleRPM.IsOwnedByPLSRepo = isOwnedByPLSRepo;
            this.RatingType.IsOwnedByPLSRepo = isOwnedByPLSRepo;
        }
    }
}