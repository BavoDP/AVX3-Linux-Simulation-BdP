/// A Check for the RemoteControlSets in the System Model.
/// Handles both Standard and Three Axis Control Sets
///
/// @file RemoteControlSetCheck.cpp
/// @date 12/03/2019
///

// Includes
#include "AVX3SystemModel/Layout/Checks/RemoteControlSetCheck.h"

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

RemoteControlSetCheck::RemoteControlSetCheck( SystemModel& systemModel,
                                              uint32_t& controlSetIndex,
                                              HJTypes::ControlSetType& controlSetType,
                                              IFunctor<bool, RemoteControlSet&>& checkFunctor )
{
    Init();

    // This one cannot use the GetAndCheckForEnd base class functionality
    // as it needs to be able to handle iterating over all Types of Control Set.
    // Note that every possible control flow path must call either Next, End or Continue
    // to set the MoreToCheck flag correctly.
    RemoteControlSet* pcontrolSet = nullptr;

    if ( controlSetType == HJTypes::ControlSetType::Standard )
    {
        pcontrolSet = systemModel.StandardControlSets().ItemIfExists( controlSetIndex );
        if ( ( pcontrolSet == nullptr ) ||
             ( systemModel.StandardControlSets().IsLastValidIndex( controlSetIndex ) ) )
        {
            // Either there are no Standard Control Sets, or this is the last one.
            if ( systemModel.ThreeAxisControlSets().Count() > 0 )
            {
                // We can Continue on to Three Axis Control Sets.
                // PENDING: Boost Control Sets not yet supported, but should slot in below.
                controlSetType = HJTypes::ControlSetType::ThreeAxis;
                Continue( controlSetIndex );
            }
            else
            {
                // No other Control Set Types present
                End( controlSetIndex );
            }
        }
        else
        {
            // Got a Standard Control Set and there's at least one more!
            Next( controlSetIndex );
        }
    }
    else
    {
        // The desired ControlSetType is not Standard.
        // Do nothing and let the following code handle this case.
    }


    // This may be called immediately after the Standard Control Set failed to Get,
    // or in the next call if it was the last one.
    if ( ( pcontrolSet == nullptr ) &&
         ( controlSetType == HJTypes::ControlSetType::ThreeAxis ) )
    {
        pcontrolSet = systemModel.ThreeAxisControlSets().ItemIfExists( controlSetIndex );
        if ( ( pcontrolSet == nullptr ) ||
             ( systemModel.ThreeAxisControlSets().IsLastValidIndex( controlSetIndex ) ) )
        {
            // Either there are no Three Axis Control Sets, or this is the last one.
            // We're at the end, so reset the Control Set Type back to Standard for next time.
            // PENDING: Boost Control Sets not yet supported, but should slot in with similar logic below.
            controlSetType = HJTypes::ControlSetType::Standard;
            End( controlSetIndex );
        }
        else
        {
            // Got a Three Axis Control Set and there's at least one more!
            Next( controlSetIndex );
        }
    }
    else
    {
        // There is a Standard Control Set or the desired ControlSetType is not Three Axis.
        // Do nothing and let the following code handle this case.
    }

    if ( pcontrolSet != nullptr )
    {
        // Note: Can't use controlSetType at this point as it is the type for
        // the NEXT call, not this one!
        Check( *pcontrolSet, pcontrolSet->Type(), checkFunctor( *pcontrolSet ) );
    }
}

RemoteControlSetCheck::RemoteControlSetCheck( SystemModel& systemModel,
                                              uint32_t& controlSetIndex,
                                              IFunctor<bool, StandardControlSet&>& checkFunctor )
{
    Init();

    StandardControlSet* pcontrolSet = GetAndCheckForEnd( systemModel.StandardControlSets(), controlSetIndex );
    if ( pcontrolSet != nullptr )
    {
        Check( *pcontrolSet, checkFunctor( *pcontrolSet ) );
    }
}

RemoteControlSetCheck::RemoteControlSetCheck( SystemModel& systemModel,
                                              uint32_t& controlSetIndex,
                                              IFunctor<bool, ThreeAxisControlSet&>& checkFunctor )
{
    Init();

    ThreeAxisControlSet* pcontrolSet = GetAndCheckForEnd( systemModel.ThreeAxisControlSets(), controlSetIndex );
    if ( pcontrolSet != nullptr )
    {
        Check( *pcontrolSet, checkFunctor( *pcontrolSet ) );
    }
}

void RemoteControlSetCheck::Init()
{
    AreaIndex = HJTypes::AreaIndex::None;
    ControlStationIndex = HJTypes::ControlStationIndex::None;
    OperatingPositionIndex = HJTypes::OperatingPositionIndex::None;
    ControlSetIndex = HJTypes::ControlSetIndex::None;
    ControlSetType = HJTypes::ControlSetType::None;
}

void RemoteControlSetCheck::Check( StandardControlSet& controlSet, bool result )
{
    Check( static_cast<RemoteControlSet&>( controlSet ),
           HJTypes::ControlSetType::Standard,
           result );
}

void RemoteControlSetCheck::Check( ThreeAxisControlSet& controlSet, bool result )
{
    Check( static_cast<RemoteControlSet&>( controlSet ),
           HJTypes::ControlSetType::ThreeAxis,
           result );
}

void RemoteControlSetCheck::Check( RemoteControlSet& controlSet,
                                   HJTypes::ControlSetType controlSetType,
                                   bool result )
{
    AreaIndex = controlSet.ParentOperatingPosition()->ParentControlStation()->ParentArea()->Index();
    ControlStationIndex = controlSet.ParentOperatingPosition()->ParentControlStation()->Index();
    OperatingPositionIndex = controlSet.ParentOperatingPosition()->Index();
    ControlSetIndex = controlSet.Index();
    ControlSetType = controlSetType;

    SetResult( result );
}
