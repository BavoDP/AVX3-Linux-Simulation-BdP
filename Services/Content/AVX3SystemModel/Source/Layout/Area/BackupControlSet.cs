using System.Xml.Serialization;

using HamJet.Types.HJTypes;
using HamJet.Models.Support;

namespace HamJet.Models.SystemModels.AVX3
{
    public class BackupControlSet : SystemFunction
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public BackupControlSet()
        {
            this.PropulsionLine = PropulsionLineLocation.Unknown;
            this.IsAftFacing = new BooleanDataValue( false );
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlElement( "PropulsionLine" )]
        public PropulsionLineLocation PropulsionLine { get; set; }

        [XmlElement( "IsAftFacing" )]
        public BooleanDataValue IsAftFacing { get; set; }

        [XmlIgnore()]
        public ControlStation ParentControlStation { get; set; }
    }
}