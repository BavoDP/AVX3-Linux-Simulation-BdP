/// Utility functions that are commonly useful for NotificationData implementations (checking and consolidating Errors and other conditions), pulled out to reduce duplication.
/// Naming conventions are such that "Check" functions return a bool for whether the condition is active.
/// "NotificationIsPresent" functions return a bool indication whether the cycler is exhausted (moreToDo) and take an isActive out variable by reference.

#pragma once

#include "AVX3SystemModel/SystemModel.h"
#include "Context.h"
#include "Notification.h"
#include "Cyclers.h"
#include "HJDataUtilities/Enum.h"

namespace AVX3::NotificationDataUtilities
{
    /// Conveniently get the Notification SubCodeKey for the Local Propulsion-Line.
    /// Only works for Nodes with Context::LocalPropulsionLineLocation defined.
    ///
    inline Notification::SubCodeKeyType LocalPropulsionLineSubcodeKey()
    {
        return HamJet::Models::SystemModels::AVX3::NotificationSubCode::CreateKey( Context::PropulsionLineLocation() );
    }

    using PropulsionLineCheckFunction = bool( const HamJet::Models::SystemModels::AVX3::PropulsionLine& );

    /// "Check" functions return a bool for whether the condition is active:

    /// Returns the value of a PropulsionLineCheck function, when called on the Local Propulsion-Line.
    /// Returns false if the check is nullptr, or the Local Propulsion-Line is not present in the given SystemModel.
    /// Only works for Nodes with Context::LocalPropulsionLineLocation defined.
    ///
    bool CheckLocalPropulsionLine( PropulsionLineCheckFunction* pcheck );

    /// Check the given PropulsionLine for the given PropulsionLineErrorIDs. This may not seem to be doing much by itself, but it enforces that
    /// the correct list is checked for the given ErrorID type.
    ///
    bool CheckForPropulsionLineErrors( const HamJet::Models::SystemModels::AVX3::PropulsionLine& propulsionLine,
                                       HamJet::RTE::Collections::Span<const HamJet::Types::AVX3Types::PropulsionLineErrorID*> plineErrors );

    /// Check the given PropulsionLine for the given BackupErrorIDs. This may not seem to be doing much by itself, but it enforces that
    /// the correct list is checked for the given ErrorID type.
    ///
    bool CheckForBackupErrors( const HamJet::Models::SystemModels::AVX3::PropulsionLine& propulsionLine,
                               HamJet::RTE::Collections::Span<const HamJet::Types::AVX3Types::BackupErrorID*> backupErrors );

    /// Check the given PropulsionLine for both the given PropulsionLineErrorIDs and BackupErrorIDs
    ///
    bool CheckForAllPropulsionLineAndBackupErrors( const HamJet::Models::SystemModels::AVX3::PropulsionLine& propulsionLine,
                                                   HamJet::RTE::Collections::Span<const HamJet::Types::AVX3Types::PropulsionLineErrorID*> plineErrors,
                                                   HamJet::RTE::Collections::Span<const HamJet::Types::AVX3Types::BackupErrorID*> backupErrors );

    /// "NotificationIsPresent" functions return a bool indication whether the cycler is exhausted( moreToDo ) and take an isActive out variable by reference:

    /// Note: There used to be more ElectricalSystemNotificationIsPresent overloads, which were in use before the ElectricalSystemErrorsAndNotifications CodeGen work.
    /// If a new overload is required, check the svn blame on this comment and see if the one you need can be re-instated, saving some work.

    bool ElectricalSystemNotificationIsPresent( HamJet::RTE::Collections::Span<const HamJet::Types::AVX3Types::ElectricalSystemErrorID*> errorList,
                                                PropulsionInverterCycler& cycler,
                                                bool& isActive, Notification::SubCodeKeyType& subCode );

    bool RemoteNotificationIsPresent( const HamJet::Models::SystemModels::AVX3::RemoteErrorController::RemoteErrorListSource* perrorListSource,
                                      HamJet::RTE::Collections::Span<const HamJet::Types::AVX3Types::RemoteErrorID*> errorList,
                                      ElectricalSystemCycler& cycler,
                                      bool& isActive, Notification::SubCodeKeyType& subCode );

    bool RemoteOrElectricalSystemNotificationIsPresent( const HamJet::Models::SystemModels::AVX3::RemoteErrorController::RemoteErrorListSource* perrorListSource,
                                                        HamJet::RTE::Collections::Span<const HamJet::Types::AVX3Types::RemoteErrorID*> remoteErrorList,
                                                        HamJet::RTE::Collections::Span<const HamJet::Types::AVX3Types::ElectricalSystemErrorID*> electricalSytemErrorList,
                                                        ElectricalSystemCycler& cycler,
                                                        bool& isActive, Notification::SubCodeKeyType& subCode );
}

