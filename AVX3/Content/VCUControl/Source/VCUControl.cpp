/// VCUControl-specific HMI
///

// Includes
#include <optional>
#include "Generated/HWMap.h"
#include "Generated/NetworkMap.h"

#include "VCUControl.h"
#include "DualPortStatusLamp.h"
#include "VCUmainPowerMonitor.h"
#include "LeadershipManager.h"
#include "RemoteModelManager.h"
#include "Transfer.h"
#include "OperatingConditionManager.h"
#include "RecordedAddressesReporter.h"
#include "ErrorController.h"
#include "RemoteNotificationController.h"
#include "AutopilotController.h"
#include "RemoteDemandController.h"
#include "IlluminationController.h"
#include "RemoteBackupController.h"
#include "StandardControlSetProcessor.h"

#include "HJFileSystem/FileSystemManager.h"
#include "FaultMonitor.h"
#include "HJTypes/Types.h"
#include "AVX3SystemTracking/GroupMemberNodeTracker.h"
#include "AVX3Population/VCUmainPopulation.h"
#include "AVX3Calibration/VCUmainCalibration.h"
#include "AVX3SystemModel/SystemModel.h"
#include "HJDataLinkComms/NodeMonitor.h"
#include "HJIdentity/NodeIdentity.h"
#include "HJNetworkComms/NetworkStack.h"
#include "HamRTime/Patterns/Functor.h"
#include "VCUControlParameters.h"
#include "VCUControlMeasurements.h"
#include "VCUControlAdjustmentsOwner.h"
#include "VesselIdentityValidator.h"
#include "MeasurementsBackupManager.h"
#include "ParametersBackupStore.h"
#include "PowerSupplyManager.h"
#include "RemoteErrorControllerData.h"
#include "HamRTime/Macros.h"

using namespace HamJet::Drivers;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Characteristics::Population;
using namespace HamJet::Characteristics::Calibration;
using namespace HamJet::Comms::Network;
using namespace HamJet::Comms::DataLink;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types;
using namespace HamJet::Models;
using namespace HamJet::SystemAccess::AVX3;
using HamJet::Models::SystemModels::AVX3::SystemConstraints;


namespace
{
    // On target, we want to locate the Address Book in .bss2, along with all the Network Pools,
    // as it's quite large and is an easy way to free up .bss (which is where most stuff ends up by default).
    // Note that the section is declared by the linker for the target, this is just to keep MSVC builds happy.
    DECLARE_SECTION( .bss2, read, write )
    // Using an optional to decouple allocation (here) from construction (later).
    LOCATE_IN_SECTION( std::optional<AddressBook> addressBook, .bss2 );
}


namespace AVX3
{
    // Class Implementation
    const Function<bool> VCUControl::_IsOverrideableFunction( &IsOverrideable );

