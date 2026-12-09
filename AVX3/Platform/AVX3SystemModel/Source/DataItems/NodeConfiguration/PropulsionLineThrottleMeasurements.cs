using System;
using System.Xml.Serialization;

using HamJet.Types.HJTypes;

using HamJet.Protocols.BaseProtocol;
using HamJet.Protocols.ISO11783Protocol;

using HamJet.Models.Support;

namespace HamJet.Models.SystemModels.AVX3
{
    public class PropulsionLineThrottleMeasurements : PGNBasedDataItem
    {
        private const PercentageUnipolar.Values _DefaultRemoteDriveIdleThrottleJack = PercentageUnipolar.Values.Error;

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public PropulsionLineThrottleMeasurements() : base()
        {
            this.InitialiseProperties();
        }

        public PropulsionLineThrottleMeasurements( DiscoveredNode parent, uint PGN ) : base( parent, PGN )
        {
            this.InitialiseProperties();
        }


        private void InitialiseProperties()
        {
            this.RemoteDriveIdleThrottleJack = new NumericDataValue<PercentageUnipolar, PercentageUnipolar.Values>( _DefaultRemoteDriveIdleThrottleJack );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////

        [XmlElement( "RemoteDriveIdleThrottleJack" )]
        public NumericDataValue<PercentageUnipolar, PercentageUnipolar.Values> RemoteDriveIdleThrottleJack { get; set; }

        [XmlIgnore()]
        public bool IsRetrieved => ( this.RemoteDriveIdleThrottleJack.IsRetrieved == true );

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////

        public override bool AssignFromPG( IParameterGroup parameterGroup )
        {
            if ( parameterGroup is HamJet.Protocols.AVX3Protocol.PropulsionLineThrottleMeasurements throttleMeasurements )
            {
                this.RemoteDriveIdleThrottleJack.AssignRetrievedValue( throttleMeasurements.RemoteDriveIdleThrottleJack );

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
