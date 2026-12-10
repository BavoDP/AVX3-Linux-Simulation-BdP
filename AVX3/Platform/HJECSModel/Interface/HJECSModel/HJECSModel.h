/// The top level HamiltonJet (HJ) Electrical Control System (ECS) Model.
/// An HJECSModel provides the entry point to accessing the set of Electrical Systems (currently limited to 1),
/// each of which corresponds to a single Electrical System Scope.
///

#pragma once

#include <stdint.h>
#include "ElectricalSystemController.h"
#include "HamRTime/Collections/Vector.h"
#include "HJECSModel/ElectricalSystem.h"
#include "HJECSModel/SystemConstraints.h"
#include "HJTypes/Types.h"
#include "SystemModelBase/IModelItem.h"
#include "SystemModelBase/ModbusModel.h"


namespace HamJet::Models::System::HJECS::Generic
{
    template<ModbusRole R>
    class HJECSModel
    {
    public:
        // Unlike some other System Models, users of the HJ ECS Model are expected to use the whole Model, rather than
        // picking and choosing what Model Items they need to access.
        // Note that this excludes the size of the HJECSModel class itself, which is expected to be created unconditionally
        // rather than populated with items that are allocated on a Heap.
        static constexpr uint32_t MaximumSize = SystemConstraints::MaximumElectricalSystems * (
            ( 1 * sizeof( ElectricalSystem<R> ) ) +
            ( SystemConstraints::MaximumControllersPerElectricalSystem * sizeof( ElectricalSystemController<R> ) ) );

        using ElectricalSystemVec = HamJet::RTE::Collections::ReferenceVector<ElectricalSystem<R>, SystemConstraints::MaximumElectricalSystems>;

        HJECSModel() = default;

        // Model
        // Finding Model Items by Index and Diagnostic Code is only supported for the Client-side Model.
        const IModelItem* FindModelItem( HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex ownerIndex,
                                         HamJet::Types::HJTypes::DiagnosticCode diagnosticCode ) requires IsClient<R>;

        ElectricalSystem<R>* System( uint32_t index ) { return _electricalSystems.ItemIfExists( index ); }
        const ElectricalSystem<R>* System( uint32_t index ) const { return _electricalSystems.ItemIfExists( index ); }

        void AddElectricalSystem( ElectricalSystem<R>& electricalSystem )
        {
            _electricalSystems.Add( electricalSystem );
        }

    private:
        ElectricalSystemVec _electricalSystems;
    };
}
