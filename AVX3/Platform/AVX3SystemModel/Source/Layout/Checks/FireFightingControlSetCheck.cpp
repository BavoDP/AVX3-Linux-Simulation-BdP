/// A Check for the FireFightingControlSet in the System Model.
//

// Includes
#include "AVX3SystemModel/Layout/Checks/FireFightingControlSetCheck.h"

using namespace HamJet::RTE::Patterns;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::Types;

FireFightingControlSetCheck::FireFightingControlSetCheck( SystemModel& systemModel,
                                                          uint32_t controlStationIndex,
                                                          uint32_t& fificontrolSetIndex,
                                                          IFunctor<bool, FireFightingControlSet&>& checkFunctor )
{
    Init();

    ControlStation* controlStation = systemModel.ControlStations().ItemIfExists( controlStationIndex );

    if ( controlStation != nullptr )
    {
        if ( FireFightingControlSet* fifiControlSet = GetAndCheckForEnd( controlStation->FireFightingControlSets(), fificontrolSetIndex );
             ( fifiControlSet != nullptr ) )
        {
            Check( *controlStation, *fifiControlSet, checkFunctor( *fifiControlSet ) );
        }
    }
}

void FireFightingControlSetCheck::Init()
{
    AreaIndex = HJTypes::AreaIndex::None;
    ControlStationIndex = HJTypes::ControlStationIndex::None;
    TargetLocation = HJTypes::PropulsionLineLocation::Unknown;
}

void FireFightingControlSetCheck::Check( ControlStation& controlStation, FireFightingControlSet& fificontrolSet, bool result )
{
    AreaIndex = controlStation.AreaIndex();
    ControlStationIndex = controlStation.Index();
    TargetLocation = fificontrolSet.TargetPropulsionLine();

    SetResult( result );
}

