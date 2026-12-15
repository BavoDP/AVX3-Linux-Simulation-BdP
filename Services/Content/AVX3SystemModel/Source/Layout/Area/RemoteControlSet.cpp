/// A Remote Control Set in the System Model.
/// Forms a base class for specific types of Remote Control Set - which will be linked to an
/// Operating Position.
/// Owns a Source for a Take Control Button; and is bound to anything with one of those.
///

// Includes
#include "AVX3SystemModel/Layout/Area/RemoteControlSet.h"
#include "AVX3SystemModel/Layout/Area/ControlStation.h"

using namespace HamJet::Models::System;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types;


// Functions
namespace HamJet::Models::SystemModels::AVX3
{
    RemoteControlSet::RemoteControlSet() :
        _index( HJTypes::ControlSetIndex::None ),
        _globalIndex( UINT8_MAX ),
        _pparent( nullptr ),
        _takeControlInput( AVX3Types::DiagnosticCode::TakeControlInput ),
        _location( HJTypes::ControlSetLocation::Console )
    { }

    void RemoteControlSet::Tick()
    {
        // Tick RemoteControlSet sources
        SourceEvents eventFlags;
        _takeControlInput.Tick( eventFlags );
        PullUpdatedTriggerIfRelevant<RemoteControlSet>( TakeControlInputUpdated, *this, eventFlags );
    }

    bool RemoteControlSet::Host( IVisitor<IModelItem&>& visitor )
    {
        // Visit RemoteControlSet sources
        return visitor.Visit( _takeControlInput );
    }

    bool RemoteControlSet::IsExternal() const
    {
        return (_pparent != nullptr) && (_pparent->ParentControlStation() != nullptr) && _pparent->ParentControlStation()->IsExternal;
    }

}
// namespace HamJet::Models::SystemModels::AVX3
