/// Error numbers
///

// Includes
#include "HamRTime/ErrorNo.h"


// Functions
const char* ToString( ErrorNo error )
{
    switch ( error )
    {
    case ErrorOK:
        return "Error OK";
    case ErrorUnknown:
        return "Error Unknown";
    case ErrorNoMem:
        return "Error No Mem";
    case ErrorIllegal:
        return "Error Illegal";
    case ErrorInvalid:
        return "Error Invalid";
    case ErrorNoSpace:
        return "Error No Space";
    case ErrorNoEntry:
        return "Error No Entry";
    case ErrorTruncated:
        return "Error Truncated";
    case ErrorVersion:
        return "Error Version";
    case ErrorTimeout:
        return "Error Timeout";
    case ErrorInternal:
        return "Error Internal";
    case ErrorAgain:
        return "Error Again";
    case ErrorAccess:
        return "Error Access";
    case ErrorExists:
        return "Error Exists";
    case ErrorDefaulted:
        return "Error Defaulted";
    case ErrorNotSupported:
        return "Error Not Supported";
    case ErrorNotInitialised:
        return "Error Not Initialised";
    case ErrorNoDevice:
        return "Error No Device";
    case ErrorInvalidDevice:
        return "Error Invalid Device";
    case ErrorBatteryLow:
        return "Error Battery Low";
    case ErrorReadOnly:
        return "Error Read-Only";
    case ErrorStarted:
        return "Error Started";
    case ErrorDevice:
        return "Error Device";
    case ErrorUser:
        return "Error User";
    default:
        return "UNKNOWN ErrorNo";
    }
    return "UNKNOWN ErrorNo";
}

const char* ToFriendlyString( ErrorNo error )
{
    switch ( error )
    {
    case ErrorOK:
        return "OK";
    case ErrorUnknown:
        return "Unknown";
    case ErrorNoMem:
        return "Out of memory or space";
    case ErrorIllegal:
        return "Illegal argument";
    case ErrorInvalid:
        return "Invalid state";
    case ErrorNoSpace:
        return "No space left";
    case ErrorNoEntry:
        return "Item not found";
    case ErrorTruncated:
        return "Result is truncated";
    case ErrorVersion:
        return "Version mismatch";
    case ErrorTimeout:
        return "Operation timed out";
    case ErrorInternal:
        return "Undefined internal error";
    case ErrorAgain:
        return "Resource unavailable, try again";
    case ErrorAccess:
        return "Permission denied";
    case ErrorExists:
        return "Item already exists";
    case ErrorDefaulted:
        return "Reverted to using default values";
    case ErrorNotSupported:
        return "Operation not supported";
    case ErrorNotInitialised:
        return "Sub system not initialised";
    case ErrorNoDevice:
        return "Device not found";
    case ErrorInvalidDevice:
        return "Device invalid";
    case ErrorBatteryLow:
        return "Battery low";
    case ErrorReadOnly:
        return "Item is read-only";
    case ErrorStarted:
        return "Command has been started and is running in the background";
    case ErrorDevice:
        return "Error while talking to or working with an on-board device";
    case ErrorUser:
        return "User error";
    default:
        return "Undefined Error";
    }
}
