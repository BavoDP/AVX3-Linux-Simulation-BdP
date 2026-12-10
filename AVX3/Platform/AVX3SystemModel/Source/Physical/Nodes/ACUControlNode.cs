using System;
using System.Xml.Serialization;
using System.Linq;
using System.Collections.ObjectModel;

using HamJet.Protocols.AVX3Protocol;
using HamJet.Protocols.BaseProtocol;
using HamJet.Models.SystemModels.AVX3.Diagnostics;
using HamJet.Types.HJTypes;
using HamJet.Models.Support;

namespace HamJet.Models.SystemModels.AVX3
{
    public class ACUControlNode : DualNetworkNode
    {
        ////////////////////////////////////////////////////////////////////////
        // Events
        ////////////////////////////////////////////////////////////////////////
        public event EventHandler<NodeSourcesUpdatedArgs> VesselControlInputReceivedHandler;
        public event EventHandler<NodeSourcesUpdatedArgs> AdvancedControlsSetpointStatusReceivedHandler;
        public event EventHandler<NodeSourcesUpdatedArgs> VesselVelocityFeedbackReceivedHandler;
        public event EventHandler<NodeSourcesUpdatedArgs> VesselOriginVelocityFeedbackReceivedHandler;
        public event EventHandler<NodeSourcesUpdatedArgs> VesselAccelerationFeedbackReceivedHandler;
        public event EventHandler<VesselAxisIndexedNodeSourcesUpdatedArgs> VesselControllerDetailsReceivedHandler;

        public event EventHandler<NodeSourcesUpdatedArgs> GPSStatusReceivedHandler;
        public event EventHandler<NodeSourcesUpdatedArgs> GeographicCoordinatesReceivedHandler;
        public event EventHandler<NodeSourcesUpdatedArgs> GPSVelocityFeedbackReceivedHandler;
        public event EventHandler<NodeSourcesUpdatedArgs> GPSToVesselOriginVelocityFeedbackReceivedHandler;
        public event EventHandler<NodeSourcesUpdatedArgs> NorthEastVelocityReceivedHandler;

