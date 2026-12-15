using System.Xml.Serialization;

using HamJet.Types.HJTypes;
using HamJet.Protocols.BaseProtocol;
using HamJet.Models.Support;
using System;

namespace HamJet.Models.SystemModels.AVX3
{
    public class BowThrusterThrustEnvelope : PGNBasedDataItem
    {
        private const ThrustLong.Values _DefaultAxisThrust = ThrustLong.Values.Error;

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public BowThrusterThrustEnvelope() : base()
        {
            this.InitialiseProperties();
        }

        public BowThrusterThrustEnvelope( DiscoveredNode parent ) :
            base( parent, (uint)HamJet.Protocols.AVX3Protocol.PGNumber.PGNBowThrusterThrustEnvelope )
        {
            this.InitialiseProperties();
        }


        private void InitialiseProperties()
        {
            this.MaximumSway = new NumericDataValue<ThrustLong, ThrustLong.Values>( _DefaultAxisThrust );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "Location" )]
        public InputTarget Location { get; set; }

        [XmlElement( "Index" )]
        public UInt32 Index { get; set; }

        [XmlElement( "MaximumSway" )]
        public NumericDataValue<ThrustLong, ThrustLong.Values> MaximumSway { get; set; }

        [XmlIgnore()]
        public bool IsRetrieved => ( this.MaximumSway.IsRetrieved.HasValue ) && ( this.MaximumSway.IsRetrieved == true );

        [XmlIgnore()]
        public bool IsInRange => this.MaximumSway.IsInRange;

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////

        public override bool AssignFromPG( IParameterGroup parameterGroup )
        {
            if ( parameterGroup is HamJet.Protocols.AVX3Protocol.BowThrusterThrustEnvelope bowThrusterThrustEnvelope )
            {
                this.MaximumSway.AssignRetrievedValue( bowThrusterThrustEnvelope.SwayMax );

                if ( base.Parent is DiscoveredNode node )
                {
                    node.OnPGNRetrieved( base.PGN );
                }
                return true;
            }
            else
            {
                return false;
            }
        }

    }
}
