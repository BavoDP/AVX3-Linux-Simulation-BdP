/// ACUControl specific fault monitor.
///

// Includes
#include "FaultMonitor.h"
#include "ACUControl.h"
#include "ACUacPowerMonitor.h"
#include "VesselKinematicsMonitor.h"
#include "ExternalInterfacesManager.h"
#include "ACUControlParameters.h"
#include "ACUModelManager.h"
#include "VesselDynamicsManager.h"
#include "Generated/HWMap.h"
#include "ACUControlMeasurements.h"

#include "AVX3MemoryStructures/ACUacEnvironmentHardwareTable.h"
#include "AVX3Population/ACUacPopulation.h"
#include "AVX3Calibration/ACUacCalibration.h"
#include "HJIdentity/NodeIdentity.h"
#include "AVX3Types/Types.h"
#include "HJDataUtilities/Convert.h"
#include "HJTypes/Types.h"
#include "HJHAL/ADCDriver.h"
#include "HJHAL/CANDriver.h"
#include "HJHAL/GPSDriver.h"
#include "HJFileSystem/FileSystemManager.h"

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
    constexpr auto FaultIDCount = HamJet::Data::Utilities::Enum::Value( AVX3Types::ACUControlFaultFlagID::Number );
    static_assert( FaultIDCount <= FaultMonitor::MaximumFaultCount, "Too many Faults" );
    const uint8_t FaultMonitor::_TotalNumberOfFaults = FaultIDCount;

    static HamJet::RTE::Timing::ExpiryTimer _noGPSEventRecoveryTimer;
    static HamJet::RTE::Timing::ExpiryTimer _gpsMajorEventRecoveryTimer;
    static HamJet::RTE::Timing::ExpiryTimer _gpsMinorEventRecoveryTimer;


    bool FaultMonitor::FaultIsCritical( uint_fast8_t flagID )
    {
        switch ( (AVX3Types::ACUControlFaultFlagID)flagID )
        {
            // Infrastructure
            case AVX3Types::ACUControlFaultFlagID::NonVolatileFileSystem:
                return true;
            default:
                return false;
        }
    }

    bool FaultMonitor::CheckFault( uint_fast8_t flagID )
    {
        // NOTE: ALL cases MUST `return` a value - and there is deliberately NO default!
        switch ( (AVX3Types::ACUControlFaultFlagID)flagID )
        {
            // ===== Critical Faults =====

            // Infrastructure
            case AVX3Types::ACUControlFaultFlagID::NonVolatileFileSystem:
            {
                HamJet::DataAccess::FileSystem* pfileSystem = HamJet::DataAccess::FileSystemManager::NVFileSystem();
                _DEBUG_ASSERT_( pfileSystem != nullptr );

                bool fault = ( pfileSystem == nullptr ) ||
                             ( pfileSystem->Status() != ErrorNo::ErrorOK );
                return fault;
            }

            // ===== Non-Critical Faults =====

            // PENDING: NCF: Not providing any hysteresis or 'leaky buckets'

            case AVX3Types::ACUControlFaultFlagID::UnitMaturity:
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
            case AVX3Types::ACUControlFaultFlagID::PowerInput48V:
            {
                HJTypes::Discrete power48VCOK = HJTypes::Discrete::NotFitted;

                if (ExternalInterfacesManager::Power48VCIsOn())
                {
                    power48VCOK = ACUacPowerMonitor::Power48VCOK();
                }

                return ( ( power48VCOK == HJTypes::Discrete::Off ) || ( power48VCOK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::ACUControlFaultFlagID::PowerInternal5V:
            {
                HJTypes::Discrete power5VCOK = ACUacPowerMonitor::Power5VCOK();
                return ((power5VCOK == HJTypes::Discrete::Off) || (power5VCOK == HJTypes::Discrete::Error));
            }
            case AVX3Types::ACUControlFaultFlagID::PowerInternal3V3:
            {
                HJTypes::Discrete power3V3OK = ACUacPowerMonitor::Power3V3OK();
                return ((power3V3OK == HJTypes::Discrete::Off) || (power3V3OK == HJTypes::Discrete::Error));
            }
            case AVX3Types::ACUControlFaultFlagID::PowerOutputCAN:
            {
                HJTypes::Discrete powerExternalCAN12VOK = HJTypes::Discrete::NotFitted;
                HJTypes::Discrete powerExternalCAN5VOK = HJTypes::Discrete::NotFitted;
                if (ExternalInterfacesManager::PowerCAN12VIsOn())
                {
                    powerExternalCAN12VOK = ACUacPowerMonitor::PowerExternalCAN12VOK();
                    powerExternalCAN5VOK = ACUacPowerMonitor::PowerExternalCAN5VOK();
                }
                return ((powerExternalCAN12VOK == HJTypes::Discrete::Off) || (powerExternalCAN12VOK == HJTypes::Discrete::Error) ||
                        (powerExternalCAN5VOK == HJTypes::Discrete::Off) || (powerExternalCAN5VOK == HJTypes::Discrete::Error));
            }
            case AVX3Types::ACUControlFaultFlagID::PowerOutputSerial:
            {
                HJTypes::Discrete powerExternalSerial12VOK = HJTypes::Discrete::NotFitted;
                HJTypes::Discrete powerExternalSerial5VOK = HJTypes::Discrete::NotFitted;
                if (ExternalInterfacesManager::PowerSerial12VIsOn())
                {
                    powerExternalSerial12VOK = ACUacPowerMonitor::PowerExternalSerial12VOK();
                    powerExternalSerial5VOK = ACUacPowerMonitor::PowerExternalSerial5VOK();
                }
                return ((powerExternalSerial12VOK == HJTypes::Discrete::Off) || (powerExternalSerial12VOK == HJTypes::Discrete::Error) ||
                        (powerExternalSerial5VOK == HJTypes::Discrete::Off) || (powerExternalSerial5VOK == HJTypes::Discrete::Error));
            }
            case AVX3Types::ACUControlFaultFlagID::PowerMonitorCalibration:
            {
                return (ACUacPowerMonitor::Status == ErrorNo::ErrorInvalid);
            }
            case AVX3Types::ACUControlFaultFlagID::LeaderCommunication:
            {
                return FaultMonitor::LeaderIsMissing();
            }
            case AVX3Types::ACUControlFaultFlagID::CANExternalBus:
            {
                // PENDING:(WLF:) NOT USED YET!!! May never be used...
                //CANDriver* pcanDriver = HAL::CANPort(HWMap::CANPort::NMEA2000);
                //return (pcanDriver != nullptr) ? pcanDriver->HasFault() : false;
                return false;
            }
            case AVX3Types::ACUControlFaultFlagID::ACUBusGuardian0Link:
            {
                CANDriver* pcanDriver = HAL::CANPort( HWMap::CANPort::MainAMicroLink );
                return ( pcanDriver != nullptr ) ? pcanDriver->HasFault() : true;
            }
            case AVX3Types::ACUControlFaultFlagID::ACUBusGuardian1Link:
            {
                CANDriver* pcanDriver = HAL::CANPort( HWMap::CANPort::MainBMicroLink );
                return ( pcanDriver != nullptr ) ? pcanDriver->HasFault() : true;
            }
            case AVX3Types::ACUControlFaultFlagID::ApplicationEnvironment:
            {
                return (!HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidData(&ACUacEnvironmentHardwareTable::Get()->Header) ||
                        !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidFormat(&ACUacEnvironmentHardwareTable::Get()->Header,
                                                                  ACUacEnvironmentHardwareTable::FormatMajor) ||
                        !NodeIdentity::EnvironmentIdentityTableIsValid());
            }
            case AVX3Types::ACUControlFaultFlagID::LoadedApplication:
            {
                return (!NodeIdentity::BootHeaderIsValid() ||
                        !NodeIdentity::AppHeaderIsValid() ||
                        !NodeIdentity::PackageRecordIsValid());
            }
            case AVX3Types::ACUControlFaultFlagID::NodeRecordVersion:
            {
                return ACUControl::NodeRecordVersionFaultIsPresent();
            }
            case AVX3Types::ACUControlFaultFlagID::NodeRecordContent:
            {
                return ACUControl::NodeRecordContentFaultIsPresent();
            }
            case AVX3Types::ACUControlFaultFlagID::SourceRedundancy:
            {
                return ACUModelManager::GetInstance()->LostRedundancy();
            }
            case AVX3Types::ACUControlFaultFlagID::SourceFunctionality:
            {
                return ACUModelManager::GetInstance()->LostFunctionality();
            }
            case AVX3Types::ACUControlFaultFlagID::GPSInput:
            {
                GPSDriver* pgpsDriver = ExternalInterfacesManager::GPSDriver();
                return (pgpsDriver != nullptr) ? (pgpsDriver->Status() == ErrorNo::ErrorInvalid) : true;
            }
            case AVX3Types::ACUControlFaultFlagID::NoGPS:
            {
                GPSDriver* pgpsDriver = ExternalInterfacesManager::GPSDriver();

                if ( ( pgpsDriver != nullptr ) && ( pgpsDriver->Status() == ErrorNo::ErrorInvalidDevice ) )
                {
                    _noGPSEventRecoveryTimer.Start( ACUControlParameters::GPSMajorEventRecoverTimeMS() );
                }
                return _noGPSEventRecoveryTimer.IsActive();
            }
            case AVX3Types::ACUControlFaultFlagID::DegradedGPS:
            {
                bool degradedGPS = false;

                GPSDriver* pgpsDriver = ExternalInterfacesManager::GPSDriver();
                if (pgpsDriver != nullptr)
                {
                    PercentageLowShort hdop = PercentageLowShort::Error;
                    CountShorter satelliteCount = CountShorter::Error;
                    HeadingMode headingMode = HeadingMode::Error;
                    PositionFixStatus fixStatus = PositionFixStatus::Error;

                    bool headingModeFault = ( ( !pgpsDriver->HeadingMode( headingMode ) ) ||
                                              ( ( headingMode != HeadingMode::GPS ) && ( headingMode != HeadingMode::Gyro ) ) );

                    if ( !headingModeFault && ( headingMode == HeadingMode::Gyro ) && ( ACUControlParameters::GPSType() != GPSType::Generic ) )
                    {
                        constexpr auto threeMinutes = Convert::ConstantTo<TimeIntervalUltraHigh>( 3 * 60 );

                        TimeIntervalUltraHigh headingModeTime = TimeIntervalUltraHigh::Error;
                        headingModeFault = ( ( !pgpsDriver->HeadingModeTime( headingModeTime ) ) ||
                                             ( !IsInRange( headingModeTime ) ) ||
                                             ( headingModeTime > threeMinutes ) );
                    }

                    // Fault behaviour defined in AVX3_R1_MISC_051_AVX Faults.xlsx:
                    //  * hdop > limit
                    //  * satellite count < 6
                    //  * jumps in Northings, Eastings or Yaw
                    //  * Gyro heading mode time > 3 minutes
                    //  * any 2D position fix
                    // Note: We deliberately don't check the RateOfTurn as we can substitute in the VRU when required.

                    degradedGPS = !pgpsDriver->HDOP( hdop ) ||
                                  !IsInRange( hdop ) ||
                                  ( hdop > ACUControlParameters::GPSHDOPLimit() ) ||
                                  !pgpsDriver->SatelliteCount( satelliteCount ) ||
                                  !IsInRange( satelliteCount ) ||
                                  ( satelliteCount < Convert::IntegerTo<CountShorter>( 6 ) ) ||
                                  VesselKinematicsMonitor::NorthingsJumped() ||
                                  VesselKinematicsMonitor::EastingsJumped() ||
                                  VesselKinematicsMonitor::YawJumped() ||
                                  headingModeFault ||
                                  !pgpsDriver->FixStatus( fixStatus ) ||
                                  ( fixStatus == PositionFixStatus::Fix2D ) ||
                                  ( fixStatus == PositionFixStatus::Fix2DDifferential );

                    // These events are considered major and must be cleared for the Major Event Recovery Time
                    // before the fault is cleared
                    if ( VesselKinematicsMonitor::NorthingsJumped() ||
                        VesselKinematicsMonitor::EastingsJumped() ||
                        VesselKinematicsMonitor::YawJumped() ||
                        !pgpsDriver->FixStatus( fixStatus ) ||
                        ( fixStatus == PositionFixStatus::Fix2D ) ||
                        ( fixStatus == PositionFixStatus::Fix2DDifferential ) )
                    {
                        _gpsMajorEventRecoveryTimer.Start( ACUControlParameters::GPSMajorEventRecoverTimeMS() );
                    }

                    // This event is considered minor and must be cleared for the Minor Event Recovery Time
                    // before the fault is cleared
                    if ( ( hdop > ACUControlParameters::GPSHDOPLimit() ) ||
                          headingModeFault )
                    {
                        _gpsMinorEventRecoveryTimer.Start( ACUControlParameters::GPSMinorEventRecoverTimeMS() );
                    }
                }

                return degradedGPS || _gpsMajorEventRecoveryTimer.IsActive() || _gpsMinorEventRecoveryTimer.IsActive();
            }
            case AVX3Types::ACUControlFaultFlagID::DifferentialGPSInput:
            {
                // PENDING: Reserved for Differential GPS Support (i.e. when differential
                //          is being interpreted by the Node, rather than routed past).
                return false;
            }
            case AVX3Types::ACUControlFaultFlagID::NoDifferentialGPS:
            {
                bool noDifferentialGPS = false;

                if (ACUControlParameters::RTCMIsFitted())
                {
                    GPSDriver* pgpsDriver = ExternalInterfacesManager::GPSDriver();
                    if (pgpsDriver != nullptr)
                    {
                        PositionFixStatus fixStatus = PositionFixStatus::Error;
                        TimeIntervalUltraHigh fixStatusTime = TimeIntervalUltraHigh::Error;

                        // Fault behaviour defined in AVX3_R1_MISC_051_AVX Faults.xlsx:
                        //  * any non differential position fix time > 30 minutes (1800 seconds)

                        noDifferentialGPS = !pgpsDriver->FixStatus(fixStatus) ||
                                            !pgpsDriver->FixStatusTime(fixStatusTime) ||
                                            ((fixStatus != PositionFixStatus::Fix2DDifferential) &&
                                             (fixStatus != PositionFixStatus::Fix3DDifferential) &&
                                             (!IsInRange(fixStatusTime) ||
                                              (fixStatusTime > Convert::IntegerTo<TimeIntervalUltraHigh>(30 * 60))));
                    }
                }

                return noDifferentialGPS;
            }
            case AVX3Types::ACUControlFaultFlagID::MaximumThrust:
            {
                TimeIntervalUltraHigh maximumThrustTime = TimeIntervalUltraHigh::Error;

                // Fault behaviour defined in AVX3_R1_MISC_051_AVX Faults.xlsx:
                //  * maximum thrust time > 5 minutes (300 seconds)

                return !VesselDynamicsManager::MaximumThrustTime(maximumThrustTime) ||
                       !IsInRange(maximumThrustTime) ||
                       (maximumThrustTime > Convert::IntegerTo<TimeIntervalUltraHigh>(5 * 60));
            }
            case AVX3Types::ACUControlFaultFlagID::MotionSensorInput:
            {
                const auto* pvru = ExternalInterfacesManager::VRUDriver();
                // It's an immediate fault to have no VRU available.
                // This used to be conditioned on the VRU Status, however triggering the fault in this way
                // allows the driver to keep giving us "stale" data until we really have to give up.
                return ( ( pvru == nullptr ) || ( !pvru->HasData() ) );
            }
            case AVX3Types::ACUControlFaultFlagID::DegradedMotionSensor:
            {
                bool degradedMotionSensor = false;

                VRUDriver* pvruDriver = ExternalInterfacesManager::VRUDriver();
                if (pvruDriver != nullptr)
                {
                    HJTypes::AngularVelocityCoarse netRotationalVelocityLimit = ACUControlParameters::NetRotationalVelocityLimit();
                    HJTypes::AngularVelocityCoarse netRotationalVelocity = VesselKinematicsMonitor::NetVRURotationalVelocity();

                    // Fault behaviour defined in AVX3_R1_MISC_051_AVX Faults.xlsx:
                    //  * erratic comms
                    //  * roll bias < -50 or roll bias > 50
                    //  * pitch bias < -50 or pitch bias > 50
                    //  * net rotational velocity > limit

                    degradedMotionSensor = (pvruDriver->Status() == ErrorNo::ErrorInvalidDevice) ||
                                           (Math::Abs(VesselKinematicsMonitor::RollBias()) > Math::DegreesToRadians(50.0f)) ||
                                           (Math::Abs(VesselKinematicsMonitor::PitchBias()) > Math::DegreesToRadians(50.0f)) ||
                                           (IsInRange(netRotationalVelocityLimit) &&
                                            (!IsInRange(netRotationalVelocity) || (netRotationalVelocity > netRotationalVelocityLimit)));
                }

                return degradedMotionSensor;
            }
            case AVX3Types::ACUControlFaultFlagID::DisallowedGPSSoftwareVersion:
            {
                Discrete gpsIsAllowed = ExternalInterfacesManager::GPSIsAllowed();

                return ( ( gpsIsAllowed == Discrete::Off ) || ( gpsIsAllowed == Discrete::Error ) );
            }
            case AVX3Types::ACUControlFaultFlagID::AdvancedControlsSetup:
            {
                return !ACUControlMeasurements::AllAdvancedControlsMeasurementsPermanent();
            }
            case AVX3Types::ACUControlFaultFlagID::AdvancedControlsMeasurements:
            {
                return !VesselDynamicsManager::MeasurementsAreOK();
            }
            case HamJet::Types::AVX3Types::ACUControlFaultFlagID::InvalidHardwareTable:
            {
                bool invalidHWTable = false;

                // Only check for the fault if the Calibration and Population have initialised
                if ( ACUacCalibration::Status != ErrorNotInitialised )
                {
                    invalidHWTable |= ( ( ACUacCalibration::Status == ErrorInvalid ) || ( ACUacCalibration::Status == ErrorVersion ) );
                }
                if ( ACUacPopulation::Status != ErrorNotInitialised )
                {
                    invalidHWTable |= ( ( ACUacPopulation::Status == ErrorInvalid ) || ( ACUacPopulation::Status == ErrorVersion ) );
                }

                return invalidHWTable;
            }
            case AVX3Types::ACUControlFaultFlagID::SystemConstraintsExceeded:
            {
                return ACUControl::SystemConstraintsExceeded();
            }
            case AVX3Types::ACUControlFaultFlagID::ParameterKey:
            {
                // PENDING: CAP
                return false;
            }
            case AVX3Types::ACUControlFaultFlagID::NonVolatileStorageDevice:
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
            case AVX3Types::ACUControlFaultFlagID::Number:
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
