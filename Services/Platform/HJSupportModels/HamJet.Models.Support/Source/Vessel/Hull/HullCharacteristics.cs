using System;
using System.Xml.Serialization;
using HamJet.Models.Support.VesselProjects;

namespace HamJet.Models.Support.Vessels
{
    public class HullCharacteristics : ModelItem
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructors
        ////////////////////////////////////////////////////////////////////////
        public HullCharacteristics()
        {
            this.HullGeometry = new HullGeometry();
            this.HullDisplacement = new HullDisplacement();
        }

        /// <summary>
        /// Deep copy constructor, with optional override of isOwnedByPLSRepo
        /// </summary>
        /// <param name="isOwnedByPLSRepo">Optional. If present, the overridden value</param>
        public HullCharacteristics( HullCharacteristics source, bool? isOwnedByPLSRepo = null )
        {
            this.HullGeometry = new HullGeometry( source.HullGeometry, isOwnedByPLSRepo );
            this.HullDisplacement = new HullDisplacement( source.HullDisplacement, isOwnedByPLSRepo );
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlElement( "HullGeometry" )]
        public HullGeometry HullGeometry { get; set; }

        [XmlElement( "HullDisplacement" )]
        public HullDisplacement HullDisplacement { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void SetOwnership( bool? isOwnedByPLSRepo )
        {
            this.HullGeometry.SetOwnership( isOwnedByPLSRepo );
            this.HullDisplacement.SetOwnership( isOwnedByPLSRepo );
        }
    }
}