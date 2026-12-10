///
/// Override:
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/HALGen/Source/HALGen.py
/// XML Model:
///     BuildTools/CodeGen/HALGen/Source/HALModel.py
/// Generator Command Line:
///     -t ../../Platform/HJHAL/Templates/HWMap.h.tmpl -o Source/Generated/HWMap.h ../../Platform/HJHardwareDefinitions/MBUmainF405h100HAL.xml Source/MBUmainF405h100HALoverride.xml
///
/// $generated
///


#pragma once
// Includes
#include <stdint.h>
#include "HJHAL/HAL.h"


// Types
namespace HamJet::Drivers::HWMap
{
    ///
    /// Node specific HAL definitions. Defines all of the pins, channels, ports,
    /// and other devices for this node.
    ///


    /// The available GPIO Input Pins (with netname bindings)
    enum InputPin : uint32_t
    {
        InputMICRO_RX = 0x0000000A,    // GPIOA.10
        InputPWR_GD = 0x0002000B,    // GPIOC.11
        InputBNOTA = 0x0002000D,    // GPIOC.13
        InputMUX_MON = 0x00030000,    // GPIOD.0
        InputMUX_NOREQ = 0x80030001,    // GPIOD.1
        InputSW_PLUS = 0x80070000,    // HDL_Indication.0
        InputSW_HOLD = 0x80070003,    // HDL_Indication.3
        InputSW_MINUS = 0x80070006,    // HDL_Indication.6
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// Input pins
        InputNone = ChannelNone
    };
    static const uint32_t InputPinCount = 8;
    /// The available GPIO Output Pins (with netname bindings)
    enum OutputPin : uint32_t
    {
        OutputMICRO_TX = 0x00000009,    // GPIOA.9
        OutputDBG_GPIO = 0x00010007,    // GPIOB.7
        OutputMEM_HOLD = 0x8001000A,    // GPIOB.10
        OutputMEM_WP = 0x8001000B,    // GPIOB.11
        OutputMEM_CS = 0x8001000C,    // GPIOB.12
        OutputLED_BAS_EN = 0x80020007,    // GPIOC.7
        OutputLED_GRN = 0x8002000E,    // GPIOC.14
        OutputLED_RED = 0x0002000F,    // GPIOC.15
        OutputMUX_REQ = 0x00030002,    // GPIOD.2
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// Output pins
        OutputNone = ChannelNone
    };
    static const uint32_t OutputPinCount = 9;
    /// The available AAC Channels (with netname bindings)
    enum AACChannel : uint32_t
    {
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// AAC channels
        AACNone = ChannelNone
    };
    static const uint32_t AACChannelCount = 0;
    /// The available ADC Channels (with netname bindings)
    enum ADCChannel : uint32_t
    {
        ADC1_VTS = 0x00000010,     // ADC1.16
        ADC1_VREFINT = 0x00000011,     // ADC1.17
        ADCBTN_VA = 0x00010000,     // ADC2.0 Virtual Anchor
        ADCBTN_TC = 0x00010001,     // ADC2.1 Take Control
        ADCBTN_SK = 0x00010002,     // ADC2.2 Station Keeping
        ADCMON_5V_MB = 0x00010006,     // ADC2.6 Multiplexed 5V for base
        ADCMON_5V_MH = 0x00010007,     // ADC2.7 Multiplexed 5V for handle
        ADCMAG_R = 0x0001000A,     // ADC2.10 Rotation Sensor
        ADCMAG_X = 0x0001000B,     // ADC2.11 X-Axis Sensor (Sway, opposite to MJU/HRJU)
        ADCMAG_Y = 0x0001000C,     // ADC2.12 Y-Axis Sensor (Surge, opposite to MJU/HRJU)
        ADCMON_48V = 0x0001000D,     // ADC2.13 Input Voltage
        ADCMON_5V = 0x0001000E,     // ADC2.14 Local 5V for sensors and CAN
        ADCMON_5V_MS = 0x0001000F,     // ADC2.15 Multiplexed 5V for Position sensors
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// ADC channels
        ADCNone = ChannelNone
    };
    static const uint32_t ADCChannelCount = 13;
    /// The available Capture Channels
    enum CaptureChannel : uint32_t
    {
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// Capture channels
        CaptureNone = ChannelNone
    };
    static const uint32_t CaptureChannelCount = 0;
    /// The available ConstantCurrent Channels (with netname bindings)
    enum ConstantCurrentChannel : uint32_t
    {
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// ConstantCurrent channels
        ConstantCurrentNone = ChannelNone
    };
    static const uint32_t ConstantCurrentCount = 0;
    /// The available DAC Channels (with netname bindings)
    enum DACChannel : uint32_t
    {
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// DAC channels
        DACNone = ChannelNone
    };
    static const uint32_t DACChannelCount = 0;
    /// The available External Interrupt Channels (with netname bindings)
    enum ExternalInterruptChannel : uint32_t
    {
        ExternalInterruptI2C1 = 0x00000008,     // Internal.8
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// ExternalInterrupt channels
        ExternalInterruptNone = ChannelNone
    };
    static const uint32_t ExternalInterruptChannelCount = 1;
    /// The available Pulse In Channels (with netname bindings)
    enum PulseInChannel : uint32_t
    {
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// PulseIn channels
        PulseInNone = ChannelNone
    };
    static const uint32_t PulseInChannelCount = 0;
    /// The available Potentiometer Channels (with netname bindings)
    enum PotentiometerChannel : uint32_t
    {
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// Potentiometer channels
        PotentiometerNone = ChannelNone
    };
    static const uint32_t PotentiometerChannelCount = 0;
    /// The available PWM Channels (with netname bindings)
    enum PWMChannel : uint32_t
    {
        PWMLED_LOCK1 = 0x00000000,     // BaseLEDDriver.0 Locked
        PWMLED_CTRL1 = 0x00000001,     // BaseLEDDriver.1 In Control
        PWMLED_CTRL2 = 0x00000002,     // BaseLEDDriver.2 In Control
        PWMLED_LOCK2 = 0x00000003,     // BaseLEDDriver.3 Locked
        PWMLED_BTN_TC1 = 0x00000004,     // BaseLEDDriver.4 Take Control
        PWMLED_BTN_TC2 = 0x00000005,     // BaseLEDDriver.5 Take Control
        PWMLED_LOCK3 = 0x00000006,     // BaseLEDDriver.6 Locked
        PWMLED_BTN_VA1 = 0x00000007,     // BaseLEDDriver.7 Virtual Anchor
        PWMLED_BTN_VA2 = 0x00000008,     // BaseLEDDriver.8 Virtual Anchor
        PWMLED_BTN_SK1 = 0x0000000A,     // BaseLEDDriver.10 Station Keeping
        PWMLED_BTN_SK2 = 0x0000000B,     // BaseLEDDriver.11 Station Keeping
        PWMLED_WARNING_MANUAL = 0x00010000,     // HDL_Warning.0
        PWMWarning_PWM0 = 0x00010001,     // HDL_Warning.1 Not Connected - used as a way of changing ALL PWM0 Outputs with a meaningful and obvious name.
        PWMLED_SKIM_FAULT_YELLOW = 0x00010002,     // HDL_Warning.2
        PWMWarning_PWM1 = 0x00010003,     // HDL_Warning.3 Not Connected - used as a way of changing ALL PWM1 Outputs with a meaningful and obvious name.
        PWMLED_SKIM_FAULT_GREEN = 0x00010004,     // HDL_Warning.4
        PWMLED_SKIM_FAULT_RED = 0x00010006,     // HDL_Warning.6
        PWMLED_WARNING_1 = 0x00010008,     // HDL_Warning.8
        PWMLED_WARNING_2 = 0x0001000A,     // HDL_Warning.10
        PWMLED_WARNING_3 = 0x0001000C,     // HDL_Warning.12
        PWMLED_WARNING_4 = 0x0001000E,     // HDL_Warning.14
        PWMLED_STATUS_PLUS = 0x00020001,     // HDL_Indication.1
        PWMIndication_PWM0 = 0x00020002,     // HDL_Indication.2 Not Connected - used as a way of changing ALL PWM0 Outputs with a meaningful and obvious name.
        PWMLED_STATUS_HOLD = 0x00020004,     // HDL_Indication.4
        PWMIndication_PWM1 = 0x00020005,     // HDL_Indication.5 Not Connected - used as a way of changing ALL PWM1 Outputs with a meaningful and obvious name.
        PWMLED_STATUS_MINUS = 0x00020007,     // HDL_Indication.7
        PWMLED_ANCHOR1 = 0x00020008,     // HDL_Indication.8
        PWMLED_DIMANCHOR1 = 0x00020009,     // HDL_Indication.9
        PWMLED_ANCHOR2 = 0x0002000A,     // HDL_Indication.10
        PWMLED_DIMANCHOR2 = 0x0002000B,     // HDL_Indication.11
        PWMLED_BOAT = 0x0002000C,     // HDL_Indication.12
        PWMLED_DIMBOAT = 0x0002000D,     // HDL_Indication.13
        PWMLED_ARROW = 0x0002000E,     // HDL_Indication.14
        PWMLED_DIMARROW = 0x0002000F,     // HDL_Indication.15
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// PWM channels
        PWMNone = ChannelNone
    };
    static const uint32_t PWMChannelCount = 34;
    /// The available I2C Addresses (with netname bindings) (pre Read/Write split)
    enum I2CAddress : uint16_t
    {
        I2CWarning = 0x063,     // LED_HDL.Warning = 0b1100 011x
        I2CIndication = 0x067,     // LED_HDL.Indication = 0b1100 111x
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// I2C channels
        I2CNone = AddressNone
    };
    static const uint16_t I2CAddressCount = 2;
    /// The available AAC port(s)
    enum class AACPort : uint32_t
    {
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// AAC Ports
        None = PortNone
    };
    static const uint32_t AACPortCount = 0;
    /// The available ADC port(s)
    enum class ADCPort : uint32_t
    {
        ADC1 = 0,
        ADC2 = 1,
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// ADC Ports
        None = PortNone
    };
    static const uint32_t ADCPortCount = 2;
    /// The available VRU port(s)
    enum class VRUPort : uint32_t
    {
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// VRU Ports
        None = PortNone
    };
    static const uint32_t VRUPortCount = 0;
    /// The available CAN port(s)
    enum class CANPort : uint32_t
    {
        Cross = 0,
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// CAN Ports
        None = PortNone
    };
    static const uint32_t CANPortCount = 1;
    /// The available Ring port(s)
    enum class RingPort : uint32_t
    {
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// Ring Ports
        None = PortNone
    };
    static const uint32_t RingPortCount = 0;
    /// The available Capture port(s)
    enum class CapturePort : uint32_t
    {
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// Capture Ports
        None = PortNone
    };
    static const uint32_t CapturePortCount = 0;
    /// The available ConstantCurrents device(s)
    enum class ConstantCurrentDevice : uint32_t
    {
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// ConstantCurrent Devices
        None = PortNone
    };
    static const uint32_t ConstantCurrentDeviceCount = 0;
    /// The available DAC port(s)
    enum class DACPort : uint32_t
    {
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// DAC Ports
        None = PortNone
    };
    static const uint32_t DACPortCount = 0;
    /// The available Ethernet port(s)
    enum class EthernetPort : uint32_t
    {
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// Ethernet Ports
        None = PortNone
    };
    static const uint32_t EthernetPortCount = 0;
    /// The available ExternalInterrupt Device(s)
    enum class ExternalInterruptDevice : uint32_t
    {
        Internal = 0,
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// ExternalInterrupt Devices
        None = PortNone
    };
    static const uint32_t ExternalInterruptDeviceCount = 1;
    /// The available GPIO port(s)
    enum class GPIOPort : uint32_t
    {
        GPIOA = 0x0000,
        GPIOB = 0x0001,
        GPIOC = 0x0002,
        GPIOD = 0x0003,
        GPIOE = 0x0004,
        GPIOF = 0x0005,
        HDL_Warning = 0x0006,
        HDL_Indication = 0x0007,
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// GPIO Ports
        None = PortNone
    };
    static const uint32_t GPIOPortCount = 8;
    /// The available GPS port(s)
    enum class GPSPort : uint32_t
    {
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// GPS Ports
        None = PortNone
    };
    static const uint32_t GPSPortCount = 0;
    /// The available I2C port(s)
    enum class I2CPort : uint32_t
    {
        LED_HDL = 0,
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// I2C Ports
        None = PortNone
    };
    static const uint32_t I2CPortCount = 1;
    /// The available IMU port(s)
    enum class IMUPort : uint32_t
    {
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// IMU Ports
        None = PortNone
    };
    static const uint32_t IMUPortCount = 0;
    /// The available NIL port(s)
    enum class NILPort : uint32_t
    {
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// NIL Ports
        None = PortNone
    };
    static const uint32_t NILPortCount = 0;
    /// The available NV port(s)
    enum class NVPort : uint32_t
    {
        FRAM = 0,
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// NV Ports
        None = PortNone
    };
    static const uint32_t NVPortCount = 1;
    /// The available Pipe port(s)
    enum class PipePort : uint32_t
    {
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// Pipe Ports
        None = PortNone
    };
    static const uint32_t PipePortCount = 0;
    /// The available Potentiometer port(s)
    enum class PotentiometerPort : uint32_t
    {
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// Potentiometer Ports
        None = PortNone
    };
    static const uint32_t PotentiometerPortCount = 0;
    /// The available Pulse In port(s)
    enum class PulseInPort : uint32_t
    {
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// Pulse In Ports
        None = PortNone
    };
    static const uint32_t PulseInPortCount = 0;
    /// The available Pulse Out port(s)
    enum class PulseOutPort : uint32_t
    {
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// Pulse Out Ports
        None = PortNone
    };
    static const uint32_t PulseOutPortCount = 0;
    /// The available PWM port(s)
    enum class PWMPort : uint32_t
    {
        BaseLEDDriver = 0,
        HDL_Warning = 1,
        HDL_Indication = 2,
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// PWM Ports
        None = PortNone
    };
    static const uint32_t PWMPortCount = 3;
    /// The available SPI port(s)
    enum class SPIPort : uint32_t
    {
        MEM = 0,
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// SPI Ports
        None = PortNone
    };
    static const uint32_t SPIPortCount = 1;
    /// The available USART port(s)
    enum class USARTPort : uint32_t
    {
        PeerMicroLink = 0,
        Debug = 1,
        LED_BAS = 2,
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// USART Ports
        None = PortNone
    };
    static const uint32_t USARTPortCount = 3;
    /// The available Graphic port(s)
    enum class GraphicPort : uint32_t
    {
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// Graphic Ports
        None = PortNone
    };
    static const uint32_t GraphicPortCount = 0;
    /// The available Socket port(s)
    enum class SocketPort : uint32_t
    {
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// Socket Ports
        None = PortNone
    };
    static const uint32_t SocketPortCount = 0;
}
// namespace HamJet::Drivers::HWMap
