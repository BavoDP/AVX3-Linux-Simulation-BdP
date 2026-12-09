/// Linux Platform specific implementation for Splash Screen Selector
///

// Includes
#include "SplashScreenSelector.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "HamRTime/Diagnostics/Debug.h"
#include <pthread.h>
#include <semaphore.h>
#include <iostream>
#include <fstream>
#include <cstring>

using namespace AVX3;
using namespace HamJet::RTE::Diagnostics;


// Local data
namespace
{
    static pthread_t splashScreenSelectorThread;
    // Writer should signal the Semaphore when a write is required,
    // Reader should wait on the Semaphore before reading
    static sem_t splashScreenSelectorSemaphore;
}


// Constant data
const char* SplashScreenSelectFilePath = "/mnt/small/splashScreenSelect";


// Local Functions
static void* SplashScreenSelectorThreadFunc( void* ptr )
{
    for (;;)
    {
        // Wait for our signal from the CommandTask
        sem_wait( &splashScreenSelectorSemaphore );

        // Take a copy (atomic) of the value we are about to write, so it can't change underneath us
        SplashScreenSelector::SplashScreenID value = SplashScreenSelector::CurrentScreenID();

        std::ofstream file;
        file.open( SplashScreenSelectFilePath );
        // First line is the path to the Image...
        file << SplashScreenSelector::ScreenPath( value ) << SplashScreenSelector::ScreenName( value ) << std::endl;
        // Second line is the current ID value...
        file << (unsigned)value << std::endl;
        file.close();
    }

    return nullptr;
}


// Class Implementation

void SplashScreenSelector::Init()
{
    std::ifstream file( SplashScreenSelectFilePath );
    if ( file.is_open() )
    {
        std::string line;
        if ( std::getline( file, line ) )
        {
            // First line is the path to the Image...
            strcpy( _pathToSplashScreenImage, line.c_str() );
            if ( std::getline( file, line ) )
            {
                // Second line is the current ID value...
                bool dummy = false;
                _currentScreenID.DetectChange( dummy, static_cast<SplashScreenID>( std::stoi( line ) ) );
            }
        }
    }
    Trace::WriteLineIf( _Trace, "%s: Path = %s; ID = %u", __FUNCTION__, _pathToSplashScreenImage, (uint32_t)_currentScreenID );
}

void SplashScreenSelector::SaveToFile()
{
    static bool threadCreated = false;
    if ( !threadCreated )
    {
        int result = sem_init( &splashScreenSelectorSemaphore, 0, 0 );
        _DEBUG_ASSERT_( result == 0 );

        result = pthread_create( /* thread_ptr */ &splashScreenSelectorThread,
                                 /* attr */ nullptr,
                                 /* thread function */ &SplashScreenSelectorThreadFunc,
                                 /* args */ nullptr );
        _DEBUG_ASSERT_( result == 0 );

        threadCreated = true;
    }

    Trace::WriteLineIf( _Trace, "%s: Path = %s; ID = %u", __FUNCTION__, _pathToSplashScreenImage, (uint32_t)_currentScreenID );
    sem_post( &splashScreenSelectorSemaphore );
}
