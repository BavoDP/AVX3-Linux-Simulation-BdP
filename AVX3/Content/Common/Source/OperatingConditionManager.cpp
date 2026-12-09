/// Manages the Operating Condition of a node.
///

// Includes
#include "OperatingConditionManager.h"

#include "HamRTime/Diagnostics/Trace.h"

using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::Types;

namespace AVX3
{
    // Local data
    OperatingConditionSTM OperatingConditionManager::_operatingConditionSTM = OperatingConditionSTM();

    // Class Implementation
    void OperatingConditionManager::Init()
    {
        // Do nothing

        // The Init function is used as a cue to developers when the operating condition begins
        // (i.e. one of the very first things, even before OS and hardware initialisation).
    }

    void OperatingConditionManager::HardwareInitialised()
    {
        Trace::WriteLineIf( _Trace, "%s:", __FUNCTION__ );
        _operatingConditionSTM.HardwareInitialised();
    }

    void OperatingConditionManager::FunctionsInitialised()
    {
        Trace::WriteLineIf( _Trace, "%s:", __FUNCTION__ );
        _operatingConditionSTM.FunctionsInitialised();
    }


    void OperatingConditionManager::HandleCriticalFault()
    {
        Trace::WriteLineIf( _Trace, "%s:", __FUNCTION__ );
        _operatingConditionSTM.CriticalFault();
    }

    void OperatingConditionManager::HandleCriticalFaultsHealed()
    {
        Trace::WriteLineIf( _Trace, "%s:", __FUNCTION__ );
        _operatingConditionSTM.CriticalFaultsHealed();
    }

    void OperatingConditionManager::HandleNonCriticalFault()
    {
        Trace::WriteLineIf( _Trace, "%s:", __FUNCTION__ );
        _operatingConditionSTM.NonCriticalFault();
    }

    void OperatingConditionManager::HandleNonCriticalFaultsHealed()
    {
        Trace::WriteLineIf( _Trace, "%s:", __FUNCTION__ );
        _operatingConditionSTM.NonCriticalFaultsHealed();
    }


    void OperatingConditionManager::HandleCommsEstablished()
    {
        Trace::WriteLineIf( _Trace, "%s:", __FUNCTION__ );
        _operatingConditionSTM.CommsEstablished();
    }

    void OperatingConditionManager::HandleCommsLost()
    {
        Trace::WriteLineIf( _Trace, "%s:", __FUNCTION__ );
        _operatingConditionSTM.CommsLost();
    }


    void OperatingConditionManager::HandleMembershipEstablished()
    {
        Trace::WriteLineIf( _Trace, "%s:", __FUNCTION__ );
        _operatingConditionSTM.MembershipEstablished();
    }

    void OperatingConditionManager::HandleLeaderMissing()
    {
        Trace::WriteLineIf( _Trace, "%s:", __FUNCTION__ );
        _operatingConditionSTM.LeaderMissing();
    }

    void OperatingConditionManager::HandleStoppedActive()
    {
        Trace::WriteLineIf( _Trace, "%s:", __FUNCTION__ );
        _operatingConditionSTM.Stopped();
    }

    void OperatingConditionManager::HandleStoppedCancelled()
    {
        Trace::WriteLineIf( _Trace, "%s:", __FUNCTION__ );
        _operatingConditionSTM.StoppedCancelled();
    }


    void OperatingConditionManager::HandleLeadershipEstablished()
    {
        Trace::WriteLineIf( _Trace, "%s:", __FUNCTION__ );
        _operatingConditionSTM.LeadershipEstablished();
    }

    void OperatingConditionManager::HandleAllMembersLostTrust()
    {
        Trace::WriteLineIf( _Trace, "%s:", __FUNCTION__ );
        _operatingConditionSTM.AllMembersLostTrust();
    }


    AVX3Types::OperatingCondition OperatingConditionManager::OperatingCondition()
    {
        AVX3Types::OperatingCondition condition = AVX3Types::OperatingCondition::NonFunctional;

        OperatingConditionSTM::State nodeOperatingCondition = _operatingConditionSTM.GetState();

        if (_operatingConditionSTM.InNonParticipating())
        {
            condition = AVX3Types::OperatingCondition::NonParticipating;
        }
        else if (_operatingConditionSTM.InOperational())
        {
            if (nodeOperatingCondition == OperatingConditionSTM::State::FullyOperational)
            {
                condition = AVX3Types::OperatingCondition::FullyOperational;
            }
            else if (nodeOperatingCondition == OperatingConditionSTM::State::OperationalWithNonCriticalFaults)
            {
                condition = AVX3Types::OperatingCondition::OperationalWithNonCriticalFaults;
            }
            else
            {
                // Should never happen (the above are the only Operational states), return NonFunctional
            }
        }
        else
        {
            // NonFunctional
        }

        return condition;
    }

    bool OperatingConditionManager::IsOperational()
    {
        return _operatingConditionSTM.InOperational();
    }

    OperatingConditionSTM::State OperatingConditionManager::OperatingConditionState()
    {
        return _operatingConditionSTM.GetState();
    }

}
