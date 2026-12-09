using System;
using System.Xml.Serialization;

using HamJet.Types.HJTypes;
using HamJet.Protocols.BaseProtocol;
using HamJet.Models.Support;

namespace HamJet.Models.SystemModels.AVX3
{
    public class ThreeAxisControlThrottleMeasurements : PGNBasedDataItem
    {
        private const PercentageShort.Values _DefaultMaximumThrottle = PercentageShort.Values.Error;
        private const PercentageShort.Values _DefaultMaximumAheadThrottle = PercentageShort.Values.Error;
        private const PercentageShort.Values _DefaultMaximumAsternThrottle = PercentageShort.Values.Error;
        private const PercentageShort.Values _DefaultMaximumSwayThrottle = PercentageShort.Values.Error;
        private const PercentageShort.Values _DefaultMaximumYawThrottle = PercentageShort.Values.Error;

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public ThreeAxisControlThrottleMeasurements()
            : base()
        {
            this.InitialiseProperties();
        }

        public ThreeAxisControlThrottleMeasurements( DiscoveredNode parent, uint PGN )
            : base( parent, PGN )
        {
            this.InitialiseProperties();
        }

        private void InitialiseProperties()
        {
            this.MaximumThrottle = new NumericDataValue<PercentageShort, PercentageShort.Values>( _DefaultMaximumThrottle );
            this.MaximumAheadThrottle = new NumericDataValue<PercentageShort, PercentageShort.Values>( _DefaultMaximumAheadThrottle );
            this.MaximumAsternThrottle = new NumericDataValue<PercentageShort, PercentageShort.Values>( _DefaultMaximumAsternThrottle );
            this.MaximumSwayThrottleWithoutBowThruster = new NumericDataValue<PercentageShort, PercentageShort.Values>( _DefaultMaximumSwayThrottle );
            this.MaximumSwayThrottleWithBowThruster = new NumericDataValue<PercentageShort, PercentageShort.Values>( _DefaultMaximumSwayThrottle );
            this.MaximumYawThrottle = new NumericDataValue<PercentageShort, PercentageShort.Values>( _DefaultMaximumYawThrottle );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////

        [XmlElement( "MaximumThrottle" )]
        public NumericDataValue<PercentageShort, PercentageShort.Values> MaximumThrottle { get; set; }

        [XmlElement( "MaximumAheadThrottle" )]
        public NumericDataValue<PercentageShort, PercentageShort.Values> MaximumAheadThrottle { get; set; }

        [XmlElement( "MaximumAsternThrottle" )]
        public NumericDataValue<PercentageShort, PercentageShort.Values> MaximumAsternThrottle { get; set; }

        [XmlElement( "MaximumSwayThrottleWithoutBowThruster" )]
        public NumericDataValue<PercentageShort, PercentageShort.Values> MaximumSwayThrottleWithoutBowThruster { get; set; }

        [XmlElement( "MaximumSwayThrottleWithBowThruster" )]
        public NumericDataValue<PercentageShort, PercentageShort.Values> MaximumSwayThrottleWithBowThruster { get; set; }

        [XmlElement( "MaximumYawThrottle" )]
        public NumericDataValue<PercentageShort, PercentageShort.Values> MaximumYawThrottle { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////

        // Called from NetworkOperationService when ThreeAxisControlThrottleMeasurements PG arrives tagged with this object
        //
        public override bool AssignFromPG( IParameterGroup parameterGroup )
        {
            // PENDING: BT: Looks like this is not used. We always use this PG for complex request and command.
            if ( parameterGroup is HamJet.Protocols.AVX3Protocol.ThreeAxisControlThrottleMeasurements throttleMeasurements )
            {
                this.MaximumThrottle.AssignRetrievedValue( throttleMeasurements.MaximumThrottle );
                this.MaximumAheadThrottle.AssignRetrievedValue( throttleMeasurements.MaximumAheadThrottle );
                this.MaximumAsternThrottle.AssignRetrievedValue( throttleMeasurements.MaximumAsternThrottle );
                this.MaximumSwayThrottleWithoutBowThruster.AssignRetrievedValue( throttleMeasurements.MaximumSwayThrottle );
                this.MaximumSwayThrottleWithBowThruster.AssignRetrievedValue( throttleMeasurements.MaximumSwayThrottleWithBowThruster );
                this.MaximumYawThrottle.AssignRetrievedValue( throttleMeasurements.MaximumYawThrottle );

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
