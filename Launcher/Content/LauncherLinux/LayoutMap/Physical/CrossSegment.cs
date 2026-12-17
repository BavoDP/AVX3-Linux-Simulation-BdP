using System;
using System.Xml.Serialization;
using System.Collections.ObjectModel;

using System.Collections.Generic;
using System.Linq;

namespace HamJet.Models.SystemModels.AVX3
{
    public class CrossSegment
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public CrossSegment()
        {
            this.XIUs = new Collection<XIU>();
            this.FFCUs = new Collection<FFCU>();
            this.HWUs = new Collection<HWU>();
            this.HTUs = new Collection<HTU>();
            this.HJUs = new Collection<HJU>();
            this.HRIUs = new Collection<HRIU>();
            this.DLUs = new Collection<DLU>();
            this.SDUs = new Collection<SDU>();
            this.MBUs = new Collection<MBU>();
            this.ACUs = new Collection<ACU>();
            this.ESIUs = new Collection<ESIU>();
            this.XCIUs = new Collection<XCIU>();
            this.VDRIUs = new Collection<VDRIU>();
            this.SJUs = new Collection<SJU>();
            this.MJUs = new Collection<MJU>();
            this.SMJUs = new Collection<SMJU>();
            this.DMIUs = new Collection<DMIU>();
            this.BTCUs = new Collection<BTCU>();
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlArray( "XIUs" )]
        [XmlArrayItem( "XIU" )]
        public Collection<XIU> XIUs { get; set; }

        [XmlArray( "FFCUs" )]
        [XmlArrayItem( "FFCU" )]
        public Collection<FFCU> FFCUs { get; set; }

        [XmlArray( "HWUs" )]
        [XmlArrayItem( "HWU" )]
        public Collection<HWU> HWUs { get; set; }

        [XmlArray( "HTUs" )]
        [XmlArrayItem( "HTU" )]
        public Collection<HTU> HTUs { get; set; }

        [XmlArray( "HJUs" )]
        [XmlArrayItem( "HJU" )]
        public Collection<HJU> HJUs { get; set; }

        [XmlArray( "HRIUs" )]
        [XmlArrayItem( "HRIU" )]
        public Collection<HRIU> HRIUs { get; set; }

        [XmlArray( "DLUs" )]
        [XmlArrayItem( "DLU" )]
        public Collection<DLU> DLUs { get; set; }

        [XmlArray( "SDUs" )]
        [XmlArrayItem( "SDU" )]
        public Collection<SDU> SDUs { get; set; }

        [XmlArray("MBUs")]
        [XmlArrayItem("MBU")]
        public Collection<MBU> MBUs { get; set; }

        [XmlArray( "ACUs" )]
        [XmlArrayItem( "ACU" )]
        public Collection<ACU> ACUs { get; set; }

        [XmlArray( "ESIUs" )]
        [XmlArrayItem( "ESIU" )]
        public Collection<ESIU> ESIUs { get; set; }

        [XmlArray( "XCIUs" )]
        [XmlArrayItem( "XCIU" )]
        public Collection<XCIU> XCIUs { get; set; }

        [XmlArray( "VDRIUs" )]
        [XmlArrayItem( "VDRIU" )]
        public Collection<VDRIU> VDRIUs { get; set; }

        [XmlArray( "SJUs" )]
        [XmlArrayItem( "SJU" )]
        public Collection<SJU> SJUs { get; set; }

        [XmlArray( "MJUs" )]
        [XmlArrayItem( "MJU" )]
        public Collection<MJU> MJUs { get; set; }

        [XmlArray( "SMJUs" )]
        [XmlArrayItem( "SMJU" )]
        public Collection<SMJU> SMJUs { get; set; }

        [XmlArray( "DMIUs" )]
        [XmlArrayItem( "DMIU" )]
        public Collection<DMIU> DMIUs { get; set; }

        [XmlArray( "BTCUs" )]
        [XmlArrayItem( "BTCU" )]
        public Collection<BTCU> BTCUs { get; set; }

    }
}

