/// A working class that waits on a group of Events, and then runs a list of jobs.
///

// Includes
#include "JobRunner.h"
#include "HamRTime/Timing/SystemTick.h"
#include "HamRTime/Utilities/StringHelper.h"

using namespace HamJet::Types::HJTypes;
using namespace HamJet::RTE::Timing;
using namespace HamJet::RTE::Utilities;
using namespace HamJet::RTE::Diagnostics;

// Defines

// Types

// Global data

// Macros

// Functions

namespace AVX3
{
    void JobRunner::Run( HamJet::RTE::Blocking::EventGroup* peventsToWaitOn, uint32_t timeout, IJob** pworkload )
    {
        for (;;)
        {
            // This blocks until we receive an event, or the timeout
            // NOTE that we ignore the returned set of events
            (void)( peventsToWaitOn->WaitForAny(timeout) );

            ScopedInterval interval( PerformanceMonitor::Diagnostic( _runTimeSlot ) );

            uint32_t jobsToDoMask = 0;
            uint32_t attempts = 0;

            // Spin through available jobs and check if they need work
            for ( uint32_t i = 0; pworkload[i] != nullptr; i++ )
            {
                jobsToDoMask |= (pworkload[i]->NeedsWork() << i);
            }

            // Spin through jobs needing work and continue to do work until its all done
            while ( (jobsToDoMask != 0) && (++attempts <= _MaxAttempts) )
            {
                auto jobsDoingMask = jobsToDoMask;
                uint32_t i = 0;

                while ( jobsDoingMask != 0 )
                {
                    if ( jobsDoingMask & 1 )
                    {
                        uint32_t startTick = SystemTick::GetTickCount();

                        jobsToDoMask = (jobsToDoMask & ~(1 << i)) | ( ((uint32_t)pworkload[i]->DoWork() & 1) << i );

                        uint32_t runtime = SystemTick::GetTickCount() - startTick;

                        if ( runtime > _slowestJobTime && runtime <= TimeInterval::Maximum)
                        {
                            // This job is our new slowest!
                            _slowestJobTime = runtime;
                            pworkload[i]->GetDescription( _slowestJobDescription, _MaxDescriptionLength );
                        }
                    }

                    jobsDoingMask >>= 1;
                    i++;
                }
            }
        }
        // for (;;)
    }

}
// namespace AVX3
