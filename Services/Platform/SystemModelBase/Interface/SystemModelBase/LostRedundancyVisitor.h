/// Visitor to check if Sources have Lost Redundancy
///

#pragma once

// Includes
#include "HamRTime/Patterns/Visitor.h"
#include "HJTypes/Types.h"
#include "SystemModelBase/IModelItem.h"


// Types
namespace HamJet::Models::System
{
class LostRedundancyVisitor : public HamJet::RTE::Patterns::IVisitor<IModelItem&>
{
public:
    LostRedundancyVisitor() :
        _lostRedundancy( false ),
        _lostSourceID( HamJet::Types::HJTypes::DiagnosticCode::None )
    {}

    bool Visit( IModelItem& visitee ) override
    {
        if (!_lostRedundancy)
        {
            if (visitee.LostRedundancy())
            {
                _lostRedundancy = true;
                _lostSourceID = visitee.ID();
            }
        }

        // As soon as one visitee has lost redundancy dont need
        // to visit the rest.
        return !_lostRedundancy;
    }

    bool LostRedundancy() const { return _lostRedundancy; }

    HamJet::Types::HJTypes::DiagnosticCode LostSourceID() const
    {
        return _lostRedundancy ? _lostSourceID : HamJet::Types::HJTypes::DiagnosticCode::None;
    }

private:
    bool _lostRedundancy;
    HamJet::Types::HJTypes::DiagnosticCode _lostSourceID;
};

}
