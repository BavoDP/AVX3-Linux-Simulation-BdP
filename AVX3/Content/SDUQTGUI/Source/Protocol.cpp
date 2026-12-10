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
/// @file   Protocol.cpp
/// @date   24/08/16
///

#include "Protocol.h"

using namespace HamJet::Protocols::GUIProtocol;

const char* Response::BadCommand = "Bad cmd\n";
const char* Response::BadInteger = "Bad int\n";
const char* Response::ResultOK = " OK\n";
const char* Response::ResultError = " ER";
const char* Response::ResultUnknown = " ??\n";
