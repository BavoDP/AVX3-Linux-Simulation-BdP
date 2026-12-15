using System;
using System.Xml.Serialization;

using HamJet.Types.HJTypes;
using HamJet.Models.Support;

namespace HamJet.Models.Support.Vessels.AVXControl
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
            this.Kp = new NumericDataValue< Gain, Gain.Values>( _DefaultKp );
            this.Kd = new NumericDataValue<Gain, Gain.Values>( _DefaultKd );
            this.N = new NumericDataValue<ValidatedUInt8, ValidatedUInt8.Values>( _DefaultN );
            this.IMax = new NumericDataValue<Current, Current.Values>( _DefaultIMax );
            this.IThreshold = new NumericDataValue<Current, Current.Values>( _DefaultIThreshold );
            this.ErrorThreshold = new NumericDataValue<PercentageLowShort, PercentageLowShort.Values>( _DefaultErrorThreshold );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "Kp" )]
        public NumericDataValue<Gain, Gain.Values> Kp { get; set; }

        [XmlElement( "Kd" )]
        public NumericDataValue<Gain, Gain.Values> Kd { get; set; }

        [XmlElement( "N" )]
        public NumericDataValue<ValidatedUInt8, ValidatedUInt8.Values> N { get; set; }

        [XmlElement( "IMax" )]
        public NumericDataValue<Current, Current.Values> IMax { get; set; }

        [XmlElement( "IThreshold" )]
        public NumericDataValue<Current, Current.Values> IThreshold { get; set; }

        [XmlElement("ErrorThreshold")]
        public NumericDataValue<PercentageLowShort, PercentageLowShort.Values> ErrorThreshold { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void UpdateDefaultedParameters()
        {
            if ( this.Kp.IsNumericTypeDefault )
            {
                this.Kp.AssignDefaultValue( _DefaultKp );
            }

            if ( this.Kd.IsNumericTypeDefault )
            {
                this.Kd.AssignDefaultValue( _DefaultKd );
            }

            if ( this.N.IsNumericTypeDefault )
            {
                this.N.AssignDefaultValue( _DefaultN );
            }

            if ( this.IMax.IsNumericTypeDefault )
            {
                this.IMax.AssignDefaultValue( _DefaultIMax );
            }

            if ( this.IThreshold.IsNumericTypeDefault )
            {
                this.IThreshold.AssignDefaultValue( _DefaultIThreshold );
            }

            if ( this.ErrorThreshold.IsNumericTypeDefault )
            {
                this.ErrorThreshold.AssignDefaultValue( _DefaultErrorThreshold );
            }
        }
    }
}
