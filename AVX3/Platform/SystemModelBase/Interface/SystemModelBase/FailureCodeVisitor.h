/// Visitor to find a Diagnostic/Source Code given the Failure Code.
///

#pragma once

// Includes
#include "HamRTime/Patterns/Visitor.h"
#include "HJTypes/Types.h"
#include "SystemModelBase/IModelItem.h"


// Types
namespace HamJet::Models::System
{
class FailureCodeVisitor : public HamJet::RTE::Patterns::IVisitor<IModelItem&>
{
public:
    FailureCodeVisitor( HamJet::Types::HJTypes::FailureCode failureCode ) :
        _found( false ),
        _failureCode( failureCode ),
        _psource( nullptr )
    { }

    bool Visit( IModelItem& visitee ) override
    {
        if (!_found)
        {
            if (visitee.Failure() == _failureCode)
            {
                _found = true;
                _psource = &(visitee);
            }
        }

        // As soon as we've found the visitee with a matching failure code,
        // STOP and don't visit the rest.
        return !_found;
    }

    bool Found() { return _found; }
    IModelItem* Source() { return _psource; }

private:
    bool _found;
    HamJet::Types::HJTypes::FailureCode _failureCode;
    IModelItem* _psource;
};

}
