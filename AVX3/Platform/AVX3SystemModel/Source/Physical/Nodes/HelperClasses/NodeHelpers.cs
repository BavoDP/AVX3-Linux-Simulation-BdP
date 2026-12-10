using System.Collections.ObjectModel;
using System.Linq;

using HamJet.Types.HJTypes;


namespace HamJet.Models.SystemModels.AVX3
{
    public static class NodeHelpers
    {
        public static VesselThrustAllocationEnvelope GetVesselThrustAllocationEnvelope( DiscoveredNode parent,
                                                                                        Collection<VesselThrustAllocationEnvelope> vesselThrustEnvelopes,
                                                                                        ControlAllocationMethod controlAllocationMethod,
                                                                                        SwayAllocationMethod swayAllocationMethod,
                                                                                        bool swayAllocationIsRelevant )
        {
            var envelope = vesselThrustEnvelopes.FirstOrDefault( env => ( env.ControlAllocationMethod == controlAllocationMethod ) &&
                                                                        ( !swayAllocationIsRelevant || ( env.SwayAllocationMethod == swayAllocationMethod ) ) );

            if ( envelope == default )
            {
                envelope = new VesselThrustAllocationEnvelope( parent, swayAllocationIsRelevant )
                {
                    ControlAllocationMethod = controlAllocationMethod,
                    SwayAllocationMethod = swayAllocationMethod
                };
                vesselThrustEnvelopes.Add( envelope );
            }

            return envelope;
        }
    }
}
