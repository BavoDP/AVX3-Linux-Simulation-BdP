/// A Check for the OperatorHMIs in the System Model.
///
/// @file OperatorHMICheck.cpp
/// @date 12/03/2019
///

// Includes
#include "AVX3SystemModel/Layout/Checks/OperatorHMICheck.h"

using namespace HamJet::RTE::Patterns;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::Types;


// Defines & Macros

// Types

// External Functions & Data

// Global data

// Local data

// Constant data

// Local Functions

OperatorHMICheck::OperatorHMICheck( SystemModel& systemModel,
                                    uint32_t& operatorHMIIndex,
                                    OperatorHMIToBool& checkFunctor,
                                    OperatorHMIToBool& filterFunctor ) :
    AreaIndex( HJTypes::AreaIndex::None ),
    ControlStationIndex( HJTypes::ControlStationIndex::None ),
    OperatingPositionIndex( HJTypes::OperatingPositionIndex::None )
{
    // Find the first that matches the filter, or end the loop with nullptr we hit the end:
    OperatorHMI* poperatorHMI = nullptr;
    bool moreToCheck = true;
    while ( ( poperatorHMI == nullptr ) && moreToCheck )
    {
        poperatorHMI = GetAndCheckForEnd( systemModel.OperatorHMIs(), operatorHMIIndex );
        if ( ( poperatorHMI != nullptr ) && !filterFunctor( *poperatorHMI ) )
        {
            // Doesn't match the filter, doesn't count
            poperatorHMI = nullptr;
        }
        // We can't just call MoreToCheck() inline in the while condition directly,
        // as we need to call it after GetAndCheckForEnd, including on the first loop.
        moreToCheck = MoreToCheck();
    }

    if ( poperatorHMI != nullptr )
    {
        Check( *poperatorHMI, checkFunctor( *poperatorHMI ) );
    }
}

void OperatorHMICheck::Check( const OperatorHMI& operatorHMI, bool result )
{
    // All OperatorHMIs should be built properly, which means all of these pointer deferences should be safe
    AreaIndex = operatorHMI.ParentControlStation()->ParentArea()->Index();
    ControlStationIndex = operatorHMI.ParentControlStation()->Index();
    OperatingPositionIndex = operatorHMI.ParentOperatingPosition()->Index();

    SetResult( result );
}
