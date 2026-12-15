using HamJet.Models.Support;
using HamJet.Types.HJTypes;
using System;
using System.Xml.Serialization;

namespace HamJet.Models.SystemModels.AVX3
{
    public class ElectricalSystemInterface : SystemFunction
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public ElectricalSystemInterface()
        {
            this.Index = uint.MaxValue;
            this.InterfaceType = new EnumDataValue<ElectricalSystemInterfaceType>( ElectricalSystemInterfaceType.NotFitted );
            this.Scope = new EnumDataValue<ElectricalSystemScope>( ElectricalSystemScope.Unknown );
            this.Position = new EnumDataValue<ElectricalSystemScope>( ElectricalSystemScope.Unknown );
            this.AlarmIndicationIsFitted = new BooleanDataValue( false );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "Index" )]
        public uint Index { get; set; }

        [XmlElement( "InterfaceType" )]
        public EnumDataValue<ElectricalSystemInterfaceType> InterfaceType { get; set; }

        // The scope of the Electrical System interfaced by this system
        // Each ESIU should only be bound to a single Electrical System Interface
        // We currently only support an Electrical System Interface interfacing to a single Electrical System
        // with the same scope as the interface. If we need to support multiple Electrical Systems per interface, we would
        // need to add a new property here with a list of the Electrical System Scopes this interface interfaces to.
        [XmlElement( "Scope" )]
        public EnumDataValue<ElectricalSystemScope> Scope { get; set; }

        // The "position" of the Electrical System Interface. This may be different to, and more specific than the scope of
        // the interfaced Electrical System, e.g. an ESIU on the Port-Inner propulsion-line interfacing to the Starboard
        // Electrical System would have Scope=Starboard but Position=PortInner
        [XmlElement( "Position" )]
        public EnumDataValue<ElectricalSystemScope> Position { get; set; }

        [XmlElement( "AlarmIndicationIsFitted" )]
        public BooleanDataValue AlarmIndicationIsFitted { get; set; }

        [XmlIgnore]
        public string Label => $"Interface {this.Index} - {this.Scope.ValueText}";

        [XmlIgnore]
        public bool InterfaceIsXCP => ( this.InterfaceType.Value == ElectricalSystemInterfaceType.XCP ) ||
                                      ( this.InterfaceType.Value == ElectricalSystemInterfaceType.XCPFlagBased );
    }
}