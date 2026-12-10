
#include "ESIUAddressManager.h"
#include "Generated/NetworkMap.h"
#include "EthernetMuxManager.h"
#include "ESIUControlInterface.h"
#include "DanfossECSModelManager.h"
#include "ElectricalSystemDirector.h"
#include "EnergyStorageSystemDirector.h"
#include "ESIUControlInterfaceParameters.h"
#include "AVX3SystemModel/ElectricalSystemLookup.h"

#include "HJIdentity/NodeIdentity.h"
#include "HJNetworkComms/NetworkStack.h"
#include "HJNetworkComms/NetworkService.h"
#include "XCTypes/Types.h"

#include <utility>

using namespace AVX3;
using namespace HamJet::Comms::ISO11783;
using namespace HamJet::Comms::Network;
using namespace HamJet::Types;
using namespace HamJet::Protocols;
using namespace HamJet::RTE::Collections;
using namespace HamJet::RTE::Diagnostics;

using HamJet::Characteristics::Identity::NodeIdentity;
using HamJet::Models::SystemModels::AVX3::ElectricalSystemLookup;

uint8_t ESIUAddressManager::_addressClaimMemory[];
HamJet::RTE::Memory::Heap ESIUAddressManager::_addressClaimHeap( _addressClaimMemory, _RequiredAddressClaimHeapSize );

uint8_t ESIUAddressManager::_nameDataMemory[];
HamJet::RTE::Memory::Heap ESIUAddressManager::_nameDataHeap( _nameDataMemory, _RequiredNameDataHeapSize );

ESIUAddressManager::AddressClaimVector ESIUAddressManager::_addressClaims;
ESIUAddressManager::AddressClaimVector ESIUAddressManager::_sharedAddressClaims;
uint8_t ESIUAddressManager::_retrySharedClaimCountdown[];
ESIUAddressManager::AddressClaimVector ESIUAddressManager::_exclusiveAddressClaims;

NetworkPortReference ESIUAddressManager::_network = NoNetwork;

namespace
{
    struct ClaimArguments
    {
        XCTypes::Address Address;
        XCTypes::Function Function;
        uint8_t Instance;
        bool IsExclusive;

        ClaimArguments( XCTypes::Address address, XCTypes::Function function, uint8_t instance, bool isExclusive )
            : Address(address), Function(function), Instance(instance), IsExclusive(isExclusive) { }

        // Default constructor to keep the Vector happy.
        ClaimArguments()
            : Address(), Function(), Instance(0), IsExclusive(false) { }
    };
}

void ESIUAddressManager::Configure()
{
    // At this point we have attempted to load a Node Record AND the External Network has been established - guaranteed
    _network = NetworkStack::NetworkReference( NetworkPortID::ExternalNetwork0 );
    _DEBUG_ASSERT_( _network != NoNetwork );

    // Release any existing claims from a previous Binding.
    for ( auto& iter : _addressClaims )
    {
        auto& claim = iter.Item();
        claim.ReleaseClaimedAddress();
        claim.Stop();
    }

    _addressClaims.Clear();
    _sharedAddressClaims.Clear();
    std::fill( std::begin( _retrySharedClaimCountdown ), std::end( _retrySharedClaimCountdown ), _TicksBeforeRetrySharedClaim );
    _exclusiveAddressClaims.Clear();

    _nameDataHeap.Clear();
    _addressClaimHeap.Clear();

    if ( !ESIUControlInterface::NodeRecordExists() )
    {
        // Attach an empty set of claims and return.
        auto* pport = NetworkService::Port( _network );
        pport->AttachAddressClaims( _addressClaims );
        return;
    }

    FixedSizeVector<ClaimArguments, ESIUAddressManager::MaxAddressClaims> claimArguments;

    if ( ESIUControlInterface::Configuration().EHDUInterfaceIsFitted )
    {

        // Claim the addresses for any bound propulsion lines. These addresses should always be exclusive to this ESIU
        // because we don't currently bind a propulsion line to multiple ESIUs.
        auto& binding = ESIUControlInterface::Binding();

        for ( uint8_t i = 0; i < binding.AVX3.PropulsionLineCount; i++ )
        {
            auto& pline = binding.AVX3.PropulsionLine[i];

            auto electricPropulsionAddress = ESIUControlInterfaceParameters::EHDUElectricPropulsionAddress( pline.Location );
            if ( IsInRange( electricPropulsionAddress ) )
            {
                claimArguments.Add( { electricPropulsionAddress, XCTypes::Function::ElectricPowertrain, i, true } );
            }
        }

        // The HVPowerSystem address can be shared between multiple ESIUs, in which case, only the ESIU that has the
        // ethernet Mux will actually send. If the ethernet Mux is not configured then we assume that the HVPowerSystem
        // address is exclusive, i.e., we always claim it.
        const bool haveRedundantPeer = IsInRange( ESIUControlInterfaceParameters::RedundantPeerNegotiationPort() );

        // Request the scopes we have bound from the SystemModel managed Lookup, then find the corresponding parameter address for that scope.
        for ( const auto& scope : ElectricalSystemLookup::ElectricalSystemScopes() )
        {
            auto hvPowerSystemAddress = ESIUControlInterfaceParameters::EHDUHVPowerSystemAddress( scope );

            if ( IsInRange( hvPowerSystemAddress ) )
            {
                uint8_t functionInstance = 0;
                switch ( hvPowerSystemAddress )
                {
                case XCTypes::Address::HighVoltagePowerSystem1:
                    functionInstance = 1;
                    break;
                case XCTypes::Address::HighVoltagePowerSystem2:
                    functionInstance = 2;
                    break;
                default:
                    // Unexpected HVPowerSystem Address
                    // PENDING: Support XCP addressing for more than 2 electrical systems.
                    _DEBUG_ASSERT_( false );
                }

                if ( functionInstance != 0 )
                {
                    claimArguments.Add( { hvPowerSystemAddress, XCTypes::Function::HighVoltagePowerSystem, functionInstance, !haveRedundantPeer } );
                }
            }
        }
    }

    for ( auto addrFunction : claimArguments )
    {
        // Create the name data in "NonConfigurable" mode, so we're assuming that the fixed address will be available
        auto* pname = new( _nameDataHeap ) AddressClaimNameData( NodeIdentity::UnitGUID(),
                                                                    (uint8_t)addrFunction.Function,
                                                                    addrFunction.Instance,
                                                                    AddressClaimSTM::Mode::NonConfigurable );
        if ( pname != nullptr )
        {
            // As we're in NonConfigurable mode, the first/last addresses won't actually be used, but we must provide a valid
            // range regardless.
            auto* pclaim = new( _addressClaimHeap ) AddressClaimSTM(
                                                        *pname,
                                                        static_cast<ISO11783Protocol::Address>( addrFunction.Address.BaseValue() ),
                                                        ISO11783Protocol::Address::AddressFirst,
                                                        ISO11783Protocol::Address::AddressLast );
            if ( pclaim != nullptr )
            {
                _addressClaims.Add( *pclaim );

                if ( addrFunction.IsExclusive )
                {
                    _exclusiveAddressClaims.Add( *pclaim );
                }
                else
                {
                    _sharedAddressClaims.Add( *pclaim );
                }
            }
            else
            {
                _DEBUG_ASSERT_( false );
                Trace::WriteLine( "Failed to allocate address claim! ");
            }
        }
        else
        {
            _DEBUG_ASSERT_( false );
            Trace::WriteLine( "Failed to allocate name data! ");
        }
    }

    // Attach the claims
    auto* pport = NetworkService::Port( _network );
    pport->AttachAddressClaims( _addressClaims );
}