    VCUControl::VCUControl() :
        LeaderNode( AVX3Types::Group::Support, VCUControlNodeRecord::Version, false,
                    AVX3Types::Group::Vessel, AVX3Types::Group::None,
                    &_IsOverrideableFunction )
    {
        // -----------------------------------------------------------------------------
        // Initialise Adjustments
        // This must be done before the NodeRecord is loaded so that the last Illumination can be loaded before the Parameters are applied.
        VCUControlAdjustmentsOwner::Init();

        // -----------------------------------------------------------------------------
        // Initialise Calibration and Population services
        VCUmainCalibration::Init();
        VCUmainPopulation::Init();

        HAL::SetInternalADCVref( HJTypes::Voltage{ VCUmainCalibration::InternalADCVREF } );

        // -----------------------------------------------------------------------------
        // Initialise Measurements (just initialises the *class* - doesn't load any Measurements)
        VCUControlMeasurements::Init();

        // Backup manager is enabled for all VCUControl nodes
        MeasurementsBackupManager::Enable( true );
        ParametersBackupStore::Enable( true );

        // -----------------------------------------------------------------------------
        // Initialise Power Monitor
        VCUmainPowerMonitor::Init();

        // -----------------------------------------------------------------------------
        // Initialise RecordedAddresses request handler
        RecordedAddressesReporter::Init( HWMap::CANPortCount );

        // -----------------------------------------------------------------------------
        // Initialise indicators
        DualPortStatusLamp::Init( HWMap::OutputLED_GRN_EXT, HWMap::OutputLED_RED_EXT,
                                  HWMap::OutputLED_GRN_SM, HWMap::OutputLED_RED_SM );

        // -----------------------------------------------------------------------------
        // Initialise GroupMemberNodeTracker with application type
        GroupMemberNodeTracker::Init( AVX3Types::AppType::VCUControlNode );

        static auto shouldSend = Function<bool>( [] () { return LeadershipManager::IsLeading( AVX3Types::Group::Vessel ); } );
        const auto makeFaultCache = []() {
            return RemoteFaultCache( HamJet::SystemAccess::AVX3::NodeTracker::Nodes() );
        };
        static RemoteErrorControllerData errorControllerData( shouldSend, makeFaultCache );
        ErrorController::Init( ErrorController::DataVector( errorControllerData ) );

        static RemoteNotificationController remoteNotificationController;

        AutopilotController::Init();

        FaultMonitor::Init();

        static PowerSupplyManager powerSupplyManager( PowerSupplies<2>
        {
            PowerSupply{ PowerSupplyRole::RingCrossBus, HWMap::OutputPin::OutputPWR_SHDN_SM, ActiveSense::Shutdown },
            PowerSupply{ PowerSupplyRole::ExtensionBus, HWMap::OutputPin::OutputPWR_SHDN_EXT, ActiveSense::Shutdown },
        } );
    }

    void VCUControl::NetworkStackDependentInit()
    {
        // Special VCUControl Initialisation:

        // Init Bus Bridge filter to filter out CANTermination messages
        NetworkStack::BusBridge( BusBridgeID::System0 )->SetBridgedFrameFilter( ExtensionFrameFilters::System0BusBridgeFrameFilter );

        // Enable Node Tracker optimisation for this Node
        addressBook.emplace( NetworkStack::NetworkReference( NetworkPortID::SystemNetwork0 ),
                             NetworkStack::NetworkReference( NetworkPortID::SystemNetwork1 ) );
        NodeTracker::EnableAddressBookOptimisation( addressBook.value() );
    }


