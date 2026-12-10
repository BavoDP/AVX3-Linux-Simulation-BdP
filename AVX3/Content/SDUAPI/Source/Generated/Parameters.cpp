/// Parameter access for Node.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ParameterGen/Source/ParameterGen.py
/// XML Model:
///     BuildTools/CodeGen/ParameterGen/Source/ParameterCodeModel.py
/// Generator Command Line:
///     -a SDUAPI -t ../Common//Templates/Parameters.cpp.tmpl -o Source/Generated/Parameters.cpp -d ../../Platform/AVX3Types/Definitions/Types.xml,../../Platform/HJTypes/Definitions/Types.xml,../../Platform/NMEA0183Types/Definitions/Types.xml,../../Platform/XCTypes/Definitions/Types.xml -p ../../Platform/AVX3Protocol/Definitions/Protocol.xml ../..//Platform/AVX3ParameterDefinitions/NodeParameterPGs.xml
///
/// $generated
///

#include <utility>
#include "Parameters.h"
#include "ParameterManager.h"
#include "AVX3Protocol/Protocol.h"
#include "HJFileSystem/FileSystem.h"
#include "AVX3NodeDataStore/NodeDataManager.h"
#include "HJIdentity/NodeIdentity.h"

#include "AutopilotManager.h"

using namespace AVX3;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Protocols;
using namespace HamJet::Repositories::System::AVX3Node;
using namespace HamJet::RTE::Collections;
using namespace HamJet::Characteristics::Identity;

// Parameter Access for SDUAPI

// PG RAM copies
namespace
{
    AVX3Protocol::AnalogueOutput analogueOutput;
    AVX3Protocol::AutopilotInterface autopilotInterface;
}


void ParameterManager::ReloadParameters()
{
    LoadPG( &analogueOutput, AVX3Protocol::PGNumber::PGNAnalogueOutput, ParameterInstance::None, true );
    if ( !HamJet::Protocols::IsValid( std::as_const( analogueOutput ) )
         || !AutopilotManager::CheckParameters( std::as_const( analogueOutput ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        analogueOutput = {};
    }

    LoadPG( &autopilotInterface, AVX3Protocol::PGNumber::PGNAutopilotInterface );
    if ( !HamJet::Protocols::IsValid( std::as_const( autopilotInterface ) )
         || !AutopilotManager::CheckParameters( std::as_const( autopilotInterface ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        autopilotInterface = {};
    }

}

/// Check the parameters for a level of consistency and supportability.
///
/// If the check fails on a Commanded set of Parameters, the Command should be ignored.
/// If the check fails on a Loaded set of Parameters, the Parameters exposed to the Node App should remain defaulted.
/// In the latter case, the file is left unmodified.
///
/// These are not checks on whether the Parameters are sensible or normal, they are checks on whether the Node App can actually deliver what's being asked of it.
/// Sensible and normal can change over time, and Field Support is therefore responsible for that.
/// However Field Support does not know the implementation details or hardware to the same level of the Node App code, so here is where we can provide
/// guarantees to the Node App that the Parameters it receives will be suitable for its implementation and environment.
///
bool ParameterManager::CheckParameters( uint32_t pgn,
                                        ParameterInstance instance,
                                        const uint8_t* pdata, uint32_t dataCount )
{
    // dataCount may be larger than we understand the PG to be - we want to save the entire
    // content so that FS can write the 'latest' PG, and node apps will just understand
    // their (potentially older/unextended) versions. In this usecase, we check what we can ...

    switch ( pgn )
    {
        case AVX3Protocol::PGNAnalogueOutput:
        {
            AVX3Protocol::AnalogueOutput pg;
            if ( pg.UnpackFromBytes( pdata, dataCount ) )
            {
                return ( HamJet::Protocols::IsValid( std::as_const( pg ) )
                         && AutopilotManager::CheckParameters( std::as_const( pg ) )
                    );
            }
            else
            {
                return false;
            }
        }
        case AVX3Protocol::PGNAutopilotInterface:
        {
            AVX3Protocol::AutopilotInterface pg;
            if ( pg.UnpackFromBytes( pdata, dataCount ) )
            {
                return ( HamJet::Protocols::IsValid( std::as_const( pg ) )
                         && AutopilotManager::CheckParameters( std::as_const( pg ) )
                    );
            }
            else
            {
                return false;
            }
        }
    }

    // If we don't understand it, let it go.
    // We don't check this means we won't be using this parameter locally in this node.
    // We may use it on other node app - the other node app will do the check.
    // We may use it for future extension - we will do the check by then.
    return true;
}

bool ParameterManager::SetupNextParametersFileRequest( uint8_t index,
                                                       AVX3Protocol::ParameterFileParameterPairs& fields )
{
    // Clear the fields first. If we don't end up setting up anything, it will be empty.
    fields.Clear();
    switch ( index )
    {
        case 0:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNAnalogueOutput - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( NodeDataManager::BindingDesignReference() );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::None );
            return true;
        }
        case 1:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNAutopilotInterface - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( DesignReference::None );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::None );
            return true;
        }
    }

    // Not handled - no more file to request.
    return false;
}

