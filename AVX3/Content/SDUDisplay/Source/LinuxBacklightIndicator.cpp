/// The Linux specific implementation of an adjustable indicator that controls the Backlight.
///

// Includes
#include "BacklightIndicator.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "HamRTime/Compatibility.h"

#include <pthread.h>
#include <semaphore.h>
#include <iostream>
#include <fstream>
using namespace std;

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>

using namespace AVX3;


// Local data
namespace
{
    static pthread_t _backlightThread;
    static sem_t _backlightSemaphore;
    // ** Inter-thread communications value **
    // Writer should update value and signal _backlightSemaphore,
    // Reader should wait on _backlightSemaphore before reading
    static uint8_t _backlightValue;
}

// Constant data
const char* BacklightFile = "/var/tmp/hal/backlight/brightness";
const char* BacklightRestoreFile = "/mnt/small/backlight_restore";

// Local Functions
void WriteBacklightToFile( uint8_t level, const char* pfilename )
{
    ofstream myfile;
    myfile.open( pfilename );
    myfile << unsigned( level ) << endl;
    myfile.close();
}

static void* BacklightThreadFunc( void *ptr )
{
    for (;;)
    {
        // Wait for our signal from the CommandTask (i.e. a call to BacklightIndicator::SetLevel())
        sem_wait( &_backlightSemaphore );

        // Take a copy (atomic) of the backlight level we are about to write, so it can't change
        // underneath us
        uint8_t level = _backlightValue;

        // Set the backlight
        WriteBacklightToFile( level, BacklightFile );

        // Set the backlight restore file (what it will be set to on power cycle)
        WriteBacklightToFile( level, BacklightRestoreFile );
    }

    return NULL;
}


// Class Implementation

void BacklightIndicator::SetLevel( uint16_t level, bool calibrated, bool ramped )
{
    (void)calibrated;
    (void)ramped;

    static bool threadCreated = false;
    if ( !threadCreated )
    {
        int result = sem_init( &_backlightSemaphore, 0, 0 );
        _DEBUG_ASSERT_( result == 0 );

        result = pthread_create( /* thread_ptr */ &_backlightThread,
                                 /* attr */ nullptr,
                                 /* thread function */ &BacklightThreadFunc,
                                 /* args */ nullptr );
        _DEBUG_ASSERT_( result == 0 );

        threadCreated = true;
    }

    BacklightLevel backlightLevel = ConvertLevelToBacklightLevel( level );

    if ( backlightLevel != _currentLevel )
    {
        HamJet::RTE::Diagnostics::Trace::WriteLine( "Setting Backlight level to %d", backlightLevel );
        _currentLevel = backlightLevel;

        // It turns out that writing to the backlight (/var/tmp/hal/backlight/brightness - which is symlinked
        // to /sys/class/backlight/backlight/brightness) can take a long time (typically 30-40ms,
        // but occasionally 500-800ms). Doing this here blocks the entire command thread, and can result in the
        // PDU queue between the main and command thread fulling up, and the Main thread blocking too! Rather
        // disastrous! It can result in various SourceFunctionality/SourceRedundancy/LeaderCommunications faults
        // and DisplayLost alarms. So, the task of performing the writes has been spun off to a separate thread,
        // so we simply need to signal here and carry on our merry way ...
        _backlightValue = (uint8_t)_currentLevel;
        sem_post( &_backlightSemaphore );
    }
}
