/// ESIUControlInterface-specific initialisation
///

// Includes
#include "Generated/ElectricalSystemErrorControllerData.h"
#include "Generated/ESIUControlInterfaceDiagnostics.h"
#include "Generated/HWMap.h"
#include "Generated/NetworkMap.h"

#include "CorvusESSModelManager.h"

#include "DanfossECSModelManager.h"

#include "EIUethPowerMonitor.h"
#include "ESIUControlInterface.h"
#include "ESIUControlInterfaceParameters.h"
#include "HJECSModelManager.h"
#include "XCPElectricalSystemModelManager.h"
#include "InTechCCLModelManager.h"
#include "EthernetMuxManager.h"

#include "ErrorController.h"
#include "FaultMonitor.h"
#include "MembershipManager.h"
#include "StatusLamp.h"
#include "Pacemaker.h"

#include "AVX3Population/EIUethPopulation.h"
#include "AVX3Calibration/EIUethCalibration.h"
#include "HJIdentity/NodeIdentity.h"
#include "HJHAL/HAL.h"
#include "HamRTime/Math/Arithmetic.h"
#include "HJInternetComms/InternetStack.h"
#include "HJNetworkComms/NetworkStack.h"
#include "XCTypes/Utilities.h"


using namespace HamJet::Drivers;
using namespace HamJet::Characteristics::Population;
using namespace HamJet::Characteristics::Calibration;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::Models::System;
using namespace HamJet::Types;
using namespace HamJet::Comms::Internet;
using namespace HamJet::Comms::Modbus;
using namespace HamJet::Comms::Network;
using namespace HamJet::Comms::ISO11783;
using namespace HamJet::Protocols;

using HamJet::RTE::Patterns::Function;
using HamJet::Types::XCTypes::Utilities::IsUsableAddress;


namespace AVX3
{
    // Class Implementation
    // PENDING - May need to become a Leader node once ESIU redundancy is implemented
    ESIUControlInterface::ESIUControlInterface() :
        FollowerNode( AVX3Types::Group::VesselOrPropulsionLine, ESIUControlInterfaceNodeRecord::Version, false )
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
        // Initialise indicators
        StatusLamp::Init( HWMap::OutputLED_GRN, HWMap::OutputLED_RED );

        // -----------------------------------------------------------------------------
        // Initialise Fault Monitor
        // We defer initialising the Error Controller until we have a node record
        // as we need to know the interface type
        FaultMonitor::Init();

        // -----------------------------------------------------------------------------
        // Initialise Internet Stack
        // This has to happen here (or somewhere later on) as it requires
        // access to the HW table and Parameters
        InternetStack::Init();

        // -----------------------------------------------------------------------------
        // Create Danfoss ECS Model
        static DanfossECSModelManager danfossECSModelManager;
        ESIUControlInterfaceDiagnostics::SetDanfossECSModel( danfossECSModelManager.SystemModel() );

        // -----------------------------------------------------------------------------
        // Create HJ ECS Model
        static HJECSModelManager hJECSModelManager;
        ESIUControlInterfaceDiagnostics::SetHJECSModel( hJECSModelManager.SystemModel() );

        // -----------------------------------------------------------------------------
        // Create Corvus ESS Model
        static CorvusESSModelManager corvusESSModelManager;
        ESIUControlInterfaceDiagnostics::SetCorvusESSModel( corvusESSModelManager.SystemModel() );

        // -----------------------------------------------------------------------------
        // Create XCP Electrical System Model
        // PENDING - We create a lot of models here, that aren't all needed at the same time.
        //           Consider using a shared memory pool instead of each having their own
        //           http://hamctl/trac/ticket/9182
        static XCPElectricalSystemModelManager xcpElectricalSystemModelManager;
        ESIUControlInterfaceDiagnostics::SetXCPElectricalSystemModel( xcpElectricalSystemModelManager.SystemModel() );

