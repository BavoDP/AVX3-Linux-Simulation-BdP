using System.Xml.Serialization;
using System.Collections.ObjectModel;
using HamJet.Types.HJTypes;
using HamJet.Models.Support.VesselProjects;

namespace HamJet.Models.Support.Vessels
{
    public class AutopilotDescription
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructors
        ////////////////////////////////////////////////////////////////////////
        public AutopilotDescription()
        {
            this.Make = new TextDataValue();
            this.Model = new TextDataValue();
        }

        /// <summary>
        /// Deep copy constructor, with optional override of isOwnedByPLSRepo
        /// </summary>
        /// <param name="isOwnedByPLSRepo">Optional. If present, the overridden value</param>
        public AutopilotDescription( AutopilotDescription source, bool? isOwnedByPLSRepo = null )
        {
            this.Make = new TextDataValue( source.Make, isOwnedByPLSRepo );
            this.Model = new TextDataValue( source.Model, isOwnedByPLSRepo );
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////

        [XmlElement( "Make" )]
        public TextDataValue Make { get; set; }

        [XmlElement( "Model" )]
        public TextDataValue Model { get; set; }

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public void SetOwnership( bool? isOwnedByPLSRepo )
        {
            this.Make.IsOwnedByPLSRepo = isOwnedByPLSRepo;
            this.Model.IsOwnedByPLSRepo = isOwnedByPLSRepo;
        }
    }
}