/// PCUBackupControl-v2 specific fault monitor.
///


// Includes
#include "FaultMonitor.h"
#include "PCUbackupPowerMonitor.h"
#include "PCUBackupControl.h"
#include "PCUBackupControlUnitMonitor.h"
#include "Generated/HWMap.h"
#include "AVX3MemoryStructures/PCUbackupV2EnvironmentHardwareTable.h"
#include "AVX3Population/PCUbackupV2Population.h"
#include "AVX3Calibration/PCUbackupV2Calibration.h"
#include "HJIdentity/NodeIdentity.h"
#include "BackupModelManager.h"
#include "AVX3Types/Types.h"
#include "HJTypes/Types.h"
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
    constexpr auto FaultIDCount = HamJet::Data::Utilities::Enum::Value( AVX3Types::PCUBackupControlFaultFlagID::Number );
    static_assert( FaultIDCount <= FaultMonitor::MaximumFaultCount, "Too many Faults" );
    const uint8_t FaultMonitor::_TotalNumberOfFaults = FaultIDCount;

    bool FaultMonitor::FaultIsCritical( uint_fast8_t flagID )
    {
        switch ( (AVX3Types::PCUBackupControlFaultFlagID)flagID )
        {
            // Infrastructure
            case AVX3Types::PCUBackupControlFaultFlagID::NonVolatileFileSystem:
                return true;
            default:
                return false;
        }
    }

    bool FaultMonitor::CheckFault( uint_fast8_t flagID )
    {
        // NOTE: ALL cases MUST `return` a value - and there is deliberately NO default!
        switch ( (AVX3Types::PCUBackupControlFaultFlagID)flagID )
        {
            // ===== Critical Faults =====

            // Infrastructure
            case AVX3Types::PCUBackupControlFaultFlagID::NonVolatileFileSystem:
            {
                HamJet::DataAccess::FileSystem* pfileSystem = HamJet::DataAccess::FileSystemManager::NVFileSystem();
                _DEBUG_ASSERT_( pfileSystem != nullptr );

                bool fault = ( pfileSystem == nullptr ) ||
                             ( pfileSystem->Status() != ErrorNo::ErrorOK );
                return fault;
            }

            // ===== Non-Critical Faults =====

            // PENDING: NCF: Not providing any hysteresis or 'leaky buckets'

            case AVX3Types::PCUBackupControlFaultFlagID::UnitMaturity:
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
            case AVX3Types::PCUBackupControlFaultFlagID::PowerInput48V:
            {
                // Power 48V monitoring not fitted on PCUbackup v2
                return false;
            }
            case AVX3Types::PCUBackupControlFaultFlagID::PowerOutputBackupBus48V:
            {
                HJTypes::Discrete powerBackupBus48VOK = PCUbackupPowerMonitor::PowerBackupBus48VOK();
                return ( ( powerBackupBus48VOK == HJTypes::Discrete::Off ) || ( powerBackupBus48VOK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::PCUBackupControlFaultFlagID::PowerInternal5V:
            {
                HJTypes::Discrete power5VOK = PCUbackupPowerMonitor::Power5VOK();
                return ( ( power5VOK == HJTypes::Discrete::Off ) || ( power5VOK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::PCUBackupControlFaultFlagID::PowerInternal5VIA:
            {
                HJTypes::Discrete power5VIAOK = PCUbackupPowerMonitor::Power5VIAOK();
                return ( ( power5VIAOK == HJTypes::Discrete::Off ) || ( power5VIAOK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::PCUBackupControlFaultFlagID::PowerInternal5VIB:
            {
                HJTypes::Discrete power5VIBOK = PCUbackupPowerMonitor::Power5VIBOK();
                return ( ( power5VIBOK == HJTypes::Discrete::Off ) || ( power5VIBOK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::PCUBackupControlFaultFlagID::PowerInternal3V3:
            {
                HJTypes::Discrete power3V3OK = PCUbackupPowerMonitor::Power3V3OK();
                return ( ( power3V3OK == HJTypes::Discrete::Off ) || ( power3V3OK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::PCUBackupControlFaultFlagID::PowerMonitorCalibration:
            {
                return ( PCUbackupPowerMonitor::Status == ErrorNo::ErrorInvalid );
            }
            case AVX3Types::PCUBackupControlFaultFlagID::LeaderCommunication:
            {
                return FaultMonitor::LeaderIsMissing();
            }
            case AVX3Types::PCUBackupControlFaultFlagID::CANBackupBus:
            {
                CANDriver* pcanDriver = HAL::CANPort( HWMap::CANPort::Backup );
                return ( pcanDriver != nullptr ) ? pcanDriver->HasFault() : false;
            }
            case AVX3Types::PCUBackupControlFaultFlagID::PCUPropulsionLine0Link:
            {
                CANDriver* pcanDriver = HAL::CANPort( HWMap::CANPort::MainAMicroLink );
                return ( pcanDriver != nullptr ) ? pcanDriver->HasFault() : true;
            }
            case AVX3Types::PCUBackupControlFaultFlagID::PCUPropulsionLine1Link:
            {
                CANDriver* pcanDriver = HAL::CANPort( HWMap::CANPort::MainBMicroLink );
                return ( pcanDriver != nullptr ) ? pcanDriver->HasFault() : true;
            }
            case AVX3Types::PCUBackupControlFaultFlagID::ApplicationEnvironment:
            {
                return ( !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidData( &PCUbackupV2EnvironmentHardwareTable::Get()->Header ) ||
                         !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidFormat( &PCUbackupV2EnvironmentHardwareTable::Get()->Header, PCUbackupV2EnvironmentHardwareTable::FormatMajor ) ||
                         !NodeIdentity::EnvironmentIdentityTableIsValid() );
            }
            case AVX3Types::PCUBackupControlFaultFlagID::LoadedApplication:
            {
                return ( !NodeIdentity::BootHeaderIsValid() ||
                         !NodeIdentity::AppHeaderIsValid() ||
                         !NodeIdentity::PackageRecordIsValid() );
            }
            case AVX3Types::PCUBackupControlFaultFlagID::NodeRecordVersion:
            {
                return PCUBackupControl::NodeRecordVersionFaultIsPresent();
            }
            case AVX3Types::PCUBackupControlFaultFlagID::NodeRecordContent:
            {
                return PCUBackupControl::NodeRecordContentFaultIsPresent();
            }
            case AVX3Types::PCUBackupControlFaultFlagID::SourceRedundancy:
            {
                return BackupModelManager::GetInstance()->LostRedundancy();
            }
            case AVX3Types::PCUBackupControlFaultFlagID::SourceFunctionality:
            {
                return BackupModelManager::GetInstance()->LostFunctionality();
            }
            case AVX3Types::PCUBackupControlFaultFlagID::BackupBusVoltageDevice:
            {
                ADCDriver* padcDriver = HAL::ADCPort( HWMap::ADCPort::BackupBusMonitor );
                return ( padcDriver != nullptr ) ? ( ( padcDriver->Status() != ErrorOK ) && ( padcDriver->Status() != ErrorNotInitialised ) ) : false;
            }
            case AVX3Types::PCUBackupControlFaultFlagID::ExpectedNodeMissing:
            {
                return ( PCUBackupControlUnitMonitor::ExpectedBackupBusUnitsMissing() ||
                         PCUBackupControlUnitMonitor::ExpectedBackupBusNodesMissing() ||
                         PCUBackupControlUnitMonitor::ExpectedBackupBusNodesNotOperational() );
            }
            case AVX3Types::PCUBackupControlFaultFlagID::UnexpectedUnitSeen:
            {
                return PCUBackupControlUnitMonitor::UnexpectedBackupBusUnitsSeen();
            }
            case HamJet::Types::AVX3Types::PCUBackupControlFaultFlagID::InvalidHardwareTable:
            {
                bool invalidHWTable = false;

                // Only check for the fault if the Calibration and Population have initialised
                if ( PCUbackupV2Calibration::Status != ErrorNotInitialised )
                {
                    invalidHWTable |= ( ( PCUbackupV2Calibration::Status == ErrorInvalid ) || ( PCUbackupV2Calibration::Status == ErrorVersion ) );
                }
                if ( PCUbackupV2Population::Status != ErrorNotInitialised )
                {
                    invalidHWTable |= ( ( PCUbackupV2Population::Status == ErrorInvalid ) || ( PCUbackupV2Population::Status == ErrorVersion ) );
                }

                return invalidHWTable;
            }
            case AVX3Types::PCUBackupControlFaultFlagID::SystemConstraintsExceeded:
            {
                return PCUBackupControl::SystemConstraintsExceeded();
            }
            case AVX3Types::PCUBackupControlFaultFlagID::ParameterKey:
            {
                // PENDING: CAP
                return false;
            }
            case AVX3Types::PCUBackupControlFaultFlagID::NonVolatileStorageDevice:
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
            case AVX3Types::PCUBackupControlFaultFlagID::Number:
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
