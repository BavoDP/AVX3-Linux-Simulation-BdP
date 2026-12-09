/// The Win32 specific implementation of an adjustable indicator that controls the Backlight.
///

// Includes
#include "BacklightIndicator.h"
#include "HJConsoleApp/Configuration.h"
#include "HamRTime/Diagnostics/Trace.h"
#include <cstdio>
#include <fstream>

using namespace AVX3;
using namespace HamJet::RTE::Diagnostics;


namespace
{
    char restoreFilePath[_MAX_PATH] = "\0";
}

// Local Functions

void BacklightIndicator::SetLevel( uint16_t level, bool calibrated, bool ramped )
{
    (void)calibrated;
    (void)ramped;

    BacklightLevel backlightLevel = ConvertLevelToBacklightLevel( level );

    if ( backlightLevel != _currentLevel )
    {
        Trace::WriteLine( "Setting Backlight level to %d", backlightLevel );
        _currentLevel = backlightLevel;

        if ( restoreFilePath[0] == '\0' )
        {
            // If no configuration given, this defaults to ".\\SDU0\\com_0\\mnt\\small\\backlight_restore"
            sprintf_s( restoreFilePath, sizeof( restoreFilePath ), "%s\\SDU%u\\com_0\\mnt\\small\\backlight_restore", Configuration::Get( "HW", "nvstore", "", "." ),
                                                                                                                      Configuration::GetUInt( "HW", "unitinstance" ) );
        }
        std::ofstream file( restoreFilePath );
        file << (unsigned)backlightLevel << std::endl;
        file.close();
    }
}
