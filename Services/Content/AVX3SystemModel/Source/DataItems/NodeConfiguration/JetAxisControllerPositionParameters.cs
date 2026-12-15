using System;
using System.Xml.Serialization;

using HamJet.Types.HJTypes;

using HamJet.Protocols.BaseProtocol;
using HamJet.Protocols.ISO11783Protocol;

using HamJet.Models.Support;

namespace HamJet.Models.SystemModels.AVX3
{
    public class JetAxisControllerPositionParameters : PGNBasedDataItem
    {
        private const byte _DefaultN = 0;
        private const Gain.Values _DefaultKp = Gain.Values.Error;
        private const Gain.Values _DefaultKd = Gain.Values.Error;
        private const Current.Values _DefaultIMax = Current.Values.Error;
        private const Current.Values _DefaultIThreshold = Current.Values.Error;
        private const PercentageLowShort.Values _DefaultErrorThreshold = PercentageLowShort.Values.Error;
        private const PercentageShort.Values _DefaultOpenLoopCurrent = PercentageShort.Values.Error;
        private const TimeInterval.Values _DefaultOpenLoopPulseTime = TimeInterval.Values.Error;
        private const Current.Values _DefaultISlewLimit = Current.Values.Error;

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public JetAxisControllerPositionParameters()
            : base()
        {
            this.InitialiseProperties( JetAxis.Steering );
        }

        public JetAxisControllerPositionParameters( DiscoveredNode parent, uint PGN, JetAxis axis )
            : base( parent, PGN )
        {
            this.InitialiseProperties( axis );
        }

        private void InitialiseProperties( JetAxis axis )
        {
            this.Axis = new EnumDataValue<JetAxis>( axis );
            this.N = new NumericDataValue<ValidatedUInt8, ValidatedUInt8.Values>( (double) _DefaultN );
            this.Kp = new NumericDataValue<Gain, Gain.Values>( _DefaultKp );
            this.Kd = new NumericDataValue<Gain, Gain.Values>( _DefaultKd );
            this.IMax = new NumericDataValue<Current, Current.Values>( _DefaultIMax );
            this.IThreshold = new NumericDataValue<Current, Current.Values>( _DefaultIThreshold );
            this.ErrorThreshold = new NumericDataValue<PercentageLowShort, PercentageLowShort.Values>( _DefaultErrorThreshold );
            this.OpenLoopCurrent = new NumericDataValue<PercentageShort, PercentageShort.Values>( _DefaultOpenLoopCurrent );
            this.OpenLoopPulseTime = new NumericDataValue<TimeInterval, TimeInterval.Values>( _DefaultOpenLoopPulseTime );
            this.ISlewLimit = new NumericDataValue<Current, Current.Values>( _DefaultISlewLimit );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "Surface" )]
        public EnumDataValue<JetAxis> Axis { get; set; }

        [XmlElement( "N" )]
        public NumericDataValue<ValidatedUInt8, ValidatedUInt8.Values> N { get; set; }

        [XmlElement( "Kp" )]
        public NumericDataValue<Gain, Gain.Values> Kp { get; set; }

        [XmlElement( "Kd" )]
        public NumericDataValue<Gain, Gain.Values> Kd { get; set; }

        [XmlElement( "IMax" )]
        public NumericDataValue<Current, Current.Values> IMax { get; set; }

        [XmlElement( "IThreshold" )]
        public NumericDataValue<Current, Current.Values> IThreshold { get; set; }

        [XmlElement( "ErrorThreshold" )]
        public NumericDataValue<PercentageLowShort, PercentageLowShort.Values> ErrorThreshold { get; set; }

        [XmlElement( "OpenLoopCurrent" )]
        public NumericDataValue<PercentageShort, PercentageShort.Values> OpenLoopCurrent { get; set; }

        [XmlElement( "OpenLoopPulseTime" )]
        public NumericDataValue<TimeInterval, TimeInterval.Values> OpenLoopPulseTime { get; set; }

        [XmlElement( "ISlewLimit" )]
        public NumericDataValue<Current, Current.Values> ISlewLimit { get; set; }


        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////

        // Called from NetworkOperationService when JetAxisControllerPositionParameters PG arrives tagged with this object
        //
        public override bool AssignFromPG( IParameterGroup parameterGroup )
        {
            var axisMeasurements = parameterGroup as HamJet.Protocols.AVX3Protocol.JetAxisControllerPositionParameters;

            if ( axisMeasurements != null )
            {
                this.Axis.AssignRetrievedValue( axisMeasurements.Axis );
                this.N.AssignRetrievedValue( axisMeasurements.N );
                this.Kp.AssignRetrievedValue( axisMeasurements.Kp );
                this.Kd.AssignRetrievedValue( axisMeasurements.Kd );
                this.IMax.AssignRetrievedValue( axisMeasurements.IMax );
                this.IThreshold.AssignRetrievedValue( axisMeasurements.IThreshold );
                this.ErrorThreshold.AssignRetrievedValue( axisMeasurements.ErrorThreshold );
                this.OpenLoopCurrent.AssignRetrievedValue( axisMeasurements.OpenLoopCurrent );
                this.OpenLoopPulseTime.AssignRetrievedValue( axisMeasurements.OpenLoopPulseTime );
                this.ISlewLimit.AssignRetrievedValue(axisMeasurements.ISlewLimit);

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

