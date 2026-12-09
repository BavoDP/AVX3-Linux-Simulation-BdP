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
            this.BackupGearboxInputs = new Collection<PropulsionLineInput>();
            this.Battery1Cables = new Collection<Cable>();
            this.Battery2Cables = new Collection<Cable>();
            this.EngineCables = new Collection<Cable>();
            this.GearboxCables = new Collection<Cable>();
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "PropulsionLineBus" )]
        public BusReference PropulsionLineBus { get; set; }

        [XmlElement( "BackupBus" )]
        public BusReference BackupBus { get; set; }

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

        [XmlIgnore()]
        public Collection<PropulsionLineInput> BackupGearboxInputs { get; private set; }

        [XmlIgnore()]
        public PropulsionController PropulsionController { get; private set; }

        [XmlIgnore()]
        public EngineInterface EngineInterface { get; private set; }

        [XmlIgnore()]
        public GearboxInterface GearboxInterface { get; private set; }

        [XmlIgnore()]
        public PropulsionLine ParentPropulsionLine => PropulsionController?.ParentPropulsionLine ??
                                                      EngineInterface?.ParentPropulsionLine;

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public override void LinkSystemFunction( SystemFunction systemFunction )
        {
            if ( systemFunction is PropulsionLineInput backupGearboxInput )
            {
                this.BackupGearboxInputs.Add( backupGearboxInput );
            }
            else if ( systemFunction is PropulsionController propulsionController )
            {
                this.PropulsionController = propulsionController;
            }
            else if ( systemFunction is EngineInterface engineInterface )
            {
                this.EngineInterface = engineInterface;
            }
            else if ( systemFunction is GearboxInterface gearboxInterface )
            {
                this.GearboxInterface = gearboxInterface;
            }

            base.LinkSystemFunction( systemFunction );
        }
    }
}
