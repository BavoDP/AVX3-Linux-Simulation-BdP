
using System;

namespace HamJet.Models.Support.VesselProjects
{
    [Flags]
    public enum UserInputDependencies
    {
        None = 0,
        Creation = 1 << 0,
        PredicaAnalysis = 1 << 1,
        AdvancedControlAnalysis = 1 << 2,
        Quoting = 1 << 3,
        Ordering = 1 << 4,
        Commissioning = 1 << 5,
        All = Creation | PredicaAnalysis | AdvancedControlAnalysis | Quoting | Ordering | Commissioning
    }
}
