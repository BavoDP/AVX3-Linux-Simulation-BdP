/// We may have more than one Electrical System Interface to the same Electrical System, when there are redundant ESIUs.
/// The resulting System Model is one where there are multiple Electrical System and Energy Storage System Model Items,
/// corresponding to the same underlying Electrical System. These are identified by having the same Electrical System Scope.
/// Interrogating the System Model properly in these cases cannot rely on accessing only a single Model Item, instead
/// all Model Items of the same Scope must be considered. It is up to the application exactly how the multiple redundant Models
/// are treated, but the common theme is that this treatment requires some kind of iteration.
/// This Electrical System Lookup provides iterators and other related information to support these cases.
///
/// This Lookup is a read-only view into the System Model, and will reflect how that System Model is built.
/// Some Node Apps will build a System Model that contains all Electrical System Interfaces on the Vessel,
/// while others will only contain the single, local Electrical System Interface. Take care when using this in Common code.
///
/// This Lookup NEVER contains the Aggregated Electrical System, which is bound to a Remote Controller.
/// All Electrical and Energy Storage Systems here are bound to Electrical System Interfaces only.
///

#pragma once

#include <stdint.h>
#include "HamRTime/Patterns/Hermit.h"
#include "HamRTime/Collections/EnumMap.h"
#include "HamRTime/Collections/FlatMultiMap.h"
#include "HamRTime/Collections/Vector.h"
#include "HamRTime/Collections/Span.h"
#include "AVX3SystemModel/Layout/ExternalInterfaces/ElectricalSystem.h"
#include "AVX3SystemModel/Layout/ExternalInterfaces/EnergyStorageSystem.h"
#include "SystemModelBase/PropulsionLineMap.h"
#include "AVX3SystemModel/SystemModel.h"
#include "AVX3SystemModel/SystemConstraints.h"
#include "HJTypes/Types.h"

namespace HamJet::Models::SystemModels::AVX3
{
    /// This is implemented as a Hermit with a safe, static interface, so that only Applications that create a (usually static lifetime) instance of this
    /// will pay the price of the storage and maintenance of the internal Maps.
    /// If not instantiated, accessing most of these functions will DEBUG_ASSERT and return an empty result, such as 0, Unknown, or an empty Span.
    class ElectricalSystemLookup : HamJet::RTE::Patterns::Hermit<ElectricalSystemLookup>
    {
    public:
        static constexpr uint32_t MaximumElectricalSystemCount = SystemConstraints::MaximumElectricalSystems;

        // This Lookup stores pointers to all of the Electrical and Energy Storage System Model Items whenever the System Model is updated.
        // These type aliases are exposed publicly for convenient access of the ::iterator aliases as a function return type.
        // There can be one item per Electrical System Interface, which may be greater than the number of Electrical Systems.
        template<typename T>
        using RedundantScopeBasedMap = HamJet::RTE::Collections::FlatMultiMap<
            HamJet::Types::HJTypes::ElectricalSystemScope, T,
            SystemConstraints::MaximumElectricalSystemInterfaces>;

        using ElectricalSystemMap = RedundantScopeBasedMap<const ElectricalSystem*>;
        using EnergyStorageSystemMap = RedundantScopeBasedMap<const EnergyStorageSystem*>;
        using ElectricPropulsionLineMap = HamJet::Models::System::PropulsionLineSpecific<HamJet::Types::HJTypes::ElectricalSystemScope>;

        // Construct (with suitable long-term storage) to enable the static interface's functionality
        ElectricalSystemLookup();
        ~ElectricalSystemLookup() = default;

        /// Must be called every time the vector of Electrical System Interfaces is rebuilt.
        /// Unconditionally safe to call, does not DEBUG_ASSERT if not instantiated.
        ///
        static void InitIfExists( const SystemModel::ElectricalSystemInterfaceVector& interfaces );

        /// Must be called every time the vector of Electrical System Interfaces is rebuilt,
        /// for every Electric Machine Interface that is linked to an Electrical System Interface.
        /// May be safely called multiple times for a single location, but will DEBUG_ASSERT
        /// if the scopes are different across multiple calls.
        /// Unconditionally safe to call, does not DEBUG_ASSERT if not instantiated.
        ///
        static void AddElectricPropulsionLineIfExists( HamJet::Types::HJTypes::PropulsionLineLocation location,
                                                       HamJet::Types::HJTypes::ElectricalSystemScope scope );

