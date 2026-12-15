using System;
using System.Xml.Serialization;
using System.Collections.ObjectModel;
using System.Collections.Generic;
using System.Linq;

namespace HamJet.Models.SystemModels.AVX3
{
    public class PropulsionLineBus : Bus
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public PropulsionLineBus()
        {
            this.JCUs = new Collection<JCU>();
            this.DPIUs = new Collection<DPIU>();
            this.ESIUs = new Collection<ESIU>();
            this.PCXUs = new Collection<PCXU>();
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////

        // A Propulsion-Line Bus will have EITHER a Single JCU (for both Steering & Reverse)
        // OR a Collection of TWO JCUs (one for Steering, one for Reverse)
        [XmlElement( "JCU" )]
        public JCU JCU { get; set; }

        [XmlArray( "JCUs" )]
        [XmlArrayItem( "JCU" )]
        public Collection<JCU> JCUs { get; set; }

        // DPIUs, up to three
        [XmlArray( "DPIUs" )]
        [XmlArrayItem( "DPIU" )]
        public Collection<DPIU> DPIUs { get; set; }

        [XmlArray( "ESIUs" )]
        [XmlArrayItem( "ESIU" )]
        public Collection<ESIU> ESIUs { get; set; }

        [XmlArray( "PCXUs" )]
        [XmlArrayItem( "PCXU" )]
        public Collection<PCXU> PCXUs { get; set; }

        [XmlIgnore()]
        public IEnumerable<Unit> Units => new IEnumerable<Unit>[]
                                          {
                                              this.JCUs,
                                              this.DPIUs,
                                              this.ESIUs,
                                              this.PCXUs
                                          }.SelectMany( unit => unit );

        [XmlElement( "PCU" )]
        public UnitReference PCU { get; set; }

        ////////////////////////////////////////////////////////////////////////
        // Public
        ////////////////////////////////////////////////////////////////////////

        public UnitReference GetJCUUnitReference( long index )
        {
            return ( index >= 0 ) && ( index < this.JCUs.Count ) ? new UnitReference( this.JCUs[(int) index] ) : null;
        }
    }
}
