using System;
using System.Xml.Serialization;

using HamJet.Types.HJTypes;

using HamJet.Models.Support.VesselProjects;

namespace HamJet.Models.Support.Vessels
{
    public class HullGeometry : ModelItem
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructors
        ////////////////////////////////////////////////////////////////////////
        public HullGeometry()
        {
            this.OverallLength = new NumericDataValue<LengthHigh, LengthHigh.Values>();
            this.BeamOverall = new NumericDataValue<LengthHigh, LengthHigh.Values>();
            this.MaximumChineBeam = new NumericDataValue<LengthHigh, LengthHigh.Values>();
            this.ChineBeamAtTransom = new NumericDataValue<LengthHigh, LengthHigh.Values>();
            this.TransomLength = new NumericDataValue<LengthHigh, LengthHigh.Values>();
            this.DeadriseAngleAtMidWaterLineLength = new NumericDataValue<AngleDegrees, AngleDegrees.Values>();
            this.HeightAboveWaterLine = new NumericDataValue<LengthHigh, LengthHigh.Values>();
        }

        /// <summary>
        /// Deep copy constructor, with optional override of isOwnedByPLSRepo
        /// </summary>
        /// <param name="isOwnedByPLSRepo">Optional. If present, the overridden value</param>
        public HullGeometry( HullGeometry source, bool? isOwnedByPLSRepo = null )
        {
            this.OverallLength = new NumericDataValue<LengthHigh, LengthHigh.Values>( source.OverallLength, isOwnedByPLSRepo );
            this.BeamOverall = new NumericDataValue<LengthHigh, LengthHigh.Values>( source.BeamOverall, isOwnedByPLSRepo );
            this.MaximumChineBeam = new NumericDataValue<LengthHigh, LengthHigh.Values>( source.MaximumChineBeam, isOwnedByPLSRepo );
            this.ChineBeamAtTransom = new NumericDataValue<LengthHigh, LengthHigh.Values>( source.ChineBeamAtTransom, isOwnedByPLSRepo );
            this.TransomLength = new NumericDataValue<LengthHigh, LengthHigh.Values>( source.TransomLength, isOwnedByPLSRepo );
            this.DeadriseAngleAtMidWaterLineLength = new NumericDataValue<AngleDegrees, AngleDegrees.Values>( source.DeadriseAngleAtMidWaterLineLength, isOwnedByPLSRepo );
            this.HeightAboveWaterLine = new NumericDataValue<LengthHigh, LengthHigh.Values>( source.HeightAboveWaterLine, isOwnedByPLSRepo );
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlElement( "OverallLength" )]
        public NumericDataValue<LengthHigh, LengthHigh.Values> OverallLength { get; set; }

        [XmlElement( "BeamOverall" )]
        public NumericDataValue<LengthHigh, LengthHigh.Values> BeamOverall { get; set; }

        [XmlElement( "MaximumChineBeam" )]
        // Also know as Bpx
        public NumericDataValue<LengthHigh, LengthHigh.Values> MaximumChineBeam { get; set; }

        [XmlElement( "ChineBeamAtTransom" )]
        public NumericDataValue<LengthHigh, LengthHigh.Values> ChineBeamAtTransom { get; set; }

        [XmlElement( "TransomLength" )]
        public NumericDataValue<LengthHigh, LengthHigh.Values> TransomLength { get; set; }

        [XmlElement( "DeadriseAngleAtMidWaterLineLength" )]
        public NumericDataValue<AngleDegrees, AngleDegrees.Values> DeadriseAngleAtMidWaterLineLength { get; set; }

        [XmlElement( "HeightAboveWaterLine" )]
        public NumericDataValue<LengthHigh, LengthHigh.Values> HeightAboveWaterLine { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void SetOwnership( bool? isOwnedByPLSRepo )
        {
            this.OverallLength.IsOwnedByPLSRepo = isOwnedByPLSRepo;
            this.BeamOverall.IsOwnedByPLSRepo = isOwnedByPLSRepo;
            this.MaximumChineBeam.IsOwnedByPLSRepo = isOwnedByPLSRepo;
            this.ChineBeamAtTransom.IsOwnedByPLSRepo = isOwnedByPLSRepo;
            this.TransomLength.IsOwnedByPLSRepo = isOwnedByPLSRepo;
            this.DeadriseAngleAtMidWaterLineLength.IsOwnedByPLSRepo = isOwnedByPLSRepo;
            this.HeightAboveWaterLine.IsOwnedByPLSRepo = isOwnedByPLSRepo;
        }
    }
}