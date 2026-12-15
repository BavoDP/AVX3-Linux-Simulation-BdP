using System.Xml.Serialization;
using System.Collections.Generic;
using HamJet.Types.HJTypes;
using HamJet.Models.Support;

namespace HamJet.Models.SystemModels.AVX3
{
    public class AHReferenceOrientationParameters
    {
        // Defaults align with the default ACUOrientation of "Not Set"
        private static UnityScalarBipolarLong _defaultQw;
        private static UnityScalarBipolarLong _defaultQx;
        private static UnityScalarBipolarLong _defaultQy;
        private static UnityScalarBipolarLong _defaultQz;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public AHReferenceOrientationParameters()
        {
            SetDefaultValues();

            this.Qw = new NumericDataValue<UnityScalarBipolarLong, UnityScalarBipolarLong.Values>( _defaultQw );
            this.Qx = new NumericDataValue<UnityScalarBipolarLong, UnityScalarBipolarLong.Values>( _defaultQx );
            this.Qy = new NumericDataValue<UnityScalarBipolarLong, UnityScalarBipolarLong.Values>( _defaultQy );
            this.Qz = new NumericDataValue<UnityScalarBipolarLong, UnityScalarBipolarLong.Values>( _defaultQz );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "Qw" )]
        public NumericDataValue<UnityScalarBipolarLong, UnityScalarBipolarLong.Values> Qw { get; set; }

        [XmlElement( "Qx" )]
        public NumericDataValue<UnityScalarBipolarLong, UnityScalarBipolarLong.Values> Qx { get; set; }

        [XmlElement( "Qy" )]
        public NumericDataValue<UnityScalarBipolarLong, UnityScalarBipolarLong.Values> Qy { get; set; }

        [XmlElement( "Qz" )]
        public NumericDataValue<UnityScalarBipolarLong, UnityScalarBipolarLong.Values> Qz { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void UpdateDefaultedParameters()
        {
            if ( this.Qw.IsNumericTypeDefault )
            {
                this.Qw.AssignDefaultValue( _defaultQw );
            }

            if ( this.Qx.IsNumericTypeDefault )
            {
                this.Qx.AssignDefaultValue( _defaultQx );
            }

            if ( this.Qy.IsNumericTypeDefault )
            {
                this.Qy.AssignDefaultValue( _defaultQy );
            }

            if ( this.Qz.IsNumericTypeDefault )
            {
                this.Qz.AssignDefaultValue( _defaultQz );
            }
        }

        public List<SystemParameterPair> PairWith( AHReferenceOrientationParameters parameters )
        {
            var parameterPairs = new List<SystemParameterPair>();

            parameterPairs.Add( new SystemParameterPair( "Qw", this.Qw, parameters.Qw, "ACU Orientation" ) );
            parameterPairs.Add( new SystemParameterPair( "Qx", this.Qx, parameters.Qx ) );
            parameterPairs.Add( new SystemParameterPair( "Qy", this.Qy, parameters.Qy ) );
            parameterPairs.Add( new SystemParameterPair( "Qz", this.Qz, parameters.Qz ) );

            return parameterPairs;
        }

        private static void SetDefaultValues()
        {
            _defaultQw = (UnityScalarBipolarLong)ParameterDefaults.NumericDefault<UnityScalarBipolarLong, UnityScalarBipolarLong.Values>( "AdvancedControllerInterface", "IMUOrientationQw" );

            _defaultQx = (UnityScalarBipolarLong)ParameterDefaults.NumericDefault<UnityScalarBipolarLong, UnityScalarBipolarLong.Values>( "AdvancedControllerInterface", "IMUOrientationQx" );

            _defaultQy = (UnityScalarBipolarLong)ParameterDefaults.NumericDefault<UnityScalarBipolarLong, UnityScalarBipolarLong.Values>( "AdvancedControllerInterface", "IMUOrientationQx" );

            _defaultQz = (UnityScalarBipolarLong)ParameterDefaults.NumericDefault<UnityScalarBipolarLong, UnityScalarBipolarLong.Values>( "AdvancedControllerInterface", "IMUOrientationQz" );
        }
    }
}
