using HamJet.Protocols.BaseProtocol;
using System;
using System.Xml.Serialization;
using HamJet.Types.HJTypes;
using HamJet.Models.Support;
using HamJet.Protocols.AVX3Protocol;

namespace HamJet.Models.SystemModels.AVX3
{
    public class ThrottleControllerMeasurements : PGNBasedDataItem
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////

        public ThrottleControllerMeasurements() : base()
        {
            this.InitialiseProperties();
        }

        public ThrottleControllerMeasurements( DiscoveredNode parent, uint PGN ) : base( parent, PGN )
        {
            this.InitialiseProperties();
        }

        private void InitialiseProperties()
        {
            this.MaximumTotalContribution = new NumericDataValue<RPM, RPM.Values>( RPM.Values.NotFitted );
            this.ProportionalGain = new NumericDataValue<GainLow, GainLow.Values>( GainLow.Values.NotFitted );
            this.IntegralGain = new NumericDataValue<GainLow, GainLow.Values>( GainLow.Values.NotFitted );
            this.AntiWindupFactor = new NumericDataValue<Gain, Gain.Values>( Gain.Values.NotFitted );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "MaximumTotalContribution" )]
        public NumericDataValue<RPM, RPM.Values> MaximumTotalContribution { get; set; }


        [XmlElement( "ProportionalGain" )]
        public NumericDataValue<GainLow, GainLow.Values> ProportionalGain { get; set; }

        [XmlElement( "IntegralGain" )]
        public NumericDataValue<GainLow, GainLow.Values> IntegralGain { get; set; }


        [XmlElement( "AntiWindupFactor" )]
        public NumericDataValue<Gain, Gain.Values> AntiWindupFactor { get; set; }


        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////

        public override bool AssignFromPG( IParameterGroup parameterGroup )
        {
            if ( parameterGroup is EngineSetupThrottleControllerCoefficients coefficients )
            {
                this.MaximumTotalContribution.AssignRetrievedValue( coefficients.MaximumTotalContribution );
                this.ProportionalGain.AssignRetrievedValue( coefficients.ProportionalGain );
                this.IntegralGain.AssignRetrievedValue( coefficients.IntegralGain );
                this.AntiWindupFactor.AssignRetrievedValue( coefficients.AntiWindup );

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
