using System;
using System.Xml.Serialization;
using System.Collections.Generic;

using HamJet.Types.HJTypes;
using HamJet.Models.Support;
// PENDING CAP - Delete file, these are now PG parameters
namespace HamJet.Models.SystemModels.AVX3
{
    public class JetAxisCurrentControlParameters
    {
        private const ValidatedUInt16.Values _DefaultKp = ValidatedUInt16.Values.NotFitted;
        private const ValidatedUInt16.Values _DefaultKi = ValidatedUInt16.Values.NotFitted;
        private const Frequency.Values _DefaultPWMFrequency = Frequency.Values.NotFitted;
        private const Frequency.Values _DefaultDitherFrequency = Frequency.Values.NotFitted;
        private const Current.Values _DefaultDitherAmplitude = Current.Values.NotFitted;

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

        public List<SystemParameterPair> PairWith( JetAxisCurrentControlParameters parameters, string axis )
        {
            var parameterPairs = new List<SystemParameterPair>();

            parameterPairs.Add( new SystemParameterPair( "Kp", this.Kp, parameters.Kp, $"{axis} Current Control" ) );
            parameterPairs.Add( new SystemParameterPair( "Ki", this.Ki, parameters.Ki ) );
            parameterPairs.Add( new SystemParameterPair( "PWMFrequency", this.PWMFrequency, parameters.PWMFrequency ) );
            parameterPairs.Add( new SystemParameterPair( "DitherFrequency", this.DitherFrequency, parameters.DitherFrequency ) );
            parameterPairs.Add( new SystemParameterPair( "DitherAmplitude", this.DitherAmplitude, parameters.DitherAmplitude ) );

            return parameterPairs;
        }
    }
}
