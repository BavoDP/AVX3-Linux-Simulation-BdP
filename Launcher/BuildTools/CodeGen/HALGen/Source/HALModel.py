"""The corresponding model to a 'HAL' (Hardware Abstraction Layer) XML file.
    Parses the XML into a nice friendly model for pushing through a template."""

import sys

sys.path.append(sys.path[0] + "/../../Common")

from XMLBinder import Node, List, Value, String, OptionalInteger, Integer, Enum, DottedInteger, OptionalFloat, Boolean, ModelValidationException

possiblescopes = ["Anonymous", "Public", "Private"]

class Clock(Node):
    description = String("")
    scope = Enum(possiblescopes, "Anonymous")
    name = String()
    freq = Integer()

class uPClock(Node):
    description = String("")
    clocks = List(Clock,[])
    scope = Enum(possiblescopes, "Anonymous")
    name = String("clockDriver")
    mode = Enum(["Internal", "ExternalOsc", "ExternalResonator"], "Internal")
    clk = Integer(0)
    sysclk = Integer()

    def _pass3(self, context):
        # check that clock speed is zero if internal mode is used
        if self.mode == "Internal":
            if self.clk != 0:
                raise ModelValidationException("Cannot specify a non-zero clk speed when the internal clock is selected")
        # check that clock speed is not zero if an external oscillator or resonator is used
        else:
            if self.clk == 0:
                raise ModelValidationException("Cannot specify a clk speed of zero when an external resonator or oscillator is used")

class uPTimer(Node):
    description = String("")
    port = String()

class uP(Node):
    description = String("")
    timer = uPTimer()
    # The Reference V for the internal uP ADC (if there is one).
    # Will set the full-scale voltage of "Internal" ADCs in Win32 simulation.
    # Currently MUST be specified if there are Internal ADCs in the HAL.
    # If used value should be in Volts - e.g. 4.096
    internaladcvref = OptionalFloat()
    name = String("uPDriver")

class AACChannel(Node):
    description = String("")
    scope = Enum(possiblescopes, "Public")
    name = String("")
    id = Integer()
    mode = String("")
    initial = Enum(["Inactive", "Active"], "Inactive")
    mask = Boolean(False)

    def _pass3(self, context):
        # check that name is set when not Anonymous
        if self.scope != "Anonymous":
            if self.name == "":
                raise ModelValidationException("AAC channel name for id=" + str(self.id) + " cannot be blank when scope is " + self.scope)

class AAC(Node):
    description = String("")
    channels = List(AACChannel,[])
    scope = Enum(possiblescopes, "Public")
    name = String("")
    type = Enum(["AD575x"], "AD575x")
    port = String()
    select = String("NA")
    address = OptionalInteger()
    mask = Boolean(False)

    def _pass3(self, context):
        if self.name == "":
            self.name = self.port

class ADCChannel(Node):
    description = String("")
    scope = Enum(possiblescopes, "Public")
    name = String("")
    id = Integer()
    simdefault = String("")
    mask = Boolean(False)

    def _pass3(self, context):
        # check that name is set when not Anonymous
        if self.scope != "Anonymous":
            if self.name == "":
                raise ModelValidationException("ADC channel name for id=" + str(self.id) + " cannot be blank when scope is " + self.scope)

class ADCAlertOutput(Node):
    description = String("")
    scope = Enum(possiblescopes, "Anonymous")
    name = String("")
    id = Integer()
    mask = Boolean(False)
    mode = Enum(["PushPull", "HighZ"], "HighZ")
    sense = Enum(["Normal", "Inverted"], "Normal")
    type = Enum(["Disabled", "OverVoltage", "OverTemp", "UnderVoltage"], "Disabled")
    ovpassthrough = Boolean(False)
    uvpassthrough = Boolean(False)

    def _pass3(self, context):
        # check that name is set when not Anonymous
        if self.scope != "Anonymous":
            if self.name == "":
                raise ModelValidationException("ADC Alert Output name for id=" + str(self.id) + " cannot be blank when scope is " + self.scope)

