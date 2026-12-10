/// PCUPropulsionLine-v2 specific fault monitor.
///

// Includes
#include "FaultMonitor.h"
#include "ThrottleManager.h"
#include "ThrottleBiasManager.h"
#include "GearboxManager.h"
#include "ShaftBrakeManager.h"
#include "FeedbackManager.h"
#include "PCUPropulsionLine.h"
#include "PCUPropulsionLineParameters.h"
#include "PCUPropulsionLineUnitMonitor.h"
#include "LeadershipManager.h"
#include "MuxManager.h"
#include "Generated/HWMap.h"
#include "AVX3MemoryStructures/PCUmainV2EnvironmentHardwareTable.h"
#include "AVX3Population/PCUmainV2Population.h"
#include "AVX3Calibration/PCUmainV2Calibration.h"
#include "HJIdentity/NodeIdentity.h"
#include "PCUmainPowerMonitor.h"
#include "PropulsionLineModelManager.h"
#include "AVX3Types/Types.h"
#include "HJHAL/ADCDriver.h"
#include "HJHAL/CANDriver.h"
#include "HJFileSystem/FileSystemManager.h"
#include "JetModelManager.h"
#include "EngineStateManager.h"
#include "Utilities.h"
#include "HJTypes/Utilities.h"
#include "Context.h"

using namespace HamJet::Drivers;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::HJTypes::Utilities;
using namespace HamJet::RTE;
using namespace HamJet::Structures::AVX3MemoryStructures;
using namespace HamJet::Characteristics::Identity;
using namespace HamJet::Characteristics::Population;
using namespace HamJet::Characteristics::Calibration;

namespace AVX3
{
    constexpr auto FaultIDCount = HamJet::Data::Utilities::Enum::Value( AVX3Types::PCUPropulsionLineFaultFlagID::Number );
    static_assert( FaultIDCount <= FaultMonitor::MaximumFaultCount, "Too many Faults" );
    const uint8_t FaultMonitor::_TotalNumberOfFaults = FaultIDCount;

    bool FaultMonitor::FaultIsCritical( uint_fast8_t flagID )
    {
        switch ( (AVX3Types::PCUPropulsionLineFaultFlagID)flagID )
        {
            // Infrastructure
            case AVX3Types::PCUPropulsionLineFaultFlagID::NonVolatileFileSystem:
                return true;
            default:
                return false;
        }
    }

