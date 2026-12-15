using System;
using System.Xml.Serialization;

using HamJet.Types.HJTypes;

using HamJet.Models.Support;

namespace HamJet.Models.Support.Vessels
{
    public class JetGeometry
    {
        private const LengthLow.Values _DefaultNozzleRadius = LengthLow.Values.Error;
        private const LengthLow.Values _DefaultHorizontalSplitterToBucketPivot = LengthLow.Values.Error;
        private const LengthLow.Values _DefaultBucketCylinderEndToBucketPivot = LengthLow.Values.Error;
        private const LengthLow.Values _DefaultBucketCylinderPivotToBucketPivot = LengthLow.Values.Error;
        private const LengthLow.Values _DefaultBucketPivotOffset = LengthLow.Values.Error;
        private const AngleDegreesBipolar.Values _DefaultHorizontalSplitterToBucketCylinderEndAngle = AngleDegreesBipolar.Values.Error;
        private const AngleDegreesBipolar.Values _DefaultBucketCylinderPivotAngle = AngleDegreesBipolar.Values.Error;
        private const LengthLow.Values _DefaultBucketPivotToNozzlePivotOffset = LengthLow.Values.Error;
        private const LengthLow.Values _DefaultMinimumBucketCylinderPivotToBucketCylinderEnd = LengthLow.Values.Error;
        private const AngleDegreesBipolar.Values _DefaultDuctOutletAngleInVertical = AngleDegreesBipolar.Values.Error;
        private const AngleDegreesBipolar.Values _DefaultDuctOutletAngleInHorizontal = AngleDegreesBipolar.Values.Error;
        private const AngleDegreesBipolar.Values _DefaultSteeringNozzleLimit = AngleDegreesBipolar.Values.Error;
        private const LengthLow.Values _DefaultBucketCylinderMinimum = LengthLow.Values.Error;
        private const LengthLow.Values _DefaultBucketCylinderCutPosition = LengthLow.Values.Error;
        private const LengthLow.Values _DefaultBucketCylinderZeroSpeedDefault = LengthLow.Values.Error;
        private const LengthLow.Values _DefaultBucketCylinderMaximum = LengthLow.Values.Error;

        ////////////////////////////////////////////////////////////////////////
        // Constructors
        ////////////////////////////////////////////////////////////////////////
        public JetGeometry()
        {
            this.NozzleRadius = new NumericDataValue<LengthLow, LengthLow.Values>( _DefaultNozzleRadius );
            this.HorizontalSplitterToBucketPivot = new NumericDataValue<LengthLow, LengthLow.Values>( _DefaultHorizontalSplitterToBucketPivot );
            this.BucketCylinderEndToBucketPivot = new NumericDataValue<LengthLow, LengthLow.Values>( _DefaultBucketCylinderEndToBucketPivot );
            this.BucketCylinderPivotToBucketPivot = new NumericDataValue<LengthLow, LengthLow.Values>( _DefaultBucketCylinderPivotToBucketPivot );
            this.BucketPivotOffset = new NumericDataValue<LengthLow, LengthLow.Values>( _DefaultBucketPivotOffset );
            this.HorizontalSplitterToBucketCylinderEndAngle = new NumericDataValue<AngleDegreesBipolar, AngleDegreesBipolar.Values>( _DefaultHorizontalSplitterToBucketCylinderEndAngle );
            this.BucketCylinderPivotAngle = new NumericDataValue<AngleDegreesBipolar, AngleDegreesBipolar.Values>( _DefaultBucketCylinderPivotAngle );
            this.BucketPivotToNozzlePivotOffset = new NumericDataValue<LengthLow, LengthLow.Values>( _DefaultBucketPivotToNozzlePivotOffset );
            this.MinimumBucketCylinderPivotToBucketCylinderEnd = new NumericDataValue<LengthLow, LengthLow.Values>( _DefaultMinimumBucketCylinderPivotToBucketCylinderEnd );
            this.DuctOutletAngleInVertical = new NumericDataValue<AngleDegreesBipolar, AngleDegreesBipolar.Values>( _DefaultDuctOutletAngleInVertical );
            this.DuctOutletAngleInHorizontal = new NumericDataValue<AngleDegreesBipolar, AngleDegreesBipolar.Values>( _DefaultDuctOutletAngleInHorizontal );
            this.SteeringNozzleLimit = new NumericDataValue<AngleDegreesBipolar, AngleDegreesBipolar.Values>( _DefaultSteeringNozzleLimit );
            this.MinimumBucketCylinderExtension = new NumericDataValue<LengthLow, LengthLow.Values>( _DefaultBucketCylinderMinimum );
            this.CutBucketCylinderExtension = new NumericDataValue<LengthLow, LengthLow.Values>( _DefaultBucketCylinderCutPosition );
            this.DefaultZeroSpeedBucketCylinderExtension = new NumericDataValue<LengthLow, LengthLow.Values>( _DefaultBucketCylinderZeroSpeedDefault );
            this.MaximumBucketCylinderExtension = new NumericDataValue<LengthLow, LengthLow.Values>( _DefaultBucketCylinderMaximum );
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlElement( "NozzleRadius" )]
        public NumericDataValue<LengthLow, LengthLow.Values> NozzleRadius { get; set; }