        // -----------------------------------------------------------------------------
        // Create Shore Charging Interface:
        // PENDING: Same model shared memory pool concern as above.
        static InTechCCLModelManager inTechCCLModelManager;
    }

    bool ESIUControlInterface::CheckNodeRecordContent()
    {
        static_assert( InTech::MaximumChargeControllerCount >=
                       ESIUControlInterfaceNodeRecord::BindingSection::InTechCLLSection::MaximumChargeControllerCount );
        static_assert( SystemConstraints::MaximumShoreChargingInletsPerElectricalSystem >=
                       ESIUControlInterfaceNodeRecord::BindingSection::InTechCLLSection::MaximumChargeControllerCount );
        // The Node Record implements Battery Stacks per Group as an IsFitted option, not an array, so we can't compare counts directly.
        // But we can assert both that the Maximum is 1, and that the Node Record still specifies it as IsFitted.
        static_assert( CorvusESS::SystemConstraints::MaximumBatteryStacksPerGroup == 1 );
        static_assert( std::is_same_v<decltype( ESIUControlInterfaceNodeRecord::BindingSection::CorvusESSSection::BatterySystemControllersSection::BatteryStackIsFitted ),
                       bool> );
        // Because we can only have 1 per Battery System Controller, the maximum count is the same as the count of BSCs.
        static_assert( CorvusESS::SystemConstraints::MaximumBatteryStacks >=
                       ESIUControlInterfaceNodeRecord::BindingSection::CorvusESSSection::MaximumBatterySystemControllersCount );

        bool nodeRecordIsValid = _nodeRecord.IsValid();
        if ( !nodeRecordIsValid )
        {
            _nodeRecordStatus = { ErrorNo::ErrorInvalid, _nodeRecord.pInvalidContentDescription };
        }
        else
        {
            {
                const auto group = _nodeRecord.Context.Local.Group;

                if ( group == AVX3Types::Group::Vessel )
                {
                    PerformNodeRecordContentCheck( nodeRecordIsValid,
                                                   ( _nodeRecord.Binding.AVX3.RemoteControllerCount > 0 ),
                                                   "Unsupported: Vessel Group ESIUs must be bound to a Remote Controller" );

                    PerformNodeRecordContentCheck( nodeRecordIsValid,
                                                   ( _nodeRecord.Binding.AVX3.PropulsionLineCount == 1 ) ||
                                                   ( _nodeRecord.Binding.AVX3.PropulsionLineCount == 2 ),
                                                   "Unsupported: Only 1 or 2 propulsion-lines supported" );
                }
                else if ( group == AVX3Types::Group::PropulsionLine )
                {
                    PerformNodeRecordContentCheck( nodeRecordIsValid,
                                                   ( _nodeRecord.Binding.AVX3.RemoteControllerCount == 0 ),
                                                   "Unsupported: PropulsionLine Group ESIUs cannot be bound to a Remote Controller" );

                    PerformNodeRecordContentCheck( nodeRecordIsValid,
                                                   ( _nodeRecord.Binding.AVX3.PropulsionLineCount == 1 ),
                                                   "Unsupported: PropulsionLine Group ESIUs must be bound to 1 Propulsion-Line" );
                }
                else
                {
                    PerformNodeRecordContentCheck( nodeRecordIsValid,
                                                   false,
                                                   "Unsupported: Group must be Vessel or PropulsionLine" );
                }
            }

            PerformNodeRecordContentCheck( nodeRecordIsValid,
                                           ( _nodeRecord.Binding.AVX3.PropulsionLineCount == 1 ) ||
                                           ( _nodeRecord.Binding.AVX3.PropulsionLineCount == 2 ) ||
                                           ( _nodeRecord.Binding.AVX3.PropulsionLineCount == 4 ),
                                           "Unsupported: Only 1, 2, or 4 propulsion-lines supported" );

            {
                // This check must exist to prevent a bad NR from causing a boot-loop.
                // The default Parameters must also be checked against this so that failing here goes to a valid state.
                const auto& j1939Gateway = _nodeRecord.Parameters.J1939Interface.Gateway;

                PerformNodeRecordContentCheck( nodeRecordIsValid,
                                               IsUsableAddress( j1939Gateway.PreferredAddress ),
                                               "AddressClaimSTM: Invalid Preferred Address" );
            }
            auto electricalSystemScope = HJTypes::ElectricalSystemScope::Unknown;
            auto essScope = HJTypes::ElectricalSystemScope::Unknown;
            const auto controlStrategy = _nodeRecord.Configuration.ElectricalControlSystem.Control.Strategy;

            if ( const auto ecsType = _nodeRecord.Configuration.ElectricalControlSystem.Interface.Type;
                 ecsType == HJTypes::ElectricalSystemInterfaceType::XCPFlagBased )
            {
                electricalSystemScope = _nodeRecord.Binding.XCPElectricalSystem.Context.Scope;
                PerformNodeRecordContentCheck( nodeRecordIsValid, _nodeRecord.Binding.XCPElectricalSystemIsFitted,
                                               "Invalid: No XCP Binding with XCP (Flag Based) Electrical System Interface Type" );
                if ( _nodeRecord.Binding.XCPElectricalSystemIsFitted )
                {
                    for ( uint32_t i = 0; i < _nodeRecord.Binding.XCPElectricalSystem.ElectricPropulsionLineCount; i++ )
                    {

                        PerformNodeRecordContentCheck( nodeRecordIsValid,
                                                       !_nodeRecord.Binding.XCPElectricalSystem.ElectricPropulsionLine[i].GearboxInterlockIsFitted,
                                                       "Unsupported: Electric Machine Gearbox Interlock with XCP Flag Based" );
                    }
                }

                PerformNodeRecordContentCheck( nodeRecordIsValid,
                                               !_nodeRecord.Configuration.EHDUInterfaceIsFitted,
                                               "Unsupported: EHDU Interface is not supported with XCP (Flag Based) Electrical System Interface Type" );

                PerformNodeRecordContentCheck( nodeRecordIsValid,
                                               controlStrategy == AVX3Types::ElectricalSystemControlStrategy::ElectricMachineOnly,
                                               "Unsupported: XCP only supports ElectricMachineOnly control strategy" );
            }
            else if ( ecsType == HJTypes::ElectricalSystemInterfaceType::XCP )
            {
                electricalSystemScope = _nodeRecord.Binding.XCPElectricalSystem.Context.Scope;
                PerformNodeRecordContentCheck( nodeRecordIsValid, _nodeRecord.Binding.XCPElectricalSystemIsFitted,
                                               "Invalid: No XCP Binding with XCP Electrical System Interface Type" );

                PerformNodeRecordContentCheck( nodeRecordIsValid,
                                               !_nodeRecord.Configuration.EHDUInterfaceIsFitted,
                                               "Unsupported: EHDU Interface is not supported with XCP Electrical System Interface Type" );

                PerformNodeRecordContentCheck( nodeRecordIsValid,
                                               controlStrategy == AVX3Types::ElectricalSystemControlStrategy::ElectricMachineOnly,
                                               "Unsupported: XCP only supports ElectricMachineOnly control strategy" );
            }
            else if ( ecsType == HJTypes::ElectricalSystemInterfaceType::DanfossEditronControlSystem )
            {
                electricalSystemScope = _nodeRecord.Binding.DanfossECS.Context.Scope;
                PerformNodeRecordContentCheck( nodeRecordIsValid,
                                               _nodeRecord.Binding.DanfossECSIsFitted,
                                               "Invalid: No Danfoss ECS Binding with Danfoss Electrical System Interface Type" );

                PerformNodeRecordContentCheck( nodeRecordIsValid,
                                               IsInRange( _nodeRecord.Parameters.ElectricalControlSystem.ECSModbusTCPConfiguration.TargetCycleTime ),
                                               "Invalid: Must set ECS Modbus TCP Target Cycle Time with Danfoss Electrical System Interface Type" );

                PerformNodeRecordContentCheck( nodeRecordIsValid,
                                               IsInRange( _nodeRecord.Parameters.ElectricalControlSystem.ECSModbusTCPConfiguration.MaximumRequestGap ),
                                               "Invalid: Must set ECS Modbus TCP Maximum Request Gap with Danfoss Electrical System Interface Type" );

                if ( controlStrategy != AVX3Types::ElectricalSystemControlStrategy::ElectricMachineOnly &&
                     _nodeRecord.Binding.DanfossECSIsFitted )
                {
                    PerformNodeRecordContentCheck( nodeRecordIsValid,
                                                   _nodeRecord.Binding.DanfossECS.V1DCDCConverterIsFitted ||
                                                   _nodeRecord.Binding.DanfossECS.V2DCDCConverterIsFitted,
                                                   "Invalid: Danfoss ECS Binding must have either V1 or V2 DCDCConverter" );

                    PerformNodeRecordContentCheck( nodeRecordIsValid,
                                                   _nodeRecord.Binding.DanfossECS.V1InverterIsFitted ||
                                                   _nodeRecord.Binding.DanfossECS.V2InverterIsFitted,
                                                   "Invalid: Danfoss ECS Binding must have either V1 or V2 InverterLayout" );

                    PerformNodeRecordContentCheck( nodeRecordIsValid,
                                                   _nodeRecord.Binding.DanfossECS.V1BatteryStringGroupIsFitted ||
                                                   _nodeRecord.Binding.DanfossECS.V2BatteryStringGroupIsFitted,
                                                   "Invalid: Danfoss ECS Binding must have either V1 or V2 BatteryStringGroup" );
                }

                if ( controlStrategy == AVX3Types::ElectricalSystemControlStrategy::SeriesHybrid )
                {
                    static_assert( DanfossECS::SystemConstraints::MaximumEditronControlSystems == 1 );
                    PerformNodeRecordContentCheck( nodeRecordIsValid,
                                                   _nodeRecord.Binding.DanfossECS.EditronControlSystemCount == 1,
                                                   "Invalid: Danfoss ECS Binding is missing" );

                    if ( _nodeRecord.Binding.DanfossECS.EditronControlSystemCount > 0 )
                    {
                        const auto& ecsBinding = _nodeRecord.Binding.DanfossECS.EditronControlSystem[0].Binding;

                        // LiveCounter register is required for determining ECS Online/Offline status.
                        PerformNodeRecordContentCheck( nodeRecordIsValid,
                                                       IsInRange( ecsBinding.LiveCounter ),
                                                       "Invalid: Danfoss ECS Binding missing required LiveCounter register" );
                    }

                    PerformNodeRecordContentCheck( nodeRecordIsValid,
                                                   _nodeRecord.Binding.DanfossECS.SystemControlIsFitted,
                                                   "Invalid: Danfoss ECS Binding must have a SystemController fitted for Series Hybrid" );

                    if ( _nodeRecord.Binding.DanfossECS.SystemControlIsFitted )
                    {
                        const auto& systemControlBinding = _nodeRecord.Binding.DanfossECS.SystemControl.Binding.SystemControl;
                        PerformNodeRecordContentCheck( nodeRecordIsValid,
                                                       IsInRange( systemControlBinding.CurrentVesselMode ) &&
                                                       IsInRange( systemControlBinding.VesselModeFeedback ) &&
                                                       IsInRange( systemControlBinding.SeriesModeCommand ) &&
                                                       IsInRange( systemControlBinding.ModeReset ) &&
                                                       IsInRange( systemControlBinding.ModeResetFeedback ) &&
                                                       IsInRange( systemControlBinding.VesselStatusWord1 ) &&
                                                       IsInRange( systemControlBinding.VesselModeChangeNotCompleted ),
                                                       "Invalid: Danfoss ECS Binding missing required registers for Series mode control" );
                    }

                    PerformNodeRecordContentCheck( nodeRecordIsValid,
                                                   _nodeRecord.Binding.DanfossECS.DCLinkIsFitted,
                                                   "Invalid: Danfoss ECS Binding must have a DCLinkMonitor fitted for Series Hybrid" );

                    if ( _nodeRecord.Binding.DanfossECS.DCLinkIsFitted )
                    {
                        const auto& dcLinkBinding = _nodeRecord.Binding.DanfossECS.DCLink.Binding.DCLink;
                        PerformNodeRecordContentCheck( nodeRecordIsValid,
                                                       IsInRange( dcLinkBinding.Status ),
                                                       "Invalid: Danfoss ECS Binding missing DC-Link Status register" );
                    }

                    // PENDING: Sanity checks on Genset power curves
                }

                // We are expecting in this version of the SW for all House Loads to have the same number of inverters
                if ( _nodeRecord.Binding.DanfossECSIsFitted )
                {
                    const auto& danfossBinding = _nodeRecord.Binding.DanfossECS;
                    if ( danfossBinding.ACHouseLoadCount > 1 )
                    {
                        const auto houseLoadInverterCount = danfossBinding.ACHouseLoad[0].InverterCount;
                        for ( uint32_t i = 1; i < danfossBinding.ACHouseLoadCount; i++ )
                        {
                            PerformNodeRecordContentCheck( nodeRecordIsValid,
                                                           danfossBinding.ACHouseLoad[i].InverterCount == houseLoadInverterCount,
                                                           "Invalid: Danfoss ECS Binding All AC House Loads must have the same number of inverters" );
                        }
                    }
                }

            }
            else if ( ecsType == HJTypes::ElectricalSystemInterfaceType::HJECS )
            {
                PerformNodeRecordContentCheck( nodeRecordIsValid,
                                               controlStrategy == AVX3Types::ElectricalSystemControlStrategy::ElectricMachineOnly,
                                               "Unsupported: HJ ECS only supports ElectricMachineOnly control strategy" );
            }
            else
            {
                PerformNodeRecordContentCheck( nodeRecordIsValid,
                                               ecsType == HJTypes::ElectricalSystemInterfaceType::NotFitted,
                                               "Unsupported: Electrical System Interface Type" );
            }

            if ( const auto essType = _nodeRecord.Configuration.EnergyStorageSystem.Interface.Type;
                 essType == HJTypes::EnergyStorageSystemInterfaceType::Corvus )
            {

                PerformNodeRecordContentCheck( nodeRecordIsValid,
                                               IsInRange( _nodeRecord.Parameters.ElectricalControlSystem.BSCModbusTCPConfiguration.TargetCycleTime ),
                                               "Invalid: Must set BSC Modbus TCP Target Cycle Time with Corvus ESS Interface Type" );

                PerformNodeRecordContentCheck( nodeRecordIsValid,
                                               IsInRange( _nodeRecord.Parameters.ElectricalControlSystem.BSCModbusTCPConfiguration.MaximumRequestGap ),
                                               "Invalid: Must set BSC Modbus TCP Maximum Request Gap with Danfoss Electrical System Interface Type" );

                essScope = _nodeRecord.Binding.CorvusESS.Context.Scope;
                if ( _nodeRecord.Binding.CorvusESSIsFitted )
                {
                    PerformNodeRecordContentCheck( nodeRecordIsValid,
                        ( _nodeRecord.Binding.CorvusESS.Context.ModbusInterfaceVersion == CorvusESSTypes::ModbusInterfaceVersion::Gen1 ) ||
                        ( _nodeRecord.Binding.CorvusESS.Context.ModbusInterfaceVersion == CorvusESSTypes::ModbusInterfaceVersion::Gen4 ),
                        "Invalid: Exactly one of Gen1 or Gen4 Corvus BSC must be specified" );

                    PerformNodeRecordContentCheck( nodeRecordIsValid,
                        CorvusESSModelManager::ParametersAreSupported( _nodeRecord.Binding.CorvusESS,
                                                                       _nodeRecord.Parameters.ElectricalControlSystem.BSCModbusTCPSocketSequence ) );

                    PerformNodeRecordContentCheck( nodeRecordIsValid,
                                                   _nodeRecord.Binding.CorvusESS.BatteryStringConfiguration.Capacity.IsInRange(),
                                                   "Invalid: Battery String Capacity must be specified" );

                    // PENDING: We could do a runtime check that all BatteryStack bindings are unique (therefore no String Groups are spread over multiple Stacks),
                    // however that's a reasonably involved check for an edge case we don't intend to encounter any time soon, and have other ways to prevent.
                }
                else
                {
                    PerformNodeRecordContentCheck( nodeRecordIsValid, false,
                                                   "Invalid: No Corvus ESS Binding with Corvus Energy Storage System Interface Type" );
                }

                // Check that the grouping of strings is "well formed".
                // That means that all string groups have the same, nominal, count of strings, except for the last
                // group, which is unconstrained.
                const auto& strings = _nodeRecord.Binding.CorvusESS.BatteryStrings;
                const uint32_t stringCount = _nodeRecord.Binding.CorvusESS.BatteryStringsCount;
                // First, determine the string count in the first group, and the ID of the last group, by counting over all Strings:
                uint32_t stringCountInFirstGroup = 0;
                HJTypes::StringGroupID lastStringGroup = HJTypes::StringGroupID::Minimum;
                {
                    for ( uint32_t i = 0; i < stringCount; i++ )
                    {
                        const auto stringGroup = strings[i].Binding.BatteryString.StringGroup;
                        // We expect all
                        if ( stringGroup == HJTypes::StringGroupID::Minimum )
                        {
                            stringCountInFirstGroup++;
                        }
                        lastStringGroup = HamJet::RTE::Math::Max( stringGroup, lastStringGroup );
                    }
                }
                // Secondly, check each String Group except the last one, which is unconstrained, has the same number of strings as the first
                {
                    HJTypes::StringGroupID currentStringGroup = strings[0].Binding.BatteryString.StringGroup;
                    uint32_t stringCountInCurrentGroup = 0;
                    for ( uint32_t i = 0; i < stringCount; i++ )
                    {
                        if ( const auto newStringGroup = strings[i].Binding.BatteryString.StringGroup;
                             newStringGroup != currentStringGroup )
                        {
                            if ( currentStringGroup != lastStringGroup )
                            {
                                PerformNodeRecordContentCheck( nodeRecordIsValid,
                                                               ( stringCountInCurrentGroup == stringCountInFirstGroup ),
                                                               "Unsupported: All String Groups, except for the last, must have the same number of Strings per Group" );
                            }

                            currentStringGroup = newStringGroup;
                            stringCountInCurrentGroup = 0;
                        }
                        stringCountInCurrentGroup++;
                    }
                }
            }
            else if ( essType == HJTypes::EnergyStorageSystemInterfaceType::XCP )
            {
                essScope = _nodeRecord.Binding.XCPElectricalSystem.Context.Scope;
                PerformNodeRecordContentCheck( nodeRecordIsValid, _nodeRecord.Binding.XCPElectricalSystemIsFitted,
                                               "Invalid: No XCP Binding with XCP Energy Storage System Interface Type" );
            }
            else
            {
                PerformNodeRecordContentCheck( nodeRecordIsValid,
                                               essType == HJTypes::EnergyStorageSystemInterfaceType::NotFitted,
                                               "Unsupported: Energy Storage System Interface Type" );
            }

            // The Scope of the Electrical System and the Energy Storage System must match, or be Unknown
            PerformNodeRecordContentCheck( nodeRecordIsValid,
                                           ( electricalSystemScope == HJTypes::ElectricalSystemScope::Unknown ) ||
                                           ( essScope == HJTypes::ElectricalSystemScope::Unknown ) ||
                                           ( electricalSystemScope == essScope ),
                                           "Invalid: Mismatched Electrical System and Energy Storage System Scopes" );

            {
                // PENDING - IsValid for struct currently just checks that all the fields are valid, which doesn't do what we want
                //           for IP addresses
                const bool peerIPIsValid = _nodeRecord.Parameters.ElectricalControlSystem.RedundantPeer.IPAddress != HJTypes::IPv4Address::Invalid;
                const bool peerPortIsInRange = IsInRange( _nodeRecord.Parameters.ElectricalControlSystem.RedundantPeer.NegotiationUDPPort );

                PerformNodeRecordContentCheck( nodeRecordIsValid,
                                               peerIPIsValid == peerPortIsInRange,
                                               "Invalid: Must specify both Redundant Peer IP Address and UDP Port, or neither" );
            }

            // PENDING: The ESIU only supports binding a single Electrical System and Energy Storage System. It cannot implement, nor does it require,
            // checking for homogeneous Properties to satisfy the implementation of the Electrical/Energy Storage System based Cyclers, like the VCUControl does.

            // PENDING - Implement more checks
        }

        return nodeRecordIsValid;
    }

    HJTypes::Key32 ESIUControlInterface::NodeRecordVesselKey()
    {
        if ( NodeRecordExists() )
        {
            return _nodeRecord.Vessel.Identity.VesselKey;
        }
        return HJTypes::Key32::None;
    }

    bool ESIUControlInterface::SystemConstraintsExceededImplementation()
    {
        return
        {
            FollowerNode::SystemConstraintsExceededImplementation() ||
            ( DanfossECSModelManager::Exists() && DanfossECSModelManager::Instance().FailedToAcquire() ) ||
            ( HJECSModelManager::Exists() && HJECSModelManager::Instance().FailedToAcquire() ) ||
            ( CorvusESSModelManager::Exists() && CorvusESSModelManager::Instance().FailedToAcquire() ) ||
            ( XCPElectricalSystemModelManager::Exists() && XCPElectricalSystemModelManager::Instance().FailedToAcquire() ) ||
            ( InTechCCLModelManager::Exists() && InTechCCLModelManager::Instance().FailedToAcquire() )
        };
    }

    void ESIUControlInterface::HandleNewNodeRecord()
    {
        // -----------------------------------------------------------------------------
        // Initialise Parameters
        ESIUControlInterfaceParameters::Init();

        auto* pmembership = MembershipManager::GetVesselOrPropulsionLineMembership();
        _DEBUG_ASSERT_( pmembership != nullptr );
        if ( pmembership != nullptr )
        {
            if ( NodeRecordExists() )
            {
                pmembership->SetBoundGroup( Context().Local.Group );
            }
            else
            {
                pmembership->SetBoundGroup( AVX3Types::Group::None );
            }
        }

        // -----------------------------------------------------------------------------
        // Set up the correct error checkers and enable either the CAN port
        // or the Internet stack
        bool enableInternet = false;
        bool enableNMEACANA = false;
        bool enableNMEACANB = false;
        bool useDanfossErrorCheckers = false;
        bool useCorvusErrorCheckers = false;
        bool useInTechCCLErrorCheckers = false;
        bool useHJECSErrorCheckers = false;
        bool useXCPErrorCheckers = false;

        switch ( ESIUControlInterfaceParameters::ElectricalSystemInterfaceType() )
        {
        case HamJet::Types::HJTypes::ElectricalSystemInterfaceType::DanfossEditronControlSystem:
            enableInternet = true;
            useDanfossErrorCheckers = true;
            break;
        case HamJet::Types::HJTypes::ElectricalSystemInterfaceType::HJECS:
            enableInternet = true;
            useHJECSErrorCheckers = true;
            break;
        case HamJet::Types::HJTypes::ElectricalSystemInterfaceType::XCP:
        case HamJet::Types::HJTypes::ElectricalSystemInterfaceType::XCPFlagBased:
            enableNMEACANA = true;
            useXCPErrorCheckers = true;
            break;
        default:
            // No error controller
            break;
        }

        switch ( ESIUControlInterfaceParameters::EnergyStorageSystemInterfaceType() )
        {
        case HamJet::Types::HJTypes::EnergyStorageSystemInterfaceType::Corvus:
            useCorvusErrorCheckers = true;
            break;
        default:
            break;
        }

        if ( _nodeRecord.Configuration.EHDUInterfaceIsFitted )
        {
            _DEBUG_ASSERT_( !enableNMEACANA );
            enableNMEACANA = true;
        }

        if ( _nodeRecord.Binding.InTechCLL.ChargeControllerCount > 0 )
        {
            enableNMEACANB = true;
            useInTechCCLErrorCheckers = true;
        }

        // Enable NMEA A and B CAN Power if necessary
        HAL::WritePin( HWMap::OutputPin::OutputNMEA_PWR_EN_A, enableNMEACANA, true );
        HAL::WritePin( HWMap::OutputPin::OutputNMEA_PWR_EN_B, enableNMEACANB, true );

        if ( enableInternet )
        {
            InternetStack::Enable();
            Pacemaker::OverrideMuxStateDetermination( &EthernetMuxManager::MuxState );
        }
        else
        {
            InternetStack::Disable();
            Pacemaker::OverrideMuxStateDetermination( nullptr );
        }

        // ESIUs _always_ send errors - even if they're not actively controlling the electrical system
        auto shouldSend = Function<bool>( []() { return true; } );
        const auto makeFaultCache = []() {
            return ElectricalSystemFaultCache( HamJet::SystemAccess::AVX3::NodeTracker::Nodes() );
        };
        static ElectricalSystemErrorControllerData errorControllerData{};
        ErrorController::Init( ErrorController::DataVector( errorControllerData ) );

        // -----------------------------------------------------------------------------
        // Set up CAN Termination
        // Just blindly do what the parameter says - if this is an Internet based interface
        // it doesn't really matter what the CAN termination is set to.
        // Set up CAN Termination
        HAL::WritePin( HWMap::OutputPin::OutputTERM_EN_A, HJTypes::Discrete::On == ESIUControlInterfaceParameters::CAN1Termination(), true );
        HAL::WritePin( HWMap::OutputPin::OutputTERM_EN_B, HJTypes::Discrete::On == ESIUControlInterfaceParameters::CAN2Termination(), true );

        // -----------------------------------------------------------------------------
        // Reconfigure the external network
        auto externalNetwork = NetworkStack::NetworkReference( NetworkPortID::ExternalNetwork0 );
        if ( externalNetwork != NoNetwork )
        {
            auto* pport = NetworkService::Port( externalNetwork );
            _DEBUG_ASSERT_( pport != nullptr );
            if ( pport != nullptr )
            {
                pport->StopAddressClaim();

                auto* pname = NetworkStack::NameData( externalNetwork );
                if ( pname != nullptr )
                {
                    pname->FunctionInstance = ESIUControlInterfaceParameters::XCIInstance();
                    pname->Mode = ESIUControlInterfaceParameters::AddressClaimMode();
                }
                if ( pport->SetLocalAddressRange( ESIUControlInterfaceParameters::LowestAddress(), ESIUControlInterfaceParameters::HighestAddress() ) &&
                     pport->SetLocalAddress( ESIUControlInterfaceParameters::PreferredAddress() ) )
                {
                    // Claim our base XCI Address...
                    pport->StartAddressClaim();
                }
            }

        }
        // else the External Network is not yet established - this is the initial load
        // of the Node Record, not a re-binding. No action needed, the initial construction
        // of the Network Stack will set things up correctly based on the parameters

        // -----------------------------------------------------------------------------
        // Configure the error controller
        errorControllerData.Configure( useCorvusErrorCheckers, useDanfossErrorCheckers, useHJECSErrorCheckers, useInTechCCLErrorCheckers, useXCPErrorCheckers );

    }


    ESIUControlInterfaceNodeRecord::BindingSection& ESIUControlInterface::Binding()
    {
        _TRACE_ASSERT_( NodeRecordExists() );
        return *GetBinding<ESIUControlInterfaceNodeRecord, ESIUControlInterfaceNodeRecord::BindingSection>();
    }

    ESIUControlInterfaceNodeRecord::ConfigurationSection& ESIUControlInterface::Configuration()
    {
        _TRACE_ASSERT_( NodeRecordExists() );
        return *GetConfiguration<ESIUControlInterfaceNodeRecord, ESIUControlInterfaceNodeRecord::ConfigurationSection>();
    }

    ESIUControlInterfaceNodeRecord::ParametersSection& ESIUControlInterface::Parameters()
    {
        _TRACE_ASSERT_( NodeRecordExists() );
        return *GetParameters<ESIUControlInterfaceNodeRecord, ESIUControlInterfaceNodeRecord::ParametersSection>();
    }

    ESIUControlInterfaceNodeRecord::ContextSection& ESIUControlInterface::Context()
    {
        _TRACE_ASSERT_( NodeRecordExists() );
        return *GetContext<ESIUControlInterfaceNodeRecord, ESIUControlInterfaceNodeRecord::ContextSection>();
    }
}
// namespace AVX3

// PENDING - Find a nicer way of doing this (e.g. pass NodeIdentity a functor that will return the node number)
HamJet::Types::HJTypes::NodeNumber HamJet::Characteristics::Identity::NodeIdentity::ReadNodeNumber()
{
    // ESIUControlInterface node is always 2
    return HamJet::Types::HJTypes::NodeNumber( 2 );
}
