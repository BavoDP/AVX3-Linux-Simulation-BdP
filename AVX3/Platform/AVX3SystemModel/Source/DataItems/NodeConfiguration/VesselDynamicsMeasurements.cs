using HamJet.Protocols.BaseProtocol;
using System;
using System.Xml.Serialization;
using HamJet.Types.HJTypes;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using HamJet.Models.Support;

namespace HamJet.Models.SystemModels.AVX3
{
    public class VesselDynamicsMeasurements : PGNBasedDataItem
    {
        private const GainSuperHighLong.Values _DefaultAxisGain = GainSuperHighLong.Values.Error;

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////

        public VesselDynamicsMeasurements() : base()
        {
            this.InitialiseProperties( VesselAxis.Surge, false );
        }

        public VesselDynamicsMeasurements( DiscoveredNode parent, uint PGN, VesselAxis axis ) : base( parent, PGN )
        {
            this.InitialiseProperties( axis, false );
        }

        public VesselDynamicsMeasurements( DiscoveredNode parent, uint PGN, VesselAxis axis, bool valuesArePermanent ) : base( parent, PGN )
        {
            this.InitialiseProperties( axis, valuesArePermanent );
        }

        private void InitialiseProperties( VesselAxis axis, bool valuesArePermanent )
        {
            this.Axis = new EnumDataValue<VesselAxis>( axis );
            this.ValuesArePermanent = false;
            this.PositionProportionalGain = new NumericDataValue<GainSuperHighLong, GainSuperHighLong.Values>( _DefaultAxisGain );
            this.RateProportionalGain = new NumericDataValue<GainSuperHighLong, GainSuperHighLong.Values>( _DefaultAxisGain );
            this.RateIntegralGain = new NumericDataValue<GainSuperHighLong, GainSuperHighLong.Values>( _DefaultAxisGain );
            this.RateAntiWindupFactor = new NumericDataValue<GainSuperHighLong, GainSuperHighLong.Values>( _DefaultAxisGain );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////

        [XmlElement( "Axis" )]
        public EnumDataValue<VesselAxis> Axis { get; set; }


        [XmlElement( "ValuesArePermanent" )]
        public bool ValuesArePermanent { get; set; }


        [XmlElement( "PositionProportionalGain" )]
        public NumericDataValue<GainSuperHighLong, GainSuperHighLong.Values> PositionProportionalGain { get; set; }


        [XmlElement( "RateProportionalGain" )]
        public NumericDataValue<GainSuperHighLong, GainSuperHighLong.Values> RateProportionalGain { get; set; }


        [XmlElement( "RateIntegralGain" )]
        public NumericDataValue<GainSuperHighLong, GainSuperHighLong.Values> RateIntegralGain { get; set; }


        [XmlElement( "RateAntiWindupFactor" )]
        public NumericDataValue<GainSuperHighLong, GainSuperHighLong.Values> RateAntiWindupFactor { get; set; }


        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////

        public override bool AssignFromPG( IParameterGroup parameterGroup )
        {

            var coefficientsMeasurements = parameterGroup as HamJet.Protocols.AVX3Protocol.AxisControllerCoefficients;

            if ( coefficientsMeasurements != null )
            {
                this.Axis.AssignRetrievedValue( coefficientsMeasurements.Axis );
                this.ValuesArePermanent = coefficientsMeasurements.ValuesArePermanent;
                this.PositionProportionalGain.AssignRetrievedValue( coefficientsMeasurements.PositionProportionalGain );
                // This class is slated for removal: there is no need to add support for the Extended Rate Gains.
                // We retain support for the DEPRECATED gains in the mean-time, to leave things as they are.
                // PENDING: 
                this.RateProportionalGain.AssignRetrievedValue( coefficientsMeasurements.DEPRECATEDRateProportionalGain );
                this.RateIntegralGain.AssignRetrievedValue( coefficientsMeasurements.DEPRECATEDRateIntegralGain );
                this.RateAntiWindupFactor.AssignRetrievedValue( coefficientsMeasurements.RateAntiWindupFactor );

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
