using System;

namespace HamJet.Models.SystemModels.AVX3
{
    public class DiscoveredBusEventArgs : EventArgs
    {
        public DiscoveredBusEventArgs( DiscoveredBus discoveredBus )
        {
            this.DiscoveredBus = discoveredBus;
        }

        public DiscoveredBus DiscoveredBus { get; set; }
    }
}
