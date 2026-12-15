using System.Xml.Serialization;

using HamJet.Types.HJTypes;

using HamJet.Models.Support.VesselProjects;

namespace HamJet.Models.Support.Vessels
{
    public class JetDescription : ModelItem
    {
        private const RPM.Values _DefaultUpperJetShaftSpeedLimit = RPM.Values.Error;

        ////////////////////////////////////////////////////////////////////////
        // Constructors
        ////////////////////////////////////////////////////////////////////////
        public JetDescription()
            : base()
        {
            this.JetModel = new EnumDataValue<JetModel>();
            this.JetConfiguration = new JetConfiguration();
            this.DistanceBelowWaterline = new NumericDataValue<LengthHigh, LengthHigh.Values>();
        }

        /// <summary>
        /// Deep copy constructor, with optional override of isOwnedByPLSRepo
        /// </summary>
        /// <param name="isOwnedByPLSRepo">Optional. If present, the overridden value</param>
        public JetDescription( JetDescription source, bool? isOwnedByPLSRepo = null )
        {
            this.JetModel = new EnumDataValue<JetModel>( source.JetModel, isOwnedByPLSRepo );
            this.JetConfiguration = new JetConfiguration( source.JetConfiguration, isOwnedByPLSRepo );
            this.DistanceBelowWaterline = new NumericDataValue<LengthHigh, LengthHigh.Values>( source.DistanceBelowWaterline, isOwnedByPLSRepo );
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlElement( "Model" )]
        public EnumDataValue<JetModel> JetModel { get; set; }

        [XmlElement( "JetConfiguration" )]
        public JetConfiguration JetConfiguration { get; set; }

        [XmlElement( "DistanceBelowWaterline" )]
        public NumericDataValue<LengthHigh, LengthHigh.Values> DistanceBelowWaterline { get; set; }

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public void UpdateFrom( JetDescription source )
        {
            this.JetModel.Value = source.JetModel.Value;
            this.JetModel.IsOwnedByPLSRepo = source.JetModel.IsOwnedByPLSRepo;
            this.DistanceBelowWaterline.Value = source.DistanceBelowWaterline.Value;
            this.DistanceBelowWaterline.IsOwnedByPLSRepo = source.DistanceBelowWaterline.IsOwnedByPLSRepo;
        }

        public void SetOwnership( bool? isOwnedByPLSRepo )
        {
            this.JetModel.IsOwnedByPLSRepo = isOwnedByPLSRepo;
            this.DistanceBelowWaterline.IsOwnedByPLSRepo = isOwnedByPLSRepo;
        }
    }
}