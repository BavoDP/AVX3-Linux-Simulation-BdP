/// XCIUControlInterface specific fault monitor.
///

// Includes
#include "FaultMonitor.h"
#include "XCIUControlInterface.h"
#include "XCIUControlInterfaceParameters.h"
#include "XCIUControlInterfaceModelManager.h"
#include "TransfluidSystemModelManager.h"
#include "XCPInputManager.h"
#include "XCPOutputManager.h"
#include "XCPAddressManager.h"
#include "Generated/HWMap.h"

#include "EIUethPowerMonitor.h"

#include "AVX3MemoryStructures/EIUethEnvironmentHardwareTable.h"
#include "AVX3Population/EIUethPopulation.h"
#include "AVX3Calibration/EIUethCalibration.h"
#include "HJIdentity/NodeIdentity.h"
#include "AVX3Types/Types.h"
#include "HJDataUtilities/Convert.h"
#include "HJTypes/Types.h"
#include "HJHAL/CANDriver.h"
#include "HJFileSystem/FileSystemManager.h"
#include "HJDataUtilities/Enum.h"

using namespace HamJet::Drivers;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::RTE;
using namespace HamJet::Structures::AVX3MemoryStructures;
using namespace HamJet::Characteristics::Identity;
using namespace HamJet::Characteristics::Population;
using namespace HamJet::Characteristics::Calibration;

namespace AVX3
{
    constexpr auto FaultIDCount = HamJet::Data::Utilities::Enum::Value( AVX3Types::XCIUControlInterfaceFaultFlagID::Number );
    static_assert( FaultIDCount <= FaultMonitor::MaximumFaultCount, "Too many Faults" );
    const uint8_t FaultMonitor::_TotalNumberOfFaults = FaultIDCount;

    bool FaultMonitor::FaultIsCritical( uint_fast8_t flagID )
    {
        switch ( (AVX3Types::XCIUControlInterfaceFaultFlagID)flagID )
        {
            // Infrastructure
            case AVX3Types::XCIUControlInterfaceFaultFlagID::NonVolatileFileSystem:
                return true;
            default:
                return false;
        }
    }

