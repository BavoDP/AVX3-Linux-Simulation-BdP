/// Determines the status of a CAN bus, with respect to whether the units that are detected
/// are "OK" or not.
///
/// It determines the status of the units on the physical CAN Bus by getting the CAN Addresses
/// recorded on that Bus, and then corresponding them to the SystemModel's Units by searching
/// the Network that contains that CAN Bus for those Addresses. If there are other CAN Buses that
/// contribute to the Network, they will also be searched through, but never returned as it's searching
/// for only the Addresses that appear on that specific Bus.
///

#pragma once

// Includes
#include "AVX3Types/Types.h"
#include "AVX3Protocol/Protocol.h"
#include "HJHAL/HAL.h"
#include "HJNetworkComms/NetworkPort.h"
#include "HJNetworkComms/NetworkStack.h"
#include "AVX3SystemModel/Physical/Units/Unit.h"
#include "AVX3SystemModel/SystemConstraints.h"
#include "HamRTime/Collections/Array.h"

namespace AVX3
{
    class BusStatus
    {
    public:
        using AddressArray = HamJet::Protocols::ISO11783Protocol::Address[HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumNodeAddressesPerBus];
        using GetAddressesFunction = HamJet::RTE::Patterns::Function<uint8_t, AddressArray&>;

        using FindNodeFunction = HamJet::RTE::Patterns::Function<
            HamJet::Models::SystemModels::AVX3::Node*,
            HamJet::Protocols::ISO11783Protocol::Address, HamJet::Comms::Network::NetworkPortReference>;

        using UnitTypeArray = HamJet::RTE::Collections::Array<HamJet::Types::AVX3Types::UnitType>;

        template<uint32_t Capacity>
        using ExpectedUnitTypeFixedSizeArray = HamJet::RTE::Collections::FixedSizeArray<HamJet::Types::AVX3Types::UnitType, Capacity>;

        BusStatus( const GetAddressesFunction& getAddressesFunction,
                   const FindNodeFunction& findNodeFunction,
                   HamJet::Comms::Network::NetworkPortID networkPort,
                   const UnitTypeArray& expectedUnitTypes,
                   bool isDualNetwork,
                   const UnitTypeArray* pextraAllowedUnitTypes = nullptr ) :
            _GetAddressesFunction( getAddressesFunction ),
            _FindNodeFunction( findNodeFunction ),
            _NetworkPort( networkPort ),
            _ExpectedUnitTypes( expectedUnitTypes ),
            _IsDualNetwork( isDualNetwork ),
            _pExtraAllowedUnitTypes( pextraAllowedUnitTypes ),
            _pexpectedUnits( nullptr ),
            _expectedUnitCount( 0 ),
            _pignoredUnits( nullptr ),
            _ignoredUnitCount( 0 ),
            _networkContext( HamJet::Types::AVX3Types::NetworkContext::Unknown ),
            _unexpectedUnitsSeen( false ),
            _expectedUnitsMissing( false )
        { }

        struct ExpectedUnit
        {
        public:
            ExpectedUnit()
            {
                Clear();
            }

            ExpectedUnit( HamJet::Types::AVX3Types::UnitType unitType,
                          HamJet::Types::HJTypes::GUID28 unitGUID,
                          HamJet::Types::AVX3Types::SystemContext systemContext ) :
                UnitType( unitType ),
                UnitGUID( unitGUID ),
                SystemContext( systemContext ),
                pUnit( nullptr )
            {}

            void Clear()
            {
                UnitType = HamJet::Types::AVX3Types::UnitType::Invalid;
                UnitGUID = HamJet::Types::HJTypes::GUID28::None;
                SystemContext = HamJet::Types::AVX3Types::SystemContext::Error;
                pUnit = nullptr;
            }

            HamJet::Types::AVX3Types::UnitType UnitType;
            HamJet::Types::HJTypes::GUID28 UnitGUID;
            HamJet::Types::AVX3Types::SystemContext SystemContext;
            HamJet::Models::SystemModels::AVX3::Unit* pUnit;
        };

        struct IgnoredUnit
        {
        public:
            void Clear()
            {
                UnitGUID = HamJet::Types::HJTypes::GUID28::None;
            }

            HamJet::Types::HJTypes::GUID28 UnitGUID = HamJet::Types::HJTypes::GUID28::None;
        };

        /// Configure with the list of expected units to provide the status for.
        /// Optionally, an additional list of units to ignore may be specified. This can be used
        /// when specific units of a type included in _ExpectedUnitTypes need to be ignored (i.e.
        /// don't raise faults if they are seen, but don't report if they are missing either).
        ///
        void Configure( ExpectedUnit* pexpectedUnits, uint32_t expectedUnitCount,
                        HamJet::Types::AVX3Types::NetworkContext networkContext,
                        IgnoredUnit* pignoredUnits = nullptr, uint32_t ignoredUnitCount = 0 )
        {
            _pexpectedUnits = pexpectedUnits;
            _expectedUnitCount = expectedUnitCount;
            _pignoredUnits = pignoredUnits;
            _ignoredUnitCount = ignoredUnitCount;
            _networkContext = networkContext;
        }

        /// Indicates whether an unexpected unit has been seen
        ///
        bool UnexpectedUnitsSeen() { return _unexpectedUnitsSeen; }

