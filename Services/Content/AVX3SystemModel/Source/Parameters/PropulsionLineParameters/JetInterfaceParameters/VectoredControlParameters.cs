using System;
using System.Xml.Serialization;
using System.Collections.Generic;

using HamJet.Types.HJTypes;
using HamJet.Models.Support;
using HamJet.Diagnostics.App;
// PENDING CAP - Delete file, these are now PG parameters
namespace HamJet.Models.SystemModels.AVX3
{
    public class VectoredControlParameters
    {
        private const bool _Trace = true;

        private static PowerTremendouslyHighLong _defaultJetImpellerRatingAt1000RPM;
        private static AngleDegreesBipolar _defaultJetDeadrise;
        private static RPM _defaultUpperJetShaftSpeedLimit;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public VectoredControlParameters()
        {
            SetDefaultValues();
            this.JetImpellerRatingAt1000RPM = new NumericDataValue<PowerTremendouslyHighLong, PowerTremendouslyHighLong.Values>( _defaultJetImpellerRatingAt1000RPM );
            this.JetDeadrise = new NumericDataValue<AngleDegreesBipolar, AngleDegreesBipolar.Values>( _defaultJetDeadrise );
            this.UpperJetShaftSpeedLimit = new NumericDataValue<RPM, RPM.Values>( _defaultUpperJetShaftSpeedLimit );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////

        [XmlElement( "JetImpellerRatingAt1000RPM" )]
        public NumericDataValue<PowerTremendouslyHighLong, PowerTremendouslyHighLong.Values> JetImpellerRatingAt1000RPM { get; set; }

        [XmlElement( "JetDeadrise" )]
        public NumericDataValue<AngleDegreesBipolar, AngleDegreesBipolar.Values> JetDeadrise { get; set; }

        [XmlElement( "UpperJetShaftSpeedLimit" )]
        public NumericDataValue<RPM, RPM.Values> UpperJetShaftSpeedLimit { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void UpdateDefaultedParameters()
        {
            if ( this.JetImpellerRatingAt1000RPM.IsNumericTypeDefault )
            {
                this.JetImpellerRatingAt1000RPM.AssignDefaultValue( _defaultJetImpellerRatingAt1000RPM );
            }

            if ( this.JetDeadrise.IsNumericTypeDefault )
            {
                this.JetDeadrise.AssignDefaultValue( _defaultJetDeadrise );
            }

            if ( this.UpperJetShaftSpeedLimit.IsNumericTypeDefault )
            {
                this.UpperJetShaftSpeedLimit.AssignDefaultValue( _defaultUpperJetShaftSpeedLimit );
            }
        }

        public List<SystemParameterPair> PairWith( VectoredControlParameters parameters )
        {
            var parameterPairs = new List<SystemParameterPair>();

            parameterPairs.Add( new SystemParameterPair( "Jet Impeller Rating At 1000RPM", this.JetImpellerRatingAt1000RPM, parameters.JetImpellerRatingAt1000RPM, "Vectored Control" ) );
            parameterPairs.Add( new SystemParameterPair( "Jet Deadrise", this.JetDeadrise, parameters.JetDeadrise ) );
            parameterPairs.Add( new SystemParameterPair( "Upper JetShaftSpeed Limit", this.UpperJetShaftSpeedLimit, parameters.UpperJetShaftSpeedLimit ) );

            return parameterPairs;
        }

        private static void SetDefaultValues( )
        {
            _defaultJetImpellerRatingAt1000RPM = (PowerTremendouslyHighLong)ParameterDefaults.NumericDefault<PowerTremendouslyHighLong, PowerTremendouslyHighLong.Values>( "JetCharacteristics", "ImpellerRatingAt1000RPM" );

            _defaultJetDeadrise = (AngleDegreesBipolar)ParameterDefaults.NumericDefault<AngleDegreesBipolar, AngleDegreesBipolar.Values>( "JetCharacteristics", "JetDeadrise" );

            _defaultUpperJetShaftSpeedLimit = (RPM)ParameterDefaults.NumericDefault<RPM, RPM.Values>( "JetCharacteristics", "VectoredControlUpperJetShaftSpeedLimit" );
        }
    }
}