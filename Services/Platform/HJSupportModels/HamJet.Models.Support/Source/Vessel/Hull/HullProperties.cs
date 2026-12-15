using System;
using System.Xml.Serialization;

using HamJet.Models.Support.VesselProjects;

namespace HamJet.Models.Support.Vessels
{
    public class HullProperties : ModelItem
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructors
        ////////////////////////////////////////////////////////////////////////
        public HullProperties()
        {
            this.Planing = new BooleanDataValue();
            this.SemiDisplacement = new BooleanDataValue();
            this.Displacement = new BooleanDataValue();
            this.BargeLandingCraft = new BooleanDataValue();
            this.HardChine = new BooleanDataValue();
            this.RoundBilge = new BooleanDataValue();
            this.RIBRHIB = new BooleanDataValue();
            this.Other = new BooleanDataValue();
            this.OtherDetails = new TextDataValue();
        }

        /// <summary>
        /// Deep copy constructor, with optional override of isOwnedByPLSRepo
        /// </summary>
        /// <param name="isOwnedByPLSRepo">Optional. If present, the overridden value</param>
        public HullProperties( HullProperties source, bool? isOwnedByPLSRepo = null )
        {
            this.Planing = new BooleanDataValue( source.Planing, isOwnedByPLSRepo );
            this.SemiDisplacement = new BooleanDataValue( source.SemiDisplacement, isOwnedByPLSRepo );
            this.Displacement = new BooleanDataValue( source.Displacement, isOwnedByPLSRepo );
            this.BargeLandingCraft = new BooleanDataValue( source.BargeLandingCraft, isOwnedByPLSRepo );
            this.HardChine = new BooleanDataValue( source.HardChine, isOwnedByPLSRepo );
            this.RoundBilge = new BooleanDataValue( source.RoundBilge, isOwnedByPLSRepo );
            this.RIBRHIB = new BooleanDataValue( source.RIBRHIB, isOwnedByPLSRepo );
            this.Other = new BooleanDataValue( source.Other, isOwnedByPLSRepo );
            this.OtherDetails = new TextDataValue( source.OtherDetails, isOwnedByPLSRepo );
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlElement( "Planing" )]
        public BooleanDataValue Planing { get; set; }

        [XmlElement( "SemiDisplacement" )]
        public BooleanDataValue SemiDisplacement { get; set; }

        [XmlElement( "Displacement" )]
        public BooleanDataValue Displacement { get; set; }

        [XmlElement( "BargeLandingCraft" )]
        public BooleanDataValue BargeLandingCraft { get; set; }

        [XmlElement( "HardChine" )]
        public BooleanDataValue HardChine { get; set; }

        [XmlElement( "RoundBilge" )]
        public BooleanDataValue RoundBilge { get; set; }

        [XmlElement( "RIBRHIB" )]
        public BooleanDataValue RIBRHIB { get; set; }

        [XmlElement( "Other" )]
        public BooleanDataValue Other { get; set; }

        [XmlElement( "OtherDetails" )]
        public TextDataValue OtherDetails { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void SetOwnership( bool? isOwnedByPLSRepo )
        {
            this.Planing.IsOwnedByPLSRepo = isOwnedByPLSRepo;
            this.SemiDisplacement.IsOwnedByPLSRepo = isOwnedByPLSRepo;
            this.Displacement.IsOwnedByPLSRepo = isOwnedByPLSRepo;
            this.BargeLandingCraft.IsOwnedByPLSRepo = isOwnedByPLSRepo;
            this.HardChine.IsOwnedByPLSRepo = isOwnedByPLSRepo;
            this.RoundBilge.IsOwnedByPLSRepo = isOwnedByPLSRepo;
            this.RIBRHIB.IsOwnedByPLSRepo = isOwnedByPLSRepo;
            this.Other.IsOwnedByPLSRepo = isOwnedByPLSRepo;
            this.OtherDetails.IsOwnedByPLSRepo = isOwnedByPLSRepo;
        }
    }
}