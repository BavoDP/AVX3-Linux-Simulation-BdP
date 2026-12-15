/* File: FastPacket.i */
%module "FastPacket"

%{
#include "NMEA2000Comms/FastPacket.h"
%}

%nspace HamJet::Comms::NMEA2000::FastPacketFormat;
%include "NMEA2000Comms/FastPacket.h"
