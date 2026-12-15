using System.Xml.Serialization;
using System.Collections.Generic;

using HamJet.Types.HJTypes;
using HamJet.Models.Support;
// PENDING CAP - Delete file, these are now PG parameters
namespace HamJet.Models.SystemModels.AVX3
{
    public class JetLocationParameters
    {
        private static LengthHigh _defaultOffsetX;
        private static Length _defaultOffsetY;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public JetLocationParameters( )
        {
            SetDefaultValues();
            this.OffsetX = new NumericDataValue<LengthHigh, LengthHigh.Values>( _defaultOffsetX );
            this.OffsetY = new NumericDataValue<Length, Length.Values>( _defaultOffsetY );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "OffsetX" )]
        public NumericDataValue<LengthHigh, LengthHigh.Values> OffsetX { get; set; }

        [XmlElement( "OffsetY" )]
        public NumericDataValue<Length, Length.Values> OffsetY { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void UpdateDefaultedParameters( )
        {
            if ( this.OffsetX.IsNumericTypeDefault )
            {
                this.OffsetX.AssignDefaultValue( _defaultOffsetX );
            }

            if ( this.OffsetY.IsNumericTypeDefault )
            {
                this.OffsetY.AssignDefaultValue( _defaultOffsetY );
            }
        }

        public List<SystemParameterPair> PairWith( JetLocationParameters parameters )
        {
            var parameterPairs = new List<SystemParameterPair>();

            parameterPairs.Add( new SystemParameterPair( "Offset from Origin", this.OffsetX, parameters.OffsetX, "Jet Location" ) );
            parameterPairs.Add( new SystemParameterPair( "Offset from Centre-line", this.OffsetY, parameters.OffsetY ) );

            return parameterPairs;
        }

        private static void SetDefaultValues( )
        {
            _defaultOffsetX = (LengthHigh)ParameterDefaults.NumericDefault<LengthHigh, LengthHigh.Values>( "JetOffset", "InX", isNumericArrayParameter:true );
            _defaultOffsetY = (Length)ParameterDefaults.NumericDefault<Length, Length.Values>( "JetOffset", "InY", isNumericArrayParameter: true );
        }
    }
}
