/// Remote-Controller-specific error controlling.
///

// Includes
#include "RemoteErrorControllerData.h"
#include "SystemModelManager.h"
#include "Cyclers.h"
#include "VesselPowerDirector.h"

#include "HamRTime/Utilities/LeakyBucket.h"

using namespace AVX3;
using namespace HamJet::SystemAccess::AVX3;
using namespace HamJet::Models::System;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::RTE::Collections;
using namespace HamJet::RTE::Utilities;
using namespace HamJet::Types;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Data::Utilities;

// Not sure why CrossWorks requires template<> here, but it keeps it happy...
template<>
const RemoteErrorControllerData::ErrorMap RemoteErrorControllerData::_Data[]
{
    {
        RemoteErrorID::SourceRedundancy,
        []( const RemoteFaultCache& remoteFaults )->ErrorData
        {
            // Source-less and single-network nodes don't have source redundancy faults.
            // We also don't care about Nodes that aren't part of the Remote System.
            constexpr Flags acuFault( ACUControlFaultFlagID::SourceRedundancy );
            // CCUControl Nodes raise this in the Combined Propulsion-Line Error Controller (same as PCU Nodes )
            constexpr Flags sduAPIFault( SDUAPIFaultFlagID::SourceRedundancy );
            constexpr Flags sduDisplayFault( SDUDisplayFaultFlagID::SourceRedundancy );
            constexpr Flags vcuFault( VCUControlFaultFlagID::SourceRedundancy );
            constexpr Flags xciuFault( XCIUControlInterfaceFaultFlagID::SourceRedundancy );
            constexpr Flags xiuFault( XIUExternalInterfaceFaultFlagID::SourceRedundancy );
            constexpr Flags vdriuFault( VDRIUExternalInterfaceFaultFlagID::SourceRedundancy );
            return
            {
                remoteFaults.IsPresent( acuFault ) ||
                remoteFaults.IsPresent( sduAPIFault ) ||
                remoteFaults.IsPresent( sduDisplayFault ) ||
                remoteFaults.IsPresent( vcuFault ) ||
                remoteFaults.IsPresent( xciuFault ) ||
                remoteFaults.IsPresent( xiuFault ) ||
                remoteFaults.IsPresent( vdriuFault )
            };
        }
    },
    {
        RemoteErrorID::Power,
        []( const RemoteFaultCache& remoteFaults )->ErrorData
        {
            static ControlStationCycler cycler( true );
            const GlobalControlStationIndex index = cycler.ControlStationIndex();
            if ( index == GlobalControlStationIndexNone )
            {
                constexpr Flags hrjuFaults(
                {
                    xJUConsoleFaultFlagID::PowerInput48V,
                    xJUConsoleFaultFlagID::PowerInternal5V,
                    xJUConsoleFaultFlagID::PowerInternal3V3
                } );
                constexpr Flags acuBusGuardianFaults(
                {
                    ACUBusGuardianFaultFlagID::PowerInput48V,
                    ACUBusGuardianFaultFlagID::PowerInternal5V,
                    ACUBusGuardianFaultFlagID::PowerInternal3V3
                } );
                constexpr Flags acuControlFaults(
                {
                    ACUControlFaultFlagID::PowerInput48V,
                    ACUControlFaultFlagID::PowerInternal5V,
                    ACUControlFaultFlagID::PowerInternal3V3
                } );
                constexpr Flags ntuFaults(
                {
                    NTUMonitorFaultFlagID::PowerInput48V,
                    NTUMonitorFaultFlagID::PowerInputCrossBus48V,
                    NTUMonitorFaultFlagID::PowerInternal5V,
                    NTUMonitorFaultFlagID::PowerInternal3V3,
                    NTUMonitorFaultFlagID::PowerOutputCrossBus48V
                } );
                constexpr Flags vcuControlFaults(
                {
                    VCUControlFaultFlagID::PowerInput48V,
                    VCUControlFaultFlagID::PowerInternal5V,
                    VCUControlFaultFlagID::PowerInternalSystemRingBus5V,
                    VCUControlFaultFlagID::PowerInternal3V3,
                    VCUControlFaultFlagID::PowerOutputSystemRingBus48V,
                    VCUControlFaultFlagID::PowerOutputExtensionBus48V
                } );
                constexpr Flags vcuGateKeeperFaults(
                {
                    VCUGateKeeperFaultFlagID::PowerInput48V,
                    VCUGateKeeperFaultFlagID::PowerInternal5V,
                    VCUGateKeeperFaultFlagID::PowerInternal3V3
                } );
                constexpr Flags vdriuBusGuardianFaults(
                {
                    VDRIUBusGuardianFaultFlagID::PowerInput48V,
                    VDRIUBusGuardianFaultFlagID::PowerInternal5V,
                    VDRIUBusGuardianFaultFlagID::PowerInternal3V3
                } );
                constexpr Flags vdriuExternalInterfaceFaults(
                {
                    VDRIUExternalInterfaceFaultFlagID::PowerInternal5V,
                    VDRIUExternalInterfaceFaultFlagID::PowerInternal3V3
                } );
                constexpr Flags xiuBusGuardianFaults(
                {
                    XIUBusGuardianFaultFlagID::PowerInput48V,
                    XIUBusGuardianFaultFlagID::PowerInternal5V,
                    XIUBusGuardianFaultFlagID::PowerInternal5VX,
                    XIUBusGuardianFaultFlagID::PowerInternal3V3
                } );
                constexpr Flags xiuExternalInterfaceFaults(
                {
                    XIUExternalInterfaceFaultFlagID::PowerInternal5VX,
                    XIUExternalInterfaceFaultFlagID::PowerInternal5VA,
                    XIUExternalInterfaceFaultFlagID::PowerInternal5VB,
                    XIUExternalInterfaceFaultFlagID::PowerInternal3V3
                } );
                constexpr Flags ffcuConsoleFaults(
                {
                    FFCUConsoleFaultFlagID::PowerInput48V,
                    FFCUConsoleFaultFlagID::PowerInternal5V,
                    FFCUConsoleFaultFlagID::PowerInternal3V3
                } );

                return cycler.CreateErrorData( remoteFaults.IsPresentOnHRJU( hrjuFaults ) ||
                                               remoteFaults.IsPresent( acuBusGuardianFaults ) ||
                                               remoteFaults.IsPresent( acuControlFaults ) ||
                                               remoteFaults.IsPresent( ntuFaults ) ||
                                               remoteFaults.IsPresent( vcuControlFaults ) ||
                                               remoteFaults.IsPresent( vcuGateKeeperFaults ) ||
                                               remoteFaults.IsPresent( vdriuBusGuardianFaults ) ||
                                               remoteFaults.IsPresent( vdriuExternalInterfaceFaults ) ||
                                               remoteFaults.IsPresent( xiuBusGuardianFaults ) ||
                                               remoteFaults.IsPresent( xiuExternalInterfaceFaults ) ||
                                               remoteFaults.IsPresent( ffcuConsoleFaults ) );
            }
            else
            {
                constexpr Flags ciuFaults(
                {
                    CIUConsoleFaultFlagID::PowerInput48V,
                    CIUConsoleFaultFlagID::PowerInternal5V,
                    CIUConsoleFaultFlagID::PowerInternal5VS,
                    CIUConsoleFaultFlagID::PowerInternal3V3
                } );
                constexpr Flags mbuFaults(
                {
                    MBUConsoleFaultFlagID::PowerInput48V,
                    MBUConsoleFaultFlagID::PowerInternal5V,
                    MBUConsoleFaultFlagID::PowerInternal5VHandle,
                    MBUConsoleFaultFlagID::PowerInternal5VSensor,
                    MBUConsoleFaultFlagID::PowerInternal5VBase,
                    MBUConsoleFaultFlagID::PowerInternal3V3
                } );
                constexpr Flags sduAPIFaults(
                {
                    SDUAPIFaultFlagID::PowerInput48V,
                    SDUAPIFaultFlagID::PowerInternal5V,
                    SDUAPIFaultFlagID::PowerInternal3V3
                } );
                constexpr Flags sduConsoleFaults(
                {
                        SDUConsoleFaultFlagID::PowerInput48V,
                        SDUConsoleFaultFlagID::PowerInternal5V,
                        SDUConsoleFaultFlagID::PowerInternal5VS,
                        SDUConsoleFaultFlagID::PowerInternal3V3
                } );
                constexpr Flags sduDisplayFaults(
                {
                    SDUDisplayFaultFlagID::PowerInput48V,
                    SDUDisplayFaultFlagID::PowerBacklight24V,
                    SDUDisplayFaultFlagID::PowerInternal3V3
                } );
                constexpr Flags hriuFaults(
                {
                    HRIURemoteInterfaceFaultFlagID::PowerInput48V,
                    HRIURemoteInterfaceFaultFlagID::PowerInternal5V,
                    HRIURemoteInterfaceFaultFlagID::PowerInternal3V3
                } );
                constexpr Flags xJUConsoleFaults(
                {
                    xJUConsoleFaultFlagID::PowerInput48V,
                    xJUConsoleFaultFlagID::PowerInternal5V,
                    xJUConsoleFaultFlagID::PowerInternal3V3
                } );
                constexpr Flags ffcuConsoleFaults(
                {
                    FFCUConsoleFaultFlagID::PowerInput48V,
                    FFCUConsoleFaultFlagID::PowerInternal5V,
                    FFCUConsoleFaultFlagID::PowerInternal3V3
                } );
                return cycler.CreateErrorData( remoteFaults.IsPresent( ciuFaults, index ) ||
                                               remoteFaults.IsPresent( mbuFaults, index ) ||
                                               remoteFaults.IsPresent( sduAPIFaults, index ) ||
                                               remoteFaults.IsPresent( sduConsoleFaults, index ) ||
                                               remoteFaults.IsPresent( sduDisplayFaults, index ) ||
                                               remoteFaults.IsPresent( hriuFaults, index ) ||
                                               remoteFaults.IsPresent( xJUConsoleFaults, index ) ||
                                               remoteFaults.IsPresent( ffcuConsoleFaults, index ) );
            }
        }
    },
    {
        RemoteErrorID::DisplayNavigationInput,
        []( const RemoteFaultCache& remoteFaults )->ErrorData
        {
            static ControlStationCycler cycler( false );
            static constexpr Flags faults(
            {
                SDUConsoleFaultFlagID::UpButton,
                SDUConsoleFaultFlagID::SelectButton,
                SDUConsoleFaultFlagID::DownButton,
                SDUConsoleFaultFlagID::SoftButton0,
                SDUConsoleFaultFlagID::SoftButton1,
                SDUConsoleFaultFlagID::SoftButton2,
                SDUConsoleFaultFlagID::SoftButton3,
                SDUConsoleFaultFlagID::SoftButton4
            } );
            return cycler.CreateErrorData( remoteFaults.IsPresent( faults, cycler.ControlStationIndex() ) );
        }
    },
    {
        RemoteErrorID::AlarmAcknowledgeInput,
        []( const RemoteFaultCache& remoteFaults )->ErrorData
        {
            static ControlStationCycler cycler( false );
            static constexpr Flags fault( SDUConsoleFaultFlagID::AlarmAckOrSilenceButton );
            return cycler.CreateErrorData( remoteFaults.IsPresent( fault, cycler.ControlStationIndex() ) );
        }
    },
    {
        RemoteErrorID::ForeignNodes,
        []( const RemoteFaultCache& remoteFaults )->ErrorData
        {
            // Only the VCUControl, NTUMonitor and CCUControl Nodes raise the ForeignNodes error for the Remote Error Controller
            constexpr Flags vcuFault( VCUControlFaultFlagID::UnexpectedUnitSeen );
            constexpr Flags ntuFault( NTUMonitorFaultFlagID::UnexpectedUnitSeen );
            constexpr Flags ccuFault( CCUControlFaultFlagID::UnexpectedUnitSeen );
            return
            {
                remoteFaults.IsPresent( vcuFault ) ||
                remoteFaults.IsPresent( ntuFault ) ||
                remoteFaults.IsPresent( ccuFault )
            };
        }
    },
    {
        RemoteErrorID::PropulsionLineLocation,
        []( const RemoteFaultCache& remoteFaults )->ErrorData
        {
            constexpr Flags fault( PCUPropulsionLineFaultFlagID::PropulsionLineLocation );
            return { remoteFaults.IsPresent( fault ) };
        }
    },
    {
        RemoteErrorID::LeaderRedundancy,
        []( const RemoteFaultCache& remoteFaults )->ErrorData
        {
            constexpr Flags vcuFault( VCUControlFaultFlagID::RemoteControllerPeer );
            constexpr Flags ccuFault( CCUControlFaultFlagID::RemoteControllerPeer );
            return
            {
                remoteFaults.IsPresent( vcuFault ) ||
                remoteFaults.IsPresent( ccuFault )
            };
        }
    },
    {
        RemoteErrorID::MissingNodes,
        []( const RemoteFaultCache& remoteFaults )->ErrorData
        {
            // The Missing Nodes Error is only present if the fault was present at startup and hasn't healed since.
            // "startup" is defined here as the first 35 seconds. This was 20 seconds but has been increased to
            // account for slow starting SDUDisplay nodes.
            static const uint32_t startupTime = 35000;
            static HamJet::RTE::Timing::ExpiryTimer startupTimer( startupTime );
            static bool wasPresentAtStartup = false;
            static bool hasHealedSinceStartup = false;

            bool isActive = false;

            if ( hasHealedSinceStartup )
            {
                // Don't bother checking, we'll never set this error again
            }
            else
            {
                constexpr Flags vcuFault( VCUControlFaultFlagID::ExpectedNodeMissing );
                constexpr Flags ntuFault( NTUMonitorFaultFlagID::ExpectedNodeMissing );
                constexpr Flags ccuFault( CCUControlFaultFlagID::ExpectedNodeMissing );
                isActive = ( remoteFaults.IsPresent( vcuFault ) ||
                             remoteFaults.IsPresent( ntuFault ) ||
                             remoteFaults.IsPresent( ccuFault ) );
            }

            if ( startupTimer.IsExpired() )
            {
                startupTimer.Stop();
                wasPresentAtStartup = isActive;
            }

            if ( wasPresentAtStartup && !isActive )
            {
                hasHealedSinceStartup = true;
            }
            return { ( wasPresentAtStartup && !hasHealedSinceStartup ) };
        }
    },
    {
        RemoteErrorID::NoRemoteControlSetInControl,
        []( const RemoteFaultCache& remoteFaults )->ErrorData
        {
            constexpr Flags vcuFault( VCUControlFaultFlagID::NoRemoteControlSetInControl );
            constexpr Flags ccuFault( CCUControlFaultFlagID::NoRemoteControlSetInControl );
            return { remoteFaults.IsPresent( vcuFault ) ||
                     remoteFaults.IsPresent( ccuFault ) };
        }
    },
    {
        RemoteErrorID::LostPropulsionSystemFunctionality,
        []( const RemoteFaultCache& remoteFaults )->ErrorData
        {
            static PropulsionLineSpecific<InstantlyHealingLeakyBucket> errorTracker( 51, 10 );
            static PropulsionLineCycler cycler;
            auto location = cycler.Location();
            return cycler.CreateErrorData( errorTracker[location].Update( !remoteFaults.PropulsionControllerIsPresent( location ) ) );
        }
    },
    {
        RemoteErrorID::ThrustVectorControl,
        []( const RemoteFaultCache& remoteFaults )->ErrorData
        {
            constexpr Flags vcuFault( VCUControlFaultFlagID::ThrustVectorControl );
            constexpr Flags ccuFault( CCUControlFaultFlagID::ThrustVectorControl );
            return { remoteFaults.IsPresent( vcuFault ) ||
                     remoteFaults.IsPresent( ccuFault ) };
        }
    },
    {
        RemoteErrorID::AdvancedControlsGPSLossOfComms,
        []( const RemoteFaultCache& remoteFaults )->ErrorData
        {
            constexpr Flags fault( ACUControlFaultFlagID::GPSInput );
            return { remoteFaults.IsPresent( fault ) };
        }
    },
    {
        RemoteErrorID::AdvancedControlsGPSPowerFault,
        []( const RemoteFaultCache& remoteFaults )->ErrorData
        {
            constexpr Flags faults(
            {
                ACUControlFaultFlagID::PowerOutputCAN,
                ACUControlFaultFlagID::PowerOutputSerial
            } );
            return { remoteFaults.IsPresent( faults ) };
        }
    },
    {
        RemoteErrorID::AdvancedControlsGPSDegraded,
        []( const RemoteFaultCache& remoteFaults )->ErrorData
        {
            constexpr Flags faults(
            {
                ACUControlFaultFlagID::NoGPS,
                ACUControlFaultFlagID::DegradedGPS
            } );
            return { remoteFaults.IsPresent( faults ) };
        }
    },
    {
        RemoteErrorID::AdvancedControlsDifferentialGPS,
        []( const RemoteFaultCache& remoteFaults )->ErrorData
        {
            constexpr Flags faults(
            {
                ACUControlFaultFlagID::DifferentialGPSInput,
                ACUControlFaultFlagID::NoDifferentialGPS
            } );
            return { remoteFaults.IsPresent( faults ) };
        }
    },
    {
        RemoteErrorID::AdvancedControlsMaximumThrust,
        []( const RemoteFaultCache& remoteFaults )->ErrorData
        {
            constexpr Flags fault( ACUControlFaultFlagID::MaximumThrust );
            return { remoteFaults.IsPresent( fault ) };
        }
    },
    {
        RemoteErrorID::AdvancedControlsMotionSensorFault,
        []( const RemoteFaultCache& remoteFaults )->ErrorData
        {
            constexpr Flags faults(
            {
                ACUControlFaultFlagID::MotionSensorInput,
                ACUControlFaultFlagID::DegradedMotionSensor
            } );
            return { remoteFaults.IsPresent( faults ) };
        }
    },
    {
        RemoteErrorID::DisallowedGPSSoftwareVersion,
        []( const RemoteFaultCache& remoteFaults )->ErrorData
        {
            // Only raise this error if: Advanced Controls Setup has been completed ( error is not relevant until then )
            // and there is no GPSInput fault ( as GPSInput should cause raised Errors that take precedence )
            constexpr Flags fault( ACUControlFaultFlagID::DisallowedGPSSoftwareVersion );
            constexpr Flags superseders(
            {
                ACUControlFaultFlagID::AdvancedControlsSetup,
                ACUControlFaultFlagID::GPSInput
            } );
            return { remoteFaults.IsPresent( fault ) &&
                     !remoteFaults.IsPresent( superseders ) };
        }
    },
    {
        RemoteErrorID::AdvancedControlsMeasurements,
        []( const RemoteFaultCache& remoteFaults )->ErrorData
        {
            constexpr Flags fault( ACUControlFaultFlagID::AdvancedControlsMeasurements );
            return { remoteFaults.IsPresent( fault ) };
        }
    },
    {
        RemoteErrorID::DisplayLost,
        []( const RemoteFaultCache& remoteFaults )->ErrorData
        {
            static ControlStationCycler cycler( false );
            constexpr Flags fault( SDUConsoleFaultFlagID::DisplayLost );
            return cycler.CreateErrorData( remoteFaults.IsPresent( fault, cycler.ControlStationIndex() ) );
        }
    },
    {
        RemoteErrorID::TimeNotSet,
        []( const RemoteFaultCache& remoteFaults )->ErrorData
        {
            static ControlStationCycler cycler( false );
            constexpr Flags fault( SDUDisplayFaultFlagID::TimeNotSet );
            return cycler.CreateErrorData( remoteFaults.IsPresent( fault, cycler.ControlStationIndex() ) );
        }
    },
    {
        RemoteErrorID::RegistrationRequired,
        []( const RemoteFaultCache& remoteFaults )->ErrorData
        {
        // It's an Error if even one of the VCU's or CCU's has the Registration Required Fault
        constexpr Flags vcuFault( VCUControlFaultFlagID::RegistrationRequired );
        constexpr Flags ccuFault( CCUControlFaultFlagID::RegistrationRequired );
        return { remoteFaults.IsPresent( vcuFault ) ||
                 remoteFaults.IsPresent( ccuFault ) };
        }
    },
    {
        RemoteErrorID::VoyageDataRecorderInterfacePower,
        []( const RemoteFaultCache& remoteFaults )->ErrorData
        {
            constexpr Flags fault( VDRIUExternalInterfaceFaultFlagID::PowerOutputSerial );
            return { remoteFaults.IsPresent( fault ) };
        }
    },
    {
        RemoteErrorID::VoyageDataRecorderInterfaceMissing,
        []( const RemoteFaultCache& remoteFaults )->ErrorData
        {
            // Usually "missing" functionality errors go via the System Model, but the VDRIU doesn't have
            // any sources so has no entries in the Layout model, so instead find the VDRIU External Interface
            // in NodeTracker and check that it is Trusted and is present on at least one network and Operational
            // PENDING:(WLF:) Remove SystemModelManager::VoyageDataRecorderInterfaceReference() once we can use the System Model to provide this.
            AVX3Types::DesignReference targetRef = SystemModelManager::Instance().VoyageDataRecorderInterfaceReference();
            return { targetRef != AVX3Types::DesignReference::None &&
                     !remoteFaults.VoyageDataRecorderInterfaceIsPresent() };
        }
    },

    {
        RemoteErrorID::AdvancedControlsPrecluded,
        []( const RemoteFaultCache& remoteFaults )->ErrorData
        {
            constexpr Flags faults(
            {
                ACUControlFaultFlagID::DegradedMotionSensor,
                ACUControlFaultFlagID::GPSInput
                // PENDING: Also SourceFunctionality? This will now block
                // entry into advanced controls, but doesn't trigger a specific alarm
            } );
            return { remoteFaults.IsPresent( faults ) };
        }
    },
    {
        RemoteErrorID::HandHeldRemoteDisconnected,
        []( const RemoteFaultCache& remoteFaults )->ErrorData
        {
            static ControlStationCycler cycler( false );
            constexpr Flags fault( HRIURemoteInterfaceFaultFlagID::InControlRemoteJoystick );
            return cycler.CreateErrorData( remoteFaults.IsPresent( fault, cycler.ControlStationIndex() ) );
        }
    },
    {
        RemoteErrorID::SystemConstraintsExceeded,
        []( const RemoteFaultCache& remoteFaults )->ErrorData
        {
            constexpr Flags acuBusGuardianFault( ACUBusGuardianFaultFlagID::SystemConstraintsExceeded );
            constexpr Flags acuControlFault( ACUControlFaultFlagID::SystemConstraintsExceeded );
            constexpr Flags ccuControlFault( CCUControlFaultFlagID::SystemConstraintsExceeded );
            constexpr Flags ciuConsoleFault( CIUConsoleFaultFlagID::SystemConstraintsExceeded );
            constexpr Flags hriuRemoteInterfaceFault( HRIURemoteInterfaceFaultFlagID::SystemConstraintsExceeded );
            constexpr Flags mbuFault( MBUConsoleFaultFlagID::SystemConstraintsExceeded );
            constexpr Flags ntufault( NTUMonitorFaultFlagID::SystemConstraintsExceeded );
            constexpr Flags sduAPIFault( SDUAPIFaultFlagID::SystemConstraintsExceeded );
            constexpr Flags sduConsoleFault( SDUConsoleFaultFlagID::SystemConstraintsExceeded );
            constexpr Flags sduDisplayFault( SDUDisplayFaultFlagID::SystemConstraintsExceeded );
            constexpr Flags vcuControlFault( VCUControlFaultFlagID::SystemConstraintsExceeded );
            constexpr Flags vcuGateKeeperFault( VCUGateKeeperFaultFlagID::SystemConstraintsExceeded );
            constexpr Flags xciuBusGuardianFault( XCIUBusGuardianFaultFlagID::SystemConstraintsExceeded );
            constexpr Flags xciuControlInterfacefault( XCIUControlInterfaceFaultFlagID::SystemConstraintsExceeded );
            constexpr Flags xiuBusGuardianfault( XIUBusGuardianFaultFlagID::SystemConstraintsExceeded );
            constexpr Flags xiuExternalInterfacefault( XIUExternalInterfaceFaultFlagID::SystemConstraintsExceeded );
            constexpr Flags vdriuBusGuardianFault( VDRIUBusGuardianFaultFlagID::SystemConstraintsExceeded );
            constexpr Flags vdriuExternalInterfacefault( VDRIUExternalInterfaceFaultFlagID::SystemConstraintsExceeded );
            constexpr Flags xJUConsoleFault( xJUConsoleFaultFlagID::SystemConstraintsExceeded );
            constexpr Flags ffcuConsoleFault( FFCUConsoleFaultFlagID::SystemConstraintsExceeded );
            return
            {
                remoteFaults.IsPresent( acuBusGuardianFault ) ||
                remoteFaults.IsPresent( acuControlFault ) ||
                remoteFaults.IsPresent( ccuControlFault) ||
                remoteFaults.IsPresent( ciuConsoleFault ) ||
                remoteFaults.IsPresent( hriuRemoteInterfaceFault ) ||
                remoteFaults.IsPresent( mbuFault ) ||
                remoteFaults.IsPresent( ntufault ) ||
                remoteFaults.IsPresent( sduAPIFault ) ||
                remoteFaults.IsPresent( sduConsoleFault ) ||
                remoteFaults.IsPresent( sduDisplayFault ) ||
                remoteFaults.IsPresent( vcuControlFault ) ||
                remoteFaults.IsPresent( vcuGateKeeperFault ) ||
                remoteFaults.IsPresent( xciuBusGuardianFault ) ||
                remoteFaults.IsPresent( xciuControlInterfacefault ) ||
                remoteFaults.IsPresent( xiuBusGuardianfault ) ||
                remoteFaults.IsPresent( xiuExternalInterfacefault ) ||
                remoteFaults.IsPresent( vdriuBusGuardianFault ) ||
                remoteFaults.IsPresent( vdriuExternalInterfacefault ) ||
                remoteFaults.IsPresent( xJUConsoleFault ) ||
                remoteFaults.IsPresent( ffcuConsoleFault )
            };
        }
    },
    {
        RemoteErrorID::FailsafeDisconnected,
        []( const RemoteFaultCache& remoteFaults )->ErrorData
        {
            // Do not trigger this off the non-InControl Failsafe Disconnected.
            // This has the debatable downside that it will not Alarm in advance of trying to use the HRJU,
            // but has the very important upside that it will always force a re-trigger (that the Operator has to acknowledge)
            // each and every time the HRJU takes control with a disconnected failsafe.
            static ControlStationCycler cycler( false );
            constexpr Flags fault( HRIURemoteInterfaceFaultFlagID::InControlFailsafeDisconnected );
            return cycler.CreateErrorData( remoteFaults.IsPresent( fault, cycler.ControlStationIndex() ) );
        }
    },
    {
        RemoteErrorID::DEPRECATEDEnergyStorageSystemStatusLost,
        []( const RemoteFaultCache& remoteFaults )->ErrorData
        {
            return { };
        }
    },
    {
        RemoteErrorID::NetworkIntegrity,
        []( const RemoteFaultCache& remoteFaults ) -> ErrorData
        {
            // Look for Faults from CIUs + MBUs + SDUConsoles (basically 'Console' Nodes)
            // They are pretty good at detecting these Faults as they only track a small sub-set of the System...
            constexpr Flags ciuFault( CIUConsoleFaultFlagID::NetworkIntegrity );
            constexpr Flags mbuFault( MBUConsoleFaultFlagID::NetworkIntegrity );
            constexpr Flags sduFault( SDUConsoleFaultFlagID::NetworkIntegrity );
            return { remoteFaults.IsPresent( ciuFault ) ||
                     remoteFaults.IsPresent( mbuFault ) ||
                     remoteFaults.IsPresent( sduFault )
                   };
        }
    },
    {
        RemoteErrorID::JETlinkAddressClaimFailure,
        []( const RemoteFaultCache& remoteFaults )->ErrorData
        {
            constexpr Flags xciuControlInterfacefault( XCIUControlInterfaceFaultFlagID::ExternalAddressClaimFailed );
            return
            {
                remoteFaults.IsPresent( xciuControlInterfacefault )
            };
        }
    },
    {
        RemoteErrorID::JETlinkDemandTimeout,
        []( const RemoteFaultCache& remoteFaults )->ErrorData
        {
            // The JETlink Demand Timeout Error has an initial grace period of 30 seconds at start-up (to allow for slow-booting external equipment).
            // See #7794 / #7795 (http://hamctl/trac/ticket/7794 / http://hamctl/trac/ticket/7795)
            static const uint32_t initialGraceTime = 30000;
            static HamJet::RTE::Timing::ExpiryTimer startupTimer( initialGraceTime );

            bool isActive = false;
            if ( startupTimer.IsExpired() )
            {
                constexpr Flags xciuControlInterfacefault( XCIUControlInterfaceFaultFlagID::ExternalDemandTimeout );
                isActive = remoteFaults.IsPresent( xciuControlInterfacefault );
            }
            return { isActive };
        }
    },
    {
        RemoteErrorID::BowThrusterRPMSensorLost,
        []( const RemoteFaultCache& remoteFaults )->ErrorData
        {
            // PENDING: BT: Merge:
             return { false };
        }
    },
    {
        RemoteErrorID::BowThrusterFaultInput,
        []( const RemoteFaultCache& remoteFaults )->ErrorData
        {
            // PENDING: BT: Merge:
             return { false };
        }
    },
    {
        // PENDING: BT: Verify with PO if we need a separate Notification for this error.
        RemoteErrorID::BowThrusterFaultInputSwitch,
        []( const RemoteFaultCache& remoteFaults )->ErrorData
        {
            // PENDING: BT: Merge:
             return { false };
        }
    },
    {
        RemoteErrorID::BowThrusterHydraulicOilLevelLow,
        []( const RemoteFaultCache& remoteFaults )->ErrorData
        {
            // PENDING: BT: Merge:
             return { false };
        }
    },
    {
        RemoteErrorID::BowThrusterHydraulicOilTemperatureHigh,
        []( const RemoteFaultCache& remoteFaults )->ErrorData
        {
            // PENDING: BT: Merge:
             return { false };
        }
    },
    {
        RemoteErrorID::BowThrusterHydraulicOilLevelSensor,
        []( const RemoteFaultCache& remoteFaults )->ErrorData
        {
            // PENDING: BT: Merge:
             return { false };
        }
    },
    {
        RemoteErrorID::BowThrusterHydraulicOilTemperatureSensor,
        []( const RemoteFaultCache& remoteFaults )->ErrorData
        {
            // PENDING: BT: Merge:
             return { false };
        }
    },
    {
        RemoteErrorID::BowThrusterHydraulicOilPressureLow,
        []( const RemoteFaultCache& remoteFaults )->ErrorData
        {
            // PENDING: BT: Merge:
            return { false };
        }
    },
    {
        RemoteErrorID::BowThrusterHydraulicOilPressureHigh,
        []( const RemoteFaultCache& remoteFaults )->ErrorData
        {
            // PENDING: BT: Merge:
             return { false };
        }
    },
    {
        RemoteErrorID::BowThrusterHydraulicOilPressureSensor,
        []( const RemoteFaultCache& remoteFaults )->ErrorData
        {
            // PENDING: BT: Merge:
             return { false };
        }
    },
    {
        RemoteErrorID::ParameterKey,
        []( const RemoteFaultCache& remoteFaults )->ErrorData
        {
            // PENDING: CAP2
            return { false };
        }
    },
    {
        RemoteErrorID::AdvancedControlsControlInput,
        []( const RemoteFaultCache& remoteFaults )->ErrorData
        {
            // This error indicates that the required control input sources needed for
            // the advanced controller to do it's job have become non-functional.
            // PENDING: In the future this may be based on more fine-grained based
            // on considering which control-set is in control. For now, as a mitigation for http://hamctl/trac/ticket/10108
            // we just use the ACU's LostFunctionality fault which will be set if ANY of source in the ACU's
            // system model has become non-functional. This includes any bound three-axis, standard or external control set
            // or any of the Remote Controller sources it uses.
            constexpr Flags faults(
            {
                ACUControlFaultFlagID::SourceFunctionality,
            } );
            return { remoteFaults.IsPresent( faults ) };
        }
    },
    {
        RemoteErrorID::LostElectricalSystemInterfaceRedundancy,
        []( const RemoteFaultCache& remoteFaults )->ErrorData
        {
            static ElectricalSystemCycler cycler;
            return
            {
                remoteFaults.ElectricalSystemInterfaceRedundancyLost( cycler.Scope() ),
                ErrorSubCode{ cycler.Scope() }.Key(),
                cycler.Next()
            };
        }
    },
    {
        RemoteErrorID::LostElectricalSystemInterfaceFunctionality,
        []( const RemoteFaultCache& remoteFaults )->ErrorData
        {
            static ElectricalSystemCycler cycler;
            return
            {
                remoteFaults.ElectricalSystemInterfaceFunctionalityLost( cycler.Scope() ),
                ErrorSubCode{ cycler.Scope() }.Key(),
                cycler.Next()
            };
        }
    },
    {
        RemoteErrorID::LostElectricControlSystemRedundancy,
        []( const RemoteFaultCache& remoteFaults )->ErrorData
        {
            static ElectricalSystemCycler cycler;
            // We don't currently have Redundancy at each interface, but if we did,
            // we would need to handle the Lost Redundancy Faults in the Electrical System Errors,
            // and have it raise a separate Alarm.
            // Only if we lose redundancy by losing functionality on a single interface,
            // do we raise this Remote Error.
            return
            {
                remoteFaults.ElectricalControlSystemCommunicationsRedundancyLost( cycler.Scope() ),
                ErrorSubCode{ cycler.Scope() }.Key(),
                cycler.Next()
            };
        }
    },
    {
        RemoteErrorID::LostElectricControlSystem,

        []( const RemoteFaultCache& remoteFaults )->ErrorData
        {
            static ElectricalSystemCycler cycler;
            return
            {
                remoteFaults.ElectricalControlSystemCommunicationsFunctionalityLost( cycler.Scope() ),
                ErrorSubCode{ cycler.Scope() }.Key(),
                cycler.Next()
            };
        }
    },
    {
        RemoteErrorID::LostBatterySystemControllerRedundancy,
        []( const RemoteFaultCache& remoteFaults )->ErrorData
        {
            static ElectricalSystemCycler cycler;
            // Lost Redundancy Faults are handled in the Electrical System Errors.
            // Only if we lose redundancy by losing functionality on a single interface,
            // do we raise this Remote Error.
            return
            {
                remoteFaults.BatterySystemControllerCommunicationsRedundancyLost( cycler.Scope() ),
                ErrorSubCode{ cycler.Scope() }.Key(),
                cycler.Next()
            };
        }
    },
    {
        RemoteErrorID::LostBatterySystemController,

        []( const RemoteFaultCache& remoteFaults )->ErrorData
        {
            static ElectricalSystemCycler cycler;
            return
            {
                remoteFaults.BatterySystemControllerCommunicationsFunctionalityLost( cycler.Scope() ),
                ErrorSubCode{ cycler.Scope() }.Key(),
                cycler.Next()
            };
        }
    }
    // TooManyErrors is not included in this structure, that is handled by the Error Controller itself.
};
