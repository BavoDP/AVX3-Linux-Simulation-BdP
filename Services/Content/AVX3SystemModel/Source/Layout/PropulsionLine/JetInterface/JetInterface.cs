using System;
using System.Xml.Serialization;
using System.Linq;
using HamJet.Models.Support;
using System.Collections.Generic;

namespace HamJet.Models.SystemModels.AVX3
{
    public class JetInterface : SystemFunction
    {
        // A Jet Interface consists of:
        //     Optional Shaft Speed Input
        //     Optional Steering Nozzle Interface
        //     Optional Reverse Duct Interface
        //     Optional Trim Nozzle Interface
        //     Optional Hydraulic Pump Interface
        //     Optional Auxiliary Hydraulic Pump Interface
        //     Optional Bearing Temperature Input (measured through jet housing)
        //     Optional Bearing Oil Pump Interface
        //     Optional Forced-Water Lubrication Pump Interface
        //

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public JetInterface()
        {
            // Need to create all the interfaces even though they are not fitted 
            // so that they are available for Static Data Setters to access.
            this.ShaftSpeedInputIsFitted = new BooleanDataValue( false );

            this.BearingTemperatureInputIsFitted = new BooleanDataValue( false );
            this.BearingOilLevelInputIsFitted = new BooleanDataValue( false );

            this.SteeringNozzleIsFitted = new BooleanDataValue( false );
            this.SteeringNozzleInterface = new SteeringNozzleInterface();

            this.ReverseDuctIsFitted = new BooleanDataValue( false );
            this.ReverseDuctInterface = new ReverseDuctInterface();

            this.TrimNozzleIsFitted = new BooleanDataValue( false );
            this.TrimNozzleInterface = new TrimNozzleInterface();

            this.HydraulicOilPumpIsFitted = new BooleanDataValue( false );
            this.HydraulicOilPumpInterface = new HydraulicOilPumpInterface();

            this.BearingOilPumpIsFitted = new BooleanDataValue( false );
            this.BearingOilPumpInterface = new BearingOilPumpInterface();

            this.AuxiliaryHydraulicOilPumpIsFitted = new BooleanDataValue( false );
            this.AuxiliaryHydraulicOilPumpInterface = new AuxiliaryHydraulicOilPumpInterface();

            this.ForcedWaterLubricationPumpIsFitted = new BooleanDataValue( false );
            this.ForcedWaterLubricationPumpInterface = new ForcedWaterLubricationPumpInterface();
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlElement( "ShaftSpeedInputIsFitted" )]
        public BooleanDataValue ShaftSpeedInputIsFitted { get; set; }

        [XmlElement( "SteeringNozzleIsFitted" )]
        public BooleanDataValue SteeringNozzleIsFitted { get; set; }

        [XmlElement( "SteeringNozzleInterface" )]
        public SteeringNozzleInterface SteeringNozzleInterface { get; set; }

        [XmlElement( "ReverseDuctIsFitted" )]
        public BooleanDataValue ReverseDuctIsFitted { get; set; }

        [XmlElement( "ReverseDuctInterface" )]
        public ReverseDuctInterface ReverseDuctInterface { get; set; }

        [XmlElement( "TrimNozzleIsFitted" )]
        public BooleanDataValue TrimNozzleIsFitted { get; set; }

        [XmlElement( "TrimNozzleInterface" )]
        public TrimNozzleInterface TrimNozzleInterface { get; set; }

        [XmlElement( "HydraulicOilPumpIsFitted" )]
        public BooleanDataValue HydraulicOilPumpIsFitted { get; set; }

        [XmlElement( "HydraulicOilPumpInterface" )]
        public HydraulicOilPumpInterface HydraulicOilPumpInterface { get; set; }

        [XmlElement( "AuxiliaryHydraulicOilPumpIsFitted" )]
        public BooleanDataValue AuxiliaryHydraulicOilPumpIsFitted { get; set; }

        [XmlElement( "AuxiliaryHydraulicOilPumpInterface" )]
        public AuxiliaryHydraulicOilPumpInterface AuxiliaryHydraulicOilPumpInterface { get; set; }

        [XmlElement( "BearingTemperatureInputIsFitted" )]
        public BooleanDataValue BearingTemperatureInputIsFitted { get; set; }

        [XmlElement( "BearingOilLevelInputIsFitted" )]
        public BooleanDataValue BearingOilLevelInputIsFitted { get; set; }

        [XmlElement( "BearingOilPumpIsFitted" )]
        public BooleanDataValue BearingOilPumpIsFitted { get; set; }

        [XmlElement( "BearingOilPumpInterface" )]
        public BearingOilPumpInterface BearingOilPumpInterface { get; set; }

        [XmlElement( "ForcedWaterLubricationPumpIsFitted" )]
        public BooleanDataValue ForcedWaterLubricationPumpIsFitted { get; set; }

        [XmlElement( "ForcedWaterLubricationPumpInterface" )]
        public ForcedWaterLubricationPumpInterface ForcedWaterLubricationPumpInterface { get; set; }

        [XmlIgnore()]
        public PropulsionLine ParentPropulsionLine { get; set; }

        ////////////////////////////////////////////////////////////////////////
        // Public
        ////////////////////////////////////////////////////////////////////////

        [XmlIgnore]
        public override IEnumerable<UnitReference> ProviderReferences
        {
            get => base.ProviderReferences.CollateReferences( this.SteeringNozzleInterface )
                                          .CollateReferences( this.ReverseDuctInterface )
                                          .CollateReferences( this.TrimNozzleInterface )
                                          .CollateReferences( this.HydraulicOilPumpInterface )
                                          .CollateReferences( this.AuxiliaryHydraulicOilPumpInterface )
                                          .CollateReferences( this.BearingOilPumpInterface )
                                          .CollateReferences( this.ForcedWaterLubricationPumpInterface );
        }

    }
}