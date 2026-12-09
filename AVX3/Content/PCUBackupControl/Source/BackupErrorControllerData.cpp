/// Backup specific error controlling.
///

// Includes
#include "BackupErrorControllerData.h"

#include "SystemModelManager.h"
#include "Cyclers.h"

#include "AVX3SystemTracking/FaultCache.h"

using namespace AVX3;
using namespace HamJet::SystemAccess::AVX3;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::RTE::Collections;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types::HJTypes;

// Not sure why Crossworks requires template<> here, but it keeps it happy...
template<>
const BackupErrorControllerData::ErrorMap BackupErrorControllerData::_Data[]
{
    {
        BackupErrorID::SourceRedundancy,
        []( const BackupFaultCache& backupFaults ) -> ErrorData
        {
            // BIUs are single network nodes - don't have source redundancy faults.
            constexpr Flags fault( PCUBackupControlFaultFlagID::SourceRedundancy );
            return { backupFaults.IsPresent( fault ) };
        }
    },
    {
        BackupErrorID::Power,
        []( const BackupFaultCache& backupFaults ) -> ErrorData
        {
            static ControlStationCycler cycler( true );
            const GlobalControlStationIndex index = cycler.ControlStationIndex();
            if ( index == GlobalControlStationIndexNone )
            {
                constexpr Flags pcuBackupFaults(
                {
                    PCUBackupControlFaultFlagID::PowerInput48V,
                    PCUBackupControlFaultFlagID::PowerOutputBackupBus48V,
                    PCUBackupControlFaultFlagID::PowerInternal5V,
                    PCUBackupControlFaultFlagID::PowerInternal3V3
                } );
                return cycler.CreateErrorData( backupFaults.IsPresent( pcuBackupFaults ) );
            }
            else
            {
                constexpr Flags biuFaults(
                {
                    BIUConsoleFaultFlagID::PowerInput48V,
                    BIUConsoleFaultFlagID::PowerInternal5V,
                    BIUConsoleFaultFlagID::PowerInternal5VExternal,
                    BIUConsoleFaultFlagID::PowerInternal3V3
                } );
                return cycler.CreateErrorData( backupFaults.IsPresent( biuFaults, index ) );
            }
        }
    },
    {
        BackupErrorID::OnOffInput,
        []( const BackupFaultCache& backupFaults ) -> ErrorData
        {
            static ControlStationCycler cycler( false );
            constexpr Flags fault( BIUConsoleFaultFlagID::OnOffButton );
            return cycler.CreateErrorData( backupFaults.IsPresent( fault, cycler.ControlStationIndex() ) );
        }
    },
    {
        BackupErrorID::ThrottleInput,
        []( const BackupFaultCache& backupFaults ) -> ErrorData
        {
            static ControlStationCycler cycler( false );
            constexpr Flags faults(
            {
                BIUConsoleFaultFlagID::RPMMinusButton,
                BIUConsoleFaultFlagID::RPMPlusButton
            } );
            return cycler.CreateErrorData( backupFaults.IsPresent( faults, cycler.ControlStationIndex() ) );
        }
    },
    {
        BackupErrorID::GearboxInput,
        []( const BackupFaultCache& backupFaults ) -> ErrorData
        {
            static ControlStationCycler cycler( false );
            constexpr Flags fault( BIUConsoleFaultFlagID::GearboxButton );
            return cycler.CreateErrorData( backupFaults.IsPresent( fault, cycler.ControlStationIndex() ) );
        }
    },
    {
        BackupErrorID::SteeringInput,
        []( const BackupFaultCache& backupFaults ) -> ErrorData
        {
            static ControlStationCycler cycler( false );
            constexpr Flags faults(
            {
                BIUConsoleFaultFlagID::SteeringMinusButton,
                BIUConsoleFaultFlagID::SteeringPlusButton
            } );
            return cycler.CreateErrorData( backupFaults.IsPresent( faults, cycler.ControlStationIndex() ) );
        }
    },
    {
        BackupErrorID::ReverseInput,
        []( const BackupFaultCache& backupFaults ) -> ErrorData
        {
            static ControlStationCycler cycler( false );
            constexpr Flags faults(
            {
                BIUConsoleFaultFlagID::ReverseMinusButton,
                BIUConsoleFaultFlagID::ReversePlusButton
            } );
            return cycler.CreateErrorData( backupFaults.IsPresent( faults, cycler.ControlStationIndex() ) );
        }
    },
    {
        BackupErrorID::MissingSomeBackup,
        []( const BackupFaultCache& backupFaults ) -> ErrorData
        {
            static ControlStationCycler cycler( false );
            bool exempt = false;
            if ( auto* pstation = SystemModelManager::Instance().SystemModel().FindControlStation( cycler.ControlStationIndex() );
                 pstation != nullptr )
            {
                // Exempt any Control Stations that don't actually have Backup - they are most likely External Control Stations
                exempt = ( pstation->BackupControlSets().Count() == 0 );
            }
            return cycler.CreateErrorData( !(backupFaults.BackupControlSetIsPresentAtStation( cycler.ControlStationIndex() ) || exempt) );
        }
    },
    {
        BackupErrorID::MissingAllBackup,
        []( const BackupFaultCache& backupFaults ) -> ErrorData
        {
            return { !backupFaults.BackupControlSetIsPresent() };
        }
    },
    {
        BackupErrorID::ForeignNodes,
        []( const BackupFaultCache& backupFaults ) -> ErrorData
        {
            constexpr Flags fault( PCUBackupControlFaultFlagID::UnexpectedUnitSeen );
            return { backupFaults.IsPresent( fault )};
        }
    },
    {
        BackupErrorID::SystemConstraintsExceeded,
        []( const BackupFaultCache& backupFaults ) -> ErrorData
        {
            constexpr Flags pcuBackupFault(
            {
                PCUBackupControlFaultFlagID::SystemConstraintsExceeded
            } );
            constexpr Flags biuFault(
            {
                BIUConsoleFaultFlagID::SystemConstraintsExceeded
            } );
            return { backupFaults.IsPresent( pcuBackupFault ) ||
                     backupFaults.IsPresent( biuFault ) };
        }
    },
    {
        BackupErrorID::ParameterKey,
        []( const BackupFaultCache& backupFaults ) -> ErrorData
        {
            // PENDING: CAP2
            return { false };
        }
    },
    // TooManyErrors is not included in this structure, that is handled by the Error Controller itself.
};
