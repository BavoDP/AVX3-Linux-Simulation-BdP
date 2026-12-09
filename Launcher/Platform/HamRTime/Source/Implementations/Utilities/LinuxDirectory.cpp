/// A class that lets you interact with system directories.
///

// Includes
#include "HamRTime/Utilities/Directory.h"
#include "HamRTime/Utilities/StringHelper.h"
#include "HamRTime/Diagnostics/Debug.h"

#include <dirent.h>

// Defines

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions

namespace HamJet {
namespace RTE {
namespace Utilities
{

Directory::Directory( const char* fullPath )
{
    // Not Implemented for Linux.
    _DEBUG_ASSERT_( false );
}

// Check whether the directory exists
//
bool Directory::Exists()
{
    // Not Implemented for Linux.
    _DEBUG_ASSERT_( false );
    return false;
}

bool Directory::GetNextFileName( const char* ppath, const char* pfileExtension, char* pfileName, uint32_t maxNameLength )
{
    bool success = false;
    static DIR* pdir = nullptr;
    struct dirent* pent;

    if ( ( pdir != nullptr ) || ( pdir = opendir( ppath ) ) != nullptr )
    {
        bool errorOccur = false;
        while ( !errorOccur && !success && ( ( pent = readdir( pdir ) ) != nullptr ) )
        {
            if ( StringHelper::EndsWith( pent->d_name, pfileExtension ) )
            {
                if ( StringHelper::Copy( pfileName, maxNameLength, pent->d_name ) > 0 )
                {
                    success = true;
                }
                else
                {
                    // Failed to copy name.
                    errorOccur = true;
                }
            }
            else
            {
                // Doesn't match our extension - Move on...
            }
        }

        if ( pent == nullptr )
        {
            // Done with it now.
            closedir( pdir );
            pdir = nullptr;
        }
    }

    return success;
}

}
}
}
