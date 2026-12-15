#pragma once

#include "HamRTime/Patterns/Visitor.h"

#include "SystemModelBase/IModelItem.h"

namespace HamJet::Models::System
{

/// Tick all System Functions in a collection.
/// Assumes the collection is a ReferenceVector with a member type derived from ISystemFunction.
///
template<typename SystemFunctionCollectionT>
static void TickAll( SystemFunctionCollectionT& owners )
{
    for ( uint_fast8_t i = 0; i < owners.Count(); i++ )
    {
        owners.Item( i ).Tick();
    }
}

class ISystemFunction : public HamJet::RTE::Patterns::IHost<IModelItem&>
{
public:

    /// Host a Visitor in all System Functions in a collection.
    /// Assumes the collection is a ReferenceVector with a member type derived from ISystemFunction.
    ///
    template<typename SystemFunctionCollectionT>
    static void HostInAll( SystemFunctionCollectionT& owners,
                           HamJet::RTE::Patterns::IVisitor<IModelItem&>& visitor,
                           bool& keepHosting )
    {
        // Host in all in the List of Hosts
        for ( uint_fast8_t i = 0; ( i < owners.Count() ) && keepHosting; i++ )
        {
            keepHosting = owners.Item( i ).Host( visitor );
        }
    }

    static void HostIn( HamJet::RTE::Patterns::IHost<IModelItem&>* phost,
                        HamJet::RTE::Patterns::IVisitor<IModelItem&>& visitor,
                        bool& keepHosting )
    {
        if ( phost != nullptr )
        {
            keepHosting = keepHosting && phost->Host( visitor );
        }
    }
};


class ITickingSystemFunction : public ISystemFunction
{
public:
    /// System Functions must tick all the Sources and System Functions they own.
    ///
    virtual void Tick() = 0;
};

}

