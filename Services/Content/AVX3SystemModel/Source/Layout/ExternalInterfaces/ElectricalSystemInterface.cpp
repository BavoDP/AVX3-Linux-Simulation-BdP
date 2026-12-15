/// An Electrical System Interface in the System Model
///

#include "AVX3SystemModel/SystemModel.h"
#include "AVX3SystemModel/Layout/ExternalInterfaces/ElectricalSystemInterface.h"
#include "AVX3SystemModel/Layout/ExternalInterfaces/ElectricalSystem.h"

using namespace HamJet::Models::System;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types::HJTypes;

using HamJet::Models::SystemModels::AVX3::ElectricalSystemInterface;
using HamJet::Models::SystemModels::AVX3::ElectricalSystem;

ElectricalSystemInterface::ElectricalSystemInterface() :
    _pparentSystem( nullptr ),
    _pelectricalSystemErrorController( nullptr ),
    _electricalSystems()
{
}

void ElectricalSystemInterface::Tick()
{
    if ( _pelectricalSystemErrorController != nullptr )
    {
        _pelectricalSystemErrorController->Tick();
    }
    TickAll( _electricalSystems );
}

void ElectricalSystemInterface::SetParentSystem( AVX3::SystemModel& parentSystem )
{
    _pparentSystem = &( parentSystem );
    parentSystem.ElectricalSystemInterfaces().Add( *this );
}

void ElectricalSystemInterface::LinkSourceOwner( AVX3::ElectricalSystemErrorController& electricalSystemErrorController )
{
    _pelectricalSystemErrorController = &(electricalSystemErrorController);
    electricalSystemErrorController.SetParent( *this );
}

const ElectricalSystem* ElectricalSystemInterface::FindElectricalSystem( ElectricalSystemScope scope ) const
{
    for ( const auto& iterator : _electricalSystems )
    {
        if ( iterator.Item().Scope() == scope )
        {
            return &iterator.Item();
        }
    }
    return nullptr;
}

ElectricalSystem* ElectricalSystemInterface::FindElectricalSystem( ElectricalSystemScope scope )
{
    return const_cast<ElectricalSystem*>( static_cast<const ElectricalSystemInterface*>( this )->FindElectricalSystem( scope ) );
}

void ElectricalSystemInterface::LinkSourceOwner( ElectricalSystem& sourceOwner )
{
    _electricalSystems.Add( sourceOwner );
    sourceOwner.SetParentElectricalSystemInterface( *this );
}

bool ElectricalSystemInterface::Host( IVisitor<IModelItem&>& visitor )
{
    bool keepHosting = true;

    if ( keepHosting && _pelectricalSystemErrorController != nullptr )
    {
        keepHosting = _pelectricalSystemErrorController->Host( visitor );
    }
    HostInAll( _electricalSystems, visitor, keepHosting );

    return keepHosting;
}

