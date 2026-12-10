using System;
using System.Xml.Serialization;

namespace HamJet.Models.SystemModels.CorvusESS
{
    public class Parameters
    {
        // The default parameters listed in this model were loosely derived from the Corvus Dolphin NG specs.
        // "\\hamsvrg1\Drawings_PDF\EHX\Corvus\347094_a 20008951_A-0_Dolphin NG Power ESS Integrator Manual Addendum.pdf"
        // With some missing details from
        // "F:\Batteries\CORVUS\Dolphin\Current Documents\1018220 RevB  CE_Dolphin_ TS_DOLPHIN_ Battery System Specification.pdf"
        //
        [XmlElement]
        public double MaximumCellVoltage { get; set; } = 4.2;
        [XmlElement]
        public double MinimumCellVoltage { get; set; } = 3.4;
        [XmlElement]
        public int NumberOfCellsInSeries { get; set; } = 12;
        [XmlElement]
        // The SOC corresponds to the maximum voltage
        public double MaximumSOC { get; set; } = 92;
        [XmlElement]
        // The SOC corresponds to the minimum voltage
        public double MinimumSOC { get; set; } = 20.0;
        [XmlElement]
        public double MaximumModuleDischargeCurrent { get; set; } = 235;
        [XmlElement]
        public double MaximumModuleChargeCurrent { get; set; } = 235;
        [XmlElement]
        // Unit is kWh
        public double ModuleEnergyCapacity { get; set; } = 6.5664;
        [XmlElement]
        // Modules per string
        public int ModuleCount { get; set; } = 14;
        [XmlElement]
        public double CellTemperatureNominal { get; set; } = 20.0;
        [XmlElement]
        public double CellBalanceNominal { get; set; } = 90;
        [XmlElement]
        public double StackInletTemperature { get; set; } = 20;
        [XmlElement]
        public double StackOutletTemperature { get; set; } = 22;
    }
}