        public event EventHandler<NodeSourcesUpdatedArgs> RollPitchYawAnglesReceivedHandler;
        public event EventHandler<NodeSourcesUpdatedArgs> RollPitchYawVelocitiesReceivedHandler;

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public ACUControlNode()
            : base()
        {
            // Properties

            this.Diagnostics = new ACUControlDiagnostics();

            // Faults
            base.Faults = new ACUControlFaults( this );

            // Measurements
            this.GPSCharacteristicsMeasurements = new GPSCharacteristicsMeasurements( this, (uint)PGNumber.PGNGPSCharacteristics );
            this.Measurements.Add( this.GPSCharacteristicsMeasurements );

            this.MaximumVelocityMeasurements = new MaximumVelocityMeasurements( this, (uint)PGNumber.PGNMaximumVelocityMeasurements );
            this.SurgeControllerCoefficientsMeasurements = new VesselDynamicsMeasurements( this, (uint)PGNumber.PGNAxisControllerCoefficients, VesselAxis.Surge );
            this.SwayControllerCoefficientsMeasurements = new VesselDynamicsMeasurements( this, (uint)PGNumber.PGNAxisControllerCoefficients, VesselAxis.Sway );
            this.YawControllerCoefficientsMeasurements = new VesselDynamicsMeasurements( this, (uint)PGNumber.PGNAxisControllerCoefficients, VesselAxis.Yaw );
            this.VesselKinematicsMeasurements = new VesselKinematicsMeasurements( this, (uint) PGNumber.PGNVesselKinematicsMeasurements );

            this.Measurements.Add( this.MaximumVelocityMeasurements );
            this.Measurements.Add( this.SurgeControllerCoefficientsMeasurements );
            this.Measurements.Add( this.SwayControllerCoefficientsMeasurements );
            this.Measurements.Add( this.YawControllerCoefficientsMeasurements );
            this.Measurements.Add( this.VesselKinematicsMeasurements );

            // Active Parameters

            // Sources
            this.VesselControlInputSurge = new NumericDataValue<PercentageBipolar, PercentageBipolar.Values>();
            this.VesselControlInputSway = new NumericDataValue<PercentageBipolar, PercentageBipolar.Values>();
            this.VesselControlInputYaw = new NumericDataValue<PercentageBipolar, PercentageBipolar.Values>();

            this.SetpointSurgeError = new NumericDataValue<DistanceLowBipolar, DistanceLowBipolar.Values>();
            this.SetpointSwayError = new NumericDataValue<DistanceLowBipolar, DistanceLowBipolar.Values>();
            this.SetpointHeadingError = new NumericDataValue<AngleDegreesBipolarShortish, AngleDegreesBipolarShortish.Values>();

            this.VesselVelocityFeedbackSurge = new NumericDataValue<VelocityBipolar, VelocityBipolar.Values>();
            this.VesselVelocityFeedbackSway = new NumericDataValue<VelocityBipolar, VelocityBipolar.Values>();
            this.VesselVelocityFeedbackYaw = new NumericDataValue<AngularVelocityBipolar, AngularVelocityBipolar.Values>();
            this.Heading = new NumericDataValue<AngleDegreesShortish, AngleDegreesShortish.Values>();

            this.VesselAccelerationFeedbackSurge = new NumericDataValue<AccelerationBipolar, AccelerationBipolar.Values>();
            this.VesselAccelerationFeedbackSway = new NumericDataValue<AccelerationBipolar, AccelerationBipolar.Values>();
            this.VesselAccelerationFeedbackHeave = new NumericDataValue<AccelerationBipolar, AccelerationBipolar.Values>();

            this.VesselControllerDetailsSurge = new LinearRateVesselControllerDetails();
            this.VesselControllerDetailsSway = new LinearRateVesselControllerDetails();
            this.VesselControllerDetailsYaw = new AngularRateVesselControllerDetails();

            this.FixStatus = new EnumDataValue<PositionFixStatus>();
            this.HDOP = new NumericDataValue<PercentageLowShort, PercentageLowShort.Values>();
            this.HeadingMode = new EnumDataValue<HeadingMode>();
            this.SatelliteCount = new NumericDataValue<CountShorter, CountShorter.Values>();

            this.Latitude = new NumericDataValue<AngleDegreesBipolarLong, AngleDegreesBipolarLong.Values>();
            this.Longitude = new NumericDataValue<AngleDegreesBipolarLong, AngleDegreesBipolarLong.Values>();

            this.RollAngle = new NumericDataValue<AngleRadiansBipolar, AngleRadiansBipolar.Values>();
            this.PitchAngle = new NumericDataValue<AngleRadiansBipolar, AngleRadiansBipolar.Values>();
            this.YawAngle = new NumericDataValue<AngleRadians, AngleRadians.Values>();

            this.GPSRollAngle = new NumericDataValue<AngleRadiansBipolar, AngleRadiansBipolar.Values>();
            this.GPSPitchAngle = new NumericDataValue<AngleRadiansBipolar, AngleRadiansBipolar.Values>();
            this.GPSYawAngle = new NumericDataValue<AngleRadians, AngleRadians.Values>();

            this.RollVelocity = new NumericDataValue<AngularVelocityBipolar, AngularVelocityBipolar.Values>();
            this.PitchVelocity = new NumericDataValue<AngularVelocityBipolar, AngularVelocityBipolar.Values>();
            this.YawVelocity = new NumericDataValue<AngularVelocityBipolar, AngularVelocityBipolar.Values>();

            this.GPSRollVelocity = new NumericDataValue<AngularVelocityBipolar, AngularVelocityBipolar.Values>();
            this.GPSPitchVelocity = new NumericDataValue<AngularVelocityBipolar, AngularVelocityBipolar.Values>();
            this.GPSYawVelocity = new NumericDataValue<AngularVelocityBipolar, AngularVelocityBipolar.Values>();

            this.NorthVelocity = new NumericDataValue<VelocityBipolar, VelocityBipolar.Values>();
            this.EastVelocity = new NumericDataValue<VelocityBipolar, VelocityBipolar.Values>();

            this.GPSVelocityFeedbackSurge = new NumericDataValue<VelocityBipolar, VelocityBipolar.Values>();
            this.GPSVelocityFeedbackSway = new NumericDataValue<VelocityBipolar, VelocityBipolar.Values>();
            this.GPSVelocityFeedbackYaw = new NumericDataValue<AngularVelocityBipolar, AngularVelocityBipolar.Values>();

            this.GPSToVesselOriginVelocityFeedbackSurge = new NumericDataValue<VelocityBipolar, VelocityBipolar.Values>();
            this.GPSToVesselOriginVelocityFeedbackSway = new NumericDataValue<VelocityBipolar, VelocityBipolar.Values>();
            this.GPSToVesselOriginVelocityFeedbackYaw = new NumericDataValue<AngularVelocityBipolar, AngularVelocityBipolar.Values>();

            this.VesselOriginVelocityFeedbackSurge = new NumericDataValue<VelocityBipolar, VelocityBipolar.Values>();
            this.VesselOriginVelocityFeedbackSway = new NumericDataValue<VelocityBipolar, VelocityBipolar.Values>();
            this.VesselOriginVelocityFeedbackYaw = new NumericDataValue<AngularVelocityBipolar, AngularVelocityBipolar.Values>();

            // Measurements
            this.StoredVesselThrustEnvelopes = new Collection<VesselThrustAllocationEnvelope>();
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////

        // Sources
        [XmlIgnore()]
        public NumericDataValue<PercentageBipolar, PercentageBipolar.Values> VesselControlInputSurge { get; private set; }

        [XmlIgnore()]
        public NumericDataValue<PercentageBipolar, PercentageBipolar.Values> VesselControlInputSway { get; private set; }

        [XmlIgnore()]
        public NumericDataValue<PercentageBipolar, PercentageBipolar.Values> VesselControlInputYaw { get; private set; }

        [XmlIgnore()]
        public NumericDataValue<DistanceLowBipolar, DistanceLowBipolar.Values> SetpointSurgeError { get; private set; }

        [XmlIgnore()]
        public NumericDataValue<DistanceLowBipolar, DistanceLowBipolar.Values> SetpointSwayError { get; private set; }

        [XmlIgnore()]
        public NumericDataValue<AngleDegreesBipolarShortish, AngleDegreesBipolarShortish.Values> SetpointHeadingError { get; private set; }

        [XmlIgnore()]
        public NumericDataValue<VelocityBipolar, VelocityBipolar.Values> VesselVelocityFeedbackSurge { get; private set; }

        [XmlIgnore()]
        public NumericDataValue<VelocityBipolar, VelocityBipolar.Values> VesselVelocityFeedbackSway { get; private set; }

        [XmlIgnore()]
        public NumericDataValue<AngularVelocityBipolar, AngularVelocityBipolar.Values>  VesselVelocityFeedbackYaw { get; private set; }

        [XmlIgnore()]
        public NumericDataValue<AngleDegreesShortish, AngleDegreesShortish.Values> Heading { get; private set; }

        [XmlIgnore()]
        public NumericDataValue<VelocityBipolar, VelocityBipolar.Values> VesselOriginVelocityFeedbackSurge { get; private set; }

        [XmlIgnore()]
        public NumericDataValue<VelocityBipolar, VelocityBipolar.Values> VesselOriginVelocityFeedbackSway { get; private set; }

        [XmlIgnore()]
        public NumericDataValue<AngularVelocityBipolar, AngularVelocityBipolar.Values> VesselOriginVelocityFeedbackYaw { get; private set; }

        [XmlIgnore()]
        public NumericDataValue<AccelerationBipolar, AccelerationBipolar.Values> VesselAccelerationFeedbackSurge { get; private set; }

        [XmlIgnore()]
        public NumericDataValue<AccelerationBipolar, AccelerationBipolar.Values> VesselAccelerationFeedbackSway { get; private set; }

        [XmlIgnore()]
        public NumericDataValue<AccelerationBipolar, AccelerationBipolar.Values> VesselAccelerationFeedbackHeave { get; private set; }

        // GPS Data
        [XmlIgnore()]
        public EnumDataValue<PositionFixStatus> FixStatus { get; private set; }

        [XmlIgnore()]
        public NumericDataValue<CountShorter, CountShorter.Values> SatelliteCount { get; private set; }

        [XmlIgnore()]
        public NumericDataValue<PercentageLowShort, PercentageLowShort.Values> HDOP { get; private set; }

        [XmlIgnore()]
        public EnumDataValue<HeadingMode> HeadingMode { get; private set; }

        [XmlIgnore()]
        public NumericDataValue<AngleDegreesBipolarLong, AngleDegreesBipolarLong.Values> Latitude { get; private set; }

        [XmlIgnore()]
        public NumericDataValue<AngleDegreesBipolarLong, AngleDegreesBipolarLong.Values> Longitude { get; private set; }

        [XmlIgnore()]
        public NumericDataValue<VelocityBipolar, VelocityBipolar.Values> GPSVelocityFeedbackSurge { get; private set; }

        [XmlIgnore()]
        public NumericDataValue<VelocityBipolar, VelocityBipolar.Values> GPSVelocityFeedbackSway { get; private set; }

        [XmlIgnore()]
        public NumericDataValue<AngularVelocityBipolar, AngularVelocityBipolar.Values> GPSVelocityFeedbackYaw { get; private set; }

        [XmlIgnore()]
        public NumericDataValue<VelocityBipolar, VelocityBipolar.Values> GPSToVesselOriginVelocityFeedbackSurge { get; private set; }

        [XmlIgnore()]
        public NumericDataValue<VelocityBipolar, VelocityBipolar.Values> GPSToVesselOriginVelocityFeedbackSway { get; private set; }

        [XmlIgnore()]
        public NumericDataValue<AngularVelocityBipolar, AngularVelocityBipolar.Values> GPSToVesselOriginVelocityFeedbackYaw { get; private set; }

        // IMU Data
        [XmlIgnore()]
        public NumericDataValue<AngleRadiansBipolar, AngleRadiansBipolar.Values> RollAngle { get; private set; }

        [XmlIgnore()]
        public NumericDataValue<AngleRadiansBipolar, AngleRadiansBipolar.Values> PitchAngle { get; private set; }

        [XmlIgnore()]
        public NumericDataValue<AngleRadians, AngleRadians.Values> YawAngle { get; private set; }

        [XmlIgnore()]
        public NumericDataValue<AngleRadiansBipolar, AngleRadiansBipolar.Values> GPSRollAngle { get; private set; }

        [XmlIgnore()]
        public NumericDataValue<AngleRadiansBipolar, AngleRadiansBipolar.Values> GPSPitchAngle { get; private set; }

        [XmlIgnore()]
        public NumericDataValue<AngleRadians, AngleRadians.Values> GPSYawAngle { get; private set; }

        [XmlIgnore()]
        public NumericDataValue<AngularVelocityBipolar, AngularVelocityBipolar.Values> RollVelocity { get; private set; }

        [XmlIgnore()]
        public NumericDataValue<AngularVelocityBipolar, AngularVelocityBipolar.Values> PitchVelocity { get; private set; }

        [XmlIgnore()]
        public NumericDataValue<AngularVelocityBipolar, AngularVelocityBipolar.Values> YawVelocity { get; private set; }

        [XmlIgnore()]
        public NumericDataValue<AngularVelocityBipolar, AngularVelocityBipolar.Values> GPSRollVelocity { get; private set; }

        [XmlIgnore()]
        public NumericDataValue<AngularVelocityBipolar, AngularVelocityBipolar.Values> GPSPitchVelocity { get; private set; }

        [XmlIgnore()]
        public NumericDataValue<AngularVelocityBipolar, AngularVelocityBipolar.Values> GPSYawVelocity { get; private set; }

        // Velocities
        [XmlIgnore()]
        public NumericDataValue<VelocityBipolar, VelocityBipolar.Values> NorthVelocity { get; private set; }

        [XmlIgnore()]
        public NumericDataValue<VelocityBipolar, VelocityBipolar.Values> EastVelocity { get; private set; }


        // Measurements
        [XmlIgnore()]
        public LinearRateVesselControllerDetails VesselControllerDetailsSurge { get; private set; }

        [XmlIgnore()]
        public LinearRateVesselControllerDetails VesselControllerDetailsSway { get; private set; }

        [XmlIgnore()]
        public AngularRateVesselControllerDetails VesselControllerDetailsYaw { get; private set; }


        //// Measurements
        [XmlElement("GPSCharacteristicsMeasurements")]
        public GPSCharacteristicsMeasurements GPSCharacteristicsMeasurements { get; set; }

        [XmlElement( "MaximumVelocityMeasurements" )]
        public MaximumVelocityMeasurements MaximumVelocityMeasurements { get; set; }

        [XmlElement( "SurgeControllerCoefficientsMeasurements" )]
        public VesselDynamicsMeasurements SurgeControllerCoefficientsMeasurements { get; set; }

        [XmlElement( "SwayControllerCoefficientsMeasurements" )]
        public VesselDynamicsMeasurements SwayControllerCoefficientsMeasurements { get; set; }

        [XmlElement( "YawControllerCoefficientsMeasurements" )]
        public VesselDynamicsMeasurements YawControllerCoefficientsMeasurements { get; set; }

        [XmlElement( "VesselKinematicsMeasurements" )]
        public VesselKinematicsMeasurements VesselKinematicsMeasurements { get; set; }

        // Stored Vessel Thrust Envelopes (per AllocationMethod)
        [XmlArray( "StoredVesselThrustEnvelopes" )]
        [XmlArrayItem( "StoredVesselThrustEnvelope" )]
        public Collection<VesselThrustAllocationEnvelope> StoredVesselThrustEnvelopes { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override void LinkToDataItems()
        {
            base.LinkToDataItems();

            this.MaximumVelocityMeasurements.Parent = this;

            this.SurgeControllerCoefficientsMeasurements.Parent = this;
            this.SwayControllerCoefficientsMeasurements.Parent = this;
            this.YawControllerCoefficientsMeasurements.Parent = this;
            this.VesselKinematicsMeasurements.Parent = this;

            // Vessel Thrust Allocation Envelopes
            foreach ( VesselThrustAllocationEnvelope envelope in this.StoredVesselThrustEnvelopes )
            {
                envelope.Parent = this;
            }
        }

        public NumericDataValue GetMaximumVelocityMeasurement( VesselAxis vesselAxis )
        {
            NumericDataValue maximumVelocityMeasurement = null;

            switch ( vesselAxis )
            {
                case VesselAxis.Sway:
                    maximumVelocityMeasurement = this.MaximumVelocityMeasurements.MaximumSwayVelocity;
                    break;
                case VesselAxis.Yaw:
                    maximumVelocityMeasurement = this.MaximumVelocityMeasurements.MaximumYawVelocity;
                    break;
                case VesselAxis.Surge:
                default:
                    break;
            }

            return maximumVelocityMeasurement;
        }

        public VesselDynamicsMeasurements GetVesselDynamicsMeasurements( VesselAxis vesselAxis )
        {
            VesselDynamicsMeasurements vesselDynamicsMeasurements = null;

            switch ( vesselAxis )
            {
                case VesselAxis.Surge:
                    vesselDynamicsMeasurements = this.SurgeControllerCoefficientsMeasurements;
                    break;
                case VesselAxis.Sway:
                    vesselDynamicsMeasurements = this.SwayControllerCoefficientsMeasurements;
                    break;
                case VesselAxis.Yaw:
                    vesselDynamicsMeasurements = this.YawControllerCoefficientsMeasurements;
                    break;
                default:
                    break;
            }

            return vesselDynamicsMeasurements;
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        protected override void ProcessMonitoredPG( NodeAddress sourceAddress, IParameterGroup parameterGroup )
        {
            if ( parameterGroup is VesselControlInput controlInput )
            {
                this.VesselControlInputSurge.AssignRetrievedValue( controlInput.Surge );
                this.VesselControlInputSway.AssignRetrievedValue( controlInput.Sway );
                this.VesselControlInputYaw.AssignRetrievedValue( controlInput.Yaw );

                this.SignalPropertyChanged( nameof(this.VesselControlInputSurge) );
                this.SignalPropertyChanged( nameof(this.VesselControlInputSway) );
                this.SignalPropertyChanged( nameof(this.VesselControlInputYaw) );

                this.VesselControlInputReceivedHandler?.Invoke( this, new NodeSourcesUpdatedArgs( (int) parameterGroup.TimeStamp ) );
            }
            else if ( parameterGroup is AdvancedControlsSetpointStatus advancedControlsSetpointStatus )
            {
                this.SetpointSurgeError.AssignRetrievedValue( advancedControlsSetpointStatus.SetpointErrorSurge );
                this.SetpointSwayError.AssignRetrievedValue( advancedControlsSetpointStatus.SetpointErrorSway );
                this.SetpointHeadingError.AssignRetrievedValue( advancedControlsSetpointStatus.SetpointErrorYaw );

                this.SignalPropertyChanged( nameof(this.SetpointSurgeError) );
                this.SignalPropertyChanged( nameof(this.SetpointSwayError) );
                this.SignalPropertyChanged( nameof(this.SetpointHeadingError) );

                this.AdvancedControlsSetpointStatusReceivedHandler?.Invoke( this, new NodeSourcesUpdatedArgs( (int) parameterGroup.TimeStamp )  );
            }
            else if ( parameterGroup is VesselVelocityFeedback vesselVelocityFeedback )
            {
                switch ( vesselVelocityFeedback.Reference )
                {
                case Types.AVX3Types.FrameReference.ControlledVesselOrigin:
                    this.VesselVelocityFeedbackSurge.AssignRetrievedValue( vesselVelocityFeedback.Surge );
                    this.VesselVelocityFeedbackSway.AssignRetrievedValue( vesselVelocityFeedback.Sway );
                    this.VesselVelocityFeedbackYaw.AssignRetrievedValue( vesselVelocityFeedback.Yaw );
                    this.Heading.AssignRetrievedValue( vesselVelocityFeedback.Heading );

                    this.SignalPropertyChanged( nameof( this.VesselVelocityFeedbackSurge ) );
                    this.SignalPropertyChanged( nameof( this.VesselVelocityFeedbackSway ) );
                    this.SignalPropertyChanged( nameof( this.VesselVelocityFeedbackYaw ) );
                    this.SignalPropertyChanged( nameof( this.Heading ) );

                    this.VesselVelocityFeedbackReceivedHandler?.Invoke( this, new NodeSourcesUpdatedArgs( (int)parameterGroup.TimeStamp ) );
                    break;

                case Types.AVX3Types.FrameReference.GPS:
                    this.GPSVelocityFeedbackSurge.AssignRetrievedValue( vesselVelocityFeedback.Surge );
                    this.GPSVelocityFeedbackSway.AssignRetrievedValue( vesselVelocityFeedback.Sway );
                    this.GPSVelocityFeedbackYaw.AssignRetrievedValue( vesselVelocityFeedback.Yaw );

                    this.SignalPropertyChanged( nameof( this.GPSVelocityFeedbackSurge ) );
                    this.SignalPropertyChanged( nameof( this.GPSVelocityFeedbackSway ) );
                    this.SignalPropertyChanged( nameof( this.GPSVelocityFeedbackYaw ) );

                    this.GPSVelocityFeedbackReceivedHandler?.Invoke( this, new NodeSourcesUpdatedArgs( (int)parameterGroup.TimeStamp ) );
                    break;

                case Types.AVX3Types.FrameReference.GPSToVesselOrigin:
                    this.GPSToVesselOriginVelocityFeedbackSurge.AssignRetrievedValue( vesselVelocityFeedback.Surge );
                    this.GPSToVesselOriginVelocityFeedbackSway.AssignRetrievedValue( vesselVelocityFeedback.Sway );
                    this.GPSToVesselOriginVelocityFeedbackYaw.AssignRetrievedValue( vesselVelocityFeedback.Yaw );

                    this.SignalPropertyChanged( nameof( this.GPSToVesselOriginVelocityFeedbackSurge ) );
                    this.SignalPropertyChanged( nameof( this.GPSToVesselOriginVelocityFeedbackSway ) );
                    this.SignalPropertyChanged( nameof( this.GPSToVesselOriginVelocityFeedbackYaw ) );

                    this.GPSToVesselOriginVelocityFeedbackReceivedHandler?.Invoke( this, new NodeSourcesUpdatedArgs( (int)parameterGroup.TimeStamp ) );
                    break;

                case Types.AVX3Types.FrameReference.VesselOrigin:
                    this.VesselOriginVelocityFeedbackSurge.AssignRetrievedValue( vesselVelocityFeedback.Surge );
                    this.VesselOriginVelocityFeedbackSway.AssignRetrievedValue( vesselVelocityFeedback.Sway );
                    this.VesselOriginVelocityFeedbackYaw.AssignRetrievedValue( vesselVelocityFeedback.Yaw );

                    this.SignalPropertyChanged( nameof( this.VesselOriginVelocityFeedbackSurge ) );
                    this.SignalPropertyChanged( nameof( this.VesselOriginVelocityFeedbackSway ) );
                    this.SignalPropertyChanged( nameof( this.VesselOriginVelocityFeedbackYaw ) );

                    this.VesselOriginVelocityFeedbackReceivedHandler?.Invoke( this, new NodeSourcesUpdatedArgs( (int)parameterGroup.TimeStamp ) );
                    break;
                }
            }
            else if ( parameterGroup is VesselAccelerationFeedback vesselAccelerationFeedback )
            {
                this.VesselAccelerationFeedbackSurge.AssignRetrievedValue( vesselAccelerationFeedback.Surge );
                this.VesselAccelerationFeedbackSway.AssignRetrievedValue( vesselAccelerationFeedback.Sway );
                this.VesselAccelerationFeedbackHeave.AssignRetrievedValue( vesselAccelerationFeedback.Heave );

                this.SignalPropertyChanged( nameof( this.VesselAccelerationFeedbackSurge ) );
                this.SignalPropertyChanged( nameof( this.VesselAccelerationFeedbackSway ) );
                this.SignalPropertyChanged( nameof( this.VesselAccelerationFeedbackHeave ) );

                this.VesselAccelerationFeedbackReceivedHandler?.Invoke( this, new NodeSourcesUpdatedArgs( (int)parameterGroup.TimeStamp ) );
            }
            else if ( parameterGroup is AdvancedControlsLinearRateVesselControllerDetails advancedControlsLinearVesselControllerDetails )
            {
                if ( ( advancedControlsLinearVesselControllerDetails.Axis == VesselAxis.Surge ) ||
                     ( advancedControlsLinearVesselControllerDetails.Axis == VesselAxis.Sway ) )
                {
                    var vesselControllerDetails = ( advancedControlsLinearVesselControllerDetails.Axis == VesselAxis.Surge ) ? this.VesselControllerDetailsSurge
                                                                                                                             : this.VesselControllerDetailsSway;
                    vesselControllerDetails.AssignPGValues( advancedControlsLinearVesselControllerDetails );

                    this.VesselControllerDetailsReceivedHandler?.Invoke( this, new VesselAxisIndexedNodeSourcesUpdatedArgs( advancedControlsLinearVesselControllerDetails.Axis,
                                                                                                                              (int) parameterGroup.TimeStamp ) );
                }
            }
            else if ( parameterGroup is AdvancedControlsAngularRateVesselControllerDetails advancedControlsAngularVesselControllerDetails )
            {
                if ( ( advancedControlsAngularVesselControllerDetails.Axis == VesselAxis.Yaw ) )
                {
                    this.VesselControllerDetailsYaw.AssignPGValues( advancedControlsAngularVesselControllerDetails );

                    this.VesselControllerDetailsReceivedHandler?.Invoke( this, new VesselAxisIndexedNodeSourcesUpdatedArgs( advancedControlsAngularVesselControllerDetails.Axis,
                                                                                                                              (int) parameterGroup.TimeStamp ) );
                }
            }
            else if ( parameterGroup is GPSStatus gpsStatus )
            {
                this.FixStatus.AssignRetrievedValue( gpsStatus.FixStatus );
                this.SatelliteCount.AssignRetrievedValue( gpsStatus.SatelliteCount );
                this.HDOP.AssignRetrievedValue( gpsStatus.HDOP );
                this.HeadingMode.AssignRetrievedValue( gpsStatus.HeadingMode );

                this.GPSStatusReceivedHandler?.Invoke( this, new NodeSourcesUpdatedArgs( (int)parameterGroup.TimeStamp ) );
            }
            else if ( parameterGroup is GeographicCoordinates geographicCoordinates )
            {

                this.Latitude.AssignRetrievedValue( geographicCoordinates.Latitude );
                this.Longitude.AssignRetrievedValue( geographicCoordinates.Longitude );

                this.GeographicCoordinatesReceivedHandler?.Invoke( this, new NodeSourcesUpdatedArgs( (int)parameterGroup.TimeStamp ) );
            }
            else if ( parameterGroup is RollPitchYawAngles rollPitchYawAngles )
            {
                this.RollAngle.AssignRetrievedValue( rollPitchYawAngles.Roll );
                this.PitchAngle.AssignRetrievedValue( rollPitchYawAngles.Pitch );
                this.YawAngle.AssignRetrievedValue( rollPitchYawAngles.Yaw );

                this.RollPitchYawAnglesReceivedHandler?.Invoke( this, new NodeSourcesUpdatedArgs( (int)parameterGroup.TimeStamp ) );
            }
            else if ( parameterGroup is RollPitchYawVelocities rollPitchYawVelocities )
            {
                this.RollVelocity.AssignRetrievedValue( rollPitchYawVelocities.Roll );
                this.PitchVelocity.AssignRetrievedValue( rollPitchYawVelocities.Pitch );
                this.YawVelocity.AssignRetrievedValue( rollPitchYawVelocities.Yaw );

                this.RollPitchYawVelocitiesReceivedHandler?.Invoke( this, new NodeSourcesUpdatedArgs( (int)parameterGroup.TimeStamp ) );
            }
            else if ( parameterGroup is NorthEastVelocity northEastVel )
            {
                this.NorthVelocity.AssignRetrievedValue( northEastVel.NorthVelocity );
                this.EastVelocity.AssignRetrievedValue( northEastVel.EastVelocity );

                this.NorthEastVelocityReceivedHandler?.Invoke( this, new NodeSourcesUpdatedArgs( (int)parameterGroup.TimeStamp ) );
            }
            else
            {
                base.ProcessMonitoredPG( sourceAddress, parameterGroup );
            }

        }
    }
}