class ADCAlertThreshold(Node):
    description = String("")
    scope = Enum(possiblescopes, "Anonymous")
    name = String("")
    #Used to pick between detecting Over voltage or Over Temperature threshold, False selects Over Voltage
    selectovertemp = Boolean(False)
    vbusrange = Enum(["48","24", "12","5", "3.3", "2.5"],"48")
    overthresholdpercent = Integer(125)
    undervthresholdpercent = Integer(100)
    overvoltagefiltertime = Enum(["0","2", "4","8"],"0")
    undervoltagefiltertime = Enum(["0","2", "4","8"],"0")

    def _pass3(self, context):
        # check that name is set when not Anonymous
        if self.scope != "Anonymous":
            if self.name == "":
                raise ModelValidationException("ADC Threshold name for id=" + str(self.id) + " cannot be blank when scope is " + self.scope)


class ADC(Node):
    description = String("")
    channels = List(ADCChannel,[])
    alerts = List(ADCAlertOutput, [])
    alertthreshold = List(ADCAlertThreshold, [])
    scope = Enum(possiblescopes, "Public")
    name = String("")
    type = Enum(["Internal", "MLX90316", "MLX90333", "ISL28023", "AD7327", "ADS1015", "PGA116"], "Internal")
    form = Enum(["Singular", "Continuous"], "Singular")
    port = String()
    # MUST be present if required by device
    select = String("NA")
    # The PGA116 itself is just an amplifier, and it needs a separate ADC Channel to do the actual measuring
    # Set this to that ADC Channel name if required - MUST be present if required by device
    voutadc = String("NA")
    sampletime = OptionalInteger()
    # The Full-Scale V for the ADC - not applicable to all ADCs.
    # May or may not be the Reference V - it depends on the ADC. This value is also used in Win32
    # simulated ADCs to enable reading as a voltage instead of just a count.
    # If used value should be in Volts - e.g. 4.096
    fullscalevoltage = OptionalFloat()
    mask = Boolean(False)

    def _pass1(self):
        if self.type == "Internal":
            assert self.fullscalevoltage is None, "DO NOT use 'fullscalevoltage' for Internal ADCs! Use the uP 'internaladcvref' instead."

    def _pass3(self, context):
        if self.name == "":
            self.name = self.port

class VRU(Node):
    description = String("")
    scope = Enum(possiblescopes, "Public")
    name = String("")
    type = Enum(["CHIMU-JX", "Xsens-MTi2"], "CHIMU-JX")
    port = String()
    rate = Integer(10)
    device = OptionalInteger()
    select = String("")
    reset = String("")
    dataready = String("")
    sync = String("")
    mask = Boolean(False)

    def _pass3(self, context):
        if self.name == "":
            self.name = self.port

class CAN(Node):
    description = String("")
    scope = Enum(possiblescopes, "Public")
    name = String("")
    type = Enum(["Internal", "OverNIL", "OverRing", "OverBridgedRing"], "Internal")
    form = Enum(["Standard", "TTCAN", "RxOnly"], "Standard")
    method = Enum(["Interrupt", "Blocking"], "Interrupt")
    port = String()
    select = String("NA")
    tunnel = Enum(["TunnelNone", "TunnelA", "TunnelB", "TunnelAll"], "TunnelAll")
    bitrate = OptionalInteger()
    sendorder = Enum(["Priority", "Chronological"], "Priority")
    queuedepth = OptionalInteger()
    mask = Boolean(False)

    def _pass1(self):
        if self.type == "Internal" and not self.mask:
            assert self.bitrate is not None, "MUST set a bit-rate for Internal CANs!"
        if self.queuedepth is not None:
            self.queuedepth = min(self.queuedepth, 254)

    def _pass3(self, context):
        if self.name == '':
            self.name = self.port
        # check that select is a valid format
        if self.select != "NA":
            if not self.select.startswith("OutputPin"):
                raise ModelValidationException("select must begin with 'OutputPin' for CAN '" + self.name + "'")

