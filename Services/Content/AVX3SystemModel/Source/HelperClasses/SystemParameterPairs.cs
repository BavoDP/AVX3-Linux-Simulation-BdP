using System;
using System.Collections.Generic;

using HamJet.Types.HJTypes;

namespace HamJet.Models.SystemModels.AVX3
{
    public class SystemParameterPairs
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public SystemParameterPairs()
        {
            this.VesselParameters = new List<SystemParameterPair>();
            this.StandardControlParameters = new List<SystemParameterPair>();
            this.AutopilotControlParameters = new List<SystemParameterPair>();
            this.ThreeAxisControlParameters = new List<SystemParameterPair>();
            this.AdvancedControlParameters = new List<SystemParameterPair>();
            this.ElectricalSystemInterfaceParameters = new List<SystemParameterPair>();
            this.VoyageDataRecorderInterfaceParameters = new List<SystemParameterPair>();
            this.OtherParameters = new List<SystemParameterPair>();
            this.PropulsionLineParameters = new Dictionary<PropulsionLineLocation, List<SystemParameterPair>>();
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public List<SystemParameterPair> VesselParameters { get; private set; }

        public List<SystemParameterPair> StandardControlParameters { get; private set; }

        public List<SystemParameterPair> AutopilotControlParameters { get; private set; }

        public List<SystemParameterPair> ThreeAxisControlParameters { get; private set; }

        public List<SystemParameterPair> AdvancedControlParameters { get; private set; }

        public List<SystemParameterPair> VoyageDataRecorderInterfaceParameters { get; private set; }

        public List<SystemParameterPair> ElectricalSystemInterfaceParameters { get; private set; }

        public List<SystemParameterPair> OtherParameters { get; private set; }

        public Dictionary<PropulsionLineLocation, List<SystemParameterPair>> PropulsionLineParameters { get; private set; }
    }
}
