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
            this.InterfaceType = "NotFitted";
            this.Scope = "Unknown";
            this.Position = "Unknown";
            this.AlarmIndicationIsFitted = string.Empty;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "Index" )]
        public uint Index { get; set; }

        [XmlElement( "InterfaceType" )]
        public string InterfaceType { get; set; }

        // The scope of the Electrical System interfaced by this system
        // Each ESIU should only be bound to a single Electrical System Interface
        // We currently only support an Electrical System Interface interfacing to a single Electrical System
        // with the same scope as the interface. If we need to support multiple Electrical Systems per interface, we would
        // need to add a new property here with a list of the Electrical System Scopes this interface interfaces to.
        [XmlElement( "Scope" )]
        public string Scope { get; set; }

        // The "position" of the Electrical System Interface. This may be different to, and more specific than the scope of
        // the interfaced Electrical System, e.g. an ESIU on the Port-Inner propulsion-line interfacing to the Starboard
        // Electrical System would have Scope=Starboard but Position=PortInner
        [XmlElement( "Position" )]
        public string Position { get; set; }

        [XmlElement( "AlarmIndicationIsFitted" )]
        public string AlarmIndicationIsFitted { get; set; }

    }
}