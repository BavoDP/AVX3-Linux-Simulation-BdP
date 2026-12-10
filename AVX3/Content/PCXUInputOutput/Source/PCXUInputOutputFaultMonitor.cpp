/// PCXUInputOutput specific fault monitor.
///

// Includes
#include "FaultMonitor.h"
#include "PCXUInputOutput.h"
#include "MuxManager.h"
#include "GPIUCommon/GPIUmainPowerMonitor.h"
#include "GPIUCommon/GPIUInputOutputManager.h"

#include "AVX3MemoryStructures/GPIUmainEnvironmentHardwareTable.h"
#include "AVX3Population/GPIUmainPopulation.h"
#include "AVX3Calibration/GPIUmainCalibration.h"
#include "HJIdentity/NodeIdentity.h"
#include "AVX3Types/Types.h"
#include "HJHAL/HAL.h"
#include "GPIUCommon/Generated/HWMap.h"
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
    constexpr auto FaultIDCount = HamJet::Data::Utilities::Enum::Value( AVX3Types::PCXUInputOutputFaultFlagID::Number );
    static_assert( FaultIDCount <= FaultMonitor::MaximumFaultCount, "Too many Faults" );
    const uint8_t FaultMonitor::_TotalNumberOfFaults = FaultIDCount;

    bool FaultMonitor::FaultIsCritical( uint_fast8_t flagID )
    {
        switch ( (AVX3Types::PCXUInputOutputFaultFlagID)flagID )
        {
            // Infrastructure
            case AVX3Types::PCXUInputOutputFaultFlagID::NonVolatileFileSystem:
                return true;
            default:
                return false;
        }

        // PENDING: ask Systems or Hardware to define a list of Critical Faults!
    }

    bool FaultMonitor::CheckFault( uint_fast8_t flagID )
    {
        // NOTE: ALL cases MUST `return` a value - and there is deliberately NO default!
        switch ( (AVX3Types::PCXUInputOutputFaultFlagID)flagID )
        {
            // ===== Critical Faults =====

            // Infrastructure
            case AVX3Types::PCXUInputOutputFaultFlagID::NonVolatileFileSystem:
            {
                HamJet::DataAccess::FileSystem* pfileSystem = HamJet::DataAccess::FileSystemManager::NVFileSystem();
                _DEBUG_ASSERT_( pfileSystem != nullptr );

                bool fault = ( pfileSystem == nullptr ) ||
                             ( pfileSystem->Status() != ErrorNo::ErrorOK );
                return fault;
            }

            // ===== Non-Critical Faults =====

            // PENDING: NCF: Not providing any hysteresis or 'leaky buckets'

            //
            // Generic Faults
            //
            case AVX3Types::PCXUInputOutputFaultFlagID::UnitMaturity:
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
            case AVX3Types::PCXUInputOutputFaultFlagID::ApplicationEnvironment:
            {
                return ( !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidData( &GPIUmainEnvironmentHardwareTable::Get()->Header ) ||
                         !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidFormat( &GPIUmainEnvironmentHardwareTable::Get()->Header, GPIUmainEnvironmentHardwareTable::FormatMajor ) ||
                         !NodeIdentity::EnvironmentIdentityTableIsValid() );
            }
            case AVX3Types::PCXUInputOutputFaultFlagID::LoadedApplication:
            {
                return ( !NodeIdentity::BootHeaderIsValid() ||
                         !NodeIdentity::AppHeaderIsValid() ||
                         !NodeIdentity::PackageRecordIsValid() );
            }
            case HamJet::Types::AVX3Types::PCXUInputOutputFaultFlagID::InvalidHardwareTable:
            {
                bool invalidHWTable = false;
                // Only check for the fault if the Calibration and Population have initialised
                if ( GPIUmainCalibration::Status != ErrorNotInitialised )
                {
                    invalidHWTable |= ( ( GPIUmainCalibration::Status == ErrorInvalid ) || ( GPIUmainCalibration::Status == ErrorVersion ) );
                }
                if ( GPIUmainPopulation::Status != ErrorNotInitialised )
                {
                    invalidHWTable |= ( ( GPIUmainPopulation::Status == ErrorInvalid ) || ( GPIUmainPopulation::Status == ErrorVersion ) );
                }
                return invalidHWTable;
            }
            case AVX3Types::PCXUInputOutputFaultFlagID::NodeRecordVersion:
            {
                return PCXUInputOutput::NodeRecordVersionFaultIsPresent();
            }
            case AVX3Types::PCXUInputOutputFaultFlagID::NodeRecordContent:
            {
                return PCXUInputOutput::NodeRecordContentFaultIsPresent();
            }
            case AVX3Types::PCXUInputOutputFaultFlagID::SystemConstraintsExceeded:
            {
                return PCXUInputOutput::SystemConstraintsExceeded();
            }
            case AVX3Types::PCXUInputOutputFaultFlagID::ParameterKey:
            {
                // PENDING: CAP
                return false;
            }
            // The PCXUInputOutput is a Single Network Node so has no SourceRedundancy Fault
            case AVX3Types::PCXUInputOutputFaultFlagID::SourceFunctionality:
            {
                return SystemModelManager::Instance().LostFunctionality();
            }
            //
            // Generic Power & Comms Faults
            //
            // Not passing any arguments to the PowerXXXOK functions will mean it DOESN'T force a
            // read if the variable is invalid for faults that support this, as doing so for
            // all non-critical faults is too slow.
            case AVX3Types::PCXUInputOutputFaultFlagID::PowerInput48V:
            {
                HJTypes::Discrete powerOK = GPIUmainPowerMonitor::Power48VOK();
                return ( ( powerOK == HJTypes::Discrete::Off ) || ( powerOK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::PCXUInputOutputFaultFlagID::PowerInternal5V:
            {
                HJTypes::Discrete powerOK = GPIUmainPowerMonitor::Power5VOK();
                return ( ( powerOK == HJTypes::Discrete::Off ) || ( powerOK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::PCXUInputOutputFaultFlagID::PowerInternal3V3:
            {
                HJTypes::Discrete powerOK = GPIUmainPowerMonitor::Power3V3OK();
                return ( ( powerOK == HJTypes::Discrete::Off ) || ( powerOK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::PCXUInputOutputFaultFlagID::PowerInternal3V3M:
            {
                HJTypes::Discrete powerOK = GPIUmainPowerMonitor::Power3V3MOK();
                return ( ( powerOK == HJTypes::Discrete::Off ) || ( powerOK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::PCXUInputOutputFaultFlagID::PowerMonitorCalibration:
            {
                return ( GPIUmainPowerMonitor::Status == ErrorNo::ErrorInvalid );
            }
            case AVX3Types::PCXUInputOutputFaultFlagID::LeaderCommunication:
            {
                return FaultMonitor::LeaderIsMissing();
            }
            case AVX3Types::PCXUInputOutputFaultFlagID::CANPropulsionLineBus:
            {
                CANDriver* pcanDriver = HAL::CANPort( HWMap::CANPort::Cross );
                if ( pcanDriver != nullptr )
                {
                    return pcanDriver->HasFault();
                }
                else
                {
                    return false;
                }
            }
            //
            // Analog Power Faults
            //
            case AVX3Types::PCXUInputOutputFaultFlagID::PowerAnalogue5VA:
            {
                HJTypes::Discrete powerOK = GPIUmainPowerMonitor::Power5VIAOK();
                return ( ( powerOK == HJTypes::Discrete::Off) || ( powerOK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::PCXUInputOutputFaultFlagID::PowerAnalogue14V7A:
            {
                HJTypes::Discrete powerOK = GPIUmainPowerMonitor::Power14V7IAOK();
                return ( ( powerOK == HJTypes::Discrete::Off ) || ( powerOK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::PCXUInputOutputFaultFlagID::PowerAnalogueVREFA:
            {
                HJTypes::Discrete powerOK = GPIUmainPowerMonitor::PowerVREFIAOK();
                return ( ( powerOK == HJTypes::Discrete::Off ) || ( powerOK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::PCXUInputOutputFaultFlagID::PowerAnalogue5VB:
            {
                HJTypes::Discrete powerOK = GPIUmainPowerMonitor::Power5VIBOK();
                return ( ( powerOK == HJTypes::Discrete::Off ) || ( powerOK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::PCXUInputOutputFaultFlagID::PowerAnalogue14V7B:
            {
                HJTypes::Discrete powerOK = GPIUmainPowerMonitor::Power14V7IBOK();
                return ( ( powerOK == HJTypes::Discrete::Off ) || ( powerOK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::PCXUInputOutputFaultFlagID::PowerAnalogueVREFB:
            {
                HJTypes::Discrete powerOK = GPIUmainPowerMonitor::PowerVREFIBOK();
                return ( ( powerOK == HJTypes::Discrete::Off ) || ( powerOK == HJTypes::Discrete::Error ) );
            }
            //
            // I/O Device Faults
            //
            case AVX3Types::PCXUInputOutputFaultFlagID::DigitalOutputDevice:
            {
                // At least one of the Digital O/P Devices reports an Error
                // NOTE that we latch the state from the last time we had the Mux - we cannot clear this without talking
                // to BOTH Output devices again (which only happens when we have the Mux)
                static bool hasFault = false;
                if ( MuxManager::HaveMux() )
                {
                    hasFault = GPIUInputOutputManager::DigitalDeviceFaultIsPresent( false );
                }
                return hasFault;
            }
            case AVX3Types::PCXUInputOutputFaultFlagID::DigitalInputDevice:
            {
                // The Digital Input device (D2) reports an Error - disregards Mux State
                return GPIUInputOutputManager::DigitalDeviceFaultIsPresent( true );
            }
            case AVX3Types::PCXUInputOutputFaultFlagID::AnalogIOControlA:
            {
                // NO control of Analog IO at all - all devices report Errors
                // NOTE that we latch the state from the last time we had the Mux - we cannot clear this without talking
                // to the devices again (which only happens when we have the Mux)
                static bool hasFault = false;
                if ( MuxManager::HaveMux() )
                {
                    hasFault = GPIUInputOutputManager::AllAnalogDevicesHaveFaults( true );
                }
                return hasFault;
            }
            case AVX3Types::PCXUInputOutputFaultFlagID::AnalogIOControlB:
            {
                // NO control of Analog IO at all - all devices report Errors
                // NOTE that we latch the state from the last time we had the Mux - we cannot clear this without talking
                // to the devices again (which only happens when we have the Mux)
                static bool hasFault = false;
                if ( MuxManager::HaveMux() )
                {
                    hasFault = GPIUInputOutputManager::AllAnalogDevicesHaveFaults( false );
                }
                return hasFault;
            }
            case AVX3Types::PCXUInputOutputFaultFlagID::AnalogDeviceA:
            {
                // At least one Analog IO device reports an Error
                // Restrict to input device(s) ONLY if we DON'T have the Mux...
                return GPIUInputOutputManager::AnalogDeviceFaultIsPresent( true, !MuxManager::HaveMux() );
            }
            case AVX3Types::PCXUInputOutputFaultFlagID::AnalogDeviceB:
            {
                // At least one Analog IO device reports an Error
                // Restrict to input device(s) ONLY if we DON'T have the Mux...
                return GPIUInputOutputManager::AnalogDeviceFaultIsPresent( false, !MuxManager::HaveMux() );
            }
            case AVX3Types::PCXUInputOutputFaultFlagID::NonVolatileStorageDevice:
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
            case AVX3Types::PCXUInputOutputFaultFlagID::Number:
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
