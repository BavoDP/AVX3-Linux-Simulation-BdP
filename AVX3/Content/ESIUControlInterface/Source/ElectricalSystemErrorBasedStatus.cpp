/// An Electrical System Error Based Status is an XCTypes "MonitoredStatus" value, based on the presence of certain ElectricalSystemErrorIDs.
/// Preferentially, if any Errors within the alarmErrorIDs set are present (matching the given subCode) the status will be Alarm.
/// If not, the Errors within the warningErrorID set are checked, and if any are present, the status will be Warning.
/// If none of the relevant Errors with a matching subCode are present the status will be returned as OK.
/// This has the limitation that if there are Too Many Errors for the ElectricalSystemErrorController to deal with,
/// any additional Warning or Alarm Status (over and above the fixed Capacity of the Error List) will not be able to be detected
/// even if the underlying component value is faulty. This problem is shared with Alarms, so at least it will be consistent.
///

#include "ElectricalSystemErrorBasedStatus.h"
#include "ESIUControlInterfaceModelManager.h"
#include "ErrorList.h"

using HamJet::RTE::Collections::Span;
using HamJet::Types::XCTypes::MonitoredStatus;
using HamJet::Types::AVX3Types::ElectricalSystemErrorID;

MonitoredStatus AVX3::ElectricalSystemErrorBasedStatus( Span<const ElectricalSystemErrorID*> alarmErrorIDs,
                                                        Span<const ElectricalSystemErrorID*> warningErrorIDs,
                                                        ElectricalSystemSubCode subCode )
{
    // This is only usable in the ESIUControlInterface Node App:
    auto& modelManger = static_cast<ESIUControlInterfaceModelManager&>( ESIUControlInterfaceModelManager::Instance() );
    if ( const auto* plocalErrorController = modelManger.LocalElectricalSystemErrorController();
         ( plocalErrorController != nullptr ) && !plocalErrorController->ElectricalSystemErrorList().IsDysfunctional() )
    {
        const auto& errorList = plocalErrorController->ElectricalSystemErrorList().Value();
        if ( ErrorList::CheckForErrors( errorList, alarmErrorIDs, subCode ) )
        {
            return MonitoredStatus::Alarm;
        }
        else if ( ErrorList::CheckForErrors( errorList, warningErrorIDs, subCode ) )
        {
            return MonitoredStatus::Warning;
        }
        // else: fall through to end
    }
    // else: System Model not yet built

    // No Alarms or Warnings were detected (or detectable)
    return MonitoredStatus::OK;
}