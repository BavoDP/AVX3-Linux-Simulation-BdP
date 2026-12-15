using System;
using System.Xml.Serialization;

using HamJet.Types.HJTypes;
using HamJet.Services.Models.Support;

namespace HamJet.Services.Models.Support.Vessels.AVXControl
{
    public class JetAxisPositionControlParameters
    {
        private const Gain.Values _DefaultKp = Gain.Values.Error;
        private const Gain.Values _DefaultKd = Gain.Values.Error;
        private const ValidatedUInt8.Values _DefaultN = ValidatedUInt8.Values.Error;
        private const Current.Values _DefaultIMax = Current.Values.Error;
        private const Current.Values _DefaultIThreshold = Current.Values.Error;
        private const PercentageLowShort.Values _DefaultErrorThreshold = PercentageLowShort.Values.Error;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public JetAxisPositionControlParameters()
        {
            this.Kp = new NumericNodeDataValue< Gain, Gain.Values>( _DefaultKp );
            this.Kd = new NumericNodeDataValue<Gain, Gain.Values>( _DefaultKd );
            this.N = new NumericNodeDataValue<ValidatedUInt8, ValidatedUInt8.Values>( _DefaultN );
            this.IMax = new NumericNodeDataValue<Current, Current.Values>( _DefaultIMax );
            this.IThreshold = new NumericNodeDataValue<Current, Current.Values>( _DefaultIThreshold );
            this.ErrorThreshold = new NumericNodeDataValue<PercentageLowShort, PercentageLowShort.Values>( _DefaultErrorThreshold );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "Kp" )]
        public NumericNodeDataValue<Gain, Gain.Values> Kp { get; set; }

        [XmlElement( "Kd" )]
        public NumericNodeDataValue<Gain, Gain.Values> Kd { get; set; }

        [XmlElement( "N" )]
        public NumericNodeDataValue<ValidatedUInt8, ValidatedUInt8.Values> N { get; set; }

        [XmlElement( "IMax" )]
        public NumericNodeDataValue<Current, Current.Values> IMax { get; set; }

        [XmlElement( "IThreshold" )]
        public NumericNodeDataValue<Current, Current.Values> IThreshold { get; set; }

        [XmlElement("ErrorThreshold")]
        public NumericNodeDataValue<PercentageLowShort, PercentageLowShort.Values> ErrorThreshold { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void UpdateDefaultedParameters()
        {
            if ( this.Kp.IsBaseTypeDefault )
            {
                this.Kp.AssignDefaultValue( _DefaultKp );
            }

            if ( this.Kd.IsBaseTypeDefault )
            {
                this.Kd.AssignDefaultValue( _DefaultKd );
            }

            if ( this.N.IsBaseTypeDefault )
            {
                this.N.AssignDefaultValue( _DefaultN );
            }

            if ( this.IMax.IsBaseTypeDefault )
            {
                this.IMax.AssignDefaultValue( _DefaultIMax );
            }

            if ( this.IThreshold.IsBaseTypeDefault )
            {
                this.IThreshold.AssignDefaultValue( _DefaultIThreshold );
            }

            if ( this.ErrorThreshold.IsBaseTypeDefault )
            {
                this.ErrorThreshold.AssignDefaultValue( _DefaultErrorThreshold );
            }
        }
    }
}
