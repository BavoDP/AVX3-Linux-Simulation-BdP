using System;
using System.Xml.Serialization;

using HamJet.Types.HJTypes;

namespace HamJet.Models.Support.VesselProjects
{
    public class ExpectedVesselSpeeds : ModelItem
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructors
        ////////////////////////////////////////////////////////////////////////
        public ExpectedVesselSpeeds()
        {
            this.AtMaximumDisplacement = new NumericDataValue<Velocity, Velocity.Values>();
            this.AtTrialsDisplacement = new NumericDataValue<Velocity, Velocity.Values>();
            this.AtLightDisplacement = new NumericDataValue<Velocity, Velocity.Values>();
        }

        /// <summary>
        /// Deep copy constructor, with optional override of isOwnedByPLSRepo
        /// </summary>
        /// <param name="isOwnedByPLSRepo">Optional. If present, the overridden value</param>
        public ExpectedVesselSpeeds( ExpectedVesselSpeeds source, bool? isOwnedByPLSRepo = null )
        {
            this.AtMaximumDisplacement = new NumericDataValue<Velocity, Velocity.Values>( source.AtMaximumDisplacement, isOwnedByPLSRepo );
            this.AtTrialsDisplacement = new NumericDataValue<Velocity, Velocity.Values>( source.AtTrialsDisplacement, isOwnedByPLSRepo );
            this.AtLightDisplacement = new NumericDataValue<Velocity, Velocity.Values>( source.AtLightDisplacement, isOwnedByPLSRepo );
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlElement( "AtMaximumDisplacement" )]
        public NumericDataValue<Velocity, Velocity.Values> AtMaximumDisplacement { get; set; }

        [XmlElement( "AtTrialsDisplacement" )]
        public NumericDataValue<Velocity, Velocity.Values> AtTrialsDisplacement { get; set; }

        [XmlElement( "AtLightDisplacement" )]
        public NumericDataValue<Velocity, Velocity.Values> AtLightDisplacement { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void SetOwnership( bool? isOwnedByPLSRepo )
        {
            this.AtMaximumDisplacement.IsOwnedByPLSRepo = isOwnedByPLSRepo;
            this.AtTrialsDisplacement.IsOwnedByPLSRepo = isOwnedByPLSRepo;
            this.AtLightDisplacement.IsOwnedByPLSRepo = isOwnedByPLSRepo;
        }
    }
}
