/// A Check perfomed on the Propulsion-Lines in the System Model.
///

// Includes
#include "AVX3SystemModel/Layout/Checks/PropulsionLineCheck.h"

using namespace HamJet::RTE::Patterns;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::Types;


// Defines & Macros

// Types

// Local Functions

PropulsionLineCheck::PropulsionLineCheck( SystemModel& systemModel, uint32_t& checkeeIndex,
                                            IFunctor<bool, PropulsionLine&>& checkFunctor ) :
    Location( HJTypes::PropulsionLineLocation::Unknown )
{
    PropulsionLine* pcheckee = GetAndCheckForEnd( systemModel.PropulsionLines(), checkeeIndex );
    if ( pcheckee != nullptr )
    {
        Check( *pcheckee, checkFunctor( *pcheckee ) );
    }
}

void PropulsionLineCheck::Check( const PropulsionLine& checkee, bool result )
{
    Location = checkee.BoundLocation();

    SetResult( result );
}
