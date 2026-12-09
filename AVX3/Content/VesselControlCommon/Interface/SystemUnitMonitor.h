/// A class that holds the rules for Monitoring the Units of a System.
/// Reports the System-wide set of Missing and Unexpected Units.
///

#pragma once

#include "HJTypes/Types.h"
#include "AVX3Types/Types.h"
#include "AVX3SystemModel/SystemConstraints.h"
#include "AVX3SystemModel/Layout/Source/ListSourceItems.h"
#include "AVX3SystemModel/Layout/PropulsionLine/PropulsionLine.h"
#include "AVX3SystemModel/Layout/RemoteController.h"
#include "AVX3SystemModel/Layout/RemoteNetworkExtender.h"

namespace AVX3
{
    struct UnexpectedUnit
    {
    public:
        HamJet::Types::HJTypes::GUID28 UnitGUID;
        HamJet::Types::AVX3Types::UnitType UnitType;
        HamJet::Types::AVX3Types::NetworkContext NetworkContext;

        bool HasMovedFromAnotherNetworkContext;
    };

    struct MissingUnit
    {
    public:
        HamJet::Types::HJTypes::GUID28 UnitGUID;
        HamJet::Types::AVX3Types::UnitType UnitType;
        HamJet::Types::AVX3Types::UnitFunction UnitFunction;
        HamJet::Types::AVX3Types::NetworkContext NetworkContext;
        HamJet::Types::AVX3Types::SystemContext SystemContext;

        // PENDING: Removing pMovedTo and instead forcing a lookup twice (or optimising the algorithm for fewer passes)
        // can save 600 bytes of memory, but would require retesting.
        UnexpectedUnit* pMovedTo;
    };

    class SystemUnitMonitor
    {

    public:
        SystemUnitMonitor();

        void Clear();

        uint32_t MissingUnitCount() const;

        AVX3::MissingUnit& MissingUnit( uint32_t index );

        uint32_t UnexpectedUnitCount() const;

        AVX3::UnexpectedUnit& UnexpectedUnit( uint32_t index );

        void CheckCombinedRemoteControllers( HamJet::Models::SystemModels::AVX3::RemoteController* plocalRemoteController,
                                             HamJet::Models::SystemModels::AVX3::RemoteController* ppeerRemoteController );

        void CheckRemoteControllers( HamJet::Models::SystemModels::AVX3::RemoteController* plocalRemoteController,
                                     HamJet::Models::SystemModels::AVX3::RemoteController* ppeerRemoteController );

        void CheckRemoteNetworkExtenderPair( HamJet::Models::SystemModels::AVX3::RemoteNetworkExtender& localNetwork,
                                             HamJet::Models::SystemModels::AVX3::RemoteNetworkExtender& peerNetwork );

        void CheckPropulsionLine( HamJet::Models::SystemModels::AVX3::PropulsionLine& propulsionLine );

    private:
        using UnitStatusList = HamJet::RTE::Collections::List<HamJet::Models::SystemModels::AVX3::UnitStatusListItem>;

        /// A predicate that takes a UnitStatusListItem
        /// Deliberately not using HamRTime::Patterns::Functor to get the benefit of concise usage with a lambda.
        ///
        using UnitStatusPredicate = bool( const HamJet::Models::SystemModels::AVX3::UnitStatusListItem& );

        /// A predicate that takes a UnitStatusListItem and the OTHER list (so it can check if that unit is found there).
        /// Deliberately not using HamRTime::Patterns::Functor to get the benefit of concise usage with a lambda.
        ///
        using UnitStatusAndListPredicate = bool( const HamJet::Models::SystemModels::AVX3::UnitStatusListItem&,
                                                 const UnitStatusList& );

        /// Add the Unit to the Missing or Unexpected Unit List if the predicate is met.
        /// nullptr defaults to true
        ///
        void ForEachItemAddIf( const UnitStatusList& unitStatusList,
                               UnitStatusPredicate* ppredicate );

        /// Add the Unit to the Missing or Unexpected Unit List if the predicate is met.
        /// nullptr defaults to true
        ///
        void ForEachItemAddIf( const UnitStatusList& unitStatusListA,
                               const UnitStatusList& unitStatusListB,
                               UnitStatusAndListPredicate* ppredicate );

        /// Add the Unit to the Missing or Unexpected Unit List, depending on its Status
        ///
        void AddUnit( const HamJet::Models::SystemModels::AVX3::UnitStatusListItem& unit );

        /// A pre-baked predicate for the most common check:
        /// @return true if the unit given is found in the other list and has the same status, false otherwise
        ///
        static bool UnitHasTheSameStatusInTheOtherList( const HamJet::Models::SystemModels::AVX3::UnitStatusListItem& unit,
                                                        const UnitStatusList& otherUnitList );

        // Note that the actual worst case is much, much worse than we can actually report to the display.
        // This is OK, as long as we can keep track of everything internally.
        // This means that the display will get a correct subset of the full status of the system.
        // If we didn't track everything, we would potentially give it an incorrect subset as we
        // wouldn't be able to track moves correctly and would treat them as replacements.
        static constexpr uint32_t _MaximumMissingUnits = HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumMissingUnitsPerSystem;
        static constexpr uint32_t _MaximumUnexpectedUnits = HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumUnexpectedUnitsPerSystem;
        uint32_t _missingUnitCount;
        uint32_t _unexpectedUnitCount;
        AVX3::MissingUnit _missingUnits[_MaximumMissingUnits];
        AVX3::UnexpectedUnit _unexpectedUnits[_MaximumUnexpectedUnits];
    };
}
