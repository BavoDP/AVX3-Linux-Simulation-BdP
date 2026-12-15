using System.Xml.Serialization;
using System.Collections.ObjectModel;

using HamJet.Types.HJTypes;

namespace HamJet.Models.Support.Vessels
{
    public class JetCharacteristics
    {
        private const RPM.Values _DefaultMinimumShaftSpeed = RPM.Values.Error;
        private const RPM.Values _DefaultMaximumShaftSpeed = RPM.Values.Error;
        private const RatioVeryHighBipolarShortish.Values _DefaultSteeringSlope = RatioVeryHighBipolarShortish.Values.Error;
        private const RatioVeryHighBipolarShortish.Values _DefaultBucketCylinderSlope = RatioVeryHighBipolarShortish.Values.Error;

        ////////////////////////////////////////////////////////////////////////
        // Constructors
        ////////////////////////////////////////////////////////////////////////
        public JetCharacteristics()
        {
            this.SteeringAxisResponse = new Collection<SteeringCalibrationPoint>();
            this.ReverseAxisResponse = new Collection<ReverseCalibrationPoint>();
            this.MinimumShaftSpeed = new NumericDataValue<RPM, RPM.Values>( _DefaultMinimumShaftSpeed );
            this.MaximumShaftSpeed = new NumericDataValue<RPM, RPM.Values>( _DefaultMaximumShaftSpeed );
            this.SteeringSlope = new NumericDataValue<RatioVeryHighBipolarShortish, RatioVeryHighBipolarShortish.Values>( _DefaultSteeringSlope );
            this.BucketCylinderSlope = new NumericDataValue<RatioVeryHighBipolarShortish, RatioVeryHighBipolarShortish.Values>( _DefaultBucketCylinderSlope );
            this.PerformanceCharacteristics = new JetPerformanceCharacteristics();
            this.Geometry = new JetGeometry();
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlAttribute("version")]
        public string Version { get; set; }

        [XmlArray( "SteeringAxisResponse" )]
        [XmlArrayItem( "SteeringCalibrationPoint" )]
        public Collection<SteeringCalibrationPoint> SteeringAxisResponse { get; set; }

        [XmlArray( "ReverseAxisResponse" )]
        [XmlArrayItem( "ReverseCalibrationPoint" )]
        public Collection<ReverseCalibrationPoint> ReverseAxisResponse { get; set; }

        [XmlElement( "MinimumShaftSpeed" )]
        public NumericDataValue<RPM, RPM.Values> MinimumShaftSpeed { get; set; }

        [XmlElement( "MaximumShaftSpeed" )]
        public NumericDataValue<RPM, RPM.Values> MaximumShaftSpeed { get; set; }

        [XmlElement( "SteeringSlope" )]
        public NumericDataValue<RatioVeryHighBipolarShortish, RatioVeryHighBipolarShortish.Values> SteeringSlope { get; set; }

        [XmlElement( "BucketCylinderSlope" )]
        public NumericDataValue<RatioVeryHighBipolarShortish, RatioVeryHighBipolarShortish.Values> BucketCylinderSlope { get; set; }

        [XmlElement("PerformanceCharacteristics")]
        public JetPerformanceCharacteristics PerformanceCharacteristics { get; set; }

        [XmlElement( "Geometry" )]
        public JetGeometry Geometry { get; set; }
    }
}