class CaptureChannel(Node):
    description = String("")
    id = Integer()
    inverted = Boolean(False)
    name = String("")
    scope = Enum(possiblescopes, "Public")
    def _pass3(self, context):
        # check that name is set when not Anonymous
        if self.scope != "Anonymous":
            if self.name == "":
                raise ModelValidationException("Capture channel name for id=" + str(self.id) + " cannot be blank when scope is " + self.scope)

class Capture(Node):
    channels = List(CaptureChannel, [])
    description = String("")
    mask = Boolean(False)
    name = String("")
    port = String("")
    select = String("NA")
    scope = Enum(possiblescopes, "Public")
    type = Enum(["Internal"], "Internal")

    def _pass3(self, context):
        if self.name == "":
            self.name = self.port
        pass

# PENDING:(NE) - Fill in details here when hardware design available
class ConstantCurrentChannel(Node):
    description = String("")
    scope = Enum(possiblescopes, "Public")
    name = String("")
    id = Integer()

    def _pass3(self, context):
        pass

# PENDING:(NE) - Fill in details here when STM32 driver available
class ConstantCurrent(Node):
    description = String("")
    channels = List(ConstantCurrentChannel,[])
    scope = Enum(possiblescopes, "Public")
    name = String("")
    description = String("")
    port = String()
    type = Enum(["TLE7242"], "TLE7242")
    select = String("NA")
    enable = String("NA")
    reset = String("NA")
    phase = String("NA")
    rSense = Integer(0)
    clk = Integer(0)

    def _pass3(self, context):
        if self.name == "":
            self.name = self.port

class DACChannel(Node):
    description = String("")
    scope = Enum(possiblescopes, "Public")
    name = String("")
    id = Integer()
    mask = Boolean(False)

    def _pass3(self, context):
        # check that name is set when not Anonymous
        if self.scope != "Anonymous":
            if self.name == "":
                raise ModelValidationException("DAC channel name for id=" + str(self.id) + " cannot be blank when scope is " + self.scope)

class DAC(Node):
    description = String("")
    channels = List(DACChannel,[])
    scope = Enum(possiblescopes, "Public")
    name = String("")
    type = Enum(["Internal", "AD5623R"], "Internal")
    port = String()
    select = String("NA")
    reference = Enum(["External", "Internal"], "External")
    mask = Boolean(False)

    def _pass3(self, context):
        if self.name == "":
            self.name = self.port


class Ethernet(Node):
    description = String("")
    scope = Enum(possiblescopes, "Public")
    name = String("")
    type = Enum(["Internal"], "Internal")
    port = String()
    mediainterface = Enum(["MII", "RMII"], "MII")
    phyinterrupt = String()
    phyaddress = String()
    mask = Boolean(False)

    def _pass3(self, context):
        if self.name == '':
            self.name = self.port

class ExternalInterruptChannel(Node):
    description = String("")
    scope = Enum(possiblescopes, "Public")
    name = String("")
    id = Integer()
    port = String()
    edge = Enum(["Falling", "Rising", "Both"])
    mask = Boolean(False)

    def _pass3(self, context):
        # Check that name is set when not Anonymous
        if self.scope != "Anonymous":
            if self.name == "":
                raise ModelValidationException("External Interrupt channel name for id=" + str(self.id) + " cannot be blank when scope is " + self.scope)

class ExternalInterrupt(Node):
    description = String("")
    channels = List(ExternalInterruptChannel,[])
    scope = Enum(possiblescopes, "Public")
    name = String("")
    type = Enum(["Internal"], "Internal")
    mask = Boolean(False)

    def _pass3(self, context):
        if self.name == "":
            self.name = self.type

