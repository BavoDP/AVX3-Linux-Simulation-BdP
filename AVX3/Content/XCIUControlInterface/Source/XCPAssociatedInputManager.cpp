#include "XCPAssociatedInputManager.h"
#include "XCPAddressManager.h"
#include "MembershipManager.h"
#include "SystemModelManager.h"
#include "XCIUControlInterfaceParameters.h"
#include "XCPAlarmManager.h"
#include "HJTypes/Convert.h"

using namespace AVX3;
using namespace HamJet::Protocols;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types;

using HamJet::Comms::Network::NetworkPortReference;
using HamJet::Models::SystemModels::AVX3::GlobalControlStationIndex;

namespace
{
    // The Electric And Hybrid Input message has a set of array fields, each corresponding to a single Electrical System:
    static constexpr uint32_t ElectricalSystemCount = 2;
    // They are all of the same size:
    static_assert( AVX3Protocol::ElectricAndHybridButtonInput::ClearElectricalSystemFaultsCapacity == ElectricalSystemCount );
    static_assert( AVX3Protocol::ElectricAndHybridButtonInput::ElectricalSystemStopCapacity == ElectricalSystemCount );
    static_assert( AVX3Protocol::ElectricAndHybridButtonInput::ElectricalSystemSwitchboardStartCapacity == ElectricalSystemCount );
    static_assert( AVX3Protocol::ElectricAndHybridButtonInput::ElectricalSystemGensetStartCapacity == ElectricalSystemCount );
    static_assert( AVX3Protocol::ElectricAndHybridButtonInput::BeginGensetWarmUpCapacity == ElectricalSystemCount );
    static_assert( AVX3Protocol::ElectricAndHybridButtonInput::CancelGensetWarmUpCapacity == ElectricalSystemCount );

    // Create an array of the correct size to provide to the constructor:
    constexpr Discrete AllElectricalSystems[]
    {
        Discrete::NotFitted, Discrete::NotFitted
    };
    static_assert( std::size( AllElectricalSystems ) == ElectricalSystemCount );

    AVX3Protocol::ElectricAndHybridButtonInput InitialElectricAndHybridInputMessage( AreaIndex area,
                                                                                     ControlStationIndex controlStation,
                                                                                     OperatingPositionIndex operatingPosition )
    {
        return
        {
            area, controlStation, operatingPosition,
            Discrete::NotFitted, Discrete::NotFitted, Discrete::NotFitted, Discrete::NotFitted, Discrete::NotFitted,
            AllElectricalSystems, ElectricalSystemCount,
            Discrete::NotFitted, Discrete::NotFitted, Discrete::NotFitted, Discrete::NotFitted,
            AllElectricalSystems, ElectricalSystemCount,
            AllElectricalSystems, ElectricalSystemCount,
            AllElectricalSystems, ElectricalSystemCount,
            AllElectricalSystems, ElectricalSystemCount,
            AllElectricalSystems, ElectricalSystemCount
        };
    }
}

void XCPAssociatedInputManager::HandleSystemModelUpdated()
{
    _electricAndHybridInputTrackers.Clear();
    _operatorHMIInputTrackers.Clear();
    _alarmResetTrackers.Clear();

    auto& systemModel = SystemModelManager::Instance().SystemModel();
    uint_fast8_t operatingPositionGlobalIndex = 0;

    for ( auto& controlStationIter : systemModel.ControlStations() )
    {
        auto& controlStation = controlStationIter.Item();
        for ( const auto& operatingPositionIter : controlStation.OperatingPositions() )
        {
            const auto& operatingPosition = operatingPositionIter.Item();
            auto sourceAddress = XCIUControlInterfaceParameters::AssociatedOperatorHMISourceAddress( operatingPositionGlobalIndex );

            if ( ( sourceAddress != ISO11783Protocol::Address::AddressNull ) &&
                 operatingPosition.AssociatedOperatorHMIIsFitted() )
            {
                const auto area = controlStation.AreaIndex();
                const auto station = controlStation.Index();
                const auto position = operatingPosition.Index();
                // The default message for ElectricAndHybridButtonInput is populated with Discrete::Error,
                // so we need to provide an alternative initial message to avoid Alarms on slow EHDU boots.
                // http://hamctl/trac/ticket/10564
                _electricAndHybridInputTrackers.Add( { sourceAddress, area, station, position, &InitialElectricAndHybridInputMessage } );
                // The default messages for OperatorHMIInput and AlarmReset are valid no-ops, so no need to specify a custom initial message
                _operatorHMIInputTrackers.Add( { sourceAddress, area, station, position, nullptr } );
                _alarmResetTrackers.Add( { sourceAddress, area, station, position, nullptr } );
            }

            operatingPositionGlobalIndex++;
        }
    }
}

