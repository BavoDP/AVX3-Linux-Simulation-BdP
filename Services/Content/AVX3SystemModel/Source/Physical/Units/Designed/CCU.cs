using System;
using System.Collections.ObjectModel;
using System.Xml.Serialization;

using HamJet.Types.HJTypes;

namespace HamJet.Models.SystemModels.AVX3
{
    public class CCU : Unit
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public CCU()
        {
            this.Battery1Cables = new Collection<Cable>();
            this.Battery2Cables = new Collection<Cable>();
            this.EngineCables = new Collection<Cable>();
            this.GearboxCables = new Collection<Cable>();
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "PropulsionLineLocation" )]
        public PropulsionLineLocation PropulsionLineLocation { get; set; }

        [XmlElement( "CrossBus0" )]
        public BusReference CrossBus0 { get; set; }

        [XmlElement( "CrossBus1" )]
        public BusReference CrossBus1 { get; set; }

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
        public RemoteDemandController RemoteDemandController { get; private set; }

        [XmlIgnore()]
        public EngineInterface EngineInterface { get; private set; }

        [XmlIgnore()]
        public GearboxInterface GearboxInterface { get; private set; }

        [XmlIgnore()]
        public JetInterface JetInterface { get; private set; }

        [XmlIgnore()]
        public SteeringNozzleInterface SteeringNozzleInterface { get; private set; }

        [XmlIgnore()]
        public ReverseDuctInterface ReverseDuctInterface { get; private set; }

        [XmlIgnore()]
        public HydraulicOilPumpInterface HydraulicPumpInterface { get; private set; }

        [XmlIgnore()]
        public BearingOilPumpInterface BearingOilPumpInterface { get; private set; }

        [XmlIgnore()]
        public PropulsionLine ParentPropulsionLine => this.EngineInterface?.ParentPropulsionLine;

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public override void LinkSystemFunction( SystemFunction systemFunction )
        {
            if ( systemFunction is RemoteDemandController )
            {
                this.RemoteDemandController = systemFunction as RemoteDemandController;
            }
            else if ( systemFunction is EngineInterface )
            {
                this.EngineInterface = systemFunction as EngineInterface;
            }
            else if ( systemFunction is GearboxInterface )
            {
                this.GearboxInterface = systemFunction as GearboxInterface;
            }
            else if ( systemFunction is JetInterface )
            {
                this.JetInterface = systemFunction as JetInterface;
            }
            else if ( systemFunction is SteeringNozzleInterface )
            {
                this.SteeringNozzleInterface = systemFunction as SteeringNozzleInterface;
            }
            else if ( systemFunction is ReverseDuctInterface )
            {
                this.ReverseDuctInterface = systemFunction as ReverseDuctInterface;
            }
            else if ( systemFunction is HydraulicOilPumpInterface )
            {
                this.HydraulicPumpInterface = systemFunction as HydraulicOilPumpInterface;
            }
            else if ( systemFunction is BearingOilPumpInterface )
            {
                this.BearingOilPumpInterface = systemFunction as BearingOilPumpInterface;
            }
            else
            {
                // Unknown / Not Applicable System Function
                // Do nothing
            }

            base.LinkSystemFunction( systemFunction );
        }
    }
}
