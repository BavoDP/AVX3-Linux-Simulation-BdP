/// An Electrical System in the HamiltonJet (HJ) Electrical Control System (ECS) Model.
/// Each Electrical System currently only contains an Electrical System Controller, which corresponds to the physical ESCU unit.
/// It will eventually also contain other Model Items for Battery, DC-Bus, Hotel, Propulsion etc System Functions.
/// Regardless of the Model structure, all Model Items are provided by the ESCU.
///

#pragma once

#include <stdint.h>
#include "HamRTime/Collections/Vector.h"
#include "HamRTime/Patterns/Visitor.h"
#include "HJECSModel/ElectricalSystemController.h"
#include "HJECSModel/SystemConstraints.h"
#include "HJTypes/Types.h"
#include "SystemModelBase/ModbusModel.h"


namespace HamJet::Models::System::HJECS::Generic
{
    template<ModbusRole R>
    class ElectricalSystem
    {
    public:
        using ElectricalSystemControllerVec =
            HamJet::RTE::Collections::ReferenceVector<ElectricalSystemController<R>, SystemConstraints::MaximumControllersPerElectricalSystem>;

        ElectricalSystem( HamJet::Types::HJTypes::ElectricalSystemScope scope ) :
            _scope( scope )
        {}

        /// The Scope of this Electrical System, and everything it contains.
        ///
        HamJet::Types::HJTypes::ElectricalSystemScope Scope() const { return _scope; }

        /// Host any Visitor we can, we don't own any ModelItems or have an Index directly,
        /// so all we need to do is pass the visitor on.
        template<typename T>
        bool Host( HamJet::RTE::Patterns::IVisitor<T&>& visitor )
        {
            bool keepHosting = true;
            HostInAll( _electricalSystemControllers, visitor, keepHosting );
            return keepHosting;
        }

        // Model
        ElectricalSystemController<R>* Controller( uint32_t index ) { return _electricalSystemControllers.ItemIfExists( index ); }
        const ElectricalSystemController<R>* Controller( uint32_t index ) const { return _electricalSystemControllers.ItemIfExists( index ); }

        void AddElectricalSystemController( ElectricalSystemController<R>& electricalSystemController )
        {
            _electricalSystemControllers.Add( electricalSystemController );
        }

    private:
        HamJet::Types::HJTypes::ElectricalSystemScope _scope;
        ElectricalSystemControllerVec _electricalSystemControllers;
    };
}

