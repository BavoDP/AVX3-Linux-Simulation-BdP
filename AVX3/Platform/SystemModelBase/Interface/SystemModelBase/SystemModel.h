/// Base class for System Models
///
#pragma once

#include "SystemModelBase/IModelItem.h"
#include "SystemModelBase/ISystemFunction.h"
#include "HamRTime/Patterns/Visitor.h"

namespace HamJet::Models::System
{

class SystemModel : public ISystemFunction
{
public:
    /// Clear the model to an original state
    ///
    virtual void Clear() = 0;

    // PENDING - The powner pointer here should really be const, but that requires having a version of Visitor that
    // only takes const references to visitees.
    const IModelItem* FindModelItem( HamJet::Types::HJTypes::DiagnosticCode code, ISystemFunction* powner, uint_fast8_t index = 0 ) const;
    IModelItem* FindModelItem( HamJet::Types::HJTypes::DiagnosticCode code, ISystemFunction* powner, uint_fast8_t index = 0 );

};
}