class GPIOChannel(Node):
    description = String("")
    scope = Enum(possiblescopes, "Public")
    name = String("")
    id = Integer()
    type = Enum(["Input", "Output", "Analog", "Alternate", "Other"])
    alternateid = OptionalInteger()
    mode = Enum(["PushPull", "OpenDrain", "NA"], "NA")
    pull = Enum(["None", "Up", "Down"], "None")
    speed = Enum(["Low", "Medium", "Fast", "High", "NA"], "NA")
    sense = Enum(["Normal", "Inverted"], "Normal")
    initial = Enum(["Inactive", "Active"], "Inactive")
    simdefault = String("")
    mask = Boolean(False)

    def _pass3(self, context):
        # check that name is set when not Anonymous
        if self.scope != "Anonymous":
            if self.name == "":
                raise ModelValidationException("GPIO channel name for id=" + str(self.id) + " cannot be blank when scope is " + self.scope)
        # check that alternateid is set when type is Alternate
        if self.type == "Alternate":
            if self.alternateid is None:
                raise ModelValidationException("GPIO channel alternate id must be set for id=" + str(self.id) + " when type is 'Alternate'")

class GPIO(Node):
    description = String("")
    channels = List(GPIOChannel,[])
    scope = Enum(possiblescopes, "Public")
    name = String("")
    type = Enum(["Internal", "PCA9655E", "PCA9532PWM"], "Internal")
    port = String()
    select = String("NA")
    mask = Boolean(False)

    def _pass3(self, context):
        if self.name == "":
            self.name = self.port
        # check that select is a valid format
        if self.select != "NA":
            if self.type in ("PCA9655E", "PCA9532PWM"):
                # Allow everything as the select channel is a name
                pass
            elif not self.select.startswith("OutputPin"):
                raise ModelValidationException("select must begin with 'OutputPin' for GPIO '" + self.name + "'")

class GPS(Node):
    description = String("")
    scope = Enum(possiblescopes, "Public")
    name = String("")
    port = String()
    mask = Boolean(False)

    def _pass3(self, context):
        if self.name == '':
            self.name = self.port

class I2CChannel(Node):
    description = String("")
    scope = Enum(possiblescopes, "Public")
    name = String("")
    address = Integer()
    addressing = Enum(["7-bit", "10-bit"], "7-bit")
    simdefault = String("")
    mask = Boolean(False)

    def _pass3(self, context):
        if self.addressing == "7-bit":
            if self.address > 0b1111111:
                raise ModelValidationException(self.name + " address '" + format(self.address, "#X") +"' too large for 7-bit addressing.")
        elif self.addressing == "10-bit":
            if self.address > 0b1111111111:
                raise ModelValidationException(self.name + " address '" + format(self.address, "#X") +"' too large for 10-bit addressing.")

class I2C(Node):
    description = String("")
    channels = List(I2CChannel,[])
    scope = Enum(possiblescopes, "Public")
    name = String("")
    type = Enum(["Internal"], "Internal")
    method = Enum(["", "Blocking", "DMA"], "")
    form = Enum(["Master", "Slave"])
    port = String()
    mode = Enum(["Normal", "SMBus"], "Normal")
    bitrate = Integer()
    pec = Enum(["Off", "On"], "Off")
    mask = Boolean(False)
    multimaster = Boolean(False)

    def _pass3(self, context):
        if self.name == "":
            self.name = self.port

# PENDING - This is just a placeholder implentation of an IMU class
# It will be replaced with a real IMU class once we design the HAL
# syntax for IMUs.
class IMU(Node):
    name = String("")

class NIL(Node):
    description = String("")
    scope = Enum(possiblescopes, "Public")
    name = String("")
    type = Enum(["OverUSART"], "OverUSART")
    port = String()
    mask = Boolean(False)

    def _pass3(self, context):
        if self.name == '':
            self.name = self.port

class NV(Node):
    description = String("")
    scope = Enum(possiblescopes, "Public")
    name = String("")
    type = Enum(["MB85RSxxx","Native"])
    capacity = Integer()
    port = String()
    select = String("NA")
    protect = String("NA")
    mask = Boolean(False)

class Pipe(Node):
    description = String("")
    scope = Enum(possiblescopes, "Public")
    name = String("")
    port = String()
    type = Enum(["WriteOnly", "QLocalSocket", "RawPipe"], "RawPipe")
    mode = Enum(["MessageMode", "ByteMode"], "ByteMode")
    mask = Boolean(False)

