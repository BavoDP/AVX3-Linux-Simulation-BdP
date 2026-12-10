using System;
using System.Xml.Serialization;

using HamJet.Types.HJTypes;

using HamJet.Protocols.BaseProtocol;
using HamJet.Protocols.ISO11783Protocol;

using HamJet.Models.Support;

namespace HamJet.Models.SystemModels.AVX3
{
    public class JetThrustEnvelope : PGNBasedDataItem
    {
        private const ThrustLong.Values _DefaultAxisThrust = ThrustLong.Values.Error;

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public JetThrustEnvelope() : base()
        {
            this.InitialiseProperties();
        }

        public JetThrustEnvelope( DiscoveredNode parent, uint PGN ) : base( parent, PGN )
        {
            this.InitialiseProperties();
        }


        private void InitialiseProperties()
        {
            this.PropulsionLineLocation = PropulsionLineLocation.Unknown;
            this.MaximumAhead = new NumericDataValue<ThrustLong, ThrustLong.Values>( _DefaultAxisThrust );
            this.MaximumAstern = new NumericDataValue<ThrustLong, ThrustLong.Values>( _DefaultAxisThrust );
            this.MaximumSway = new NumericDataValue<ThrustLong, ThrustLong.Values>( _DefaultAxisThrust );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "PropulsionLineLocation" )]
        public PropulsionLineLocation PropulsionLineLocation { get; set; }

        [XmlElement( "MaximumAhead" )]
        public NumericDataValue<ThrustLong, ThrustLong.Values> MaximumAhead { get; set; }

        [XmlElement( "MaximumAstern" )]
        public NumericDataValue<ThrustLong, ThrustLong.Values> MaximumAstern { get; set; }

        [XmlElement( "MaximumSway" )]
        public NumericDataValue<ThrustLong, ThrustLong.Values> MaximumSway { get; set; }

        [XmlIgnore()]
        public bool IsRetrieved => ( this.MaximumAhead.IsRetrieved.HasValue ) && ( this.MaximumAhead.IsRetrieved == true ) &&
                                   ( this.MaximumAstern.IsRetrieved.HasValue ) && ( this.MaximumAstern.IsRetrieved == true ) &&
                                   ( this.MaximumSway.IsRetrieved.HasValue ) && ( this.MaximumSway.IsRetrieved == true );

        [XmlIgnore()]
        public bool IsInRange => this.MaximumAhead.IsInRange &&
                                 this.MaximumAstern.IsInRange &&
                                 this.MaximumSway.IsInRange;

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////

        public override bool AssignFromPG( IParameterGroup parameterGroup )
        {
            if ( parameterGroup is HamJet.Protocols.AVX3Protocol.JetThrustEnvelope jetThrustEnvelope )
            {
                this.PropulsionLineLocation = jetThrustEnvelope.Location;
                this.MaximumAhead.AssignRetrievedValue( jetThrustEnvelope.AheadMax );
                this.MaximumAstern.AssignRetrievedValue( jetThrustEnvelope.AsternMax );
                this.MaximumSway.AssignRetrievedValue( jetThrustEnvelope.SwayMax );

                var node = base.Parent as DiscoveredNode;

                if ( node != null )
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
