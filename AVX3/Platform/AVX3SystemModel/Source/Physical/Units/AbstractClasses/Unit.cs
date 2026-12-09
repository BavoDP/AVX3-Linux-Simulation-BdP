using System;
using System.Collections.Generic;
using System.Linq;
using System.Xml.Serialization;

namespace HamJet.Models.SystemModels.AVX3
{
    public abstract class Unit : ReferencedItem
    {
        private readonly List<SystemFunction> _systemFunctions = new();

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public Unit()
        {
            this.Position = -1;
            this.Timestamp = DateTime.Now;
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlIgnore()]
        public DateTime Timestamp { get; set; }

        [XmlElement( "BusReference" )]
        public BusReference BusReference { get; set; }

        [XmlElement( "Position" )]
        public int Position { get; set; }

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public virtual void LinkSystemFunction( SystemFunction systemFunction )
        {
            _systemFunctions.Add( systemFunction );
        }

        public bool IsProviderOf( string systemFunction )
        {
            if ( string.IsNullOrEmpty( systemFunction ) )
            {
                // This might seem downside-up, but essentially we're saying _all_ units provide the null/empty systemFunction
                return true;
            }
            return _systemFunctions.Any( f => f.GetType().Name == systemFunction );
        }
    }
}
