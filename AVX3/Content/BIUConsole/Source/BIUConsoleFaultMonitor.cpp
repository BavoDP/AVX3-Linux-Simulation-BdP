/// BIUConsole specific fault monitor.
///

// Includes
#include "FaultMonitor.h"
#include "BIUmainPowerMonitor.h"
#include "BIUConsole.h"
#include "Generated/HWMap.h"
#include "AVX3MemoryStructures/BIUmainEnvironmentHardwareTable.h"
#include "AVX3Population/BIUmainPopulation.h"
#include "AVX3Calibration/BIUmainCalibration.h"
#include "HJIdentity/NodeIdentity.h"
#include "AVX3Types/Types.h"
#include "HJHAL/CANDriver.h"
#include "HJFileSystem/FileSystemManager.h"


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
    constexpr auto FaultIDCount = HamJet::Data::Utilities::Enum::Value( AVX3Types::BIUConsoleFaultFlagID::Number );
    static_assert( FaultIDCount <= FaultMonitor::MaximumFaultCount, "Too many Faults" );
    const uint8_t FaultMonitor::_TotalNumberOfFaults = FaultIDCount;

    bool FaultMonitor::FaultIsCritical( uint_fast8_t flagID )
    {
        switch ( (AVX3Types::BIUConsoleFaultFlagID)flagID )
        {
            // Infrastructure
            case AVX3Types::BIUConsoleFaultFlagID::NonVolatileFileSystem:
                return true;
            default:
                return false;
        }
    }

    bool FaultMonitor::CheckFault( uint_fast8_t flagID )
    {
        // NOTE: ALL cases MUST `return` a value - and there is deliberately NO default!
        switch ( (AVX3Types::BIUConsoleFaultFlagID)flagID )
        {
            // ===== Critical Faults =====

            // Infrastructure
            case AVX3Types::BIUConsoleFaultFlagID::NonVolatileFileSystem:
            {
                HamJet::DataAccess::FileSystem* pfileSystem = HamJet::DataAccess::FileSystemManager::NVFileSystem();
                _DEBUG_ASSERT_( pfileSystem != nullptr );

                bool fault = ( pfileSystem == nullptr ) ||
                             ( pfileSystem->Status() != ErrorNo::ErrorOK );
                return fault;
            }

            // ===== Non-Critical Faults =====

            // PENDING: NCF: Not providing any hysteresis or 'leaky buckets'

            case AVX3Types::BIUConsoleFaultFlagID::UnitMaturity:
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
            case AVX3Types::BIUConsoleFaultFlagID::PowerInput48V:
            {
                Discrete power48VOK = BIUmainPowerMonitor::Power48VOK();
                return ( ( power48VOK == Discrete::Off ) || ( power48VOK == Discrete::Error ) );
            }
            case AVX3Types::BIUConsoleFaultFlagID::PowerInternal5V:
            {
                Discrete power5VOK = BIUmainPowerMonitor::Power5VOK();
                return ( ( power5VOK == Discrete::Off ) || ( power5VOK == Discrete::Error ) );
            }
            case AVX3Types::BIUConsoleFaultFlagID::PowerInternal5VExternal:
            {
                Discrete powerExternal5VOK = BIUmainPowerMonitor::PowerExternal5VOK();
                return ( ( powerExternal5VOK == Discrete::Off ) || ( powerExternal5VOK == Discrete::Error ) );
            }
            case AVX3Types::BIUConsoleFaultFlagID::PowerInternal3V3:
            {
                Discrete power3V3OK = BIUmainPowerMonitor::Power3V3OK();
                return ( ( power3V3OK == Discrete::Off ) || ( power3V3OK == Discrete::Error ) );
            }
            case AVX3Types::BIUConsoleFaultFlagID::PowerMonitorCalibration:
            {
                return ( BIUmainPowerMonitor::Status == ErrorNo::ErrorInvalid );
            }
            case AVX3Types::BIUConsoleFaultFlagID::LeaderCommunication:
            {
                return FaultMonitor::LeaderIsMissing();
            }
            case AVX3Types::BIUConsoleFaultFlagID::CANBackupBus:
            {
                CANDriver* pcanDriver = HAL::CANPort( HWMap::CANPort::Backup );
                return ( pcanDriver != nullptr ) ? pcanDriver->HasFault() : false;
            }
            case AVX3Types::BIUConsoleFaultFlagID::ApplicationEnvironment:
            {
                return ( !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidData( &BIUmainEnvironmentHardwareTable::Get()->Header ) ||
                         !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidFormat( &BIUmainEnvironmentHardwareTable::Get()->Header, BIUmainEnvironmentHardwareTable::FormatMajor ) ||
                         !NodeIdentity::EnvironmentIdentityTableIsValid() );
            }
            case AVX3Types::BIUConsoleFaultFlagID::LoadedApplication:
            {
                return ( !NodeIdentity::BootHeaderIsValid() ||
                         !NodeIdentity::AppHeaderIsValid() ||
                         !NodeIdentity::PackageRecordIsValid() );
            }
            case AVX3Types::BIUConsoleFaultFlagID::NodeRecordVersion:
            {
                return BIUConsole::NodeRecordVersionFaultIsPresent();
            }
            case AVX3Types::BIUConsoleFaultFlagID::NodeRecordContent:
            {
                return BIUConsole::NodeRecordContentFaultIsPresent();
            }
            case AVX3Types::BIUConsoleFaultFlagID::OnOffButton:
            {
                return ( !BIUConsole::ButtonIsOk( Button::Function::BackupToggle ) );
            }
            case AVX3Types::BIUConsoleFaultFlagID::RPMPlusButton:
            {
                return ( !BIUConsole::ButtonIsOk( Button::Function::RPMIncrement ) );
            }
            case AVX3Types::BIUConsoleFaultFlagID::RPMMinusButton:
            {
                return ( !BIUConsole::ButtonIsOk( Button::Function::RPMDecrement ) );
            }
            case AVX3Types::BIUConsoleFaultFlagID::GearboxButton:
            {
                return ( !BIUConsole::ButtonIsOk( Button::Function::BackupGearboxControl ) );
            }
            case AVX3Types::BIUConsoleFaultFlagID::SteeringPlusButton:
            {
                return ( !BIUConsole::ButtonIsOk( Button::Function::SteeringIncrement ) );
            }
            case AVX3Types::BIUConsoleFaultFlagID::SteeringMinusButton:
            {
                return ( !BIUConsole::ButtonIsOk( Button::Function::SteeringDecrement ) );
            }
            case AVX3Types::BIUConsoleFaultFlagID::ReversePlusButton:
            {
                return ( !BIUConsole::ButtonIsOk( Button::Function::ReverseIncrement ) );
            }
            case AVX3Types::BIUConsoleFaultFlagID::ReverseMinusButton:
            {
                return ( !BIUConsole::ButtonIsOk( Button::Function::ReverseDecrement ) );
            }
            case HamJet::Types::AVX3Types::BIUConsoleFaultFlagID::InvalidHardwareTable:
            {
                bool invalidHWTable = false;

                // Only check for the fault if the Calibration and Population have initialised
                if ( BIUmainCalibration::Status != ErrorNotInitialised )
                {
                    invalidHWTable |= ( ( BIUmainCalibration::Status == ErrorInvalid ) || ( BIUmainCalibration::Status == ErrorVersion ) );
                }
                if ( BIUmainPopulation::Status != ErrorNotInitialised )
                {
                    invalidHWTable |= ( ( BIUmainPopulation::Status == ErrorInvalid ) || ( BIUmainPopulation::Status == ErrorVersion ) );
                }
                return invalidHWTable;
            }
            case AVX3Types::BIUConsoleFaultFlagID::SystemConstraintsExceeded:
            {
                return BIUConsole::SystemConstraintsExceeded();
            }
            case AVX3Types::BIUConsoleFaultFlagID::ParameterKey:
            {
                // PENDING: CAP
                return false;
            }
            case AVX3Types::BIUConsoleFaultFlagID::NonVolatileStorageDevice:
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
            case AVX3Types::BIUConsoleFaultFlagID::Number:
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