class PotentiometerChannel(Node):
    description = String("")
    scope = Enum(possiblescopes, "Public")
    name = String("")
    id = Integer()
    mask = Boolean(False)

    def _pass3(self, context):
        # check that name is set when not Anonymous
        if self.scope != "Anonymous":
            if self.name == "":
                raise ModelValidationException("Potentiometer channel name for id=" + str(self.id) + " cannot be blank when scope is " + self.scope)

class Potentiometer(Node):
    description = String("")
    channels = List(PotentiometerChannel,[])
    scope = Enum(possiblescopes, "Public")
    name = String("")
    type = Enum(["Internal", "AD5141", "AD5142"], "Internal")
    port = String()
    select = String("NA")
    address = String("NA")
    mask = Boolean(False)

    def _pass3(self, context):
        if self.name == "":
            self.name = self.port

class PulseInChannel(Node):
    description = String("")
    scope = Enum(possiblescopes, "Public")
    name = String("")
    id = Integer()
    sense = Enum(["Normal", "Inverted"], "Normal")
    initial = Integer(0)
    mask = Boolean(False)

    def _pass3(self, context):
        # check that name is set when not Anonymous
        if self.scope != "Anonymous":
            if self.name == "":
                raise ModelValidationException("Pulse In channel name for id=" + str(self.id) + " cannot be blank when scope is " + self.scope)

class PulseIn(Node):
    description = String("")
    channels = List(PulseInChannel,[])
    scope = Enum(possiblescopes, "Public")
    name = String("")
    # For now, we only support 'Internal' PulseIn's.
    type = Enum(["Internal"], "Internal")
    port = String()
    mask = Boolean(False)
    chainlength = OptionalInteger()

    def _pass3(self, context):
        if self.name == "":
            self.name = self.port
        if self.chainlength is None:
            self.chainlength = 1

class PulseOut(Node):
    description = String("")
    name = String("")
    timer = String("")
    gpioPin = String("")
    gpioPort = String("")
    sense = Enum(["Normal", "Inverted"], "Normal")
    scope = Enum(possiblescopes, "Public")

    def _pass3(self, context):
        self.type = "Internal"
        # If no timer is selected, allocate to TIM15
        if self.timer == "":
            self.timer = "TIM15"
        if self.name == "":
            self.name = self.gpioPort + "." + self.gpioPin
        # Check that a valid GPIO output is defined!
        if self.gpioPin == "" or self.gpioPort == "":
            raise ModelValidationException(self.name + "Pulse Out must be allocated a GPIO port and pin for output")

class PWMChannel(Node):
    description = String("")
    scope = Enum(possiblescopes, "Public")
    name = String("")
    id = Integer()
    sense = Enum(["Normal", "Inverted"], "Normal")
    initial = Integer(0)
    mask = Boolean(False)

    def _pass3(self, context):
        # check that name is set when not Anonymous
        if self.scope != "Anonymous":
            if self.name == "":
                raise ModelValidationException("PWM channel name for id=" + str(self.id) + " cannot be blank when scope is " + self.scope)

class PWM(Node):
    description = String("")
    channels = List(PWMChannel,[])
    scope = Enum(possiblescopes, "Public")
    name = String("")
    type = Enum(["Internal", "TLC5971", "PCA9532"], "Internal")
    port = String()
    select = String("NA")
    frequency = OptionalInteger()
    mask = Boolean(False)
    chainlength = OptionalInteger()

    def _pass3(self, context):
        if self.name == "":
            self.name = self.port
        if self.chainlength is None:
            self.chainlength = 1

class SPI(Node):
    description = String("")
    scope = Enum(possiblescopes, "Public")
    name = String("")
    type = Enum(["Internal"], "Internal")
    form = Enum(["Master", "Slave"])
    method = Enum(["Interrupt", "Blocking", "DMAed"], "Interrupt")
    port = String()
    transfermode = Enum(["FullDuplex", "HalfDuplex", "RxOnlySimplex", "TxOnlySimplex"])
    bitrate = Integer()
    datalength = Integer(8)
    endianness = Enum(["MSBitFirst", "LSBitFirst"], "MSBitFirst")
    clockmode = Integer()
    crc = Enum(["Disabled", "8Bit", "16Bit"], "Disabled")
    crcpoly = OptionalInteger()
    mask = Boolean(False)

    def _pass3(self, context):
        if self.name == "":
            self.name = self.port
        # check crcpoly is set if crc is not Disabled
        if self.crc != "Disabled":
            if self.crcpoly is None:
                raise ModelValidationException(self.name + " SPI must have crcpoly when CRC is not 'Disabled'")

