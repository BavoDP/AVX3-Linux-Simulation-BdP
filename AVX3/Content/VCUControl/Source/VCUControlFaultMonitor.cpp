/// VCUControl specific fault monitor.
///

// Includes
#include "FaultMonitor.h"
#include "VCUControl.h"
#include "VCUControlParameters.h"
#include "VCUControlUnitMonitor.h"
#include "VesselStatusReporter.h"
#include "Generated/HWMap.h"
#include "AVX3MemoryStructures/VCUmainEnvironmentHardwareTable.h"
#include "AVX3Population/VCUmainPopulation.h"
#include "AVX3Calibration/VCUmainCalibration.h"
#include "HJIdentity/NodeIdentity.h"
#include "VCUmainPowerMonitor.h"
#include "RemoteModelManager.h"
#include "LeadershipManager.h"
#include "Transfer.h"
#include "HJThrustModels/VesselModel.h"

#include "AVX3Types/Types.h"
#include "HJHAL/CANDriver.h"
#include "HJHAL/ADCDriver.h"
#include "HJFileSystem/FileSystemManager.h"
#include "HJDataUtilities/Enum.h"

using namespace HamJet::Drivers;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::RTE;
using namespace HamJet::Structures::AVX3MemoryStructures;
using namespace HamJet::Characteristics::Identity;
using namespace HamJet::Characteristics::Population;
using namespace HamJet::Characteristics::Calibration;


namespace AVX3
{
    constexpr auto FaultIDCount = HamJet::Data::Utilities::Enum::Value( AVX3Types::VCUControlFaultFlagID::Number );
    static_assert( FaultIDCount <= FaultMonitor::MaximumFaultCount, "Too many Faults" );
    const uint8_t FaultMonitor::_TotalNumberOfFaults = FaultIDCount;


    bool FaultMonitor::FaultIsCritical( uint_fast8_t flagID )
    {
        switch ( (AVX3Types::VCUControlFaultFlagID)flagID )
        {
            // Infrastructure
            case AVX3Types::VCUControlFaultFlagID::NonVolatileFileSystem:
                return true;
            default:
                return false;
        }
    }

