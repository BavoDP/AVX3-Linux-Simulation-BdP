/// A class that lets you interact with system directories.
///

// Includes
#include <stdint.h>

// Defines

// Types

namespace HamJet {
namespace RTE {
namespace Utilities
{
/// A directory
///
class Directory
{
public:
    /// Create a directory from a full path given as a null terminated string.
    /// The path may include a file name and be seperated by forward or backward slashes.
    /// The path may be relative or absolute.
    /// It will create as many directories as required
    ///
    Directory( const char* fullPath );

    /// Check whether the directory exists
    ///
    bool Exists();

    /// See GetNextFileNameImplementation
    ///
    template< uint32_t MaxNameLength >
    static bool IGetNextFileName( const char* ppath, const char* pfileExtension, char (&fileName)[MaxNameLength] )
    {
        return GetNextFileName( ppath, pfileExtension, fileName, MaxNameLength );
    };

private:

    /// Static function for finding the first/next file name in the given directory path.
    /// Return false if no file is found.
    /// WARNING!WARNING!WARNING! Use with EXTRA cautious! This MUST be called in a loop until it returns false.
    ///
    static bool GetNextFileName( const char* ppath, const char* pfileExtension, char* pfileName, uint32_t maxNameLength );

    char* _fullPath;
    bool _exists;
};

// Global data

// Macros

// Functions

}
}
}
