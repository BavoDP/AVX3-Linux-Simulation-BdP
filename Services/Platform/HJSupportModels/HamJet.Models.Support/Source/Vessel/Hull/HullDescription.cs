using System.Xml.Serialization;

using HamJet.Models.Support.VesselProjects;

namespace HamJet.Models.Support.Vessels
{
    public class HullDescription : ModelItem
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructors
        ////////////////////////////////////////////////////////////////////////
        public HullDescription()
        {
            this.HullMaterial = new EnumDataValue<HullMaterial>();
            this.OtherHullMaterialDetails = new TextDataValue();
            this.HullForm = new EnumDataValue<HullForm>();
            this.OtherHullFormDetails = new TextDataValue();
            this.SuperstructureLocation = new EnumDataValue<SuperstructureLocation>();
            this.HullProperties = new HullProperties();
            this.HullCharacteristics = new HullCharacteristics();
        }

        /// <summary>
        /// Deep copy constructor, with optional override of isOwnedByPLSRepo
        /// </summary>
        /// <param name="isOwnedByPLSRepo">Optional. If present, the overridden value</param>
        public HullDescription( HullDescription source, bool? isOwnedByPLSRepo = null )
        {
            this.HullMaterial = new EnumDataValue<HullMaterial>( source.HullMaterial, isOwnedByPLSRepo );
            this.OtherHullMaterialDetails = new TextDataValue( source.OtherHullMaterialDetails, isOwnedByPLSRepo );
            this.HullForm = new EnumDataValue<HullForm>( source.HullForm, isOwnedByPLSRepo );
            this.OtherHullFormDetails = new TextDataValue( source.OtherHullFormDetails, isOwnedByPLSRepo );
            this.SuperstructureLocation = new EnumDataValue<SuperstructureLocation>( source.SuperstructureLocation, isOwnedByPLSRepo );
            this.HullProperties = new HullProperties( source.HullProperties, isOwnedByPLSRepo );
            this.HullCharacteristics = new HullCharacteristics( source.HullCharacteristics, isOwnedByPLSRepo );
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlElement( "HullMaterial" )]
        public EnumDataValue<HullMaterial> HullMaterial { get; set; }

        [XmlElement( "OtherHullMaterialDetails" )]
        public TextDataValue OtherHullMaterialDetails { get; set; }

        [XmlElement( "HullForm" )]
        public EnumDataValue<HullForm> HullForm { get; set; }

        [XmlElement( "OtherHullFormDetails" )]
        public TextDataValue OtherHullFormDetails { get; set; }

        [XmlElement( "SuperstructureLocation" )]
        public EnumDataValue<SuperstructureLocation> SuperstructureLocation { get; set; }

        [XmlElement( "HullProperties" )]
        public HullProperties HullProperties { get; set; }

        [XmlElement( "HullCharacteristics" )]
        public HullCharacteristics HullCharacteristics { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void SetOwnership( bool? isOwnedByPLSRepo )
        {
            this.HullMaterial.IsOwnedByPLSRepo = isOwnedByPLSRepo;
            this.OtherHullMaterialDetails.IsOwnedByPLSRepo = isOwnedByPLSRepo;
            this.HullForm.IsOwnedByPLSRepo = isOwnedByPLSRepo;
            this.OtherHullFormDetails.IsOwnedByPLSRepo = isOwnedByPLSRepo;
            this.SuperstructureLocation.IsOwnedByPLSRepo = isOwnedByPLSRepo;
            this.HullProperties.SetOwnership( isOwnedByPLSRepo );
            this.HullCharacteristics.SetOwnership( isOwnedByPLSRepo );
        }
    }
}
