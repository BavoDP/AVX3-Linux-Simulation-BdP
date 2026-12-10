/// PCXUInputOutput-specific HMI
///

// Includes
#include "GPIUCommon/Generated/HWMap.h"
#include "PCXUModelManager.h"
#include "PCXUInputOutput.h"
#include "InputOutputManager.h"
#include "PropulsionLineLocationLamp.h"
#include "PCXUInputOutputParameters.h"

#include "GPIOIndicator.h"
#include "StatusLamp.h"
#include "MuxManager.h"
#include "FaultMonitor.h"
#include "GPIUCommon/GPIUmainPowerMonitor.h"

#include "AVX3SystemModel/SystemModel.h"
#include "AVX3Population/GPIUmainPopulation.h"
#include "AVX3Calibration/GPIUmainCalibration.h"
#include "HJNetworkComms/NetworkService.h"

#include "HJIdentity/NodeIdentity.h"
#include "HJDataUtilities/Enum.h"

using namespace HamJet::Characteristics::Identity;
using namespace HamJet::Drivers;
using namespace HamJet::Comms::Network;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Characteristics::Population;
using namespace HamJet::Characteristics::Calibration;
using namespace HamJet::Types;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types::HJTypes;
using HamJet::Models::SystemModels::AVX3::SystemConstraints;


namespace AVX3
{

    // Class Implementation
    PCXUInputOutput::PCXUInputOutput() :
        FollowerNode( Group::PropulsionLine, PCXUInputOutputNodeRecord::Version, true )
    {
        // -----------------------------------------------------------------------------
        // Initialise Calibration and Population services
        GPIUmainCalibration::Init();
        GPIUmainPopulation::Init();

        HAL::SetInternalADCVref( HJTypes::Voltage{ GPIUmainCalibration::InternalADCVREF } );

        // -----------------------------------------------------------------------------
        // Initialise Power Monitor
        GPIUmainPowerMonitor::Init();

        // -----------------------------------------------------------------------------
        // Initialise indicators
        StatusLamp::Init( HWMap::OutputLED_GRN, HWMap::OutputLED_RED );
        PropulsionLineLocationLamp::Init( HWMap::OutputLED_3_RED, HWMap::OutputLED_3_GRN,
                                          HWMap::OutputLED_4_RED, HWMap::OutputLED_4_GRN );

        // -----------------------------------------------------------------------------
        // Initialise Fault Monitor
        FaultMonitor::Init();

        // -----------------------------------------------------------------------------
        // Initialise MuxManager
        constexpr HamJet::RTE::Collections::Flags nonMuxCriticalFaults(
        {
            AVX3Types::PCXUInputOutputFaultFlagID::UnitMaturity,
            AVX3Types::PCXUInputOutputFaultFlagID::LoadedApplication,
            // Don't switch the Mux for Analog Power errors - they will likely be the same for the other side.
            // If it's actually the ADC that's the problem, we'll catch that with the 'AnalogIOControlA/B' Faults.
            AVX3Types::PCXUInputOutputFaultFlagID::PowerAnalogue5VA,
            AVX3Types::PCXUInputOutputFaultFlagID::PowerAnalogue5VB,
            AVX3Types::PCXUInputOutputFaultFlagID::PowerAnalogue14V7A,
            AVX3Types::PCXUInputOutputFaultFlagID::PowerAnalogue14V7B,
            AVX3Types::PCXUInputOutputFaultFlagID::PowerAnalogueVREFA,
            AVX3Types::PCXUInputOutputFaultFlagID::PowerAnalogueVREFB,
            // Don't switch the Mux for simple Device errors - either we have the Mux and we'll just be switching the error
            // to the other side; OR we DON'T have the Mux but we should be able to take it if the other side gives up.
            AVX3Types::PCXUInputOutputFaultFlagID::AnalogDeviceA,
            AVX3Types::PCXUInputOutputFaultFlagID::AnalogDeviceB,
            AVX3Types::PCXUInputOutputFaultFlagID::DigitalInputDevice,
        } );

        MuxManager::Init( NodeIdentity::NodeNumber(), HWMap::OutputPin::OutputMUX_REQ, HWMap::InputPin::InputMUX_MON,
                          HWMap::InputPin::InputMUX_IS_REQ, HWMap::InputPin::InputMICRO_RX, HWMap::OutputPin::OutputMICRO_TX,
                          nonMuxCriticalFaults.Cast<AVX3Types::GenericFaultFlagID>(), false );
        // MuxManager is triggered by Operating Condition State Machine to request the Mux on entering 'Fully Operational' OR
        // entering 'Operational With Non-Critical Faults' with no Mux-Critical Faults present

        // -----------------------------------------------------------------------------
        // Initialise I/O Manager
        InputOutputManager::Init();
    }


