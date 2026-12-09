/// Ethernet Mux Manager
///

#include "EthernetMuxManager.h"
#include "ESIUControlInterfaceParameters.h"
#include "HJIdentity/NodeIdentity.h"
#include "HamRTime/Timing/SystemTick.h"
#include "HJInternetComms/InternetStack.h"
#include "OperatingConditionManager.h"
#include "DanfossECSModelManager.h"
#include "ElectricalSystemDirector.h"
#include "ElectricalSystemCounters.h"
#include "SystemModelManager.h"

using AVX3::EthernetMuxManager;
using AVX3::EthernetMuxManagerDiagnostics;

using namespace HamJet::Comms::Internet;

using HamJet::RTE::Threading::AutoLock;
using HamJet::RTE::Timing::SystemTick;

using HamJet::Characteristics::Identity::NodeIdentity;

using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Data::Utilities;

namespace
{
    void TraceMuxChange( bool wantMux, bool hasMux )
    {
        using HamJet::RTE::Diagnostics::Trace;
        static bool wantedMux = false;
        static bool hadMux = false;

        if ( wantedMux != wantMux )
        {
            Trace::WriteLine( wantedMux ? "Giving up Mux" : "Claiming Mux" );
        }

        if ( hadMux != hasMux )
        {
            Trace::WriteLine( hadMux ? "Lost Mux" : "Gained Mux" );
        }

        wantedMux = wantMux;
        hadMux = hasMux;
    }

    IPv4Address LocalIPAddress()
    {
        if ( const auto* pinterface = InternetStack::NetworkInterface( IPNetworkInterfaceID::Ethernet );
             pinterface != nullptr )
        {
            return HamJet::Types::HJTypes::Convert::UInt32ToIPv4Address( pinterface->IPAddress() );
        }
        return IPv4Address::Invalid;
    }
}

EthernetMuxManager::PeerStatusMap EthernetMuxManager::_peerStatus;

void EthernetMuxManager::HandleNewParametersLoaded()
{
    AutoLock lock( _mutex );
    // We reset the Mux's state when we get a new NodeRecord. It will be re-initialised on next Tick(). This was done
    // because we want to handle the case that it cannot be initialised right now e.g. due to the network being down.
    if ( _mux.has_value() )
    {
        UDPService::Instance().Close( &_mux.value().Client );
    }

    _muxIsFitted = false;
    _mux.reset();
    _diagnostics = {};
    _peerStatus.Clear();

    // Initialise it now if we can.
    InitialiseMuxIfRequired();
}

void EthernetMuxManager::InitialiseMuxIfRequired()
{
    if ( !UDPService::Exists() )
    {
        return;
    }

    // This should only be called while the lock is asserted.
    if ( !_mux.has_value() )
    {
        // PENDING: We could turn this completely off with another Parameter, but for now we are depending on an invalid IP Address
        // (0.0.0.0) as the DisabledDefault. This should be disabled whenever there is not an ethernet-based interface in use,
        // or when the ESIU already has exclusive access to the ECS/ESS.
        // We could *almost* do nothing here and depend on the UDPService to refuse to give us a UDPClient for an invalid IP,
        // however in Simulation the IP Address will be ignored in favour of it always being a Broadcast on LocalHost.
        //
        // Note that this code does not assume that this is a Broadcast address: it is required to be a Broadcast address if there is
        // more than one Peer (in which case the Port or Network/subnet must be unique per ECS), but if there is only one Peer it may be
        // that Peer's specific address.
        const auto peerIP = ESIUControlInterfaceParameters::RedundantPeerIPAddress();
        const auto port = ESIUControlInterfaceParameters::RedundantPeerNegotiationPort();

        if ( ( peerIP != IPv4Address::Invalid ) && IsInRange( port ) )
        {
            _muxIsFitted = true;
            _diagnostics.MuxIsFitted = true;

            auto* pclient = UDPService::Instance().Open( { peerIP, (uint16_t)port.BaseValue() }, &_dataReceived );

            if ( pclient != nullptr )
            {
                // Use the Node GUID as a guaranteed unique, static priority
                _mux.emplace( NodeIdentity::NodeGUID().BaseValue(), *pclient );
            }
        }
    }
}