    bool VCUControl::CheckNodeRecordContent()
    {
        // Some checks can be done statically:
        static_assert( VCUControlNodeRecord::BindingSection::
                       MaximumAdvancedControllerCount <= SystemConstraints::MaximumAdvancedControllers,
                       "Node record constraints exceed System Constraints" );

        static_assert( VCUControlNodeRecord::BindingSection::
                       MaximumVesselIOExpanderCount <= SystemConstraints::MaximumVesselIOExpanders,
                       "Node record constraints exceed System Constraints" );

        static_assert( VCUControlNodeRecord::BindingSection::
                       MaximumPropulsionLineCount <= SystemConstraints::MaximumPropulsionLines,
                       "Node record constraints exceed System Constraints" );

        static_assert( VCUControlNodeRecord::BindingSection::
                       MaximumAreaCount <= SystemConstraints::MaximumAreas,
                       "Node record constraints exceed System Constraints" );

        static_assert( VCUControlNodeRecord::BindingSection::
                       MaximumControlStationCount <= SystemConstraints::MaximumControlStations,
                       "Node record constraints exceed System Constraints" );

        static_assert( VCUControlNodeRecord::BindingSection::
                       MaximumOperatingPositionCount <= SystemConstraints::MaximumOperatingPositions,
                       "Node record constraints exceed System Constraints" );

        static_assert( VCUControlNodeRecord::BindingSection::
                       MaximumStandardControlSetCount <= SystemConstraints::MaximumStandardControlSets,
                       "Node record constraints exceed System Constraints" );

        static_assert( VCUControlNodeRecord::BindingSection::
                       MaximumThreeAxisControlSetCount <= SystemConstraints::MaximumThreeAxisControlSets,
                       "Node record constraints exceed System Constraints" );

        static_assert( VCUControlNodeRecord::BindingSection::ControlStationSection::
                       MaximumBackupControlSetCount <= SystemConstraints::MaximumBackupControlSetsPerControlStation,
                       "Node record constraints exceed System Constraints" );

        static_assert( VCUControlNodeRecord::BindingSection::
                       MaximumLocalRemoteNetworkExtenderCount <= SystemConstraints::MaximumRemoteNetworkExtendersPerExtensionBus,
                       "Node record constraints exceed System Constraints" );

        static_assert( VCUControlNodeRecord::BindingSection::
                       MaximumPeerRemoteNetworkExtenderCount <= SystemConstraints::MaximumRemoteNetworkExtendersPerExtensionBus,
                       "Node record constraints exceed System Constraints" );

        static_assert( VCUControlNodeRecord::BindingSection::MaximumPropulsionLineCount ==
                       VCUControlNodeRecord::ParametersSection::MaximumJetOffsetsCount,
                       "Node record maximum Propulsion Line counts mismatch" );

        // PENDING: MULTI-OperatorHMI : In the current System Model, there can be only one OperatorHMI per Operating Position.
        // This will need to change later...
        //static_assert(VCUControlNodeRecord::BindingSection::OperatingPositionSection::
        //                MaximumOperatorHMICount <= SystemConstraints::MaximumOperatorHMIsPerOperatingPosition,
        //               "Node record constraints exceed System Constraints");

        static_assert( VCUControlNodeRecord::BindingSection::OperatingPositionSection::OperatorHMISection::
                        MaximumGearboxInputCount <= SystemConstraints::MaximumGearboxInputsPerOperatingPosition,
                       "Node record constraints exceed System Constraints" );

        bool nodeRecordIsValid = _nodeRecord.IsValid();
        if ( !nodeRecordIsValid )
        {
            _nodeRecordStatus = { ErrorInvalid, _nodeRecord.pInvalidContentDescription };
        }
        else
        {
            // Validate Identity
            PerformNodeRecordContentCheck( nodeRecordIsValid, VesselIdentityValidator::VesselKeyMatchesGUID( _nodeRecord.Vessel.Identity.VesselKey ),
                                           "Unsupported: Vessel Key doesn't match Vessel Identifier" );

            // Validate Binding
            PerformNodeRecordContentCheck( nodeRecordIsValid, RemoteModelIsValid( _nodeRecord.Binding ),
                                           "Unsupported: Remote Model" );

            PerformNodeRecordContentCheck( nodeRecordIsValid, ( _nodeRecord.Binding.LocalRemoteNetworkExtenderCount ==
                                                                _nodeRecord.Binding.PeerRemoteNetworkExtenderCount ),
                                           "Nonsense: RemoteNetworkExtenderCounts not equal" );

            // Validate Parameters
            // PENDING: Magic number:
            constexpr uint8_t maximumCurveID = 6;
            PerformNodeRecordContentCheck( nodeRecordIsValid,
                                          ( _nodeRecord.Parameters.StandardControl.HelmWheelCurveId <= maximumCurveID ),
                                          "Unsupported: HelmWheelCurveId > 6" );
            PerformNodeRecordContentCheck( nodeRecordIsValid,
                                          ( _nodeRecord.Parameters.StandardControl.HelmJoystickCurveId <= maximumCurveID ),
                                          "Unsupported: HelmJoystickCurveId > 6" );
            PerformNodeRecordContentCheck( nodeRecordIsValid,
                                          ( _nodeRecord.Parameters.StandardControl.HelmTillerCurveId <= maximumCurveID ),
                                          "Unsupported: HelmTillerCurveId > 6" );

            PerformNodeRecordContentCheck( nodeRecordIsValid,
                                           _nodeRecord.Binding.PropulsionLineCount > 0,
                                           "Nonsense: No propulsion-lines bound!" );


            // Quin Jets are actually partially supported, but not with all features:
            if ( _nodeRecord.Binding.PropulsionLineCount >= 5 )
            {
                // Requires Dual-SDU or some other Gearbox HMI:
                PerformNodeRecordContentCheck( nodeRecordIsValid,
                                               _nodeRecord.Binding.PropulsionLineCount < 6,
                                               "Unsupported: Six Jet Configurations" );

                // Requires support in the VesselModel:
                PerformNodeRecordContentCheck( nodeRecordIsValid,
                                               !_nodeRecord.Configuration.Local.ThrustVectorControlMethodIsEnabled,
                                               "Unsupported: Advanced Control with Quin Jets (even with Only Use Outer Jets selected)" );

                // Calculated Centre Demand is dependent on Gearbox State, which is currently only calculated for PortOuter and StbdOuter:
                // Note that "non-Calculated" (i.e. averaging inputs) Should Just Work
                PerformNodeRecordContentCheck( nodeRecordIsValid,
                                               !_nodeRecord.Parameters.StandardControl.CentreDemandAllocationIsCalculated,
                                               "Unsupported: Calculated Centre Demand Allocation with Quin Jets" );
            }

            if ( _nodeRecord.Parameters.HMI.NightVisionModeIsAllowed )
            {
                // Night Vision Mode currently only supported on Non-Hybrid Singles and Twin Jets
                // PENDING:-NVIS: This is likely to change in the future...
                PerformNodeRecordContentCheck( nodeRecordIsValid,
                                               _nodeRecord.Binding.PropulsionLineCount <= 2,
                                               "Unsupported: NVIS Mode on more than Twin Jet Configuration" );

                PerformNodeRecordContentCheck( nodeRecordIsValid,
                                               _nodeRecord.Configuration.Vessel.PropulsionType == HJTypes::VesselPropulsionType::InternalCombustion,
                                               "Unsupported: NVIS Mode on Hybrid or Electric vessels" );
            }
        }

        if ( Utilities::ElectricMachineOutputIsFitted( _nodeRecord.Configuration.Vessel.PropulsionType ) )
        {
            // If Electric Machine Output is fitted, we really should have at least one propulsion-line
            // with an Electric Machine Interface. We further require that all Electric Machine Interfaces have a
            // provider Electrical System Interface with an Electrical System Error Controller
            uint32_t electricMachineInterfaceCount = 0;
            for ( uint_fast8_t plineIndex = 0; plineIndex < _nodeRecord.Binding.PropulsionLineCount; plineIndex++ )
            {
                if ( _nodeRecord.Binding.PropulsionLine[plineIndex].ElectricMachineInterfaceIsFitted )
                {
                    electricMachineInterfaceCount++;
                    const auto emInterfaceProviderReference = _nodeRecord.Binding.PropulsionLine[plineIndex].ElectricMachineInterface.UnitDesignReference;
                    // There must be an Electrical System Interface with the same Design Reference
                    bool foundProvider = false;
                    for ( uint_fast8_t esInterfaceIndex = 0; esInterfaceIndex < _nodeRecord.Binding.ElectricalSystemInterfaceCount; esInterfaceIndex++ )
                    {
                        const auto& esInterfaceBinding = _nodeRecord.Binding.ElectricalSystemInterface[esInterfaceIndex];
                        if ( esInterfaceBinding.Provider.UnitDesignReference == emInterfaceProviderReference )
                        {
                            foundProvider = true;
                            break;
                        }
                    }
                    PerformNodeRecordContentCheck( nodeRecordIsValid, foundProvider, "Invalid: Electric Machine with no Electrical System Interface" );

                }
            }
            PerformNodeRecordContentCheck( nodeRecordIsValid, ( electricMachineInterfaceCount > 0 ), "Invalid: Electric Machine Output fitted but no EM Interfaces" );

            bool essIsFitted = false;
            // While we can bind up to 4 Electrical System Interfaces, we need to make sure that they overlap in Scope so that we only have up to 2 unique Electrical Systems.
            // We also require these Electrical Systems to have certain homogenous Properties, as the Cyclers assume this.
            HamJet::RTE::Collections::FixedSizeVector<HJTypes::ElectricalSystemScope, SystemModels::AVX3::SystemConstraints::MaximumElectricalSystems> electricalSystemScopes;
            std::optional<HamJet::Types::HJTypes::ValidatedUInt8> ecsCount;
            std::optional<HamJet::Types::HJTypes::ValidatedUInt8> batteryStringGroupCount;
            std::optional<HamJet::Types::HJTypes::ValidatedUInt8> batteryStringCount;

            for ( uint_fast8_t esInterfaceIndex = 0; esInterfaceIndex < _nodeRecord.Binding.ElectricalSystemInterfaceCount; esInterfaceIndex++ )
            {
                const auto& esInterfaceBinding = _nodeRecord.Binding.ElectricalSystemInterface[esInterfaceIndex];

                const auto scope = esInterfaceBinding.ElectricalSystem.Context.Scope;
                bool scopeAlreadySeen = std::any_of( electricalSystemScopes.begin(), electricalSystemScopes.end(),
                                                     [scope]( const auto& existingScope ) { return existingScope == scope; } );
                if ( !scopeAlreadySeen )
                {
                    PerformNodeRecordContentCheck( nodeRecordIsValid,
                                                   electricalSystemScopes.Count() < SystemModels::AVX3::SystemConstraints::MaximumElectricalSystems,
                                                   "Invalid: Only support up to two Electrical Systems" );
                    electricalSystemScopes.Add( scope );
                }

                if ( esInterfaceBinding.ElectricalSystem.EnergyStorageSystemIsFitted )
                {
                    const auto& essBinding = esInterfaceBinding.ElectricalSystem.EnergyStorageSystem;
                    PerformNodeRecordContentCheck( nodeRecordIsValid,
                                                   IsInRange( essBinding.StringGroupCount ) &&
                                                   essBinding.StringGroupCount <= HJTypes::Instance::Maximum,
                                                   "Invalid: EnergyStorageSystem String Group Count out of range" );
                    PerformNodeRecordContentCheck( nodeRecordIsValid,
                                                   IsInRange( essBinding.StringCount ) &&
                                                   essBinding.StringCount <= HJTypes::Instance::Maximum,
                                                   "Invalid: EnergyStorageSystem String Count out of range" );

                    if ( !batteryStringGroupCount.has_value() )
                    {
                        batteryStringGroupCount = essBinding.StringGroupCount;
                    }
                    else
                    {
                        PerformNodeRecordContentCheck( nodeRecordIsValid,
                                                       batteryStringGroupCount.value() == essBinding.StringGroupCount,
                                                       "Unsupported: Energy Storage Systems with differing String Group Count" );
                    }

                    if ( !batteryStringCount.has_value() )
                    {
                        batteryStringCount = essBinding.StringCount;
                    }
                    else
                    {
                        PerformNodeRecordContentCheck( nodeRecordIsValid,
                                                       batteryStringCount.value() == essBinding.StringCount,
                                                       "Unsupported: Energy Storage Systems with differing String Group Count" );
                    }

                    // PENDING: No Node Record support in the VCU for odd-one-out String Group Layouts, even though the model and ESIU does support it.
                    // For now, we are planning on getting away with assuming that all String Groups have the Nominal number of Strings.
                    // So check this here
                    PerformNodeRecordContentCheck( nodeRecordIsValid,
                                                   ( essBinding.StringCount % essBinding.StringGroupCount == 0 ),
                                                   "Unsupported: All String Groups must have the same number of Strings per Group" );


                    essIsFitted = true;
                }

                if ( !ecsCount.has_value() )
                {
                    ecsCount = esInterfaceBinding.ElectricalSystem.Configuration.ElectricalControlSystemCount;
                }
                else
                {
                    PerformNodeRecordContentCheck( nodeRecordIsValid,
                                                   ecsCount.value() == esInterfaceBinding.ElectricalSystem.Configuration.ElectricalControlSystemCount,
                                                   "Unsupported: Electrical Systems with differing Electrical Control System Count" );
                }
            }

            // Only need battery level parameters to be valid if SOC is to be used for mode determination
            if ( _nodeRecord.Configuration.Vessel.HybridPowerModeDependsOnBatterySOC )
            {
                PerformNodeRecordContentCheck( nodeRecordIsValid,
                                               essIsFitted,
                                               "Invalid: Must have one or more Energy Storage Systems if HybridPowerModeDependsOnBatterySOC is true"  );
            }

        }

        // Check Throttle Lever Curve
        {
            static_assert( VCUControlNodeRecord::ParametersSection::MaximumThrottleLeverCurveCount <= DEPRECATEDVesselControlParameters::MaximumThrottleLeverCurveCount );
            HJTypes::InputDemandPair leverCurve[VCUControlNodeRecord::ParametersSection::MaximumThrottleLeverCurveCount ];
            const auto leverCurveCount = _nodeRecord.Parameters.ThrottleLeverCurveCount;
            for ( uint32_t i = 0; i <  leverCurveCount; i++ )
            {
                leverCurve[i] = { _nodeRecord.Parameters.ThrottleLeverCurve[i].Input, _nodeRecord.Parameters.ThrottleLeverCurve[i].Demand };
            }


            PerformNodeRecordContentCheck( nodeRecordIsValid,
                                           StandardControlSetProcessor::ParametersAreValid( leverCurve, leverCurveCount, _nodeRecord.Parameters.EngineControl.MaximumIdleThrottleAdjustment ),
                                           "Invalid: Throttle Lever Curve" );
        }

        return nodeRecordIsValid;
    }

