"""The corresponding model to a NetworkStack XML file.
    Parses the XML into a nice friendly model for pushing through a template."""

import sys

sys.path.append(sys.path[0] + "/../../Common")

from XMLBinder import Node, List, Value, String, OptionalInteger, Integer, Enum, DottedInteger, Boolean, ModelValidationException
from TemplateHelpers import make_codename
from StandardTypes import Types

class NamedItem(Node):
    """ Base class for anything that MUST have a name. Auto-magicaly generates
        a code-friendly name from the supplied name. """
    name = String()

    def _pass1(self):
        self.codename = make_codename(self.name)

class BusPort(NamedItem):
    can = String("")
    canifnode0 = String("")
    canifnode1 = String("")
    kind = Enum(["", "Guarded"], "")
    rate = OptionalInteger()
    # If ommitted, the send queue's capacity will be set to the default value in system code.
    sendqueuecapacity = OptionalInteger()
    comment = String("")

    def _pass3(self, context):
        if (self.kind == "Guarded" and self.rate is None):
            raise ModelValidationException(self.name + ": Must specify a rate for a Guarded Bus Port")
        if self.can == "" and ( self.canifnode0 == "" or self.canifnode1 == ""):
            raise ModelValidationException(self.name + ": Must specify either a single CAN port or two canifnodeX for a Bus Port")
        if self.can != "" and (self.canifnode0 != "" or self.canifnode1 != ""):
            raise ModelValidationException(self.name + ": Cannot specify both a CAN port and a canifnodeX port for a Bus Port")

class BusBridge(NamedItem):
    # This port list has an arbitrary count
    ports = List(BusPort, [])
    kind = Enum(["", "Monitoring"], "")
    comment = String("")

class Socket(NamedItem):
    port = String("")
    comment = String("")

class Tunnel(Node):
    network = String("")
    comment = String("")

    def _pass1(self):
        self.networkcodename = make_codename(self.network)

class TunnelledPGN(NamedItem):
    comment = String("")

class NameData( NamedItem ):
    """ Definition of an Address Claim NAME Data instance. """
    comment = String("")
    function = String()
    functioninstance = String("0")
    # Specifying 'modesource' overrides 'mode' - and it is then up to you to get it right.
    # This allows calling a function rather than specifying the Mode here.
    modesource = String("")
    mode = Enum( ["NonConfigurable", "SelfConfigurable", "Switching", "Suspended"], "Switching" )

class NetworkPort(NamedItem):
    # Note the maximum length of the port, socket and bridge lists are one in this case.
    # There can also only be one total - a Network Port either has a port, a bridge, or a socket.
    # Additionally, OverCAN Ports must have a port or a bridge, and OverUDP must have a socket. 
    # This is enforced in _pass3.
    alias = String("")
    ports = List(BusPort, [])
    bridges = List(BusBridge, [])
    sockets = List(Socket, [])
    tunnels = List(Tunnel, [])
    tunnelledpgns = List(TunnelledPGN, [])
    kind = Enum(["", "Tunnelled"], "")
    transport = Enum(["CAN", "Socket"], "CAN")
    maxproxies = String("")
    comment = String("")
    namedata = String("HJ")
    proxynamedata = String("HJ")
    address = String("AddressGlobal")
    lowestaddress = String("")
    highestaddress = String("AddressLast")
    scope = Enum(["Internal", "External", "External-J1939", "Private"], "Internal")
    proprietaryprotocols = String("HJ,AVX3")

    def idName(self):
        if self.alias != "":
            return self.alias
        return self.codename
    
    def _pass2(self, context):
        if self.alias != "":
            self.alias = make_codename(self.alias, False)

    def _pass3(self, context):
        if (self.transport == "CAN"):
            if (len(self.ports) + len(self.bridges) != 1):
                raise ModelValidationException(self.name + ": A Network Over CAN Port must have one port or bridge")
            if (len(self.sockets) != 0):
                 raise ModelValidationException(self.name + ": A Network Over CAN Port cannot have a socket")
        elif (self.transport == "Socket"):
            if (len(self.ports) + len(self.bridges) != 0):
                raise ModelValidationException(self.name + ": A Network Over Socket cannot have a port or bridge")
            if (len(self.sockets) != 1):
                 raise ModelValidationException(self.name + ": A Network Over Socket must have exactly one socket")
        else:
            raise ModelValidationException(self.name + ": Unsupported Network Port transport")
        if (self.kind != "Tunnelled" and len(self.tunnelledpgns) != 0):
            raise ModelValidationException(self.name + ": A non-tunnelled Network Port does not need any PGNs specified.")
        if (self.kind == "Tunnelled" and self.maxproxies == ""):
            raise ModelValidationException(self.name + ": A tunnelled Network Port must have the maximum number of proxies specified.")
        if (self.kind == "Tunnelled" and self.transport != "CAN"):
            raise ModelValidationException(self.name + ": A tunnelled Network Port can only be over CAN.")
        self.proprietaryprotocols = self.proprietaryprotocols.split(",") if len(self.proprietaryprotocols) else []

class LoopbackPort(Node):
    capacity = Integer()

class Pool(Node):
    kind = Enum(["RXCANFramePool", "TXCANFramePool", "PDUPool", "FastPacketDatablockPool", "ConnectedModeDatablockPool"])
    capacity = String("")
    maxtxpriority = OptionalInteger()
    comment = String("")

class ExtraQueue(NamedItem):
    capacity = Integer()
    comment = String("")

class Include(Node):
    """ Describes a path to a file that must be #include'd in order to locate
        objects in the generated code. """
    path = String()


class NetworkStack(NamedItem):
    description = String("")
    version = Integer()
    deviceclass = String()
    diagram = Value()
    includes = List(Include, [])
    namedatas = List(NameData, [])
    networks = List(NetworkPort, [])
    pools = List(Pool, [])
    # There can be only one, but it's OK to have none - so this needs to be a List...
    loopbacks = List(LoopbackPort, [])
    extrarxqueues = List(ExtraQueue, [])

    def _pass3(self, context):
        if (len(self.loopbacks) > 1):
            raise ModelValidationException(self.name + ": A Network Stack can only have ONE Loopback Port")


class Document(Node):
    """The containing document. Use this to parse a file."""
    #: The top level tree
    networkstack = NetworkStack()
    types = Types


def parse(filename, context =None):
    """Parse a 'NetworkStack' XML document."""
    doc = Document().parse(filename, context, strict=True)

    return doc


def main():
    """When run as a script, pretty-print the parsed document."""
    import pprint
    import XMLBinder as Binder

    doc = parse(sys.argv[1])
    pprint.pprint(Binder.to_dict(doc))

if __name__ == '__main__':
    main()
