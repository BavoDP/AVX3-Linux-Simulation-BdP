/// An Electrical System Controller in the HJ ECS Model
/// This corresponds to the physical ESCU unit.
///

#pragma once

#include <stdint.h>
#include "HamRTime/Patterns/Visitor.h"
#include "HJECSModel/Binding.h"
#include "HJTypes/Types.h"
#include "SystemModelBase/IModelItem.h"
#include "SystemModelBase/IndexedSystemFunction.h"
#include "SystemModelBase/ModbusModel.h"
#include "SystemModelBase/ModbusSource.h"


namespace HamJet::Models::System::HJECS::Generic
{
    namespace Internal
    {
        template<ModbusRole R>
        class ElectricalSystemController
        {
        public:
            using BindingFields = Binding::ElectricalSystemControllerBinding::Fields;
            using Binder = IModbusBinder<R, Binding::ElectricalSystemControllerBinding>;

            ElectricalSystemController( const Binder& binder, Provider<R>& provider ) :
                ECSLiveCounter( binder.BindRegister( BindingFields::ECSLiveCounter ), provider ),
                VersionMajor( binder.BindRegister( BindingFields::VersionMajor ), provider ),
                VersionMinor( binder.BindRegister( BindingFields::VersionMinor ), provider ),
                VersionPatch( binder.BindRegister( BindingFields::VersionPatch ), provider ),
                AVXLiveCounter( binder.BindRegister( BindingFields::AVXLiveCounter ), provider )
            {}

            // Sources
            ModbusSource<R, HamJet::Types::HJTypes::ValidatedUInt16> ECSLiveCounter;
            ModbusSource<R, HamJet::Types::HJTypes::ValidatedUInt16> VersionMajor;
            ModbusSource<R, HamJet::Types::HJTypes::ValidatedUInt16> VersionMinor;
            ModbusSource<R, HamJet::Types::HJTypes::ValidatedUInt16> VersionPatch;

            // Sinks
            ModbusSink<R, HamJet::Types::HJTypes::ValidatedUInt16> AVXLiveCounter;
        };

        /// The Client version of the Electrical System Controller implements the IndexedSystemFunction interface
        /// so it can Host visitors for Diagnostics.
        ///
        class ClientElectricalSystemController : public ElectricalSystemController<ModbusRole::Client>,
            public IndexedSystemFunction
        {
        public:
            ClientElectricalSystemController( const Binder& binder,
                                              Provider<ModbusRole::Client>& provider ) :
                ElectricalSystemController<ModbusRole::Client>( binder, provider ),
                IndexedSystemFunction( binder.GlobalIndex() )
            {}

            bool Host( HamJet::RTE::Patterns::IVisitor<IModelItem&>& visitor ) override;

            bool Host( HamJet::RTE::Patterns::IVisitor<IndexedSystemFunction&>& visitor ) override
            {
                return visitor.Visit( *this );
            }
        };

        // The Server version of the Electrical System Controller currently has no specific behaviors or interfaces.
        using ServerElectricalSystemController = ElectricalSystemController<ModbusRole::Server>;
    }

    template<ModbusRole R>
    using ElectricalSystemController = MapToRole<R, Internal::ClientElectricalSystemController, Internal::ServerElectricalSystemController>;
}
