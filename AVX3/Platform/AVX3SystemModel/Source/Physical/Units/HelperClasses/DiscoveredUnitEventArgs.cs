using System;

namespace HamJet.Models.SystemModels.AVX3
{
    public class DiscoveredUnitEventArgs : EventArgs
    {
        public DiscoveredUnitEventArgs( DiscoveredUnit discoveredUnit )
        {
            this.DiscoveredUnit = discoveredUnit;
        }

        public DiscoveredUnit DiscoveredUnit { get; set; }
    }
}