        [XmlElement( "HorizontalSplitterToBucketPivot" )]
        public NumericDataValue<LengthLow, LengthLow.Values> HorizontalSplitterToBucketPivot { get; set; }

        [XmlElement( "BucketCylinderEndToBucketPivot" )]
        public NumericDataValue<LengthLow, LengthLow.Values> BucketCylinderEndToBucketPivot { get; set; }

        [XmlElement( "BucketCylinderPivotToBucketPivot" )]
        public NumericDataValue<LengthLow, LengthLow.Values> BucketCylinderPivotToBucketPivot { get; set; }

        [XmlElement( "BucketPivotOffset" )]
        public NumericDataValue<LengthLow, LengthLow.Values> BucketPivotOffset { get; set; }

        [XmlElement( "HorizontalSplitterToBucketCylinderEndAngle" )]
        public NumericDataValue<AngleDegreesBipolar, AngleDegreesBipolar.Values> HorizontalSplitterToBucketCylinderEndAngle { get; set; }

        [XmlElement( "BucketCylinderPivotAngle" )]
        public NumericDataValue<AngleDegreesBipolar, AngleDegreesBipolar.Values> BucketCylinderPivotAngle { get; set; }

        [XmlElement( "BucketPivotToNozzlePivotOffset" )]
        public NumericDataValue<LengthLow, LengthLow.Values> BucketPivotToNozzlePivotOffset { get; set; }

        [XmlElement( "MinimumBucketCylinderPivotToBucketCylinderEnd" )]
        public NumericDataValue<LengthLow, LengthLow.Values> MinimumBucketCylinderPivotToBucketCylinderEnd { get; set; }

        [XmlElement( "DuctOutletAngleInVertical" )]
        public NumericDataValue<AngleDegreesBipolar, AngleDegreesBipolar.Values> DuctOutletAngleInVertical { get; set; }

        [XmlElement( "DuctOutletAngleInHorizontal" )]
        public NumericDataValue<AngleDegreesBipolar, AngleDegreesBipolar.Values> DuctOutletAngleInHorizontal { get; set; }

        [XmlElement( "SteeringNozzleLimit" )]
        public NumericDataValue<AngleDegreesBipolar, AngleDegreesBipolar.Values> SteeringNozzleLimit { get; set; }

        [XmlElement( "MinimumBucketCylinderExtension" )]
        public NumericDataValue<LengthLow, LengthLow.Values> MinimumBucketCylinderExtension { get; set; }

        [XmlElement( "CutBucketCylinderExtension" )]
        public NumericDataValue<LengthLow, LengthLow.Values> CutBucketCylinderExtension { get; set; }

        [XmlElement( "DefaultZeroSpeedBucketCylinderExtension" )]
        public NumericDataValue<LengthLow, LengthLow.Values> DefaultZeroSpeedBucketCylinderExtension { get; set; }

        [XmlElement( "MaximumBucketCylinderExtension" )]
        public NumericDataValue<LengthLow, LengthLow.Values> MaximumBucketCylinderExtension { get; set; }
    }
}