void EthernetMuxManager::Tick()
{
    AutoLock lock( _mutex );

    // If we failed to initiliase on NodeRecord load, then we need to try again.
    InitialiseMuxIfRequired();

    if ( !_mux.has_value() )
    {
        return;
    }

    auto& [mux, client] = _mux.value();
    // PENDING: Any other criteria. For now the Danfoss ECS is the only mux-protected Modbus client, so
    // is the only one we need to worry about here.
    mux.SetSuitability( OperatingConditionManager::IsOperational() &&
                        !ElectricalSystemDirector::ExternalCommunicationsLost() );

    uint8_t buffer[NegotiatedMultiplexerData::EncodedSize + ElectricalSystemStatus::MaximumEncodedSize];
    Packer packer{ buffer, std::size( buffer ) };
    mux.Data().PackInto( packer );
    LocalElectricalSystemStatus().PackInto( packer );

    // If we can't send, another member will take the Mux and we will end up with double-writes.
    // We don't really expect to see an Error here, but if we do, relinquish.
    if ( client.Send( buffer, static_cast<uint16_t>( std::size( buffer ) ) ) != ErrorNo::ErrorOK )
    {
        // It's fine to call this multiple times, as long as the second time we only set it to false, so that
        // it combines rather than overwriting what was set earlier. Setting to true above then false here is fine too,
        // as setting true has no immediate effect.
        mux.SetSuitability( false );
    }

    mux.Tick();

    if ( _Trace )
    {
        TraceMuxChange( mux.WantMux(), mux.HasMux() );
    }

    // Update Diagnostics. Note that MuxIsFitted is handled elsewhere.
    _diagnostics.HasMux = mux.HasMux();
    _diagnostics.WantMux = mux.WantMux();

    // Tick the ExpiringCache for each Peer:
    for ( auto& item : _peerStatus )
    {
        item.Item2.Tick();
    }
}

Discrete EthernetMuxManager::MuxState()
{
    AutoLock lock( _mutex );

    if ( _muxIsFitted )
    {
        if ( _mux.has_value() )
        {
            return _mux.value().Mux.HasMux() ? Discrete::On : Discrete::Off;
        }
        else
        {
            // If we expect a Mux to be fitted, but it wasn't created for some reason, then report ::Error.
            return Discrete::Error;
        }
    }

    return Discrete::NotFitted;
}

bool EthernetMuxManager::HasMux()
{
    AutoLock lock( _mutex );

    // If we don't have a Mux (it isn't fitted or it failed to initialise), then we should return true because
    // we might have a failure with the Mux's comms, but still might be able to control the ECS. We'd prefer to
    // double-control the ECS than go completely silent and lose all control!
    return !_mux.has_value() || _mux.value().Mux.HasMux();
}

bool EthernetMuxManager::AnyPeerRequiresPowerplant()
{
    AutoLock lock( _mutex );

    if ( !_mux.has_value() )
    {
        return false;
    }
    // We have been filtered out of the list already:
    const auto peerRequiresPowerplant = []( const PeerStatusMap::value_type& peer )
    {
        return ( peer.Item2.IsFunctional() && peer.Item2.Value().RequiresPowerplant );
    };
    return std::any_of( _peerStatus.begin(), _peerStatus.end(), peerRequiresPowerplant );
}

bool EthernetMuxManager::AnyPeerSystemResetIsRequired()
{
    AutoLock lock( _mutex );

    if ( !_mux.has_value() )
    {
        return false;
    }
    // We have been filtered out of the list already:
    const auto peerRequiresReset = []( const PeerStatusMap::value_type& peer )
    {
        return ( peer.Item2.IsFunctional() && peer.Item2.Value().SystemResetIsRequired );
    };
    return std::any_of( _peerStatus.begin(), _peerStatus.end(), peerRequiresReset );
}

ValidatedUInt16 EthernetMuxManager::HighestPeerShoreChargingPlugLockCount( uint8_t inlet )
{
    AutoLock lock( _mutex );

    if ( !_mux.has_value() || inlet >= ChargeControllerManager::MaximumInletsPerChargeController )
    {
        return ValidatedUInt16::Error;
    }
    // We have been filtered out of the list already:
    ValidatedUInt16 result = ValidatedUInt16::NotFitted;
    // Return the maximum, In-Range, functional value for the given inlet index, or Not Fitted if none match that criteria
    for ( const auto& peer : _peerStatus )
    {
        if ( peer.Item2.IsFunctional() )
        {
            const auto& peerCycleCount = peer.Item2.Value().ShoreChargingPlugLockCount[inlet];
            if ( IsInRange( peerCycleCount ) &&
                 ( !IsInRange( result ) || ( peerCycleCount > result ) ) )
            {
                result = peerCycleCount;
            }
        }
    }

    return result;
}

PowerUltraHighBipolar EthernetMuxManager::RequiredPropulsionPower( PropulsionLineLocation location )
{
    AutoLock lock( _mutex );

    if ( !_mux.has_value() )
    {
        return PowerUltraHighBipolar::NotFitted;
    }
    // We have been filtered out of the list already:
    PowerUltraHighBipolar result = PowerUltraHighBipolar::NotFitted;
    // Return the maximum, In-Range, functional value for the given Location, or Not Fitted if none match that criteria
    for ( const auto& peer : _peerStatus )
    {
        if ( peer.Item2.IsFunctional() )
        {
            const auto& requiredPower = peer.Item2.Value().RequiredPower;
            if ( const auto* ppower = requiredPower.At( location );
                 ( ppower != nullptr ) && HamJet::Types::IsInRange( *ppower ) )
            {
                if ( !HamJet::Types::IsInRange( result ) || ( *ppower > result ) )
                {
                    result = *ppower;
                }
            }
        }
    }

    return result;
}

