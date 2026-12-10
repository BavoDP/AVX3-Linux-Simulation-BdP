using System;
using System.Xml.Serialization;
using System.Collections.Generic;

using HamJet.Types.HJTypes;
using HamJet.Models.Support;
using HamJet.Diagnostics.App;
// PENDING CAP - Delete file, these are now PG parameters
namespace HamJet.Models.SystemModels.AVX3
{
    public class PropulsionLineControlParameters
    {
        private const bool _Trace = true;

        private static bool _defaultForceEngineIdleOnEntryToBackupOrLocal;
        private static bool _defaultForceEngineDisengageOnEntryToBackupOrLocal;
        private static bool _defaultForceEngineDisengageOnExitFromBackupOrLocal;
        private static bool _defaultThrottleShutdownOnLossOfJetControl;
        private static bool _defaultAllowRemoteJetControlDuringThrottleShutdown;
        // Default Effective Range of Vessel Idle Throttle Adjustment is the original 0-25 %
        // Refer: "\\HAMCTL\Information Libraries\Activities Library\Asset Activities\Control Systems\AVX3\Development\Design
        //              \2016-04 Node Application Architecture\Work\Adjustments\AVX Adjustments Summary.xlsx
        private static PercentageShort _defaultMaximumIdleThrottleAdjustment;
        private static PercentageShort _defaultAdvancedControlIdleThrottleLimit;
        private static PercentageShort _defaultAdvancedControlIdleThrottleJack;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public PropulsionLineControlParameters()
        {
            SetDefaultValues();
            this.ForceEngineIdleOnEntryToBackupOrLocal = new BooleanDataValue( _defaultForceEngineIdleOnEntryToBackupOrLocal );
            this.ForceEngineDisengageOnEntryToBackupOrLocal = new BooleanDataValue( _defaultForceEngineDisengageOnEntryToBackupOrLocal );
            this.ForceEngineDisengageOnExitFromBackupOrLocal = new BooleanDataValue( _defaultForceEngineDisengageOnExitFromBackupOrLocal );
            this.ThrottleShutdownOnLossOfJetControl = new BooleanDataValue( _defaultThrottleShutdownOnLossOfJetControl );
            this.AllowRemoteJetControlDuringThrottleShutdown = new BooleanDataValue( _defaultAllowRemoteJetControlDuringThrottleShutdown );
            this.MaximumIdleThrottleAdjustment = new NumericDataValue<PercentageShort, PercentageShort.Values>( _defaultMaximumIdleThrottleAdjustment );
            this.AdvancedControlIdleThrottleLimit = new NumericDataValue<PercentageShort, PercentageShort.Values>( _defaultAdvancedControlIdleThrottleLimit );
            this.AdvancedControlIdleThrottleJack = new NumericDataValue<PercentageShort, PercentageShort.Values>( _defaultAdvancedControlIdleThrottleJack );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////

        [XmlElement( "ForceEngineIdleOnEntryToBackupOrLocal" )]
        public BooleanDataValue ForceEngineIdleOnEntryToBackupOrLocal { get; set; }

        [XmlElement( "ForceEngineDisengageOnEntryToBackupOrLocal" )]
        public BooleanDataValue ForceEngineDisengageOnEntryToBackupOrLocal { get; set; }

        [XmlElement( "ForceEngineDisengageOnExitFromBackupOrLocal" )]
        public BooleanDataValue ForceEngineDisengageOnExitFromBackupOrLocal { get; set; }

        [XmlElement( "ThrottleShutdownOnLossOfJetControl" )]
        public BooleanDataValue ThrottleShutdownOnLossOfJetControl { get; set; }

        [XmlElement( "AllowRemoteJetControlDuringThrottleShutdown" )]
        public BooleanDataValue AllowRemoteJetControlDuringThrottleShutdown { get; set; }

        [XmlElement( "MaximumIdleThrottleAdjustment" )]
        public NumericDataValue<PercentageShort, PercentageShort.Values> MaximumIdleThrottleAdjustment { get; set; }

        [XmlElement( "AdvancedControlIdleThrottleLimit" )]
        public NumericDataValue<PercentageShort, PercentageShort.Values> AdvancedControlIdleThrottleLimit { get; set; }

        [XmlElement( "AdvancedControlIdleThrottleJack" )]
        public NumericDataValue<PercentageShort, PercentageShort.Values> AdvancedControlIdleThrottleJack { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void UpdateDefaultedParameters()
        {
            if ( this.ForceEngineIdleOnEntryToBackupOrLocal.IsBooleanDefault )
            {
                this.ForceEngineIdleOnEntryToBackupOrLocal.AssignDefaultValue( _defaultForceEngineIdleOnEntryToBackupOrLocal );
            }
            if ( this.ForceEngineDisengageOnEntryToBackupOrLocal.IsBooleanDefault )
            {
                this.ForceEngineDisengageOnEntryToBackupOrLocal.AssignDefaultValue( _defaultForceEngineDisengageOnEntryToBackupOrLocal );
            }
            if ( this.ForceEngineDisengageOnExitFromBackupOrLocal.IsBooleanDefault )
            {
                this.ForceEngineDisengageOnExitFromBackupOrLocal.AssignDefaultValue( _defaultForceEngineDisengageOnExitFromBackupOrLocal );
            }
            if ( this.ThrottleShutdownOnLossOfJetControl.IsBooleanDefault )
            {
                this.ThrottleShutdownOnLossOfJetControl.AssignDefaultValue( _defaultThrottleShutdownOnLossOfJetControl );
            }
            if ( this.AllowRemoteJetControlDuringThrottleShutdown.IsBooleanDefault )
            {
                this.AllowRemoteJetControlDuringThrottleShutdown.AssignDefaultValue( _defaultAllowRemoteJetControlDuringThrottleShutdown );
            }
            if ( this.MaximumIdleThrottleAdjustment.IsNumericTypeDefault )
            {
                this.MaximumIdleThrottleAdjustment.AssignDefaultValue( _defaultMaximumIdleThrottleAdjustment );
            }

            if ( this.AdvancedControlIdleThrottleLimit.IsNumericTypeDefault )
            {
                this.AdvancedControlIdleThrottleLimit.AssignDefaultValue( _defaultAdvancedControlIdleThrottleLimit );
            }

            if ( this.AdvancedControlIdleThrottleJack.IsNumericTypeDefault )
            {
                this.AdvancedControlIdleThrottleJack.AssignDefaultValue( _defaultAdvancedControlIdleThrottleJack );
            }
        }

        public List<SystemParameterPair> PairWith( PropulsionLineControlParameters parameters )
        {
            string heading = "Propulsion Line";

            var parameterPairs = new List<SystemParameterPair>
                {
                    new SystemParameterPair( "Force Engine Idle On Entry To Backup Or Local",
                                                         this.ForceEngineIdleOnEntryToBackupOrLocal,
                                                         parameters.ForceEngineIdleOnEntryToBackupOrLocal,
                                                         heading ),

                    new SystemParameterPair( "Force Engine Disengage On Entry To Backup Or Local",
                                                         this.ForceEngineDisengageOnEntryToBackupOrLocal,
                                                         parameters.ForceEngineDisengageOnEntryToBackupOrLocal ),

                    new SystemParameterPair( "Force Engine Disengage On Exit From Backup Or Local",
                                                         this.ForceEngineDisengageOnExitFromBackupOrLocal,
                                                         parameters.ForceEngineDisengageOnExitFromBackupOrLocal ),

                    new SystemParameterPair( "Throttle Shutdown On Loss Of Jet Control",
                                                         this.ThrottleShutdownOnLossOfJetControl,
                                                         parameters.ThrottleShutdownOnLossOfJetControl ),

                    new SystemParameterPair( "Allow Remote Jet Control During Throttle Shutdown",
                                                         this.AllowRemoteJetControlDuringThrottleShutdown,
                                                         parameters.AllowRemoteJetControlDuringThrottleShutdown ),

                    new SystemParameterPair( "Maximum Idle Throttle Adjustment",
                                             this.MaximumIdleThrottleAdjustment,
                                             parameters.MaximumIdleThrottleAdjustment ),

                    new SystemParameterPair( "Advanced Controls Idle Throttle Limit",
                                             this.AdvancedControlIdleThrottleLimit,
                                             parameters.AdvancedControlIdleThrottleLimit ),

                    new SystemParameterPair( "Advanced Control Idle Throttle Jack",
                                             this.AdvancedControlIdleThrottleJack,
                                             parameters.AdvancedControlIdleThrottleJack ),
                };

            return parameterPairs;
        }

        private static void SetDefaultValues( )
        {
            _defaultForceEngineIdleOnEntryToBackupOrLocal = ParameterDefaults.BooleanDefault( "VesselWidePropulsionLineControl", "ForceEngineIdleOnEntryToBackupOrLocal" );

            _defaultForceEngineDisengageOnEntryToBackupOrLocal = ParameterDefaults.BooleanDefault( "VesselWidePropulsionLineControl", "ForceEngineDisengageOnEntryToBackupOrLocal" );

            _defaultForceEngineDisengageOnExitFromBackupOrLocal = ParameterDefaults.BooleanDefault( "VesselWidePropulsionLineControl", "ForceEngineDisengageOnExitFromBackupOrLocal" );

            _defaultThrottleShutdownOnLossOfJetControl = ParameterDefaults.BooleanDefault( "VesselWidePropulsionLineControl", "ThrottleShutdownOnLossOfJetControl" );

            _defaultAllowRemoteJetControlDuringThrottleShutdown = ParameterDefaults.BooleanDefault( "VesselWidePropulsionLineControl", "AllowRemoteJetControlDuringThrottleShutdown" );

            _defaultMaximumIdleThrottleAdjustment = (PercentageShort)ParameterDefaults.NumericDefault<PercentageShort, PercentageShort.Values>( "VesselControl", "MaximumIdleThrottleAdjustment" );

            _defaultAdvancedControlIdleThrottleLimit = (PercentageShort)ParameterDefaults.NumericDefault<PercentageShort, PercentageShort.Values>( "VesselControl", "AdvancedControlIdleThrottleLimit" );

            _defaultAdvancedControlIdleThrottleJack = (PercentageShort)ParameterDefaults.NumericDefault<PercentageShort, PercentageShort.Values>( "VesselControl", "AdvancedControlIdleThrottleJack" );
        }
    }
}