void XCPAssociatedInputManager::HandleElectricAndHybridButtonInput( const XCProtocol::ElectricAndHybridButtonInput& message,
                                                                    NetworkPortReference sourceNetwork,
                                                                    ISO11783Protocol::Address sourceAddress )
{

    for ( auto& tracker : _electricAndHybridInputTrackers )
    {
        if ( sourceAddress == tracker.SourceAddress() )
        {
            tracker.Update( message );
            break;
        }
    }
}

void XCPAssociatedInputManager::HandleOperatorPositionButtonInput( const XCProtocol::OperatorPositionButtonInput& message,
                                                                 NetworkPortReference sourceNetwork,
                                                                 ISO11783Protocol::Address sourceAddress )
{
    for ( auto& tracker : _operatorHMIInputTrackers )
    {
        if ( sourceAddress == tracker.SourceAddress() )
        {
            tracker.Update( message );
            break;
        }
    }
}

void XCPAssociatedInputManager::HandleSubSystemReset( const XCProtocol::SubSystemReset& message,
                                                      NetworkPortReference sourceNetwork,
                                                      ISO11783Protocol::Address sourceAddress )
{
    for ( auto& tracker : _alarmResetTrackers )
    {
        if ( sourceAddress == tracker.SourceAddress() )
        {
            tracker.Update( message );
            break;
        }
    }
}

void XCPAssociatedInputManager::Tick()
{
    auto tickTrackers = []( auto& trackers )
    {
        for ( auto& tracker : trackers )
        {
            tracker.Tick();
        }
    };

    tickTrackers( _electricAndHybridInputTrackers );
    tickTrackers( _operatorHMIInputTrackers );
    tickTrackers( _alarmResetTrackers );
}

template<>
void XCPAssociatedInputManager::AssociatedInputTracker<XCProtocol::ElectricAndHybridButtonInput,
    AVX3Protocol::ElectricAndHybridButtonInput>::Update( const XCProtocol::ElectricAndHybridButtonInput& received )
{
    const HJTypes::Discrete clearElectricalSystemFaultsButtons[]
    {
        ToDiscrete( received.ClearElectricalSystemFaults[0] ),
        ToDiscrete( received.ClearElectricalSystemFaults[1] )
    };

    const HJTypes::Discrete electricalSystemStopButtons[]
    {
        ToDiscrete( received.ElectricalSystemStop[0] ),
        ToDiscrete( received.ElectricalSystemStop[1] )
    };

    const HJTypes::Discrete electricalSystemSwitchboardStartButtons[]
    {
        ToDiscrete( received.ElectricalSystemSwitchboardStart[0] ),
        ToDiscrete( received.ElectricalSystemSwitchboardStart[1] )
    };

    const HJTypes::Discrete electricalSystemGensetStartButtons[]
    {
        ToDiscrete( received.ElectricalSystemGensetStart[0] ),
        ToDiscrete( received.ElectricalSystemGensetStart[1] )
    };

    const HJTypes::Discrete gensetWarmUpBeginButtons[]
    {
        ToDiscrete( received.BeginGensetWarmUp[0] ),
        ToDiscrete( received.BeginGensetWarmUp[1] )
    };

    const HJTypes::Discrete gensetWarmUpCancelButtons[]
    {
        ToDiscrete( received.CancelGensetWarmUp[0] ),
        ToDiscrete( received.CancelGensetWarmUp[1] )
    };

    AVX3Protocol::ElectricAndHybridButtonInput message(
        _area,
        _controlStation,
        _operatingPosition,
        ToDiscrete( received.HybridAutomatic ),
        ToDiscrete( received.HybridElectric ),
        ToDiscrete( received.HybridDiesel ),
        ToDiscrete( received.HybridGeneration ),
        ToDiscrete( received.HybridBoost ),
        clearElectricalSystemFaultsButtons,
        std::size( clearElectricalSystemFaultsButtons ),
        ToDiscrete( received.HybridGensetNominal ),
        ToDiscrete( received.HybridGensetMaximum ),
        ToDiscrete( received.ShoreChargingStart ),
        ToDiscrete( received.ShoreChargingStop ),
        electricalSystemStopButtons,
        std::size( electricalSystemStopButtons ),
        electricalSystemSwitchboardStartButtons,
        std::size( electricalSystemSwitchboardStartButtons ),
        electricalSystemGensetStartButtons,
        std::size( electricalSystemGensetStartButtons ),
        gensetWarmUpBeginButtons,
        std::size( gensetWarmUpBeginButtons ),
        gensetWarmUpCancelButtons,
        std::size( gensetWarmUpCancelButtons ) );

    static_assert( AVX3Protocol::ElectricAndHybridButtonInput::ClearElectricalSystemFaultsCapacity == 2 &&
                   XCProtocol::ElectricAndHybridButtonInput::ClearElectricalSystemFaultsCapacity == 2,
                   "Invalid assumptions about ClearElectricalSystemFaults array capacity" );
    static_assert( AVX3Protocol::ElectricAndHybridButtonInput::ElectricalSystemStopCapacity == 2 &&
                   XCProtocol::ElectricAndHybridButtonInput::ElectricalSystemStopCapacity == 2,
                   "Invalid assumptions about ElectricalSystemStop array capacity" );
    static_assert( AVX3Protocol::ElectricAndHybridButtonInput::ElectricalSystemSwitchboardStartCapacity == 2 &&
                   XCProtocol::ElectricAndHybridButtonInput::ElectricalSystemSwitchboardStartCapacity == 2,
                   "Invalid assumptions about ElectricalSystemSwitchboardStart array capacity" );
    static_assert( AVX3Protocol::ElectricAndHybridButtonInput::ElectricalSystemGensetStartCapacity == 2 &&
                   XCProtocol::ElectricAndHybridButtonInput::ElectricalSystemGensetStartCapacity == 2,
                   "Invalid assumptions about ElectricalSystemGensetStart array capacity" );
    static_assert( AVX3Protocol::ElectricAndHybridButtonInput::BeginGensetWarmUpCapacity == 2 &&
                   XCProtocol::ElectricAndHybridButtonInput::BeginGensetWarmUpCapacity == 2,
                   "Invalid assumptions about BeginGensetWarmUp array capacity" );
    static_assert( AVX3Protocol::ElectricAndHybridButtonInput::CancelGensetWarmUpCapacity == 2 &&
                   XCProtocol::ElectricAndHybridButtonInput::CancelGensetWarmUpCapacity == 2,
                   "Invalid assumptions about CancelGensetWarmUp array capacity" );

    UpdateCache( message );
}

