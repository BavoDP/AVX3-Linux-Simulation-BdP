using System;
using System.Xml.Serialization;

using HamJet.Types.HJTypes;
using HamJet.Models.Support;
using HamJet.Diagnostics.App;
// PENDING CAP - Delete file, these are now PG parameters
namespace HamJet.Models.SystemModels.AVX3
{
    public class SecurityParameters
    {
        private const bool _Trace = true;

        private static FourDigitPIN _defaultSupportPIN;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public SecurityParameters()
        {
            SetDefaultValues();
            this.SupportPIN = new NumericDataValue<FourDigitPIN, FourDigitPIN.Values>( _defaultSupportPIN );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "WifiPIN" )]
        public NumericDataValue<FourDigitPIN, FourDigitPIN.Values> SupportPIN { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void UpdateDefaultedParameters()
        {
            if ( this.SupportPIN.IsNumericTypeDefault )
            {
                this.SupportPIN.AssignDefaultValue( _defaultSupportPIN );
            }
        }

        private static void SetDefaultValues( )
        {
            _defaultSupportPIN = (FourDigitPIN)ParameterDefaults.NumericDefault<FourDigitPIN, FourDigitPIN.Values>( "DisplayHMI", "SupportPIN" );
        }
    }
}
