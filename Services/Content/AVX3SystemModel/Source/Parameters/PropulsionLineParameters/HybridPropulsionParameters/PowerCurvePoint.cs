using System;
using System.Xml.Serialization;
using HamJet.Models.Support;
using HamJet.Types.HJTypes;


namespace HamJet.Models.SystemModels.AVX3
{
    public class PowerCurvePoint
    {
        private const RPMBipolar.Values _DefaultShaftSpeed = RPMBipolar.Values.Error;
        private const PowerUltraHigh.Values _DefaultPower = PowerUltraHigh.Values.Error;

        ////////////////////////////////////////////////////////////////////////
        // Constructors
        ////////////////////////////////////////////////////////////////////////
        public PowerCurvePoint()
        {
            this.JetShaftSpeed = new NumericDataValue<RPMBipolar, RPMBipolar.Values>( _DefaultShaftSpeed );
            this.Power = new NumericDataValue<PowerUltraHigh, PowerUltraHigh.Values>( _DefaultPower );
        }

        ////////////////////////////////////////////////////////////////////////
        // Constructors
        ////////////////////////////////////////////////////////////////////////
        [XmlElement( "JetShaftSpeed" )]
        public NumericDataValue<RPMBipolar, RPMBipolar.Values> JetShaftSpeed { get; set; }

        [XmlElement( "Power" )]
        public NumericDataValue<PowerUltraHigh, PowerUltraHigh.Values> Power { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void UpdateDefaultedValues()
        {
            if ( this.JetShaftSpeed.IsNumericTypeDefault )
            {
                this.JetShaftSpeed.AssignDefaultValue( _DefaultShaftSpeed );
            }

            if ( this.Power.IsNumericTypeDefault )
            {
                this.Power.AssignDefaultValue( _DefaultPower );
            }
        }
    }
}