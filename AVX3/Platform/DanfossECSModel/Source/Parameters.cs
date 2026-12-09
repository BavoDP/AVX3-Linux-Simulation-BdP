using System;
using System.Xml.Serialization;

namespace HamJet.Models.SystemModels.DanfossECS
{
    public class Parameters
    {
        // All values are specified in SI base units: V, A, W, s
        // except Parameters specifically named as RPM.

        [XmlElement]
        public double DCLinkTargetVoltage { get; set; } = 750.0;

        [XmlElement]
        public double DCLinkCutoffVoltage { get; set; } = 670.0;

        [XmlElement]
        public double DCLinkUpVoltage { get; set; } = 700.0;

        [XmlElement]
        public double DCLinkDownVoltage { get; set; } = 350.0;

        [XmlElement]
        public double AvailableShoreChargingPower { get; set; } = 50_000;

        [XmlElement]
        public double AvailableGensetPower { get; set; } = 800_000;

        [XmlElement]
        public double MinimumGensetPower { get; set; } = 50_000;

        [XmlElement]
        public double GensetCooldownTime { get; set; } = 5;

        [XmlElement]
        public double NominalGensetEngineRPM { get; set; } = 1000;

        [XmlElement]
        public double IdleGensetEngineRPM { get; set; } = 200;

        [XmlElement]
        public double AvailableHotelLoadPower { get; set; } = 100_000;

        [XmlElement]
        public double MaximumPropulsionMachinePower { get; set; } = 500_000;
    }
}
