using System;
using System.Xml.Serialization;
using System.Collections.ObjectModel;

namespace HamJet.Models.SystemModels.AVX3
{
    public enum ControlSetForm
    {
        Console = 0,
        Seat = 1,
        // Control Set is external to the Remote System (e.g. via XCP)
        External = 2
    }

    public class RemoteControlSet : SystemFunction
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public RemoteControlSet()
        {
            this.Index = UInt32.MaxValue;
            this.Form = "Console";
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlElement( "Index" )]
        public UInt32 Index { get; set; }

        [XmlElement( "Form" )]
        public string Form { get; set; }

        [XmlIgnore()]
        public OperatingPosition ParentOperatingPosition { get; set; }
    }
}
