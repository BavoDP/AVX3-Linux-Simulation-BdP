/// HRIURemoteInterface specific fault monitor.
///

// Includes
#include "FaultMonitor.h"
#include "HRIURemoteInterface.h"
#include "RemoteInterfaceManager.h"
#include "AxisMonitor.h"
#include "AVX3MemoryStructures/HRIUmainEnvironmentHardwareTable.h"
#include "AVX3Population/HRIUmainPopulation.h"
#include "AVX3Calibration/HRIUmainCalibration.h"
#include "HJIdentity/NodeIdentity.h"
#include "HRIUmainPowerMonitor.h"
#include "HRUModelManager.h"
#include "HJHAL/CANDriver.h"
#include "HJFileSystem/FileSystemManager.h"
#include "Generated/HWMap.h"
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
    constexpr auto FaultIDCount = HamJet::Data::Utilities::Enum::Value( AVX3Types::HRIURemoteInterfaceFaultFlagID::Number );
    static_assert( FaultIDCount <= FaultMonitor::MaximumFaultCount, "Too many Faults" );
    const uint8_t FaultMonitor::_TotalNumberOfFaults = FaultIDCount;

    bool FaultMonitor::FaultIsCritical( uint_fast8_t flagID )
    {
        switch ( (AVX3Types::HRIURemoteInterfaceFaultFlagID)flagID )
        {
            // Infrastructure
            case AVX3Types::HRIURemoteInterfaceFaultFlagID::NonVolatileFileSystem:
                return true;
            default:
                return false;
        }
    }

    bool FaultMonitor::CheckFault( uint_fast8_t flagID )
    {
        // NOTE: ALL cases MUST `return` a value - and there is deliberately NO default!
        switch ( (AVX3Types::HRIURemoteInterfaceFaultFlagID)flagID )
        {
            // ===== Critical Faults =====

            // Infrastructure
            case AVX3Types::HRIURemoteInterfaceFaultFlagID::NonVolatileFileSystem:
            {
                HamJet::DataAccess::FileSystem* pfileSystem = HamJet::DataAccess::FileSystemManager::NVFileSystem();
                _DEBUG_ASSERT_( pfileSystem != nullptr );

                bool fault = ( pfileSystem == nullptr ) ||
                             ( pfileSystem->Status() != ErrorNo::ErrorOK );
                return fault;
            }

            // ===== Non-Critical Faults =====

            // PENDING: NCF: Not providing any hysteresis or 'leaky buckets'

            case AVX3Types::HRIURemoteInterfaceFaultFlagID::UnitMaturity:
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
            case AVX3Types::HRIURemoteInterfaceFaultFlagID::PowerInput48V:
            {
                HJTypes::Discrete power48VOK = HRIUmainPowerMonitor::Power48VOK();
                return ((power48VOK == HJTypes::Discrete::Off) || (power48VOK == HJTypes::Discrete::Error));
            }
            case AVX3Types::HRIURemoteInterfaceFaultFlagID::PowerInternal5V:
            {
                HJTypes::Discrete power5VOK = HRIUmainPowerMonitor::Power5VOK();
                return ((power5VOK == HJTypes::Discrete::Off) || (power5VOK == HJTypes::Discrete::Error));
            }
            case AVX3Types::HRIURemoteInterfaceFaultFlagID::PowerInternal3V3:
            {
                HJTypes::Discrete power3V3OK = HRIUmainPowerMonitor::Power3V3OK();
                return ( ( power3V3OK == HJTypes::Discrete::Off ) || ( power3V3OK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::HRIURemoteInterfaceFaultFlagID::PowerMonitorCalibration:
            {
                return (HRIUmainPowerMonitor::Status == ErrorNo::ErrorInvalid);
            }
            case AVX3Types::HRIURemoteInterfaceFaultFlagID::LeaderCommunication:
            {
                return FaultMonitor::LeaderIsMissing();
            }
            case AVX3Types::HRIURemoteInterfaceFaultFlagID::CANCrossBus:
            {
                CANDriver* pcanDriver = HAL::CANPort(HWMap::CANPort::Cross);
                return (pcanDriver != nullptr) ? pcanDriver->HasFault() : false;
            }
            case AVX3Types::HRIURemoteInterfaceFaultFlagID::CANHandheldRemoteBus:
            {
                CANDriver* pcanDriver = HAL::CANPort(HWMap::CANPort::HandheldRemote);
                return (pcanDriver != nullptr) ? pcanDriver->HasFault() : false;
            }
            case AVX3Types::HRIURemoteInterfaceFaultFlagID::ApplicationEnvironment:
            {
                auto* ptable = HRIUmainEnvironmentHardwareTable::Get();
                return (!HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidData(&ptable->Header) ||
                        !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidFormat(&ptable->Header, HRIUmainEnvironmentHardwareTable::FormatMajor) ||
                        !NodeIdentity::EnvironmentIdentityTableIsValid());
            }
            case AVX3Types::HRIURemoteInterfaceFaultFlagID::LoadedApplication:
            {
                return (!NodeIdentity::BootHeaderIsValid() ||
                        !NodeIdentity::AppHeaderIsValid() ||
                        !NodeIdentity::PackageRecordIsValid());
            }
            case AVX3Types::HRIURemoteInterfaceFaultFlagID::NodeRecordVersion:
            {
                return HRIURemoteInterface::NodeRecordVersionFaultIsPresent();
            }
            case AVX3Types::HRIURemoteInterfaceFaultFlagID::NodeRecordContent:
            {
                return HRIURemoteInterface::NodeRecordContentFaultIsPresent();
            }
            //
            // The HRIURemoteInterface is a Single Network Node so has no SourceRedundancy Fault
            //
            case AVX3Types::HRIURemoteInterfaceFaultFlagID::SourceFunctionality:
            {
                return HRUModelManager::GetInstance()->LostFunctionality();
            }
            case AVX3Types::HRIURemoteInterfaceFaultFlagID::FailsafeDisconnected:
            {
                return ( !RemoteInterfaceManager::IsInControl() && RemoteInterfaceManager::DeadmanSwitchDisconnected() );
            }
            /// Different fault raised based on in control as a different alarm is used
            case AVX3Types::HRIURemoteInterfaceFaultFlagID::InControlFailsafeDisconnected:
            {
                return ( RemoteInterfaceManager::IsInControl() && RemoteInterfaceManager::DeadmanSwitchDisconnected() );
            }
            case AVX3Types::HRIURemoteInterfaceFaultFlagID::RemoteJoystickComms:
            {
                return !RemoteInterfaceManager::CommsIsOK();
            }
            case AVX3Types::HRIURemoteInterfaceFaultFlagID::InControlRemoteJoystick:
            {
                return ( RemoteInterfaceManager::IsInControl() && !RemoteInterfaceManager::CommsIsOK() );
            }
            case AVX3Types::HRIURemoteInterfaceFaultFlagID::Axis0:
            {
                return !AxisMonitor::AxisIsOK( 0 );
            }
            case AVX3Types::HRIURemoteInterfaceFaultFlagID::Axis1:
            {
                return !AxisMonitor::AxisIsOK( 1 );
            }
            case AVX3Types::HRIURemoteInterfaceFaultFlagID::Axis2:
            {
                return !AxisMonitor::AxisIsOK( 2 );
            }
            case AVX3Types::HRIURemoteInterfaceFaultFlagID::TakeControlButton:
            {
                return !RemoteInterfaceManager::ButtonIsOk( Button::Function::TakeControl );
            }
            case AVX3Types::HRIURemoteInterfaceFaultFlagID::VirtualAnchorButton:
            {
                return !RemoteInterfaceManager::ButtonIsOk( Button::Function::VirtualAnchorToggle );
            }
            case AVX3Types::HRIURemoteInterfaceFaultFlagID::StationKeepingButton:
            {
                return !RemoteInterfaceManager::ButtonIsOk( Button::Function::StationKeepingToggle );
            }
            case AVX3Types::HRIURemoteInterfaceFaultFlagID::InvalidHardwareTable:
            {
                bool invalidHWTable = false;

                // Only check for the fault if the Calibration and Population have initialised
                if ( HRIUmainCalibration::Status != ErrorNotInitialised )
                {
                    invalidHWTable |= ((HRIUmainCalibration::Status == ErrorInvalid) || (HRIUmainCalibration::Status == ErrorVersion));
                }
                if ( HRIUmainPopulation::Status != ErrorNotInitialised )
                {
                    invalidHWTable |= ((HRIUmainPopulation::Status == ErrorInvalid) || (HRIUmainPopulation::Status == ErrorVersion));
                }

                return invalidHWTable;
            }
            case AVX3Types::HRIURemoteInterfaceFaultFlagID::SystemConstraintsExceeded:
            {
                return HRIURemoteInterface::SystemConstraintsExceeded();
            }
            case AVX3Types::HRIURemoteInterfaceFaultFlagID::ParameterKey:
            {
                // PENDING: CAP
                return false;
            }
            case AVX3Types::HRIURemoteInterfaceFaultFlagID::NonVolatileStorageDevice:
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
            case AVX3Types::HRIURemoteInterfaceFaultFlagID::Number:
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
