using System;
using System.Xml.Serialization;
using HamJet.Diagnostics.App;
using HamJet.Models.Support;


namespace HamJet.Models.SystemModels.AVX3
{
    public class ControlParameters
    {
        private const bool _Trace = true;

        private static bool _defaultSDUBackupIsFitted;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public ControlParameters()
        {
            SetDefaultValues();
            this.ControlRampParameters = new ControlRampParameters();
            this.StandardControlParameters = new StandardControlParameters();
            this.ThreeAxisControlParameters = new ThreeAxisControlParameters();
            this.AdvancedControlParameters = new AdvancedControlParameters();
            this.AutopilotParameters = new AutopilotParameters();
            this.BackupControlParameters = new BackupControlParameters();
            this.GearboxControlParameters = new GearboxControlParameters();
            this.PropulsionLineControlParameters = new PropulsionLineControlParameters();
            this.BatteryControlParameters = new BatteryControlParameters();
            this.DCLinkControlParameters = new DCLinkControlParameters();
            this.ElectricMachineControlParameters = new ElectricMachineControlParameters();
            this.SDUBackupIsFitted = new BooleanDataValue(_defaultSDUBackupIsFitted);
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////

        [XmlElement( "ControlRampParameters" )]
        public ControlRampParameters ControlRampParameters { get; set; }

        [XmlElement( "StandardControlParameters" )]
        public StandardControlParameters StandardControlParameters { get; set; }

        [XmlElement( "ThreeAxisControlParameters" )]
        public ThreeAxisControlParameters ThreeAxisControlParameters { get; set; }

        [XmlElement( "AdvancedControlParameters" )]
        public AdvancedControlParameters AdvancedControlParameters { get; set; }

        [XmlElement( "AutopilotParameters" )]
        public AutopilotParameters AutopilotParameters { get; set; }

        [XmlElement( "BackupControlParameters" )]
        public BackupControlParameters BackupControlParameters { get; set; }

        [XmlElement( "GearboxControlParameters" )]
        public GearboxControlParameters GearboxControlParameters { get; set; }

        [XmlElement( "PropulsionLineControlParameters" )]
        public PropulsionLineControlParameters PropulsionLineControlParameters { get; set; }

        [XmlElement( "BatteryControlParameters" )]
        public BatteryControlParameters BatteryControlParameters { get; set; }

        [XmlElement( "DCLinkControlParameters" )]
        public DCLinkControlParameters DCLinkControlParameters { get; set; }

        [XmlElement( "ElectricMachineControlParameters" )]
        public ElectricMachineControlParameters ElectricMachineControlParameters { get; set; }

        [XmlElement( "SDUBackupIsFitted" )]
        public BooleanDataValue SDUBackupIsFitted { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void UpdateDefaultedParameters()
        {
            this.ControlRampParameters.UpdateDefaultedParameters();
            this.StandardControlParameters.UpdateDefaultedParameters();
            this.ThreeAxisControlParameters.UpdateDefaultedParameters();
            this.AdvancedControlParameters.UpdateDefaultedParameters();
            this.AutopilotParameters.UpdateDefaultedParameters();
            this.BackupControlParameters.UpdateDefaultedParameters();
            this.GearboxControlParameters.UpdateDefaultedParameters();
            this.PropulsionLineControlParameters.UpdateDefaultedParameters();
            this.BatteryControlParameters.UpdateDefaultedParameters();
            this.DCLinkControlParameters.UpdateDefaultedParameters();
            this.ElectricMachineControlParameters.UpdateDefaultedParameters();

            if ( this.SDUBackupIsFitted.IsBooleanDefault )
            {
                this.SDUBackupIsFitted.AssignDefaultValue( _defaultSDUBackupIsFitted );
            }
        }

        public void SetDefaultValues( )
        {
            _defaultSDUBackupIsFitted = ParameterDefaults.BooleanPropertyDefault( "SDUBackupIsFitted" );
        }
    }
}

