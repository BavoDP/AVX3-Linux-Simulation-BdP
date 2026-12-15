using System;
using System.Xml.Serialization;

using HamJet.Types.HJTypes;

namespace HamJet.Models.Support.Vessels.AVXControl
{
    public class JetAxisCurrentControlParameters
    {
        private const ValidatedUInt16.Values _DefaultKp = ValidatedUInt16.Values.Error;
        private const ValidatedUInt16.Values _DefaultKi = ValidatedUInt16.Values.Error;
        private const Frequency.Values _DefaultPWMFrequency = Frequency.Values.Error;
        private const Frequency.Values _DefaultDitherFrequency = Frequency.Values.Error;
        private const Current.Values _DefaultDitherAmplitude = Current.Values.Error;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public JetAxisCurrentControlParameters()
        {
            this.Kp = new NumericDataValue<ValidatedUInt16, ValidatedUInt16.Values>( _DefaultKp );
            this.Ki = new NumericDataValue<ValidatedUInt16, ValidatedUInt16.Values>( _DefaultKi );
            this.PWMFrequency = new NumericDataValue<Frequency, Frequency.Values>( _DefaultPWMFrequency );
            this.DitherFrequency = new NumericDataValue<Frequency, Frequency.Values>( _DefaultDitherFrequency );
            this.DitherAmplitude = new NumericDataValue<Current, Current.Values>( _DefaultDitherAmplitude );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "Kp" )]
        public NumericDataValue<ValidatedUInt16, ValidatedUInt16.Values> Kp { get; set; }

        [XmlElement( "Ki" )]
        public NumericDataValue<ValidatedUInt16, ValidatedUInt16.Values> Ki { get; set; }

        [XmlElement( "PWMFrequency" )]
        public NumericDataValue<Frequency, Frequency.Values> PWMFrequency { get; set; }

        [XmlElement( "DitherFrequency" )]
        public NumericDataValue<Frequency, Frequency.Values> DitherFrequency { get; set; }

        [XmlElement( "DitherAmplitude" )]
        public NumericDataValue<Current, Current.Values> DitherAmplitude { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void UpdateDefaultedParameters()
        {
            if ( this.Kp.IsNumericTypeDefault )
            {
                this.Kp.AssignDefaultValue( _DefaultKp );
            }

            if ( this.Ki.IsNumericTypeDefault )
            {
                this.Ki.AssignDefaultValue( _DefaultKi );
            }

            if ( this.PWMFrequency.IsNumericTypeDefault )
            {
                this.PWMFrequency.AssignDefaultValue( _DefaultPWMFrequency );
            }

            if ( this.DitherFrequency.IsNumericTypeDefault )
            {
                this.DitherFrequency.AssignDefaultValue( _DefaultDitherFrequency );
            }

            if ( this.DitherAmplitude.IsNumericTypeDefault )
            {
                this.DitherAmplitude.AssignDefaultValue( _DefaultDitherAmplitude );
            }
        }
    }
}
