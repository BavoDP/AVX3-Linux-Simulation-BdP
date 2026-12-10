/// HRIURemoteInterface-specific HMI
///

// Includes
#include "HRIURemoteInterface.h"
#include "StatusLamp.h"
#include "FaultMonitor.h"
#include "LampTester.h"
#include "AxisMonitor.h"
#include "ExternalAxis.h"
#include "ExternalIndicator.h"
#include "InputSwitch.h"
#include "ControlLamp.h"
#include "AdvancedControlsLamp.h"
#include "GPIOInput.h"
#include "HRIURemoteInterfaceButtonMonitor.h"
#include "HRIUmainPowerMonitor.h"
#include "HRUFrameTunnelManager.h"
#include "RemoteInterfaceManager.h"

#include "Generated/NetworkMap.h"
#include "Generated/HWMap.h"
#include "AVX3SystemModel/SystemConstraints.h"
#include "AVX3Population/HRIUmainPopulation.h"
#include "AVX3Calibration/HRIUmainCalibration.h"
#include "HJIdentity/NodeIdentity.h"
#include "HJDataUtilities/Convert.h"
#include "ISO11783Comms/AddressClaimSTM.h"

using namespace HamJet::Drivers;
using namespace HamJet::Characteristics::Population;
using namespace HamJet::Characteristics::Calibration;
using namespace HamJet::RTE::Collections;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types;
using namespace HamJet::Protocols;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Comms::Network;
using namespace HamJet::Comms::ISO11783;


namespace AVX3
{
    HamJet::RTE::Collections::ReferenceVector<ExternalButton, HRIURemoteInterface::_ExternalButtonCount> HRIURemoteInterface::_allButtons;
    HamJet::RTE::Collections::ReferenceVector<Button, HRIURemoteInterface::_OtherButtonCount> HRIURemoteInterface::_otherButtons;

