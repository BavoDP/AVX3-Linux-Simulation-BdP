/// NTUMonitor specific fault monitor.
///

// Includes
#include "FaultMonitor.h"
#include "NTUmainPowerMonitor.h"
#include "NTUMonitor.h"
#include "NTUMonitorUnitMonitor.h"
#include "Generated/HWMap.h"
#include "AVX3MemoryStructures/NTUmainEnvironmentHardwareTable.h"
#include "AVX3Population/NTUmainPopulation.h"
#include "AVX3Calibration/NTUmainCalibration.h"
#include "HJIdentity/NodeIdentity.h"
#include "AVX3Types/Types.h"
#include "HJTypes/Types.h"
#include "HJHAL/CANDriver.h"
#include "HJHAL/ADCDriver.h"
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
    constexpr auto FaultIDCount = HamJet::Data::Utilities::Enum::Value( AVX3Types::NTUMonitorFaultFlagID::Number );
    static_assert( FaultIDCount <= FaultMonitor::MaximumFaultCount, "Too many Faults" );
    const uint8_t FaultMonitor::_TotalNumberOfFaults = FaultIDCount;

    bool FaultMonitor::FaultIsCritical( uint_fast8_t flagID )
    {
        switch ( (AVX3Types::NTUMonitorFaultFlagID)flagID )
        {
            // Infrastructure
            case AVX3Types::NTUMonitorFaultFlagID::NonVolatileFileSystem:
                return true;
            default:
                return false;
        }
    }

    bool FaultMonitor::CheckFault( uint_fast8_t flagID )
    {
        // NOTE: ALL cases MUST `return` a value - and there is deliberately NO default!
        switch ( (AVX3Types::NTUMonitorFaultFlagID)flagID )
        {
            // ===== Critical Faults =====

            // Infrastructure
            case AVX3Types::NTUMonitorFaultFlagID::NonVolatileFileSystem:
            {
                HamJet::DataAccess::FileSystem* pfileSystem = HamJet::DataAccess::FileSystemManager::NVFileSystem();
                _DEBUG_ASSERT_( pfileSystem != nullptr );

                bool fault = ( pfileSystem == nullptr ) ||
                             ( pfileSystem->Status() != ErrorNo::ErrorOK );
                return fault;
            }

            // ===== Non-Critical Faults =====

            // PENDING: NCF: Not providing any hysteresis or 'leaky buckets'

            case AVX3Types::NTUMonitorFaultFlagID::UnitMaturity:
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
            case AVX3Types::NTUMonitorFaultFlagID::PowerInput48V:
            {
                HJTypes::Discrete power48VOK = NTUmainPowerMonitor::Power48VOK();
                return ( ( power48VOK == HJTypes::Discrete::Off ) || ( power48VOK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::NTUMonitorFaultFlagID::PowerInputCrossBus48V:
            {
                HJTypes::Discrete powerStnIn48V = NTUmainPowerMonitor::PowerStnIn48VOK();
                return ( ( powerStnIn48V == HJTypes::Discrete::Off ) || ( powerStnIn48V == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::NTUMonitorFaultFlagID::PowerOutputCrossBus48V:
            {
                HJTypes::Discrete powerStnOut48V = NTUmainPowerMonitor::PowerStnOut48VOK();
                return ( ( powerStnOut48V == HJTypes::Discrete::Off ) || ( powerStnOut48V == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::NTUMonitorFaultFlagID::PowerInternal5V:
            {
                HJTypes::Discrete power5VOK = NTUmainPowerMonitor::Power5VOK();
                return ( ( power5VOK == HJTypes::Discrete::Off ) || ( power5VOK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::NTUMonitorFaultFlagID::PowerInternal3V3:
            {
                HJTypes::Discrete power3V3OK = NTUmainPowerMonitor::Power3V3OK();
                return ( ( power3V3OK == HJTypes::Discrete::Off ) || ( power3V3OK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::NTUMonitorFaultFlagID::PowerMonitorCalibration:
            {
                return ( NTUmainPowerMonitor::Status == ErrorNo::ErrorInvalid );
            }
            case AVX3Types::NTUMonitorFaultFlagID::LeaderCommunication:
            {
                return FaultMonitor::LeaderIsMissing();
            }
            case AVX3Types::NTUMonitorFaultFlagID::CANExtensionBus:
            {
                CANDriver* pcanDriver = HAL::CANPort( HWMap::CANPort::Extension );
                return ( pcanDriver != nullptr ) ? pcanDriver->HasFault() : false;
            }
            case AVX3Types::NTUMonitorFaultFlagID::CANCrossBus:
            {
                CANDriver* pcanDriver = HAL::CANPort( HWMap::CANPort::Cross );
                return ( pcanDriver != nullptr ) ? pcanDriver->HasFault() : false;
            }
            case AVX3Types::NTUMonitorFaultFlagID::ApplicationEnvironment:
            {
                return ( !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidData( &NTUmainEnvironmentHardwareTable::Get()->Header ) ||
                         !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidFormat( &NTUmainEnvironmentHardwareTable::Get()->Header, NTUmainEnvironmentHardwareTable::FormatMajor ) ||
                         !NodeIdentity::EnvironmentIdentityTableIsValid() );
            }
            case AVX3Types::NTUMonitorFaultFlagID::LoadedApplication:
            {
                return ( !NodeIdentity::BootHeaderIsValid() ||
                         !NodeIdentity::AppHeaderIsValid() ||
                         !NodeIdentity::PackageRecordIsValid() );
            }
            case AVX3Types::NTUMonitorFaultFlagID::NodeRecordVersion:
            {
                return NTUMonitor::NodeRecordVersionFaultIsPresent();
            }
            case AVX3Types::NTUMonitorFaultFlagID::NodeRecordContent:
            {
                return NTUMonitor::NodeRecordContentFaultIsPresent();
            }
            case AVX3Types::NTUMonitorFaultFlagID::CrossBusInputVoltageDevice:
            {
                ADCDriver* padcDriver = HAL::ADCPort( HWMap::ADCPort::MON_STN_IN );
                return ( padcDriver != nullptr ) ? ( ( padcDriver->Status() != ErrorOK ) && ( padcDriver->Status() != ErrorNotInitialised ) ) : false;
            }
            case AVX3Types::NTUMonitorFaultFlagID::CrossBusOutputVoltageDevice:
            {
                ADCDriver* padcDriver = HAL::ADCPort( HWMap::ADCPort::MON_STN_OUT );
                return ( padcDriver != nullptr ) ? ( ( padcDriver->Status() != ErrorOK ) && ( padcDriver->Status() != ErrorNotInitialised ) ) : false;
            }
            case AVX3Types::NTUMonitorFaultFlagID::ExpectedNodeMissing:
            {
                return NTUMonitorUnitMonitor::ExpectedCrossBusUnitsMissing() ||
                       NTUMonitorUnitMonitor::ExpectedCrossBusNodesMissing() ||
                       NTUMonitorUnitMonitor::ExpectedCrossBusNodesNotOperational();
            }
            case AVX3Types::NTUMonitorFaultFlagID::UnexpectedUnitSeen:
            {
                return NTUMonitorUnitMonitor::UnexpectedCrossBusUnitsSeen();
            }
            case HamJet::Types::AVX3Types::NTUMonitorFaultFlagID::InvalidHardwareTable:
            {
                bool invalidHWTable = false;

                // Only check for the fault if the Calibration and Population have initialised
                if ( NTUmainCalibration::Status != ErrorNotInitialised )
                {
                    invalidHWTable |= ( ( NTUmainCalibration::Status == ErrorInvalid ) || ( NTUmainCalibration::Status == ErrorVersion ) );
                }
                if ( NTUmainPopulation::Status != ErrorNotInitialised )
                {
                    invalidHWTable |= ( ( NTUmainPopulation::Status == ErrorInvalid ) || ( NTUmainPopulation::Status == ErrorVersion ) );
                }

                return invalidHWTable;
            }
            case AVX3Types::NTUMonitorFaultFlagID::SystemConstraintsExceeded:
            {
                return NTUMonitor::SystemConstraintsExceeded();
            }
            case AVX3Types::NTUMonitorFaultFlagID::ParameterKey:
            {
                // PENDING: CAP
                return false;
            }
            case AVX3Types::NTUMonitorFaultFlagID::NonVolatileStorageDevice:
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
            case AVX3Types::NTUMonitorFaultFlagID::Number:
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
