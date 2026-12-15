using System;
using System.Xml.Serialization;

namespace HamJet.Models.Support.VesselProjects
{
    public class ExpectedEnvironment : ModelItem
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructors
        ////////////////////////////////////////////////////////////////////////
        public ExpectedEnvironment()
        {
            this.MaximumSeaState = new IntegerDataValue();
            this.NormalSeaState = new IntegerDataValue();
            this.MaximumCurrent = new IntegerDataValue();
            this.NormalCurrent = new IntegerDataValue();
            this.MaximumWindStrength = new IntegerDataValue();
            this.NormalWindStrength = new IntegerDataValue();
            this.WaterSalinity = new EnumDataValue<WaterSalinity>( VesselProjects.WaterSalinity.Saline );
        }

        /// <summary>
        /// Deep copy constructor, with optional override of isOwnedByPLSRepo
        /// </summary>
        /// <param name="isOwnedByPLSRepo">Optional. If present, the overridden value</param>
        public ExpectedEnvironment( ExpectedEnvironment source, bool? isOwnedByPLSRepo = null )
        {
            this.MaximumSeaState = new IntegerDataValue( source.MaximumSeaState, isOwnedByPLSRepo );
            this.NormalSeaState = new IntegerDataValue( source.NormalSeaState, isOwnedByPLSRepo );
            this.MaximumCurrent = new IntegerDataValue( source.MaximumCurrent, isOwnedByPLSRepo );
            this.NormalCurrent = new IntegerDataValue( source.NormalCurrent, isOwnedByPLSRepo );
            this.MaximumWindStrength = new IntegerDataValue( source.MaximumWindStrength, isOwnedByPLSRepo );
            this.NormalWindStrength = new IntegerDataValue( source.NormalWindStrength, isOwnedByPLSRepo );
            this.WaterSalinity = new EnumDataValue<WaterSalinity>( source.WaterSalinity, isOwnedByPLSRepo );
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlElement( "MaximumSeaState" )]
        public IntegerDataValue MaximumSeaState { get; set; }

        [XmlElement( "NormalSeaState" )]
        public IntegerDataValue NormalSeaState { get; set; }

        [XmlElement( "MaximumCurrent" )]
        public IntegerDataValue MaximumCurrent { get; set; }

        [XmlElement( "NormalCurrent" )]
        public IntegerDataValue NormalCurrent { get; set; }

        [XmlElement( "MaximumWindStrength" )]
        public IntegerDataValue MaximumWindStrength { get; set; }

        [XmlElement( "NormalWindStrength" )]
        public IntegerDataValue NormalWindStrength { get; set; }

        [XmlElement( "WaterSalinity" )]
        public EnumDataValue<WaterSalinity> WaterSalinity { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void SetOwnership( bool? isOwnedByPLSRepo )
        {
            this.MaximumSeaState.IsOwnedByPLSRepo = isOwnedByPLSRepo;
            this.NormalSeaState.IsOwnedByPLSRepo = isOwnedByPLSRepo;
            this.MaximumCurrent.IsOwnedByPLSRepo = isOwnedByPLSRepo;
            this.NormalCurrent.IsOwnedByPLSRepo = isOwnedByPLSRepo;
            this.MaximumWindStrength.IsOwnedByPLSRepo = isOwnedByPLSRepo;
            this.NormalWindStrength.IsOwnedByPLSRepo = isOwnedByPLSRepo;
            this.WaterSalinity.IsOwnedByPLSRepo = isOwnedByPLSRepo;
        }
    }
}
