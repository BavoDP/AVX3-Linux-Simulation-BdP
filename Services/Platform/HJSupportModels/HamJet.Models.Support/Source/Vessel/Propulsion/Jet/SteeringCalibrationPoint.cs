using System;
using System.Xml.Serialization;

using HamJet.Types.HJTypes;

using HamJet.Models.Support;

namespace HamJet.Models.Support.Vessels
{
    public class SteeringCalibrationPoint
    {
        private const PercentageBipolar.Values _DefaultOutputSignal = PercentageBipolar.Values.Error;
        private const AngleDegreesBipolar.Values _DefaultPosition = AngleDegreesBipolar.Values.Error;

        ////////////////////////////////////////////////////////////////////////
        // Constructors
        ////////////////////////////////////////////////////////////////////////
        public SteeringCalibrationPoint()
        {
            this.OutputSignal = new NumericDataValue<PercentageBipolar, PercentageBipolar.Values>( _DefaultOutputSignal );
            this.Position = new NumericDataValue<AngleDegreesBipolar, AngleDegreesBipolar.Values>( _DefaultPosition );
        }

        ////////////////////////////////////////////////////////////////////////
        // Constructors
        ////////////////////////////////////////////////////////////////////////
        [XmlElement( "OutputSignal" )]
        public NumericDataValue<PercentageBipolar, PercentageBipolar.Values> OutputSignal { get; set; }

        [XmlElement( "Position" )]
        public NumericDataValue<AngleDegreesBipolar, AngleDegreesBipolar.Values> Position { get; set; }
    }
}
