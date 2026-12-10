/// Electrical System Error Controller.
/// Owns a List Source for Electrical System Errors, and is bound to an ESIU via
/// a link to a ElectricalSystemController.
///

#pragma once

// Includes
#include "AVX3SystemModel/Layout/Source/ListSource.h"
#include "AVX3SystemModel/Layout/Source/ListSourceItems.h"
#include "AVX3Protocol/Protocol.h"


// Types
namespace HamJet::Models::SystemModels::AVX3
{
// Forward declaration of classes referenced by this class
class Node;
class ElectricalSystemInterface;


// Provides a list of Electrical System Errors, and is bound via its parent ElectricalSystemInterface
class ElectricalSystemErrorController : public ChildSystemFunction<ElectricalSystemInterface>
{
public:
    ElectricalSystemErrorController();

    /// @see ISystemFunction::Tick()
    void Tick() override;

    /// Source Owners must host Visitors of IModelItem& for all of the Sources
    /// and other Source Owners they own.
    /// @see ISystemFunction::IHost::Host()
    bool Host( HamJet::RTE::Patterns::IVisitor<IModelItem&>& visitor ) override;


    // Properties
    // -- None --

    // Sources
    // This Source is MANDATORY - no need to Add it (if you don't want it, why have this SourceOwner???)
    using ElectricalSystemErrorListSource = ListSource<ExtendedErrorListItem>;
    const ElectricalSystemErrorListSource& ElectricalSystemErrorList() const { return _errorList; }

    // Model
    void SetParent( ElectricalSystemInterface& parent ) { _pparent = &( parent ); }
    ElectricalSystemInterface* Parent() const { return _pparent; }


    // Source Updaters - Update Sources by processing incoming messages
    // ALL must be 'static' so they are removed if not used!

    /// Update ElectricalSystemErrorList Source by processing ElectricalSystemErrorPage messages
    /// (expected from ESIUControlInterface Nodes)
    static void UpdateElectricalSystemErrorList( const HamJet::Protocols::AVX3Protocol::ElectricalSystemErrorPage& message,
        AVX3::Node* psourceNode, uint8_t sourceNetwork, bool pullTrigger );

private:
    // Triggers

    /// Indicates, to any handlers, that the ElectricalSystem Error List source has been updated,
    /// or has been 'Ticked'
    /// Here for completeness, but not actually used - we just Poll
    ///
    /// @attribute Trigger(ElectricalSystemErrorListUpdated, Function)
    ///
    static void ElectricalSystemErrorListUpdated( ElectricalSystemErrorController& remoteErrorController, const SourceEvents& eventFlags );


    // Properties
    // -- None --

    // Sources
    static const uint32_t _ErrorListCapacity = HamJet::Protocols::AVX3Protocol::ElectricalSystemErrorPage::MaxErrorPage *
                                               HamJet::Protocols::AVX3Protocol::ElectricalSystemErrorPage::ErrorIDsCapacity;
    AutoListSource<ExtendedErrorListItem, _ErrorListCapacity> _errorList;
};

}
// namespace HamJet::Models::SystemModels::AVX3
