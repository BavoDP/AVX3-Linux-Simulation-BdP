using System;
using System.Xml.Serialization;
using System.Collections.Generic;

using HamJet.Types.HJTypes;
using HamJet.Models.Support;
using System.Collections.ObjectModel;
using HamJet.Diagnostics.App;

namespace HamJet.Models.SystemModels.AVX3
{
    public class StandardControlParameters
    {
        private const bool _Trace = true;

        private static ValidatedUInt8 _defaultHelmWheelCurveId;
        private static ValidatedUInt8 _defaultHelmJoystickCurveId;
        private static ValidatedUInt8 _defaultHelmTillerCurveId;
        private static ValidatedUInt8 _defaultSteeringJoystickCurveId;
        private static Boolean _defaultBucketAssistedSteeringOn;
        private static PercentageShort _defaultLeverWidth;
        private static Boolean _defaultForceEngineIdleOnEntryToRemoteBackup;
        private static Boolean _defaultCentreDemandAllocationIsCalculated;
        private static PercentageShort _defaultCentreDemandAllocationBias;
        private static PercentageUnipolar _defaultCombinedLeverMaximumAsternThrottle;
        private static MixedLeverOrientation _defaultMixedLeverOrientation;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public StandardControlParameters()
        {
            SetDefaultValues();
            this.HelmWheelCurveId = new NumericDataValue<ValidatedUInt8, ValidatedUInt8.Values>( _defaultHelmWheelCurveId );
            this.HelmJoystickCurveId = new NumericDataValue<ValidatedUInt8, ValidatedUInt8.Values>( _defaultHelmJoystickCurveId );
            this.HelmTillerCurveId = new NumericDataValue<ValidatedUInt8, ValidatedUInt8.Values>( _defaultHelmTillerCurveId );
            this.SteeringJoystickCurveId = new NumericDataValue<ValidatedUInt8, ValidatedUInt8.Values>( _defaultSteeringJoystickCurveId );
            this.BucketAssistedSteeringOn = new BooleanDataValue( _defaultBucketAssistedSteeringOn );
            this.LeverWidth = new NumericDataValue<PercentageShort, PercentageShort.Values>( _defaultLeverWidth );
            this.ForceEngineIdleOnEntryToRemoteBackup = new BooleanDataValue( _defaultForceEngineIdleOnEntryToRemoteBackup );
            this.CentreDemandAllocationIsCalculated = new BooleanDataValue( _defaultCentreDemandAllocationIsCalculated );
            this.CentreDemandAllocationBias = new NumericDataValue<PercentageShort, PercentageShort.Values>( _defaultCentreDemandAllocationBias );
            this.CombinedLeverMaximumAsternThrottle = new NumericDataValue<PercentageUnipolar, PercentageUnipolar.Values>( _defaultCombinedLeverMaximumAsternThrottle );
            this.MixedLeverOrientation = new EnumDataValue<MixedLeverOrientation>( _defaultMixedLeverOrientation );
            this.ThrottleLeverCurve = new Collection<LeverCurvePoint>();
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        // PENDING CAP delete - now a PG parameter
        [XmlElement( "HelmWheelCurveId" )]
        public NumericDataValue<ValidatedUInt8, ValidatedUInt8.Values> HelmWheelCurveId { get; set; }

        // PENDING CAP delete - now a PG parameter
        [XmlElement( "HelmJoystickCurveId" )]
        public NumericDataValue<ValidatedUInt8, ValidatedUInt8.Values> HelmJoystickCurveId { get; set; }

        // PENDING CAP delete - now a PG parameter
        [XmlElement( "HelmTillerCurveId" )]
        public NumericDataValue<ValidatedUInt8, ValidatedUInt8.Values> HelmTillerCurveId { get; set; }

        // PENDING CAP delete - now a PG parameter
        [XmlElement( "SteeringJoystickCurveId" )]
        public NumericDataValue<ValidatedUInt8, ValidatedUInt8.Values> SteeringJoystickCurveId { get; set; }

        // PENDING CAP delete - now a PG parameter
        [XmlElement( "BucketAssistedSteeringOn" )]
        public BooleanDataValue BucketAssistedSteeringOn { get; set; }

        // PENDING: CombinedLeverMidpoint :: Ratio

        // PENDING CAP delete - now a PG parameter
        [XmlElement( "LeverWidth" )]
        public NumericDataValue<PercentageShort, PercentageShort.Values> LeverWidth { get; set; }

        // PENDING CAP delete - now a PG parameter
        [XmlElement( "ForceEngineIdleOnEntryToRemoteBackup" )]
        public BooleanDataValue ForceEngineIdleOnEntryToRemoteBackup { get; set; }

        // PENDING CAP delete - now a PG parameter
        [XmlElement( "CentreDemandAllocationIsCalculated" )]
        public BooleanDataValue CentreDemandAllocationIsCalculated { get; set; }

        // PENDING CAP delete - now a PG parameter
        [XmlElement( "CentreDemandAllocationBias" )]
        public NumericDataValue<PercentageShort, PercentageShort.Values> CentreDemandAllocationBias { get; set; }

        // PENDING CAP delete - now a PG parameter
        [XmlElement( "CombinedLeverMaximumAsternThrottle" )]
        public NumericDataValue<PercentageUnipolar, PercentageUnipolar.Values> CombinedLeverMaximumAsternThrottle { get; set; }

        // PENDING CAP delete - has been migrated to a property
        [XmlElement("MixedLeverOrientation")]
        public EnumDataValue<MixedLeverOrientation> MixedLeverOrientation { get; set; }

        [XmlArray( "ThrottleLeverCurve" )]
        [XmlArrayItem( "ThrottleLeverCurvePoint" )]
        public Collection<LeverCurvePoint> ThrottleLeverCurve { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void UpdateDefaultedParameters()
        {
            if ( this.HelmWheelCurveId.IsNumericTypeDefault )
            {
                this.HelmWheelCurveId.AssignDefaultValue( _defaultHelmWheelCurveId ); ;
            }

            if ( this.HelmJoystickCurveId.IsNumericTypeDefault )
            {
                this.HelmJoystickCurveId.AssignDefaultValue( _defaultHelmJoystickCurveId );
            }

            if ( this.HelmTillerCurveId.IsNumericTypeDefault )
            {
                this.HelmTillerCurveId.AssignDefaultValue( _defaultHelmTillerCurveId );
            }

            if ( this.SteeringJoystickCurveId.IsNumericTypeDefault )
            {
                this.SteeringJoystickCurveId.AssignDefaultValue( _defaultSteeringJoystickCurveId );
            }

            if ( this.BucketAssistedSteeringOn.IsBooleanDefault )
            {
                this.BucketAssistedSteeringOn.AssignDefaultValue( _defaultBucketAssistedSteeringOn );
            }

            if ( this.LeverWidth.IsNumericTypeDefault )
            {
                this.LeverWidth.AssignDefaultValue( _defaultLeverWidth );
            }

            if ( this.CentreDemandAllocationIsCalculated.IsBooleanDefault )
            {
                this.CentreDemandAllocationIsCalculated.AssignDefaultValue( _defaultCentreDemandAllocationIsCalculated );
            }

            if ( this.CentreDemandAllocationBias.IsNumericTypeDefault )
            {
                this.CentreDemandAllocationBias.AssignDefaultValue( _defaultCentreDemandAllocationBias );
            }

            if ( this.CombinedLeverMaximumAsternThrottle.IsNumericTypeDefault )
            {
                this.CombinedLeverMaximumAsternThrottle.AssignDefaultValue( _defaultCombinedLeverMaximumAsternThrottle );
            }

            if ( this.MixedLeverOrientation.IsDefault )
            {
                this.MixedLeverOrientation.AssignDefaultValue( _defaultMixedLeverOrientation );
            }

            if ( this.ForceEngineIdleOnEntryToRemoteBackup.IsDefault )
            {
                this.ForceEngineIdleOnEntryToRemoteBackup.AssignDefaultValue( _defaultForceEngineIdleOnEntryToRemoteBackup );
            }
        }

        public List<SystemParameterPair> PairWith( StandardControlParameters parameters, bool centrePropulsionLineIsFitted )
        {
            var parameterPairs = new List<SystemParameterPair>();

            if ( centrePropulsionLineIsFitted )
            {
                parameterPairs.Add( new SystemParameterPair( "AllocationIsCalculated",
                                                             this.CentreDemandAllocationIsCalculated,
                                                             parameters.CentreDemandAllocationIsCalculated,
                                                             "Centre Demand" ) );
                parameterPairs.Add( new SystemParameterPair( "AllocationBias",
                                                             this.CentreDemandAllocationBias,
                                                             parameters.CentreDemandAllocationBias ) );
            }
            parameterPairs.Add( new SystemParameterPair( "CombinedLeverMaximumAsternThrottle",
                                                         this.CombinedLeverMaximumAsternThrottle,
                                                         parameters.CombinedLeverMaximumAsternThrottle ) );

            return parameterPairs;
        }

        private static void SetDefaultValues( )
        {
            _defaultHelmWheelCurveId = (ValidatedUInt8)ParameterDefaults.NumericDefault<ValidatedUInt8, ValidatedUInt8.Values>( "StandardControl", "HelmWheelCurveId" );

            _defaultHelmJoystickCurveId = (ValidatedUInt8)ParameterDefaults.NumericDefault<ValidatedUInt8, ValidatedUInt8.Values>( "StandardControl", "HelmJoystickCurveId" );

            _defaultHelmTillerCurveId = (ValidatedUInt8)ParameterDefaults.NumericDefault<ValidatedUInt8, ValidatedUInt8.Values>( "StandardControl", "HelmTillerCurveId" );

            _defaultSteeringJoystickCurveId = (ValidatedUInt8)ParameterDefaults.NumericDefault<ValidatedUInt8, ValidatedUInt8.Values>( "StandardControl", "SteeringJoystickCurveId" );

            _defaultBucketAssistedSteeringOn = ParameterDefaults.BooleanDefault( "StandardControl", "BucketAssistedSteeringOn" );

            _defaultLeverWidth = (PercentageShort)ParameterDefaults.NumericDefault<PercentageShort, PercentageShort.Values>( "StandardControl", "LeverWidth" );

            _defaultForceEngineIdleOnEntryToRemoteBackup = ParameterDefaults.BooleanDefault( "StandardControl", "ForceEngineIdleOnEntryToRemoteBackup" );

            _defaultCentreDemandAllocationIsCalculated = ParameterDefaults.BooleanDefault( "StandardControl", "CentreDemandAllocationIsCalculated" );

            _defaultCentreDemandAllocationBias = (PercentageShort)ParameterDefaults.NumericDefault<PercentageShort, PercentageShort.Values>( "StandardControl", "CentreDemandAllocationBias" );

            _defaultCombinedLeverMaximumAsternThrottle = (PercentageUnipolar)ParameterDefaults.NumericDefault<PercentageUnipolar, PercentageUnipolar.Values>( "StandardControl", "CombinedLeverMaximumAsternThrottle" );

            _defaultMixedLeverOrientation = ParameterDefaults.EnumPropertyDefault<MixedLeverOrientation>( "MixedLeverOrientation" );
        }
    }
}