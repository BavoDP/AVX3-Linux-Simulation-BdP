using System;
using System.Xml.Serialization;

using HamJet.Models.Support.VesselProjects;

namespace HamJet.Models.Support.Vessels
{
    ////////////////////////////////////////////////////////////////////////
    // Constructors
    ////////////////////////////////////////////////////////////////////////
    public class AHReferenceDescription : ModelItem
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructors
        ////////////////////////////////////////////////////////////////////////
        public AHReferenceDescription()
        {
            this.AHReferenceInterfaceIndex = UInt32.MaxValue;
            this.Orientation = new EnumDataValue<AdvancedControllerOrientation>( AdvancedControllerOrientation.LabelAsternCableDown );
        }

        /// <summary>
        /// Deep copy constructor, with optional override of isOwnedByPLSRepo
        /// </summary>
        /// <param name="isOwnedByPLSRepo">Optional. If present, the overridden value</param>
        public AHReferenceDescription( AHReferenceDescription source, bool? isOwnedByPLSRepo = null )
        {
            this.AHReferenceInterfaceIndex = source.AHReferenceInterfaceIndex;
            this.Orientation = new EnumDataValue<AdvancedControllerOrientation>( source.Orientation, isOwnedByPLSRepo );
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlElement( "AHReferenceInterfaceIndex" )]
        public UInt32 AHReferenceInterfaceIndex { get; set; }

        [XmlElement( "Orientation" )]
        public EnumDataValue<AdvancedControllerOrientation> Orientation { get; set; }

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public void SetOwnership( bool? isOwnedByPLSRepo )
        {
            this.Orientation.IsOwnedByPLSRepo = isOwnedByPLSRepo;
        }
    }
}
