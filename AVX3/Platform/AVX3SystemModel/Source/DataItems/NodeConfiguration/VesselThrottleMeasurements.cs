using System;
using System.Xml.Serialization;

using HamJet.Types.HJTypes;

using HamJet.Protocols.BaseProtocol;
using HamJet.Protocols.ISO11783Protocol;

using HamJet.Models.Support;

namespace HamJet.Models.SystemModels.AVX3
{
    public class VesselThrottleMeasurements : PGNBasedDataItem
    {
        private const PercentageShort.Values _DefaultAdvancedControlsIdleJack = PercentageShort.Values.Error;

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public VesselThrottleMeasurements() : base()
        {
            this.InitialiseProperties();
        }

        public VesselThrottleMeasurements( DiscoveredNode parent, uint PGN ) : base( parent, PGN )
        {
            this.InitialiseProperties();
        }


        private void InitialiseProperties()
        {
            this.AdvancedControlsIdleThrottleJack = new NumericDataValue<PercentageShort, PercentageShort.Values>( _DefaultAdvancedControlsIdleJack );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////

        [XmlElement( "AdvancedControlsIdleJack" )]
        public NumericDataValue<PercentageShort, PercentageShort.Values> AdvancedControlsIdleThrottleJack { get; set; }

        [XmlIgnore()]
        public bool IsRetrieved => ( this.AdvancedControlsIdleThrottleJack.IsRetrieved == true );

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////

        public override bool AssignFromPG( IParameterGroup parameterGroup )
        {
            if ( parameterGroup is HamJet.Protocols.AVX3Protocol.VesselThrottleMeasurements throttleMeasurements )
            {
                this.AdvancedControlsIdleThrottleJack.AssignRetrievedValue( throttleMeasurements.AdvancedControlsIdleThrottleJack );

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
