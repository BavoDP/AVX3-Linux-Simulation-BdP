/// A class that lets you interact with system directories.
///

// Includes
#include "HamRTime/Utilities/Directory.h"
#include "HamRTime/Utilities/StringHelper.h"
#include <Windows.h>
// Defines

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions

namespace
{
    // PENDING: uncohesive API design here, as Directory::Exists() is also a thing, but doesn't really do what it advertises.
    //  Intention is to put in a quick fix here, and refactor API in the near future.
    bool DirectoryExists( const char* path )
    {
        DWORD fileAttributes = GetFileAttributes( path );

        // PENDING: would be better to call GetLastError() and print something to the console if this fails.
        return fileAttributes != INVALID_FILE_ATTRIBUTES &&
            fileAttributes & FILE_ATTRIBUTE_DIRECTORY;
    }
}

namespace HamJet {
namespace RTE {
namespace Utilities
{

Directory::Directory( const char* fullPath )
{
    // We need to iterate each sub-directory and create if they don't exist because a path to a *file*
    // can be passed as an argument. But the file doesn't have to exist, so we can't just call *Exists()*
    // on the argument.

    _exists = true;

    _fullPath = _strdup( fullPath );
    char directory[MAX_PATH];
    char* p = _fullPath;
    uint8_t index = 0;

    while ( *p != '\0' && index < MAX_PATH )
    {
        // copy the character into the directory string
        directory[index++] = *p++;
        if ( *p == '\\' || *p == '/' )
        {
            // null terminate
            directory[index] = '\0';

            if ( !DirectoryExists( directory ) )
            {
                if ( !CreateDirectory( directory, NULL ) )
                {
                    _exists = false;
                    break;
                }
            }
            // else - keep iterating directories
        }
    }
}

// Check whether the directory exists
//
bool Directory::Exists()
{
    return _exists;
}

bool Directory::GetNextFileName( const char* ppath, const char* pfileExtension, char* pfileName, uint32_t maxNameLength )
{
    bool success = false;
    char searchPath[MAX_PATH] = { '\0' };
    StringHelper::Copy( searchPath, StringHelper::Length( ppath ), ppath );
    StringHelper::Concatenate( searchPath, MAX_PATH, "*" );
    StringHelper::Concatenate( searchPath, MAX_PATH, pfileExtension );

    static HANDLE findHandle = nullptr;
    WIN32_FIND_DATA findFileData;

    if ( findHandle == nullptr )
    {
        if ( ( ( findHandle = FindFirstFile( searchPath, &findFileData ) ) != INVALID_HANDLE_VALUE ) &&
             ( StringHelper::Copy( pfileName, maxNameLength, findFileData.cFileName ) > 0 ) )
        {
            success = true;
        }
    }
    else if ( ( FindNextFile( findHandle, &findFileData ) != 0 ) &&
              ( StringHelper::Copy( pfileName, maxNameLength, findFileData.cFileName ) > 0 ) )
    {
        success = true;
    }
    else
    {
        // Done with it now.
        FindClose( findHandle );
        findHandle = nullptr;
    }

    return success;
}

}
}
}
