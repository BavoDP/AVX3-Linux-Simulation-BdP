using HamJet.Diagnostics.App;
using HamJet.Models.Support;
using HamJet.Types.HJTypes;
using System.Collections.Generic;
using System.Xml.Serialization;
// PENDING CAP - Delete file, these are now PG parameters
namespace HamJet.Models.SystemModels.AVX3
{
    public class StaticCavitationProtectionParameters
    {
        private const bool _Trace = true;

        private static GainBipolarHigh _defaultCoefficientA;
        private static GainBipolarHigh _defaultCoefficientB;
        private static RPM _defaultCoefficientC;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public StaticCavitationProtectionParameters( )
        {
            SetDefaultValues();
            this.CoefficientA = new NumericDataValue<GainBipolarHigh, GainBipolarHigh.Values>( _defaultCoefficientA );
            this.CoefficientB = new NumericDataValue<GainBipolarHigh, GainBipolarHigh.Values>( _defaultCoefficientB );
            this.CoefficientC = new NumericDataValue<RPM, RPM.Values>( _defaultCoefficientC );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "CoefficentA" )]
        public NumericDataValue<GainBipolarHigh, GainBipolarHigh.Values> CoefficientA { get; set; }

        [XmlElement( "CoefficentB" )]
        public NumericDataValue<GainBipolarHigh, GainBipolarHigh.Values> CoefficientB { get; set; }

        [XmlElement( "CoefficientC" )]
        public NumericDataValue<RPM, RPM.Values> CoefficientC { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void UpdateDefaultedParameters()
        {
            if ( this.CoefficientA.IsNumericTypeDefault )
            {
                this.CoefficientA.AssignDefaultValue( _defaultCoefficientA );
            }

            if ( this.CoefficientB.IsNumericTypeDefault )
            {
                this.CoefficientB.AssignDefaultValue( _defaultCoefficientB );
            }

            if ( this.CoefficientC.IsNumericTypeDefault )
            {
                this.CoefficientC.AssignDefaultValue( _defaultCoefficientC );
            }
        }

        public List<SystemParameterPair> PairWith( StaticCavitationProtectionParameters parameters )
        {
            var parameterPairs = new List<SystemParameterPair>();

            parameterPairs.Add( new SystemParameterPair( "Coefficient A", this.CoefficientA, parameters.CoefficientA ) );
            parameterPairs.Add( new SystemParameterPair( "Coefficient B", this.CoefficientB, parameters.CoefficientB ) );
            parameterPairs.Add( new SystemParameterPair( "Coefficient C", this.CoefficientC, parameters.CoefficientC ) );

            return parameterPairs;
        }

        private static void SetDefaultValues( )
        {
            _defaultCoefficientA = (GainBipolarHigh)ParameterDefaults.NumericDefault<GainBipolarHigh, GainBipolarHigh.Values>( "StaticCavitationProtection", "CoefficientA" );

            _defaultCoefficientB = (GainBipolarHigh)ParameterDefaults.NumericDefault<GainBipolarHigh, GainBipolarHigh.Values>( "StaticCavitationProtection", "CoefficientB" );

            _defaultCoefficientC = (RPM)ParameterDefaults.NumericDefault<RPM, RPM.Values>( "StaticCavitationProtection", "CoefficientC" );
        }
    }
}
