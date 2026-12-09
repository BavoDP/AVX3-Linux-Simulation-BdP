/// ESIUControlInterface specific fault monitor.
///

// Includes
#include "FaultMonitor.h"
#include "CorvusESSModelManager.h"
#include "ElectricalSystemDirector.h"
#include "ElectricalSystemModelDirector.h"
#include "ESIUControlInterface.h"
#include "ESIUControlInterfaceParameters.h"
#include "ESIUControlInterfaceModelManager.h"
#include "EnergyStorageSystemDirector.h"
#include "Generated/HWMap.h"

#include "EIUethPowerMonitor.h"

#include "AVX3MemoryStructures/EIUethEnvironmentHardwareTable.h"
#include "AVX3Population/EIUethPopulation.h"
#include "AVX3Calibration/EIUethCalibration.h"
#include "HJInternetComms/InternetStack.h"
#include "HJIdentity/NodeIdentity.h"
#include "AVX3Types/Types.h"
#include "HJDataUtilities/Convert.h"
#include "HJTypes/Types.h"
#include "HJHAL/CANDriver.h"
#include "HamRTime/Utilities/LeakyBucket.h"
#include "HJFileSystem/FileSystemManager.h"

using namespace HamJet::Comms::Internet;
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
    constexpr auto FaultIDCount = HamJet::Data::Utilities::Enum::Value( AVX3Types::ESIUControlInterfaceFaultFlagID::Number );
    static_assert(FaultIDCount <= FaultMonitor::MaximumFaultCount, "Too many Faults");
    const uint8_t FaultMonitor::_TotalNumberOfFaults = FaultIDCount;

    bool FaultMonitor::FaultIsCritical( uint_fast8_t flagID )
    {
        switch ( (AVX3Types::ESIUControlInterfaceFaultFlagID)flagID )
        {
            // Infrastructure
        case AVX3Types::ESIUControlInterfaceFaultFlagID::NonVolatileFileSystem:
            return true;
        default:
            return false;
        }

        // PENDING: ask Systems or Hardware to define a list of Critical Faults!
    }

    bool FaultMonitor::CheckFault( uint_fast8_t flagID )
    {
        // NOTE: ALL cases MUST `return` a value - and there is deliberately NO default!
        switch ( (AVX3Types::ESIUControlInterfaceFaultFlagID)flagID )
        {
            // ===== Critical Faults =====

            // Infrastructure
            case AVX3Types::ESIUControlInterfaceFaultFlagID::NonVolatileFileSystem:
            {
                HamJet::DataAccess::FileSystem* pfileSystem = HamJet::DataAccess::FileSystemManager::NVFileSystem();
                _DEBUG_ASSERT_( pfileSystem != nullptr );

                bool fault = (pfileSystem == nullptr) ||
                    (pfileSystem->Status() != ErrorNo::ErrorOK);
                return fault;
            }

            // ===== Non-Critical Faults =====

            case AVX3Types::ESIUControlInterfaceFaultFlagID::UnitMaturity:
            {
                if ( (NodeIdentity::PackageVersion().Stage == VersionStage::ReleaseCandidate) ||
                    (NodeIdentity::PackageVersion().Stage == VersionStage::Release) )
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
            case AVX3Types::ESIUControlInterfaceFaultFlagID::PowerInternal5V:
            {
                HJTypes::Discrete power5VEOK = EIUethPowerMonitor::Power5VEOK();
                return ((power5VEOK == HJTypes::Discrete::Off) || (power5VEOK == HJTypes::Discrete::Error));
            }
            case AVX3Types::ESIUControlInterfaceFaultFlagID::PowerInternal3V3:
            {
                HJTypes::Discrete power3V3OK = EIUethPowerMonitor::Power3V3OK();
                return ((power3V3OK == HJTypes::Discrete::Off) || (power3V3OK == HJTypes::Discrete::Error));
            }
            case AVX3Types::ESIUControlInterfaceFaultFlagID::PowerMonitorCalibration:
            {
                return (EIUethPowerMonitor::Status == ErrorNo::ErrorInvalid);
            }
            case AVX3Types::ESIUControlInterfaceFaultFlagID::LeaderCommunication:
            {
                return FaultMonitor::LeaderIsMissing();
            }
            case AVX3Types::ESIUControlInterfaceFaultFlagID::ControlInterfacePeer:
            {
                // PENDING - FBA2
                return false;
            }
            case AVX3Types::ESIUControlInterfaceFaultFlagID::CANNMEAABus:
            {
                CANDriver* pcanDriver = HAL::CANPort( HWMap::CANPort::NMEA_A );
                return (pcanDriver != nullptr) ? pcanDriver->HasFault() : false;
            }
            case AVX3Types::ESIUControlInterfaceFaultFlagID::CANNMEABBus:
            {
                CANDriver* pcanDriver = HAL::CANPort( HWMap::CANPort::NMEA_B );
                return (pcanDriver != nullptr) ? pcanDriver->HasFault() : false;
            }
            case AVX3Types::ESIUControlInterfaceFaultFlagID::ESIUBusGuardian0Link:
            {
                CANDriver* pcanDriver = HAL::CANPort( HWMap::CANPort::MainAMicroLink );
                return (pcanDriver != nullptr) ? pcanDriver->HasFault() : true;
            }
            case AVX3Types::ESIUControlInterfaceFaultFlagID::ESIUBusGuardian1Link:
            {
                CANDriver* pcanDriver = HAL::CANPort( HWMap::CANPort::MainBMicroLink );
                return (pcanDriver != nullptr) ? pcanDriver->HasFault() : true;
            }
            case AVX3Types::ESIUControlInterfaceFaultFlagID::ApplicationEnvironment:
            {
                return (!HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidData( &EIUethEnvironmentHardwareTable::Get()->Header ) ||
                    !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidFormat( &EIUethEnvironmentHardwareTable::Get()->Header,
                        EIUethEnvironmentHardwareTable::FormatMajor ) ||
                    !NodeIdentity::EnvironmentIdentityTableIsValid());
            }
            case AVX3Types::ESIUControlInterfaceFaultFlagID::LoadedApplication:
            {
                return (!NodeIdentity::BootHeaderIsValid() ||
                    !NodeIdentity::AppHeaderIsValid() ||
                    !NodeIdentity::PackageRecordIsValid());
            }
            case AVX3Types::ESIUControlInterfaceFaultFlagID::NodeRecordVersion:
            {
                return ESIUControlInterface::NodeRecordVersionFaultIsPresent();
            }
            case AVX3Types::ESIUControlInterfaceFaultFlagID::NodeRecordContent:
            {
                return ESIUControlInterface::NodeRecordContentFaultIsPresent();
            }
            case AVX3Types::ESIUControlInterfaceFaultFlagID::SourceRedundancy:
            {
                return ESIUControlInterfaceModelManager::GetInstance()->LostRedundancy();
            }
            case AVX3Types::ESIUControlInterfaceFaultFlagID::SourceFunctionality:
            {
                return ESIUControlInterfaceModelManager::GetInstance()->LostFunctionality();
            }
            case AVX3Types::ESIUControlInterfaceFaultFlagID::InvalidHardwareTable:
            {
                bool invalidHWTable = false;

                // Only check for the fault if the Calibration and Population have initialised
                if ( EIUethCalibration::Status != ErrorNotInitialised )
                {
                    invalidHWTable |= ((EIUethCalibration::Status == ErrorInvalid) || (EIUethCalibration::Status == ErrorVersion));
                }
                if ( EIUethPopulation::Status != ErrorNotInitialised )
                {
                    invalidHWTable |= ((EIUethPopulation::Status == ErrorInvalid) || (EIUethPopulation::Status == ErrorVersion));
                }

                return invalidHWTable;
            }
            case AVX3Types::ESIUControlInterfaceFaultFlagID::EthernetDevice:
            {
                // Mask Ethernet device faults if the stack has been disabled
                return (!InternetStack::IsDisabled()) && HAL::EthernetPortDiagnostics( HWMap::EthernetPort::ETH ).HasDeviceFault();
            }
            case AVX3Types::ESIUControlInterfaceFaultFlagID::EthernetLink:
            {
                // Mask Ethernet device faults if the stack has been disabled
                return (!InternetStack::IsDisabled()) && !HAL::EthernetPortDiagnostics( HWMap::EthernetPort::ETH ).LinkIsUp();
            }
            case AVX3Types::ESIUControlInterfaceFaultFlagID::EthernetCommunication:
            {
                // Mask Ethernet device faults if the stack has been disabled
                return (!InternetStack::IsDisabled()) && HAL::EthernetPortDiagnostics( HWMap::EthernetPort::ETH ).HasCommunicationsFault();
            }
            case AVX3Types::ESIUControlInterfaceFaultFlagID::ECSModbusConnection:
            {
                return ElectricalSystemModelDirector::ECSModbusConnectionFault();
            }
            case AVX3Types::ESIUControlInterfaceFaultFlagID::ECSModbusCommunication:
            {
                return ElectricalSystemModelDirector::ECSModbusCommunicationFault();
            }
            case AVX3Types::ESIUControlInterfaceFaultFlagID::ECSTimeout:
            {
                return ElectricalSystemDirector::Exists() ?
                    ElectricalSystemDirector::Instance().ECSTimeout() :
                    false;
            }
            case AVX3Types::ESIUControlInterfaceFaultFlagID::BSCModbusConnection:
            {
                return CorvusESSModelManager::Instance().AnyInterfaceConnectionStatusIs( CorvusESSModelManager::InterfaceStatus::LostFunctionality );
            }
            case AVX3Types::ESIUControlInterfaceFaultFlagID::BSCModbusCommunication:
            {
                return CorvusESSModelManager::Instance().AnyInterfaceCommunicationStatusIs( CorvusESSModelManager::InterfaceStatus::LostFunctionality );
            }
            case AVX3Types::ESIUControlInterfaceFaultFlagID::SystemConstraintsExceeded:
            {
                return ESIUControlInterface::SystemConstraintsExceeded();
            }
            case AVX3Types::ESIUControlInterfaceFaultFlagID::DCLinkVoltageLowWarning:
            {
                // Apply some filtering here because when we go to Off the DC-Link voltage may drop
                // before we've read enough registers to decide that we don't expect voltage
                // Fault after 3.2s, heal immediately
                static HamJet::RTE::Utilities::SimpleLeakyBucket faultTracker( 8, 255 );
                return ElectricalSystemDirector::Exists() ?
                    faultTracker.Update( ElectricalSystemDirector::Instance().DCLinkLowVoltageWarningIsPresent() ) :
                    false;
            }
            case AVX3Types::ESIUControlInterfaceFaultFlagID::DCLinkVoltageLow:
            {
                // Apply some filtering here because when we go to Off the DC-Link voltage may drop
                // before we've read enough registers to decide that we don't expect voltage
                // Fault after 3.2s, heal immediately
                static HamJet::RTE::Utilities::SimpleLeakyBucket faultTracker( 8, 255 );
                return ElectricalSystemDirector::Exists() ?
                    faultTracker.Update( ElectricalSystemDirector::Instance().DCLinkLowVoltageIsPresent() ) :
                    false;
            }
            case AVX3Types::ESIUControlInterfaceFaultFlagID::DCLinkVoltageHighWarning:
            {
                // No leaky buckets needed here - if we EVER see the DC-Link voltage too high that's a fault!
                return ElectricalSystemDirector::Exists() ?
                    ElectricalSystemDirector::Instance().DCLinkHighVoltageWarningIsPresent() :
                    false;
            }
            case AVX3Types::ESIUControlInterfaceFaultFlagID::DCLinkVoltageHigh:
            {
                // No leaky buckets needed here - if we EVER see the DC-Link voltage too high that's a fault!
                return ElectricalSystemDirector::Exists() ?
                    ElectricalSystemDirector::Instance().DCLinkHighVoltageIsPresent() :
                    false;
            }
            case AVX3Types::ESIUControlInterfaceFaultFlagID::DCLinkVoltageMeasurement:
            {
                // Apply filtering for transient conditions like communication loss
                // before we've read enough registers to decide that we don't expect voltage measurement
                // Fault after 3.2s, heal immediately
                // #10456 (http://hamctl/trac/ticket/10456)
                static HamJet::RTE::Utilities::SimpleLeakyBucket faultTracker( 8, 255 );
                return ElectricalSystemDirector::Exists() ?
                    faultTracker.Update( ElectricalSystemDirector::Instance().DCLinkVoltageMeasurementFaultIsPresent() ) :
                    false;
            }
            case AVX3Types::ESIUControlInterfaceFaultFlagID::ParameterKey:
            {
                // PENDING: CAP
                return false;
            }
            case AVX3Types::ESIUControlInterfaceFaultFlagID::ECSDataConnection:
            {
                switch ( ElectricalSystemDirector::ExternalCommunicationInterface() )
                {
                case ExternalSystemInterface::Ethernet:
                {
                    // Equivalent to ( EthernetDevice || EthernetLink ) Faults
                    const auto& ethernet = HAL::EthernetPortDiagnostics( HWMap::EthernetPort::ETH );
                    return ethernet.HasDeviceFault() || !ethernet.LinkIsUp();
                }
                case ExternalSystemInterface::CAN_NMEA_A:
                {
                    // Equivalent to CANNMEAABus Fault
                    const auto* pcanDriver = HAL::CANPort( HWMap::CANPort::NMEA_A );
                    return (pcanDriver != nullptr) ? pcanDriver->HasFault() : false;
                }
                case ExternalSystemInterface::None:
                default:
                    return false;
                }
            }
            case AVX3Types::ESIUControlInterfaceFaultFlagID::BSCDataConnection:
            {
                switch ( EnergyStorageSystemDirector::ExternalCommunicationInterface() )
                {
                case ExternalSystemInterface::Ethernet:
                {
                    // Equivalent to ( EthernetDevice || EthernetLink ) Faults
                    const auto& ethernet = HAL::EthernetPortDiagnostics( HWMap::EthernetPort::ETH );
                    return ethernet.HasDeviceFault() || !ethernet.LinkIsUp();
                }
                case ExternalSystemInterface::CAN_NMEA_A:
                {
                    // Equivalent to CANNMEAABus Fault
                    const auto* pcanDriver = HAL::CANPort( HWMap::CANPort::NMEA_A );
                    return (pcanDriver != nullptr) ? pcanDriver->HasFault() : false;
                }
                case ExternalSystemInterface::None:
                default:
                    return false;
                }
            }
            case AVX3Types::ESIUControlInterfaceFaultFlagID::ECSEthernetCommunication:
            {
                // Equivalent to EthernetCommunication Fault, but only raised if the ECS is using the Ethernet interface
                return (ElectricalSystemDirector::ExternalCommunicationInterface() == ExternalSystemInterface::Ethernet) &&
                    HAL::EthernetPortDiagnostics( HWMap::EthernetPort::ETH ).HasCommunicationsFault();
            }
            case AVX3Types::ESIUControlInterfaceFaultFlagID::BSCEthernetCommunication:
            {
                // Equivalent to EthernetCommunication Fault, but only raised if the BSC is using the Ethernet interface
                return (EnergyStorageSystemDirector::ExternalCommunicationInterface() == ExternalSystemInterface::Ethernet) &&
                    HAL::EthernetPortDiagnostics( HWMap::EthernetPort::ETH ).HasCommunicationsFault();
            }
            case AVX3Types::ESIUControlInterfaceFaultFlagID::NonVolatileStorageDevice:
            {
                HamJet::DataAccess::FileSystem* pfileSystem = HamJet::DataAccess::FileSystemManager::NVFileSystem();
                // Don't raise this fault if the FileSystem is nullptr - we raise the NonVolatileFileSystem fault in that case
                return (pfileSystem != nullptr) ? pfileSystem->HasDeviceFault() : false;
            }
            case AVX3Types::ESIUControlInterfaceFaultFlagID::BSCTimeout:
            {
                return CorvusESSModelManager::Instance().AnyInterfaceBSCStatusIs( CorvusESSModelManager::InterfaceStatus::LostFunctionality );
            }
            case AVX3Types::ESIUControlInterfaceFaultFlagID::BSCModbusConnectionRedundancy:
            {
                return CorvusESSModelManager::Instance().AnyInterfaceConnectionStatusIs( CorvusESSModelManager::InterfaceStatus::LostRedundancy );
            }
            case AVX3Types::ESIUControlInterfaceFaultFlagID::BSCModbusCommunicationRedundancy:
            {
                return CorvusESSModelManager::Instance().AnyInterfaceCommunicationStatusIs( CorvusESSModelManager::InterfaceStatus::LostRedundancy );
            }
            case AVX3Types::ESIUControlInterfaceFaultFlagID::BSCRedundancyTimeout:
            {
                return CorvusESSModelManager::Instance().AnyInterfaceBSCStatusIs( CorvusESSModelManager::InterfaceStatus::LostRedundancy );
            }
            case AVX3Types::ESIUControlInterfaceFaultFlagID::ECSModbusConnectionIntermittent:
            {
                return ElectricalSystemModelDirector::ECSModbusConnectionIntermittentFault();
            }
            case AVX3Types::ESIUControlInterfaceFaultFlagID::BSCModbusConnectionIntermittent:
            {
                return CorvusESSModelManager::Instance().AnyInterfaceConnectionReliabilityStatusIs( CorvusESSModelManager::InterfaceStatus::LostFunctionality );
            }
            case AVX3Types::ESIUControlInterfaceFaultFlagID::BSCModbusConnectionRedundancyIntermittent:
            {
                return CorvusESSModelManager::Instance().AnyInterfaceConnectionReliabilityStatusIs( CorvusESSModelManager::InterfaceStatus::LostRedundancy );
            }
            // NOTE: There is NO default - this is to give compile-time warning of un-implemented Faults.
            // PENDING: For any Code-Gen enum types that have defined valid values from 0 to N, we can use `HamJet::Types::Count<T>()` to
            // find out the count, still at compile time, without needing to put extra values in the enum.
            // Removing `Number` from all Fault Flag IDs and using `Count<>()` instead would mean not needing this dummy case.
            // It would only require the Types changes; changes to Fault Monitor code; and the implementation of a `Count<>()` equivalent
            // in C# for use in `HamJet.Models.SystemModels.AVX3.Faults.FaultFlagIdCount`.
            case AVX3Types::ESIUControlInterfaceFaultFlagID::Number:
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
