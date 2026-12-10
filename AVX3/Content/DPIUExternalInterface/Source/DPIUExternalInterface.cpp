/// DPIUExternalInterface-specific HMI
///

// Includes
#include "GPIUCommon/Generated/HWMap.h"
#include "DPIUModelManager.h"
#include "DPIUExternalInterface.h"
#include "DPIUExternalInterfaceParameters.h"
#include "DPIUExternalInterfaceMeasurements.h"
#include "DPILamp.h"
#include "DirectPropulsionController.h"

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
    DPIUExternalInterface::DPIUExternalInterface() :
        FollowerNode( Group::PropulsionLine, DPIUExternalInterfaceNodeRecord::Version, true )
    {
        // -----------------------------------------------------------------------------
        // Initialise Calibration and Population services
        GPIUmainCalibration::Init();
        GPIUmainPopulation::Init();

        HAL::SetInternalADCVref( HJTypes::Voltage{ GPIUmainCalibration::InternalADCVREF } );

        // -----------------------------------------------------------------------------
        // Initialise Measurements (just initialises the *class* - doesn't load any Measurements)
        DPIUExternalInterfaceMeasurements::Init();

        // -----------------------------------------------------------------------------
        // Initialise Power Monitor
        GPIUmainPowerMonitor::Init();

        // -----------------------------------------------------------------------------
        // Initialise indicators
        StatusLamp::Init( HWMap::OutputLED_GRN, HWMap::OutputLED_RED );
        DPILamp::Init( HWMap::OutputLED_4_RED, HWMap::OutputLED_4_GRN,
                       HWMap::OutputLED_3_RED, HWMap::OutputLED_3_GRN );

        // -----------------------------------------------------------------------------
        // Initialise Fault Monitor
        FaultMonitor::Init();

        // -----------------------------------------------------------------------------
        // Initialise MuxManager
        constexpr HamJet::RTE::Collections::Flags nonMuxCriticalFaults(
        {
            AVX3Types::DPIUExternalInterfaceFaultFlagID::UnitMaturity,
            AVX3Types::DPIUExternalInterfaceFaultFlagID::LoadedApplication,
            // Don't switch the Mux for Analog Power errors - they will likely be the same for the other side.
            // If it's actually the ADC that's the problem, we'll catch that with the 'AnalogIOControlA/B' Faults.
            AVX3Types::DPIUExternalInterfaceFaultFlagID::PowerAnalogue5VA,
            AVX3Types::DPIUExternalInterfaceFaultFlagID::PowerAnalogue5VB,
            AVX3Types::DPIUExternalInterfaceFaultFlagID::PowerAnalogue14V7A,
            AVX3Types::DPIUExternalInterfaceFaultFlagID::PowerAnalogue14V7B,
            AVX3Types::DPIUExternalInterfaceFaultFlagID::PowerAnalogueVREFA,
            AVX3Types::DPIUExternalInterfaceFaultFlagID::PowerAnalogueVREFB,
            // Don't switch the Mux for simple Device errors - either we have the Mux and we'll just be switching the error
            // to the other side; OR we DON'T have the Mux but we should be able to take it if the other side gives up.
            AVX3Types::DPIUExternalInterfaceFaultFlagID::AnalogDeviceA,
            AVX3Types::DPIUExternalInterfaceFaultFlagID::AnalogDeviceB,
            AVX3Types::DPIUExternalInterfaceFaultFlagID::DigitalInputDevice,
        } );

        MuxManager::Init( NodeIdentity::NodeNumber(), HWMap::OutputPin::OutputMUX_REQ, HWMap::InputPin::InputMUX_MON,
                          HWMap::InputPin::InputMUX_IS_REQ, HWMap::InputPin::InputMICRO_RX, HWMap::OutputPin::OutputMICRO_TX,
                          nonMuxCriticalFaults.Cast<AVX3Types::GenericFaultFlagID>(), false );
        // MuxManager is triggered by Operating Condition State Machine to request the Mux on entering 'Fully Operational' OR
        // entering 'Operational With Non-Critical Faults' with no Mux-Critical Faults present

        // -----------------------------------------------------------------------------
        // Initialise ... EVERYTHING ELSE ...
        DirectPropulsionController::Init();
    }


    bool DPIUExternalInterface::CheckNodeRecordContent()
    {
        // Some checks can be done statically:
        //
        // PENDING: DP: TBD!!!
        //

        bool nodeRecordIsValid = _nodeRecord.IsValid();
        if ( !nodeRecordIsValid )
        {
            _nodeRecordStatus = { ErrorInvalid, _nodeRecord.pInvalidContentDescription };
        }
        else
        {
            // Validate Configuration
            // 'None' is a valid value for the Control Priority type - but not as the value for a Unit!
            PerformNodeRecordContentCheck( nodeRecordIsValid,
                                           ( _nodeRecord.Context.Local.ControlPriority != DirectPropulsionControlPriority::None ),
                                           "Illegal Value: 'None' is not valid for DP Control Priority." );

            // Validate Parameters

            // Cut down on some typing...
            const auto idIsValid = []( ValidatedUInt4 idValue, uint32_t count )
            {
                return ( ( 0 < idValue ) && ( idValue <= count ) ) || ( idValue == ValidatedUInt4::NotFitted );
            };

            // Handshake Signal I/O Assignments
            PerformNodeRecordContentCheck( nodeRecordIsValid,
                                           idIsValid( _nodeRecord.Parameters.HandshakeSignals.AllowedOutputDIO,
                                                      GPIUInputOutputManager::DigitalIOCount ),
                                           "Illegal Value: Invalid value for Allowed Output DIO." );
            PerformNodeRecordContentCheck( nodeRecordIsValid,
                                           idIsValid( _nodeRecord.Parameters.HandshakeSignals.AvailableOutputDIO,
                                                      GPIUInputOutputManager::DigitalIOCount ),
                                           "Illegal Value: Invalid value for Available Output DIO." );
            PerformNodeRecordContentCheck( nodeRecordIsValid,
                                           idIsValid( _nodeRecord.Parameters.HandshakeSignals.ReadyOutputDIO,
                                                      GPIUInputOutputManager::DigitalIOCount ),
                                           "Illegal Value: Invalid value for Ready Output DIO." );
            PerformNodeRecordContentCheck( nodeRecordIsValid,
                                           idIsValid( _nodeRecord.Parameters.HandshakeSignals.EnableInputDIO,
                                                      GPIUInputOutputManager::DigitalIOCount ),
                                           "Illegal Value: Invalid value for Enable Input DIO." );
            // If you put multiple Outputs on the same DIO you get what you deserve - a random signal generator.
            // But the Input *MUST* be on a unique DIO to protect hardware.
            PerformNodeRecordContentCheck( nodeRecordIsValid,
                                           ( _nodeRecord.Parameters.HandshakeSignals.EnableInputDIO == ValidatedUInt4::NotFitted ) ||
                                           ( ( _nodeRecord.Parameters.HandshakeSignals.EnableInputDIO != _nodeRecord.Parameters.HandshakeSignals.AllowedOutputDIO ) &&
                                             ( _nodeRecord.Parameters.HandshakeSignals.EnableInputDIO != _nodeRecord.Parameters.HandshakeSignals.AvailableOutputDIO ) &&
                                             ( _nodeRecord.Parameters.HandshakeSignals.EnableInputDIO != _nodeRecord.Parameters.HandshakeSignals.ReadyOutputDIO ) ),
                                           "Illegal Value: Illegal value for Enable Input DIO - Conflicts with an Output." );
            PerformNodeRecordContentCheck( nodeRecordIsValid,
                                           idIsValid( _nodeRecord.Parameters.HandshakeSignals.InputPowerSourceRelay,
                                                      GPIUInputOutputManager::RelayCount ),
                                           "Illegal Value: Invalid value for Input Power Source Relay." );

            // Analog Demand/Feedback I/O Assignments
            // We check for assignment conflicts to avoid conflicting configurations (Voltage/Current, etc.).
            PerformNodeRecordContentCheck( nodeRecordIsValid,
                                           idIsValid( _nodeRecord.Parameters.DemandSignals.Allocation.AzimuthDemandAIN,
                                                      GPIUInputOutputManager::AnalogInputCount ),
                                           "Illegal Value: Invalid value for Azimuth Demand AIN." );
            PerformNodeRecordContentCheck( nodeRecordIsValid,
                                           idIsValid( _nodeRecord.Parameters.DemandSignals.Allocation.MagnitudeDemandAIN,
                                                      GPIUInputOutputManager::AnalogInputCount ),
                                           "Illegal Value: Invalid value for Magnitude Demand AIN." );
            PerformNodeRecordContentCheck( nodeRecordIsValid,
                                           ( _nodeRecord.Parameters.DemandSignals.Allocation.AzimuthDemandAIN == ValidatedUInt4::NotFitted ) ||
                                           ( _nodeRecord.Parameters.DemandSignals.Allocation.AzimuthDemandAIN != _nodeRecord.Parameters.DemandSignals.Allocation.MagnitudeDemandAIN ),
                                           "Illegal Value: Illegal value for Demand Input AIN - Conflicting channels." );
            PerformNodeRecordContentCheck( nodeRecordIsValid,
                                           idIsValid( _nodeRecord.Parameters.FeedbackSignals.Allocation.AzimuthFeedbackAOUT,
                                                      GPIUInputOutputManager::AnalogOutputCount ),
                                           "Illegal Value: Invalid value for Azimuth Feedback AOUT." );
            PerformNodeRecordContentCheck( nodeRecordIsValid,
                                           idIsValid( _nodeRecord.Parameters.FeedbackSignals.Allocation.MagnitudeFeedbackAOUT,
                                                      GPIUInputOutputManager::AnalogOutputCount ),
                                           "Illegal Value: Invalid value for Magnitude Feedback AOUT." );
            PerformNodeRecordContentCheck( nodeRecordIsValid,
                                           ( _nodeRecord.Parameters.FeedbackSignals.Allocation.AzimuthFeedbackAOUT == ValidatedUInt4::NotFitted ) ||
                                           ( _nodeRecord.Parameters.FeedbackSignals.Allocation.AzimuthFeedbackAOUT != _nodeRecord.Parameters.FeedbackSignals.Allocation.MagnitudeFeedbackAOUT ),
                                           "Illegal Value: Illegal value for Feedback Output AOUT - Conflicting channels." );
            {
                static_assert( sizeof( DPIUExternalInterfaceNodeRecord::ParametersSection::DemandSignalsSection::AzimuthDemandData ) == sizeof( GPIUInputOutputManager::AnalogInputParameters ) );
                static_assert( offsetof( DPIUExternalInterfaceNodeRecord::ParametersSection::DemandSignalsSection::AzimuthDemandData, Type ) == offsetof( GPIUInputOutputManager::AnalogInputParameters, Type ) );
                static_assert( offsetof( DPIUExternalInterfaceNodeRecord::ParametersSection::DemandSignalsSection::AzimuthDemandData, VoltageMinimum ) == offsetof( GPIUInputOutputManager::AnalogInputParameters, VoltageMinimum ) );
                static_assert( offsetof( DPIUExternalInterfaceNodeRecord::ParametersSection::DemandSignalsSection::AzimuthDemandData, VoltageMaximum ) == offsetof( GPIUInputOutputManager::AnalogInputParameters, VoltageMaximum ) );
                static_assert( offsetof( DPIUExternalInterfaceNodeRecord::ParametersSection::DemandSignalsSection::AzimuthDemandData, CurrentMinimum ) == offsetof( GPIUInputOutputManager::AnalogInputParameters, CurrentMinimum ) );
                static_assert( offsetof( DPIUExternalInterfaceNodeRecord::ParametersSection::DemandSignalsSection::AzimuthDemandData, CurrentMaximum ) == offsetof( GPIUInputOutputManager::AnalogInputParameters, CurrentMaximum ) );
                static_assert( sizeof( DPIUExternalInterfaceNodeRecord::ParametersSection::DemandSignalsSection::MagnitudeDemandData ) == sizeof( GPIUInputOutputManager::AnalogInputParameters ) );
                static_assert( offsetof( DPIUExternalInterfaceNodeRecord::ParametersSection::DemandSignalsSection::MagnitudeDemandData, Type ) == offsetof( GPIUInputOutputManager::AnalogInputParameters, Type ) );
                static_assert( offsetof( DPIUExternalInterfaceNodeRecord::ParametersSection::DemandSignalsSection::MagnitudeDemandData, VoltageMinimum ) == offsetof( GPIUInputOutputManager::AnalogInputParameters, VoltageMinimum ) );
                static_assert( offsetof( DPIUExternalInterfaceNodeRecord::ParametersSection::DemandSignalsSection::MagnitudeDemandData, VoltageMaximum ) == offsetof( GPIUInputOutputManager::AnalogInputParameters, VoltageMaximum ) );
                static_assert( offsetof( DPIUExternalInterfaceNodeRecord::ParametersSection::DemandSignalsSection::MagnitudeDemandData, CurrentMinimum ) == offsetof( GPIUInputOutputManager::AnalogInputParameters, CurrentMinimum ) );
                static_assert( offsetof( DPIUExternalInterfaceNodeRecord::ParametersSection::DemandSignalsSection::MagnitudeDemandData, CurrentMaximum ) == offsetof( GPIUInputOutputManager::AnalogInputParameters, CurrentMaximum ) );

                const auto& demandAIn = _nodeRecord.Parameters.DemandSignals;
                if ( demandAIn.Allocation.AzimuthDemandAIN != ValidatedUInt4::NotFitted )
                {
                    // We KNOW we can do the cast 'cos we've checked...
                    const GPIUInputOutputManager::AnalogInputParameters& analogInput = (GPIUInputOutputManager::AnalogInputParameters&)( demandAIn.AzimuthDemand );
                    Node::PerformNodeRecordContentCheck( nodeRecordIsValid,
                                                         GPIUInputOutputManager::ParametersAreSupported( analogInput, demandAIn.Allocation.AzimuthDemandAIN - 1 ) );
                }
                if ( demandAIn.Allocation.MagnitudeDemandAIN != ValidatedUInt4::NotFitted )
                {
                    // We KNOW we can do the cast 'cos we've checked...
                    const GPIUInputOutputManager::AnalogInputParameters& analogInput = (GPIUInputOutputManager::AnalogInputParameters&)( demandAIn.MagnitudeDemand );
                    Node::PerformNodeRecordContentCheck( nodeRecordIsValid,
                                                         GPIUInputOutputManager::ParametersAreSupported( analogInput, demandAIn.Allocation.MagnitudeDemandAIN - 1 ) );
                }
            }
            {
                GPIUInputOutputManager::AnalogOutputParameters aOut;
                const auto& feedbackAOut = _nodeRecord.Parameters.FeedbackSignals;

                // Frequency and PWM NOT Supported!
                aOut.FrequencyVoltage = Voltage::Error;
                aOut.FrequencyDutyCycle = PercentageUnipolar::Error;
                aOut.FrequencyMinimum = aOut.FrequencyMaximum = Frequency::Error;
                aOut.PWMVoltage = Voltage::Error;
                aOut.PWMFrequency = Frequency::Error;
                aOut.PWMMinimum = aOut.PWMMaximum = PercentageUnipolar::Error;

                if ( feedbackAOut.Allocation.AzimuthFeedbackAOUT != ValidatedUInt4::NotFitted )
                {
                    aOut.Type = feedbackAOut.AzimuthFeedback.Type;
                    aOut.CurrentMinimum = feedbackAOut.AzimuthFeedback.CurrentMinimum;
                    aOut.CurrentMaximum = feedbackAOut.AzimuthFeedback.CurrentMaximum;
                    aOut.VoltageMinimum = feedbackAOut.AzimuthFeedback.VoltageMinimum;
                    aOut.VoltageMaximum = feedbackAOut.AzimuthFeedback.VoltageMaximum;
                    Node::PerformNodeRecordContentCheck( nodeRecordIsValid,
                                                         GPIUInputOutputManager::ParametersAreSupported( aOut, feedbackAOut.Allocation.AzimuthFeedbackAOUT - 1 ) );
                }
                if ( feedbackAOut.Allocation.MagnitudeFeedbackAOUT != ValidatedUInt4::NotFitted )
                {
                    aOut.Type = feedbackAOut.MagnitudeFeedback.Type;
                    aOut.CurrentMinimum = feedbackAOut.MagnitudeFeedback.CurrentMinimum;
                    aOut.CurrentMaximum = feedbackAOut.MagnitudeFeedback.CurrentMaximum;
                    aOut.VoltageMinimum = feedbackAOut.MagnitudeFeedback.VoltageMinimum;
                    aOut.VoltageMaximum = feedbackAOut.MagnitudeFeedback.VoltageMaximum;
                    Node::PerformNodeRecordContentCheck( nodeRecordIsValid,
                                                         GPIUInputOutputManager::ParametersAreSupported( aOut, feedbackAOut.Allocation.MagnitudeFeedbackAOUT - 1 ) );
                }
            }
        }

        return nodeRecordIsValid;
    }

    Key32 DPIUExternalInterface::NodeRecordVesselKey()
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
    void DPIUExternalInterface::HandleNewNodeRecord()
    {
        // -----------------------------------------------------------------------------
        // Initialise Parameters
        DPIUExternalInterfaceParameters::Init();

        // -----------------------------------------------------------------------------
        // Load Measurements
        // For DPIUExternalInterface must be done AFTER Parameters - The parameters
        // establish the propulsion line location and the DP control priority
        if (NodeRecordExists())
        {
            // Node Record status is "Valid"
            // Call 'Setup()' from the valid Node Record. This will detect changes and wipe Measurements if necessary...
            DPIUExternalInterfaceMeasurements::Setup( NodeIdentity::NodeNumber(), Context().Local.Location, Context().Local.ControlPriority );
        }
        else
        {
            // Node Record status is "Invalid" or "Unknown"
            // Call base 'Setup()' with just our Node Number. This will still load/default Measurements but will leave any saved Setup intact...
            DPIUExternalInterfaceMeasurements::Setup( NodeIdentity::NodeNumber() );
        }
        Measurements::Load();
    }

    DPIUExternalInterfaceNodeRecord::BindingSection& DPIUExternalInterface::Binding()
    {
        _TRACE_ASSERT_( NodeRecordExists() );
        return *GetBinding<DPIUExternalInterfaceNodeRecord, DPIUExternalInterfaceNodeRecord::BindingSection>();
    }

    // PENDING: DP: TBD!!!
    //DPIUExternalInterfaceNodeRecord::ConfigurationSection& DPIUExternalInterface::Configuration()
    //{
    //    _TRACE_ASSERT_( NodeRecordExists() );
    //    return *GetConfiguration<DPIUExternalInterfaceNodeRecord, DPIUExternalInterfaceNodeRecord::ConfigurationSection>();
    //}

    DPIUExternalInterfaceNodeRecord::ContextSection& DPIUExternalInterface::Context()
    {
        _TRACE_ASSERT_( NodeRecordExists() );
        return *GetContext<DPIUExternalInterfaceNodeRecord, DPIUExternalInterfaceNodeRecord::ContextSection>();
    }

    DPIUExternalInterfaceNodeRecord::ParametersSection& DPIUExternalInterface::Parameters()
    {
        _TRACE_ASSERT_( NodeRecordExists() );
        return *GetParameters<DPIUExternalInterfaceNodeRecord, DPIUExternalInterfaceNodeRecord::ParametersSection>();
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
