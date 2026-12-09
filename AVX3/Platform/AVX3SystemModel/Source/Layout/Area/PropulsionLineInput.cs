using System;
using System.Xml.Serialization;

using HamJet.Types.HJTypes;

namespace HamJet.Models.SystemModels.AVX3
{
    public enum FunctionType
    {
        Input = 0,
        StateDisplay = 1,
    }

    //
    // PENDING:(WLF:-JEThink-:) NEEDS A RENAME!!! On merge-to-trunk this should get renamed to `PropulsionLineIO`.
    // But we're not doing it now to avoid doing the file rename on a devbranch, and a helluva lot of churn...
    //
    public class PropulsionLineInput : SystemFunction
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public PropulsionLineInput()
        {
            this.ProviderInstance = UInt32.MaxValue;
            this.PropulsionLine = PropulsionLineLocation.Unknown;
            this.Type = FunctionType.Input;
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlElement( "ProviderInstance" )]
        public UInt32 ProviderInstance { get; set; }

        [XmlElement( "PropulsionLine" )]
        public PropulsionLineLocation PropulsionLine { get; set; }

        [XmlIgnore()]
        public FunctionType Type { get; set; }

        [XmlIgnore()]
        public ControlStation ParentControlStation { get; set; }

        [XmlIgnore()]
        public OperatingPosition ParentOperatingPosition { get; set; }
    }
}