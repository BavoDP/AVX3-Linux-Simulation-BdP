using System.Xml.Serialization;

namespace HamJet.Models.SystemModels.AVX3
{
    public class EngineInterface : SystemFunction
    {
        // An Engine Interface consists of:
        //    Throttle Select Switch Primary State
        //    Primary Throttle Output
        //    Optional Secondary Throttle Output
        //    Optional Primary And Secondary Throttles Are Simultaneous
        //    Optional Throttle Select Is Wired To Increment Decrement (if false, wired to Primary/Secondary)
        //    Optional Engine StartInhibit Output
        //    Optional Engine State Input  (State and Speed Input are mutually exclusive as they are implemented on a single pin in AVX3)
        //    Optional Engine Speed Input
        //    Optional Engine Idle Output (forces the engine to idle)
        //    Optional Gearbox ShiftInhibit Input
        //

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public EngineInterface()
        {
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlIgnore()]
        public PropulsionLine ParentPropulsionLine { get; set; }
    }
}