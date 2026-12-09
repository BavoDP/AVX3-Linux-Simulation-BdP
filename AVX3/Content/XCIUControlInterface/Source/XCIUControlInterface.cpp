/// XCIUControlInterface-specific HMI
///

// Includes
#include "Generated/HWMap.h"

#include "XCIUControlInterface.h"
#include "XCIUControlInterfaceParameters.h"
#include "XCPAddressManager.h"

#include "StatusLamp.h"
#include "FaultMonitor.h"
#include "EIUethPowerMonitor.h"
#include "TimeServer.h"
#include "OperatingConditionManager.h"

#include "AVX3SystemModel/SystemConstraints.h"
#include "AVX3Population/EIUethPopulation.h"
#include "AVX3Calibration/EIUethCalibration.h"
#include "HJIdentity/NodeIdentity.h"

#include "HamRTime/Diagnostics/Debug.h"

using namespace HamJet::Drivers;
using namespace HamJet::Characteristics::Population;
using namespace HamJet::Characteristics::Calibration;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::Types;
using namespace HamJet::Comms::ISO11783;
using namespace HamJet::Protocols;


namespace AVX3
{
    // Class Implementation
    XCIUControlInterface::XCIUControlInterface() :
        FollowerNode( AVX3Types::Group::Vessel,
                      XCIUControlInterfaceNodeRecord::Version, false )
    {
        // -----------------------------------------------------------------------------
        // Initialise Calibration and Population services
        EIUethCalibration::Init();
        EIUethPopulation::Init();

        HAL::SetInternalADCVref( HJTypes::Voltage{ EIUethCalibration::InternalADCVREF } );

        // -----------------------------------------------------------------------------
        // Initialise Power Monitor
        EIUethPowerMonitor::Init();

        // -----------------------------------------------------------------------------
        // Initialise Indicators
        StatusLamp::Init( HWMap::OutputLED_GRN, HWMap::OutputLED_RED );

        // -----------------------------------------------------------------------------
        // Initialise Time Server
        static const HamJet::RTE::Patterns::Function<bool> isOperational( &OperatingConditionManager::IsOperational );
        TimeServer::Init( isOperational );
        // XCIUControlInterface is ALWAYS a Time "Client" internally, it is only a Time "Server" for the external network.
        TimeServer::SetOrder( HJTypes::TimeSourceOrder::Lowest );

        // -----------------------------------------------------------------------------
        // Initialise XCIU Functionality
        // NOTE: MUST be called before the 'ExternalNetworkEstablished' or 'NewNodeRecordLoaded' Triggers or you will suffer a _TRACE_ASSERT_()...
        XCPAddressManager::Init();

        FaultMonitor::Init();
    }

    bool XCIUControlInterface::CheckNodeRecordContent()
    {
        // Some checks can be done statically:
        static_assert( XCIUControlInterfaceNodeRecord::BindingSection::
                       MaximumRemoteControllerCount <= SystemConstraints::MaximumRemoteControllers,
                       "Node record constraints exceed System Constraints" );

        static_assert( XCIUControlInterfaceNodeRecord::BindingSection::
                       MaximumPropulsionLineCount <= SystemConstraints::MaximumPropulsionLines,
                       "Node record constraints exceed System Constraints" );

        static_assert( XCIUControlInterfaceNodeRecord::BindingSection::
                       MaximumAreaCount <= SystemConstraints::MaximumAreas,
                       "Node record constraints exceed System Constraints" );

        static_assert( XCIUControlInterfaceNodeRecord::BindingSection::
                       MaximumControlStationCount <= SystemConstraints::MaximumControlStations,
                       "Node record constraints exceed System Constraints" );

        bool nodeRecordIsValid = _nodeRecord.IsValid();
        if ( !nodeRecordIsValid )
        {
            _nodeRecordStatus = { ErrorInvalid, _nodeRecord.pInvalidContentDescription };
        }
        else
        {
            // Validate Configuration
            PerformNodeRecordContentCheck( nodeRecordIsValid,
                                           ( _nodeRecord.Binding.ControlStationCount == _nodeRecord.Parameters.J1939Interface.StationsCount ),
                                           "Node record count of Control Stations does not match Station Addresses" );

            // PENDING: CAP: NOTE that in future the Gearbox Interface Throttle Limits Indexing WILL be changing!!!
            // For now they are expected to be in "Left-to-Right across the Back-of-the-Boat" order (which matches XCP-Function-Instance Order!).
            // In the CAP future they will switch to being in `PropulsionLineMap::Index` order (aka "Sparsely-Populated" Order)...
            // At that point we can remove the check below...

            // If we have a mix of GB and No-GB Propulsion-Lines, we must still have ALL of the Engage/Disengage Limits so that the indexes match up.
            // So we either have NONE, or ALL of them (and the ones with No-GB will use 'NotFitted' for their Limit).
            bool hasGearboxes = false;
            for ( uint_fast8_t i = 0; i < _nodeRecord.Binding.PropulsionLineCount; i++ )
            {
                if ( _nodeRecord.Binding.PropulsionLine[i].GearboxIsFitted )
                {
                    hasGearboxes = true;
                    break;
                }
            }
            PerformNodeRecordContentCheck( nodeRecordIsValid,
                                           ( !hasGearboxes || ( _nodeRecord.Binding.PropulsionLineCount == _nodeRecord.Parameters.GearboxInterface.LimitsCount ) ),
                                           "Node record count of Propulsion-Lines does not match Gearbox Interface Throttle Limits" );

            // PENDING: CAP: NOTE that in future the Waterjet and Engine Address Indexing WILL be changing!!!
            // For now they are expected to be in "Left-to-Right across the Back-of-the-Boat" order (which matches XCP-Function-Instance Order!).
            // In the CAP future they will switch to being in `PropulsionLineMap::Index` order (aka "Sparsely-Populated" Order)...
            // At that point we can remove the check below...
            PerformNodeRecordContentCheck( nodeRecordIsValid,
                                           ( _nodeRecord.Binding.PropulsionLineCount == _nodeRecord.Parameters.J1939Interface.WaterjetsCount ),
                                           "Node record count of Propulsion-Lines does not match Waterjet Addresses" );

            PerformNodeRecordContentCheck( nodeRecordIsValid,
                                           ( _nodeRecord.Parameters.J1939Interface.WaterjetsCount == _nodeRecord.Parameters.J1939Interface.EnginesCount ),
                                           "Node record has unequal counts of Waterjet and Engine Addresses" );

            {
                // This check must exist to prevent a bad NR from causing a boot-loop.
                // The default Parameters must also be checked against this so that failing here goes to a valid state.
                // Note that this check happens to overlap with the XCPAddressManager check, which is more strict.
                // However it sets a good example for other Nodes to follow.
                const auto& j1939Gateway = _nodeRecord.Parameters.J1939Interface.Gateway;
                PerformNodeRecordContentCheck( nodeRecordIsValid,
                                               AddressClaimSTM::IsValidAddressRange(
                                                   static_cast<ISO11783Protocol::Address>( j1939Gateway.LowestArbitraryAddress.BaseValue() ),
                                                   static_cast<ISO11783Protocol::Address>( j1939Gateway.HighestArbitraryAddress.BaseValue() )
                                               ),
                                               "AddressClaimSTM: Invalid Address Range" );
            }

            PerformNodeRecordContentCheck( nodeRecordIsValid,
                                           ( XCPAddressManager::ParametersAreSupported( _nodeRecord.Parameters.J1939Interface, _nodeRecord.Binding.PropulsionLineCount ) ),
                                           "XCPAddressManager: Unsupported J1939 Address Parameters" );
        }

        return nodeRecordIsValid;
    }