// Analogue Output
HamJet::Types::HJTypes::AutopilotFeedbackType AnalogueOutputParameters::Type()
{
    return analogueOutput.Type;
}
HamJet::Types::HJTypes::VoltageBipolar AnalogueOutputParameters::VoltagePort()
{
    return analogueOutput.VoltagePort;
}
HamJet::Types::HJTypes::VoltageBipolar AnalogueOutputParameters::VoltageMid()
{
    return analogueOutput.VoltageMid;
}
HamJet::Types::HJTypes::VoltageBipolar AnalogueOutputParameters::VoltageStarboard()
{
    return analogueOutput.VoltageStarboard;
}
HamJet::Types::HJTypes::Frequency AnalogueOutputParameters::FrequencyPort()
{
    return analogueOutput.FrequencyPort;
}
HamJet::Types::HJTypes::Frequency AnalogueOutputParameters::FrequencyMid()
{
    return analogueOutput.FrequencyMid;
}
HamJet::Types::HJTypes::Frequency AnalogueOutputParameters::FrequencyStarboard()
{
    return analogueOutput.FrequencyStarboard;
}
HamJet::Types::HJTypes::PercentageUnipolar AnalogueOutputParameters::DutyCyclePort()
{
    return analogueOutput.DutyCyclePort;
}
HamJet::Types::HJTypes::PercentageUnipolar AnalogueOutputParameters::DutyCycleMid()
{
    return analogueOutput.DutyCycleMid;
}
HamJet::Types::HJTypes::PercentageUnipolar AnalogueOutputParameters::DutyCycleStarboard()
{
    return analogueOutput.DutyCycleStarboard;
}
HamJet::Types::HJTypes::CurrentUltraLow AnalogueOutputParameters::CurrentPort()
{
    return analogueOutput.CurrentPort;
}
HamJet::Types::HJTypes::CurrentUltraLow AnalogueOutputParameters::CurrentMid()
{
    return analogueOutput.CurrentMid;
}
HamJet::Types::HJTypes::CurrentUltraLow AnalogueOutputParameters::CurrentStarboard()
{
    return analogueOutput.CurrentStarboard;
}
HamJet::Types::HJTypes::PercentageUnipolar AnalogueOutputParameters::OutputMonitorTolerance()
{
    return analogueOutput.OutputMonitorTolerance;
}
HamJet::Types::HJTypes::AnalogOutputSource AnalogueOutputParameters::Source()
{
    return analogueOutput.Source;
}
 AnalogueOutputParameters::()
{
    return analogueOutput.;
}

// Autopilot Interface
HamJet::Types::HJTypes::AutopilotInputType AutopilotInterfaceParameters::Type()
{
    return autopilotInterface.Type;
}
HamJet::Types::HJTypes::TimeIntervalShort AutopilotInterfaceParameters::BangBangInputSlewRate()
{
    return autopilotInterface.BangBangInputSlewRate;
}
HamJet::Types::HJTypes::VoltageBipolar AutopilotInterfaceParameters::AnalogueInputPort()
{
    return autopilotInterface.AnalogueInputPort;
}
HamJet::Types::HJTypes::VoltageBipolar AutopilotInterfaceParameters::AnalogueInputMid()
{
    return autopilotInterface.AnalogueInputMid;
}
HamJet::Types::HJTypes::VoltageBipolar AutopilotInterfaceParameters::AnalogueInputStarboard()
{
    return autopilotInterface.AnalogueInputStarboard;
}
 AutopilotInterfaceParameters::()
{
    return autopilotInterface.;
}