    bool FaultMonitor::CheckFault( uint_fast8_t flagID )
    {
        // NOTE: ALL cases MUST `return` a value - and there is deliberately NO default!
        switch ( (AVX3Types::XCIUControlInterfaceFaultFlagID)flagID )
        {
            // ===== Critical Faults =====

            // Infrastructure
            case AVX3Types::XCIUControlInterfaceFaultFlagID::NonVolatileFileSystem:
            {
                HamJet::DataAccess::FileSystem* pfileSystem = HamJet::DataAccess::FileSystemManager::NVFileSystem();
                _DEBUG_ASSERT_( pfileSystem != nullptr );

                bool fault = ( pfileSystem == nullptr ) ||
                             ( pfileSystem->Status() != ErrorNo::ErrorOK );
                return fault;
            }


            // ===== Non-Critical Faults =====

            // PENDING: NCF: Not providing any hysteresis or 'leaky buckets'

            case AVX3Types::XCIUControlInterfaceFaultFlagID::UnitMaturity:
            {
                if ((NodeIdentity::PackageVersion().Stage == VersionStage::ReleaseCandidate) ||
                    (NodeIdentity::PackageVersion().Stage == VersionStage::Release))
                {
                    return (NodeIdentity::UnitMaturity() != HJTypes::UnitMaturity::FieldReady);
                }
                else
                {
                    return false;
                }
            }
            // Not passing any arguments to the PowerXXXOK functions will mean it DOESN'T force a
            // read if the variable is invalid for faults that support this, as doing so for
            // all non-critical faults is too slow.
            case AVX3Types::XCIUControlInterfaceFaultFlagID::PowerInternal5V:
            {
                HJTypes::Discrete power5VEOK = EIUethPowerMonitor::Power5VEOK();
                return ((power5VEOK == HJTypes::Discrete::Off) || (power5VEOK == HJTypes::Discrete::Error));
            }
            case AVX3Types::XCIUControlInterfaceFaultFlagID::PowerInternal3V3:
            {
                HJTypes::Discrete power3V3OK = EIUethPowerMonitor::Power3V3OK();
                return ((power3V3OK == HJTypes::Discrete::Off) || (power3V3OK == HJTypes::Discrete::Error));
            }
            case AVX3Types::XCIUControlInterfaceFaultFlagID::PowerMonitorCalibration:
            {
                return (EIUethPowerMonitor::Status == ErrorNo::ErrorInvalid);
            }
            case AVX3Types::XCIUControlInterfaceFaultFlagID::LeaderCommunication:
            {
                return FaultMonitor::LeaderIsMissing();
            }
            case AVX3Types::XCIUControlInterfaceFaultFlagID::CAN1ExternalBus:
            {
                // PENDING: Provide a better mechanism to enable/disable the external CAN ports. Currently, ExternalHybrid
                //          vessels are hard-coded to use CAN2, and expect CAN1 to be disconnected. (see HLDM#811)
                bool isExternalHybrid = ( XCIUControlInterfaceParameters::PropulsionType() == VesselPropulsionType::ExternalHybrid );
                CANDriver* pcanDriver = HAL::CANPort( HWMap::CANPort::NMEA_A );
                return ( (pcanDriver != nullptr) && !isExternalHybrid ) ? pcanDriver->HasFault() : false;
            }
            case AVX3Types::XCIUControlInterfaceFaultFlagID::CAN2ExternalBus:
            {
                // PENDING: Provide a better mechanism to enable/disable the external CAN ports. Currently, ExternalHybrid
                //          vessels are hard-coded to use CAN2, and expect CAN1 to be disconnected. (see HLDM#811)
                bool isExternalHybrid = ( XCIUControlInterfaceParameters::PropulsionType() == VesselPropulsionType::ExternalHybrid );
                CANDriver* pcanDriver = HAL::CANPort( HWMap::CANPort::NMEA_B );
                return ( ( pcanDriver != nullptr ) && isExternalHybrid ) ? pcanDriver->HasFault() : false;
            }
            case AVX3Types::XCIUControlInterfaceFaultFlagID::XCIUBusGuardian0Link:
            {
                CANDriver* pcanDriver = HAL::CANPort( HWMap::CANPort::MainAMicroLink );
                return ( pcanDriver != nullptr ) ? pcanDriver->HasFault() : true;
            }
            case AVX3Types::XCIUControlInterfaceFaultFlagID::XCIUBusGuardian1Link:
            {
                CANDriver* pcanDriver = HAL::CANPort( HWMap::CANPort::MainBMicroLink );
                return ( pcanDriver != nullptr ) ? pcanDriver->HasFault() : true;
            }
            case AVX3Types::XCIUControlInterfaceFaultFlagID::ApplicationEnvironment:
            {
                return (!HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidData(&EIUethEnvironmentHardwareTable::Get()->Header) ||
                        !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidFormat(&EIUethEnvironmentHardwareTable::Get()->Header, EIUethEnvironmentHardwareTable::FormatMajor) ||
                        !NodeIdentity::EnvironmentIdentityTableIsValid());
            }
            case AVX3Types::XCIUControlInterfaceFaultFlagID::LoadedApplication:
            {
                return (!NodeIdentity::BootHeaderIsValid() ||
                        !NodeIdentity::AppHeaderIsValid() ||
                        !NodeIdentity::PackageRecordIsValid());
            }
            case AVX3Types::XCIUControlInterfaceFaultFlagID::NodeRecordVersion:
            {
                return XCIUControlInterface::NodeRecordVersionFaultIsPresent();
            }
            case AVX3Types::XCIUControlInterfaceFaultFlagID::NodeRecordContent:
            {
                return XCIUControlInterface::NodeRecordContentFaultIsPresent();
            }
            case AVX3Types::XCIUControlInterfaceFaultFlagID::SourceRedundancy:
            {
                return XCIUControlInterfaceModelManager::Exists() &&
                       XCIUControlInterfaceModelManager::Instance().LostRedundancy();
            }
            case AVX3Types::XCIUControlInterfaceFaultFlagID::SourceFunctionality:
            {
                return XCIUControlInterfaceModelManager::Exists() &&
                       XCIUControlInterfaceModelManager::Instance().LostFunctionality();
            }
            case AVX3Types::XCIUControlInterfaceFaultFlagID::TransfluidSourceFunctionality:
            {
                return TransfluidSystemModelManager::Exists() &&
                       TransfluidSystemModelManager::Instance().LostFunctionality();
            }
            case HamJet::Types::AVX3Types::XCIUControlInterfaceFaultFlagID::InvalidHardwareTable:
            {
                bool invalidHWTable = false;

                // Only check for the fault if the Calibration and Population have initialised
                if ( EIUethCalibration::Status != ErrorNotInitialised )
                {
                    invalidHWTable |= ( ( EIUethCalibration::Status == ErrorInvalid ) || ( EIUethCalibration::Status == ErrorVersion ) );
                }
                if ( EIUethPopulation::Status != ErrorNotInitialised )
                {
                    invalidHWTable |= ( ( EIUethPopulation::Status == ErrorInvalid ) || ( EIUethPopulation::Status == ErrorVersion ) );
                }

                return invalidHWTable;
            }
            case AVX3Types::XCIUControlInterfaceFaultFlagID::SystemConstraintsExceeded:
            {
                return XCIUControlInterface::SystemConstraintsExceeded() ||
                       ( TransfluidSystemModelManager::Exists() && TransfluidSystemModelManager::Instance().FailedToAcquire() );
            }
            case AVX3Types::XCIUControlInterfaceFaultFlagID::ExternalAddressClaimFailed:
            {
                return XCPAddressManager::AnyAddressClaimHasFailed();
            }
            case AVX3Types::XCIUControlInterfaceFaultFlagID::ExternalDemandTimeout:
            {
                // We only raise the "Demand Timeout" Fault if we are 'In-Control' (See #7795 - Comment 7 (http://hamctl/trac/ticket/7795#comment:7))
                // BUT we still raise the XCP-side "Demand Timeout" Flag regardless of the 'In-Control' State...
                return XCPOutputManager::XCIUIsInControl() && XCPInputManager::AnyControlSignalLost();
            }
            case AVX3Types::XCIUControlInterfaceFaultFlagID::ParameterKey:
            {
                // PENDING: CAP
                return false;
            }
            case AVX3Types::XCIUControlInterfaceFaultFlagID::NonVolatileStorageDevice:
            {
                HamJet::DataAccess::FileSystem* pfileSystem = HamJet::DataAccess::FileSystemManager::NVFileSystem();
                // Don't raise this fault if the FileSystem is nullptr - we raise the NonVolatileFileSystem fault in that case
                return ( pfileSystem != nullptr ) ? pfileSystem->HasDeviceFault() : false;
            }
            case AVX3Types::XCIUControlInterfaceFaultFlagID::TimeNotSet:
            {
                return !HAL::TimeIsValid();
            }

            // NOTE: There is NO default - this is to give compile-time warning of un-implemented Faults.
            // PENDING: For any Code-Gen enum types that have defined valid values from 0 to N, we can use `HamJet::Types::Count<T>()` to
            // find out the count, still at compile time, without needing to put extra values in the enum.
            // Removing `Number` from all Fault Flag IDs and using `Count<>()` instead would mean not needing this dummy case.
            // It would only require the Types changes; changes to Fault Monitor code; and the implementation of a `Count<>()` equivalent
            // in C# for use in `HamJet.Models.SystemModels.AVX3.Faults.FaultFlagIdCount`.
            case AVX3Types::XCIUControlInterfaceFaultFlagID::Number:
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
