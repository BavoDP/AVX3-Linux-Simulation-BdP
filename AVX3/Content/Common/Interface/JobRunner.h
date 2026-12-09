/// A working class that waits on a group of Events, and then runs a list of jobs.
///
/// @file   JobRunner.h
/// @date   15/09/2015
///

#pragma once


// Includes
#include <stdint.h>
#include "Job.h"
#include "PerformanceMonitor.h"

#include "HJTypes/Types.h"
#include "HamRTime/Blocking/EventGroup.h"


// Defines

// Types

namespace AVX3
{
    class JobRunner
    {
    public:
        explicit JobRunner( uint32_t maxAttempts, PerformanceMonitor::DedicatedSlot runTimeSlot ) :
            _MaxAttempts( maxAttempts ),
            _runTimeSlot( runTimeSlot ),
            _slowestJobTime( 0 ),
            _slowestJobDescription{ 0 }
        { };

        void Run( HamJet::RTE::Blocking::EventGroup* peventsToWaitOn, uint32_t timeout, IJob** pworkload );

        HamJet::Types::HJTypes::TimeInterval SlowestRunTime() const
        {
            return _slowestJobTime;
        }

        const char* SlowestDescription() const
        {
            return _slowestJobDescription;
        }
    private:
        const uint32_t _MaxAttempts;
        static constexpr uint32_t _MaxDescriptionLength = 80;

        PerformanceMonitor::DedicatedSlot _runTimeSlot;
        HamJet::Types::HJTypes::TimeInterval _slowestJobTime;
        char _slowestJobDescription[_MaxDescriptionLength];
    };

}
// namespace AVX3


// Global data

// Macros

// Functions
