/// Visitor to check if external sources have lost functionalilty
///

#pragma once

// Includes
#include "HamRTime/Patterns/Visitor.h"
#include "HJTypes/Types.h"
#include "SystemModelBase/IModelItem.h"


// Types
namespace HamJet::Models::System
{

class LostFunctionalityVisitor : public HamJet::RTE::Patterns::IVisitor<IModelItem&>
{
public:
    LostFunctionalityVisitor() :
        _lostFunctionality( false ),
        _lostSourceID( HamJet::Types::HJTypes::DiagnosticCode::None )
    {
    }

    bool Visit( IModelItem& visitee ) override
    {
        if ( !_lostFunctionality )
        {
            if ( visitee.LostFunctionality() )
            {
                _lostFunctionality = true;
                _lostSourceID = visitee.ID();
            }
        }

        // As soon as one visitee has lost functionality don't need
        // to visit the rest.
        return !_lostFunctionality;
    }

    bool LostFunctionality() const { return _lostFunctionality; }

    HamJet::Types::HJTypes::DiagnosticCode LostSourceID() const
    {
        return _lostFunctionality ? _lostSourceID : HamJet::Types::HJTypes::DiagnosticCode::None;
    }

private:
    bool _lostFunctionality;
    HamJet::Types::HJTypes::DiagnosticCode _lostSourceID;
};

}

