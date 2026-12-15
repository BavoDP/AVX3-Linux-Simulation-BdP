/// An Electrical System Interface in the System Model - bound to an ESIU.
/// Owns a collection of ElectricalSystems and the ElectricalSystemErrorController.
/// Note that the Electric Machine interface is owned by the Propulsion-Line
/// that it is associated with and NOT by this class.
///

#pragma once

// Includes

#include "AVX3Protocol/Protocol.h"
#include "HamRTime/Collections/Vector.h"
#include "SystemModelBase/PropulsionLineMap.h"

#include "AVX3SystemModel/Layout/Source/Source.h"
#include "AVX3SystemModel/Layout/ElectricalSystemErrorController.h"


// Types
namespace HamJet::Models::SystemModels::AVX3
{
// Forward declaration of classes referenced by this class
class Node;
class SystemModel;
class ElectricalSystem;

/// An Electrical System Interface in the System Model
///
class ElectricalSystemInterface : public SystemFunction
{
public:
    ElectricalSystemInterface();

    /// @see ISourceOwner::Tick()
    void Tick() override;

    // Properties

    // A unique identifier for the Electrical System Interface
    // This may be different from the Scope of the Electrical System(s) that it interfaces,
    // for example on vessels with a cross-over, an ESIU on the Port-Inner may interface to the Starboard
    // Electrical System (as that provides power to the Port-Inner propulsion-line)
    void SetIdentifier( HamJet::Types::HJTypes::ElectricalSystemInterfaceIdentifier identfifier ) { _identifier = identfifier; }
    HamJet::Types::HJTypes::ElectricalSystemInterfaceIdentifier Identifier() const { return _identifier; }

    /// Source Owners must host Visitors of BaseSource& for all of the Sources
    /// and other Source Owners they own.
    /// @see ISourceOwner::IHost::Host()
    bool Host( HamJet::RTE::Patterns::IVisitor<IModelItem&>& visitor ) override;

    // Model
    void SetParentSystem( SystemModel& parentSystem );
    SystemModel* ParentSystem() const { return _pparentSystem; }

    void LinkSourceOwner( AVX3::ElectricalSystemErrorController& electricalSystemErrorController );
    AVX3::ElectricalSystemErrorController* ElectricalSystemErrorController() { return _pelectricalSystemErrorController; }
    const AVX3::ElectricalSystemErrorController* ElectricalSystemErrorController() const { return _pelectricalSystemErrorController; }

    using ElectricalSystemVector = HamJet::RTE::Collections::ReferenceVector<ElectricalSystem, SystemConstraints::MaximumElectricalSystemsPerElectricalSystemInterface>;
    void LinkSourceOwner( AVX3::ElectricalSystem& sourceOwner );
    const ElectricalSystemVector& ElectricalSystems() const { return _electricalSystems; }
    ElectricalSystem* FindElectricalSystem( HamJet::Types::HJTypes::ElectricalSystemScope scope );
    const ElectricalSystem* FindElectricalSystem( HamJet::Types::HJTypes::ElectricalSystemScope scope ) const;

private:
    HamJet::Types::HJTypes::ElectricalSystemInterfaceIdentifier _identifier;

    // Model
    SystemModel* _pparentSystem;
    AVX3::ElectricalSystemErrorController* _pelectricalSystemErrorController;
    ElectricalSystemVector _electricalSystems;
};

}
