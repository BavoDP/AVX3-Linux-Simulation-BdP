using System;
using System.Xml.Serialization;

using HamJet.Types.HJTypes;

using HamJet.Protocols.BaseProtocol;
using HamJet.Protocols.ISO11783Protocol;

using HamJet.Models.Support;

namespace HamJet.Models.SystemModels.AVX3
{
    public class AxisMeasurements : PGNBasedDataItem
    {
        private const Ratio.Values _DefaultLimit = Ratio.Values.Error;
        private const Ratio.Values _DefaultMidpoint = Ratio.Values.Error;

        private const Current.Values _DefaultIDeadband = Current.Values.Error;

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public AxisMeasurements()
            : base()
        {
            this.InitialiseProperties( JetAxis.Steering );
        }

        public AxisMeasurements( DiscoveredNode parent, uint PGN, JetAxis controlSurface )
            : base( parent, PGN )
        {
            this.InitialiseProperties( controlSurface );
        }

        private void InitialiseProperties( JetAxis controlSurface )
        {
            this.Axis = new EnumDataValue<JetAxis>( controlSurface );
            this.PlusIDeadband = new NumericDataValue<Current, Current.Values>( _DefaultIDeadband );
            this.MinusIDeadband = new NumericDataValue<Current, Current.Values>( _DefaultIDeadband );
            this.Low = new NumericDataValue<Ratio, Ratio.Values>( _DefaultLimit );
            this.Mid = new NumericDataValue<Ratio, Ratio.Values>( _DefaultMidpoint );
            this.High = new NumericDataValue<Ratio, Ratio.Values>( _DefaultLimit );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "Surface" )]
        public EnumDataValue<JetAxis> Axis { get; set; }

        [XmlElement( "PlusIDeadband" )]
        public NumericDataValue<Current, Current.Values> PlusIDeadband { get; set; }

        [XmlElement( "MinusIDeadband" )]
        public NumericDataValue<Current, Current.Values> MinusIDeadband { get; set; }

        [XmlElement( "Low" )]
        public NumericDataValue<Ratio, Ratio.Values> Low { get; set; }

        [XmlElement( "Mid" )]
        public NumericDataValue<Ratio, Ratio.Values> Mid { get; set; }

        [XmlElement( "High" )]
        public NumericDataValue<Ratio, Ratio.Values> High { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////

        // Called from NetworkOperationService when AxisMeasurements PG arrives tagged with this object
        //
        public override bool AssignFromPG( IParameterGroup parameterGroup )
        {
            var axisMeasurements = parameterGroup as HamJet.Protocols.AVX3Protocol.JetSetupAxisMeasurements;

            if ( axisMeasurements != null )
            {
                this.Axis.AssignRetrievedValue( axisMeasurements.Axis );
                this.PlusIDeadband.AssignRetrievedValue( axisMeasurements.PlusIdeadband );
                this.MinusIDeadband.AssignRetrievedValue( axisMeasurements.MinusIdeadband );
                this.Low.AssignRetrievedValue( axisMeasurements.LowPoint );
                this.Mid.AssignRetrievedValue( axisMeasurements.Centre );
                this.High.AssignRetrievedValue( axisMeasurements.HighPoint );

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
