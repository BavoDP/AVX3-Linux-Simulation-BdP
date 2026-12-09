/// The Support Operation to identify and program a node in the system
///

// Includes
#include "IdentifyAndProgramNode.h"
#include "Programmer.h"

#include "HamRTime/Diagnostics/Trace.h"

using namespace AVX3;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Protocols;
using namespace HamJet::RTE::Diagnostics;

// Class Implementation
IdentifyAndProgramNode::IdentifyAndProgramNode( const AVX3Protocol::SupportOperationsSync& operationData,
                                                HamJet::Comms::Network::NetworkPortReference networkReference )
{
    Trace::WriteLine( __FUNCTION__ );
    Programmer::Start( operationData.ProgrammingNodeGUID, networkReference );
}

IdentifyAndProgramNode::~IdentifyAndProgramNode()
{
    Trace::WriteLine( __FUNCTION__ );
    Programmer::Stop();
}

PercentageShort IdentifyAndProgramNode::Poll()
{
    Programmer::Tick();
    return Programmer::Progress();
}
