/// Mock the SupportOperationsController for unit testing

// Includes
#include "SupportOperationsController.h"
#include "SoftwareCompatibilityChecker.h"

using namespace AVX3;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types::HJTypes;

// Same as in SupportOperationsController.cpp
GUID32 SupportOperationsController::ProgrammingNodeGUID()
{
    GUID32 programmingNodeGUID = GUID32::None;
    if ( ( Operation() == SupportOperation::IdentifyAndProgramNodeOnNetwork0 ) ||
         ( Operation() == SupportOperation::IdentifyAndProgramNodeOnNetwork1 ) )
    {
        SoftwareCompatibilityChecker::DiscoveredNode* pprogrammingNode =
            SoftwareCompatibilityChecker::GetNextSoftwareUpdateNode( Operation() == SupportOperation::IdentifyAndProgramNodeOnNetwork0 );
        if ( pprogrammingNode != nullptr )
        {
            programmingNodeGUID = pprogrammingNode->NodeGUID;
        }
    }
    else
    {
        // Default to None.
    }

    return programmingNodeGUID;
}