using System;
using System.Xml.Serialization;

using HamJet.Types.HJTypes;

using HamJet.Models.Support;

namespace HamJet.Models.Support.Vessels
{
    public class ReverseCalibrationPoint
    {
        private const PercentageBipolar.Values _DefaultOutputSignal = PercentageBipolar.Values.Error;
        private const LengthLow.Values _DefaultPosition = LengthLow.Values.Error;

        ////////////////////////////////////////////////////////////////////////
        // Constructors
        ////////////////////////////////////////////////////////////////////////
        public ReverseCalibrationPoint()
        {
            this.OutputSignal = new NumericDataValue<PercentageBipolar, PercentageBipolar.Values>( _DefaultOutputSignal );
            this.Position = new NumericDataValue<LengthLow, LengthLow.Values>( _DefaultPosition );
        }

        ////////////////////////////////////////////////////////////////////////
        // Constructors
        ////////////////////////////////////////////////////////////////////////
        [XmlElement( "OutputSignal" )]
        public NumericDataValue<PercentageBipolar, PercentageBipolar.Values> OutputSignal { get; set; }

        [XmlElement( "Position" )]
        public NumericDataValue<LengthLow, LengthLow.Values> Position { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void UpdateDefaultedValues()
        {
            if ( this.OutputSignal.IsNumericTypeDefault )
            {
                this.OutputSignal.AssignDefaultValue( _DefaultOutputSignal );
            }

            if ( this.Position.IsNumericTypeDefault )
            {
                this.Position.AssignDefaultValue( _DefaultPosition );
            }
        }
    }
}