    bool FaultMonitor::CheckFault( uint_fast8_t flagID )
    {
        // NOTE: ALL cases MUST `return` a value - and there is deliberately NO default!
        switch ( (AVX3Types::VCUControlFaultFlagID)flagID )
        {
            // ===== Critical Faults =====

            // Infrastructure
            case AVX3Types::VCUControlFaultFlagID::NonVolatileFileSystem:
            {
                HamJet::DataAccess::FileSystem* pfileSystem = HamJet::DataAccess::FileSystemManager::NVFileSystem();
                _DEBUG_ASSERT_( pfileSystem != nullptr );

                bool fault = ( pfileSystem == nullptr ) ||
                             ( pfileSystem->Status() != ErrorNo::ErrorOK );
                return fault;
            }

            // ===== Non-Critical Faults =====

            // PENDING: NCF: Not providing any hysteresis or 'leaky buckets'

            case AVX3Types::VCUControlFaultFlagID::UnitMaturity:
            {
                if ( ( NodeIdentity::PackageVersion().Stage == VersionStage::ReleaseCandidate ) ||
                     ( NodeIdentity::PackageVersion().Stage == VersionStage::Release ) )
                {
                    return ( NodeIdentity::UnitMaturity() != HJTypes::UnitMaturity::FieldReady );
                }
                else
                {
                    return false;
                }
            }
            case AVX3Types::VCUControlFaultFlagID::PowerInput48V:
            {
                HJTypes::Discrete power48VOK = VCUmainPowerMonitor::Power48VOK();
                return ( ( power48VOK == HJTypes::Discrete::Off ) || ( power48VOK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::VCUControlFaultFlagID::PowerOutputSystemRingBus48V:
            {
                HJTypes::Discrete powerSystemRingBus48VOK = VCUmainPowerMonitor::PowerStationBus48VOK();
                return ( ( powerSystemRingBus48VOK == HJTypes::Discrete::Off ) || ( powerSystemRingBus48VOK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::VCUControlFaultFlagID::PowerOutputExtensionBus48V:
            {
                HJTypes::Discrete powerExtensionBus48VOK = VCUmainPowerMonitor::PowerExtensionBus48VOK();
                return ( ( powerExtensionBus48VOK == HJTypes::Discrete::Off ) || ( powerExtensionBus48VOK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::VCUControlFaultFlagID::PowerInternal5V:
            {
                HJTypes::Discrete power5VOK = VCUmainPowerMonitor::Power5VOK();
                return ( ( power5VOK == HJTypes::Discrete::Off ) || ( power5VOK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::VCUControlFaultFlagID::PowerInternalSystemRingBus5V:
            {
                HJTypes::Discrete powerSystemRingBus5VOK = VCUmainPowerMonitor::PowerStationBus5VOK();
                return ( ( powerSystemRingBus5VOK == HJTypes::Discrete::Off ) || ( powerSystemRingBus5VOK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::VCUControlFaultFlagID::PowerInternal3V3:
            {
                HJTypes::Discrete power3V3OK = VCUmainPowerMonitor::Power3V3OK();
                return ( ( power3V3OK == HJTypes::Discrete::Off ) || ( power3V3OK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::VCUControlFaultFlagID::PowerMonitorCalibration:
            {
                return ( VCUmainPowerMonitor::Status == ErrorNo::ErrorInvalid );
            }
            case AVX3Types::VCUControlFaultFlagID::RemoteControllerPeer:
            {
                return !LeadershipManager::PeerIsOK();
            }
            case AVX3Types::VCUControlFaultFlagID::CANExtensionBus:
            {
                if ( VCUControlUnitMonitor::ExtensionBusIsEmpty() )
                {
                    // Either we don't have anything on the Extension Bus, or we can't tell
                    // (in which case we pretend everything is awesome)
                    return false;
                }
                CANDriver* pcanDriver = HAL::CANPort( HWMap::CANPort::Extension );
                return ( pcanDriver != nullptr ) ? pcanDriver->HasFault() : false;
            }
            case AVX3Types::VCUControlFaultFlagID::CANSystemRingBus:
            {
                CANDriver* pcanDriver = HAL::CANPort( HWMap::CANPort::SystemRing );
                return ( pcanDriver != nullptr ) ? pcanDriver->HasFault() : false;
            }
            case AVX3Types::VCUControlFaultFlagID::VCUGateKeeperLink:
            {
                CANDriver* pcanDriver = HAL::CANPort( HWMap::CANPort::GateMicroLink );
                return ( pcanDriver != nullptr ) ? pcanDriver->HasFault() : true;
            }
            case AVX3Types::VCUControlFaultFlagID::ApplicationEnvironment:
            {
                return ( !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidData( &VCUmainEnvironmentHardwareTable::Get()->Header ) ||
                         !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidFormat( &VCUmainEnvironmentHardwareTable::Get()->Header,
                                                                    VCUmainEnvironmentHardwareTable::FormatMajor ) ||
                         !NodeIdentity::EnvironmentIdentityTableIsValid() );
            }
            case AVX3Types::VCUControlFaultFlagID::LoadedApplication:
            {
                return ( !NodeIdentity::BootHeaderIsValid() ||
                         !NodeIdentity::AppHeaderIsValid() ||
                         !NodeIdentity::PackageRecordIsValid() );
            }
            case AVX3Types::VCUControlFaultFlagID::NodeRecordVersion:
            {
                return VCUControl::NodeRecordVersionFaultIsPresent();
            }
            case AVX3Types::VCUControlFaultFlagID::NodeRecordContent:
            {
                return VCUControl::NodeRecordContentFaultIsPresent();
            }
            case AVX3Types::VCUControlFaultFlagID::SourceRedundancy:
            {
                return RemoteModelManager::Exists() && RemoteModelManager::GetInstance()->LostRedundancy();
            }
            case AVX3Types::VCUControlFaultFlagID::SourceFunctionality:
            {
                return RemoteModelManager::Exists() && RemoteModelManager::GetInstance()->LostFunctionality();
            }
            case AVX3Types::VCUControlFaultFlagID::ExtensionBusOutputVoltageDevice:
            {
                ADCDriver* padcDriver = HAL::ADCPort( HWMap::ADCPort::MON_EXT_BUS );
                return ( padcDriver != nullptr ) ? ( ( padcDriver->Status() != ErrorOK ) && ( padcDriver->Status() != ErrorNotInitialised ) ) : false;
            }
            case AVX3Types::VCUControlFaultFlagID::SystemRingBusOutputVoltageDevice:
            {
                ADCDriver* padcDriver = HAL::ADCPort( HWMap::ADCPort::MON_STN_BUS );
                return ( padcDriver != nullptr ) ? ( ( padcDriver->Status() != ErrorOK ) && ( padcDriver->Status() != ErrorNotInitialised ) ) : false;
            }
            case AVX3Types::VCUControlFaultFlagID::ExpectedNodeMissing:
            {
                return ( VCUControlUnitMonitor::ExpectedSystemRingBusUnitsMissing() ||
                         VCUControlUnitMonitor::ExpectedSystemRingBusNodesMissing() ||
                         VCUControlUnitMonitor::ExpectedSystemRingBusNodesNotOperational() ||
                         VCUControlUnitMonitor::ExpectedExtensionBusUnitsMissing() ||
                         VCUControlUnitMonitor::ExpectedExtensionBusNodesMissing() ||
                         VCUControlUnitMonitor::ExpectedExtensionBusNodesNotOperational() );
            }
            case AVX3Types::VCUControlFaultFlagID::UnexpectedUnitSeen:
            {
                return ( VCUControlUnitMonitor::UnexpectedSystemRingBusUnitsSeen() ||
                         VCUControlUnitMonitor::UnexpectedExtensionBusUnitsSeen() );
            }
            case AVX3Types::VCUControlFaultFlagID::NoRemoteControlSetInControl:
            {
                return ( Transfer::ControlSetInControl() == nullptr );
            }
            case AVX3Types::VCUControlFaultFlagID::ThrustVectorControl:
            {
                return DEPRECATEDVesselControlParameters::ThrustVectorControlMethodIsEnabled() ?
                                                                            HamJet::Models::Control::VesselModel::Status != ErrorNo::ErrorOK : false;
            }
            case AVX3Types::VCUControlFaultFlagID::RegistrationRequired:
            {
                return VesselStatusReporter::RegistrationIsRequired();
            }
            case HamJet::Types::AVX3Types::VCUControlFaultFlagID::InvalidHardwareTable:
            {
                bool invalidHWTable = false;

                // Only check for the fault if the Calibration and Population have initialised
                if ( VCUmainCalibration::Status != ErrorNotInitialised )
                {
                    invalidHWTable |= ( ( VCUmainCalibration::Status == ErrorInvalid ) || ( VCUmainCalibration::Status == ErrorVersion ) );
                }
                if ( VCUmainPopulation::Status != ErrorNotInitialised )
                {
                    invalidHWTable |= ( ( VCUmainPopulation::Status == ErrorInvalid ) || ( VCUmainPopulation::Status == ErrorVersion ) );
                }

                return invalidHWTable;
            }
            case AVX3Types::VCUControlFaultFlagID::SystemConstraintsExceeded:
            {
                return VCUControl::SystemConstraintsExceeded();
            }
            case AVX3Types::VCUControlFaultFlagID::ParameterKey:
            {
                // PENDING: CAP
                return false;
            }
            case AVX3Types::VCUControlFaultFlagID::NonVolatileStorageDevice:
            {
                HamJet::DataAccess::FileSystem* pfileSystem = HamJet::DataAccess::FileSystemManager::NVFileSystem();
                // Don't raise this fault if the FileSystem is nullptr - we raise the NonVolatileFileSystem fault in that case
                return ( pfileSystem != nullptr ) ? pfileSystem->HasDeviceFault() : false;
            }
            // NOTE: There is NO default - this is to give compile-time warning of un-implemented Faults.
            // PENDING: For any Code-Gen enum types that have defined valid values from 0 to N, we can use `HamJet::Types::Count<T>()` to
            // find out the count, still at compile time, without needing to put extra values in the enum.
            // Removing `Number` from all Fault Flag IDs and using `Count<>()` instead would mean not needing this dummy case.
            // It would only require the Types changes; changes to Fault Monitor code; and the implementation of a `Count<>()` equivalent
            // in C# for use in `HamJet.Models.SystemModels.AVX3.Faults.FaultFlagIdCount`.
            case AVX3Types::VCUControlFaultFlagID::Number:
            {
                // Should never happen - but if it does, it's a Fault...
                return true;
            }
        }
        // If this is an actual fault then it's missing its implementation - which probably means someone has ignored the build Warning...
        // Consider that a Fault.
        return true;
    }

}
// namespace AVX3
