/// Junk that should be deleted 
///
/// Contains defines, typedefs and macros to maintain backwards compatibility with code that uses it
///
/// No new code should include this file intentionally, and under no circumstances should it use it.
/// As old code is improved the parts no longer required should be deleted.
///
///

#pragma once

/// OTHER Definitions

// Types

// Global data

// Translate Win32-peculiar '_DEBUG' to more commonly used 'DEBUG'
#if defined _DEBUG
    #if !defined DEBUG
        #define DEBUG   1
    #endif // ifndef DEBUG
#endif // ifdef _DEBUG
