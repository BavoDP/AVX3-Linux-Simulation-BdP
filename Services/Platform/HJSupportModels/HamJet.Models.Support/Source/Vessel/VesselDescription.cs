using System.Xml.Serialization;
using System.Collections.ObjectModel;

using HamJet.Types.HJTypes;

using HamJet.Models.Support.VesselProjects;

namespace HamJet.Models.Support.Vessels
{
    public class VesselDescription : ModelItem
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructors
        ////////////////////////////////////////////////////////////////////////
        public VesselDescription()
            : base()
        {
            this.HullDescription = new HullDescription();

            this.PowerSupplyIs24VDC = new BooleanDataValue();

            this.PropulsionDescription = new PropulsionDescription();

            this.OverwatchConfiguration = new EnumDataValue<OverwatchConfiguration>();
        }

        /// <summary>
        /// Deep copy constructor, with optional override of isOwnedByPLSRepo
        /// </summary>
        /// <param name="isOwnedByPLSRepo">Optional. If present, the overridden value</param>
        public VesselDescription( VesselDescription source, bool? isOwnedByPLSRepo = null )
        {
            this.HullDescription = new HullDescription( source.HullDescription, isOwnedByPLSRepo );

            this.PowerSupplyIs24VDC = new BooleanDataValue( source.PowerSupplyIs24VDC, isOwnedByPLSRepo );

            this.PropulsionDescription = new PropulsionDescription( source.PropulsionDescription, isOwnedByPLSRepo );

            this.OverwatchConfiguration = new EnumDataValue<OverwatchConfiguration>( source.OverwatchConfiguration, isOwnedByPLSRepo );
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlElement( "HullDescription" )]
        public HullDescription HullDescription { get; set; }

        [XmlElement( "PowerSupplyIs24VDC" )]
        public BooleanDataValue PowerSupplyIs24VDC { get; set; }

        [XmlElement( "PropulsionDescription" )]
        public PropulsionDescription PropulsionDescription { get; set; }

        [XmlElement( "OverwatchConfiguration" )]
        public EnumDataValue<OverwatchConfiguration> OverwatchConfiguration { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public virtual void SetOwnership( bool? isOwnedByPLSRepo )
        {
            this.HullDescription.SetOwnership( isOwnedByPLSRepo );
            this.PowerSupplyIs24VDC.IsOwnedByPLSRepo = isOwnedByPLSRepo;
            this.PropulsionDescription.SetOwnership( isOwnedByPLSRepo );
            this.OverwatchConfiguration.IsOwnedByPLSRepo = isOwnedByPLSRepo;
        }
    }
}
