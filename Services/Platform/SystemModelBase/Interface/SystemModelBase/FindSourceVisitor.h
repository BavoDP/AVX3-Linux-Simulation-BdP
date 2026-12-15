/// Visitor to find a ModelItem by Model Item ID / Diagnostic Code + Index.
///

#pragma once

// Includes
#include <stdint.h>

#include "SystemModelBase/IModelItem.h"
#include "HamRTime/Patterns/Visitor.h"


// Types
namespace HamJet::Models::System
{

class FindSourceVisitor : public HamJet::RTE::Patterns::IVisitor<IModelItem&>
{
public:
    FindSourceVisitor( HamJet::Types::HJTypes::DiagnosticCode itemID, uint_fast8_t index = 0 ) :
        _found( false ),
        _pitem( nullptr ),
        _itemID( itemID ),
        _index( index )
    { }

    bool Visit( IModelItem& visitee ) override
    {
        if ( !_found )
        {
            if ( visitee.ID() == _itemID )
            {
                if ( _index == 0 )
                {
                    _found = true;
                    _pitem = &( visitee );
                }
                else
                {
                    _index--;
                }
            }
        }

        // As soon as we've found the visitee STOP and don't visit the rest.
        return !_found;
    }

    bool Found() { return _found; }
    IModelItem* Source() { return _pitem; }

private:
    bool _found;
    IModelItem* _pitem;
    HamJet::Types::HJTypes::DiagnosticCode _itemID;
    uint_fast8_t _index;
};

}

