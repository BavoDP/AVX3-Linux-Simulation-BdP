/// The top level HamiltonJet (HJ) Electrical Control System (ECS) Model.
/// An HJECSModel provides the entry point to accessing the set of Electrical Systems (currently limited to 1),
/// each of which corresponds to a single Electrical System Scope.
///
#include "HJECSModel/HJECSModel.h"
#include "HJTypes/Types.h"
#include "SystemModelBase/FindSourceOwnerVisitor.h"
#include "SystemModelBase/FindSourceVisitor.h"
#include "SystemModelBase/IModelItem.h"
#include "SystemModelBase/IndexedSystemFunction.h"

using namespace HamJet::Models::System::HJECS::Generic;
using namespace HamJet::Models::System;
using namespace HamJet::Types;
using namespace HamJet::RTE::Patterns;

template<ModbusRole R>
const IModelItem* HJECSModel<R>::FindModelItem( HJTypes::ExternalElectricalSystemFunctionIndex ownerIndex,
                                                HJTypes::DiagnosticCode diagnosticCode ) requires IsClient<R>
{
    FindSourceOwnerVisitor findSystemFunction{ ownerIndex };

    bool keepHosting = true;
    IndexedSystemFunction::HostInAll( _electricalSystems, findSystemFunction, keepHosting );
    // Any more System Functions added to the top level model need to be added here

    if ( auto* psystemFunction = findSystemFunction.SystemFunction();
         findSystemFunction.Found() && psystemFunction != nullptr )
    {
        FindSourceVisitor findSource{ diagnosticCode };
        psystemFunction->Host( findSource );
        if ( findSource.Found() )
        {
            // Got it!
            return findSource.Source();
        }
    }
    return nullptr;
}

namespace HamJet::Models::System::HJECS::Generic
{
    // Explicitly instantiating these here forces the compiler to generate the code in this library,
    // allowing normal linking to work even if the header file only contains a declaration.
    template class HJECSModel<ModbusRole::Client>;
    template class HJECSModel<ModbusRole::Server>;
}