    HJTypes::Key32 XCIUControlInterface::NodeRecordVesselKey()
    {
        if ( NodeRecordExists() )
        {
            return _nodeRecord.Vessel.Identity.VesselKey;
        }
        return HJTypes::Key32::None;
    }

    void XCIUControlInterface::HandleNewNodeRecord()
    {
        // -----------------------------------------------------------------------------
        // Initialise Parameters
        XCIUControlInterfaceParameters::Init();

        // ALWAYS Turn ON the NMEA 'A' Power
        HAL::WritePin( HWMap::OutputPin::OutputNMEA_PWR_EN_A, true, true );

        // Turn ON the NMEA 'B' Power for ExternalHybrid vessels (Transfluid vessels use this port for the TransfluidProtocol)
        bool portBpowerRequired = ( XCIUControlInterfaceParameters::PropulsionType() == HJTypes::VesselPropulsionType::ExternalHybrid );
        HAL::WritePin( HWMap::OutputPin::OutputNMEA_PWR_EN_B, portBpowerRequired, true );

        // -----------------------------------------------------------------------------
        // Set up CAN Termination
        HAL::WritePin( HWMap::OutputPin::OutputTERM_EN_A, HJTypes::Discrete::On == XCIUControlInterfaceParameters::CAN1Termination(), true );
        HAL::WritePin( HWMap::OutputPin::OutputTERM_EN_B, HJTypes::Discrete::On == XCIUControlInterfaceParameters::CAN2Termination(), true );
    }


    XCIUControlInterfaceNodeRecord::BindingSection& XCIUControlInterface::Binding()
    {
        _TRACE_ASSERT_( NodeRecordExists() );
        return *GetBinding<XCIUControlInterfaceNodeRecord, XCIUControlInterfaceNodeRecord::BindingSection>();
    }

    XCIUControlInterfaceNodeRecord::ConfigurationSection& XCIUControlInterface::Configuration()
    {
        _TRACE_ASSERT_( NodeRecordExists() );
        return *GetConfiguration<XCIUControlInterfaceNodeRecord, XCIUControlInterfaceNodeRecord::ConfigurationSection>();
    }

    XCIUControlInterfaceNodeRecord::ParametersSection& XCIUControlInterface::Parameters()
    {
        _TRACE_ASSERT_( NodeRecordExists() );
        return *GetParameters<XCIUControlInterfaceNodeRecord, XCIUControlInterfaceNodeRecord::ParametersSection>();
    }
}
// namespace AVX3

// PENDING - Find a nicer way of doing this (e.g. pass NodeIdentity a functor that will return the node number)
HamJet::Types::HJTypes::NodeNumber HamJet::Characteristics::Identity::NodeIdentity::ReadNodeNumber()
{
    // XCIUControlInterface node is always 2
    return HamJet::Types::HJTypes::NodeNumber( 2 );
}
