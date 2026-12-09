using System;
using HamJet.Models.Support;

namespace HamJet.Models.Simulation
{
    public class VesselSim
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public VesselSim()
        {
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public Guid Identifier { get; set; }

        public VesselSimEnvironment Environment { get; set; }

        public ProgramGroupModel Groups { get; set; }

        public string VesselName { get; set; }

        public ModelItem LayoutMap { get; set; }

        public bool Saved { get; set; }
    }
}