class USART(Node):
    description = String("")
    scope = Enum(possiblescopes, "Public")
    name = String("")
    type = Enum(["Internal", "DMAedRx"], "Internal")
    method = Enum(["Interrupt", "Blocking", "DMA"], "Interrupt")
    port = String()
    mode = Enum(["Asynchronous", "Synchronous"])
    transfermode = Enum(["FullDuplex", "HalfDuplex", "RxOnlySimplex", "TxOnlySimplex"], "FullDuplex")
    baud = Integer()
    datalength = Integer(8)
    stopbits = DottedInteger((1,0))
    parity = Enum(["Off", "Odd", "Even"], "Off")
    endianness = Enum(["LSBitFirst", "MSBitFirst"], "LSBitFirst")
    clockmode = OptionalInteger()
    clocklastbit = Enum(["Disabled", "Enabled"], "Disabled")
    rxBufferSize = Integer(256)
    txBufferSize = Integer(256)
    mask = Boolean(False)

    def _pass3(self, context):
        if self.name == "":
            self.name = self.port
        # check that clock mode is set when mode is Synchronous
        if self.mode == "Synchronous":
            if self.clockmode is None:
                raise ModelValidationException(self.name + " USART must have clockmode when mode is 'Synchronous'")

class Graphic(Node):
    description = String("")
    scope = Enum(possiblescopes, "Public")
    name = String("")
    type = Enum(["FT810"], "FT810")
    port = String()
    enable = String("")
    select = String("")
    shutdown = String("")
    mask = Boolean(False)

    def _pass3(self, context):
        if self.name == "":
            self.name = self.port

class Socket(Node):
    description = String("")
    scope = Enum(possiblescopes, "Public")
    name = String("")
    type = Enum(["Multicast", "Client", "Server"], "Multicast")
    port = String()
    mask = Boolean(False)

    def _pass3(self, context):
        if self.name == "":
            self.name = self.port

class HAL(Node):
    name = String("")
    version = String("")
    description = String("")
    unit = String("UFO")
    micro = String("main")
    uPClocks = List(uPClock,[])
    # There can be only one...
    uP = uP( optional = True )
    AACs = List(AAC, [])
    ADCs = List(ADC, [])
    VRUs = List(VRU, [])
    IMUs = List(IMU, [])
    CANs = List(CAN, [])
    Captures = List(Capture, [])
    ConstantCurrents = List(ConstantCurrent, [])
    DACs = List(DAC, [])
    Ethernets = List(Ethernet, [])
    ExternalInterrupts = List(ExternalInterrupt, [])
    GPIOs = List(GPIO,[])
    GPSs = List(GPS,[])
    I2Cs = List(I2C, [])
    NILs = List(NIL, [])
    NVs = List(NV, [])
    Pipes = List(Pipe, [])
    Potentiometers = List(Potentiometer, [])
    PWMs = List(PWM, [])
    PulseIns = List(PulseIn, [])
    PulseOuts = List(PulseOut, [])
    SPIs = List(SPI, [])
    USARTs = List(USART, [])
    Graphics = List(Graphic, [])
    Sockets = List(Socket, [])

class Document(Node):
    """The containing document. Use this to parse a file."""
    #: The top level tree
    hal = HAL()


def parse(filename, context =None):
    """Parse a 'HAL' XML document."""
    doc = Document().parse(filename, context, strict=False)

    return doc


def main():
    """When run as a script, pretty-print the parsed document."""
    import pprint
    import XMLBinder as Binder

    doc = parse(sys.argv[1])
    pprint.pprint(Binder.to_dict(doc))

if __name__ == '__main__':
    main()
