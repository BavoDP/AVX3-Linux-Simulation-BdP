using System;
using System.Xml.Serialization;

using HamJet.Types.HJTypes;

namespace HamJet.Services.Models.Support.Vessels.AVXControl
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
            this.Kp = new NumericNodeDataValue<ValidatedUInt16, ValidatedUInt16.Values>( _DefaultKp );
            this.Ki = new NumericNodeDataValue<ValidatedUInt16, ValidatedUInt16.Values>( _DefaultKi );
            this.PWMFrequency = new NumericNodeDataValue<Frequency, Frequency.Values>( _DefaultPWMFrequency );
            this.DitherFrequency = new NumericNodeDataValue<Frequency, Frequency.Values>( _DefaultDitherFrequency );
            this.DitherAmplitude = new NumericNodeDataValue<Current, Current.Values>( _DefaultDitherAmplitude );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "Kp" )]
        public NumericNodeDataValue<ValidatedUInt16, ValidatedUInt16.Values> Kp { get; set; }

        [XmlElement( "Ki" )]
        public NumericNodeDataValue<ValidatedUInt16, ValidatedUInt16.Values> Ki { get; set; }

        [XmlElement( "PWMFrequency" )]
        public NumericNodeDataValue<Frequency, Frequency.Values> PWMFrequency { get; set; }

        [XmlElement( "DitherFrequency" )]
        public NumericNodeDataValue<Frequency, Frequency.Values> DitherFrequency { get; set; }

        [XmlElement( "DitherAmplitude" )]
        public NumericNodeDataValue<Current, Current.Values> DitherAmplitude { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void UpdateDefaultedParameters()
        {
            if ( this.Kp.IsBaseTypeDefault )
            {
                this.Kp.AssignDefaultValue( _DefaultKp );
            }

            if ( this.Ki.IsBaseTypeDefault )
            {
                this.Ki.AssignDefaultValue( _DefaultKi );
            }

            if ( this.PWMFrequency.IsBaseTypeDefault )
            {
                this.PWMFrequency.AssignDefaultValue( _DefaultPWMFrequency );
            }

            if ( this.DitherFrequency.IsBaseTypeDefault )
            {
                this.DitherFrequency.AssignDefaultValue( _DefaultDitherFrequency );
            }

            if ( this.DitherAmplitude.IsBaseTypeDefault )
            {
                this.DitherAmplitude.AssignDefaultValue( _DefaultDitherAmplitude );
            }
        }
    }
}
