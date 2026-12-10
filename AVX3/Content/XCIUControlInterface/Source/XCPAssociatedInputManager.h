#pragma once

// Includes
#include "HJTypes/Types.h"
#include "XCProtocol/Protocol.h"
#include "AVX3Protocol/Protocol.h"

#include "AVX3SystemModel/Layout/RemoteController.h"
#include "SystemModelBase/PropulsionLineMap.h"
#include "HJNetworkComms/NetworkPort.h"
#include "HamRTime/Utilities/ChangeDetection.h"
#include "HamRTime/Utilities/ExpiringCache.h"
#include "HamRTime/Timing/ExpiryTimer.h"

#include "RateLimitedSender.h"
#include "OperatingConditionSTM.h"

#include "XCPTypeConvert.h"

// Defines

// Types

namespace AVX3
{

    /// Manages the XCP messages that come IN from the J1939/ISO11783 External Network
    /// that relate to an AVX Control Station for which we receive associated external input.
    ///
    class XCPAssociatedInputManager
    {
    public:
        /// Handle the System Model being updated by an attempt to load a NodeRecord
        /// @attribute Handler(SystemModelUpdated, Function)
        ///
        static void HandleSystemModelUpdated();

        /// @attribute Handler(CommandPG, HamJet::Protocols::XCProtocol::PGNumber::PGNElectricAndHybridButtonInput)
        ///
        static void HandleElectricAndHybridButtonInput( const HamJet::Protocols::XCProtocol::ElectricAndHybridButtonInput& message,
                                                        HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                        HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// @attribute Handler(CommandPG, HamJet::Protocols::XCProtocol::PGNumber::PGNOperatorPositionButtonInput)
        ///
        static void HandleOperatorPositionButtonInput( const HamJet::Protocols::XCProtocol::OperatorPositionButtonInput& message,
                                                     HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                     HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// @attribute Handler(CommandPG, HamJet::Protocols::XCProtocol::PGNumber::PGNSubSystemReset)
        ///
        static void HandleSubSystemReset( const HamJet::Protocols::XCProtocol::SubSystemReset& message,
                                          HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                          HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// @attribute Handler(CommandTick, 100)
        ///
        static void Tick();

    private:
        template<typename XCPMessageT, typename AVX3MessageT>
        class AssociatedInputTracker
        {
        public:
            // In the case where the default constructed AVX3MessageT indicates invalid values (http://hamctl/trac/ticket/10564),
            // a Initial Message Generator function can be provided to configure an alternative custom message.
            // This message will be sent until the Tracker is either updated with actual data, or the initial grace period expires.
            // After that point, the DefaultMessage will be sent as usual if data is not available.
            using InitialMessageGenerator = AVX3MessageT( HamJet::Types::HJTypes::AreaIndex,
                                                          HamJet::Types::HJTypes::ControlStationIndex,
                                                          HamJet::Types::HJTypes::OperatingPositionIndex );

            AssociatedInputTracker()
                : AssociatedInputTracker( HamJet::Protocols::ISO11783Protocol::Address::AddressNull,
                                          HamJet::Types::HJTypes::AreaIndex::None,
                                          HamJet::Types::HJTypes::ControlStationIndex::None,
                                          HamJet::Types::HJTypes::OperatingPositionIndex::None,
                                          nullptr )
            {
            }

            AssociatedInputTracker( HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                    HamJet::Types::HJTypes::AreaIndex area,
                                    HamJet::Types::HJTypes::ControlStationIndex controlStation,
                                    HamJet::Types::HJTypes::OperatingPositionIndex operatingPosition,
                                    InitialMessageGenerator* pinitialMessage ) :
                _area( area ),
                _controlStation( controlStation ),
                _operatingPosition( operatingPosition ),
                _sourceAddress( sourceAddress ),
                _sender(),
                _messageCache(),
                _changed( false ),
                _initialMessageCountdown( 0 )
            {
                if ( pinitialMessage != nullptr )
                {
                    _messageCache.Set( (*pinitialMessage)( area, controlStation, operatingPosition ) );
                    _initialMessageCountdown = _InitialMessageTicks;
                }
            }


            void Update( const XCPMessageT& received );

            void Tick();

            HamJet::Protocols::ISO11783Protocol::Address SourceAddress() const { return _sourceAddress; }

            // The default message is populated with the location fields, but will have default content values.
            // This is only sent when the message cache has expired, i.e., the Associated Input has ceased sending.
            AVX3MessageT DefaultMessage() const
            {
                AVX3MessageT msg {};

                msg.Area = _area;
                msg.ControlStation = _controlStation;
                msg.OperatingPosition = _operatingPosition;

                return msg;
            }

        private:
            // Update the message cache and perform change detection on the message contents.
            void UpdateCache( const AVX3MessageT& message )
            {
                if ( message != _messageCache.Value() )
                {
                    // _changed will be cleared on Send
                    _changed = true;
                }
                _messageCache.Set( message );
                _initialMessageCountdown = 0;
            }

            // The cache is being Tick'ed at 100ms, corresponding to an expiry of 3s.
            static constexpr int _ExpiryTicks = 3 * 10;
            using MessageCacheT = HamJet::RTE::Utilities::ExpiringCache<AVX3MessageT, _ExpiryTicks>;
            // If configured with an initial message, allow 2 minutes total for the cache to be updated before this value expires.
            static constexpr uint32_t _InitialMessageTicks = ( 2 * 60 * 10 ) - _ExpiryTicks;

            HamJet::Types::HJTypes::AreaIndex _area;
            HamJet::Types::HJTypes::ControlStationIndex _controlStation;
            HamJet::Types::HJTypes::OperatingPositionIndex _operatingPosition;

            HamJet::Protocols::ISO11783Protocol::Address _sourceAddress;
            RateLimitedSender _sender;
            MessageCacheT _messageCache;
            bool _changed;
            static_assert( _InitialMessageTicks <= UINT16_MAX );
            uint16_t _initialMessageCountdown = 0;
        };

        static constexpr uint32_t _MaximumOperatingPositions = HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumOperatingPositions;

        using ElectricAndHybridInputTracker = AssociatedInputTracker<HamJet::Protocols::XCProtocol::ElectricAndHybridButtonInput,
                                                                     HamJet::Protocols::AVX3Protocol::ElectricAndHybridButtonInput>;
        static inline HamJet::RTE::Collections::FixedSizeVector<ElectricAndHybridInputTracker, _MaximumOperatingPositions> _electricAndHybridInputTrackers;

        using OperatorHMIInputTracker = AssociatedInputTracker<HamJet::Protocols::XCProtocol::OperatorPositionButtonInput,
                                                               HamJet::Protocols::AVX3Protocol::OperatorHMIButtonInput>;
        static inline HamJet::RTE::Collections::FixedSizeVector<OperatorHMIInputTracker, _MaximumOperatingPositions> _operatorHMIInputTrackers;

        using SubSystemResetTracker = AssociatedInputTracker<HamJet::Protocols::XCProtocol::SubSystemReset,
                                                             HamJet::Protocols::AVX3Protocol::AlarmReset>;
        static inline HamJet::RTE::Collections::FixedSizeVector<SubSystemResetTracker, _MaximumOperatingPositions> _alarmResetTrackers;
    };

    template<>
    void XCPAssociatedInputManager::AssociatedInputTracker<HamJet::Protocols::XCProtocol::ElectricAndHybridButtonInput,
        HamJet::Protocols::AVX3Protocol::ElectricAndHybridButtonInput>::Update( const HamJet::Protocols::XCProtocol::ElectricAndHybridButtonInput& received );

    template<>
    void XCPAssociatedInputManager::AssociatedInputTracker<HamJet::Protocols::XCProtocol::OperatorPositionButtonInput,
        HamJet::Protocols::AVX3Protocol::OperatorHMIButtonInput>::Update( const HamJet::Protocols::XCProtocol::OperatorPositionButtonInput& received );

    template<>
    void XCPAssociatedInputManager::AssociatedInputTracker<HamJet::Protocols::XCProtocol::SubSystemReset,
        HamJet::Protocols::AVX3Protocol::AlarmReset>::Update( const HamJet::Protocols::XCProtocol::SubSystemReset& received );
}

