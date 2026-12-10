


///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ErrorAndNotificationsGen/Source/ErrorAndNotificationsGen.py
/// XML Model:
///     BuildTools/CodeGen/ErrorAndNotificationsGen/Source/ErrorAndNotificationsCodeModel.py
/// Generator Command Line:
///     -t ../Common/Templates/OptionalErrorCheckers.cpp.tmpl -o Source/Generated/HJECSErrorCheckers.cpp -d ../../Platform/AVX3Types/Definitions/Types.xml,../../Platform/HJTypes/Definitions/Types.xml,../../Platform/XCTypes/Definitions/Types.xml -D origin=HJECS ../../Platform/AVX3NotificationDefinitions/ElectricalSystemErrorsAndNotifications.xml
///
/// $generated
///

#include "HJECSErrors.h"
#include "Generated/ElectricalSystemErrorControllerData.h"

#include "HJECSErrors.h"

using namespace AVX3::HJECSErrors;

using namespace AVX3;
using namespace AVX3::HJECSErrors;
using namespace HamJet::Types;

using HamJet::Types::AVX3Types::ElectricalSystemErrorID;

// The full set of HJECS faults checked by this implementation, partitioned by cycler.
// Required for masking Errors using the OtherCheckedFault method.
// Also useful for auditing.
namespace Checked
{
    namespace ElectricalControlSystem
    {
    }

}

void ElectricalSystemErrorControllerData::CheckHJECSErrors()
{
    // ElectricControlSystem:
    {
        ElectricalControlSystemCycler cycler;
        do
        {
            const auto subCode = cycler.ErrorSubCode().Key();
            // Electrical Control System Fault
            {
                {
                    if ( NoActiveModelFieldErrors )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ElectricalControlSystemFault, subCode );
                    }
                }
            }

        } while ( cycler.Next() );

        // Not supported for HJECS:
        // - Battery Converter 24V Supply Redundancy
        // - Battery Space Gas Detected (ECS)
        // - Electrical Control System 24V Supply Redundancy
        // - Electrical Control System Battery Comms
        // - Battery Control System Comms Redundancy
        // - Electrical Control System 24V Supply
        // - Electrical Control System IO Terminal
    }

}
