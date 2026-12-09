using System.Xml;
using System.Xml.Serialization;
using System.Collections.ObjectModel;
using System.Collections.Generic;

using HamJet.Types.HJTypes;
using HamJet.Types.AVX3Types;
using HamJet.Models.Support;
using HamJet.Data.Utilities;
using HamJet.Diagnostics.App;
using System;

namespace HamJet.Models.SystemModels.AVX3
{
    public class VesselParameters
    {
        private const bool _Trace = true;

        private static LengthHigh _defaultWaterlineLength;
        private static VesselPropulsionType _DefaultPropulsionType = VesselPropulsionType.InternalCombustion;
        private static bool _defaultAllowHybridModeTransitionsAtSpeed;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public VesselParameters()
        {
            SetDefaultValues();
            this.GPSAntennaParametersCollection = new Collection<GPSAntennaParameters>();
            this.RTCMIsFitted = new BooleanDataValue( false );

            this.ExternalAHReferenceParametersCollection = new Collection<AHReferenceParameters>();
            this.AdvancedControllerAHReferenceParametersCollection = new Collection<AHReferenceParameters>();
            this.RemoteControllerAHReferenceParametersCollection = new Collection<AHReferenceParameters>();

            this.WaterlineLength = new NumericDataValue<LengthHigh, LengthHigh.Values>( _defaultWaterlineLength );
            this.PropulsionType = new EnumDataValue<VesselPropulsionType>( _DefaultPropulsionType );
            this.HybridGenerationModeIsFitted = new BooleanDataValue( false );
            this.ElectricalSystemFaultClearingIsFitted = new BooleanDataValue( false );
            this.HybridBoostModeIsFitted = new BooleanDataValue( false );
            this.HybridPowerModeDependsOnBatterySOC = new BooleanDataValue( false );
            this.HybridBoostModeRequiresButtonHold = new BooleanDataValue( false );
            this.AllowHybridModeTransitionsAtSpeed = new BooleanDataValue( _defaultAllowHybridModeTransitionsAtSpeed );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlArray( "GPSAntennaParametersCollection" )]
        [XmlArrayItem( "GPSAntennaParameters" )]
        public Collection<GPSAntennaParameters> GPSAntennaParametersCollection { get; set; }

        [XmlElement( "RTCMIsFitted" )]
        public BooleanDataValue RTCMIsFitted { get; set; }

        [XmlArray( "ExternalAHReferenceParametersCollection" )]
        [XmlArrayItem( "ExternalAHReferenceParameters" )]
        public Collection<AHReferenceParameters> ExternalAHReferenceParametersCollection { get; set; }

        [XmlArray( "AdvancedControllerAHReferenceParametersCollection" )]
        [XmlArrayItem( "AdvancedControllerAHReferenceParameters" )]
        public Collection<AHReferenceParameters> AdvancedControllerAHReferenceParametersCollection { get; set; }

        [XmlArray( "RemoteControllerAHReferenceParametersCollection" )]
        [XmlArrayItem( "RemoteControllerAHReferenceParameters" )]
        public Collection<AHReferenceParameters> RemoteControllerAHReferenceParametersCollection { get; set; }

        // PENDING CAP delete - now a PG parameter
        [XmlElement( "WaterlineLength" )]
        public NumericDataValue<LengthHigh, LengthHigh.Values> WaterlineLength { get; set; }

        [XmlElement( "PropulsionType" )]
        public EnumDataValue<VesselPropulsionType> PropulsionType { get; set; }

        [XmlElement( "HybridBoostModeIsFitted" )]
        public BooleanDataValue HybridBoostModeIsFitted { get; set; }

        [XmlElement( "HybridBoostModeRequiresButtonHold" )]
        public BooleanDataValue HybridBoostModeRequiresButtonHold { get; set; }

        [XmlElement( "HybridPowerModeDependsOnBatterySOC" )]
        public BooleanDataValue HybridPowerModeDependsOnBatterySOC { get; set; }

        [XmlElement( "HybridGenerationModeIsFitted" )]
        public BooleanDataValue HybridGenerationModeIsFitted { get; set; }

        [XmlElement( "ElectricalSystemFaultClearingIsFitted" )]
        public BooleanDataValue ElectricalSystemFaultClearingIsFitted { get; set; }

        [XmlElement( "AllowHybridModeTransitionsAtSpeed" )]
        public BooleanDataValue AllowHybridModeTransitionsAtSpeed { get; set; }

