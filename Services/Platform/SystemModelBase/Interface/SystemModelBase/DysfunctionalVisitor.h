/// Visitor to find dysfunctional sources
///

#pragma once

// Includes
#include <stdint.h>

#include "HJTypes/Types.h"
#include "HamRTime/Patterns/Visitor.h"
#include "SystemModelBase/IModelItem.h"


// Types
namespace HamJet::Models::System
{

class DysfunctionalVisitor : public HamJet::RTE::Patterns::IVisitor<IModelItem&>
{
public:
    DysfunctionalVisitor() :
        _isDysfunctional( false ),
        _dysfunctionalSourceID( HamJet::Types::HJTypes::DiagnosticCode::None )
    {
    }

    bool Visit( IModelItem& visitee ) override
    {
        if ( !_isDysfunctional )
        {
            if ( visitee.IsDysfunctional() )
            {
                _isDysfunctional = true;
                _dysfunctionalSourceID = visitee.ID();
            }
        }

        // As soon as one visitee has lost functionality don't need
        // to visit the rest.
        return !_isDysfunctional;
    }

    bool Dyfunctional() const { return _isDysfunctional; }

    HamJet::Types::HJTypes::DiagnosticCode DysfunctionalSourceID() const
    {
        return _isDysfunctional ? _dysfunctionalSourceID : HamJet::Types::HJTypes::DiagnosticCode::None;
    }

private:
    bool _isDysfunctional;
    HamJet::Types::HJTypes::DiagnosticCode _dysfunctionalSourceID;
};

}

