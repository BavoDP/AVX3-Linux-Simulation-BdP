using System;
using System.Xml.Serialization;
using System.Collections.ObjectModel;

using HamJet.Models.Support;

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
            this.Form = new EnumDataValue<ControlSetForm>( ControlSetForm.Console );
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlElement( "Index" )]
        public UInt32 Index { get; set; }

        [XmlElement( "Form" )]
        public EnumDataValue<ControlSetForm> Form { get; set; }

        [XmlIgnore()]
        public OperatingPosition ParentOperatingPosition { get; set; }
    }
}
