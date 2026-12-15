using System;
using System.Xml.Serialization;

namespace HamJet.Models.Support.VesselProjects
{
    public class ModelTestingDetails : ModelItem
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructors
        ////////////////////////////////////////////////////////////////////////
        public ModelTestingDetails()
        {
            this.IncludesWind = new BooleanDataValue( false );
            this.IncludesWaves = new BooleanDataValue( false );
        }

        /// <summary>
        /// Deep copy constructor, with optional override of isOwnedByPLSRepo
        /// </summary>
        /// <param name="isOwnedByPLSRepo">Optional. If present, the overridden value</param>
        public ModelTestingDetails( ModelTestingDetails source, bool? isOwnedByPLSRepo = null )
        {
            this.IncludesWind = new BooleanDataValue( source.IncludesWind, isOwnedByPLSRepo: isOwnedByPLSRepo );
            this.IncludesWaves = new BooleanDataValue( source.IncludesWaves, isOwnedByPLSRepo: isOwnedByPLSRepo );
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlElement( "IncludesWind" )]
        public BooleanDataValue IncludesWind { get; set; }

        [XmlElement( "IncludesWaves" )]
        public BooleanDataValue IncludesWaves { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void SetOwnership( bool? isOwnedByPLSRepo )
        {
            this.IncludesWind.IsOwnedByPLSRepo = isOwnedByPLSRepo;
            this.IncludesWaves.IsOwnedByPLSRepo = isOwnedByPLSRepo;
        }
    }
}
