using HamJet.Models.Support;
using HamJet.Types.HJTypes;
using System;
using System.Collections.Generic;
using System.Xml.Serialization;

namespace HamJet.Models.SystemModels.AVX3
{
    public class BowThrusterInterface : SystemFunction
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public BowThrusterInterface()
        {
            this.Location = InputTarget.None;
            this.Index = UInt32.MaxValue;

            this.HydraulicOilPumpIsFitted = new BooleanDataValue( false );
            this.HydraulicOilPumpInterface = new HydraulicOilPumpInterface();
            this.DeployOutputIsFitted = new BooleanDataValue( true );
            this.FaultInputIsFitted = new BooleanDataValue( false );
            this.ShaftSpeedInputIsFitted = new BooleanDataValue( false );
            this.IsAvailableInputIsFitted = new BooleanDataValue( false );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////

        // AVX3Types.InputTarget is use instead of PropulsionLineLocation.
        // We only need Port, Starboard, Centre and None
        [XmlElement( "Location" )]
        public InputTarget Location { get; set; }

        [XmlElement( "Index" )]
        public UInt32 Index { get; set; }

        [XmlElement( "HydraulicOilPumpIsFitted" )]
        public BooleanDataValue HydraulicOilPumpIsFitted { get; set; }

        [XmlElement( "HydraulicOilPumpInterface" )]
        public HydraulicOilPumpInterface HydraulicOilPumpInterface { get; set; }

        [XmlElement( "DeployOutputIsFitted" )]
        public BooleanDataValue DeployOutputIsFitted { get; set; }

        [XmlElement( "FaultInputIsFitted" )]
        public BooleanDataValue FaultInputIsFitted { get; set; }

        [XmlElement( "ShaftSpeedInputIsFitted" )]
        public BooleanDataValue ShaftSpeedInputIsFitted { get; set; }

        [XmlElement( "IsAvailableInputIsFitted" )]
        public BooleanDataValue IsAvailableInputIsFitted { get; set; }

        // PENDING: BT - Support more than one Bow Thruster in the same location
        [XmlIgnore]
        public string Label => $"{this.Location}";

        [XmlIgnore]
        public override IEnumerable<UnitReference> ProviderReferences
        {
            get => base.ProviderReferences.CollateReferences( this.HydraulicOilPumpInterface );
        }
    }
}