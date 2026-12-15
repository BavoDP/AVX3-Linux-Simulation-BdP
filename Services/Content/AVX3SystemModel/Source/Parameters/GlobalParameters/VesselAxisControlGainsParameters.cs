using System;
using System.Xml.Serialization;
using System.Collections.ObjectModel;

using HamJet.Types.HJTypes;
using HamJet.Models.Support;
using HamJet.Diagnostics.App;
// PENDING CAP - Delete file, these are now PG parameters
namespace HamJet.Models.SystemModels.AVX3
{
    public class VesselAxisControlGainsParameters
    {
        private const bool _Trace = true;

        // NOTE: Axis Gains other than RateKaw, RateKfftb & RateKff are set to 0 by default. This avoids having to guess values at
        // design time. The Autotune process skips waiting for the vessel to be stationary before starting an
        // Autotune procedure on any axis that has 0 gains. Once the gains for an axis have been measure the
        // procedure will wait for the vessel to be stationary on that axis before starting the Autotune procedure.
        // When the gains are 0, the expectation is that the skipper will make the vessel stationary before
        // starting the Autotune procedure.
        private static GainSuperHighLong _defaultPositionKp;
        private static GainSuperHighLong _defaultRateKp;
        private static GainSuperHighLong _defaultRateKi;
        private static GainSuperHighLong _defaultRateKaw;
        private static GainSuperHighLong _defaultRateKfftb;
        private static GainSuperHighLong _defaultRateKff;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public VesselAxisControlGainsParameters()
        {
            SetDefaultValues();
            this.PositionKp = new NumericDataValue<GainSuperHighLong, GainSuperHighLong.Values>( _defaultPositionKp );
            this.RateKp = new NumericDataValue<GainSuperHighLong, GainSuperHighLong.Values>( _defaultRateKp );
            this.RateKi = new NumericDataValue<GainSuperHighLong, GainSuperHighLong.Values>( _defaultRateKi );
            this.RateKaw = new NumericDataValue<GainSuperHighLong, GainSuperHighLong.Values>( _defaultRateKaw );
            this.RateKfftb = new NumericDataValue<GainSuperHighLong, GainSuperHighLong.Values>( _defaultRateKfftb );
            this.RateKff = new NumericDataValue<GainSuperHighLong, GainSuperHighLong.Values>( _defaultRateKff );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "PositionKp" )]
        public NumericDataValue<GainSuperHighLong, GainSuperHighLong.Values> PositionKp { get; set; }

        [XmlElement( "RateKp" )]
        public NumericDataValue<GainSuperHighLong, GainSuperHighLong.Values> RateKp { get; set; }

        [XmlElement( "RateKi" )]
        public NumericDataValue<GainSuperHighLong, GainSuperHighLong.Values> RateKi { get; set; }

        [XmlElement( "RateKaw" )]
        public NumericDataValue<GainSuperHighLong, GainSuperHighLong.Values> RateKaw { get; set; }

        [XmlElement( "RateKfftb" )]
        public NumericDataValue<GainSuperHighLong, GainSuperHighLong.Values> RateKfftb { get; set; }

        [XmlElement( "RateKff" )]
        public NumericDataValue<GainSuperHighLong, GainSuperHighLong.Values> RateKff { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void UpdateDefaultedParameters()
        {
            if ( this.PositionKp.IsNumericTypeDefault )
            {
                this.PositionKp.AssignDefaultValue( _defaultPositionKp );
            }
            if ( this.RateKp.IsNumericTypeDefault )
            {
                this.RateKp.AssignDefaultValue( _defaultRateKp );
            }
            if ( this.RateKi.IsNumericTypeDefault )
            {
                this.RateKi.AssignDefaultValue( _defaultRateKi );
            }
            if ( this.RateKaw.IsNumericTypeDefault )
            {
                this.RateKaw.AssignDefaultValue( _defaultRateKaw );
            }
            if ( this.RateKfftb.IsNumericTypeDefault )
            {
                this.RateKfftb.AssignDefaultValue( _defaultRateKfftb );
            }
            if ( this.RateKff.IsNumericTypeDefault )
            {
                this.RateKff.AssignDefaultValue( _defaultRateKff );
            }
        }

        private static void SetDefaultValues( )
        {
            _defaultPositionKp = (GainSuperHighLong)ParameterDefaults.NumericDefault<GainSuperHighLong, GainSuperHighLong.Values>( "AdvancedControlGain", "PositionKp" );

            _defaultRateKp = (GainSuperHighLong)ParameterDefaults.NumericDefault<GainSuperHighLong, GainSuperHighLong.Values>( "AdvancedControlGain", "RateKp" );

            _defaultRateKi = (GainSuperHighLong)ParameterDefaults.NumericDefault<GainSuperHighLong, GainSuperHighLong.Values>( "AdvancedControlGain", "RateKi" );

            _defaultRateKaw = (GainSuperHighLong)ParameterDefaults.NumericDefault<GainSuperHighLong, GainSuperHighLong.Values>( "AdvancedControlGain", "RateKaw" );

            _defaultRateKfftb = (GainSuperHighLong)ParameterDefaults.NumericDefault<GainSuperHighLong, GainSuperHighLong.Values>( "AdvancedControlGain", "RateKfftb" );

            _defaultRateKff = (GainSuperHighLong)ParameterDefaults.NumericDefault<GainSuperHighLong, GainSuperHighLong.Values>( "AdvancedControlGain", "RateKff" );
        }
    }
}

