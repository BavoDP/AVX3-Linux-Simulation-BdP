using System.Xml.Serialization;

using HamJet.Types.HJTypes;
using HamJet.Models.Support;
using System.Collections.Generic;
using System.Linq;

namespace HamJet.Models.SystemModels.AVX3
{
    public class AdvancedControlModeInputs : SystemFunction
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public AdvancedControlModeInputs()
        {
            this.StationKeepingModeInputIsFitted = new BooleanDataValue( false );
            this.VirtualAnchorModeInputIsFitted = new BooleanDataValue( false );
            this.StationKeepingModeInput = new Input();
            this.VirtualAnchorModeInput = new Input();
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////

        [XmlElement( "StationKeepingModeInputIsFitted" )]
        public BooleanDataValue StationKeepingModeInputIsFitted { get; set; }

        [XmlElement( "StationKeepingModeInput" )]
        public Input StationKeepingModeInput { get; set; }

        [XmlElement( "VirtualAnchorModeInputIsFitted" )]
        public BooleanDataValue VirtualAnchorModeInputIsFitted { get; set; }

        [XmlElement( "VirtualAnchorModeInput" )]
        public Input VirtualAnchorModeInput { get; set; }

        [XmlIgnore]
        public override IEnumerable<UnitReference> ProviderReferences => base.ProviderReferences.CollateReferences( this.StationKeepingModeInput )
                                                                                                .CollateReferences( this.VirtualAnchorModeInput );

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////

        public void SetActiveProviderUnitReference( UnitReference designedUnitReference )
        {
            this.ProviderReference = designedUnitReference;
            this.StationKeepingModeInputIsFitted.Value = true;
            this.StationKeepingModeInput.ProviderReference = designedUnitReference;
            this.VirtualAnchorModeInputIsFitted.Value = true;
            this.VirtualAnchorModeInput.ProviderReference = designedUnitReference;
        }
    }
}