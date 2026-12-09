using System;
using System.Xml.Serialization;

using HamJet.Types.HJTypes;

using HamJet.Protocols.BaseProtocol;
using HamJet.Protocols.ISO11783Protocol;

using HamJet.Models.Support;

namespace HamJet.Models.SystemModels.AVX3
{
    public class PropulsionLineAxisMeasurements : PGNBasedDataItem
    {
        private const PercentageUnipolar.Values _DefaultLinearMidPoint = PercentageUnipolar.Values.Error;

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public PropulsionLineAxisMeasurements()
            : base()
        {
            this.InitialiseProperties( JetAxis.Steering );
        }

        public PropulsionLineAxisMeasurements( DiscoveredNode parent, uint PGN, JetAxis axis )
            : base( parent, PGN )
        {
            this.InitialiseProperties( axis );
        }

        private void InitialiseProperties( JetAxis controlSurface )
        {
            this.Axis = new EnumDataValue<JetAxis>( controlSurface );
            this.LinearMid = new NumericDataValue<PercentageUnipolar, PercentageUnipolar.Values>( _DefaultLinearMidPoint );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "Axis" )]
        public EnumDataValue<JetAxis> Axis { get; set; }

        [XmlElement( "Mid" )]
        public NumericDataValue<PercentageUnipolar, PercentageUnipolar.Values> LinearMid { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////

        public override bool AssignFromPG( IParameterGroup parameterGroup )
        {
            if ( parameterGroup is HamJet.Protocols.AVX3Protocol.PropulsionLineSetupAxisMeasurements measurements )
            {
                this.Axis.AssignRetrievedValue( measurements.Axis );
                this.LinearMid.AssignRetrievedValue( measurements.Mid );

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
