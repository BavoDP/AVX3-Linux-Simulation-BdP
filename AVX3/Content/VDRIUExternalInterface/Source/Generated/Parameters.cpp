/// Parameter access for Node.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ParameterGen/Source/ParameterGen.py
/// XML Model:
///     BuildTools/CodeGen/ParameterGen/Source/ParameterCodeModel.py
/// Generator Command Line:
///     -a VDRIUExternalInterface -t ../Common//Templates/Parameters.cpp.tmpl -o Source/Generated/Parameters.cpp -d ../../Platform/AVX3Types/Definitions/Types.xml,../../Platform/HJTypes/Definitions/Types.xml,../../Platform/NMEA0183Types/Definitions/Types.xml,../../Platform/XCTypes/Definitions/Types.xml -p ../../Platform/AVX3Protocol/Definitions/Protocol.xml ../..//Platform/AVX3ParameterDefinitions/NodeParameterPGs.xml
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


using namespace AVX3;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Protocols;
using namespace HamJet::Repositories::System::AVX3Node;
using namespace HamJet::RTE::Collections;
using namespace HamJet::Characteristics::Identity;

// Parameter Access for VDRIUExternalInterface

// PG RAM copies
namespace
{
    AVX3Protocol::VoyageDataRecorderInterface voyageDataRecorderInterface;
}


void ParameterManager::ReloadParameters()
{
    LoadPG( &voyageDataRecorderInterface, AVX3Protocol::PGNumber::PGNVoyageDataRecorderInterface );
    if ( !HamJet::Protocols::IsValid( std::as_const( voyageDataRecorderInterface ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        voyageDataRecorderInterface = {};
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
        case AVX3Protocol::PGNVoyageDataRecorderInterface:
        {
            AVX3Protocol::VoyageDataRecorderInterface pg;
            if ( pg.UnpackFromBytes( pdata, dataCount ) )
            {
                return ( HamJet::Protocols::IsValid( std::as_const( pg ) )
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
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNVoyageDataRecorderInterface - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( DesignReference::None );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::None );
            return true;
        }
    }

    // Not handled - no more file to request.
    return false;
}

// Voyage Data Recorder Interface
HamJet::Types::HJTypes::FrequencyHigh VoyageDataRecorderInterfaceParameters::BaudRate()
{
    return voyageDataRecorderInterface.BaudRate;
}
HamJet::Types::NMEA0183Types::TalkerID VoyageDataRecorderInterfaceParameters::TalkerIdentifier()
{
    return voyageDataRecorderInterface.TalkerIdentifier;
}
HamJet::Types::AVX3Types::VoyageDataReportMode VoyageDataRecorderInterfaceParameters::ReportMode()
{
    return voyageDataRecorderInterface.ReportMode;
}
HamJet::Types::AVX3Types::VoyageDataSentenceRate VoyageDataRecorderInterfaceParameters::ALRAlarmRate()
{
    return voyageDataRecorderInterface.ALRAlarmRate;
}
HamJet::Types::AVX3Types::VoyageDataSentenceRate VoyageDataRecorderInterfaceParameters::PRCPropulsionRemoteControlRate()
{
    return voyageDataRecorderInterface.PRCPropulsionRemoteControlRate;
}
HamJet::Types::AVX3Types::VoyageDataSentenceRate VoyageDataRecorderInterfaceParameters::RPMRevolutionPerMinuteRate()
{
    return voyageDataRecorderInterface.RPMRevolutionPerMinuteRate;
}
HamJet::Types::AVX3Types::VoyageDataSentenceRate VoyageDataRecorderInterfaceParameters::RORRudderOrderAngleRate()
{
    return voyageDataRecorderInterface.RORRudderOrderAngleRate;
}
HamJet::Types::AVX3Types::VoyageDataSentenceRate VoyageDataRecorderInterfaceParameters::RSARudderSensorAngleRate()
{
    return voyageDataRecorderInterface.RSARudderSensorAngleRate;
}
HamJet::Types::AVX3Types::VoyageDataSentenceRate VoyageDataRecorderInterfaceParameters::XDRJetBearingOilSwitchTempRate()
{
    return voyageDataRecorderInterface.XDRJetBearingOilSwitchTempRate;
}
HamJet::Types::AVX3Types::VoyageDataSentenceRate VoyageDataRecorderInterfaceParameters::XDRJetBearingOilPT100TempRate()
{
    return voyageDataRecorderInterface.XDRJetBearingOilPT100TempRate;
}
HamJet::Types::AVX3Types::VoyageDataSentenceRate VoyageDataRecorderInterfaceParameters::XDRJetHydraulicOilRate()
{
    return voyageDataRecorderInterface.XDRJetHydraulicOilRate;
}
HamJet::Types::AVX3Types::VoyageDataSentenceRate VoyageDataRecorderInterfaceParameters::XDRFeedbackRate()
{
    return voyageDataRecorderInterface.XDRFeedbackRate;
}
HamJet::Types::AVX3Types::VoyageDataSentenceRate VoyageDataRecorderInterfaceParameters::XDRDemandRate()
{
    return voyageDataRecorderInterface.XDRDemandRate;
}
HamJet::Types::AVX3Types::VoyageDataSentenceRate VoyageDataRecorderInterfaceParameters::ZDATimeAndDateRate()
{
    return voyageDataRecorderInterface.ZDATimeAndDateRate;
}
HamJet::Types::AVX3Types::VoyageDataSentenceRate VoyageDataRecorderInterfaceParameters::FLTActiveFaultRate()
{
    return voyageDataRecorderInterface.FLTActiveFaultRate;
}
HamJet::Types::AVX3Types::VoyageDataSentenceRate VoyageDataRecorderInterfaceParameters::JSNJetSensorDataRate()
{
    return voyageDataRecorderInterface.JSNJetSensorDataRate;
}
HamJet::Types::AVX3Types::VoyageDataSentenceRate VoyageDataRecorderInterfaceParameters::RRCJetSteeringDemandRate()
{
    return voyageDataRecorderInterface.RRCJetSteeringDemandRate;
}
HamJet::Types::AVX3Types::VoyageDataSentenceRate VoyageDataRecorderInterfaceParameters::RSXJetSteeringFeedbackRate()
{
    return voyageDataRecorderInterface.RSXJetSteeringFeedbackRate;
}
HamJet::Types::AVX3Types::VoyageDataSentenceRate VoyageDataRecorderInterfaceParameters::FFIFireFightingRate()
{
    return voyageDataRecorderInterface.FFIFireFightingRate;
}
HamJet::Types::AVX3Types::VoyageDataSentenceRate VoyageDataRecorderInterfaceParameters::SMPStationMappingRate()
{
    return voyageDataRecorderInterface.SMPStationMappingRate;
}
HamJet::Types::AVX3Types::VoyageDataSentenceRate VoyageDataRecorderInterfaceParameters::SVRSystemVersionRate()
{
    return voyageDataRecorderInterface.SVRSystemVersionRate;
}
 VoyageDataRecorderInterfaceParameters::()
{
    return voyageDataRecorderInterface.;
}

