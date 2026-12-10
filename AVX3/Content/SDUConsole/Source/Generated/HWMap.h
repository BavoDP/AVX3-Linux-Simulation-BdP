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
///     -t ../../Platform/HJHAL/Templates/HWMap.h.tmpl -o Source/Generated/HWMap.h ../../Platform/HJHardwareDefinitions/SDUmainF405h100HAL.xml Source/SDUmainF405h100HALoverride.xml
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
        InputMICRO_RX = 0x00030009,    // GPIOD.9
        InputLED_CTRL = 0x00040008,    // GPIOE.8
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// Input pins
        InputNone = ChannelNone
    };
    static const uint32_t InputPinCount = 3;
    /// The available GPIO Output Pins (with netname bindings)
    enum OutputPin : uint32_t
    {
        OutputDBG_GPIO = 0x00010005,    // GPIOB.5
        OutputMEM_HOLD = 0x80020008,    // GPIOC.8
        OutputMEM_WP = 0x80020009,    // GPIOC.9
        OutputLED_GREEN = 0x0002000E,    // GPIOC.14
        OutputLED_RED = 0x8002000F,    // GPIOC.15
        OutputMEM_CS = 0x80030000,    // GPIOD.0
        OutputMICRO_TX = 0x00030008,    // GPIOD.8
        OutputBEEP_EN = 0x0003000D,    // GPIOD.13
        OutputBEEP_PWR_EN = 0x0003000E,    // GPIOD.14
        OutputLED_REQ = 0x00040007,    // GPIOE.7
        OutputLED_EN = 0x80040009,    // GPIOE.9
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// Output pins
        OutputNone = ChannelNone
    };
    static const uint32_t OutputPinCount = 11;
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
        ADCBEEP_I = 0x00000006,     // ADC1.6
        ADCMON_48V = 0x00000008,     // ADC1.8
        ADCMON_5V = 0x00000009,     // ADC1.9
        ADCMON_5VS = 0x0000000A,     // ADC1.10
        ADC1_VTS = 0x00000010,     // ADC1.16
        ADC1_VREFINT = 0x00000011,     // ADC1.17
        ADCBTN1 = 0x0001000C,     // ADC2.12 Gearbox Button 1
        ADCBTN2 = 0x0001000D,     // ADC2.13 Gearbox Button 2
        ADCBTN3 = 0x0001000B,     // ADC2.11 Gearbox Button 3
        ADCBTN4 = 0x0001000F,     // ADC2.15 Gearbox Button 4
        ADCBTN5 = 0x0001000E,     // ADC2.14 Gearbox Button 5
        ADCBTN6 = 0x00010005,     // ADC2.5 Alarm Silence
        ADCBTN7 = 0x00010004,     // ADC2.4 Navigate Down
        ADCBTN8 = 0x00010003,     // ADC2.3 Navigate Select
        ADCBTN9 = 0x00010002,     // ADC2.2 Navigate Up
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// ADC channels
        ADCNone = ChannelNone
    };
    static const uint32_t ADCChannelCount = 15;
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
        PWMBEEP_VOL = 0x00000004,     // TIM4.4
        PWMLED_BTN1 = 0x00010000,     // LEDDriver.0 Gearbox 1
        PWMLED_BTN2 = 0x00010001,     // LEDDriver.1 Gearbox 2
        PWMLED_BTN3 = 0x00010002,     // LEDDriver.2 Gearbox 3
        PWMLED_BTN4 = 0x00010003,     // LEDDriver.3 Gearbox 4
        PWMLED_BTN5 = 0x00010004,     // LEDDriver.4 Gearbox 5
        PWMLED_BTN9 = 0x00010006,     // LEDDriver.6 Navigate Up
        PWMLED_BTN8 = 0x00010007,     // LEDDriver.7 Navigate Select
        PWMLED_BTN7 = 0x00010008,     // LEDDriver.8 Navigate Down
        PWMLED_BTN10 = 0x00010009,     // LEDDriver.9 Alarm Active
        PWMLED_BTN6 = 0x0001000A,     // LEDDriver.10 Alarm Silence
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// PWM channels
        PWMNone = ChannelNone
    };
    static const uint32_t PWMChannelCount = 11;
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
        Cross = 0,
        APIMicroLink = 1,
        COMMicroLink = 2,
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// CAN Ports
        None = PortNone
    };
    static const uint32_t CANPortCount = 3;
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
        APIMicroLink = 0,
        COMMicroLink = 1,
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
        TIM4 = 0,
        LEDDriver = 1,
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// PWM Ports
        None = PortNone
    };
    static const uint32_t PWMPortCount = 2;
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
        PeerMicroLink = 2,
        APIMicroLink = 3,
        COMMicroLink = 4,
        /// The raison d'etre for this is so that there is at least ONE item
        /// in this enum - empty enums are illegal and we may validly have no
        /// USART Ports
        None = PortNone
    };
    static const uint32_t USARTPortCount = 5;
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