        /// Must be called every time the vector of Electrical System Interfaces provided in the matching call to InitIfExists, is cleared.
        /// Unconditionally safe to call, does not DEBUG_ASSERT if not instantiated.
        ///
        static void ClearIfExists();

        /// The total count of unique Electrical System Scopes. At most, this will be MaximumElectricalSystemCount.
        /// PENDING: Would be unnecessary if we had (an efficient) .Count() or .Size() on Span.
        ///
        /// DEBUG_ASSERTs and returns 0 if not instantiated.
        ///
        static uint32_t ElectricalSystemScopeCount();

        /// The span of unique Electrical System Scopes contained within this Lookup.
        /// If a Scope is present in this span, it is guaranteed that `ElectricalSystems( scope )` will return a non-empty span.
        /// It is not guaranteed that `EnergyStorageSystems( scope )` will return a non-empty span, as Energy Storage System integration is optional.
        /// It is guaranteed that if a Scope is not present here, it will always result in an empty span for both functions.
        ///
        /// DEBUG_ASSERTs and returns an empty span if not instantiated.
        ///
        static HamJet::RTE::Collections::Span<const HamJet::Types::HJTypes::ElectricalSystemScope*> ElectricalSystemScopes();

        /// Access the span of unique Electrical System Scopes by index.
        ///
        /// Returns Unknown if index is out of range, but does not DEBUG_ASSERT.
        /// DEBUG_ASSERTs and returns Unknown if not instantiated.
        ///
        static HamJet::Types::HJTypes::ElectricalSystemScope ElectricalSystemScope( uint32_t index );

        /// Returns whether any Energy Storage System is Fitted, for any Scope.
        /// Does not guarantee that an Energy Storage System is Fitted to each Scope, just that there is at least one.
        ///
        /// DEBUG_ASSERTs and returns false if not instantiated.
        ///
        static bool EnergyStorageSystemIsFitted();


        /// Returns whether Shore Charging is Fitted, for any Scope.
        /// Does not guarantee that Shore Charging is Fitted to each Scope, just that there is at least one.
        ///
        /// DEBUG_ASSERTs and returns false if not instantiated.
        ///
        static bool ShoreChargingIsFitted();

        /// The span of Electrical System Model Items modelling the same underlying Electrical System, identified by Scope.
        ///
        /// DEBUG_ASSERTs and returns an empty span if not instantiated.
        ///
        static HamJet::RTE::Collections::Span<ElectricalSystemMap::const_iterator> ElectricalSystems( HamJet::Types::HJTypes::ElectricalSystemScope scope );

        /// The span of Energy Storage System Model Items modelling the same underlying Energy Storage System, identified by Scope.
        ///
        /// DEBUG_ASSERTs and returns an empty span if not instantiated.
        ///
        static HamJet::RTE::Collections::Span<EnergyStorageSystemMap::const_iterator> EnergyStorageSystems( HamJet::Types::HJTypes::ElectricalSystemScope scope );

        /// Provides the scope of the Electrical System which provides power to the given Propulsion Line.
        ///
        /// Will return ElectricalSystemScope::None if the Propulsion Line is not found in the System Model, or isn't an Electric Propulsion Line
        ///
        static HamJet::Types::HJTypes::ElectricalSystemScope ElectricalSystemScopeFor( HamJet::Types::HJTypes::PropulsionLineLocation electricPropulsionLine );

        /// Find the first Electrical System with the given Scope, or nullptr if none exist.
        ///
        static const ElectricalSystem* FirstElectricalSystem( HamJet::Types::HJTypes::ElectricalSystemScope scope );

        /// Find the first Energy Storage System with the given Scope, or nullptr if none exist.
        ///
        static const EnergyStorageSystem* FirstEnergyStorageSystem( HamJet::Types::HJTypes::ElectricalSystemScope scope );

    private:
        // If we implemented a FlatMultiMap::Keys() method (didn't seem trivial at first glance) we wouldn't need to store this extra vector.
        HamJet::RTE::Collections::FixedSizeVector<
            HamJet::Types::HJTypes::ElectricalSystemScope,
            SystemConstraints::MaximumElectricalSystems> _electricalSystemScopes;

        ElectricalSystemMap _electricalSystems;
        EnergyStorageSystemMap _energyStorageSystems;
        ElectricPropulsionLineMap _electricPropulsionLines;
    };
}