    bool FaultMonitor::CheckFault( uint_fast8_t flagID )
    {
        // NOTE: ALL cases MUST `return` a value - and there is deliberately NO default!
        switch ( (AVX3Types::PCUPropulsionLineFaultFlagID)flagID )
        {
            // ===== Critical Faults =====

            // Infrastructure
            case AVX3Types::PCUPropulsionLineFaultFlagID::NonVolatileFileSystem:
            {
                HamJet::DataAccess::FileSystem* pfileSystem = HamJet::DataAccess::FileSystemManager::NVFileSystem();
                _DEBUG_ASSERT_( pfileSystem != nullptr );

                bool fault = ( pfileSystem == nullptr ) ||
                             ( pfileSystem->Status() != ErrorNo::ErrorOK );
                return fault;
            }

            // ===== Non-Critical Faults =====

        // PENDING: NCF: Not providing any hysteresis or 'leaky buckets'

            case AVX3Types::PCUPropulsionLineFaultFlagID::UnitMaturity:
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
            // Not passing any arguments to the PowerXXXOK functions will mean it DOESN'T force a
            // read if the variable is invalid for faults that support this, as doing so for
            // all non-critical faults is too slow.
            // Power monitoring faults on "Off" (fault) or "Error" (unexpected reading error) but NOT "NotFitted" (reading currently
            // unavailable, e.g. due to not having the Mux or not having polled it yet.
            case AVX3Types::PCUPropulsionLineFaultFlagID::PowerInputA24V:
            {
                HJTypes::Discrete powerInA24VOK = PCUmainPowerMonitor::PowerInA24VOK();
                return ( ( powerInA24VOK == HJTypes::Discrete::Off ) || ( powerInA24VOK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::PCUPropulsionLineFaultFlagID::PowerInputB24V:
            {
                HJTypes::Discrete powerInB24VOK = PCUmainPowerMonitor::PowerInB24VOK();
                return ( ( powerInB24VOK == HJTypes::Discrete::Off ) || ( powerInB24VOK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::PCUPropulsionLineFaultFlagID::PowerInputA3V8:
            {
                HJTypes::Discrete powerInA3V8OK = PCUmainPowerMonitor::PowerInA3V8OK();
                return ( ( powerInA3V8OK == HJTypes::Discrete::Off ) || ( powerInA3V8OK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::PCUPropulsionLineFaultFlagID::PowerInputB3V8:
            {
                HJTypes::Discrete powerInB3V8OK = PCUmainPowerMonitor::PowerInB3V8OK();
                return ( ( powerInB3V8OK == HJTypes::Discrete::Off ) || ( powerInB3V8OK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::PCUPropulsionLineFaultFlagID::PowerOutputPropulsionLineBusA24V:
            {
                HJTypes::Discrete powerPropulsionLineBusA24VOK = PCUmainPowerMonitor::PowerJetBusA24VOK();
                return ( ( powerPropulsionLineBusA24VOK == HJTypes::Discrete::Off ) || ( powerPropulsionLineBusA24VOK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::PCUPropulsionLineFaultFlagID::PowerOutputPropulsionLineBusB24V:
            {
                HJTypes::Discrete powerPropulsionLineBusB24VOK = PCUmainPowerMonitor::PowerJetBusB24VOK();
                return ( ( powerPropulsionLineBusB24VOK == HJTypes::Discrete::Off ) || ( powerPropulsionLineBusB24VOK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::PCUPropulsionLineFaultFlagID::PowerOutputPropulsionLineBusA5V:
            {
                HJTypes::Discrete powerPropulsionLineBusA5VOK = PCUmainPowerMonitor::PowerJetBusA5VOK();
                return ( ( powerPropulsionLineBusA5VOK == HJTypes::Discrete::Off ) || ( powerPropulsionLineBusA5VOK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::PCUPropulsionLineFaultFlagID::PowerOutputPropulsionLineBusB5V:
            {
                HJTypes::Discrete powerPropulsionLineBusB5VOK = PCUmainPowerMonitor::PowerJetBusB5VOK();
                return ( ( powerPropulsionLineBusB5VOK == HJTypes::Discrete::Off ) || ( powerPropulsionLineBusB5VOK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::PCUPropulsionLineFaultFlagID::PowerOutputPropulsionLineBusA48V:
            {
                HJTypes::Discrete powerPropulsionLineBusA48VOK = PCUmainPowerMonitor::PowerJetBusA48VOK();
                return ( ( powerPropulsionLineBusA48VOK == HJTypes::Discrete::Off ) || ( powerPropulsionLineBusA48VOK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::PCUPropulsionLineFaultFlagID::PowerOutputPropulsionLineBusB48V:
            {
                HJTypes::Discrete powerPropulsionLineBusB48VOK = PCUmainPowerMonitor::PowerJetBusB48VOK();
                return ( ( powerPropulsionLineBusB48VOK == HJTypes::Discrete::Off ) || ( powerPropulsionLineBusB48VOK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::PCUPropulsionLineFaultFlagID::PowerOutputSystemRingBus24V:
            {
                HJTypes::Discrete powerSystemRingBus24VOK = PCUmainPowerMonitor::PowerVesselBus24VOK();
                return ( ( powerSystemRingBus24VOK == HJTypes::Discrete::Off ) || ( powerSystemRingBus24VOK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::PCUPropulsionLineFaultFlagID::PowerOutputSystemRingBus48V:
            {
                HJTypes::Discrete powerSystemRingBus48VOK = PCUmainPowerMonitor::PowerVesselBus48VOK();
                return ( ( powerSystemRingBus48VOK == HJTypes::Discrete::Off ) || ( powerSystemRingBus48VOK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::PCUPropulsionLineFaultFlagID::PowerOutputGearboxExternal24V:
            {
                HJTypes::Discrete powerGearboxExternal24VOK = PCUmainPowerMonitor::PowerGearboxExternal24VOK();
                return ( ( powerGearboxExternal24VOK == HJTypes::Discrete::Off ) || ( powerGearboxExternal24VOK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::PCUPropulsionLineFaultFlagID::PowerOutputGearboxInternal24V:
            {
                HJTypes::Discrete powerGearboxInternal24VOK = PCUmainPowerMonitor::PowerGearboxInternal24VOK();
                return ( ( powerGearboxInternal24VOK == HJTypes::Discrete::Off ) || ( powerGearboxInternal24VOK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::PCUPropulsionLineFaultFlagID::PowerInternal5V:
            {
                HJTypes::Discrete power5VOK = PCUmainPowerMonitor::Power5VOK();
                return ( ( power5VOK == HJTypes::Discrete::Off ) || ( power5VOK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::PCUPropulsionLineFaultFlagID::PowerInternal5VS:
            {
                // Power 5VS monitoring not fitted on PCUmain v2
                return false;
            }
            case AVX3Types::PCUPropulsionLineFaultFlagID::PowerInternal5VIA:
            {
                HJTypes::Discrete power5VIAOK = PCUmainPowerMonitor::Power5VIAOK();
                return ( ( power5VIAOK == HJTypes::Discrete::Off ) || ( power5VIAOK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::PCUPropulsionLineFaultFlagID::PowerInternal5VIB:
            {
                HJTypes::Discrete power5VIBOK = PCUmainPowerMonitor::Power5VIBOK();
                return ( ( power5VIBOK == HJTypes::Discrete::Off ) || ( power5VIBOK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::PCUPropulsionLineFaultFlagID::PowerInternal5VM:
            {
                HJTypes::Discrete power5VMOK = PCUmainPowerMonitor::Power5VMOK();
                return ( ( power5VMOK == HJTypes::Discrete::Off ) || ( power5VMOK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::PCUPropulsionLineFaultFlagID::PowerInternal3V3M:
            {
                HJTypes::Discrete power3V3MOK = PCUmainPowerMonitor::Power3V3MOK();
                return ( ( power3V3MOK == HJTypes::Discrete::Off ) || ( power3V3MOK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::PCUPropulsionLineFaultFlagID::PowerInternal3V3:
            {
                HJTypes::Discrete power3V3OK = PCUmainPowerMonitor::Power3V3OK();
                return ( ( power3V3OK == HJTypes::Discrete::Off ) || ( power3V3OK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::PCUPropulsionLineFaultFlagID::PowerCommonThrottle3V3:
            {
                HJTypes::Discrete power3V3TCOK = PCUmainPowerMonitor::Power3V3TCOK();
                return ( ( power3V3TCOK == HJTypes::Discrete::Off ) || ( power3V3TCOK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::PCUPropulsionLineFaultFlagID::PowerGearboxControl5V:
            {
                HJTypes::Discrete power5VGOK = PCUmainPowerMonitor::Power5VGOK();
                return ( ( power5VGOK == HJTypes::Discrete::Off ) || ( power5VGOK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::PCUPropulsionLineFaultFlagID::PowerGearboxControl3V3:
            {
                HJTypes::Discrete power3V3GOK = PCUmainPowerMonitor::Power3V3GOK();
                return ( ( power3V3GOK == HJTypes::Discrete::Off ) || ( power3V3GOK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::PCUPropulsionLineFaultFlagID::PowerGearboxInputDrive3V8:
            {
                HJTypes::Discrete powerGIDrive3V8OK = PCUmainPowerMonitor::PowerGearboxInputDrive3V8OK();
                return ( ( powerGIDrive3V8OK == HJTypes::Discrete::Off ) || ( powerGIDrive3V8OK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::PCUPropulsionLineFaultFlagID::PowerGearboxInputNeutral3V8:
            {
                HJTypes::Discrete powerGINeutral3V8OK = PCUmainPowerMonitor::PowerGearboxInputNeutral3V8OK();
                return ( ( powerGINeutral3V8OK == HJTypes::Discrete::Off ) || ( powerGINeutral3V8OK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::PCUPropulsionLineFaultFlagID::PowerGearboxInputBackflush3V8:
            {
                HJTypes::Discrete powerGIBackflush3V8OK = PCUmainPowerMonitor::PowerGearboxInputBackflush3V8OK();
                return ( ( powerGIBackflush3V8OK == HJTypes::Discrete::Off ) || ( powerGIBackflush3V8OK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::PCUPropulsionLineFaultFlagID::PowerMonitorCalibration:
            {
                return ( PCUmainPowerMonitor::Status == ErrorNo::ErrorInvalid );
            }
            case AVX3Types::PCUPropulsionLineFaultFlagID::LeaderCommunication:
            {
                return FaultMonitor::LeaderIsMissing();
            }
            case AVX3Types::PCUPropulsionLineFaultFlagID::PropulsionControllerPeer:
            {
                return !LeadershipManager::PeerIsOK();
            }
            case AVX3Types::PCUPropulsionLineFaultFlagID::CANPropulsionBus:
            {
                CANDriver* pcanDriver = HAL::CANPort( HWMap::CANPort::PropulsionLine );
                return ( pcanDriver != nullptr ) ? pcanDriver->HasFault() : false;
            }
            case AVX3Types::PCUPropulsionLineFaultFlagID::CANSystemRingBus:
            {
                CANDriver* pcanDriver = HAL::CANPort( HWMap::CANPort::SystemRing );
                return ( pcanDriver != nullptr ) ? pcanDriver->HasFault() : false;
            }
            case AVX3Types::PCUPropulsionLineFaultFlagID::PCUPropulsionLinePeerLink:
            {
                CANDriver* pcanDriverA = HAL::CANPort( HWMap::CANPort::PeerMicroLinkTunnelA  );
                CANDriver* pcanDriverB = HAL::CANPort( HWMap::CANPort::PeerMicroLinkTunnelB  );
                return ( ( pcanDriverA == nullptr ) || pcanDriverA->HasFault() ||
                         ( pcanDriverB == nullptr ) || pcanDriverB->HasFault() );
            }
            case AVX3Types::PCUPropulsionLineFaultFlagID::PCUBackupLink:
            {
                CANDriver* pcanDriver = HAL::CANPort( HWMap::CANPort::BackupMicroLink  );
                return ( pcanDriver != nullptr ) ? pcanDriver->HasFault() : true;
            }
            case AVX3Types::PCUPropulsionLineFaultFlagID::LCULocalControlLink:
            {
                CANDriver* pcanDriver = HAL::CANPort( HWMap::CANPort::LocalMicroLink  );
                return ( pcanDriver != nullptr ) ? pcanDriver->HasFault() : true;
            }
            case AVX3Types::PCUPropulsionLineFaultFlagID::ApplicationEnvironment:
            {
                return ( !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidData( &PCUmainV2EnvironmentHardwareTable::Get()->Header ) ||
                         !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidFormat( &PCUmainV2EnvironmentHardwareTable::Get()->Header, PCUmainV2EnvironmentHardwareTable::FormatMajor ) ||
                         !NodeIdentity::EnvironmentIdentityTableIsValid() );
            }
            case AVX3Types::PCUPropulsionLineFaultFlagID::LoadedApplication:
            {
                return ( !NodeIdentity::BootHeaderIsValid() ||
                         !NodeIdentity::AppHeaderIsValid() ||
                         !NodeIdentity::PackageRecordIsValid() );
            }
            case AVX3Types::PCUPropulsionLineFaultFlagID::NodeRecordVersion:
            {
                return PCUPropulsionLine::NodeRecordVersionFaultIsPresent();
            }
            case AVX3Types::PCUPropulsionLineFaultFlagID::NodeRecordContent:
            {
                return PCUPropulsionLine::NodeRecordContentFaultIsPresent();
            }
            case AVX3Types::PCUPropulsionLineFaultFlagID::SourceRedundancy:
            {
                return PropulsionLineModelManager::GetInstance()->LostRedundancy();
            }
            case AVX3Types::PCUPropulsionLineFaultFlagID::SourceFunctionality:
            {
                return PropulsionLineModelManager::GetInstance()->LostFunctionality();
            }
            case AVX3Types::PCUPropulsionLineFaultFlagID::PowerInputAVoltageDevice:
            {
                ADCDriver* padcDriver = HAL::ADCPort( HWMap::ADCPort::PwrInAMonitor );
                return ( ( padcDriver != nullptr ) && ( MuxManager::HaveMux() ) ) ? ( ( padcDriver->Status() != ErrorOK ) &&
                       ( padcDriver->Status() != ErrorNotInitialised ) ) : false;
            }
            case AVX3Types::PCUPropulsionLineFaultFlagID::PowerInputBVoltageDevice:
            {
                ADCDriver* padcDriver = HAL::ADCPort( HWMap::ADCPort::PwrInBMonitor );
                return ( ( padcDriver != nullptr ) && ( MuxManager::HaveMux() ) ) ? ( ( padcDriver->Status() != ErrorOK ) &&
                       ( padcDriver->Status() != ErrorNotInitialised ) ) : false;
            }
            case AVX3Types::PCUPropulsionLineFaultFlagID::SystemRingBusVoltageDevice:
            {
                ADCDriver* padcDriver = HAL::ADCPort( HWMap::ADCPort::VesselBusMonitor );
                return ( ( padcDriver != nullptr ) && ( MuxManager::HaveMux() ) ) ? ( ( padcDriver->Status() != ErrorOK ) &&
                       ( padcDriver->Status() != ErrorNotInitialised ) ) : false;
            }
            case AVX3Types::PCUPropulsionLineFaultFlagID::PropulsionLineBusAVoltageDevice:
            {
                ADCDriver* padcDriver = HAL::ADCPort( HWMap::ADCPort::JetBusAMonitor );
                return ( ( padcDriver != nullptr ) && ( MuxManager::HaveMux() ) ) ? ( ( padcDriver->Status() != ErrorOK ) &&
                       ( padcDriver->Status() != ErrorNotInitialised ) ) : false;
            }
            case AVX3Types::PCUPropulsionLineFaultFlagID::PropulsionLineBusBVoltageDevice:
            {
                ADCDriver* padcDriver = HAL::ADCPort( HWMap::ADCPort::JetBusBMonitor );
                return ( ( padcDriver != nullptr ) && ( MuxManager::HaveMux() ) ) ? ( ( padcDriver->Status() != ErrorOK ) &&
                       ( padcDriver->Status() != ErrorNotInitialised ) ) : false;
            }
            case AVX3Types::PCUPropulsionLineFaultFlagID::GearboxOutputVoltageDevice:
            {
                ADCDriver* padcDriver = HAL::ADCPort( HWMap::ADCPort::GBMonitorPower );
                return ( ( padcDriver != nullptr ) && ( MuxManager::HaveMux() ) ) ? ( ( padcDriver->Status() != ErrorOK ) &&
                       ( padcDriver->Status() != ErrorNotInitialised ) ) : false;
            }
            case AVX3Types::PCUPropulsionLineFaultFlagID::DriveOutputVoltageDevice:
            {
                ADCDriver* padcDriver = HAL::ADCPort( HWMap::ADCPort::GBMonitorDrive );
                return ( ( padcDriver != nullptr ) && ( MuxManager::HaveMux() ) ) ? ( ( padcDriver->Status() != ErrorOK ) &&
                       ( padcDriver->Status() != ErrorNotInitialised ) ) : false;
            }
            case AVX3Types::PCUPropulsionLineFaultFlagID::NeutralOutputVoltageDevice:
            {
                ADCDriver* padcDriver = HAL::ADCPort( HWMap::ADCPort::GBMonitorNeutral );
                return ( ( padcDriver != nullptr ) && ( MuxManager::HaveMux() ) ) ? ( ( padcDriver->Status() != ErrorOK ) &&
                       ( padcDriver->Status() != ErrorNotInitialised ) ) : false;
            }
            case AVX3Types::PCUPropulsionLineFaultFlagID::BackflushOutputVoltageDevice:
            {
                ADCDriver* padcDriver = HAL::ADCPort( HWMap::ADCPort::GBMonitorBackflush );
                return ( ( padcDriver != nullptr ) && ( MuxManager::HaveMux() ) ) ? ( ( padcDriver->Status() != ErrorOK ) &&
                       ( padcDriver->Status() != ErrorNotInitialised ) ) : false;
            }
            case AVX3Types::PCUPropulsionLineFaultFlagID::ExpectedNodeMissing:
            {
                return ( PCUPropulsionLineUnitMonitor::ExpectedPropulsionLineBusUnitsMissing() ||
                         PCUPropulsionLineUnitMonitor::ExpectedPropulsionLineBusNodesMissing() ||
                         PCUPropulsionLineUnitMonitor::ExpectedPropulsionLineBusNodesNotOperational() ||
                         PCUPropulsionLineUnitMonitor::ExpectedLocalBusUnitsMissing() ||
                         PCUPropulsionLineUnitMonitor::ExpectedLocalBusNodesMissing() ||
                         PCUPropulsionLineUnitMonitor::ExpectedLocalBusNodesNotOperational() );
            }
            case AVX3Types::PCUPropulsionLineFaultFlagID::PropulsionLineLocation:
            {
                return PCUPropulsionLine::CheckDuplicatePropulsionLineLocation();
            }
            case AVX3Types::PCUPropulsionLineFaultFlagID::PrimaryThrottleActuator:
            {
                return ThrottleManager::PrimaryThrottleActuatorHasFault();
            }
            case AVX3Types::PCUPropulsionLineFaultFlagID::SecondaryThrottleActuator:
            {
                return ThrottleManager::SecondaryThrottleActuatorHasFault();
            }
            case AVX3Types::PCUPropulsionLineFaultFlagID::InvalidHardwareTable:
            {
                bool invalidHWTable = false;

                // Only check for the fault if the Calibration and Population have initialised
                if ( PCUmainV2Calibration::Status != ErrorNotInitialised )
                {
                    invalidHWTable |= ( ( PCUmainV2Calibration::Status == ErrorInvalid ) || ( PCUmainV2Calibration::Status == ErrorVersion ) );
                }
                if ( PCUmainV2Population::Status != ErrorNotInitialised )
                {
                    invalidHWTable |= ( ( PCUmainV2Population::Status == ErrorInvalid ) || ( PCUmainV2Population::Status == ErrorVersion ) );
                }

                return invalidHWTable;
            }
            case AVX3Types::PCUPropulsionLineFaultFlagID::GearboxActuator:
            {
                return GearboxManager::AnyOutputHasFault();
            }
            case AVX3Types::PCUPropulsionLineFaultFlagID::SystemConstraintsExceeded:
            {
                return PCUPropulsionLine::SystemConstraintsExceeded();
            }
            case AVX3Types::PCUPropulsionLineFaultFlagID::UnexpectedUnitSeen:
            {
                return ( PCUPropulsionLineUnitMonitor::UnexpectedPropulsionLineBusUnitsSeen() ||
                         PCUPropulsionLineUnitMonitor::UnexpectedLocalBusUnitsSeen() );
            }
            case AVX3Types::PCUPropulsionLineFaultFlagID::ShaftNotRotating:
            {
                // This Fault is raised if the Jet Shaft is stopped and the Gearbox State suggests we should expect rotation.
                // When the Gearbox is NotFitted or Unknown, this fault is not raised as we can't reliably expect shaft rotation.
                return FeedbackManager::JetShaftIsUnexpectedlyStopped();
            }
            case AVX3Types::PCUPropulsionLineFaultFlagID::ThrustVectorControl:
            {
                // Boost Jets do not participate in VectorControl so do not require (or get) throttle calibration.
                // We suppress the ThrustVectorControl fault for boost roles (see http://hamctl/trac/ticket/9463)
                return ( PropulsionControlParameters::ThrustVectorControlMethodIsEnabled() &&
                         !IsBoostRole( Context::JetRole() ) &&
                         !JetModelManager::ThrustVectorControlMethodIsAvailable() );
            }
            case AVX3Types::PCUPropulsionLineFaultFlagID::ThrottleControl:
            {
                return ThrottleManager::ThrottleControlFaultIsPresent();
            }
            case AVX3Types::PCUPropulsionLineFaultFlagID::EngineStartInhibit:
            {
                return EngineStateManager::EngineStartInhibitedFaultIsPresent();
            }

            case AVX3Types::PCUPropulsionLineFaultFlagID::PrimaryThrottleBias:
            {
                // PENDING:(WLF:) DOES NOT WORK!!! See #7868
                // return !ThrottleBiasManager::PrimaryBiasSetSuccessfully();
                return false;
            }

            case AVX3Types::PCUPropulsionLineFaultFlagID::SecondaryThrottleBias:
            {
                // PENDING:(WLF:) DOES NOT WORK!!! See #7868
                // return !ThrottleBiasManager::SecondaryBiasSetSuccessfully();
                return false;
            }
            case AVX3Types::PCUPropulsionLineFaultFlagID::ParameterKey:
            {
                // PENDING: CAP
                return false;
            }
            case AVX3Types::PCUPropulsionLineFaultFlagID::GearboxFeedback:
            {
                return GearboxManager::GearboxFeedbackHasFault();
            }
            case AVX3Types::PCUPropulsionLineFaultFlagID::AuxiliaryClutchFeedback:
            {
                return GearboxManager::AuxiliaryClutchFeedbackHasFault();
            }
            case AVX3Types::PCUPropulsionLineFaultFlagID::HighRatioFeedback:
            {
                return GearboxManager::HighRatioFeedbackHasFault();
            }
            case AVX3Types::PCUPropulsionLineFaultFlagID::ShaftBrakeOutput:
            {
                return ( ShaftBrakeManager::ShaftBrakeOutputHasFault() );
            }
            case AVX3Types::PCUPropulsionLineFaultFlagID::NonVolatileStorageDevice:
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
            case AVX3Types::PCUPropulsionLineFaultFlagID::Number:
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
