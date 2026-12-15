using System.Xml.Serialization;
using HamJet.Types.HJTypes;
using HamJet.Models.Support.VesselProjects;

namespace HamJet.Models.Support.Vessels
{
    public class PropulsionLineDescription : ModelItem
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructors
        ////////////////////////////////////////////////////////////////////////
        public PropulsionLineDescription()
        {
            this.PropulsionLineLocation = Types.HJTypes.PropulsionLineLocation.Unknown;
            this.EngineDescription = new EngineDescription();
            this.GearboxDescription = new GearboxDescription();
            this.JetDescription = new JetDescription();
        }

        /// <summary>
        /// Deep copy constructor, with optional override of isOwnedByPLSRepo
        /// </summary>
        /// <param name="isOwnedByPLSRepo">Optional. If present, the overridden value</param>
        public PropulsionLineDescription( PropulsionLineDescription source, bool? isOwnedByPLSRepo = null )
        {
            this.PropulsionLineLocation = source.PropulsionLineLocation;
            this.EngineDescription = new EngineDescription( source.EngineDescription, isOwnedByPLSRepo );
            this.GearboxDescription = new GearboxDescription( source.GearboxDescription, isOwnedByPLSRepo );
            this.JetDescription = new JetDescription( source.JetDescription, isOwnedByPLSRepo );
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////

        [XmlElement( "PropulsionLineLocation" )]
        public PropulsionLineLocation PropulsionLineLocation { get; set; }

        [XmlElement( "EngineDescription" )]
        public EngineDescription EngineDescription { get; set; }

        [XmlElement( "GearboxDescription" )]
        public GearboxDescription GearboxDescription { get; set; }

        [XmlElement( "JetDescription" )]
        public JetDescription JetDescription { get; set; }

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public void UpdateFrom( PropulsionLineDescription source )
        {
            this.EngineDescription.UpdateFrom( source.EngineDescription );
            this.GearboxDescription.UpdateFrom( source.GearboxDescription );
            this.JetDescription.UpdateFrom( source.JetDescription );
        }

        public void SetOwnership( bool? isOwnedByPLSRepo )
        {
            this.EngineDescription.SetOwnership( isOwnedByPLSRepo );
            this.GearboxDescription.SetOwnership( isOwnedByPLSRepo );
            this.JetDescription.SetOwnership( isOwnedByPLSRepo );
        }
    }
}