using System;
using System.Collections.ObjectModel;
using System.Xml.Serialization;

namespace HamJet.Models.SystemModels.AVX3
{
    // Propulsion Control Unit
    //
    public class PCU : Unit
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public PCU()
        {
            this.Battery1Cables = new Collection<Cable>();
            this.Battery2Cables = new Collection<Cable>();
            this.EngineCables = new Collection<Cable>();
            this.GearboxCables = new Collection<Cable>();
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "PropulsionLineBus" )]
        public String PropulsionLineBus { get; set; }

        [XmlElement( "BackupBus" )]
        public String BackupBus { get; set; }

        [XmlElement( "LCU" )]
        public LCU LCU { get; set; }

        [XmlArray( "Battery1Cables" )]
        [XmlArrayItem( "Cable" )]
        public Collection<Cable> Battery1Cables { get; set; }

        [XmlArray( "Battery2Cables" )]
        [XmlArrayItem( "Cable" )]
        public Collection<Cable> Battery2Cables { get; set; }

        [XmlArray( "EngineCables" )]
        [XmlArrayItem( "Cable" )]
        public Collection<Cable> EngineCables { get; set; }

        [XmlArray( "GearboxCables" )]
        [XmlArrayItem( "Cable" )]
        public Collection<Cable> GearboxCables { get; set; }


        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public override void LinkSystemFunction( SystemFunction systemFunction )
        {

            base.LinkSystemFunction( systemFunction );
        }
    }
}