template<>
void XCPAssociatedInputManager::AssociatedInputTracker<XCProtocol::OperatorPositionButtonInput,
    AVX3Protocol::OperatorHMIButtonInput>::Update( const XCProtocol::OperatorPositionButtonInput& received )
{
    AVX3Protocol::OperatorHMIButtonInput message( DefaultMessage() );
    message.AlarmAckOrSilence = HJTypes::Convert::ToButtonState( ToDiscrete( received.AlarmAckOrSilence ) );

    UpdateCache( message );
}

template<>
void XCPAssociatedInputManager::AssociatedInputTracker<XCProtocol::SubSystemReset,
    AVX3Protocol::AlarmReset>::Update( const XCProtocol::SubSystemReset& received )
{
    const auto* ptrackedAlarm = XCPAlarmManager::FindAlarm( received );
    if ( ptrackedAlarm != nullptr )
    {
        // We only send populated instances of the AlarmReset message when the corresponding XCP message is received.
        // If no reset has been received, then we send the tracker's message, which has ID and SubCode of None.
        AVX3Protocol::AlarmReset message(
            _area,
            _controlStation,
            _operatingPosition,
            ptrackedAlarm->ID,
            (AVX3Types::NotificationSubCodeKey)ptrackedAlarm->SubCode.CreateKey()
        );

        UpdateCache( message );
    }
}

template<typename XCPMessageT, typename AVX3MessageT>
void XCPAssociatedInputManager::AssociatedInputTracker<XCPMessageT, AVX3MessageT>::Tick()
{
    bool wasFunctional = _messageCache.IsFunctional();
    if ( _initialMessageCountdown > 0 )
    {
        // Artificially extend the initial message by not Ticking the cache
        _initialMessageCountdown--;
    }
    else
    {
        _messageCache.Tick();
    }

    if ( _messageCache.IsFunctional() )
    {
        // Need to copy a value of the message because RateLimitedSender::Send takes a pointer to non-const.
        AVX3MessageT toSend = _messageCache.Value();
        _sender.Send( &toSend, _changed, MembershipManager::MembershipTxNetwork() );
        _changed = false;
    }
    else
    {
        // If our received messages have expired, send the default message - i.e., only the location fields are populated.
        auto defaultMessage = DefaultMessage();
        _DEBUG_ASSERT_( ( defaultMessage.Area != AreaIndex::None ) &&
                        ( defaultMessage.ControlStation != ControlStationIndex::None ) &&
                        ( defaultMessage.OperatingPosition != OperatingPositionIndex::None ) );

        if ( ( defaultMessage.Area != AreaIndex::None ) &&
             ( defaultMessage.ControlStation != ControlStationIndex::None ) &&
             ( defaultMessage.OperatingPosition != OperatingPositionIndex::None ) )
        {
            // We treat a change from functional to non-functional as a change to ensure that the default message is sent immediately on expiry.
            _sender.Send( &defaultMessage, wasFunctional, MembershipManager::MembershipTxNetwork() );
        }
    }
}

