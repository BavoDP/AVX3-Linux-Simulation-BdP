/// JCUControl-specific HMI
///

// Includes
#include "JCUControl.h"
#include "GPIOIndicator.h"
#include "StatusLamp.h"
#include "MuxManager.h"
#include "FaultMonitor.h"
#include "JetAxesManager.h"
#include "JetShaftSpeedMonitor.h"
#include "Generated/HWMap.h"
#include "JetLocationLamp.h"
#include "JetOilMonitor.h"
#include "JCUmainPowerMonitor.h"
#include "JetControlModelManager.h"
#include "JCUControlParameters.h"
#include "JCUControlMeasurements.h"
#include "JCUControlAdjustmentsCache.h"

#include "AVX3SystemModel/SystemModel.h"
#include "AVX3Population/JCUmainPopulation.h"
#include "AVX3Calibration/JCUmainCalibration.h"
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
    // Constant Data
    // NOTE: SOLENOID BINDING!!!
    // Get these wrong way round and the boat steering will be inverted!
    const JetAxisSupervisorSTM::HALInterface JetAxesManager::_SteeringHAL =
    {
        HWMap::ADCSTR,
        HWMap::ADCMON_POS_5V,
        // No power select on JCU
        HWMap::OutputPin::OutputNone,
        HWMap::ConstantCurrentSTR_STBD,
        HWMap::ConstantCurrentSTR_PORT
    };

    // NOTE: SOLENOID BINDING!!!
    // Get these wrong way round and the boat reverse will be inverted!
    const JetAxisSupervisorSTM::HALInterface JetAxesManager::_ReverseHAL =
    {
        HWMap::ADCREV,
        HWMap::ADCMON_POS_5V,
        // No power select on JCU
        HWMap::OutputPin::OutputNone,
        HWMap::ConstantCurrentREV_UP,
        HWMap::ConstantCurrentREV_DN
    };


    // Class Implementation
    JCUControl::JCUControl() :
        FollowerNode( Group::PropulsionLine,
                      JCUControlNodeRecord::Version, true )
    {
        // -----------------------------------------------------------------------------
        // Initialise Adjustments
        JCUControlAdjustmentsCache::Init();

        // -----------------------------------------------------------------------------
        // Initialise Calibration and Population services
        JCUmainCalibration::Init();
        JCUmainPopulation::Init();

        HAL::SetInternalADCVref( HJTypes::Voltage{ JCUmainCalibration::InternalADCVREF } );

        // -----------------------------------------------------------------------------
        // Initialise Measurements (just initialises the *class* - doesn't load any Measurements)
        JCUControlMeasurements::Init();

        // -----------------------------------------------------------------------------
        // Initialise Power Monitor
        JCUmainPowerMonitor::Init();

        // -----------------------------------------------------------------------------
        // Initialise indicators
        StatusLamp::Init( HWMap::OutputLED_GRN, HWMap::OutputLED_RED );

        JetLocationLamp::Init( HWMap::OutputOUTLEDBLUE, HWMap::OutputOUTLEDWHITE,
                               HWMap::OutputINLEDBLUE, HWMap::OutputINLEDWHITE );

        FaultMonitor::Init();

        // -----------------------------------------------------------------------------
        // Initialise JetManagers
        // If the Population Status is 'OK', then ALL of the values have been successfully read
        // from the Table and none are defaulted - and therefore MUST be OK for use.
        // If the Population Status is 'Truncated', then ALL of the values have either been
        // successfully read from the Table OR have been defaulted to the correct values for
        // this hardware - and therefore MUST be OK for use.
        JetAxisSupervisorSTM::SensorInterface steering =
        {
            JCUmainPopulation::STRRHigh, JCUmainPopulation::STRRLow,
            // Reference is common to both Steering & Reverse
            JCUmainPopulation::MONPOS5VRHigh, JCUmainPopulation::MONPOS5VRLow
        };
        JetAxisSupervisorSTM::SensorInterface reverse =
        {
            JCUmainPopulation::REVRHigh, JCUmainPopulation::REVRLow,
            // Reference is common to both Steering & Reverse
            JCUmainPopulation::MONPOS5VRHigh, JCUmainPopulation::MONPOS5VRLow
        };

        // Controller power is not software configurable.
        JetAxesManager::Init( *HAL::ConstantCurrentDevice( HWMap::ConstantCurrentDevice::SOL ),
                              HWMap::OutputPin::OutputNone, HWMap::OutputPin::OutputNone,
                              JCUmainPopulation::Status, steering, reverse );

        // Sensor power is not software configurable.
        JetShaftSpeedMonitor::Init( HWMap::CaptureRPM_PRSR, HWMap::OutputPin::OutputNone );

        // -----------------------------------------------------------------------------
        // Initialise JetOilMonitor
        static AbsoluteSensorBuilder jhpuOilLevelSensorBuilder;
        static AbsoluteSensorBuilder jhpuOilTemperatureSensorBuilder;
        static AbsoluteSensorBuilder jhpuOilPressureSensorBuilder;
        static AbsoluteSensorBuilder bearingOilLevelSensorBuilder;
        static AbsoluteSensorBuilder bearingOilTemperatureSensorBuilder;
        static AbsoluteSensorBuilder bearingOilPressureSensorBuilder;
        JetOilMonitor::Init( JCUmainPopulation::Status, JCUmainCalibration::Status,
                             JetOilMonitor::JetOilSensorBuilders{ &jhpuOilLevelSensorBuilder, &jhpuOilTemperatureSensorBuilder, &jhpuOilPressureSensorBuilder,
                                                                  &bearingOilLevelSensorBuilder, &bearingOilTemperatureSensorBuilder, &bearingOilPressureSensorBuilder } );

        // -----------------------------------------------------------------------------
        // Initialise MuxManager
        constexpr HamJet::RTE::Collections::Flags nonMuxCriticalFaults(
        {
            AVX3Types::JCUControlFaultFlagID::UnitMaturity,
            AVX3Types::JCUControlFaultFlagID::LoadedApplication
        } );

        MuxManager::Init( NodeIdentity::NodeNumber(), HWMap::OutputPin::OutputMUX_REQ, HWMap::InputPin::InputMUX_MON,
                          HWMap::InputPin::InputMUX_NOREQ, HWMap::InputPin::InputMICRO_RX, HWMap::OutputPin::OutputMICRO_TX,
                          nonMuxCriticalFaults.Cast<AVX3Types::GenericFaultFlagID>() );
        // MuxManager is triggered by Operating Condition State Machine to request the Mux on entering 'Fully Operational' OR
        // entering 'Operational With Non-Critical Faults' with no Mux-Critical Faults present

    }

    void JCUControl::NetworkStackDependentInit()
    {
        // All networks
        JetAxesManager::Configure( NetworkService::AllNetworks );
    }

    bool JCUControl::CheckNodeRecordContent()
    {
        // Some checks can be done statically:
        static_assert( JCUControlNodeRecord::BindingSection::
                        MaximumRemoteControllerCount <= SystemConstraints::MaximumRemoteControllers,
                       "Node record constraints exceed System Constraints" );

        bool nodeRecordIsValid = _nodeRecord.IsValid();
        if ( !nodeRecordIsValid )
        {
            _nodeRecordStatus = { ErrorInvalid, _nodeRecord.pInvalidContentDescription };
        }
        else
        {
            // Validate Configuration
            // PENDING: We don't currently support these configurations
            PerformNodeRecordContentCheck( nodeRecordIsValid,
                                           ( _nodeRecord.Configuration.Local.AuxiliaryHydraulicPumpInputIsFitted == false ),
                                           "Unsupported: AuxiliaryHydraulicPumpInputIsFitted" );
            PerformNodeRecordContentCheck( nodeRecordIsValid,
                                           ( _nodeRecord.Configuration.Local.AuxiliaryHydraulicPumpOutputIsFitted == false ),
                                           "Unsupported: AuxiliaryHydraulicPumpOutputIsFitted" );
            PerformNodeRecordContentCheck( nodeRecordIsValid,
                                           ( _nodeRecord.Configuration.Local.BearingOilPumpOutputIsFitted == false ),
                                           "Unsupported: BearingOilPumpOutputIsFitted" );
            PerformNodeRecordContentCheck( nodeRecordIsValid,
                                           ( _nodeRecord.Configuration.Local.ForcedWaterLubricationPumpInputIsFitted == false ),
                                           "Unsupported: ForcedWaterLubricationPumpInputIsFitted" );

            // Validate Parameters
            {
                auto& jetAxisController = _nodeRecord.Parameters.PropulsionLine.JetAxisController;
                JetAxisPositionParameterData steering = { jetAxisController.SteeringPositionIsFitted };
                JetAxisPositionParameterData reverse = { jetAxisController.ReversePositionIsFitted };
                if ( steering.IsFitted )
                {
                    steering.Kp = jetAxisController.SteeringPosition.Kp;
                    steering.Kd = jetAxisController.SteeringPosition.Kd;
                    steering.N = jetAxisController.SteeringPosition.N;
                    steering.IMax = jetAxisController.SteeringPosition.IMax;
                    steering.IThreshold = jetAxisController.SteeringPosition.IThreshold;
                    steering.ISlewLimit = jetAxisController.SteeringPosition.ISlewLimit;
                    steering.ErrorThreshold = jetAxisController.SteeringPosition.ErrorThreshold;
                    steering.OpenLoopCurrent = jetAxisController.SteeringPosition.OpenLoopCurrent;
                    steering.OpenLoopPulseTime = jetAxisController.SteeringPosition.OpenLoopPulseTime;
                    steering.GiveUpOnUnachievedPositionTime = jetAxisController.SteeringPosition.GiveUpOnUnachievedPositionTime;
                    steering.SolenoidPolarityInversion = jetAxisController.SteeringPosition.SolenoidPolarityInversion;
                    steering.PositionSensorPolarityInversion = jetAxisController.SteeringPosition.PositionSensorPolarityInversion;
                    steering.StuckTimeout = jetAxisController.SteeringPosition.StuckTimeout;
                }
                if ( reverse.IsFitted )
                {
                    reverse.Kp = jetAxisController.ReversePosition.Kp;
                    reverse.Kd = jetAxisController.ReversePosition.Kd;
                    reverse.N = jetAxisController.ReversePosition.N;
                    reverse.IMax = jetAxisController.ReversePosition.IMax;
                    reverse.IThreshold = jetAxisController.ReversePosition.IThreshold;
                    reverse.ISlewLimit = jetAxisController.ReversePosition.ISlewLimit;
                    reverse.ErrorThreshold = jetAxisController.ReversePosition.ErrorThreshold;
                    reverse.OpenLoopCurrent = jetAxisController.ReversePosition.OpenLoopCurrent;
                    reverse.OpenLoopPulseTime = jetAxisController.ReversePosition.OpenLoopPulseTime;
                    reverse.GiveUpOnUnachievedPositionTime = jetAxisController.ReversePosition.GiveUpOnUnachievedPositionTime;
                    reverse.SolenoidPolarityInversion = jetAxisController.ReversePosition.SolenoidPolarityInversion;
                    reverse.PositionSensorPolarityInversion = jetAxisController.ReversePosition.PositionSensorPolarityInversion;
                    reverse.StuckTimeout = jetAxisController.ReversePosition.StuckTimeout;
                }
                PerformNodeRecordContentCheck( nodeRecordIsValid, ( JetAxesManager::ParametersAreSupported( steering, reverse ) ),
                                               "JetAxesManager: Unsupported Steering/Reverse Parameters" );
            }
            {
                auto& jetShaftSpeed = _nodeRecord.Parameters.PropulsionLine.JetShaftSpeed;
                PerformNodeRecordContentCheck( nodeRecordIsValid,
                                               ( JetShaftSpeedMonitor::ParametersAreSupported( jetShaftSpeed.ShaftSpeedInputIsFitted,
                                                                                               jetShaftSpeed.ShaftSpeedInput.FeatureCount ) ),
                                               "JetShaftSpeedMonitor: Unsupported Jet Shaft Speed Parameters" );
            }
            PerformNodeRecordContentCheck( nodeRecordIsValid,
                                           ( JetOilMonitor::ParametersAreSupported( _nodeRecord.Parameters.PropulsionLine.JetOilStatus ) ),
                                           "JetOilMonitor: Unsupported Jet Oil Status Parameters" );
        }

        return nodeRecordIsValid;
    }

    Key32 JCUControl::NodeRecordVesselKey()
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
    void JCUControl::HandleNewNodeRecord()
    {
        // -----------------------------------------------------------------------------
        // Initialise Parameters
        // Do this BEFORE Measurements as for JCUControl some Measurements are validated against values loaded from Parameters
        JCUControlParameters::Init();

        // We checked while validating parameters that JetShaftFeatureCount is in range, so the cast below is safe
        JetShaftSpeedMonitor::Configure( JCUControlParameters::ShaftSpeedInputIsFitted(),
                                         static_cast<uint_fast8_t>( JCUControlParameters::JetShaftFeatureCount() ) );

        // -----------------------------------------------------------------------------
        // Load Measurements
        // For JCUControl must be done AFTER Parameters
        // At this point, NewVesselKeyDetected() has been called if we have switched vessels.
        // JCU's also need to know if they have switched Propulsion-Lines OR Functions (S<->R)
        if ( NodeRecordExists() )
        {
            // Node Record status is "Valid"
            // Call 'Setup()' from the valid Node Record. This will detect changes and wipe Measurements if necessary...
            JCUControlMeasurements::Setup( NodeIdentity::NodeNumber(), Context().Local.Location,
                                           JetControlParameters::ReverseDuctIsFitted(),
                                           JetControlParameters::SteeringNozzleIsFitted() );
        }
        else
        {
            // Node Record status is "Invalid" or "Unknown"
            // Call base 'Setup()' with just our Node Number. This will still load/default Measurements but will leave any saved Setup intact...
            JCUControlMeasurements::Setup( NodeIdentity::NodeNumber() );
        }
        Measurements::Load();

        // -----------------------------------------------------------------------------
        // Load Adjustments
        JCUControlAdjustmentsCache::Load();
    }

    JCUControlNodeRecord::BindingSection& JCUControl::Binding()
    {
        _TRACE_ASSERT_( NodeRecordExists() );
        return *GetBinding<JCUControlNodeRecord, JCUControlNodeRecord::BindingSection>();
    }

    JCUControlNodeRecord::ConfigurationSection& JCUControl::Configuration()
    {
        _TRACE_ASSERT_( NodeRecordExists() );
        return *GetConfiguration<JCUControlNodeRecord, JCUControlNodeRecord::ConfigurationSection>();
    }

    JCUControlNodeRecord::ContextSection& JCUControl::Context()
    {
        _TRACE_ASSERT_( NodeRecordExists() );
        return *GetContext<JCUControlNodeRecord, JCUControlNodeRecord::ContextSection>();
    }

    JCUControlNodeRecord::ParametersSection& JCUControl::Parameters()
    {
        _TRACE_ASSERT_( NodeRecordExists() );
        return *GetParameters<JCUControlNodeRecord, JCUControlNodeRecord::ParametersSection>();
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
