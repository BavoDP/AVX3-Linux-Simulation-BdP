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
///     -t ../../Platform/HJHAL/Templates/HWMap.h.tmpl -o Source/Generated/HWMap.h ../../Platform/HJHardwareDefinitions/LCUmainF405h100HAL.xml Source/LCUmainF405h100HALoverride.xml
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
        InputLD_INT = 0x80040009,    // GPIOE.9
        Input5V_GD = 0x0004000E,    // GPIOE.14
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// Input pins
        InputNone = ChannelNone
    };
    static const uint32_t InputPinCount = 3;
    /// The available GPIO Output Pins (with netname bindings)
    enum OutputPin : uint32_t
    {
        OutputDBG_GPIO = 0x00010007,    // GPIOB.7
        OutputMEM_HOLD = 0x8001000A,    // GPIOB.10
        OutputMEM_HOLD_WP = 0x8001000B,    // GPIOB.11
        OutputMEM_CS = 0x8001000C,    // GPIOB.12
        OutputLED_GREEN = 0x8002000E,    // GPIOC.14
        OutputLED_RED = 0x0002000F,    // GPIOC.15
        OutputL_CS = 0x80030000,    // GPIOD.0
        OutputLED_EN = 0x8003000B,    // GPIOD.11
        OutputLCD_LD_E = 0x80040001,    // GPIOE.1
        OutputLCD_RST = 0x80040003,    // GPIOE.3
        OutputLCD_PWR_E = 0x80040004,    // GPIOE.4
        OutputLD_SHDN = 0x80040005,    // GPIOE.5
        OutputBEEP_EN = 0x00040008,    // GPIOE.8
        OutputBKLIGHT_E = 0x0004000D,    // GPIOE.13
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// Output pins
        OutputNone = ChannelNone
    };
    static const uint32_t OutputPinCount = 14;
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
        ADCMON_5V = 0x0000000A,     // ADC1.10 Local 5V rail sense
        ADCMON_BKLIGHT = 0x0000000B,     // ADC1.11 LCD backlight sense
        ADCMON_24V = 0x0000000C,     // ADC1.12 24V power-in sense
        ADC1_VTS = 0x00000010,     // ADC1.16
        ADC1_VREFINT = 0x00000011,     // ADC1.17
        ADCBTN13 = 0x00010000,     // ADC2.0 Astern button
        ADCBTN12 = 0x00010001,     // ADC2.1 Alarm button
        ADCBTN11 = 0x00010002,     // ADC2.2 Port button
        ADCBTN10 = 0x00010003,     // ADC2.3 Gearbox button
        ADCBTN9 = 0x00010004,     // ADC2.4 Starboard button
        ADCBTN6 = 0x00010005,     // ADC2.5 RPM + button
        ADCBTN5 = 0x00010006,     // ADC2.6 Local button
        ADCBTN3 = 0x00010007,     // ADC2.7 LCD esc button
        ADCBTN4 = 0x00010008,     // ADC2.8 LCD enter button
        ADCBTN7 = 0x00010009,     // ADC2.9 LCD up arrow button
        ADCBTN1 = 0x0001000D,     // ADC2.13 LCD down arrow button
        ADCBTN8 = 0x0001000E,     // ADC2.14 Ahead button
        ADCBTN2 = 0x0001000F,     // ADC2.15 RPM - button
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// ADC channels
        ADCNone = ChannelNone
    };
    static const uint32_t ADCChannelCount = 18;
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
        PWMLED13 = 0x00000000,     // LEDDriver.0 Steering Right Trackbar
        PWMLED8 = 0x00000001,     // LEDDriver.1 Bucket Bottom Trackbar
        PWMLED12 = 0x00000002,     // LEDDriver.2 Steering Right Trackbar
        PWMLED9 = 0x00000003,     // LEDDriver.3 Bucket Bottom Trackbar
        PWMLED11 = 0x00000004,     // LEDDriver.4 Steering Right Trackbar
        PWMLED10 = 0x00000005,     // LEDDriver.5 Bucket Bottom Trackbar
        PWMLED16 = 0x00000006,     // LEDDriver.6 Neutral
        PWMLED5 = 0x00000007,     // LEDDriver.7 Steering Left Trackbar
        PWMLED15 = 0x00000008,     // LEDDriver.8 Backflush
        PWMLED6 = 0x00000009,     // LEDDriver.9 Steering Left Trackbar
        PWMLED14 = 0x0000000A,     // LEDDriver.10 Active
        PWMLED7 = 0x0000000B,     // LEDDriver.11 Steering Left Trackbar
        PWMLED1 = 0x0000000C,     // LEDDriver.12 Bucket Top Trackbar
        PWMLED2 = 0x0000000D,     // LEDDriver.13 Bucket Top Trackbar
        PWMLED18 = 0x0000000E,     // LEDDriver.14 Alarm
        PWMLED3 = 0x0000000F,     // LEDDriver.15 Bucket Top Trackbar
        PWMLED17 = 0x00000010,     // LEDDriver.16 Drive
        PWMLED4 = 0x00000011,     // LEDDriver.17 Zero Speed
        PWMLED19 = 0x00000012,     // LEDDriver.18 Steering Left Trackbar
        PWMLED20 = 0x00000013,     // LEDDriver.19 Steering Right Trackbar
        PWMLCD_K1 = 0x00000014,     // LEDDriver.20 LCD Backlight
        PWMLCD_K2 = 0x00000015,     // LEDDriver.21 LCD Backlight
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// PWM channels
        PWMNone = ChannelNone
    };
    static const uint32_t PWMChannelCount = 22;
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
        PCUMainAMicroLink = 0,
        PCUMainBMicroLink = 1,
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// CAN Ports
        None = PortNone
    };
    static const uint32_t CANPortCount = 2;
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
        GPIOE = 0x0004,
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
        PCUMainAMicroLink = 0,
        PCUMainBMicroLink = 1,
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// NIL Ports
        None = PortNone
    };
    static const uint32_t NILPortCount = 2;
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
        MEM = 0,
        LCD = 1,
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// SPI Ports
        None = PortNone
    };
    static const uint32_t SPIPortCount = 2;
    /// The available USART port(s)
    enum class USARTPort : uint32_t
    {
        PCUMainAMicroLink = 0,
        Debug = 1,
        LED = 2,
        PCUMainBMicroLink = 3,
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// USART Ports
        None = PortNone
    };
    static const uint32_t USARTPortCount = 4;
    /// The available Graphic port(s)
    enum class GraphicPort : uint32_t
    {
        FT810 = 0,
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// Graphic Ports
        None = PortNone
    };
    static const uint32_t GraphicPortCount = 1;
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
