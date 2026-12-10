/// A Fault Cache represents the overall state of the system with respect to many different error conditions.
/// Iterating through the Node Table repeatedly is very slow, however mostly we only care about whether a Fault is present anywhere in the System.
/// In some cases it is Control Station or Propulsion Line specific, however it never requires resolution down to the Node level.
/// Therefore it represents a significant time optimisation to collate all Faults (and some other special conditions)
/// to the least-specific granularity as possible, by iterating over a View of Nodes only once, and then re-using the cached information.
/// This does have a space trade-off, however as long as the cache can fit on the stack for the short duration it is required each time,
/// there is no permanent space impact.
///
/// The Combined Propulsion Line fault Cache collates faults in the Combined Propulsion Line System by iterating over a View of Nodes.
/// Nodes that are not relevant to the Combined Propulsion Line System are ignored, and querying is implemented largely by an overload set of
/// bool IsPresent(Flags<T>) const functions.
/// It is designed to be constructed from scratch, once at the start of each polling cycle, and passed by const reference for re-use.
///
/// Note that the interface does not provide PropulsionLineLocation specifiers. This is because a PropulsionLineFaultCache is only
/// ever constructed internally to a single Propulsion-Line. It relies on the Reported Location of the Nodes matching the location given
/// on construction (where applicable).
///

#pragma once

#include "AVX3SystemTracking/FaultCache.h"
#include "HamRTime/Collections/Vector.h"

namespace HamJet::SystemAccess::AVX3
{
    class CombinedPropulsionLineFaultCache : private FaultCache
    {
    public:
        CombinedPropulsionLineFaultCache( NodeVectorView nodes, HamJet::Types::HJTypes::GUID28 localUnitGUID );

        bool IsPresent( HamJet::RTE::Collections::Flags<HamJet::Types::AVX3Types::CCUControlFaultFlagID> faults ) const
        {
            return _ccuFaults.ContainsAny( faults );
        }

        // Returns 'false' ONLY if ONLY ONE Jet Controller Node has a 'CurrentController' Fault.
        // This will return 'false' if, and ONLY if:
        //  - ONE Jet Controller Node is present and "Trusted" and is signalling a 'CurrentController' Fault while
        //    the other Node is NOT signalling the Fault (NOTE: "presence" and "Trust" of the other Node is not checked).
        //  All other situations return 'true' - I.e:
        //  - NO Jet Controller Nodes are present and "Trusted" (but JetControllerIsPresent() will return 'false');
        //  - BOTH Jet Controller Nodes are present and "Trusted" and DON'T have the Fault;
        //  - BOTH Jet Controller Nodes are present and "Trusted" and DO have the Fault;
        //  - Only one Node is present and "Trusted" and does NOT have the Fault;
        bool SolenoidControlRedundancyIsPresent() const
        {
            return _solenoidControlRedundancyIsPresent;
        }

        bool JetControllerIsPresent() const
        {
            return _jetControllerIsPresent;
        }

        bool RemoteControllerIsPresent() const
        {
            return _remoteControllerIsPresent;
        }

    private:
        HamJet::RTE::Collections::Flags<HamJet::Types::AVX3Types::CCUControlFaultFlagID> _ccuFaults;

        // This is set false ONLY if ONLY ONE Node has a 'CurrentController' Fault - even if that's the ONLY Operational Node...
        bool _solenoidControlRedundancyIsPresent;
        bool _jetControllerIsPresent;
        bool _remoteControllerIsPresent;
    };
}

