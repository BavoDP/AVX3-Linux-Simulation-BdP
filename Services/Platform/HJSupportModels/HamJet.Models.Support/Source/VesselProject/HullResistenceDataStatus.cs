using System;
using System.Xml.Serialization;

namespace HamJet.Models.Support.VesselProjects
{
    public class HullResistanceDataStatus : ModelItem
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructors
        ////////////////////////////////////////////////////////////////////////
        public HullResistanceDataStatus()
        {
            this.Estimated = new BooleanDataValue();
            this.ModelTested = new BooleanDataValue();
            this.ModelTestingDetails = new ModelTestingDetails();
        }

        /// <summary>
        /// Deep copy constructor, with optional override of isOwnedByPLSRepo
        /// </summary>
        /// <param name="isOwnedByPLSRepo">Optional. If present, the overridden value</param>
        public HullResistanceDataStatus( HullResistanceDataStatus source, bool? isOwnedByPLSRepo = null )
        {
            this.Estimated = new BooleanDataValue( source.Estimated, isOwnedByPLSRepo: isOwnedByPLSRepo );
            this.ModelTested = new BooleanDataValue( source.ModelTested, isOwnedByPLSRepo: isOwnedByPLSRepo );
            this.ModelTestingDetails = new ModelTestingDetails( source.ModelTestingDetails, isOwnedByPLSRepo: isOwnedByPLSRepo );
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlElement( "Estimated" )]
        public BooleanDataValue Estimated { get; set; }

        [XmlElement( "ModelTested" )]
        public BooleanDataValue ModelTested { get; set; }

        [XmlElement( "ModelTestingDetails" )]
        public ModelTestingDetails ModelTestingDetails { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void SetOwnership( bool? isOwnedByPLSRepo )
        {
            this.Estimated.IsOwnedByPLSRepo = isOwnedByPLSRepo;
            this.ModelTested.IsOwnedByPLSRepo = isOwnedByPLSRepo;
            this.ModelTestingDetails.SetOwnership( isOwnedByPLSRepo );
        }
    }
}