        [XmlIgnore()]
        public bool IsHybrid => this.PropulsionType.Value == VesselPropulsionType.ParallelHybrid ||
                                this.PropulsionType.Value == VesselPropulsionType.SeriesHybrid ||
                                this.PropulsionType.Value == VesselPropulsionType.ExternalHybrid;

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void UpdateDefaultedParameters()
        {
            foreach ( GPSAntennaParameters gpsAntennaParameters in this.GPSAntennaParametersCollection )
            {
                gpsAntennaParameters.UpdateDefaultedParameters();
            }

            if ( this.RTCMIsFitted.IsBooleanDefault )
            {
                this.RTCMIsFitted.AssignDefaultValue( false );
            }

            foreach ( AHReferenceParameters ahReferenceParameters in this.ExternalAHReferenceParametersCollection )
            {
                ahReferenceParameters.UpdateDefaultedParameters();
            }

            foreach ( AHReferenceParameters ahReferenceParameters in this.AdvancedControllerAHReferenceParametersCollection )
            {
                ahReferenceParameters.UpdateDefaultedParameters();
            }

            foreach ( AHReferenceParameters ahReferenceParameters in this.RemoteControllerAHReferenceParametersCollection )
            {
                ahReferenceParameters.UpdateDefaultedParameters();
            }

            if ( this.WaterlineLength.IsNumericTypeDefault )
            {
                this.WaterlineLength.AssignDefaultValue( _defaultWaterlineLength );
            }

            if ( this.PropulsionType.IsEnumDefault )
            {
                this.PropulsionType.AssignDefaultValue( _DefaultPropulsionType );
            }

            if ( this.HybridBoostModeIsFitted.IsBooleanDefault )
            {
                this.HybridBoostModeIsFitted.AssignDefaultValue( false );
            }

            if ( this.HybridGenerationModeIsFitted.IsBooleanDefault )
            {
                this.HybridGenerationModeIsFitted.AssignDefaultValue( false );
            }

            if ( this.ElectricalSystemFaultClearingIsFitted.IsBooleanDefault )
            {
                this.ElectricalSystemFaultClearingIsFitted.AssignDefaultValue( false );
            }

            if ( this.AllowHybridModeTransitionsAtSpeed.IsBooleanDefault )
            {
                this.AllowHybridModeTransitionsAtSpeed.AssignDefaultValue( _defaultAllowHybridModeTransitionsAtSpeed );
            }

        }

        public List<SystemParameterPair> PairWith( VesselParameters parameters, bool electricalSystemIsFitted )
        {
            var parameterPairs = new List<SystemParameterPair>();

            foreach ( GPSAntennaParameters gpsAntennaParameters in this.GPSAntennaParametersCollection )
            {
                GPSAntennaParameters gpsAntennaParametersToPairWith = parameters.GPSAntennaParameters( gpsAntennaParameters.GPSInterfaceIndex );

                if ( gpsAntennaParametersToPairWith != null )
                {
                    parameterPairs.AddRange( gpsAntennaParameters.PairWith( gpsAntennaParametersToPairWith ) );
                }
            }

            parameterPairs.Add( new SystemParameterPair( "RTCM Is Fitted", this.RTCMIsFitted, parameters.RTCMIsFitted ) );

            foreach ( AHReferenceParameters ahReferenceParameters in this.ExternalAHReferenceParametersCollection )
            {
            }

            foreach ( AHReferenceParameters ahReferenceParameters in this.AdvancedControllerAHReferenceParametersCollection )
            {
                AHReferenceParameters ahReferenceParametersToPairWith = parameters.AHReferenceParameters( ahReferenceParameters.Index );

                if ( ahReferenceParametersToPairWith != null )
                {
                    parameterPairs.AddRange( ahReferenceParameters.PairWith( ahReferenceParametersToPairWith ) );
                }
            }

            foreach ( AHReferenceParameters ahReferenceParameters in this.RemoteControllerAHReferenceParametersCollection )
            {
            }

            parameterPairs.Add( new SystemParameterPair( "Waterline Length", this.WaterlineLength, parameters.WaterlineLength, "Hull" ) );
            parameterPairs.Add( new SystemParameterPair( "Propulsion Type", this.PropulsionType, parameters.PropulsionType, "Propulsion Type" ) );
            if ( electricalSystemIsFitted )
            {
                parameterPairs.Add( new SystemParameterPair( "Allow Hybrid Mode Transitions At Speed", this.AllowHybridModeTransitionsAtSpeed, parameters.AllowHybridModeTransitionsAtSpeed ) );
            }

            return parameterPairs;
        }

        public GPSAntennaParameters GPSAntennaParameters( uint index )
        {
            GPSAntennaParameters parametersToFind = null;

            foreach ( GPSAntennaParameters gpsAntennaParameters in this.GPSAntennaParametersCollection )
            {
                if ( gpsAntennaParameters.GPSInterfaceIndex == index )
                {
                    parametersToFind = gpsAntennaParameters;
                    break;
                }
            }

            return parametersToFind;
        }

        public AHReferenceParameters AHReferenceParameters( uint index )
        {
            AHReferenceParameters parametersToFind = null;

            foreach ( AHReferenceParameters ahReferenceParameters in this.AdvancedControllerAHReferenceParametersCollection )
            {
                if ( ahReferenceParameters.Index == index )
                {
                    parametersToFind = ahReferenceParameters;
                    break;
                }
            }

            return parametersToFind;
        }

        private static void SetDefaultValues()
        {
            _defaultWaterlineLength = (LengthHigh)ParameterDefaults.NumericDefault<LengthHigh, LengthHigh.Values>( "AdvancedControl", "WaterlineLength" );

            _defaultAllowHybridModeTransitionsAtSpeed = ParameterDefaults.BooleanDefault( "HybridPropulsion", "AllowTransitionsAtSpeed" );
        }
    }
}

