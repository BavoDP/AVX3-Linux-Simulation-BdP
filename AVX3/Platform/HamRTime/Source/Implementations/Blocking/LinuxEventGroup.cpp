/// Notifies one or more waiting threads that an event has occurred.
///
/// @file   LinuxEventGroup.cpp
/// @date   11/08/2015
///

// Includes
#include <stdint.h>
#include <time.h>
#include <cstring>
#include <errno.h>

#include "LinuxEventGroup.h"
#include "HamRTime/Blocking/EventGroup.h"
#include "HamRTime/Diagnostics/Debug.h"

// Defines & Macros

#define NS_PER_SEC 1000000000ULL
#define NS_PER_MS  1000000ULL

// Types

// External Functions & Data

// Global data

// Local data

// Constant data

// Local Functions

// Class Implementation

namespace HamJet {
namespace RTE {
namespace Blocking
{

    uint64_t getTime_ns(void)
    {
        struct timespec now;
        int result;

        result = clock_gettime(CLOCK_MONOTONIC, &now);

        _DEBUG_ASSERT_(result == 0);

        return ((uint64_t)now.tv_sec) * NS_PER_SEC + now.tv_nsec;
    }

    EventGroup* EventGroup::Create()
    {
        EventGroup* pLinuxEventGroup = new LinuxEventGroup();
        _DEBUG_ASSERT_(pLinuxEventGroup != nullptr);
        return pLinuxEventGroup;
    }

    LinuxEventGroup::LinuxEventGroup()
    {

        int error;
        pthread_condattr_t cond_attr;

        _eventSet = 0;
        _savedEventSet = 0;

        // Set the clock attribute becase we want to do timeouts.
        error = pthread_condattr_init(&cond_attr);
        _DEBUG_ASSERT_(error == 0);

        error = pthread_condattr_setclock(&cond_attr, CLOCK_MONOTONIC);
        _DEBUG_ASSERT_(error == 0);

        error = pthread_cond_init(&_cv, &cond_attr);
        _DEBUG_ASSERT_(error == 0);

        error = pthread_mutex_init(&_mutex, NULL);
        _DEBUG_ASSERT_(error == 0);
    }

    void LinuxEventGroup::Set(uint32_t eventId)
    {
        uint32_t newEventSet;
        int error;

        error = pthread_mutex_lock(&_mutex);
        _DEBUG_ASSERT_(error == 0);

        newEventSet= _eventSet | eventId;

        // Only do a wake up if the eventSet changes.
        if (newEventSet != _eventSet)
        {
            _eventSet = newEventSet;
            error = pthread_cond_signal(&_cv);
            _DEBUG_ASSERT_(error == 0);
        }

        error = pthread_mutex_unlock(&_mutex);
        _DEBUG_ASSERT_(error == 0);
    }

    bool LinuxEventGroup::IsEventSet(uint32_t eventId)
    {
        return (_savedEventSet & eventId) != 0;
    }

    uint32_t LinuxEventGroup::WaitForNotification(uint32_t eventId,
                                                  uint32_t timeout /* ms*/)
    {
        struct timespec then;
        uint64_t now_ns;
        uint64_t then_ns;
        bool infinite_wait = true;
        int error;

        // If we have a timeout then calculate it.
        if (timeout != InfiniteTimeout)
        {
            now_ns = getTime_ns();
            then_ns = now_ns + timeout * NS_PER_MS;

            then.tv_sec = then_ns / NS_PER_SEC;
            then.tv_nsec = then_ns % NS_PER_SEC;
            infinite_wait = false;
        }


        error = pthread_mutex_lock(&_mutex);
        _DEBUG_ASSERT_(error == 0);


        while ((eventId &  _eventSet) == 0 &&
               (infinite_wait || (getTime_ns() < then_ns) ))
        {
            if (infinite_wait)
            {

                error = pthread_cond_wait(&_cv, &_mutex);
                _DEBUG_ASSERT_(error == 0);
            }
            else
            {
                error = pthread_cond_timedwait(&_cv, &_mutex, &then);
                _DEBUG_ASSERT_(error == 0 || error == ETIMEDOUT);
            }
        }
        _savedEventSet = _eventSet;
        _eventSet = 0;

        error = pthread_mutex_unlock(&_mutex);
        _DEBUG_ASSERT_(error == 0);

        return _savedEventSet;
    }

    bool LinuxEventGroup::Wait(uint32_t eventId, uint32_t timeout)
    {
        uint32_t result = WaitForNotification(eventId, timeout);

        return result != 0;
    }

    uint32_t LinuxEventGroup::WaitForAny(uint32_t timeout)
    {
        return WaitForNotification(~0, timeout);
    }

}   // namespace Blocking
}   // namespace RTE
}   // namespace HamJet
