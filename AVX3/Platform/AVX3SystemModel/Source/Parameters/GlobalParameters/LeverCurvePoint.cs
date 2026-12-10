using System;
using System.Xml.Serialization;
using HamJet.Models.Support;
using HamJet.Types.HJTypes;


namespace HamJet.Models.SystemModels.AVX3
{
    public class LeverCurvePoint
    {
        private static PercentageUnipolar _defaultInput;
        private static PercentageUnipolar _defaultDemand;

        ////////////////////////////////////////////////////////////////////////
        // Constructors
        ////////////////////////////////////////////////////////////////////////
        public LeverCurvePoint()
        {
            SetDefaultValues();
            this.Input = new NumericDataValue<PercentageUnipolar, PercentageUnipolar.Values>( _defaultInput );
            this.Demand = new NumericDataValue<PercentageUnipolar, PercentageUnipolar.Values>( _defaultDemand );
        }

        ////////////////////////////////////////////////////////////////////////
        // Constructors
        ////////////////////////////////////////////////////////////////////////
        [XmlElement( "Input" )]
        public NumericDataValue<PercentageUnipolar, PercentageUnipolar.Values> Input { get; set; }

        [XmlElement( "Demand" )]
        public NumericDataValue<PercentageUnipolar, PercentageUnipolar.Values> Demand { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void UpdateDefaultedValues()
        {
            if ( this.Input.IsNumericTypeDefault )
            {
                this.Input.AssignDefaultValue( _defaultInput );
            }

            if ( this.Demand.IsNumericTypeDefault )
            {
                this.Demand.AssignDefaultValue( _defaultDemand );
            }
        }

        private static void SetDefaultValues( )
        {
            _defaultInput = (PercentageUnipolar)ParameterDefaults.NumericDefault<PercentageUnipolar, PercentageUnipolar.Values>( "ThrottleLeverCurve", "Input", isNumericArrayParameter: true );
            _defaultDemand = (PercentageUnipolar)ParameterDefaults.NumericDefault<PercentageUnipolar, PercentageUnipolar.Values>( "ThrottleLeverCurve", "Demand", isNumericArrayParameter: true );
        }
    }
}