    // Class Implementation
    HRIURemoteInterface::HRIURemoteInterface() :
        FollowerNode( AVX3Types::Group::Vessel,
                      HRIURemoteInterfaceNodeRecord::Version, true )
    {

        // -----------------------------------------------------------------------------
        // Initialise Calibration and Population services
        HRIUmainCalibration::Init();
        HRIUmainPopulation::Init();

        HAL::SetInternalADCVref( HJTypes::Voltage{ HRIUmainCalibration::InternalADCVREF } );

        // -----------------------------------------------------------------------------
        // Initialise Indicators
        StatusLamp::Init( HWMap::OutputLED_GRN, HWMap::OutputLED_RED );

        static ExternalIndicator inControlIndicator;
        static ExternalIndicator lockedIndicator;
        static ExternalIndicator takeControlAvailableIndicator;
        static ExternalIndicator skAvailableIndicator;
        static ExternalIndicator skActiveIndicator;
        static ExternalIndicator vaAvailableIndicator;
        static ExternalIndicator vaActiveIndicator;
        // These two aren't actually used in the HRIURemoteInterface - they're just here to satisfy AdvancedControlsLamp...
        // Inside the HRJU the indicators these correspond to are both mapped to the inControlIndicator as the states are always the same.
        static ExternalIndicator vesselIndicator;
        static ExternalIndicator textIndicator;

        // Turn off the eyebrow (In Control, Locked) Indicators when the Remote is not "Safe to Use".
        // This is to prompt the Operator to re-assert Control, even though the HRIU is still "In Control" according to the System.
        ControlLamp::Init( inControlIndicator, lockedIndicator, takeControlAvailableIndicator,
                           &( RemoteInterfaceManager::RemoteIsSafeToUse ) );

        // Also turn off all of the Advanced Controls indicators when the Remote is not "Safe to Use", so the only thing illuminated
        // is the TakeControlIndicator, and potentially (probably) the Alarm Indicator.
        AdvancedControlsLamp::Init( vaAvailableIndicator, skAvailableIndicator, vaActiveIndicator, skActiveIndicator,
                                    vesselIndicator, textIndicator,
                                    &( RemoteInterfaceManager::RemoteIsSafeToUse ) );

        // -----------------------------------------------------------------------------
        // Initialise RecordedAddresses request handler with our special function for getting
        // the Addresses of BIUs from our own AddressClaims on their behalf:
        static RecordedAddressesReporter::GetRecordedAddressesFunction getRecordedAddresses( &GetRecordedAddresses );
        RecordedAddressesReporter::Init( HWMap::CANPortCount, &getRecordedAddresses );

        // -----------------------------------------------------------------------------
        // Maximum Time (in ms) between updates before Buttons and Axes expire
        constexpr uint32_t _HRJUTimeout = 200;
        // -----------------------------------------------------------------------------
        // Initialise Axes - NOTE that these are relayed from the connected HRJU (if any)
        // Minimum amount the received value must change to count as moved
        constexpr auto _MovedLimit = Convert::ConstantTo<SignalBipolar>( 2 );

        static Axis* phandheldAxes[] =
        {
            // Create the Axes to default to 'Centred' if the HRJU gets unplugged
            // Ticket: 7161 (http://hamctl/trac/ticket/7161)
            //         Dead Ahead, Zero Speed and Idle when either end of the hand held remote cable
            //         is unplugged. In both cases result in lost of comms.
            new ExternalAxis( _MovedLimit, _HRJUTimeout, 0, &(RemoteInterfaceManager::CommsIsOK ) ),
            new ExternalAxis( _MovedLimit, _HRJUTimeout, 0, &(RemoteInterfaceManager::CommsIsOK ) ),
            new ExternalAxis( _MovedLimit, _HRJUTimeout, 0, &(RemoteInterfaceManager::CommsIsOK ) )
        };

        // -----------------------------------------------------------------------------
        // Initialise Buttons - NOTE that these are relayed from the connected HRJU (if any)
        // There are two requirements for the Default value:
        // No alarms if the HRJU is unplugged (from either end) while not in control, and
        // If Control is Locked to the HRJU's Control Station and it is unplugged from either end, it must be Unlocked.
        // Default to "IsNotFitted" if the HRJU gets unplugged (most importantly the Take Control button).
        // Note that "IsNotFitted" is still valid, so this won't cause any Button Faults in this Node,
        // SourceFunctionality faults in other Nodes, or Alarms in the System.
        //
        // Ticket: 7161 (http://hamctl/trac/ticket/7161)
        // Same behaviour when either end of the cable is unplugged.
        static ExternalButton takeControlButton( Button::Function::TakeControl,
                                                 _HRJUTimeout, ButtonState::IsNotFitted,
                                                 RemoteInterfaceManager::CommsIsOK );

        static ExternalButton stationKeepingButton( Button::Function::StationKeepingToggle,
                                                    _HRJUTimeout, ButtonState::IsNotFitted,
                                                    &RemoteInterfaceManager::CommsIsOK );

        static ExternalButton virtualAnchorButton( Button::Function::VirtualAnchorToggle,
                                                   _HRJUTimeout, ButtonState::IsNotFitted,
                                                   &RemoteInterfaceManager::CommsIsOK );

        _allButtons.Add( takeControlButton );
        _allButtons.Add( stationKeepingButton );
        _allButtons.Add( virtualAnchorButton );

        _otherButtons.Add( stationKeepingButton );
        _otherButtons.Add( virtualAnchorButton );

        // Disable the Axes when the remote is not safe to use.
        AxisMonitor::Init( phandheldAxes, NUM_ELEMS( phandheldAxes ), &takeControlButton, RemoteInterfaceManager::RemoteIsSafeToUse );

        HRIURemoteInterfaceButtonMonitor::Init( _otherButtons );

        // -----------------------------------------------------------------------------
        // Initialise Switches
        static GPIOInput hrjuPluggedInInput = { HWMap::InputPin::InputP_IN };
        // 50 ms Debounce Time chosen by gut feel - it's unplugging a Lemo so 20 ms seemed a bit short...
        static InputSwitch hrjuPluggedInSwitch = { hrjuPluggedInInput, 50 };

        // -----------------------------------------------------------------------------
        // Initialise our Proxy-ing class for the Handheld Remote
        RemoteInterfaceManager::Init( phandheldAxes, _allButtons,
                                      inControlIndicator, lockedIndicator, takeControlAvailableIndicator,
                                      vaAvailableIndicator, skAvailableIndicator, vaActiveIndicator, skActiveIndicator );

        // -----------------------------------------------------------------------------
        // Initialise Standard Extras
        HRIUmainPowerMonitor::Init();
        FaultMonitor::Init();
    }

    void HRIURemoteInterface::NetworkStackDependentInit()
    {
        // Special HRIURemoteInterface Initialisation:
        FrameTunnel* psystemTunnel = NetworkStack::FrameTunnel( FrameTunnelID::SystemNetwork );
        FrameTunnel* phandheldRemoteTunnel = NetworkStack::FrameTunnel( FrameTunnelID::HandheldRemoteNetwork );

        HRUFrameTunnelManager::Init( *psystemTunnel, *phandheldRemoteTunnel );
    }


    bool HRIURemoteInterface::CheckNodeRecordContent()
    {
        // Some checks can be done statically:
        static_assert( HRIURemoteInterfaceNodeRecord::BindingSection::MaximumRemoteControllerCount <= SystemConstraints::MaximumRemoteControllers,
                       "Node record constraints exceed System Constraints" );

        bool nodeRecordIsValid = _nodeRecord.IsValid();
        if ( !nodeRecordIsValid )
        {
            _nodeRecordStatus = { ErrorInvalid, _nodeRecord.pInvalidContentDescription };
        }
        else
        {
            // Validate Configuration
            // PENDING: TO-DO
        }

        return nodeRecordIsValid;

    }

    Key32 HRIURemoteInterface::NodeRecordVesselKey()
    {
        if ( NodeRecordExists() )
        {
            return _nodeRecord.Vessel.Identity.VesselKey;
        }
        return Key32::None;
    }

