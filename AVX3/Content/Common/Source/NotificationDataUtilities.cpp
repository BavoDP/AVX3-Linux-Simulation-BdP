/// Utility functions that are commonly useful for NotificationData implementations (checking and consolidating Errors and other conditions), pulled out to reduce duplication.
///

#include "NotificationDataUtilities.h"
#include "ElectricalSystemSubCode.h"
#include "SystemModelManager.h"
#include "ErrorList.h"
#include "ErrorSubCode.h"

using namespace AVX3;

using namespace HamJet::RTE::Collections;
using namespace HamJet::Models::SystemModels::AVX3;

using namespace HamJet::Types;

namespace
{
    bool MatchByScope( const ElectricalSystem& es, const HJTypes::ElectricalSystemScope& targetScope )
    {
        return es.Scope() == targetScope;
    }

    /// Check the given interface for the given set of errors, restricted to the given subCode.
    /// If the interface has any of the relevant errors, returns true, otherwise false.
    bool CheckForElectricalSystemErrors( const ElectricalSystemInterface* pinterface,
                                         Span<const AVX3Types::ElectricalSystemErrorID*> electricalSystemErrors,
                                         ElectricalSystemSubCode subCode )
    {
        // We expect to always be given an interface, our callers just can't guarantee it:
        _DEBUG_ASSERT_( pinterface != nullptr );
        const auto* pcontroller = ( pinterface != nullptr ) ? pinterface->ElectricalSystemErrorController() : nullptr;
        // Electrical System Interfaces in the remote System Model should *always* have an Electrical System Error Controller
        _DEBUG_ASSERT_( pcontroller != nullptr );
        return  ( pcontroller != nullptr ) && ErrorList::CheckForErrors( pcontroller->ElectricalSystemErrorList().Value(), electricalSystemErrors, subCode );
    }

    bool ElectricalSystemBasedRemoteNotificationIsPresent( const RemoteErrorController::RemoteErrorListSource* perrorListSource,
                                                           Span<const AVX3Types::RemoteErrorID*> errorList,
                                                           ElectricalSystemCycler& cycler, bool& isActive,
                                                           Notification::SubCodeKeyType& subCode )
    {
        subCode = cycler.NotificationSubCode();
        if ( const auto scope = cycler.Scope();
             IsValid( scope ) )
        {
            if ( perrorListSource != nullptr )
            {
                isActive = ErrorList::CheckForErrors( perrorListSource->Value(), errorList, ErrorSubCode{ scope } );
            }
        }
        return cycler.Next();
    }

    /// NotificationIsPresent function to cover all Propulsion-Line Based Cyclers.
    /// Checks ALL Electrical System Interfaces that match the Scope given by the cycler.
    /// Advances the cycler, sets the isActive and subCode reference variables, and returns whether the cycler is exhausted.
    ///
    template<typename PropulsionLineBasedCycler>
    bool PropulsionLineBasedNotificationIsPresent( Span<const AVX3Types::ElectricalSystemErrorID*> errorList,
                                                   PropulsionLineBasedCycler& cycler, bool& isActive,
                                                   Notification::SubCodeKeyType& subCode )
    {
        subCode = cycler.NotificationSubCode();
        if ( const auto* ppropulsionLine = cycler.PropulsionLine();
             ppropulsionLine != nullptr )
        {
            const auto& electricMachines = ppropulsionLine->ElectricMachineInterfaces();
            isActive = std::any_of( electricMachines.begin(), electricMachines.end(),
                                    [&]( const auto& iter )
                                    {
                                        return CheckForElectricalSystemErrors( iter.Item().ProviderElectricalSystemInterface(), errorList, cycler.ErrorSubCode() );
                                    } );
        }
        else
        {
            isActive = false;
        }
        return cycler.Next();
    }

 }

bool NotificationDataUtilities::CheckLocalPropulsionLine( PropulsionLineCheckFunction* pcheck )
{
    if ( pcheck == nullptr )
    {
        return false;
    }

    SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    if ( const auto* ppropulsionLine = systemModel.FindPropulsionLine( Context::PropulsionLineLocation() );
         ppropulsionLine != nullptr )
    {
        return ( *pcheck )( *ppropulsionLine );
    }

    // Couldn't find the local Propulsion-Line
    return false;
}

bool NotificationDataUtilities::CheckForPropulsionLineErrors( const PropulsionLine& propulsionLine,
                                                              Span<const AVX3Types::PropulsionLineErrorID*> plineErrors )
{
    return ErrorList::CheckForErrors( propulsionLine.PropulsionErrorController()->PropulsionLineErrorList().Value(), plineErrors );
}

bool NotificationDataUtilities::CheckForBackupErrors( const PropulsionLine& propulsionLine,
                                                      Span<const AVX3Types::BackupErrorID*> backupErrors )
{
    return ErrorList::CheckForErrors( propulsionLine.PropulsionErrorController()->BackupErrorList().Value(), backupErrors );
}

bool NotificationDataUtilities::CheckForAllPropulsionLineAndBackupErrors( const PropulsionLine& propulsionLine,
                                                                          Span<const AVX3Types::PropulsionLineErrorID*> plineErrors,
                                                                          Span<const AVX3Types::BackupErrorID*> backupErrors )
{
    return CheckForPropulsionLineErrors( propulsionLine, plineErrors ) || CheckForBackupErrors( propulsionLine, backupErrors );
}


bool NotificationDataUtilities::ElectricalSystemNotificationIsPresent( Span<const AVX3Types::ElectricalSystemErrorID*> errorList,
                                                                       PropulsionInverterCycler& cycler,
                                                                       bool& isActive, Notification::SubCodeKeyType& subCode )
{
    return PropulsionLineBasedNotificationIsPresent( errorList, cycler, isActive, subCode );
}

bool NotificationDataUtilities::RemoteNotificationIsPresent( const HamJet::Models::SystemModels::AVX3::RemoteErrorController::RemoteErrorListSource* perrorListSource,
                                                             Span<const AVX3Types::RemoteErrorID*> errorList,
                                                             ElectricalSystemCycler& cycler, bool& isActive,
                                                             Notification::SubCodeKeyType& subCode )
{
    return ElectricalSystemBasedRemoteNotificationIsPresent( perrorListSource, errorList, cycler, isActive, subCode );
}

