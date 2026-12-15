/* File: CANComms.i */
%module "HamJet_CANComms_Interop_v1_Csharp"
%{
#include <stdint.h>
#include <windows.h>
%}

%include <stdint.i>
%include <windows.i>

%include <HamJet/arrayClasses.i>

// Include interface files for the things to SWIG.
// Note the ordering is important here -
// SWIG must know about all base classes before generating an interface for a derived class

%include "HamRTime/Interoperability/Csharp/HamRTime/Blocking/ISettable.i"
%include "HamRTime/Interoperability/Csharp/HamRTime/Blocking/EventGroup.i"
%include "HamRTime/Interoperability/Csharp/HamRTime/Blocking/Event.i"
%include "HamRTime/Interoperability/Csharp/HamRTime/Collections/Buffer.i"
%include "HamRTime/Interoperability/Csharp/HamRTime/Timing/SystemTick.i"
%include "HamRTime/Interoperability/Csharp/HamRTime/ErrorNo.i"
%include "HamRTime/Interoperability/Csharp/HamRTime/Utilities/CRC32STM.i"
%include "HamRTime/Interoperability/Csharp/HamRTime/Utilities/WPA2Passkey.i"

%include "HJDataUtilities/Interoperability/Csharp/HJDataUtilities/Packer.i"
%include "HJDataUtilities/Interoperability/Csharp/HJDataUtilities/Unpacker.i"

%include "HJHAL/Interoperability/Csharp/HJHAL/CANDriver.i"
%include "HJHAL/Interoperability/Csharp/HJHAL/SocketDriver.i"
%include "HJHAL/Interoperability/Csharp/HJHAL/CANOverSocketDriver.i"
%include "HJHAL/Interoperability/Csharp/HJHAL/Extensions/Win32CANOverPipeDriver.i"
%include "HJHAL/Interoperability/Csharp/HJHAL/Extensions/Win32SocketDriver.i"
%include "HJHAL/Interoperability/Csharp/HJHAL/Extensions/Win32MulticastSocketDriver.i"

%include "HJDataLinkComms/Interoperability/Csharp/HJDataLinkComms/ICANFrameBufferPort.i"
%include "HJDataLinkComms/Interoperability/Csharp/HJDataLinkComms/BusPort.i"

%include "BaseProtocol/Interoperability/Csharp/BaseProtocol/BaseParameterPairs.i"
%include "BaseProtocol/Interoperability/Csharp/BaseProtocol/EncodedFields.i"
%include "BaseProtocol/Interoperability/Csharp/BaseProtocol/CANFrame.i"
%include "BaseProtocol/Interoperability/Csharp/BaseProtocol/NILFrame.i"
%include "BaseProtocol/Interoperability/Csharp/BaseProtocol/NIL.i"
%include "BaseProtocol/Interoperability/Csharp/BaseProtocol/NILChecksum.i"

%include "ISO11783Protocol/Interoperability/Csharp/ISO11783Protocol/ProtocolDefinitions.i"
%include "ISO11783Protocol/Interoperability/Csharp/ISO11783Protocol/CANFrame.i"

%include "ISO11783Comms/Interoperability/Csharp/ISO11783Comms/AddressClaim.i"
%include "ISO11783Comms/Interoperability/Csharp/ISO11783Comms/AddressClaimInterop.i"
%include "ISO11783Comms/Interoperability/Csharp/ISO11783Comms/PDU.i"
%include "ISO11783Comms/Interoperability/Csharp/ISO11783Comms/PDUBuffer.i"
%include "ISO11783Comms/Interoperability/Csharp/ISO11783Comms/IPDUBufferPort.i"

%include "NMEA2000Comms/Interoperability/Csharp/NMEA2000Comms/GroupFunction.i"
%include "NMEA2000Comms/Interoperability/Csharp/NMEA2000Comms/GroupFunctionManager.i"
%include "NMEA2000Comms/Interoperability/Csharp/NMEA2000Comms/Requestor.i"
%include "NMEA2000Comms/Interoperability/Csharp/NMEA2000Comms/Commander.i"
%include "NMEA2000Comms/Interoperability/Csharp/NMEA2000Comms/FastPacket.i"

%include "HJNetworkComms/Interoperability/Csharp/HJNetworkComms/PeriodicTriggerInterop.i"
%include "HJNetworkComms/Interoperability/Csharp/HJNetworkComms/LoopbackPort.i"
%include "HJNetworkComms/Interoperability/Csharp/HJNetworkComms/NetworkPort.i"
%include "HJNetworkComms/Interoperability/Csharp/HJNetworkComms/NetworkOverCANPort.i"
%include "HJNetworkComms/Interoperability/Csharp/HJNetworkComms/NetworkService.i"
%include "HJNetworkComms/Interoperability/Csharp/HJNetworkComms/PGTriggerInterop.i"
%include "HJNetworkComms/Interoperability/Csharp/HJNetworkComms/PoolInterop.i"
