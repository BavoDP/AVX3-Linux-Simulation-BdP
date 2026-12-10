using System.Xml.Serialization;
using System.Collections.Generic;

using HamJet.Types.AVX3Types;
using HamJet.Models.Support;

namespace HamJet.Models.SystemModels.AVX3
{
    public class OperatorHMI : SystemFunction
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public OperatorHMI()
        {
            this.Role = new EnumDataValue<OperatorHMIRole>( OperatorHMIRole.Primary );
            this.AssociatedAlarmAckOrSilenceInputIsFitted = new BooleanDataValue( false );
            this.AssociatedAlarmAckOrSilenceInput = new AssociatedAlarmAckOrSilenceInput();
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlElement( "Role" )]
        public EnumDataValue<OperatorHMIRole> Role { get; set; }

        [XmlElement( "AssociatedAlarmAckOrSilenceInputIsFitted" )]
        public BooleanDataValue AssociatedAlarmAckOrSilenceInputIsFitted { get; set; }

        [XmlElement( "AssociatedAlarmAckOrSilenceInput" )]
        public AssociatedAlarmAckOrSilenceInput AssociatedAlarmAckOrSilenceInput  { get; set; }

        [XmlIgnore()]
        public OperatingPosition ParentOperatingPosition { get; set; }

        public override IEnumerable<UnitReference> ProviderReferences => base.ProviderReferences.CollateReferences( this.AssociatedAlarmAckOrSilenceInput );

    }
}
