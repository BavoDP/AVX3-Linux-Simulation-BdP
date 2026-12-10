/// SDUDisplay specific fault monitor.
///

// Includes
#include "FaultMonitor.h"
#include "SDUDisplay.h"
#include "DisplayModelManager.h"
#include "SDUcomPowerMonitor.h"
#include "SupportOperationsController.h"

#include "HJIdentity/NodeIdentity.h"
#include "HJFileSystem/FileSystemManager.h"
#include "Generated/HWMap.h"
#include "HJDataUtilities/Enum.h"

using namespace AVX3;
using namespace HamJet::Drivers;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Protocols;
using namespace HamJet::RTE;
using namespace HamJet::Characteristics::Identity;

namespace AVX3
{
    constexpr auto FaultIDCount = HamJet::Data::Utilities::Enum::Value( SDUDisplayFaultFlagID::Number );
    static_assert( FaultIDCount <= FaultMonitor::MaximumFaultCount, "Too many Faults" );
    const uint8_t FaultMonitor::_TotalNumberOfFaults = FaultIDCount;

    bool FaultMonitor::FaultIsCritical( uint_fast8_t flagID )
    {
        switch ( (SDUDisplayFaultFlagID)flagID )
        {
            // Infrastructure
            case SDUDisplayFaultFlagID::NonVolatileFileSystem:
                return true;
            default:
                return false;
        }
    }

    bool FaultMonitor::CheckFault( uint_fast8_t flagID )
    {
        // NOTE: ALL cases MUST `return` a value - and there is deliberately NO default!
        switch ( (SDUDisplayFaultFlagID)flagID )
        {
            // ===== Critical Faults =====

            // Infrastructure
            case SDUDisplayFaultFlagID::NonVolatileFileSystem:
            {
                HamJet::DataAccess::FileSystem* pfileSystem = HamJet::DataAccess::FileSystemManager::NVFileSystem();
                _DEBUG_ASSERT_( pfileSystem != nullptr );

                bool fault = ( pfileSystem == nullptr ) ||
                             ( pfileSystem->Status() != ErrorNo::ErrorOK );
                return fault;
            }

            // ===== Non-Critical Faults =====

            // PENDING: NCF: Not providing any hysteresis or 'leaky buckets'

            case SDUDisplayFaultFlagID::UnitMaturity:
            {
                if ( ( NodeIdentity::PackageVersion().Stage == VersionStage::ReleaseCandidate ) ||
                     ( NodeIdentity::PackageVersion().Stage == VersionStage::Release ) )
                {
                    return ( NodeIdentity::UnitMaturity() != UnitMaturity::FieldReady );
                }
                else
                {
                    return false;
                }
            }
            case SDUDisplayFaultFlagID::LeaderCommunication:
            {
                return FaultMonitor::LeaderIsMissing();
            }
            case SDUDisplayFaultFlagID::SDUConsole0Link:
            {
                CANDriver* pcanDriver = HAL::CANPort( HWMap::CANPort::MainAMicroLink );
                return ( pcanDriver != nullptr ) ? pcanDriver->HasFault() : true;
            }
            case SDUDisplayFaultFlagID::SDUConsole1Link:
            {
                CANDriver* pcanDriver = HAL::CANPort( HWMap::CANPort::MainBMicroLink );
                return ( pcanDriver != nullptr ) ? pcanDriver->HasFault() : true;
            }
            case SDUDisplayFaultFlagID::ApplicationEnvironment:
            {
                return ( !NodeIdentity::EnvironmentIdentityTableIsValid() );
            }
            case SDUDisplayFaultFlagID::LoadedApplication:
            {
                return ( !NodeIdentity::AppHeaderIsValid() ||
                         !NodeIdentity::PackageRecordIsValid() );
            }
            case SDUDisplayFaultFlagID::NodeRecordVersion:
            {
                return SDUDisplay::NodeRecordVersionFaultIsPresent();
            }
            case SDUDisplayFaultFlagID::NodeRecordContent:
            {
                return SDUDisplay::NodeRecordContentFaultIsPresent();
            }
            case SDUDisplayFaultFlagID::SourceRedundancy:
            {
                return DisplayModelManager::GetInstance()->LostRedundancy();
            }
            case SDUDisplayFaultFlagID::SourceFunctionality:
            {
                return DisplayModelManager::GetInstance()->LostFunctionality();
            }
            case SDUDisplayFaultFlagID::PowerInput48V:
            {
                Discrete power48VCOK = SDUcomPowerMonitor::Power48VCOK();
                return ( ( power48VCOK == Discrete::Off ) || ( power48VCOK == Discrete::Error ) );
            }
            case SDUDisplayFaultFlagID::PowerBacklight24V:
            {
                Discrete power24VCOK = SDUcomPowerMonitor::Power24VCOK();
                return ( ( power24VCOK == Discrete::Off ) || ( power24VCOK == Discrete::Error ) );
            }
            case SDUDisplayFaultFlagID::PowerInternal3V3:
            {
                Discrete power3V3COK = SDUcomPowerMonitor::Power3V3COK();
                return ( ( power3V3COK == Discrete::Off ) || ( power3V3COK == Discrete::Error ) );
            }
            case SDUDisplayFaultFlagID::TimeNotSet:
            {
                return !HAL::TimeIsValid();
            }
            case SDUDisplayFaultFlagID::SystemConstraintsExceeded:
            {
                return SDUDisplay::SystemConstraintsExceeded();
            }
            case SDUDisplayFaultFlagID::InvalidUnitReplacementData:
            {
                return ( SupportOperationsController::IsUnitReplacementDataBackupStore() &&
                         !SupportOperationsController::UnitReplacementDataBackupIsOK() );
            }
            case SDUDisplayFaultFlagID::ParameterKey:
            {
                // PENDING: CAP
                return false;
            }
            case SDUDisplayFaultFlagID::NonVolatileStorageDevice:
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
            case SDUDisplayFaultFlagID::Number:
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
