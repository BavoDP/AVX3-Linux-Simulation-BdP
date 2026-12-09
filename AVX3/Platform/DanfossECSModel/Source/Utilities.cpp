/// Utility functions for working with DanfossEECS Model
///

// Includes

#include "DanfossECSModel/Utilities.h"

using namespace HamJet::Types;
using namespace HamJet::Types::DanfossECSTypes;

using HamJet::Data::Utilities::Discretionary;

namespace HamJet::Models::System::DanfossECS::Utilities
{
    HJTypes::OperationalStatus GetStatus( Discretionary<V2ConverterState> v2State, Discretionary<V1ConverterStatusFlags> v1Status )
    {
        // V2 Style
        if ( v2State.HasValue() )
        {
            switch ( v2State.Value() )
            {
            case V2ConverterState::NotRunning:
            case V2ConverterState::Tripped:
                return HJTypes::OperationalStatus::Offline;
            case V2ConverterState::Running:
                return HJTypes::OperationalStatus::Online;
            case V2ConverterState::CommunicationError:
            case V2ConverterState::CommunicationInitializing:
            case V2ConverterState::CommunicationLoss:
            default:
                // Comms error - we don't know whether it's running or not
                return HJTypes::OperationalStatus::Invalid;
            }
        }

        // V1 Style
        if ( v1Status.HasValue() )
        {
            if ( v1Status.Value().Contains( V1ConverterStatusFlagID::Running ) &&
                 !v1Status.Value().Contains( V1ConverterStatusFlagID::CANFailure ) )
            {
                return HJTypes::OperationalStatus::Online;
            }
            else
            {
                return HJTypes::OperationalStatus::Offline;
            }
        }

        return HJTypes::OperationalStatus::Invalid;
    }

    HJTypes::OperationalStatus GetStatus( DanfossECSTypes::V1ModuleState moduleState )
    {
        switch ( moduleState )
        {
        case V1ModuleState::Initializing:
        case V1ModuleState::Tripped:
        case V1ModuleState::AppError:
        case V1ModuleState::Offline:
            return HJTypes::OperationalStatus::Offline;
        case V1ModuleState::PendingOnline:
            return HJTypes::OperationalStatus::PendingOnline;
        case V1ModuleState::Online:
            return HJTypes::OperationalStatus::Online;
        case V1ModuleState::PendingOffline:
            return HJTypes::OperationalStatus::PendingOffline;
        default:
            return HJTypes::OperationalStatus::Invalid;
        }
    }
}
