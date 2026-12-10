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
///     -t ../../Platform/HJHAL/Templates/HWMap.h.tmpl -o Source/Generated/HWMap.h ../../Platform/HJHardwareDefinitions/BIUmainF303h100HAL.xml Source/BIUmainF303h100HALoverride.xml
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
        InputBNOTA = 0x0002000D,    // GPIOC.13
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// Input pins
        InputNone = ChannelNone
    };
    static const uint32_t InputPinCount = 1;
    /// The available GPIO Output Pins (with netname bindings)
    enum OutputPin : uint32_t
    {
        OutputTERM_EN = 0x80010002,    // GPIOB.2
        OutputDBG_GPIO = 0x00010005,    // GPIOB.5
        OutputLED_EN = 0x8001000D,    // GPIOB.13
        OutputMEM_HOLD = 0x80020008,    // GPIOC.8
        OutputMEM_WP = 0x80020009,    // GPIOC.9
        OutputLED_GREEN = 0x8002000E,    // GPIOC.14
        OutputLED_RED = 0x0002000F,    // GPIOC.15
        OutputMEM_CS = 0x80030002,    // GPIOD.2
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// Output pins
        OutputNone = ChannelNone
    };
    static const uint32_t OutputPinCount = 8;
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
        ADCBTN1 = 0x00000001,     // ADC1.1 Active
        ADCBTN2 = 0x00000002,     // ADC1.2 RPM+
        ADCBTN3 = 0x00000003,     // ADC1.3 RPM-
        ADCBTN4 = 0x00000004,     // ADC1.4 Steering Left
        ADCMON_48V = 0x00000006,     // ADC1.6
        ADCMON_5V = 0x00000007,     // ADC1.7
        ADCMON_5V_EXT = 0x00000008,     // ADC1.8
        ADC1_VTS = 0x00000010,     // ADC1.16
        ADC1_VREFINT = 0x00000012,     // ADC1.18
        ADCBTN5 = 0x00010001,     // ADC2.1 Steering Right
        ADCBTN6 = 0x00010002,     // ADC2.2 Bucket Top
        ADCBTN7 = 0x00010003,     // ADC2.3 Bucket Bottom
        ADCBTN8 = 0x00010004,     // ADC2.4 Gearbox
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
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// ExternalInterrupt channels
        ExternalInterruptNone = ChannelNone
    };
    static const uint32_t ExternalInterruptChannelCount = 0;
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
        PWMLED_BTN6_A = 0x00000002,     // LEDDriver.2 Bucket Top
        PWMLED_BTN6_B = 0x00000003,     // LEDDriver.3 Bucket Top
        PWMLED_BTN5_A = 0x00000004,     // LEDDriver.4 Steering Right
        PWMLED_BTN5_B = 0x00000005,     // LEDDriver.5 Steering Right
        PWMLED_BTN8_A = 0x00000006,     // LEDDriver.6 Gearbox
        PWMLED_BTN8_B = 0x00000007,     // LEDDriver.7 Gearbox
        PWMLED_BTN7_A = 0x00000008,     // LEDDriver.8 Bucket Bottom
        PWMLED_BTN7_B = 0x00000009,     // LEDDriver.9 Bucket Bottom
        PWMLED_BTN4_B = 0x0000000A,     // LEDDriver.10 Steering Left
        PWMLED_BTN4_A = 0x0000000B,     // LEDDriver.11 Steering Left
        PWMLED_LAMP3_A = 0x0000000C,     // LEDDriver.12 Alarm
        PWMLED_TRACKBAR1_4 = 0x0000000D,     // LEDDriver.13 Steering Left Trackbar
        PWMLED_TRACKBAR1_3 = 0x0000000E,     // LEDDriver.14 Steering Left Trackbar
        PWMLED_TRACKBAR1_2 = 0x0000000F,     // LEDDriver.15 Steering Left Trackbar
        PWMLED_LAMP3_B = 0x00000010,     // LEDDriver.16 Alarm
        PWMLED_TRACKBAR1_1 = 0x00000011,     // LEDDriver.17 Steering Left Trackbar
        PWMLED_TRACKBAR4_1 = 0x00000012,     // LEDDriver.18 Bucket Bottom Trackbar
        PWMLED_TRACKBAR4_2 = 0x00000013,     // LEDDriver.19 Bucket Bottom Trackbar
        PWMLED_LAMP6 = 0x00000014,     // LEDDriver.20 Neutral
        PWMLED_LAMP7 = 0x00000015,     // LEDDriver.21 Backflush
        PWMLED_TRACKBAR4_3 = 0x00000016,     // LEDDriver.22 Bucket Bottom Trackbar
        PWMLED_LAMP5 = 0x00000017,     // LEDDriver.23 Drive
        PWMLED_LAMP2 = 0x00000018,     // LEDDriver.24 Zero Speed
        PWMLED_TRACKBAR3_1 = 0x00000019,     // LEDDriver.25 Bucket Top Trackbar
        PWMLED_TRACKBAR3_2 = 0x0000001A,     // LEDDriver.26 Bucket Top Trackbar
        PWMLED_TRACKBAR3_3 = 0x0000001B,     // LEDDriver.27 Bucket Top Trackbar
        PWMLED_TRACKBAR2_1 = 0x0000001C,     // LEDDriver.28 Steering Right Trackbar
        PWMLED_LAMP1_A = 0x0000001D,     // LEDDriver.29 Backup
        PWMLED_LAMP1_B = 0x0000001E,     // LEDDriver.30 Backup
        PWMLED_TRACKBAR2_2 = 0x0000001F,     // LEDDriver.31 Steering Right Trackbar
        PWMLED_TRACKBAR2_3 = 0x00000020,     // LEDDriver.32 Steering Right Trackbar
        PWMLED_TRACKBAR2_4 = 0x00000021,     // LEDDriver.33 Steering Right Trackbar
        PWMLED_LAMP4_B = 0x00000022,     // LEDDriver.34 InLocal
        PWMLED_LAMP4_A = 0x00000023,     // LEDDriver.35 InLocal
        PWMLED_BTN1_B = 0x00000024,     // LEDDriver.36 Active
        PWMLED_BTN1_A = 0x00000025,     // LEDDriver.37 Active
        PWMLED_BTN2_A = 0x00000026,     // LEDDriver.38 RPM+
        PWMLED_BTN2_B = 0x00000027,     // LEDDriver.39 RPM+
        PWMLED_BTN3_A = 0x00000028,     // LEDDriver.40 RPM-
        PWMLED_BTN3_B = 0x00000029,     // LEDDriver.41 RPM-
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// PWM channels
        PWMNone = ChannelNone
    };
    static const uint32_t PWMChannelCount = 40;
    /// The available I2C Addresses (with netname bindings) (pre Read/Write split)
    enum I2CAddress : uint16_t
    {
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// I2C channels
        I2CNone = AddressNone
    };
    static const uint16_t I2CAddressCount = 0;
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
        Backup = 0,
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
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// ExternalInterrupt Devices
        None = PortNone
    };
    static const uint32_t ExternalInterruptDeviceCount = 0;
    /// The available GPIO port(s)
    enum class GPIOPort : uint32_t
    {
        GPIOA = 0x0000,
        GPIOB = 0x0001,
        GPIOC = 0x0002,
        GPIOD = 0x0003,
        GPIOF = 0x0004,
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// GPIO Ports
        None = PortNone
    };
    static const uint32_t GPIOPortCount = 5;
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
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// I2C Ports
        None = PortNone
    };
    static const uint32_t I2CPortCount = 0;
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
        LEDDriver = 0,
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// PWM Ports
        None = PortNone
    };
    static const uint32_t PWMPortCount = 1;
    /// The available SPI port(s)
    enum class SPIPort : uint32_t
    {
        Mem = 0,
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// SPI Ports
        None = PortNone
    };
    static const uint32_t SPIPortCount = 1;
    /// The available USART port(s)
    enum class USARTPort : uint32_t
    {
        Debug = 0,
        LED = 1,
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// USART Ports
        None = PortNone
    };
    static const uint32_t USARTPortCount = 2;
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
