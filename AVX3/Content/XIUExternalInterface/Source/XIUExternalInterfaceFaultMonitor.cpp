/// XIUExternalInterface specific fault monitor.
///

// Includes
#include "FaultMonitor.h"
#include "XIUExternalInterface.h"
#include "XIUExternalInterfaceParameters.h"
#include "Generated/HWMap.h"
#include "AVX3MemoryStructures/XIUxiEnvironmentHardwareTable.h"
#include "AVX3Population/XIUxiPopulation.h"
#include "AVX3Calibration/XIUxiCalibration.h"
#include "HJIdentity/NodeIdentity.h"
#include "XIUxiPowerMonitor.h"
#include "XIUModelManager.h"
#include "AVX3Types/Types.h"
#include "HJTypes/Types.h"
#include "HJHAL/ADCDriver.h"
#include "HJHAL/CANDriver.h"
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
    constexpr auto FaultIDCount = HamJet::Data::Utilities::Enum::Value( AVX3Types::XIUExternalInterfaceFaultFlagID::Number );
    static_assert( FaultIDCount <= FaultMonitor::MaximumFaultCount, "Too many Faults" );
    const uint8_t FaultMonitor::_TotalNumberOfFaults = FaultIDCount;

    bool FaultMonitor::FaultIsCritical( uint_fast8_t flagID )
    {
        switch ( (AVX3Types::XIUExternalInterfaceFaultFlagID)flagID )
        {
            // Infrastructure
            case AVX3Types::XIUExternalInterfaceFaultFlagID::NonVolatileFileSystem:
                return true;
            default:
                return false;
        }
   }

    bool FaultMonitor::CheckFault( uint_fast8_t flagID )
    {
        // NOTE: ALL cases MUST `return` a value - and there is deliberately NO default!
        switch ( (AVX3Types::XIUExternalInterfaceFaultFlagID)flagID )
        {
            // ===== Critical Faults =====

            // Infrastructure
            case AVX3Types::XIUExternalInterfaceFaultFlagID::NonVolatileFileSystem:
            {
                HamJet::DataAccess::FileSystem* pfileSystem = HamJet::DataAccess::FileSystemManager::NVFileSystem();
                _DEBUG_ASSERT_( pfileSystem != nullptr );

                bool fault = ( pfileSystem == nullptr ) ||
                             ( pfileSystem->Status() != ErrorNo::ErrorOK );
                return fault;
            }

            // ===== Non-Critical Faults =====

            // PENDING: NCF: Not providing any hysteresis or 'leaky buckets'

            case AVX3Types::XIUExternalInterfaceFaultFlagID::UnitMaturity:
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
            case AVX3Types::XIUExternalInterfaceFaultFlagID::PowerInternal5VX:
            {
                HJTypes::Discrete power5VXOK = XIUxiPowerMonitor::Power5VXOK();
                return ( ( power5VXOK == HJTypes::Discrete::Off ) || ( power5VXOK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::XIUExternalInterfaceFaultFlagID::PowerInternal5VA:
            {
                HJTypes::Discrete power5VAOK = XIUxiPowerMonitor::Power5VAOK();
                return ( ( power5VAOK == HJTypes::Discrete::Off ) || ( power5VAOK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::XIUExternalInterfaceFaultFlagID::PowerInternal5VB:
            {
                HJTypes::Discrete power5VBOK = XIUxiPowerMonitor::Power5VBOK();
                return ( ( power5VBOK == HJTypes::Discrete::Off ) || ( power5VBOK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::XIUExternalInterfaceFaultFlagID::PowerInternal3V3:
            {
                HJTypes::Discrete power3V3OK = XIUxiPowerMonitor::Power3V3OK();
                return ( ( power3V3OK == HJTypes::Discrete::Off ) || ( power3V3OK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::XIUExternalInterfaceFaultFlagID::PowerMonitorCalibration:
            {
                return ( XIUxiPowerMonitor::Status == ErrorNo::ErrorInvalid );
            }
            case AVX3Types::XIUExternalInterfaceFaultFlagID::LeaderCommunication:
            {
                return FaultMonitor::LeaderIsMissing();
            }
            case AVX3Types::XIUExternalInterfaceFaultFlagID::CANExternalBus:
            {
                if ( XIUExternalInterfaceParameters::IBSIsFitted() )
                {
                    CANDriver* pcanDriver = HAL::CANPort( HWMap::CANPort::NMEA2000 );
                    return ( pcanDriver != nullptr ) ? pcanDriver->HasFault() : false;
                }
                else
                {
                    return false;
                }
            }
            case AVX3Types::XIUExternalInterfaceFaultFlagID::XIUBusGuardian0Link:
            {
                CANDriver* pcanDriver = HAL::CANPort( HWMap::CANPort::MainBMicroLink );
                return ( pcanDriver != nullptr ) ? pcanDriver->HasFault() : true;
            }
            case AVX3Types::XIUExternalInterfaceFaultFlagID::XIUBusGuardian1Link:
            {
                CANDriver* pcanDriver = HAL::CANPort( HWMap::CANPort::MainAMicroLink );
                return ( pcanDriver != nullptr ) ? pcanDriver->HasFault() : true;
            }
            case AVX3Types::XIUExternalInterfaceFaultFlagID::ApplicationEnvironment:
            {
                return ( !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidData( &XIUxiEnvironmentHardwareTable::Get()->Header ) ||
                         !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidFormat( &XIUxiEnvironmentHardwareTable::Get()->Header, XIUxiEnvironmentHardwareTable::FormatMajor ) ||
                         !NodeIdentity::EnvironmentIdentityTableIsValid() );
            }
            case AVX3Types::XIUExternalInterfaceFaultFlagID::LoadedApplication:
            {
                return ( !NodeIdentity::BootHeaderIsValid() ||
                         !NodeIdentity::AppHeaderIsValid() ||
                         !NodeIdentity::PackageRecordIsValid() );
            }
            case AVX3Types::XIUExternalInterfaceFaultFlagID::NodeRecordVersion:
            {
                return XIUExternalInterface::NodeRecordVersionFaultIsPresent();
            }
            case AVX3Types::XIUExternalInterfaceFaultFlagID::NodeRecordContent:
            {
                return XIUExternalInterface::NodeRecordContentFaultIsPresent();
            }
            case AVX3Types::XIUExternalInterfaceFaultFlagID::SourceRedundancy:
            {
                return XIUModelManager::Exists() && XIUModelManager::GetInstance()->LostRedundancy();
            }
            case AVX3Types::XIUExternalInterfaceFaultFlagID::SourceFunctionality:
            {
                return XIUModelManager::Exists() && XIUModelManager::GetInstance()->LostFunctionality();
            }
            case AVX3Types::XIUExternalInterfaceFaultFlagID::IlluminationControlInterface:
            {
                // PENDING: This is the check when ExternalIllumincationControl is supported
                //if ( ( XIUExternalInterface::NodeRecordExists() ) &&
                //     ( XIUExternalInterface::Configuration()->Local.ExternalIlluminationControlIsFitted ) )
                if ( false )
                {
                    HJTypes::Discrete power5VIlluminationInputOK = XIUxiPowerMonitor::Power5VIlluminationInputOK();

                    HJTypes::Discrete power5VIlluminationReferenceOK = XIUxiPowerMonitor::Power5VIlluminationReferenceOK();

                    return ( ( power5VIlluminationInputOK == HJTypes::Discrete::Off ) ||
                             ( power5VIlluminationInputOK == HJTypes::Discrete::Error ) ||
                             ( power5VIlluminationReferenceOK == HJTypes::Discrete::Off ) ||
                             ( power5VIlluminationReferenceOK == HJTypes::Discrete::Error ) );
                }
                else
                {
                    return false;
                }
            }
            case AVX3Types::XIUExternalInterfaceFaultFlagID::IlluminationControlVoltageDevice:
            {
                // PENDING: This is the check when ExternalIllumincationControl is supported
                //if ( ( XIUExternalInterface::NodeRecordExists() ) &&
                //     ( XIUExternalInterface::Configuration()->Local.ExternalIlluminationControlIsFitted ) )
                if ( false )
                {
                    ADCDriver* padcDriver = HAL::ADCPort( HWMap::ADCPort::ILLUM );
                    return ( padcDriver != nullptr ) ? ( ( padcDriver->Status() != ErrorOK ) && ( padcDriver->Status() != ErrorNotInitialised ) ) : false;
                }
                else
                {
                    return false;
                }
            }
            case HamJet::Types::AVX3Types::XIUExternalInterfaceFaultFlagID::InvalidHardwareTable:
            {
                bool invalidHWTable = false;

                // Only check for the fault if the Calibration and Population have initialised
                if ( XIUxiCalibration::Status != ErrorNotInitialised )
                {
                    invalidHWTable |= ( ( XIUxiCalibration::Status == ErrorInvalid ) || ( XIUxiCalibration::Status == ErrorVersion ) );
                }
                if ( XIUxiPopulation::Status != ErrorNotInitialised )
                {
                    invalidHWTable |= ( ( XIUxiPopulation::Status == ErrorInvalid ) || ( XIUxiPopulation::Status == ErrorVersion ) );
                }

                return invalidHWTable;
            }
            case AVX3Types::XIUExternalInterfaceFaultFlagID::SystemConstraintsExceeded:
            {
                return XIUExternalInterface::SystemConstraintsExceeded();
            }
            case AVX3Types::XIUExternalInterfaceFaultFlagID::ParameterKey:
            {
                // PENDING: CAP
                return false;
            }
            case AVX3Types::XIUExternalInterfaceFaultFlagID::NonVolatileStorageDevice:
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
            case AVX3Types::XIUExternalInterfaceFaultFlagID::Number:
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
