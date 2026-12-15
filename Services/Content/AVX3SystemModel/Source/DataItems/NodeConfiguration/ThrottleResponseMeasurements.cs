using System;
using System.Xml.Serialization;

using HamJet.Types.HJTypes;

using HamJet.Protocols.BaseProtocol;
using HamJet.Protocols.ISO11783Protocol;

using HamJet.Models.Support;

namespace HamJet.Models.SystemModels.AVX3
{
    public class ThrottleResponseMeasurements : PGNBasedDataItem
    {
        // The AVX system requires the Throttle Response curve to have exactly 11 points
        public const int CalibrationPointCount = 11;

        private const RPM.Values _DefaultJetShaftSpeed= RPM.Values.Error;
        private const PercentageUnipolar.Values _DefaultThrottleOutput = PercentageUnipolar.Values.Error;

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////

        public ThrottleResponseMeasurements() : base()
        {
            this.InitialiseProperties( ThrottleSurface.Primary );
        }

        public ThrottleResponseMeasurements( DiscoveredNode parent, uint PGN, ThrottleSurface throttleSurface ) : base( parent, PGN )
        {
            this.InitialiseProperties( throttleSurface );
        }

        private void InitialiseProperties( ThrottleSurface throttleSurface )
        {
            this.Surface = new EnumDataValue<ThrottleSurface>( throttleSurface );
            this.JetShaftSpeed = new NumericDataValue<RPM, RPM.Values>[CalibrationPointCount];
            this.ThrottleOutput = new NumericDataValue<PercentageUnipolar, PercentageUnipolar.Values>[CalibrationPointCount];

            // Set defaults
            for (int i = 0; i < CalibrationPointCount; i++ )
            {
                this.JetShaftSpeed[i] = new NumericDataValue<RPM, RPM.Values>( _DefaultJetShaftSpeed );
                this.ThrottleOutput[i] = new NumericDataValue<PercentageUnipolar, PercentageUnipolar.Values>( _DefaultThrottleOutput );
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////

        [XmlElement( "Surface" )]
        public EnumDataValue<ThrottleSurface> Surface { get; set; }


        [XmlElement( "ThrottleOutputValues" )]
        public NumericDataValue<PercentageUnipolar, PercentageUnipolar.Values>[] ThrottleOutput { get; set; }


        [XmlElement( "JetShaftSpeedValues" )]
        public NumericDataValue<RPM, RPM.Values>[] JetShaftSpeed { get; set; }



        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////

        public override bool AssignFromPG( IParameterGroup parameterGroup )
        {
            var throttleResponseMeasurements = parameterGroup as HamJet.Protocols.AVX3Protocol.EngineSetupThrottleResponseMeasurements;

            if ( throttleResponseMeasurements != null )
            {
                this.Surface.AssignRetrievedValue( throttleResponseMeasurements.Surface );

                for (int i = 0; i < CalibrationPointCount; i++ )
                {
                    this.JetShaftSpeed[i].AssignRetrievedValue( throttleResponseMeasurements.JetShaftSpeed[i] );
                    this.ThrottleOutput[i].AssignRetrievedValue( throttleResponseMeasurements.ThrottleOutput[i] );
                }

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
