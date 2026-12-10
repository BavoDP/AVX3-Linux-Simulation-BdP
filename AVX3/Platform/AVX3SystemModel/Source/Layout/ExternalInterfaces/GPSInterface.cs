using System;
using System.Xml.Serialization;

using HamJet.Types.HJTypes;
using HamJet.Models.Support;
// PENDING CAP - Delete file, GPSType is now a PG parameter (and we can probably drop the layout map check)

namespace HamJet.Models.SystemModels.AVX3
{
    public class GPSInterface : SystemFunction
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public GPSInterface()
        {
            this.Index = UInt32.MaxValue;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "Index" )]
        public UInt32 Index { get; set; }
    }
}