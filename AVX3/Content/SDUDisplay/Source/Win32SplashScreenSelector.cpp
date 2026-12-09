/// Win32 Platform specific implementation for Splash Screen Selector
///
/// NOTE: This is Win32!!! Do whatever thou wilt!!!
///
/// One of the files here needs to be read directly by SDUQTGUI - and it doesn't know *anything* about our HJ NVFileSystem - it uses
/// QFile's and QTextStream's to talk directly to the OS File System.
/// So we will do similar here - talk directly to the OS File System via ofstream and ifstream.
///

// Includes
#include "SplashScreenSelector.h"
#include "HJConsoleApp/Configuration.h"
#include "HamRTime/Diagnostics/Trace.h"
#include <fstream>
#include <string>

using namespace AVX3;
using namespace HamJet::RTE::Diagnostics;

namespace
{
    char nvStorePath[_MAX_PATH] = "\0";
}


void SplashScreenSelector::Init()
{
    // If no configuration given, this defaults to ".\\SDU0\\com_0\\mnt\\small\\splashScreenSelect"
    sprintf_s( nvStorePath, sizeof( nvStorePath ), "%s\\SDU%u\\com_0\\mnt\\small\\splashScreenSelect", Configuration::Get( "HW", "nvstore", "", "." ),
                                                                                                       Configuration::GetUInt( "HW", "unitinstance" ) );

    std::ifstream file( nvStorePath );
    if ( file.is_open() )
    {
        std::string line;
        if ( std::getline( file, line ) )
        {
            // First line is the path to the Image...
            strcpy_s( _pathToSplashScreenImage, line.c_str() );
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
    std::ofstream file( nvStorePath );
    // First line is the path to the Image...
    file << PathToSplashScreenImage() << std::endl;
    // Second line is the current ID value...
    file << (unsigned)CurrentScreenID() << std::endl;
    file.close();
    Trace::WriteLineIf( _Trace, "%s: Path = %s; ID = %u", __FUNCTION__, _pathToSplashScreenImage, (uint32_t)_currentScreenID );
}