uint16_t EthernetMuxManager::TotalPeerCount()
{
    AutoLock lock( _mutex );

    if ( !_mux.has_value() )
    {
        return false;
    }
    // We have been filtered out of the list already:
    return _peerStatus.Count();
}

uint16_t EthernetMuxManager::CurrentPeerCount()
{
    AutoLock lock( _mutex );

    if ( !_mux.has_value() )
    {
        return false;
    }
    // We have been filtered out of the list already:
    const auto isNotExpired = []( const PeerStatusMap::value_type& peer )
    {
        return peer.Item2.IsFunctional();
    };
    return std::count_if( _peerStatus.begin(), _peerStatus.end(), isNotExpired );
}

auto EthernetMuxManager::LocalElectricalSystemStatus() -> ElectricalSystemStatus
{
    bool requiresPowerplant = false;
    bool systemResetIsRequired = false;
    if ( ElectricalSystemDirector::Exists() )
    {
        requiresPowerplant = ElectricalSystemDirector::Instance().PowerplantIsRequired();
        systemResetIsRequired = ElectricalSystemDirector::Instance().SystemResetIsRequired();
    }

    ElectricalSystemStatus::PowerMap requiredPower;
    if ( SystemModelManager::Exists() )
    {
        const auto& propulsionLines = SystemModelManager::Instance().SystemModel().PropulsionLines();
        for ( const auto& iter : propulsionLines )
        {
            if ( const auto* poutputController = iter.Item().PropulsionOutputController();
                 poutputController != nullptr )
            {
                requiredPower.Insert(
                    {
                        iter.Item().BoundLocation(),
                        poutputController->ElectricMachinePowerOutput().Value( PowerUltraHighBipolar::Error )
                    } );
            }
        }
    }
    HJTypes::ValidatedUInt16 shoreChargingPlugLockCount = ElectricalSystemCounters::ShoreChargingPlugLockCount( 0 );
    return ElectricalSystemStatus{ requiresPowerplant, requiredPower, systemResetIsRequired, shoreChargingPlugLockCount };
}

void EthernetMuxManager::HandlePeerData( const HamJet::Comms::Internet::UDPSocket& socket, const uint8_t* pdata, uint32_t count )
{
    AutoLock lock( _mutex );

    if ( !_mux.has_value() )
    {
        return;
    }

    constexpr auto minimumSize = ( NegotiatedMultiplexerData::EncodedSize + ElectricalSystemStatus::MinimumEncodedSize );
    constexpr auto maximumSize = ( NegotiatedMultiplexerData::EncodedSize + ElectricalSystemStatus::MaximumEncodedSize );
    if ( ( count < minimumSize ) || ( count > maximumSize  ) )
    {
        // Truncated or extended data: likely a misconfigured port, or incompatible SW
        _DEBUG_ASSERT_( false );
        // Drop the packet...
        return;
    }

    Unpacker unpacker{ pdata, count };
    const NegotiatedMultiplexerData peerData{ unpacker };

    auto& mux = _mux.value().Mux;
    mux.HandlePeerData( peerData );

    const ElectricalSystemStatus peerStatus{ unpacker };

    // Note this may include Data that we see from ourselves, if we are configured with a broadcast UDP client!
    // The Mux is set up to handle this properly by design, however we need to avoid tracking our own status as
    // if we are a Peer to ourselves. We could track ourselves too, and then filter out where needed, but as we
    // *always* need to filter ourselves out, it's much more efficient to do it here.
    // If we have only one Peer and are set up to talk to it directly, this won't affect us on HW, but will in
    // Simulation where everything is broadcast.
    const bool isFromUs = ( mux.Data().Priority == peerData.Priority );
    if ( !isFromUs )
    {
        // Make sure it's in the list, will have no effect if it already is:
        _peerStatus.Insert( { peerData.Priority, {} } );
        // Then find and update the entry for this peer:
        if ( auto* ppeer = _peerStatus.At( peerData.Priority ) )
        {
            ppeer->Set( peerStatus );
        }
    }

    // Update Diagnostics.
    if ( peerData.HasMux && !isFromUs )
    {
        _diagnostics.MuxHolderNodeGUID = peerData.Priority;
        _diagnostics.MuxHolderIPAddress = socket.Address;
    }
    else if ( mux.HasMux() )
    {
        _diagnostics.MuxHolderNodeGUID = mux.Data().Priority;
        _diagnostics.MuxHolderIPAddress = LocalIPAddress();
    }
    else
    {
        // Another Peer has the Mux, leave these Diagnostics alone
    }
}
