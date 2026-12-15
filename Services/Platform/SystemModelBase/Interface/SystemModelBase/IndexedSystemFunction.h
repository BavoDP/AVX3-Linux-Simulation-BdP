/// An ISystemFunction with an index that is expected to be globally unique within the System Model
/// Hosts a visitor that can be used to find System Functions, as well as the normal IModelItem visitor
///

#pragma once

#include "HamRTime/Patterns/Visitor.h"

#include "SystemModelBase/ISystemFunction.h"

namespace HamJet::Models::System
{
    class IndexedSystemFunction : public ISystemFunction, public HamJet::RTE::Patterns::IHost<IndexedSystemFunction&>
    {
    public:
        IndexedSystemFunction( uint16_t globalIndex )
            : _globalIndex{ globalIndex }
        {}

        // These are needed to force overload resolution between the two Host methods
        // In C++, there is no overload resolution across scopes
        using HamJet::RTE::Patterns::IHost<IndexedSystemFunction&>::Host;
        using HamJet::RTE::Patterns::IHost<IModelItem&>::Host;

        uint16_t GlobalIndex() const { return _globalIndex; }

        /// Host a Visitor in all System Functions in a collection.
        /// Assumes the collection is a ReferenceVector with a member type derived from ISystemFunction.
        ///
        template<typename SystemFunctionCollectionT>
        static void HostInAll( SystemFunctionCollectionT& owners,
                               HamJet::RTE::Patterns::IVisitor<IndexedSystemFunction&>& visitor,
                               bool& keepHosting )
        {
            // Host in all in the List of Hosts
            for ( uint_fast8_t i = 0; ( i < owners.Count() ) && keepHosting; i++ )
            {
                keepHosting = owners.Item( i ).Host( visitor );
            }
        }

        static void HostIn( HamJet::RTE::Patterns::IHost<IndexedSystemFunction&>* phost,
                            HamJet::RTE::Patterns::IVisitor<IndexedSystemFunction&>& visitor,
                            bool& keepHosting )
        {
            if ( phost != nullptr )
            {
                keepHosting = keepHosting && phost->Host( visitor );
            }
        }

    private:
        const uint16_t _globalIndex;
    };
}