        /// Indicates whether an expected unit is missing
        ///
        bool ExpectedUnitsMissing() { return _expectedUnitsMissing; }

        /// Indicates whether an expected node is missing
        ///
        bool ExpectedNodesMissing() { return _expectedNodesMissing; }

        /// Indicates whether an expected node is not operational
        ///
        bool ExpectedNodesNotOperational() { return _expectedNodesNotOperational; }

        /// Update the status of the expected units by determining
        /// whether any are missing or whether any unexpected units have
        /// been seen.
        ///
        void Update();

        /// Diagnostic to expose the GUID of the first Unexpected Unit seen.
        ///
        HamJet::Types::HJTypes::GUID28 UnexpectedUnitGUID() { return _firstUnexpectedUnitGUID; }

        /// Diagnostic to expose the GUID of the first Expected Unit that is missing.
        ///
        HamJet::Types::HJTypes::GUID28 MissingExpectedUnitGUID() { return _firstMissingUnitGUID; }

        uint32_t NotOKUnitCount() const;
        // PENDING: This should be const, but it can't be without changing NetworkService::Send to take a const reference.
        HamJet::Protocols::AVX3Protocol::UnitStatus& NotOKUnitStatus( uint32_t i );

        /// The count of Expected Units this Bus has been configured for.
        ///
        uint32_t ExpectedUnitCount() const { return _expectedUnitCount; }

    private:
        void Clear();

        void CheckNodeAtAddress( HamJet::Protocols::ISO11783Protocol::Address address );

        bool UnitTypeIsExpected( HamJet::Types::AVX3Types::UnitType type ) const;

        bool UnitTypeIsTolerated( HamJet::Types::AVX3Types::UnitType type ) const;

        void CheckUnitIsExpected( HamJet::Models::SystemModels::AVX3::Unit& unit );

        void CheckNodesInExpectedUnit( HamJet::Models::SystemModels::AVX3::Unit& unit,
                                       HamJet::Types::AVX3Types::SystemContext systemContext );

        bool NodeIsVisibleOnAnyNetwork( const HamJet::Models::SystemModels::AVX3::Node& node ) const;

        void RegisterExpectedUnitIsMissing( const ExpectedUnit& unit );

        void RegisterExpectedUnitFound( ExpectedUnit& expectedUnit,
                                        HamJet::Models::SystemModels::AVX3::Unit& actualUnit );

        void RegisterUnexpectedUnitSeen( const HamJet::Models::SystemModels::AVX3::Unit& unit );

        void RegisterUnexpectedUnitTypeSeen( const HamJet::Models::SystemModels::AVX3::Unit& unit );

        void RegisterUnexpectedSenderSeen( HamJet::Protocols::ISO11783Protocol::Address address );

        void RegisterExpectedNodeIsMissing( const HamJet::Models::SystemModels::AVX3::Unit& unit,
                                            const HamJet::Models::SystemModels::AVX3::Node& node,
                                            HamJet::Types::AVX3Types::SystemContext systemContext );

        void RegisterExpectedNodeIsNotOperational( const HamJet::Models::SystemModels::AVX3::Unit& unit,
                                                   const HamJet::Models::SystemModels::AVX3::Node& node,
                                                   HamJet::Types::AVX3Types::SystemContext systemContext );

        void RegisterNotOKUnit( HamJet::Types::AVX3Types::UnitType unitType,
                                HamJet::Types::HJTypes::GUID28 unitGUID,
                                HamJet::Types::AVX3Types::SystemContext systemContext,
                                HamJet::Types::AVX3Types::UnitStatus status );

        HamJet::Protocols::AVX3Protocol::UnitStatus* FindNotOKUnit( HamJet::Types::HJTypes::GUID28 unitGUID );

        HamJet::Types::AVX3Types::UnitStatus Merge( HamJet::Types::AVX3Types::UnitStatus statusA,
                                                    HamJet::Types::AVX3Types::UnitStatus statusB );

        const GetAddressesFunction& _GetAddressesFunction;
        const FindNodeFunction& _FindNodeFunction;
        const HamJet::Comms::Network::NetworkPortID _NetworkPort;
        const UnitTypeArray& _ExpectedUnitTypes;
        const bool _IsDualNetwork;
        const UnitTypeArray* _pExtraAllowedUnitTypes;


        ExpectedUnit* _pexpectedUnits;
        uint32_t _expectedUnitCount;
        IgnoredUnit* _pignoredUnits;
        uint32_t _ignoredUnitCount;
        HamJet::Types::AVX3Types::NetworkContext _networkContext;


        bool _unexpectedUnitsSeen;
        bool _expectedUnitsMissing;
        bool _expectedNodesMissing;
        bool _expectedNodesNotOperational;

        HamJet::Types::HJTypes::GUID28 _firstUnexpectedUnitGUID;
        HamJet::Types::HJTypes::GUID28 _firstMissingUnitGUID;

        static constexpr uint32_t _MaximumNotOKUnitCount = HamJet::Models::SystemModels::AVX3::
                                                           SystemConstraints::MaximumNotOKUnitsOnAnyBus;
        HamJet::Protocols::AVX3Protocol::UnitStatus _notOKUnit[_MaximumNotOKUnitCount];
        uint32_t _notOKUnitCount;

        static const bool _Trace = false;
    };

}