    HJTypes::Key32 VCUControl::NodeRecordVesselKey()
    {
        if ( NodeRecordExists() )
        {
            return _nodeRecord.Vessel.Identity.VesselKey;
        }
        return HJTypes::Key32::None;
    }

    void VCUControl::HandleNewNodeRecord()
    {
        // -----------------------------------------------------------------------------
        // Initialise Parameters
        // VCUControl has been written to not care which goes first between Parameters and Measurements (see AdvancedControlProcessor)
        VCUControlParameters::Init();

        if ( NodeRecordExists() )
        {
            bool isSingleJetSystem = ( Binding().PropulsionLineCount == 1 );

            RemoteDemandController::SetSingleJetSystem( isSingleJetSystem );
            Transfer::SetSwayInputIsFitted( !isSingleJetSystem );
        }

        // -----------------------------------------------------------------------------
        // Load Measurements
        // VCUControl has been written to not care which goes first between Parameters and Measurements (see AdvancedControlProcessor)
        // NOTE however that the MeasurementsBackupManager assumes that Measurements are loaded before the System Model is built (i.e. before the
        // NodeTracker is cleared)
        VCUControlMeasurements::Setup();
        Measurements::Load();

        // -----------------------------------------------------------------------------
        // Load Adjustments
        // Currently VCUControl does not care which goes first between Parameters and Adjustments - that is resolved by CheckAdjustments()
        VCUControlAdjustmentsOwner::Load();

        // Call this AFTER BOTH Parameters and Adjustments have been Init'ed and Loaded
        VCUControlAdjustmentsOwner::CheckAdjustments();
    }

