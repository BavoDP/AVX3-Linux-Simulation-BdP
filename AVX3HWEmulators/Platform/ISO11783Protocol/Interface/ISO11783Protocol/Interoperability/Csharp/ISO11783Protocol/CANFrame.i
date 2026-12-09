/* File: CANFrame.i */
%module "CANFrame"

%{
#include "ISO11783Protocol\CANFrame.h"
%}

%include <HamJet\arrayClasses.i>

/* The following lines cause the SWIGed CANFrame class that is derived from
 * HamJet::Protocols::BaseProtocol to declare new for the methods that are
 * also provided by the BaseProtocol::CANFrame class. This removes compiler
 * warnings about base class methods being hidden.
 */
%nspace HamJet::Protocols::BaseProtocol::CANFrame;
%csmethodmodifiers HamJet::Protocols::BaseProtocol::CANFrame::Identifier() const "public new";
%csmethodmodifiers HamJet::Protocols::BaseProtocol::CANFrame::DLC() const "public new";
%csmethodmodifiers HamJet::Protocols::BaseProtocol::CANFrame::Data() "public new";
%csmethodmodifiers HamJet::Protocols::BaseProtocol::CANFrame::TimeStamp() const "public new";
%csmethodmodifiers HamJet::Protocols::BaseProtocol::CANFrame::DataCapacity() const "public new";
%include "ISO11783Protocol\CANFrame.h";
