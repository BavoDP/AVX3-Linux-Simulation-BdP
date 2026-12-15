/// Visitor to find an IndexedSourceOwner by index
///

#pragma once

#include <stdint.h>

#include "SystemModelBase/IndexedSystemFunction.h"
#include "HamRTime/Patterns/Visitor.h"


namespace HamJet::Models::System
{
    class FindSourceOwnerVisitor : public HamJet::RTE::Patterns::IVisitor<IndexedSystemFunction&>
    {
    public:
        FindSourceOwnerVisitor( uint16_t index ) :
            _found( false ),
            _pitem( nullptr ),
            _index( index )
        { }

        bool Visit( IndexedSystemFunction& visitee ) override
        {
            if ( !_found )
            {
                if ( visitee.GlobalIndex() == _index )
                {
                    _found = true;
                    _pitem = &( visitee );
                }
            }

            // As soon as we've found the visitee STOP and don't visit the rest.
            return !_found;
        }

        bool Found() { return _found; }
        IndexedSystemFunction* SystemFunction() { return _pitem; }

    private:
        bool _found;
        IndexedSystemFunction* _pitem;
        uint16_t _index;
    };
}