    VCUControlNodeRecord::BindingSection& VCUControl::Binding()
    {
        _TRACE_ASSERT_( NodeRecordExists() );
        return *GetBinding<VCUControlNodeRecord, VCUControlNodeRecord::BindingSection>();
    }

    VCUControlNodeRecord::ConfigurationSection& VCUControl::Configuration()
    {
        _TRACE_ASSERT_( NodeRecordExists() );
        return *GetConfiguration<VCUControlNodeRecord, VCUControlNodeRecord::ConfigurationSection>();
    }

    VCUControlNodeRecord::ParametersSection& VCUControl::Parameters()
    {
        _TRACE_ASSERT_( NodeRecordExists() );
        return *GetParameters<VCUControlNodeRecord, VCUControlNodeRecord::ParametersSection>();
    }

    VCUControlNodeRecord::SystemRingBusCrossSegmentUnitsSection& VCUControl::SystemRingBusCrossSegmentUnits()
    {
        _TRACE_ASSERT_( NodeRecordExists() );
        return *GetSystemRingBusCrossSegmentUnits<VCUControlNodeRecord, VCUControlNodeRecord::SystemRingBusCrossSegmentUnitsSection>();
    }

    // Determine whether the VCUControl is override-able or not.
    bool VCUControl::IsOverrideable()
    {
        bool overrideable = false;

        if ( LeadershipManager::IsLeading( AVX3Types::Group::Vessel ) )
        {
            // Checks for the active VCUControl node to become override-able
            if ( !GroupMemberNodeTracker::AllMembersOverrideable() )
            {
                // Not all members are override-able, which means we are not override-able
                overrideable = false;
            }
            else
            {
                if ( ( OperatingConditionManager::OperatingCondition() == AVX3Types::OperatingCondition::NonFunctional ) ||
                     ( OperatingConditionManager::OperatingCondition() == AVX3Types::OperatingCondition::NonParticipating ) )
                {
                    overrideable = true;
                }
                else
                {
                    // Node is Operational - check InControlSet and API state
                    //
                    if ( ( Transfer::ControlSetInControl() != nullptr ) &&
                         ( Transfer::ControlSetInSafeState( *Transfer::ControlSetInControl() ) == Transfer::ControlSetState::Unsafe ) )
                    {
                        // In Control Standard Control Set Throttle Levers must be idle and Reverse Duct Levers must be zero to become override-able,
                        // OR In Control Three Axis Control Set must be Centred,
                        // OR the In Control Control Set is unsupported (must be override-able so that this can be corrected)
                        overrideable = false;
                    }
                    else if ( AutopilotController::IsEngaged() )
                    {
                        // Autopilot must not be engaged to become override-able
                        overrideable = false;
                    }
                    else if ( RemoteBackupController::IsActiveOnAnyPropulsionLine() )
                    {
                        _DEBUG_ASSERT_INFO_( false, "Remote Backup is NOT available for VCU. We should never reach here." );
                        overrideable = false;
                    }
                    else
                    {
                        // Passed all the checks! we are override-able
                        overrideable = true;
                    }
                }
            }
        }
        else
        {
            // If the VCUControl isn't the active leader, then IsOverrideable is true
            overrideable = true;
        }

        return overrideable;
    }

    uint8_t VCUControl::GetSystemRingBusAddresses( BusStatus::AddressArray& recordedAddresses )
    {
        return NodeMonitor::GetActiveAddresses( recordedAddresses, SystemConstraints::MaximumNodeAddressesPerBus,
                                                                                                    HamJet::Drivers::HWMap::CANPort::SystemRing );
    }

    uint8_t VCUControl::GetExtensionBusAddresses( BusStatus::AddressArray& recordedAddresses )
    {
        return NodeMonitor::GetActiveAddresses( recordedAddresses, SystemConstraints::MaximumNodeAddressesPerBus,
                                                                                                    HamJet::Drivers::HWMap::CANPort::Extension );
    }

}
// namespace AVX3

// PENDING - Find a nicer way of doing this (e.g. pass NodeIdentity a functor that will return the node number)
HJTypes::NodeNumber HamJet::Characteristics::Identity::NodeIdentity::ReadNodeNumber()
{
    bool bNotA;
    if ( HAL::ReadPin( HWMap::InputBNOTA, bNotA ) )
    {
        return ( static_cast<HJTypes::NodeNumber>( bNotA ? 1 : 0 ) );
    }
    return HJTypes::NodeNumber::Invalid;
}