void AVX3::ESIUAddressManager::HandleNewParametersLoaded()
{
    if ( NetworkStack::NetworkReference( NetworkPortID::ExternalNetwork0 ) != NoNetwork )
    {
        // This is a new Binding attempt - Re-configure
        Configure();
    }
    // else - this is the initial load of a Node Record at start-up
    // We need to delay the first call to Configure() until AFTER the External Network has been built.
}

void ESIUAddressManager::HandleExternalNetwork0Established( HamJet::Comms::Network::NetworkPortReference networkReference )
{
    Configure();
}

void ESIUAddressManager::Tick()
{
    SetClaimState();
}

XCTypes::Address ESIUAddressManager::GetHVPowerSystemAddress( HJTypes::ElectricalSystemScope scope )
{
    auto hvPowerSystemAddress = ESIUControlInterfaceParameters::EHDUHVPowerSystemAddress( scope );
    return AddressIsClaimed( hvPowerSystemAddress ) ? hvPowerSystemAddress : XCTypes::Address();
}

XCTypes::Address ESIUAddressManager::GetElectricPropulsionAddress( HJTypes::PropulsionLineLocation location )
{
    auto electricPropulsionAddress = ESIUControlInterfaceParameters::EHDUElectricPropulsionAddress( location );
    return AddressIsClaimed( electricPropulsionAddress ) ? electricPropulsionAddress : XCTypes::Address();
}

void ESIUAddressManager::SetClaimState()
{
    // Start claiming the exclusive addresses. These claims need to be started _after_ the call to Configure() because
    // the external network's claim data is cleared in HandleNewNodeRecord().
    for ( auto& iter : _exclusiveAddressClaims )
    {
        auto& claim = iter.Item();
        if ( claim.GetState() == BaseAddressClaimSTM::State::Idle )
        {
            claim.Start();
        }
    }

    for ( auto& iter : _sharedAddressClaims )
    {
        auto& claim = iter.Item();
        auto& countdown = _retrySharedClaimCountdown[iter.Index()];

        // We only claim the shared addresses if we have the EthernetMux, and we have a link to the upstream data
        // (from either the ECS or BSC).
        // We can't check the Mux alone because if our Ethernet link is severed, we lose connection to our peers,
        // which can result in both peers having the Mux.
        if ( EthernetMuxManager::HasMux() &&
             ( !ElectricalSystemDirector::ExternalCommunicationsLost() ||
               EnergyStorageSystemDirector::HasCommsToAnyBatterySystemController() ) )
        {
            if ( countdown != 0 )
            {
                --countdown;
            }
            if ( claim.GetState() == BaseAddressClaimSTM::State::Idle ||
                 ( ( claim.GetState() == BaseAddressClaimSTM::State::CouldntClaim ) && countdown == 0 ) )
            {
                claim.Start();
                countdown = _TicksBeforeRetrySharedClaim;
            }
            // else - claim already started.
        }
        else
        {
            claim.ReleaseClaimedAddress();
            claim.Stop();
            countdown = _TicksBeforeRetrySharedClaim;
        }
    }
}

bool ESIUAddressManager::AddressIsClaimed( XCTypes::Address address )
{
    for ( const auto& iter : _addressClaims )
    {
        const auto& claim = iter.Item();
        // Returns ::AddressNull if the address is not claimed yet
        if ( claim.ClaimedAddress() == address )
        {
            return true;
        }
    }
    return false;
}

void ESIUAddressManager::ResetRetryCountdown( ISO11783Protocol::Address sourceAddress )
{
    for ( auto& iter : _sharedAddressClaims )
    {
        auto& claim = iter.Item();
        if ( claim.Address() == sourceAddress )
        {
            _retrySharedClaimCountdown[iter.Index()] = _TicksBeforeRetrySharedClaim;
        }
    }
}
