/// PGN definition for ISO11783 Protocol.
/// Protocol Version = 0.0
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolGen.py
/// XML Model:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolCodeModel.py
/// Generator Command Line:
///     -t ../../Platform/BaseProtocol/Templates/PGN.cs.tmpl -o ./Source/Generated/ISO11783Protocol/PGN.cs -d ../../Platform/ISO11783Types/Definitions/Types.xml Definitions/Protocol.xml
///


// Defines

// Types

namespace HamJet.Protocols.ISO11783Protocol
{

/// All of the parameter group numbers.
public enum PGNumber : uint
{
    //_________________________GENERAL_________________________
    // Used to provide a handshaking mechanism between transmitting
    //             and receiving devices.: 0xe800
    PGNAcknowledgementMessage = 59392,
    // Sent to a node to request a Parameter Group from that node.: 0xea00
    PGNRequest = 59904,
    // An individual packet of a multi-packet message transfer.: 0xeb00
    PGNTransportProtocolDataTransfer = 60160,
    // The "Transport Protocol - Connection Management" group function is used for the transfer
    //             of Parameter Groups that have 9 or more bytes of data. The specific function is defined
    //             by the value of the first field.
    //             0x10 (TP.CM_RTS): Connection Mode Request to Send
    //             0x11 (TP.CM_CTS): Connection Mode Clear to Send
    //             0x13 (TP.CM_EndOfMsgACK): End of Message Acknowledgement
    //             0xFF (TP.Conn_Abort): Connection Abort
    //             0x20 (TP.CM_BAM): Broadcast Announce Message (Not currently implemented): 0xec00
    PGNConnectionModeRequestToSend = 60416,
    // @see ConnectionModeRequestToSend: 0xec00
    PGNConnectionModeClearToSend = 60416,
    // @see ConnectionModeRequestToSend: 0xec00
    PGNEndOfMessageAcknowledgement = 60416,
    // @see ConnectionModeRequestToSend: 0xec00
    PGNConnectionAbort = 60416,
    // Notifies the other nodes which NAME has claimed an address.
    //             Used for self-configuring nodes.: 0xee00
    PGNAddressClaimed = 60928,
    // Software Identification with formatting as:
    //             blueARROW - `normal-version*backup-version*boot-block-version*protocol-version*`;
    //             MECS - `software-version**protocol-version*`;
    //             AVX - `package-version*application-version*bootloader-version*protocol-version*`.
    //             The protocol version is optional but required for any gateways.
    //             An example identification for a blueARROW JIM is `1.1B-5678*1.1C-5700*1.0-1234**`. Note the blank protocol version.
    //             An example identification for a MECS ACI is `5.4.0*2.0*`. ACI software v5.4.0 with XCP protocol version 2.0.
    //             An example identification for a AVX XCI is `12.345.1*2.5.12345.0.*5.9.3456.0*1.5*`.: 0xfeda
    PGNSoftwareIdentification = 65242,
    // Provides Coordinated Universal Time (UTC) and local-offset information for clock synchronisation.
    //             Default transmission mode is “on-request”.: 0xfee6
    PGNTimeDate = 65254,
    // Identification of the component split into make, model, serial number, and unit number components separated by '`*`'.
    //             For blueARROW, the format is: `HAMJT*blue ARROW module-type*serial-number**`. An example is `HAMJT*blue ARROW JIM*B204050030600245-3**`.
    //             For AVX, the format is: `HAMJT*AVX unit-type*serial-number**`. An example is `HAMJT*AVX JCU*021123000345**`.: 0xfeeb
    PGNComponentIdentification = 65259,
    // An invalid PGN for internal use: 0xffffff
    PGNumberInvalid = 16777215,
};

/// All of the parameter group number collection limits.
/// Must be in a separate enum 'cos C# reflection...
public enum PGNCollection : uint
{
};

}
// namespace HamJet.Protocols.ISO11783Protocol