    void HRIURemoteInterface::HandleNewNodeRecord()
    {
        // This is needed for common classes that need to handle a new node record
        //
        // HRUs are never actually shared, so don't actually have an Extended Control Set Context,
        // but it keeps the common AxisMonitor interface happy
        ExtendedControlSetContext* plocalContext = nullptr;
        bool skIsFitted = false;
        bool vaIsFitted = false;
        bool sounderIsDisabled = true;
        if ( NodeRecordExists() )
        {
            LampTester::EnableForStationWide( Context().Local.AreaIndex, Context().Local.ControlStationIndex );

            _localContext = ExtendedControlSetContext( Context().Local.AreaIndex,
                                                       Context().Local.ControlStationIndex,
                                                       Context().Local.OperatingPositionIndex,
                                                       Context().Local.ThreeAxisControlSetIndex,
                                                       nullptr, 0,
                                                       ControlSetType::ThreeAxis );
            plocalContext = &_localContext;
            skIsFitted = Configuration().Local.StationKeepingModeInputIsFitted,
            vaIsFitted = Configuration().Local.VirtualAnchorModeInputIsFitted;
            sounderIsDisabled = Parameters().Sounder.Disabled;
        }
        else
        {
            LampTester::DisableForStationWide();
        }

        AxisMonitor::ConfigureForBoundNode( plocalContext );
        ControlLamp::SetLocalContext( plocalContext );
        AdvancedControlsLamp::SetLocalContext( plocalContext );

        AdvancedControlsLamp::HandleParametersUpdated( skIsFitted, vaIsFitted );
        HRIURemoteInterfaceButtonMonitor::HandleParametersUpdated( skIsFitted, vaIsFitted, plocalContext );
        RemoteInterfaceManager::HandleParametersUpdated( sounderIsDisabled, plocalContext );
    }


    HRIURemoteInterfaceNodeRecord::BindingSection& HRIURemoteInterface::Binding()
    {
        _TRACE_ASSERT_( NodeRecordExists() );
        return *GetBinding<HRIURemoteInterfaceNodeRecord, HRIURemoteInterfaceNodeRecord::BindingSection>();
    }

    HRIURemoteInterfaceNodeRecord::ContextSection& HRIURemoteInterface::Context()
    {
        _TRACE_ASSERT_( NodeRecordExists() );
        return *GetContext<HRIURemoteInterfaceNodeRecord, HRIURemoteInterfaceNodeRecord::ContextSection>();
    }

    HRIURemoteInterfaceNodeRecord::ConfigurationSection& HRIURemoteInterface::Configuration()
    {
        _TRACE_ASSERT_( NodeRecordExists() );
        return *GetConfiguration<HRIURemoteInterfaceNodeRecord, HRIURemoteInterfaceNodeRecord::ConfigurationSection>();
    }

    HRIURemoteInterfaceNodeRecord::ParametersSection& HRIURemoteInterface::Parameters()
    {
        _TRACE_ASSERT_( NodeRecordExists() );
        return *GetParameters<HRIURemoteInterfaceNodeRecord, HRIURemoteInterfaceNodeRecord::ParametersSection>();
    }


    bool HRIURemoteInterface::GetRecordedAddresses( HWMap::CANPort port, uint8_t portIndex, NetworkPortReference sourceNetwork,
                                                    RecordedAddressesReporter::AddressArray& recordedAddresses,
                                                    uint8_t& recordedAddressesCount )
    {
        // Not used.
        (void) portIndex;

        bool canReply = false;

        recordedAddressesCount = 0;

        // Send the list of proxy addresses for nodes on the External (Handheld Remote) bus, claimed on the same network as the request came from.
        if ( port != HWMap::CANPort::HandheldRemote )
        {
            // Do nothing - not a relevant Bus
        }
        else
        {
            List<ISO11783Protocol::NodeAddress>& claimedAddresses = AddressClaimSTM::ClaimedAddressesList();
            ISO11783Protocol::Address localAddress = NetworkService::Port( sourceNetwork )->LocalAddress();
            for ( uint32_t i = 0; i < claimedAddresses.Count() && (recordedAddressesCount < SystemConstraints::MaximumNodeAddressesPerBus); i++ )
            {
                if ( (*(claimedAddresses.Item( i ))).NetworkID == sourceNetwork )
                {
                    ISO11783Protocol::Address address = (*(claimedAddresses.Item( i ))).Address;
                    if ( address != localAddress )
                    {
                        recordedAddresses[recordedAddressesCount++] = address;
                    }
                }
            }
            canReply = true;
        }
        return canReply;
    }

}
// namespace AVX3


// PENDING - Find a nicer way of doing this (e.g. pass NodeIdentity a functor that will return the node number)
NodeNumber HamJet::Characteristics::Identity::NodeIdentity::ReadNodeNumber()
{
    bool bNotA;
    if ( HAL::ReadPin( HWMap::InputBNOTA, bNotA ) )
    {
        return (static_cast<HJTypes::NodeNumber>(bNotA ? 1 : 0));
    }
    return NodeNumber::Invalid;
}
