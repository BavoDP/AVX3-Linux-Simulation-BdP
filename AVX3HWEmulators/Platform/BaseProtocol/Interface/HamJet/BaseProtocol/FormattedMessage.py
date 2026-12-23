""" Provides definition of a formatted message, the base class for all Message based protocols.

@file   FormattedMessage.py
@date   05/04/2016

"""

from enum import Enum

# Note: keep this aligned with the equivalent C++/C# enum
# PENDING: autogenerate!
class MessageFormat(Enum):
    Invalid = 0
    # HWEmulator Messages
    CAN = 1
    ADC = 2
    IOPin = 3
    PWM = 4
    SSP = 5
    UART = 6
    SPI = 7
    I2C = 8
    ConstantCurrent = 9
    DAC = 10
    AAC = 11
    Capture = 12
    PowerTrain = 13
    VRU = 14
    Potentiometer = 15
    PDU = 16
    AxisInput = 17
    ButtonPress = 18
    PulseIn = 19
    PulseOut = 20
    LevelWire = 21
    VoltageWire = 22
    CurrentWire = 23
    PulseWire = 24
    LEDStatus = 25
    VoltageLevel = 26
    ShoreChargingDemand = 27
    ShoreChargingFeedback = 28
    DigitalInput = 29
    DigitalOutput = 30
    AnalogueInput = 31
    AnalogueOutput = 32
    RelayState = 33

class FormattedMessage:
    def __init__(self, length=0, fmt=MessageFormat.Invalid.value):
        """ Can pass in either MessageFormat.<someformat>
            or "<someformat>"
            or an integer corresponding to a format
            Format is the integer value corresponding to the item in the enum.
        """
        self.Length = length;
        if fmt in list(MessageFormat):
            self.Format = fmt
        else:
            try:
                self.Format = MessageFormat[fmt];
            except:
                # fmt is the value rather than the name, or it's invalid:
                try:
                    self.Format = MessageFormat(fmt)
                except:
                    self.Format = MessageFormat["Invalid"]

if __name__ == "__main__":
    # Below should all print True
    fm = FormattedMessage()
    print(fm.Format == MessageFormat.Invalid)
    fm = FormattedMessage(0, MessageFormat.CAN)
    print(fm.Format == MessageFormat.CAN)
    fm = FormattedMessage(0, "CAN")
    print(fm.Format == MessageFormat.CAN)
    fm = FormattedMessage(0, 1)
    print(fm.Format == MessageFormat.CAN)
    fm = FormattedMessage(90)
    print(fm.Format == MessageFormat.Invalid)
    fm = FormattedMessage("CON")
    print(fm.Format == MessageFormat.Invalid)
