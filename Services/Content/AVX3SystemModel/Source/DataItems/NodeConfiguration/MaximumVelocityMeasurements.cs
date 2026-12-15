using System;
using System.Xml.Serialization;

using HamJet.Types.HJTypes;
using HamJet.Protocols.BaseProtocol;
using HamJet.Models.Support;

namespace HamJet.Models.SystemModels.AVX3
{
    public class MaximumVelocityMeasurements : PGNBasedDataItem
    {
        private const Velocity.Values _DefaultSwayVelocity = Velocity.Values.Error;
        private const AngularVelocity.Values _DefaultYawVelocity = AngularVelocity.Values.Error;

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public MaximumVelocityMeasurements()
            : base()
        {
            this.InitialiseProperties();
        }

        public MaximumVelocityMeasurements( DiscoveredNode parent, uint PGN )
            : base( parent, PGN )
        {
            this.InitialiseProperties();
        }

        private void InitialiseProperties()
        {
            this.MaximumSwayVelocity = new NumericDataValue<Velocity, Velocity.Values>( _DefaultSwayVelocity );
            this.MaximumYawVelocity = new NumericDataValue<AngularVelocity, AngularVelocity.Values>( _DefaultYawVelocity );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "MaximumSwayVelocity" )]
        public NumericDataValue<Velocity, Velocity.Values> MaximumSwayVelocity { get; set; }

        [XmlElement( "MaximumYawVelocity" )]
        public NumericDataValue<AngularVelocity, AngularVelocity.Values> MaximumYawVelocity { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////

        // Called from NetworkOperationService when MaximumVelocityMeasurements PG arrives tagged with this object
        //
        public override bool AssignFromPG( IParameterGroup parameterGroup )
        {
            var maximumVelocities = parameterGroup as HamJet.Protocols.AVX3Protocol.MaximumVelocityMeasurements;

            if ( maximumVelocities != null )
            {
                this.MaximumSwayVelocity.AssignRetrievedValue( maximumVelocities.MaximumSwayVelocity );
                this.MaximumYawVelocity.AssignRetrievedValue( maximumVelocities.MaximumYawVelocity );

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
