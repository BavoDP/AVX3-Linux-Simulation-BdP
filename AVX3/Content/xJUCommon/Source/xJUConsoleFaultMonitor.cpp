/// xJUConsole specific fault monitor.
///

// Includes
#include "FaultMonitor.h"
#include "Switch.h"
#include "AxisMonitor.h"
#include "xJUCommon/xJUCommon.h"
#include "AVX3MemoryStructures/xJUmainEnvironmentHardwareTable.h"
#include "AVX3Population/xJUmainPopulation.h"
#include "AVX3Calibration/xJUmainCalibration.h"
#include "HJIdentity/NodeIdentity.h"
#include "xJUCommon/xJUmainPowerMonitor.h"
#include "AVX3Types/Types.h"
#include "HJTypes/Types.h"
#include "HJHAL/CANDriver.h"
#include "HJFileSystem/FileSystemManager.h"
#include "xJUCommon/Generated/HWMap.h"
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
    constexpr auto FaultIDCount = HamJet::Data::Utilities::Enum::Value( AVX3Types::xJUConsoleFaultFlagID::Number );
    static_assert( FaultIDCount <= FaultMonitor::MaximumFaultCount, "Too many Faults" );
    const uint8_t FaultMonitor::_TotalNumberOfFaults = FaultIDCount;

    bool FaultMonitor::FaultIsCritical( uint_fast8_t flagID )
    {
        switch ( (AVX3Types::xJUConsoleFaultFlagID)flagID )
        {
            // Infrastructure
            case AVX3Types::xJUConsoleFaultFlagID::NonVolatileFileSystem:
                return true;
            default:
                return false;
        }
    }

    bool FaultMonitor::CheckFault( uint_fast8_t flagID )
    {
        // NOTE: ALL cases MUST `return` a value - and there is deliberately NO default!
        switch ( (AVX3Types::xJUConsoleFaultFlagID)flagID )
        {
            // ===== Critical Faults =====

            // Infrastructure
            case AVX3Types::xJUConsoleFaultFlagID::NonVolatileFileSystem:
            {
                HamJet::DataAccess::FileSystem* pfileSystem = HamJet::DataAccess::FileSystemManager::NVFileSystem();
                _DEBUG_ASSERT_( pfileSystem != nullptr );

                bool fault = ( pfileSystem == nullptr ) ||
                             ( pfileSystem->Status() != ErrorNo::ErrorOK );
                return fault;
            }

            // ===== Non-Critical Faults =====

            // PENDING: NCF: Not providing any hysteresis or 'leaky buckets'

            case AVX3Types::xJUConsoleFaultFlagID::UnitMaturity:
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
           case AVX3Types::xJUConsoleFaultFlagID::PowerInput48V:
            {
                HJTypes::Discrete power48VOK = xJUmainPowerMonitor::Power48VOK();
                return ( ( power48VOK == HJTypes::Discrete::Off ) ||
                         ( power48VOK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::xJUConsoleFaultFlagID::PowerInternal5V:
            {
                HJTypes::Discrete power5VOK = xJUmainPowerMonitor::Power5VOK();
                return ( ( power5VOK == HJTypes::Discrete::Off ) ||
                         ( power5VOK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::xJUConsoleFaultFlagID::PowerInternal3V3:
            {
                HJTypes::Discrete power3V3OK = xJUmainPowerMonitor::Power3V3OK();
                return ( ( power3V3OK == HJTypes::Discrete::Off ) || ( power3V3OK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::xJUConsoleFaultFlagID::PowerMonitorCalibration:
            {
                return ( xJUmainPowerMonitor::Status == ErrorNo::ErrorInvalid );
            }
            case AVX3Types::xJUConsoleFaultFlagID::LeaderCommunication:
            {
                return FaultMonitor::LeaderIsMissing();
            }
            case AVX3Types::xJUConsoleFaultFlagID::CANCrossBus:
            {
                CANDriver* pcanDriver = HAL::CANPort( HWMap::CANPort::Cross );
                return ( pcanDriver != nullptr ) ? pcanDriver->HasFault() : false;
            }
            case AVX3Types::xJUConsoleFaultFlagID::ApplicationEnvironment:
            {
                return ( !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidData( &xJUmainEnvironmentHardwareTable::Get()->Header ) ||
                         !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidFormat( &xJUmainEnvironmentHardwareTable::Get()->Header,
                                                                   xJUmainEnvironmentHardwareTable::FormatMajor ) ||
                         !NodeIdentity::EnvironmentIdentityTableIsValid() );
            }
            case AVX3Types::xJUConsoleFaultFlagID::LoadedApplication:
            {
                return ( !NodeIdentity::BootHeaderIsValid() ||
                         !NodeIdentity::AppHeaderIsValid() ||
                         !NodeIdentity::PackageRecordIsValid() );
            }
            case AVX3Types::xJUConsoleFaultFlagID::NodeRecordVersion:
            {
                // Note that in the case of the HRJU there is no Node Record, so this fault will never be flagged.
                return xJUCommon::NodeRecordVersionFaultIsPresent();
            }
            case AVX3Types::xJUConsoleFaultFlagID::NodeRecordContent:
            {
                // Note that in the case of the HRJU there is no Node Record, so this fault will never be flagged.
                return xJUCommon::NodeRecordContentFaultIsPresent();
            }
            case AVX3Types::xJUConsoleFaultFlagID::Axis0:
            {
                return ( ( xJUmainPopulation::AxisRFitted ) ? !AxisMonitor::AxisIsOK( 0 ) : false );
            }
            case AVX3Types::xJUConsoleFaultFlagID::Axis1:
            {
                return ( ( xJUmainPopulation::AxisXFitted ) ? !AxisMonitor::AxisIsOK( 1 ) : false );
            }
            case AVX3Types::xJUConsoleFaultFlagID::Axis2:
            {
                return ( ( xJUmainPopulation::AxisYFitted ) ? !AxisMonitor::AxisIsOK( 2 ) : false );
            }
            case AVX3Types::xJUConsoleFaultFlagID::TakeControlButton:
            {
                return !xJUCommon::ButtonIsOk( Button::Function::TakeControl );
            }
            case AVX3Types::xJUConsoleFaultFlagID::VirtualAnchorButton:
            {
                return !xJUCommon::ButtonIsOk( Button::Function::VirtualAnchorToggle );
            }
            case AVX3Types::xJUConsoleFaultFlagID::StationKeepingButton:
            {
                return !xJUCommon::ButtonIsOk( Button::Function::StationKeepingToggle );
            }
            case AVX3Types::xJUConsoleFaultFlagID::InvalidHardwareTable:
            {
                bool invalidHWTable = false;

                // Only check for the fault if the Calibration and Population have initialised
                if ( xJUmainCalibration::Status != ErrorNotInitialised )
                {
                    invalidHWTable |= ( ( xJUmainCalibration::Status == ErrorInvalid ) || ( xJUmainCalibration::Status == ErrorVersion ) );
                }
                if ( xJUmainPopulation::Status != ErrorNotInitialised )
                {
                    invalidHWTable |= ( ( xJUmainPopulation::Status == ErrorInvalid ) || ( xJUmainPopulation::Status == ErrorVersion ) );
                }

                return invalidHWTable;
            }
            case AVX3Types::xJUConsoleFaultFlagID::FailsafeDisconnected:
            {
                return !xJUCommon::FailsafeIsConnected();
            }
            case AVX3Types::xJUConsoleFaultFlagID::SourceFunctionality:
            {
                return xJUCommon::SourceFunctionalityFaultIsPresent();
            }
            case AVX3Types::xJUConsoleFaultFlagID::SystemConstraintsExceeded:
            {
                return xJUCommon::SystemConstraintsExceeded();
            }
            case AVX3Types::xJUConsoleFaultFlagID::ParameterKey:
            {
                // PENDING: CAP
                return false;
            }
            case AVX3Types::xJUConsoleFaultFlagID::NonVolatileStorageDevice:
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
            case AVX3Types::xJUConsoleFaultFlagID::Number:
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
