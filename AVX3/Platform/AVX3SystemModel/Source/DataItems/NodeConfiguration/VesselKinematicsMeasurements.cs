using System;
using System.Xml.Serialization;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

using HamJet.Models.Support;
using HamJet.Protocols.BaseProtocol;
using HamJet.Types.HJTypes;

namespace HamJet.Models.SystemModels.AVX3
{
    public class VesselKinematicsMeasurements : PGNBasedDataItem
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////

        public VesselKinematicsMeasurements() : base()
        {
            this.InitialiseProperties( );
        }

        public VesselKinematicsMeasurements( DiscoveredNode parent, uint PGN ) : base( parent, PGN )
        {
            this.InitialiseProperties( );
        }

        private void InitialiseProperties( )
        {
            this.GPSAntennaOffsetX = new NumericDataValue<HamJet.Types.HJTypes.LengthBipolar, LengthBipolar.Values>();
            this.GPSAntennaOffsetY = new NumericDataValue<HamJet.Types.HJTypes.LengthBipolar, LengthBipolar.Values>();
            this.GPSAntennaOffsetZ = new NumericDataValue<HamJet.Types.HJTypes.LengthBipolar, LengthBipolar.Values>();

            this.LatitudeDelay = new NumericDataValue<HamJet.Types.HJTypes.TimeInterval, TimeInterval.Values>();
            this.LongitudeDelay = new NumericDataValue<HamJet.Types.HJTypes.TimeInterval, TimeInterval.Values>();
            this.RollDelay = new NumericDataValue<HamJet.Types.HJTypes.TimeInterval, TimeInterval.Values>();
            this.PitchDelay = new NumericDataValue<HamJet.Types.HJTypes.TimeInterval, TimeInterval.Values>();
            this.YawDelay = new NumericDataValue<HamJet.Types.HJTypes.TimeInterval, TimeInterval.Values>();
            this.RollVelocityDelay = new NumericDataValue<HamJet.Types.HJTypes.TimeInterval, TimeInterval.Values>();
            this.PitchVelocityDelay = new NumericDataValue<HamJet.Types.HJTypes.TimeInterval, TimeInterval.Values>();
            this.YawVelocityDelay = new NumericDataValue<HamJet.Types.HJTypes.TimeInterval, TimeInterval.Values>();
            this.NorthVelocityDelay = new NumericDataValue<HamJet.Types.HJTypes.TimeInterval, TimeInterval.Values>();
            this.EastVelocityDelay = new NumericDataValue<HamJet.Types.HJTypes.TimeInterval, TimeInterval.Values>();

            this.RollFilterTimeConstant = new NumericDataValue<HamJet.Types.HJTypes.TimeInterval, TimeInterval.Values>();
            this.PitchFilterTimeConstant = new NumericDataValue<HamJet.Types.HJTypes.TimeInterval, TimeInterval.Values>();
            this.RollVelocityFilterTimeConstant = new NumericDataValue<HamJet.Types.HJTypes.TimeInterval, TimeInterval.Values>();
            this.PitchVelocityFilterTimeConstant = new NumericDataValue<HamJet.Types.HJTypes.TimeInterval, TimeInterval.Values>();
            this.NorthVelocityFilterTimeConstant = new NumericDataValue<HamJet.Types.HJTypes.TimeInterval, TimeInterval.Values>();
            this.EastVelocityFilterTimeConstant = new NumericDataValue<HamJet.Types.HJTypes.TimeInterval, TimeInterval.Values>();
            this.VesselSetPointSurgeFilterTimeConstant = new NumericDataValue<HamJet.Types.HJTypes.TimeInterval, TimeInterval.Values>();
            this.VesselSetPointSwayFilterTimeConstant = new NumericDataValue<HamJet.Types.HJTypes.TimeInterval, TimeInterval.Values>();
            this.VesselSetPointYawFilterTimeConstant = new NumericDataValue<HamJet.Types.HJTypes.TimeInterval, TimeInterval.Values>();
            this.VesselVelocitySurgeFilterTimeConstant = new NumericDataValue<HamJet.Types.HJTypes.TimeInterval, TimeInterval.Values>();
            this.VesselVelocitySwayFilterTimeConstant = new NumericDataValue<HamJet.Types.HJTypes.TimeInterval, TimeInterval.Values>();
            this.VesselVelocityYawFilterTimeConstant = new NumericDataValue<HamJet.Types.HJTypes.TimeInterval, TimeInterval.Values>();
            this.ThreeAxisInputSurgeFilterTimeConstant = new NumericDataValue<HamJet.Types.HJTypes.TimeInterval, TimeInterval.Values>();
            this.ThreeAxisInputSwayFilterTimeConstant = new NumericDataValue<HamJet.Types.HJTypes.TimeInterval, TimeInterval.Values>();
            this.ThreeAxisInputYawFilterTimeConstant = new NumericDataValue<HamJet.Types.HJTypes.TimeInterval, TimeInterval.Values>();
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////

        [XmlElement( "RollFilterTimeConstant" )]
        public NumericDataValue<HamJet.Types.HJTypes.TimeInterval, TimeInterval.Values> RollFilterTimeConstant { get; set; }

        [XmlElement( "PitchFilterTimeConstant" )]
        public NumericDataValue<HamJet.Types.HJTypes.TimeInterval, TimeInterval.Values> PitchFilterTimeConstant { get; set; }

        [XmlElement( "RollVelocityFilterTimeConstant" )]
        public NumericDataValue<HamJet.Types.HJTypes.TimeInterval, TimeInterval.Values> RollVelocityFilterTimeConstant { get; set; }

        [XmlElement( "PitchVelocityFilterTimeConstant" )]
        public NumericDataValue<HamJet.Types.HJTypes.TimeInterval, TimeInterval.Values> PitchVelocityFilterTimeConstant { get; set; }

        [XmlElement( "NorthVelocityFilterTimeConstant" )]
        public NumericDataValue<HamJet.Types.HJTypes.TimeInterval, TimeInterval.Values> NorthVelocityFilterTimeConstant { get; set; }

        [XmlElement( "EastVelocityFilterTimeConstant" )]
        public NumericDataValue<HamJet.Types.HJTypes.TimeInterval, TimeInterval.Values> EastVelocityFilterTimeConstant { get; set; }

        [XmlElement( "VesselSetPointSurgeFilterTimeConstant" )]
        public NumericDataValue<HamJet.Types.HJTypes.TimeInterval, TimeInterval.Values> VesselSetPointSurgeFilterTimeConstant { get; set; }

        [XmlElement( "VesselSetPointSwayFilterTimeConstant" )]
        public NumericDataValue<HamJet.Types.HJTypes.TimeInterval, TimeInterval.Values> VesselSetPointSwayFilterTimeConstant { get; set; }

        [XmlElement( "VesselSetPointYawFilterTimeConstant" )]
        public NumericDataValue<HamJet.Types.HJTypes.TimeInterval, TimeInterval.Values> VesselSetPointYawFilterTimeConstant { get; set; }

        [XmlElement( "VesselVelocitySurgeFilterTimeConstant" )]
        public NumericDataValue<HamJet.Types.HJTypes.TimeInterval, TimeInterval.Values> VesselVelocitySurgeFilterTimeConstant { get; set; }

        [XmlElement( "VesselVelocitySwayFilterTimeConstant" )]
        public NumericDataValue<HamJet.Types.HJTypes.TimeInterval, TimeInterval.Values> VesselVelocitySwayFilterTimeConstant { get; set; }

        [XmlElement( "VesselVelocityYawFilterTimeConstant" )]
        public NumericDataValue<HamJet.Types.HJTypes.TimeInterval, TimeInterval.Values> VesselVelocityYawFilterTimeConstant { get; set; }

        [XmlElement( "ThreeAxisInputSurgeFilterTimeConstant" )]
        public NumericDataValue<HamJet.Types.HJTypes.TimeInterval, TimeInterval.Values> ThreeAxisInputSurgeFilterTimeConstant { get; set; }

        [XmlElement( "ThreeAxisInputSwayFilterTimeConstant" )]
        public NumericDataValue<HamJet.Types.HJTypes.TimeInterval, TimeInterval.Values> ThreeAxisInputSwayFilterTimeConstant { get; set; }

        [XmlElement( "ThreeAxisInputYawFilterTimeConstant" )]
        public NumericDataValue<HamJet.Types.HJTypes.TimeInterval, TimeInterval.Values> ThreeAxisInputYawFilterTimeConstant { get; set; }

        [XmlElement( "GPSAntennaOffsetX" )]
        public NumericDataValue<HamJet.Types.HJTypes.LengthBipolar, LengthBipolar.Values> GPSAntennaOffsetX { get; set; }

        [XmlElement( "GPSAntennaOffsetY" )]
        public NumericDataValue<HamJet.Types.HJTypes.LengthBipolar, LengthBipolar.Values> GPSAntennaOffsetY { get; set; }

        [XmlElement( "GPSAntennaOffsetZ" )]
        public NumericDataValue<HamJet.Types.HJTypes.LengthBipolar, LengthBipolar.Values> GPSAntennaOffsetZ { get; set; }

        [XmlElement( "LatitudeDelay" )]
        public NumericDataValue<HamJet.Types.HJTypes.TimeInterval, TimeInterval.Values> LatitudeDelay { get; set; }

        [XmlElement( "LongitudeDelay" )]
        public NumericDataValue<HamJet.Types.HJTypes.TimeInterval, TimeInterval.Values> LongitudeDelay { get; set; }

        [XmlElement( "RollDelay" )]
        public NumericDataValue<HamJet.Types.HJTypes.TimeInterval, TimeInterval.Values> RollDelay { get; set; }

        [XmlElement( "PitchDelay" )]
        public NumericDataValue<HamJet.Types.HJTypes.TimeInterval, TimeInterval.Values> PitchDelay { get; set; }

        [XmlElement( "YawDelay" )]
        public NumericDataValue<HamJet.Types.HJTypes.TimeInterval, TimeInterval.Values> YawDelay { get; set; }

        [XmlElement( "RollVelocityDelay" )]
        public NumericDataValue<HamJet.Types.HJTypes.TimeInterval, TimeInterval.Values> RollVelocityDelay { get; set; }

        [XmlElement( "PitchVelocityDelay" )]
        public NumericDataValue<HamJet.Types.HJTypes.TimeInterval, TimeInterval.Values> PitchVelocityDelay { get; set; }

        [XmlElement( "YawVelocityDelay" )]
        public NumericDataValue<HamJet.Types.HJTypes.TimeInterval, TimeInterval.Values> YawVelocityDelay { get; set; }

        [XmlElement( "NorthVelocityDelay" )]
        public NumericDataValue<HamJet.Types.HJTypes.TimeInterval, TimeInterval.Values> NorthVelocityDelay { get; set; }

        [XmlElement( "EastVelocityDelay" )]
        public NumericDataValue<HamJet.Types.HJTypes.TimeInterval, TimeInterval.Values> EastVelocityDelay { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////

        public override bool AssignFromPG( IParameterGroup parameterGroup )
        {
            if ( parameterGroup is HamJet.Protocols.AVX3Protocol.VesselKinematicsMeasurements vesselKinematicsMeasurements )
            {
                this.GPSAntennaOffsetX.AssignRetrievedValue( vesselKinematicsMeasurements.GPSAntennaOffsetX );
                this.GPSAntennaOffsetY.AssignRetrievedValue( vesselKinematicsMeasurements.GPSAntennaOffsetY );
                this.GPSAntennaOffsetZ.AssignRetrievedValue( vesselKinematicsMeasurements.GPSAntennaOffsetZ );

                this.LatitudeDelay.AssignRetrievedValue( vesselKinematicsMeasurements.LatitudeDelay );
                this.LongitudeDelay.AssignRetrievedValue( vesselKinematicsMeasurements.LongitudeDelay );
                this.RollDelay.AssignRetrievedValue( vesselKinematicsMeasurements.RollDelay );
                this.PitchDelay.AssignRetrievedValue( vesselKinematicsMeasurements.PitchDelay );
                this.YawDelay.AssignRetrievedValue( vesselKinematicsMeasurements.YawDelay );
                this.RollVelocityDelay.AssignRetrievedValue( vesselKinematicsMeasurements.RollVelocityDelay );
                this.PitchVelocityDelay.AssignRetrievedValue( vesselKinematicsMeasurements.PitchVelocityDelay );
                this.YawVelocityDelay.AssignRetrievedValue( vesselKinematicsMeasurements.YawVelocityDelay );
                this.NorthVelocityDelay.AssignRetrievedValue( vesselKinematicsMeasurements.NorthVelocityDelay );
                this.EastVelocityDelay.AssignRetrievedValue( vesselKinematicsMeasurements.EastVelocityDelay );

                this.RollFilterTimeConstant.AssignRetrievedValue( vesselKinematicsMeasurements.RollFilterTimeConstant );
                this.PitchFilterTimeConstant.AssignRetrievedValue( vesselKinematicsMeasurements.PitchFilterTimeConstant );
                this.RollVelocityFilterTimeConstant.AssignRetrievedValue( vesselKinematicsMeasurements.RollVelocityFilterTimeConstant );
                this.PitchVelocityFilterTimeConstant.AssignRetrievedValue( vesselKinematicsMeasurements.PitchVelocityFilterTimeConstant );
                this.NorthVelocityFilterTimeConstant.AssignRetrievedValue( vesselKinematicsMeasurements.NorthVelocityFilterTimeConstant );
                this.EastVelocityFilterTimeConstant.AssignRetrievedValue( vesselKinematicsMeasurements.EastVelocityFilterTimeConstant );
                this.VesselSetPointSurgeFilterTimeConstant.AssignRetrievedValue( vesselKinematicsMeasurements.VesselSetPointSurgeFilterTimeConstant );
                this.VesselSetPointSwayFilterTimeConstant.AssignRetrievedValue( vesselKinematicsMeasurements.VesselSetPointSwayFilterTimeConstant );
                this.VesselSetPointYawFilterTimeConstant.AssignRetrievedValue( vesselKinematicsMeasurements.VesselSetPointYawFilterTimeConstant );
                this.VesselVelocitySurgeFilterTimeConstant.AssignRetrievedValue( vesselKinematicsMeasurements.VesselVelocitySurgeFilterTimeConstant );
                this.VesselVelocitySwayFilterTimeConstant.AssignRetrievedValue( vesselKinematicsMeasurements.VesselVelocitySwayFilterTimeConstant );
                this.VesselVelocityYawFilterTimeConstant.AssignRetrievedValue( vesselKinematicsMeasurements.VesselVelocityYawFilterTimeConstant );
                this.ThreeAxisInputSurgeFilterTimeConstant.AssignRetrievedValue( vesselKinematicsMeasurements.ThreeAxisInputSurgeFilterTimeConstant );
                this.ThreeAxisInputSwayFilterTimeConstant.AssignRetrievedValue( vesselKinematicsMeasurements.ThreeAxisInputSwayFilterTimeConstant );
                this.ThreeAxisInputYawFilterTimeConstant.AssignRetrievedValue( vesselKinematicsMeasurements.ThreeAxisInputYawFilterTimeConstant );

                if ( base.Parent is DiscoveredNode node )
                {
                    node.OnPGNRetrieved( base.PGN );
                }
                return true;
            }
            else
            {
                return false;
            }
        }

    }
}
