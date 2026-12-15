using System;
using System.Xml.Serialization;
using System.Linq;

using HamJet.Models.Support;

namespace HamJet.Models.SystemModels.AVX3
{
    public class JetInterfaceProviders
    {
        // A Jet Interface consists of:
        //     Optional Steering Nozzle Interface
        //     Optional Reverse Duct Interface
        //     Optional Trim Nozzle Interface
        //     Optional Hydraulic Pump Interface
        //     Optional Auxiliary Hydraulic Pump Interface
        //     Optional Bearing Oil Pump Interface
        //     Optional Forced-Water Lubrication Pump Interface
        //

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public JetInterfaceProviders()
        {
            this.JetInterfaceProvider = new IntegerDataValue( -1 );
            this.SteeringNozzleInterfaceProvider = new IntegerDataValue( -1 );
            this.ReverseDuctInterfaceProvider = new IntegerDataValue( -1 );
            this.TrimNozzleInterfaceProvider = new IntegerDataValue( -1 );
            this.HydraulicOilPumpInterfaceProvider = new IntegerDataValue( -1 );
            this.AuxiliaryHydraulicOilPumpInterfaceProvider = new IntegerDataValue( -1 );
            this.BearingOilPumpInterfaceProvider = new IntegerDataValue( -1 );
            this.ForcedWaterLubricationPumpInterfaceProvider = new IntegerDataValue( -1 );
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlElement( "JetInterfaceProvider" )]
        public IntegerDataValue JetInterfaceProvider { get; set; }

        [XmlElement( "SteeringNozzleInterfaceProvider" )]
        public IntegerDataValue SteeringNozzleInterfaceProvider { get; set; }

        [XmlElement( "ReverseDuctInterfaceProvider" )]
        public IntegerDataValue ReverseDuctInterfaceProvider { get; set; }

        [XmlElement( "TrimNozzleInterfaceProvider" )]
        public IntegerDataValue TrimNozzleInterfaceProvider { get; set; }

        [XmlElement( "HydraulicOilPumpInterfaceProvider" )]
        public IntegerDataValue HydraulicOilPumpInterfaceProvider { get; set; }

        [XmlElement( "AuxiliaryHydraulicOilPumpInterfaceProvider" )]
        public IntegerDataValue AuxiliaryHydraulicOilPumpInterfaceProvider { get; set; }

        [XmlElement( "BearingOilPumpInterfaceProvider" )]
        public IntegerDataValue BearingOilPumpInterfaceProvider { get; set; }

        [XmlElement( "ForcedWaterLubricationPumpInterfaceProvider" )]
        public IntegerDataValue ForcedWaterLubricationPumpInterfaceProvider { get; set; }

        ////////////////////////////////////////////////////////////////////////
        // Public
        ////////////////////////////////////////////////////////////////////////
        
        public int DistinctProviderCount()
        {
            long[] providers = { this.JetInterfaceProvider.Value,
                                 this.SteeringNozzleInterfaceProvider.Value,
                                 this.ReverseDuctInterfaceProvider.Value,
                                 this.TrimNozzleInterfaceProvider.Value,
                                 this.HydraulicOilPumpInterfaceProvider.Value,
                                 this.AuxiliaryHydraulicOilPumpInterfaceProvider.Value,
                                 this.BearingOilPumpInterfaceProvider.Value,
                                 this.ForcedWaterLubricationPumpInterfaceProvider.Value };

            return providers.Where( provider => provider >= 0 ).Distinct().Count();
        }
    }
}
