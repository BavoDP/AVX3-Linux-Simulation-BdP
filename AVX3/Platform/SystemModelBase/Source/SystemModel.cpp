#include "SystemModelBase/SystemModel.h"
#include "SystemModelBase/ISystemFunction.h"
#include <SystemModelBase/FindSourceVisitor.h>

using namespace HamJet::Models::System;
using namespace HamJet::Types;


const IModelItem* SystemModel::FindModelItem( HJTypes::DiagnosticCode code, ISystemFunction* powner, uint_fast8_t index ) const
{
    FindSourceVisitor visitor( code, index );
    IModelItem* psource = nullptr;

    if ( powner != nullptr )
    {
        powner->Host( visitor );
    }

    if ( visitor.Found() )
    {
        psource = visitor.Source();
    }
    return psource;
}

IModelItem* SystemModel::FindModelItem( HJTypes::DiagnosticCode code, ISystemFunction* powner, uint_fast8_t index )
{
    return const_cast<IModelItem*>( std::as_const( *this ).FindModelItem( code, powner, index ) );
}
