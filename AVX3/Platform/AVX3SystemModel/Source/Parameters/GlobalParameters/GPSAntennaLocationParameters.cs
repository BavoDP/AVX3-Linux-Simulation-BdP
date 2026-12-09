using System.Xml.Serialization;
using System.Collections.Generic;

using HamJet.Types.HJTypes;
using HamJet.Models.Support;
using HamJet.Diagnostics.App;
// PENDING CAP - Delete file, these are now PG parameters
namespace HamJet.Models.SystemModels.AVX3
{
    public class GPSAntennaLocationParameters
    {
        private const bool _Trace = true;

        private static LengthBipolar _defaultOffsetX;
        private static LengthBipolar _defaultOffsetY;
        private static LengthBipolar _defaultOffsetZ;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public GPSAntennaLocationParameters()
        {
            SetDefaultValues();
            this.OffsetX = new NumericDataValue<LengthBipolar, LengthBipolar.Values>( _defaultOffsetX );
            this.OffsetY = new NumericDataValue<LengthBipolar, LengthBipolar.Values>( _defaultOffsetY );
            this.OffsetZ = new NumericDataValue<LengthBipolar, LengthBipolar.Values>( _defaultOffsetZ );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "OffsetX" )]
        public NumericDataValue<LengthBipolar, LengthBipolar.Values> OffsetX { get; set; }

        [XmlElement( "OffsetY" )]
        public NumericDataValue<LengthBipolar, LengthBipolar.Values> OffsetY { get; set; }

        [XmlElement( "OffsetZ" )]
        public NumericDataValue<LengthBipolar, LengthBipolar.Values> OffsetZ { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void UpdateDefaultedParameters()
        {
            if ( this.OffsetX.IsNumericTypeDefault )
            {
                this.OffsetX.AssignDefaultValue( _defaultOffsetX );
            }

            if ( this.OffsetY.IsNumericTypeDefault )
            {
                this.OffsetY.AssignDefaultValue( _defaultOffsetY );
            }

            if ( this.OffsetZ.IsNumericTypeDefault )
            {
                this.OffsetZ.AssignDefaultValue( _defaultOffsetZ );
            }
        }

        public List<SystemParameterPair> PairWith( GPSAntennaLocationParameters parameters )
        {
            var parameterPairs = new List<SystemParameterPair>();

            parameterPairs.Add( new SystemParameterPair( "Offset X", this.OffsetX, parameters.OffsetX, "GPS Location" ) );
            parameterPairs.Add( new SystemParameterPair( "Offset Y", this.OffsetY, parameters.OffsetY ) );
            parameterPairs.Add( new SystemParameterPair( "Offset Z", this.OffsetZ, parameters.OffsetZ ) );

            return parameterPairs;
        }

        private static void SetDefaultValues( )
        {
            _defaultOffsetX = (LengthBipolar)ParameterDefaults.NumericDefault<LengthBipolar, LengthBipolar.Values>( "AdvancedControllerInterface", "GPSAntennaOffsetX" );

            _defaultOffsetY = (LengthBipolar)ParameterDefaults.NumericDefault<LengthBipolar, LengthBipolar.Values>( "AdvancedControllerInterface", "GPSAntennaOffsetY" );

            _defaultOffsetZ = (LengthBipolar)ParameterDefaults.NumericDefault<LengthBipolar, LengthBipolar.Values>( "AdvancedControllerInterface", "GPSAntennaOffsetZ" );
        }
    }
}
