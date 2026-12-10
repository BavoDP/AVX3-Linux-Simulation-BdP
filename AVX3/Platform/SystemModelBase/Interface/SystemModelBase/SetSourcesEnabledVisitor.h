/// Visitor to enable/disable ALL Sources in a Source Owner
///

#pragma once

// Includes
#include "HamRTime/Patterns/Visitor.h"
#include "HJTypes/Types.h"
#include "SystemModelBase/IModelItem.h"


// Types
namespace HamJet::Models::System
{
class SetSourcesEnabledVisitor : public HamJet::RTE::Patterns::IVisitor<IModelItem&>
{
public:
    SetSourcesEnabledVisitor( bool enabled ) :
        _enabled( enabled )
    { }

    bool Visit( IModelItem& visitee ) override
    {
        visitee.SetEnabled( _enabled );
        // Carry on through ALL Sources
        return true;
    }

private:
    bool _enabled;

};

}