    bool PCXUInputOutput::CheckNodeRecordContent()
    {
        // Some checks can be done statically:
        //
        // PENDING: FiFi: TBD!!!
        //

        bool nodeRecordIsValid = _nodeRecord.IsValid();
        if ( !nodeRecordIsValid )
        {
            _nodeRecordStatus = { ErrorInvalid, _nodeRecord.pInvalidContentDescription };
        }
        else
        {
            // Validate Configuration

            // Validate Parameters
            Node::PerformNodeRecordContentCheck( nodeRecordIsValid,
                                                 InputOutputManager::ParametersAreSupported( _nodeRecord.Parameters ) );

        }

        return nodeRecordIsValid;
    }

    Key32 PCXUInputOutput::NodeRecordVesselKey()
    {
        if ( NodeRecordExists() )
        {
            return _nodeRecord.Vessel.Identity.VesselKey;
        }
        return Key32::None;
    }

    // NOTE that this is ALWAYS called whenever we try to Load a Node Record (i.e. during Main Task initialisation AND by the System Membership
    // when a new Node Record has been retrieved from our glorious Leader) - regardless of the validity or correctness of that Node Record, or
    // even of its very existence.
    // This is to give any dependent classes a chance to revert to defaults if the Node Record is missing or in some way invalid.
    // Use NodeRecordExists() and/or NodeRecordContentIsValid() to check the status of the Node Record where necessary.
    void PCXUInputOutput::HandleNewNodeRecord()
    {
        // -----------------------------------------------------------------------------
        // Initialise Parameters
        PCXUInputOutputParameters::Init();

    }

    PCXUInputOutputNodeRecord::BindingSection& PCXUInputOutput::Binding()
    {
        _TRACE_ASSERT_( NodeRecordExists() );
        return *GetBinding<PCXUInputOutputNodeRecord, PCXUInputOutputNodeRecord::BindingSection>();
    }

    // PENDING: FiFi: TBD!!!
    //PCXUInputOutputNodeRecord::ConfigurationSection& PCXUInputOutput::Configuration()
    //{
    //    _TRACE_ASSERT_( NodeRecordExists() );
    //    return *GetConfiguration<PCXUInputOutputNodeRecord, PCXUInputOutputNodeRecord::ConfigurationSection>();
    //}

    PCXUInputOutputNodeRecord::ContextSection& PCXUInputOutput::Context()
    {
        _TRACE_ASSERT_( NodeRecordExists() );
        return *GetContext<PCXUInputOutputNodeRecord, PCXUInputOutputNodeRecord::ContextSection>();
    }

    PCXUInputOutputNodeRecord::ParametersSection& PCXUInputOutput::Parameters()
    {
        _TRACE_ASSERT_( NodeRecordExists() );
        return *GetParameters<PCXUInputOutputNodeRecord, PCXUInputOutputNodeRecord::ParametersSection>();
    }
}
// namespace AVX3

// PENDING - Find a nicer way of doing this (e.g. pass NodeIdentity a functor that will return the node number)
HamJet::Types::HJTypes::NodeNumber HamJet::Characteristics::Identity::NodeIdentity::ReadNodeNumber()
{
    bool bNotA;
    if ( HAL::ReadPin( HWMap::InputBNOTA, bNotA ) )
    {
        return (static_cast<HamJet::Types::HJTypes::NodeNumber>(bNotA ? 1 : 0));
    }
    return HamJet::Types::HJTypes::NodeNumber::Invalid;
}
