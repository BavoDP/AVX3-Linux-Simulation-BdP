/// RemoteNetworkExtender.
/// Owns Sources for the RemoteNetworkExtender; and is bound to an NTU.
///

#pragma once

// Includes
#include "AVX3SystemModel/Layout/Source/Source.h"
#include "AVX3Protocol/Protocol.h"


// Types
namespace HamJet::Models::SystemModels::AVX3
{
// Forward declaration of classes referenced by this class
class Node;
class SystemModel;
class CrossBusUnitMonitor;

class RemoteNetworkExtender : public SystemFunction
{
public:
    enum class Context
    {
        Local,
        Peer
    };

    RemoteNetworkExtender();

    /// @see ISystemFunction::Tick()
    void Tick() override;

    /// Source Owners must host Visitors of IModelItem& for all of the Sources
    /// and other Source Owners they own.
    /// @see ISystemFunction::IHost::Host()
    bool Host( HamJet::RTE::Patterns::IVisitor<IModelItem&>& visitor ) override;


    // Properties
    // -- None --

    // Sources
    // -- None --

    // Model
    void SetParentSystem( SystemModel& parentSystem, Context context );
    SystemModel* ParentSystem() const { return _pparentSystem; }

    void LinkSourceOwner( AVX3::CrossBusUnitMonitor& crossBusUnitMonitor );
    AVX3::CrossBusUnitMonitor* CrossBusUnitMonitor() const { return _pcrossBusUnitMonitor; }

private:
    // Triggers
    // -- None --

    // Properties
    // -- None --

    // Sources
    // -- None --

    // Model
    SystemModel* _pparentSystem;
    AVX3::CrossBusUnitMonitor* _pcrossBusUnitMonitor;

};

}
// namespace HamJet::Models::SystemModels::AVX3
