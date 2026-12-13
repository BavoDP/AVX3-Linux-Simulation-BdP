/// PGN definition for NMEA2000 Protocol.
/// Protocol Version = 2.101
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolGen.py
/// XML Model:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolCodeModel.py
/// Generator Command Line:
///     -t ../../Platform/BaseProtocol/Templates/PGN.cs.tmpl -o /mnt/c/Development/AVX3-Linux-Simulation-BdP3/AVX3HWEmulators/Platform/HJProtocolFramework/HamJet.Protocol//Source/Generated/NMEA2000Protocol/PGN.cs -d ../../Platform/NMEA2000Types/Definitions/Types.xml Definitions/Protocol.xml
///


// Defines

// Types

namespace HamJet.Protocols.NMEA2000Protocol
{

/// All of the parameter group numbers.
public enum PGNumber : uint
{
    //_________________________GENERAL_________________________
    // Destination Addressable Single Frame Proprietary.
    //             PENDING: Priority should be the priority of the PGN we are sending. Using
    //             6 for now as we will probably only send messages with a priority of 6 anyway.: 0xef00
    PGNDestinationAddressableSingleFrame = 61184,
    // The Request / Command / Acknowledge Group type of function is defined by first field.  The message will be a Request, Command, or Acknowledge Group Function.  These are defined as follows:
    //             Request Group Function ( 0 ): This message requests the transmission of a specific set of data in a Parameter Group by setting variable parameters within the Parameter Group specified by the field number.
    //             Field number and parameter value may appear in any order in this message.  When multiple fields and parameters are specified the request is treated as an "AND" function.
    //             This PGN may be used to set the transmission interval and the delay before the first transmission.
    //             It is recommended that only a System Tool alters the values of transmission time and that they be maintained after power cycling.
    //             All parameter value fields of this request must be padded if necessary to ensure byte boundaries are adhered to.
    //             Command Group Function ( 1 ): This Command message is directed to a specific address, the Global Address (255) shall not be used.
    //             This command sets the value of one, some or all parameters in a Parameter Group.
    //             The number of parameters to set is in field 5, then follows the field number and the new value repeated for each of them.
    //             A Parameter Group may contain one group of parameters out of multiple instances where the instance number of the group is given in one field.
    //             A command to set any parameter of such a group must contain the field number and value of the group instance number.
    //             Example is setting the name of a Tracked Target in PGN 128520, where the Target ID must be specified with the new Name.
    //             The field number and value of the group instance is included in the number of parameters to set (field 5) and is listed together with them.
    //             Field number and parameter value may appear in any order in this message, also all parameter value fields will be padded if necessary to ensure byte boundaries are adhered to.
    //             Acknowledge Group Function ( 2 ):  The Acknowledgement Reply is transmitted in response to a Request or Command Group Function message.
    //             In response to the Request Command, the Acknowledge is only required for a request that cannot be complied with.  All fields applicable to the requested message are transmitted,
    //             fields where the error does not exist are set to 0x0 (No Error/Acknowledge).
    //             Read Fields Group Function ( 3 ):  This Read Fields Group Function provides a means to read specific fields in a PGN.
    //             The receiver of this message is expected to transmit to the sender a Read Fields Reply Group Function.
    //             Read Fields Reply Group Function ( 4 ):  This Read Fields Reply Group Function is a reply to the Read Fields Group Function.
    //             Write Fields Group Function ( 5 ): This Write Fields Group Function provides a means to write specific fields in a PGN.
    //             The receiver of this message is expected to transmit to the sender a Write Fields Reply Group Function.
    //             Write Fields Reply Group Function ( 6 ):  This Write Fields Reply Group Function is a reply to the Write Fields Group Function.: 0x1ed00
    PGNRequestGroupFunction = 126208,
    // See Request Group Function for description.: 0x1ed00
    PGNAcknowledgeGroupFunction = 126208,
    // See Request Group Function for description.: 0x1ed00
    PGNCommandGroupFunction = 126208,
    // The list of PGNs transmitted or received by this module.
    //             On J1939 networks, requesting this PGN will cause a receive list PGN and a separate
    //             transmit list PGN to be transmitted. See the function code field for the type.: 0x1ee00
    PGNPGNList = 126464,
    // Destination Addressable Fast-Packet Proprietary.
    //             PENDING: Priority should be the priority of the PGN we are sending. Using
    //             6 for now as we will probably only send messages with a priority of 6 anyway.: 0x1ef00
    PGNDestinationAddressableFastPacket = 126720,
    // This PGN provides a regular transmission of UTC time and
    //             date, as well as a synchronising mechanism for measurement data.: 0x1f010
    PGNSystemTime = 126992,
    // This PGN shall be transmitted by all NMEA devices.
    //             Reception of this PGN confirms that a device is still present on the network.
    //             Reception of this PGN may also be used to maintain an address to NAME association table within the receiving device.
    //             The transmission interval may be used by the receiving unit to determine the time-out value for the connection supervision.
    //             The value contained in Field 1 of this PGN reflects the PGN's current Transmission Interval. Changes to this PGN's Transmission
    //             Interval shall be reflected in Field 1: 0x1f011
    PGNHeartbeat = 126993,
    // Provides product information onto the network that could be important for determining quality of data coming from this product. Each
    //             field must be provided if the data is typically available from such a product. At minimum the NMEA Network Database Version,
    //             NMEA Manufacturer's Product Code, and NMEA Certification Level must be provided.
    //             All ISO Request (PGN 059904) requests for the Product Information parameter group shall be destination address specific (as
    //             opposed to global). Once a node issues an ISO Request for Product Information, the node shall not issue a subsequent ISO
    //             Request for Product Information until the full response has been received for the first request or the response has timed out in
    //             accordance with ISO 11783-3, "Controller response time and time out defaults".
    //             All NMEA Request group function (PGN 126208) requests for the Product Information parameter group without specifying request
    //             parameters shall be destination address specific (as opposed to global). Once a node issues an NMEA Request for Product
    //             Information, the node shall not issue a subsequent NMEA Request for Product Information until the full response has been received
    //             for the first request or the response has timed out in accordance with ISO 11783-3, "Controller response time and time out defaults".
    //             Note 1: NMEA encourages manufacturers to provide the capability to support multiple NMEA Network Message database versions
    //             within their product. This provides a means for manufacturers products to retain backwards compatibility with previous versions of
    //             the database and existing legacy products.
    //             This parameter group contains static information and therefore should not be requested periodically, but may be requested as
    //             needed.: 0x1f014
    PGNProductInformation = 126996,
    // Heading sensor value with a flag for True or Magnetic.  If the sensor value is Magnetic, the deviation field can be used to produce a
    //             Magnetic heading, and the variation field can be used to correct the Magnetic heading to produce a True heading.
    //             To obtain Magnetic Heading from the Heading Sensor Reading: Add Deviation to Heading Sensor Reading.
    //             To obtain True Heading: Add Variation to Magnetic Heading.
    //             The Heading Sensor Reading may or may not be corrected for Deviation and the Deviation field set to 'DataNotAvailable'. (A
    //             flux-gate compass may be compensated for Deviation without being able to produce the Deviation corresponding to every Heading)
    //             If the Heading sensor does not provide Variation by itself, it shall set the value to 'Data Not Available'.
    //             A source which provides Magnetic Variation only, should use PGN 127258 Magnetic Variation.
    //             Variation provided in this PGN is the one currently in use by this device. If this device is also a source of variation, it should also
    //             transmit Magnetic Variation PGN 127258.
    //             A steering compass must send rapidly, a second backup compass may send at a slower rate, a Variation only source may send this
    //             at a slow rate.
    //             A deviation table may be programmed into the compass using the  Command Group Function (PGN 126208) message and sending
    //             Heading Sensor Reading and Deviation for each entry of the table.: 0x1f112
    PGNVesselHeading = 127250,
    // Rate of Turn is the rate of change of the Heading.
    //             Heading is defined as the direction of the vertical projection of the fore-and-aft line of the ship onto the horizontal plane: 0x1f113
    PGNRateOfTurn = 127251,
    // Provides data with a high update rate for a specific engine
    //             in a single frame message. The first field provides information as to
    //             which engine. This PGN if used with PGN 127489 will provide most Engine
    //             data.: 0x1f200
    PGNEngineParametersRapidUpdate = 127488,
    // Used to provide real-time operational data and status relevant to a specific
    //             engine, indicated by the engine instance field. This message would normally be
    //             broadcast periodically to provide information for instrumentation or control
    //             functions.
    //             The Engine Discrete Status 1 and Engine Discrete Status 2 fields (11 and 12)
    //             are required and may not be transmitted as unavailable. Reserved bits
    //             in these two fields shall be set to 0.
    //             For example, if a sensor is not provided to detect water in the fuel, a 0 shall
    //             be placed in the corresponding bit position; If a sensor is provided to detect
    //             water in the fuel and water in the fuel is not indicated a 0 shall be placed in
    //             the bit position; The only time that a 1 is placed in the bit position is when
    //             both a sensor is provided to detect water in the fuel, and water in the fuel is
    //             indicated.: 0x1f201
    PGNEngineParametersDynamic = 127489,
    // This PGN provides latitude and longitude referenced to WGS84.
    //             Being defined as a single frame message, as opposed to other PGNs that include
    //             latitude and longitude and are defined as fast or multi-packet, this PGN lends
    //             itself to being transmitted more frequently without using up excessive bandwidth
    //             on the bus for the benefit of receiving equipment that may require rapid position
    //             updates.: 0x1f801
    PGNPositionRapidUpdate = 129025,
    // This PGN is a single frame PGN that provides Course Over Ground (COG) and Speed Over Ground (SOG).
    //             Being a single frame message, as opposed to other PGNs that include COG and SOG and are defined as multi-packet,
    //             this PGN lends itself to being transmitted more frequently, without using up excessive bandwidth on the bus.
    //             This may be of benefit to receiving equipment requiring rapid COG and SOG updates.: 0x1f802
    PGNCOGandSOGRapidUpdate = 129026,
    // This PGN conveys a comprehensive set of Global Navigation Satellite System (GNSS) parameters,
    //             including position information. Equipment transmitting this PGN would typically also transmit PGN 129025 (Position, Rapid Update).
    //             The sequence ID may be used to synchronise the data with data from other PGNs originating from the same source.
    //             For example, a GPS chart plotter with integrated depth finder might output both PGN 128009 and PGN 129545 (water depth)
    //             for each position.: 0x1f805
    PGNGNSSPositionData = 129029,
    // This PGN provides the magnitude of position error perpendicular to the desired course.
    //             Definitions of Navigation Terminated Status Pair:
    //             No: Normal
    //             Yes: Last PGN when Navigation was terminated
    //             Error: Navigation Error
    //             Unavailable: Flag not supported: 0x1f903
    PGNCrossTrackError = 129283,
    // This PGN provides essential navigation data for following a route. Transmissions
    //             will originate from products that can create and manage routes using way-points. This information
    //             is intended for navigational repeaters.
    //             Transmission intervals should be aligned to latitude and longitude update rates.: 0x1f904
    PGNNavigationData = 129284,
    // The Set and Drift effect on the Vessel is the direction and the speed of a current. The Course and Speed (through water) vector
    //             added to the Set and Drift vector is the COG and SOG vector. The bearings may be True or Magnetic referenced.
    //             When Set and Drift is calculated from data from a GPS, a compass and a speed log, the Set and Drift estimate will be influenced by
    //             current, weather and anything that sets the ship off from the intended Course.
    //             The Sequence ID may be used to tie the data to time, position, sample number: 0x1f90b
    PGNSetandDriftRapidUpdate = 129291,
    // This PGN provides a single transmission containing GNSS status and dilution of precision components (DOP) that indicate the
    //             contribution of satellite geometry to the overall positioning error. There are three DOP parameters reported, horizontal (HDOP),
    //             Vertical (VDOP) and time (TDOP).: 0x1fa03
    PGNGNSSDOPs = 129539,
    // An invalid PGN for internal use: 0xffffff
    PGNumberInvalid = 16777215,
};

/// All of the parameter group number collection limits.
/// Must be in a separate enum 'cos C# reflection...
public enum PGNCollection : uint
{
};

}
// namespace HamJet.Protocols.NMEA2000Protocol
