/// Text based protocol definition for the SDU GUI
///
/// PENDING: Find a way to share this with the node app
///          Add in Command class ( or similar )
///          Add in useful command encoding/decoding functions
///
/// Messages consist of a string of text ending in \n.
/// The GUI expects messages of the form <element> <attribute> <value> <sequenceNumber>
/// and will respond <sequenceNumber> <RESULT> if the command matches the above or <BAD_COMMAND>
/// if it doesn't.
///
#pragma once

// Includes

// Defines
namespace HamJet {
namespace Protocols {
namespace GUIProtocol {

enum class IPCResult
{
    // PENDING - Nothing returns BadCommand. Should either update the
    // ViewModels to return BadCommand when appropriate (e.g. command has
    // an invalid attribute) OR just remove it from here.
    BadCommand,
    BadInteger,
    OK,
    Error,
    Unknown
};

class Response
{
public:
    static const char* BadCommand;
    static const char* BadInteger;
    static const char* ResultOK;
    static const char* ResultError;
    static const char* ResultUnknown;
};

}
}
}
