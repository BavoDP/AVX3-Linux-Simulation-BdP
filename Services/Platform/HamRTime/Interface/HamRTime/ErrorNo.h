/// Error numbers
///

#pragma once

// Includes

// Types

/// Global error codes. Inspired by "errno.h".
///
/// PENDING: The ordering of these *roughly* corresponds to the POSIX
/// errno.h ordering, but perhaps we should match up the actual numbers
/// as well -- to make it easier to cast to our error codes from a
/// POSIX code if we use library functions which give an errno.
///
enum ErrorNo
{
    /// No error                = 0
    ErrorOK = 0,
    /// Unknown error           = 1
    ErrorUnknown,
    /// Out of memory or space  = 2
    ErrorNoMem,
    /// Illegal argument        = 3
    ErrorIllegal,
    /// Invalid state           = 4
    ErrorInvalid,
    /// No space left           = 5
    ErrorNoSpace,
    /// No such entry           = 6
    ErrorNoEntry,
    /// Result is truncated     = 7
    ErrorTruncated,
    /// Version mismatch        = 8
    ErrorVersion,
    /// Operation timed out     = 9
    ErrorTimeout,
    /// Undefined internal error        = 10
    ErrorInternal,
    /// Resource unavailable, try again = 11
    ErrorAgain,
    /// Permission denied               = 12
    ErrorAccess,
    /// Already exists                  = 13
    ErrorExists,
    /// Reverted to using default values= 14
    ErrorDefaulted,
    /// Operation not supported (ENOTSUP)   = 15
    ErrorNotSupported,
    /// Sub system not initialised          = 16
    ErrorNotInitialised,
    /// Device not found                    = 17
    ErrorNoDevice,
    /// Device invalid                      = 18
    ErrorInvalidDevice,
    /// Battery low.  Used for Status enums = 19
    ErrorBatteryLow,
    /// Item cannot be written              = 20
    ErrorReadOnly,
    /// Command has been started and is running in the background.
    /// Different from ErrorAgain           = 21
    ErrorStarted,
    /// Error while talking to or working with an onboard device    = 22
    ErrorDevice,

    ErrorUser = 100
};


// Global data

// Macros

// Functions
// Returns "ErrorOK", "ErrorUnknown", etc. Never returns nullptr.
const char* ToString( ErrorNo error );

// Returns the comments above the enum values (or something close).
// Designed for consumption by humans.
// Never returns nullptr.
const char* ToFriendlyString( ErrorNo error );
